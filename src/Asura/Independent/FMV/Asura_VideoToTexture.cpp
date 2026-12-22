#include "FMV/Asura_VideoToTexture.h"

#include "Camera/Asura_Camera.h"
#include "Core/Asura_Hash.h"
#include "Core/Asura_Maths.h"
#include "Core/Asura_Multithread.h"
#include "Core/Asura_String.h"
#include "Core/Asura_TextureManagement.h"
#include "Core/Asura_Timers.h"
#include "Core/Threads/Asura_ProducerConsumerQueue.h"
#include "CutScene/Asura_FMVSubtitles.h"
#include "Debugging/Asura_CPUProfile_Renderer.h"
#include "Debugging/Asura_Logfile.h"
#include "FMV/Asura_VideoToTexture_System.h"
#include "Rendering/Asura_Primitive_Render.h"
#include "Rendering/Asura_Viewport.h"
#include "Sound/Asura_Audio_System.h"
#include "Sound/Asura_Audio_Voice.h"
#include "Sound/Asura_Sound_Mixer.h"

// data: 0x019B9934
const float Asura_VideoToTexture::s_fSyncTolerance = 0.2f;
// data: 0x019B9938
const float Asura_VideoToTexture::s_fAudioBufferMin = 0.2f;
// data: 0x019B993C
const float Asura_VideoToTexture::s_fAudioBufferMax = 0.7f;
// data: 0x019B9940
const float Asura_VideoToTexture::s_fMinEyefinityAspectRatio = 3.6f;

// data: 0x01A30E6C
void (__cdecl *Asura_VideoToTexture::s_pfnRenderSubtitleCB)(unsigned int, float) = Asura_FMVSubtitles::RenderSubtitleByTime;
// data: 0x01E5CB90
void (__cdecl *Asura_VideoToTexture::s_pfnPreOpenCB)(const char *, unsigned int &, bool, unsigned int &) = NULL;
// data: 0x01E5CB94
unsigned int Asura_VideoToTexture::s_uRefCount = 0;
// data: 0x01E5CB98
unsigned int Asura_VideoToTexture::s_uTotalMemUsed = 0;
// data: 0x01E5CB9C
unsigned int Asura_VideoToTexture::s_uTotalVidMemUsed = 0;

// data: 0x01E5CBA0
static Asura_VideoToTexture *volatile g_pxVideoToWorkOn = NULL;
// data: 0x01E5CBB0
Asura_Mutex Asura_VideoToTexture::s_xVideoThreadWorkingMutex;
// data: 0x01E5CBD0
Asura_ProducerConsumerQueue Asura_VideoToTexture::s_xFMVWorkQueue(1, 1, ASURA_MULTITHREAD_STACK_SIZE_SMALL, "FMV");

// match: 0x013B7CC0
Asura_VideoToTexture::Asura_VideoToTexture()
{
    m_iTextureRTIndex = -1;
    m_pPlatformData = NULL;
    m_eFlags = ASURA_FMV_FLAG_DEFAULT;
    m_ePlayerState = PLAYER_STATE_UNINITIALISED;
    m_eRenderOption = RENDER_OPTION_CROP;

    m_xVideoQuad.SetRectXY(0.0f, 0.0f, 0.0f, 0.0f);
    m_xVideoQuad.SetRectUV(0.0f, 0.0f, 1.0f, 1.0f);
    m_xVideoQuad.TranslucencyMode = ASURA_TRANSLUCENCY_OFF;
    m_xVideoQuad.Colour = 0xFFFFFFFF;
    m_xVideoQuad.TextureIndex = -1;

    Platform_Initialise();

    Asura_VideoToTexture_System::AddVideo(this);

    s_uTotalMemUsed = 0;
    s_uTotalVidMemUsed = 0;

    m_iSourceVoiceHandle = -1;
    m_xSpeakerPropertyList.Clear();
    m_xSubmixVoices.Clear();
    m_bSubmixVoicesCreated = false;
    m_bUseGameTimeScale = true;
    m_fPlayTimeScale = 1.0f;
    m_bAutoPlay = false;
    m_bAutoPause = false;
    m_bPostOpenCalled = false;

    m_bSRGB = true;
    m_bAudioVideoSync = true;
    m_fSeekToTime = 0.0f;

    m_xVideoInfo.m_uWidth = 0;
    m_xVideoInfo.m_uHeight = 0;
    m_xVideoInfo.m_fDuration = 0.0f;

    m_xAudioInfo.m_uChannelsNum = 0;
    m_xAudioInfo.m_uSampleRate = 0;
    m_xAudioInfo.m_uBitsPerSample = 0;
    m_xAudioInfo.m_uTotalTracks = 0;

    m_uSoundTrackIndex = 0;
    m_uRealTimeSinceOpen = 0;
    m_uRealTimeSincePlay = 0;

    m_uMixerChannel = 0xBF8D2A62;
    m_uMixerPreset = 0x5C13D641;
    m_bMixerQueued = false;

    m_uStrippedFilenameHash = 0;

    s_uRefCount++;
}

























// match: 0x013B80D0
Asura_VideoToTexture::~Asura_VideoToTexture()
{
    Asura_VideoToTexture_System::RemoveVideo(this);

    if (m_iSourceVoiceHandle != -1) {
        Asura_Audio_System::DestroyVoice(m_iSourceVoiceHandle);
        m_iSourceVoiceHandle = -1;
    }

    for (Asura_LinkList_ConstIt<int> xIt(m_xSubmixVoices); !xIt.Done(); xIt.Next()) {
        int iSubHan = *xIt.GetCurrent();
        if (iSubHan == ASURA_INVALID_HANDLE) {







            ASURA_ASSERT(iSubHan != ASURA_INVALID_HANDLE, "Invalid submix voice");
            continue;
        }
        Asura_Audio_System::DestroyVoice(iSubHan);
    }

    m_xSubmixVoices.Clear();
    m_xSpeakerPropertyList.Clear();

    Platform_Shutdown();

    s_uRefCount--;
}

// match: 0x013B8310
void Asura_VideoToTexture::Destroy(bool bForce)
{
    if (m_xFileName.GetString()) {
        __Asura_OutputToDebugger("FMV stopped: \"%s\"\n", m_xFileName.GetString());
    }

    UnqueueMixerPreset();

    if (bForce) {
        delete this;
        return;
    }

    if (m_ePlayerState == PLAYER_STATE_DESTROYING) {
        return;
    }

    m_ePlayerState = PLAYER_STATE_DESTROYING;

    if (this != g_pxVideoToWorkOn) {
        __Asura_OutputToDebugger("[%d] Deleting now \"%s\"\n", Asura_Timers::GetMSecsSinceStart_Continuous(), m_xFileName.GetString());
        delete this;
        return;
    } else {
        __Asura_OutputToDebugger("[%d] Deleting later \"%s\"\n", Asura_Timers::GetMSecsSinceStart_Continuous(), m_xFileName.GetString());
        Platform_Destroy();
    }
}

// match: 0x013B8500
bool Asura_VideoToTexture::Open(const char *szFilename, const int iTextureRTIndex, unsigned int uSoundTrackIndex)
{
    return Open_Internal(szFilename, NULL, 0, iTextureRTIndex, uSoundTrackIndex);
}

// match: 0x013B8570
bool Asura_VideoToTexture::Open(void *pPreBufferedData, unsigned int uPreBufferedDataSize, const int iTextureRTIndex, unsigned int uSoundTrackIndex)
{
    return Open_Internal(NULL, pPreBufferedData, uPreBufferedDataSize, iTextureRTIndex, uSoundTrackIndex);
}
































// match: 0x013B85E0
bool Asura_VideoToTexture::Open_Internal(const char *szFilename, void *pPreBufferedData, unsigned int uPreBufferedDataSize, const int iTextureRTIndex, unsigned int uSoundTrackIndex)
{
    ASURA_ASSERT(iTextureRTIndex != ASURA_TEXTURE_INVALID, "Asura_VideoToTexture: Invalid render target");
    if (iTextureRTIndex == ASURA_TEXTURE_INVALID) {
        m_ePlayerState = PLAYER_STATE_ERROR;
        return false;
    }
    Asura_LinkList<Asura_VideoToTexture *> &xVideoStorage = Asura_VideoToTexture_System::GetVideoStorage();
    Asura_ListElt<Asura_VideoToTexture *> *pxElement;
    for (pxElement = xVideoStorage.Front(); pxElement != NULL; pxElement = pxElement->Next()) {
        Asura_VideoToTexture *pxData = pxElement->Data();
        unsigned int uState = pxData->GetPlayerState();
        if (this != pxData && uState >= PLAYER_STATE_FILE_OPENING && uState < PLAYER_STATE_DESTROYING) {
            if (pxData->GetTextureRTIndex() == iTextureRTIndex) {
                const Asura_String *pxFilename = pxData->GetFilename();
                if (iTextureRTIndex == -1) {



























                    ASURA_ASSERTF(false, "Trying to simultaneously render %s and %s full-screen videos. Aborting playback.", szFilename, pxFilename ? pxFilename->GetString() : "");
                } else {
                    const Asura_String *pxTexName = pxData->GetTextureRTName();


                    ASURA_ASSERTF(false, "Trying to simultaneously render \"%s\" and \"%s\" videos to texture \"%s\". Aborting playback.", szFilename, pxFilename ? pxFilename->GetString() : "", pxTexName ? pxTexName->GetString() : "");
                }
                m_ePlayerState = PLAYER_STATE_ERROR;
                return false;
            }
        }
    }

    m_iTextureRTIndex = iTextureRTIndex;
    m_uSoundTrackIndex = uSoundTrackIndex;
    if (GetPreOpenCallback()) {
        bool bRunningFullscreen = true;
        if (m_iTextureRTIndex != -1) {
            bRunningFullscreen = false;
        }
        GetPreOpenCallback()(szFilename, m_uSoundTrackIndex, bRunningFullscreen, m_uMixerChannel);
    }

    m_uRealTimeSinceOpen = Asura_Timers::GetMSecsSinceStart_Continuous();
    m_uStrippedFilenameHash = Asura_GetHashID(szFilename);
    return Platform_Open(szFilename, pPreBufferedData, uPreBufferedDataSize, iTextureRTIndex, m_uSoundTrackIndex);
}


















// match: 0x013B8AA0
void Asura_VideoToTexture::PostOpen()
{
    const VideoInfo *pxVidInfo = GetVideoInfo();
    ASURA_ASSERT(pxVidInfo, "Unable to get independent video info");
    QueueMixerPreset();

    if (pxVidInfo != NULL) {
        Asura_String xVideoStr;
        GetVideoInfoString(xVideoStr);
        Asura_String xAudioStr;
        GetAudioInfoString(xAudioStr);
        __Asura_OutputToDebugger("FMV started: \"%s\", %s --- AUDIO: %s\n", m_xFileName.GetString(), xVideoStr.GetString(), xAudioStr.GetString());
        m_xVideoQuad.SetRectXY(0.0f, 0.0f, static_cast<float>(pxVidInfo->m_uWidth), static_cast<float>(pxVidInfo->m_uHeight));

        if (m_iTextureRTIndex == -1) {
            float fViewportWidth = static_cast<float>(Asura_Viewport::GetWidth());
            float fViewportHeight = static_cast<float>(Asura_Viewport::GetHeight());

            if (m_eRenderOption == RENDER_OPTION_STRETCH_TO_FIT) {
                m_xVideoQuad.SetRectXY(0.0f, 0.0f, fViewportWidth, fViewportHeight);
            } else {
                float fInsetX;
                float fInsetY;
                float fMovieAspectRatio = static_cast<float>(pxVidInfo->m_uWidth) / static_cast<float>(pxVidInfo->m_uHeight);
                float fScreenAspectRatio = Asura_Camera::GetPhysicalScreenAspectRatio();
                float fQuadWidth = fViewportWidth;
                float fQuadHeight = fViewportHeight;

                if (fMovieAspectRatio > fScreenAspectRatio) {
                    if (m_eRenderOption == RENDER_OPTION_LETTERBOX || fScreenAspectRatio < (4.0f / 3.0f)) {
                        fQuadWidth = fViewportWidth;
                        fQuadHeight = (fScreenAspectRatio / fMovieAspectRatio) * fViewportHeight;
                    } else {
                        if (m_eRenderOption == RENDER_OPTION_CROP) {
                            fQuadWidth = static_cast<float>(pxVidInfo->m_uWidth) * (fViewportHeight / static_cast<float>(pxVidInfo->m_uHeight));
                            fQuadHeight = fViewportHeight;
                        } else {
































                            ASURA_ASSERT(false, "Unknown RENDER_OPTION!");
                        }
                    }
                } else {
                    if (fScreenAspectRatio >= s_fMinEyefinityAspectRatio) {
                        const float fAdjustedViewportWidth = fViewportWidth / 3.0f;
                        fQuadWidth = fAdjustedViewportWidth;
                        fQuadHeight = static_cast<float>(pxVidInfo->m_uHeight) * (fAdjustedViewportWidth / static_cast<float>(pxVidInfo->m_uWidth));
                    } else {
                        fQuadWidth = static_cast<float>(pxVidInfo->m_uWidth) * (fViewportHeight / static_cast<float>(pxVidInfo->m_uHeight));
                        fQuadHeight = fViewportHeight;
                    }
                }

                fInsetX = (fViewportWidth - fQuadWidth) * 0.5f;
                fInsetY = (fViewportHeight - fQuadHeight) * 0.5f;
                m_xVideoQuad.SetRectXY(fInsetX, fInsetY, fQuadWidth, fQuadHeight);
            }
        }

        Platform_PostOpen();
    }
}

// match: 0x013B9060
bool Asura_VideoToTexture::SetPlayPosition(float fTime)
{
    bool bSeeked = true;
    switch (GetPlayerState()) {
        case PLAYER_STATE_FILE_OPENING:
            m_fSeekToTime = fTime;
            bSeeked = true;
            break;
        case PLAYER_STATE_FILE_OPENED:
            if (!m_bPostOpenCalled) {
                PostOpen();
                m_bPostOpenCalled = true;
            }
            m_fSeekToTime = 0.0f;
            bSeeked = Platform_SetPlayPosition(fTime);
            break;
        case PLAYER_STATE_PLAYING:
        case PLAYER_STATE_PAUSED:
            m_fSeekToTime = 0.0f;
            bSeeked = Platform_SetPlayPosition(fTime);
            break;
        case PLAYER_STATE_COMPLETE:
            m_fSeekToTime = 0.0f;
            bSeeked = Platform_SetPlayPosition(fTime);
            if (bSeeked) {
                m_ePlayerState = PLAYER_STATE_PLAYING;
            }
            break;
        default:
            bSeeked = false;
            break;
    }
    return bSeeked;
}





















































// match: 0x013B9210
bool Asura_VideoToTexture::Play()
{
    bool bRet = true;
    switch (GetPlayerState()) {
        case PLAYER_STATE_UNINITIALISED:
        case PLAYER_STATE_INITIALISED: {




            ASURA_ASSERT(false, "Play called before Open()!");
            bRet = false;
            break;
        }
        case PLAYER_STATE_FILE_OPENING:
            m_bAutoPlay = true;
            m_bAutoPause = false;
            bRet = true;
            break;
        case PLAYER_STATE_FILE_OPENED:
            if (!m_bPostOpenCalled) {
                PostOpen();
                m_bPostOpenCalled = true;
            }
            m_bAutoPlay = false;
            bRet = Platform_Play();
            break;
        case PLAYER_STATE_PAUSED:
            bRet = Platform_Play();
            break;
        case PLAYER_STATE_ERROR:
            bRet = false;
            break;
        default:
            break;
    }
    return bRet;
}

// match: 0x013B93A0
bool Asura_VideoToTexture::Play_Internal()
{
    m_uRealTimeSincePlay = Asura_Timers::GetMSecsSinceStart_Continuous();
    return true;
}

// match: 0x013B9400
bool Asura_VideoToTexture::Pause()
{
    bool bPaused = true;
    switch (GetPlayerState()) {
        case PLAYER_STATE_FILE_OPENING:
            m_bAutoPause = true;
            m_bAutoPlay = false;
            bPaused = true;
            break;
        case PLAYER_STATE_FILE_OPENED:
            if (!m_bPostOpenCalled) {
                PostOpen();
                m_bPostOpenCalled = true;
            }
            m_bAutoPause = false;
            m_fPlayTimeScale = 0.0f;
            bPaused = Platform_Pause();
            break;
        case PLAYER_STATE_PLAYING:
            m_fPlayTimeScale = 0.0f;
            bPaused = Platform_Pause();
            break;
        default:
            bPaused = false;
            break;
    }
    return bPaused;
}

// match: 0x013B9530
bool Asura_VideoToTexture::SetPlaySpeed(float fSpeed)
{
    bool bRet = Platform_SetPlaySpeed(fSpeed);
    if (bRet) {
        m_fPlayTimeScale = fSpeed;
    }
    return bRet;
}

// match: 0x013B95B0
void Asura_VideoToTexture::Update()
{
    if (GetPlayerState() == PLAYER_STATE_DESTROYING) {
        if (this != g_pxVideoToWorkOn) {
            __Asura_OutputToDebugger("[%d] Deleting now after work \"%s\"\n", Asura_Timers::GetMSecsSinceStart_Continuous(), m_xFileName.GetString());
            delete this;
        }
        return;
    }

    if (!m_bPostOpenCalled) {
        if (GetPlayerState() == PLAYER_STATE_FILE_OPENED) {
            PostOpen();
            m_bPostOpenCalled = true;
        }
    }

    if (m_fSeekToTime > 0.0f) {
        if (GetPlayerState() == PLAYER_STATE_FILE_OPENED) {
            Platform_SetPlayPosition(m_fSeekToTime);
            m_fSeekToTime = 0.0f;
        }
    }

    if (m_bAutoPlay) {
        if (GetPlayerState() == PLAYER_STATE_FILE_OPENED) {
            m_bAutoPlay = false;
            Platform_Play();
        }
    }

    if (m_bAutoPause) {
        if (GetPlayerState() == PLAYER_STATE_FILE_OPENED) {
            m_bAutoPause = false;
            m_fPlayTimeScale = 0.0f;
            Platform_Pause();
        }
    }

    if (!m_bSubmixVoicesCreated && m_iSourceVoiceHandle != -1) {
        CreateSubmixVoices();
        m_bSubmixVoicesCreated = true;
    }

    float fPlayTimeScale = m_fPlayTimeScale;
    if (m_bUseGameTimeScale) {
        fPlayTimeScale = Asura_Timers::GetGameTimeScale();
    }

    if (fPlayTimeScale != m_fPlayTimeScale) {
        if (fPlayTimeScale == 0.0f && GetPlayerState() != PLAYER_STATE_PAUSED) {
            Pause();
        } else if (fPlayTimeScale != 0.0f && GetPlayerState() == PLAYER_STATE_PAUSED) {
            Play();
        } else {
            SetPlaySpeed(fPlayTimeScale);
        }
        m_fPlayTimeScale = fPlayTimeScale;
    }

    Platform_Update();
}

// match: 0x013B98D0
void Asura_VideoToTexture::Render()
{
    if (GetPlayerState() == PLAYER_STATE_DESTROYING) {
        return;
    }
    Platform_Render();
}

// match: 0x013B9940
void Asura_VideoToTexture::CreateSpeaker(SpeakerProperty &xSpeakerProperty)
{
    m_xSpeakerPropertyList.Push_Back(xSpeakerProperty);
}

// match: 0x013B99A0
float Asura_VideoToTexture::GetMixerVolume()
{
    return Asura_Sound_Mixer_System::GetMixerVolume(Asura_Sound_Mixer_System::FindChannel(m_uMixerChannel));
}























































































































// match: 0x013B9A10
bool Asura_VideoToTexture::CreateSubmixVoices()
{
    if (!m_xSpeakerPropertyList.Size()) {
        return true;
    }

    if (m_iSourceVoiceHandle == ASURA_INVALID_HANDLE) {



        ASURA_ASSERT(m_iSourceVoiceHandle != ASURA_INVALID_HANDLE, "Invalid source voice");
        return false;
    }

    int *const piVoiceHandles = new int[m_xSpeakerPropertyList.Size()];
    if (piVoiceHandles == NULL) return false;

    Asura_LinkList_ConstIt<SpeakerProperty> xIt(m_xSpeakerPropertyList);

    for (unsigned int uSubVoice = 0; !xIt.Done(); xIt.Next()) {
        SpeakerProperty xProp(*xIt.GetCurrent());
        int iThisSubmix = Asura_Audio_System::CreateSubmixVoice(true, false, 0);
        ASURA_ASSERT(iThisSubmix != ASURA_INVALID_HANDLE, "Can't create submix voice");

        if (iThisSubmix != ASURA_INVALID_HANDLE) {
            Asura_Audio_Voice *const pxVoice = Asura_Audio_System::GetVoice(iThisSubmix);

            ASURA_ASSERT(pxVoice, "Can't find submix voice");
            if (pxVoice != NULL) {
                pxVoice->SetSpeakerMappingType(ASURA_ASM_SPATIAL);
                pxVoice->SetHasPosition(true);
                pxVoice->SetPos(xProp.m_xPosition);
                pxVoice->SetRadii(xProp.m_fInnerRange, xProp.m_fOuterRange);

                m_xSubmixVoices.Push_Back(iThisSubmix);
                piVoiceHandles[uSubVoice++] = iThisSubmix;
            }
        }
    }

    Asura_Audio_Voice *const pxVoice = Asura_Audio_System::GetVoice(m_iSourceVoiceHandle);
    if (pxVoice != NULL) {
        bool bRet = pxVoice->SetSubmixOutputs(piVoiceHandles, m_xSubmixVoices.Size());







        ASURA_ASSERT(bRet, "Unable to SetSubmixOutputs on FMV source voice");
    }

    delete[] piVoiceHandles;
    return true;
}

// match: 0x013B9EF0
bool Asura_VideoToTexture::QueueMixerPreset()
{
    if (GetMixerPreset() && GetMixerPreset() != 0x5C13D641) {
        m_bMixerQueued = Asura_Sound_Mixer_System::QueuePreset(GetMixerPreset(), -1.0f);
    }
    return m_bMixerQueued;
}

// match: 0x013B9FD0
bool Asura_VideoToTexture::UnqueueMixerPreset()
{
    bool bUnqueued = false;
    if (m_bMixerQueued && GetMixerPreset()) {
        bUnqueued = Asura_Sound_Mixer_System::UnqueuePreset(GetMixerPreset(), -1.0f);
        m_bMixerQueued = false;
    }
    return bUnqueued;
}

// match: 0x013BA070
const Asura_String *Asura_VideoToTexture::GetFilename() const
{
    switch (GetPlayerState()) {
        case PLAYER_STATE_FILE_OPENING:
        case PLAYER_STATE_FILE_OPENED:
        case PLAYER_STATE_PLAYING:
        case PLAYER_STATE_PAUSED:
        case PLAYER_STATE_COMPLETE:
            return &m_xFileName;
        default:
            break;
    }
    return NULL;
}

// match: 0x013BA0F0
const Asura_VideoToTexture::VideoInfo *Asura_VideoToTexture::GetVideoInfo() const
{
    switch (GetPlayerState()) {
        case PLAYER_STATE_FILE_OPENED:
        case PLAYER_STATE_PLAYING:
        case PLAYER_STATE_PAUSED:
        case PLAYER_STATE_COMPLETE:
            return &m_xVideoInfo;
        default:
            break;
    }
    return NULL;
}

// match: 0x013BA170
const Asura_VideoToTexture::AudioInfo *Asura_VideoToTexture::GetAudioInfo() const
{
    switch (GetPlayerState()) {
        case PLAYER_STATE_FILE_OPENED:
        case PLAYER_STATE_PLAYING:
        case PLAYER_STATE_PAUSED:
        case PLAYER_STATE_COMPLETE:
            return &m_xAudioInfo;
        default:
            break;
    }
    return NULL;
}

// match: 0x013BA1F0
void Asura_VideoToTexture::RenderDebugInfo()
{
    switch (GetPlayerState()) {
        case PLAYER_STATE_FILE_OPENED:
        case PLAYER_STATE_PLAYING:
        case PLAYER_STATE_PAUSED:
        case PLAYER_STATE_COMPLETE: {
            const unsigned int uARGB = 0xFFFFFF00;
            Asura_Primitive_Render::DrawConsoleText("--------------------------------------------------------------");
            Asura_Primitive_Render::DrawConsoleText(uARGB, "Filename     : %s", m_xFileName.GetString());

            const unsigned int uOneMeg = 0x100000;
            if (s_uTotalMemUsed >= uOneMeg) {
                const float fMeg = static_cast<float>(s_uTotalMemUsed) / 1048576.0f;
                Asura_Primitive_Render::DrawConsoleText(uARGB, "Sys Mem Used : %.2f MB", fMeg);
            } else {
                const float fKilo = static_cast<float>(s_uTotalMemUsed) / 1024.0f;
                Asura_Primitive_Render::DrawConsoleText(uARGB, "Sys Mem Used : %.2f KB", fKilo);
            }

            Asura_String xVideoStr;
            GetVideoInfoString(xVideoStr);
            Asura_String xAudioStr;
            GetAudioInfoString(xAudioStr);
            Asura_String xAudioBufferStr;
            GetAudioBufferInfoString(xAudioBufferStr);

            Asura_Primitive_Render::DrawConsoleText(uARGB, "Video        : %s", xVideoStr.GetString());
            Asura_Primitive_Render::DrawConsoleText(uARGB, "Audio        : %s", xAudioStr.GetString());
            Asura_Primitive_Render::DrawConsoleText(uARGB, "Audio Buffer : %s", xAudioBufferStr.GetString());

            unsigned int uIOUsed = static_cast<unsigned int>(GetIOBufferUsed() * 100.0f);
            Asura_Primitive_Render::DrawConsoleText(uARGB, "IO Buffer    : %d%%", uIOUsed);
            break;
        }
        default:
            break;
    }
}

// match: 0x013BA580
void Asura_VideoToTexture::GetVideoInfoString(Asura_String &xVidStr) const
{
    const VideoInfo *pxVidInfo = GetVideoInfo();
    xVidStr = "";
    if (pxVidInfo != NULL) {
        char xDurationStr[32];
        char xTempStr[100];
        if (pxVidInfo->m_fDuration < 60.0f) {
            Asura_PrintfToBfr(xDurationStr, "%.1f secs", sizeof(xDurationStr), false, pxVidInfo->m_fDuration);
        } else {
            const unsigned int uMins = static_cast<unsigned int>(pxVidInfo->m_fDuration / 60.0f);
            const unsigned int uSecs = static_cast<unsigned int>(pxVidInfo->m_fDuration) % 60;
            Asura_PrintfToBfr(xDurationStr, "%dm %ds", sizeof(xDurationStr), false, uMins, uSecs);
        }

        Asura_PrintfToBfr(xTempStr, "%dx%d, %s, %s, %s", sizeof(xTempStr), false,
            pxVidInfo->m_uWidth, pxVidInfo->m_uHeight, xDurationStr,
            (m_iTextureRTIndex == -1) ? "Full-screen" : "Vid-to-tex",
            (m_eFlags & ASURA_FMV_FLAG_LOOP) ? "Looped" : "Non-looped");
        xVidStr += xTempStr;
    } else {
        xVidStr += "------";
    }
}

// match: 0x013BA840
void Asura_VideoToTexture::GetAudioInfoString(Asura_String &xAudioStr) const
{
    const AudioInfo *pxAudioInfo = GetAudioInfo();
    xAudioStr = "";
    if (pxAudioInfo != NULL) {
        if (m_eFlags & ASURA_FMV_FLAG_NO_SOUND) {
            xAudioStr += "OFF";
        } else if (pxAudioInfo->m_uTotalTracks != 0) {
            char xTempStr[100];
            Asura_PrintfToBfr(xTempStr, "[%d/%d], %.1f KHz, %d-bit, %s, Spkrs [%d/%d]", sizeof(xTempStr), false,
                m_uSoundTrackIndex, pxAudioInfo->m_uTotalTracks,
                static_cast<float>(pxAudioInfo->m_uSampleRate) / 1000.0f,
                pxAudioInfo->m_uBitsPerSample,
                (pxAudioInfo->m_uChannelsNum == 1) ? "Mono" : "Stereo",
                m_xSubmixVoices.Size(), m_xSpeakerPropertyList.Size());
            xAudioStr += xTempStr;
        } else {
            xAudioStr += "NONE";
        }
    } else {
        xAudioStr += "------";
    }
}

// match: 0x013BAA40
unsigned int Asura_VideoToTexture::GetAudioDataRate() const
{
    unsigned int uRate = 0;
    const AudioInfo *pxAudioInfo = GetAudioInfo();
    if (pxAudioInfo != NULL) {
        uRate = pxAudioInfo->m_uChannelsNum * pxAudioInfo->m_uSampleRate * (pxAudioInfo->m_uBitsPerSample >> 3);
    }
    return uRate;
}

// match: 0x013BAAD0
void Asura_VideoToTexture::GetAudioBufferInfoString(Asura_String &xAudioStr)
{
    xAudioStr = "";
    if (m_xSpeakerPropertyList.Size() > 0) {
        char acTempStr[32];
        float fUsed;
        float fCapacity;
        GetAudioBufferInfo(fUsed, fCapacity);
        Asura_PrintfToBfr(acTempStr, "%.1f/%.1f secs", sizeof(acTempStr), true, fUsed, fCapacity);
        xAudioStr += acTempStr;
    } else {
        xAudioStr += "------";
    }
}

// match: 0x013BACA0
void Asura_VideoToTexture::GetInfoStrings(Asura_String (&xInfoStrings)[3])
{
    switch (GetPlayerState()) {
        case PLAYER_STATE_FILE_OPENED:
        case PLAYER_STATE_PLAYING:
        case PLAYER_STATE_PAUSED:
        case PLAYER_STATE_COMPLETE: {
            xInfoStrings[0] = "Filename     : " + m_xFileName;

            const unsigned int uOneMeg = 0x100000;
            const unsigned int uTempStrLen = 80;
            char szTempStr[uTempStrLen];
            if (s_uTotalMemUsed >= uOneMeg) {
                const float fMeg = static_cast<float>(s_uTotalMemUsed) / 1048576.0f;
                Asura_PrintfToBfr(szTempStr, "Sys Mem Used : %.2f MB", uTempStrLen, false, fMeg);
            } else {
                const float fKilo = static_cast<float>(s_uTotalMemUsed) / 1024.0f;
                Asura_PrintfToBfr(szTempStr, "Sys Mem Used : %.2f KB", uTempStrLen, false, fKilo);
            }
            xInfoStrings[1] = Asura_String(szTempStr);

            szTempStr[0] = '\0';
            const VideoInfo *pxVidInfo = GetVideoInfo();
            if (pxVidInfo != NULL) {
                if (pxVidInfo->m_fDuration < 60.0f) {
                    Asura_PrintfToBfr(szTempStr, "VIDEO        : %dx%d, %.2f secs", uTempStrLen, false, pxVidInfo->m_uWidth, pxVidInfo->m_uHeight, pxVidInfo->m_fDuration);
                } else {
                    const unsigned int uMins = static_cast<unsigned int>(pxVidInfo->m_fDuration / 60.0f);
                    const unsigned int uSecs = static_cast<unsigned int>(pxVidInfo->m_fDuration) % 60;
                    Asura_PrintfToBfr(szTempStr, "VIDEO        : %dx%d, %dm %ds", uTempStrLen, false, pxVidInfo->m_uWidth, pxVidInfo->m_uHeight, uMins, uSecs);
                }
            }
            xInfoStrings[2] = Asura_String(szTempStr);
            break;
        }
        default:
            break;
    }
}

// match: 0x013BB0A0
void Asura_VideoToTexture::GetCodecVersionString(Asura_String &xCodecStr)
{
    Platform_GetCodecVersionString(xCodecStr);
}

// match: 0x013BB0F0
void Asura_VideoToTexture::ThreadFunc_DoWork(void *pContext, unsigned int /*uDataSize*/)
{
    Asura_VideoToTexture *pxThisVid = static_cast<Asura_VideoToTexture *>(pContext);
    Asura_CPUProfile_Renderer::SetName(38, "Video-to-texture");
    Asura_CPUProfile_Renderer::StartProfile(38);
    if (pxThisVid != NULL) {
        s_xVideoThreadWorkingMutex.Lock();
        if (pxThisVid->GetPlayerState() != PLAYER_STATE_DESTROYING) {
            g_pxVideoToWorkOn = pxThisVid;
            pxThisVid->Platform_VideoThreadDoWork();
        }
        s_xVideoThreadWorkingMutex.Unlock();
    }
    g_pxVideoToWorkOn = NULL;
    Asura_CPUProfile_Renderer::StopProfile(38);
}

























































































































































// match: 0x013BB1C0
bool Asura_VideoToTexture::VideoThreadQueueWork(Asura_VideoToTexture *pxWork)
{
    bool bQueued = false;
    if (s_xFMVWorkQueue.TryToAddToQueue(ThreadFunc_DoWork, pxWork, sizeof(Asura_VideoToTexture))) {
        bQueued = true;
    } else {




        ASURA_ASSERT(false, "FMV worker thread already doing work!");
    }
    return bQueued;
}

// match: 0x013BB2A0
bool Asura_VideoToTexture::ObjectTestWorkingMutexLock(Asura_VideoToTexture *pxWorkTest)
{
    bool bLocked = false;
    if (g_pxVideoToWorkOn == pxWorkTest) {
        s_xVideoThreadWorkingMutex.Lock();
        bLocked = true;
    }
    return bLocked;
}

// match: 0x013BB310
void Asura_VideoToTexture::WorkingMutexUnlock()
{
    s_xVideoThreadWorkingMutex.Unlock();
}

// match: 0x013BB360
const Asura_String *Asura_VideoToTexture::GetTextureRTName() const
{
    return Asura_Texture_Management::GetTextureName(m_iTextureRTIndex);
}
