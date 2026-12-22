#pragma once

#include "Collections/Deprecated/Asura_LinkList.h"
#include "Rendering/Asura_Overlay_Quad.h"
#include "Core/Asura_Multithread.h"
#include "Core/Asura_Timers.h"
class Asura_Mutex;
class Asura_ProducerConsumerQueue;
class Asura_String;


























// vtable: 0x019B994C
class Asura_VideoToTexture {
public:
    enum ASURA_FMV_FLAGS {
        ASURA_FMV_FLAG_DEFAULT = 0,
        ASURA_FMV_FLAG_LOOP = 1,
        ASURA_FMV_FLAG_NO_SOUND = 2,
        ASURA_FMV_FLAG_ALPHA = 4,
    };
    enum PLAYER_STATE {
        PLAYER_STATE_UNINITIALISED = 0,
        PLAYER_STATE_INITIALISED = 1,
        PLAYER_STATE_FILE_OPENING = 2,
        PLAYER_STATE_FILE_OPENED = 3,
        PLAYER_STATE_PLAYING = 4,
        PLAYER_STATE_PAUSED = 5,
        PLAYER_STATE_COMPLETE = 6,
        PLAYER_STATE_DESTROYING = 7,
        PLAYER_STATE_ERROR = 8,
    };
    enum RENDER_OPTION {
        RENDER_OPTION_STRETCH_TO_FIT = 0,
        RENDER_OPTION_LETTERBOX = 1,
        RENDER_OPTION_CROP = 2,
    };
    struct VideoInfo;
    struct AudioInfo;
    struct SpeakerProperty;
    struct VideoInfo {
        /* 0x0000 */ unsigned int m_uWidth;
        /* 0x0004 */ unsigned int m_uHeight;
        /* 0x0008 */ float m_fDuration;
    };
    struct AudioInfo {
        /* 0x0000 */ unsigned int m_uChannelsNum;
        /* 0x0004 */ unsigned int m_uSampleRate;
        /* 0x0008 */ unsigned int m_uBitsPerSample;
        /* 0x000C */ unsigned int m_uTotalTracks;
    };
    struct SpeakerProperty {
        /* 0x0000 */ Asura_Vector_3 m_xPosition;
        /* 0x000C */ float m_fInnerRange;
        /* 0x0010 */ float m_fOuterRange;
    };
    typedef void (__cdecl *PREOPEN_CB_FN)(const char *, unsigned int &, bool, unsigned int &);
    typedef void (__cdecl *RENDER_SUBTITLE_CB_FN)(unsigned int, float);
    static void SetPreOpenCallback(void (__cdecl *)(const char *, unsigned int &, bool, unsigned int &));







    // match: 0x013B89E0
    static PREOPEN_CB_FN GetPreOpenCallback() { return s_pfnPreOpenCB; }



    static void GetCodecVersionString(Asura_String &xCodecStr);
    static bool ObjectTestWorkingMutexLock(Asura_VideoToTexture *pxWorkTest);
    static void WorkingMutexUnlock();
    Asura_VideoToTexture();
    bool Open(const char *szFilename, const int iTextureRTIndex, unsigned int uSoundTrackIndex);
    bool Open(void *pPreBufferedData, unsigned int uPreBufferedDataSize, const int iTextureRTIndex, unsigned int uSoundTrackIndex);
    bool Play();
    bool Pause();
    void Update();
    void Render();
    void Destroy(bool bForce);


















    // match: 0x00F364D0
    Asura_VideoToTexture::PLAYER_STATE GetPlayerState() const { return m_ePlayerState; }




    // match: 0x013B8A20
    int GetTextureRTIndex() const { return m_iTextureRTIndex; }




    const Asura_String *GetTextureRTName() const;
    Asura_VideoToTexture::ASURA_FMV_FLAGS GetPlayFlags() const;





    // match: 0x00F356B0
    void SetPlayFlags(Asura_VideoToTexture::ASURA_FMV_FLAGS eFlags) { m_eFlags = eFlags; }



    Asura_VideoToTexture::RENDER_OPTION GetRenderOption() const;

    // match: 0x013B7540
    // Asura_VideoToTexture::SetRenderOption
    void SetRenderOption(Asura_VideoToTexture::RENDER_OPTION eRenderOption)
    {
        m_eRenderOption = eRenderOption;
    }



    const Asura_String *GetFilename() const;


    // match: 0x013BC710
    // Asura_VideoToTexture::GetStrippedFilenameHash
    unsigned int GetStrippedFilenameHash() const
    {
        return m_uStrippedFilenameHash;
    }

    static void SetSubtitleCallback(void (__cdecl *)(unsigned int, float));


    // match: 0x013BC750
    // Asura_VideoToTexture::GetSubtitleCallback
    static RENDER_SUBTITLE_CB_FN GetSubtitleCallback()
    {
        return s_pfnRenderSubtitleCB;
    }

    // match: 0x00F83120
    void SetUseGameTimeScale(bool bUseGameTimeScale) { m_bUseGameTimeScale = bUseGameTimeScale; }
    bool SetPlaySpeed(float fSpeed);
    // match: 0x00F38840
    float GetPlayedTimeInSeconds() { return Platform_GetPlayedTimeInSeconds(); }
    bool SetPlayPosition(float fTime);
    int GetSourceVoiceHandle() const;
    unsigned int GetSoundTrackIndex() const;
    unsigned int GetMixerChannel() const;
    // match: 0x00F35700
    void SetMixerChannel(unsigned int uMixerChannelHash) { m_uMixerChannel = uMixerChannelHash; }
    // match: 0x013B9F90
    unsigned int GetMixerPreset() const { return m_uMixerPreset; }
    // match: 0x00F35750
    void SetMixerPreset(unsigned int uMixerPresetHash) { m_uMixerPreset = uMixerPresetHash; }
    void CreateSpeaker(Asura_VideoToTexture::SpeakerProperty &xSpeakerProperty);
    Asura_LinkList<Asura_VideoToTexture::SpeakerProperty> &GetSpeakerPropertyList();
    const Asura_VideoToTexture::VideoInfo *GetVideoInfo() const;
    void GetVideoInfoString(Asura_String &xVidStr) const;
    const Asura_VideoToTexture::AudioInfo *GetAudioInfo() const;
    void GetAudioInfoString(Asura_String &xAudioStr) const;
    unsigned int GetAudioDataRate() const;
    void GetAudioBufferInfoString(Asura_String &xAudioStr);
    const Asura_Overlay_Quad &GetOverlayQuad() const;
    void RenderDebugInfo();
    bool GetSRGB() const;
    // match: 0x00F83170
    void SetSRGB(bool bSRGB) { m_bSRGB = bSRGB; }
    // match: 0x013BA530
    float GetIOBufferUsed() const { return Platform_GetIOBufferUsed(); }
    // match: 0x013BAC40
    void GetAudioBufferInfo(float &fUsed, float &fCapacity) { Platform_GetAudioBufferInfo(fUsed, fCapacity); }
    float GetTimeElapsedSinceOpen();
    void EnableAudioVideoSync(bool);
    bool IsAudioVideoSynced() const;
    unsigned int GetAverageBitrate();
    static unsigned int s_uTotalMemUsed;
    static unsigned int s_uTotalVidMemUsed;
    static unsigned int s_uRefCount;
    static const float s_fSyncTolerance;
    static const float s_fAudioBufferMin;
    static const float s_fAudioBufferMax;
    static const unsigned int s_uMaxFrameSkipCount;
private:
    static void Platform_GetCodecVersionString(Asura_String &xCodecStr);
    static bool VideoThreadQueueWork(Asura_VideoToTexture *pxWork);
    static void ThreadFunc_DoWork(void *pContext, unsigned int uDataSize);
    static void (__cdecl *s_pfnPreOpenCB)(const char *, unsigned int &, bool, unsigned int &);
    static void (__cdecl *s_pfnRenderSubtitleCB)(unsigned int, float);
    static Asura_ProducerConsumerQueue s_xFMVWorkQueue;
    static Asura_Mutex s_xVideoThreadWorkingMutex;
    virtual ~Asura_VideoToTexture(); // vtable +0x00
    bool Open_Internal(const char *szFilename, void *pPreBufferedData, unsigned int uPreBufferedDataSize, const int iTextureRTIndex, unsigned int uSoundTrackIndex);
    void PostOpen();
    bool Play_Internal();
    float GetMixerVolume();
    bool CreateSubmixVoices();
    bool QueueMixerPreset();
    bool UnqueueMixerPreset();
    bool Platform_Initialise();
    void Platform_Update();
    void Platform_Render();
    void Platform_Shutdown();
    bool Platform_Open(const char *, void *, unsigned int, int, unsigned int);
    bool Platform_Play();
    bool Platform_Pause();
    bool Platform_SetPlaySpeed(float fSpeed);
    float Platform_GetPlayedTimeInSeconds();
    void Platform_Destroy();
    void Platform_PostOpen();
    bool Platform_SetPlayPosition(float fTime);
    void Platform_VideoThreadDoWork();
    float Platform_GetIOBufferUsed() const;
    void Platform_GetAudioBufferInfo(float &fUsed, float &fCapacity);
    unsigned int Platform_GetAverageBitrate();
    static const float s_fMinEyefinityAspectRatio;
    static const unsigned int s_uDebugStringCount;
    void GetInfoStrings(Asura_String (&xInfoStrings)[3]);
    /* 0x0004 */ int m_iTextureRTIndex;
    /* 0x0008 */ void *m_pPlatformData;
    /* 0x000C */ Asura_VideoToTexture::ASURA_FMV_FLAGS m_eFlags;
    /* 0x0010 */ Asura_VideoToTexture::PLAYER_STATE m_ePlayerState;
    /* 0x0014 */ Asura_Overlay_Quad m_xVideoQuad;
    /* 0x0074 */ Asura_VideoToTexture::RENDER_OPTION m_eRenderOption;
    /* 0x0078 */ bool m_bUseGameTimeScale;
    /* 0x007C */ float m_fPlayTimeScale;
    /* 0x0080 */ Asura_LinkList<Asura_VideoToTexture::SpeakerProperty> m_xSpeakerPropertyList;
    /* 0x008C */ int m_iSourceVoiceHandle;
    /* 0x0090 */ Asura_LinkList<int> m_xSubmixVoices;
    /* 0x009C */ bool m_bSubmixVoicesCreated;
    /* 0x00A0 */ unsigned int m_uRealTimeSinceOpen;
    /* 0x00A4 */ unsigned int m_uRealTimeSincePlay;
    /* 0x00A8 */ bool m_bAutoPlay;
    /* 0x00A9 */ bool m_bAutoPause;
    /* 0x00AA */ bool m_bPostOpenCalled;
    /* 0x00AB */ bool m_bSRGB;
    /* 0x00AC */ bool m_bAudioVideoSync;
    /* 0x00B0 */ float m_fSeekToTime;
    /* 0x00B4 */ Asura_String m_xFileName;
    /* 0x00C0 */ unsigned int m_uStrippedFilenameHash;
    /* 0x00C4 */ Asura_VideoToTexture::VideoInfo m_xVideoInfo;
    /* 0x00D0 */ Asura_VideoToTexture::AudioInfo m_xAudioInfo;
    /* 0x00E0 */ unsigned int m_uSoundTrackIndex;
    /* 0x00E4 */ Asura_String m_xInfoStr[3];
    /* 0x0108 */ unsigned int m_uMixerChannel;
    /* 0x010C */ unsigned int m_uMixerPreset;
    /* 0x0110 */ bool m_bMixerQueued;
};
