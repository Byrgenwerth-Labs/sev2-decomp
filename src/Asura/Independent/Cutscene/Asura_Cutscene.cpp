#include "Cutscene/Asura_Cutscene.h"
#include "Cutscene/Asura_Cutscene_Actor.h"
#include "Cutscene/Asura_Cutscene_Event.h"
#include "Cutscene/Asura_Cutscene_System.h"
#include "Sound/Asura_Audio_System.h"
#include "Sound/Asura_Audio_Voice.h"
#include "Sound/Asura_Audio_Systems_Manager.h"
#include "Sound/Asura_Sound_Mixer.h"
#include "Sound/Asura_StreamingBackgroundSound_System.h"
#include "Core/Asura_Handle.h"
#include "Core/Asura_HashedLocalisedText.h"
#include "Core/Asura_Timers.h"
#include "Core/Asura_Multithread.h"
#include "Rendering/Asura_Render.h"
#include "Rendering/Asura_Font_System.h"
#include "Camera/Asura_Camera.h"
#include "Network/Asura_Network.h"
#include "GUIMenu/Asura_GUIMenu_System.h"
#include "Interface/Asura_CommandConsole.h"
#include "Debugging/Asura_Assert.h"
#include "Core/Asura_Maths.h"


// data: 0x0193CFB8
static const float fASURA_DEFAULT_SUBTITLE_FADE_TIME = 0.25f;
// data: 0x01A2D0A8
static float dbg_fCutsceneForceFrameTime = -1.0f;
// data: 0x01A2D0AC
static float dbg_fMinSubtitleRectHeight = 0.125f;
// data: 0x01B9A8D4
bool Asura_Cutscene::ToolsPlayback = false;

















// match: 0x00D277F0
Asura_Cutscene::Asura_Cutscene(const Asura_String &name)
    : SkinNames(true), SkinFileNames(true), AnimationNames(true), AnimationFileNames(true)
{
    CutsceneName = name;
    CutsceneDirectory = "";

    NumberOfActors = 0;
    Actors = NULL;
    NumberOfEvents = 0;
    Events = NULL;
    UseSoundTrack = false;
    Playing = false;
    m_bHasEverPlayed = false;
    Timer = 0.0f;
    m_bHadAnUpdate = false;
    m_bSkipNextUpdate = false;
    m_uSkipNextUpdateFrameStamp = 0u;
    m_fCutsceneStartTime = 0.0f;
    CutsceneEndTime = 0.0f;
    m_iCutsceneFlags = 0x204;




    m_uSubtitleHash = 0u;
    m_fSubtitleStartTime = 0.0f;
    m_fSubtitleEndTime = 0.0f;
    m_bWaitingForSoundTrack = false;
    m_bAdvancingToTime = false;
    m_bSkipMessagesAfterLoad = false;
    m_uEnabledEvents = 0xFFFFFFFF;
    m_fSoundTrackVolume = 1.0f;
    m_pxActiveCamera = NULL;
    m_iNumberOfCameras = -1;
    m_bIsControllingCamera = false;
    m_fInitialNearClip = -1.0f;
    m_fInitialFarClip = -1.0f;
    m_fAudioStartTime = 0.0f;

    SoundTrackHandle = ASURA_INVALID_HANDLE;

    PlaysOnServer = false;





    m_uGuid = ASURA_GUID_UNREGISTERED;

    m_uLightSets = 0xFFFFFFFF;
    m_uMixerPreset = 0u;
    m_uMixerPresetUsed = 0u;

    Position.Zero();

    m_pxProfileData = NULL;

    m_xCoarseBoundingBox.Zero();












}








































































































// match: 0x00D27ED0
Asura_Cutscene::~Asura_Cutscene()
{
    if (Playing) { Finish(); }

    if (m_pxProfileData != NULL) { delete m_pxProfileData; }
    int i;

    for (i = 0; i < NumberOfActors; ++i) {

        delete Actors[i];
        Actors[i] = NULL;
    }
    delete[] Actors;
    Actors = NULL;
    NumberOfActors = 0;

    for (i = 0; i < NumberOfEvents; ++i) {

        delete Events[i];
        Events[i] = NULL;
    }
    delete[] Events;
    Events = NULL;
    NumberOfEvents = 0;
}
// match: 0x00D28250
Asura_Cutscene *Asura_Cutscene::AllocateCutscene(int iCutsceneType, const Asura_String &xName)
{
    Asura_Cutscene *pxCutscene = Project_AllocateCutscene(iCutsceneType, xName);
    if (pxCutscene == NULL) {

        switch (iCutsceneType) {
        case ACT_StandardCutscene:

            pxCutscene = new Asura_Cutscene(xName);
            break;
        default:
            ASURA_ASSERT(0, "Unknown cutscene type");
        }
    }

    return pxCutscene;
}
// match: 0x00D283A0
void Asura_Cutscene::PreDestructionCleanup()
{
    for (int i = 0; i < NumberOfActors; ++i) {

        Actors[i]->PreDestructionCleanup();
    }
    for (int i = 0; i < NumberOfEvents; ++i) {

        Events[i]->PreDestructionCleanup(this);
    }

}


// match: 0x00D284A0
void Asura_Cutscene::Initialise(bool bDoInitialUpdate)
{
    if (Playing) {

        Finish();
    }

    Timer = 0.0f;
    Playing = true;
    m_bHasEverPlayed = true;
    m_bHadAnUpdate = false;
    m_bSkipNextUpdate = false;
    m_uSubtitleHash = 0u;
    m_fSubtitleEndTime = 0.0f;
    m_pxActiveCamera = NULL;
    m_bSkipMessagesAfterLoad = false;
    m_fInitialNearClip = -1.0f;
    m_fInitialFarClip = -1.0f;


    int i;
    for (i = 0; i < NumberOfActors; ++i) {

        Actors[i]->Initialise();
    }

    for (i = 0; i < NumberOfActors; ++i) {



        Actors[i]->InitialiseAttachments();
    }

    if (ControlsCamera()) {

        Asura_Render::SetCutsceneHasCameraControl(true);
        m_bIsControllingCamera = true;
    }

    if (m_iCutsceneFlags & 1) {


        CutsceneEndTime = 0.0f;
        for (i = 0; i < NumberOfActors; ++i) {

            float fTime = Actors[i]->GetLastPointTime();
            if (fTime > CutsceneEndTime) { CutsceneEndTime = fTime; }
        }

    }

    for (i = 0; i < NumberOfEvents; ++i) {

        Events[i]->Initialise();
    }

    SetMixerPreset(m_uMixerPreset);





    if (ShouldUseSoundTrack()) {

        if ((m_iCutsceneFlags & 0x800) == 0) {

            if (CutsceneSoundTrackIsExclusive()) {



                Asura_StreamingBackgroundSound_System::StopAll();
            }
        }



        Asura_Cutscene_System::SetCutscenePlayingSoundTrack(this, true);

        char szSoundName[256];
        LocaliseSoundName(SoundTrackName.GetString(), szSoundName, sizeof(szSoundName));

        SoundTrackHandle = Asura_Audio_System::CreateStreamingVoice(Asura_GetHashID(szSoundName), false, false, m_fAudioStartTime, 0u);

        if (SoundTrackHandle != ASURA_INVALID_HANDLE) {

            UpdateVolume(true);

            Asura_Audio_Voice *const pxVoice = Asura_Audio_System::GetVoice(SoundTrackHandle);
            if (pxVoice != NULL) {

                const Asura_Sound_Mixer_Channel *pxMixer = Asura_Sound_Mixer_System::FindChannel(Asura_Sound_Mixer_System::GetCutsceneChannel());
                if (pxMixer == NULL) {

                    pxMixer = Asura_Sound_Mixer_System::FindChannel(0xBF8D2A62);
                }
                pxVoice->SetPitchUsesTimescale(!Asura_Sound_Mixer_System::IsIgnoreGameSpeedPitch(pxMixer));
                pxVoice->SetMasterDSPWetDry(Asura_Sound_Mixer_System::GetMixerMasterDSPWetDryMix(pxMixer));




                if (pxVoice->IsPreparing()) {

                    const float fMaxWait = 1.0f;
                    const float fTime = Asura_Timers::GetLocalUnscaledTime();
                    while (pxVoice->IsPreparing() && Asura_Timers::GetLocalUnscaledTime() - fTime < fMaxWait) {

                        Asura_Audio_Systems_Manager::Update(0x1000000);
                        Asura_Thread_System::YieldCurrentThread();
                    }
                }

                if (ShouldPauseSoundTrackUntilFirstFrame()) {

                    m_bWaitingForSoundTrack = true;
                }
                else {

                    pxVoice->Start();
                }
            }

            if (m_iCutsceneFlags & 0x1000) {




                float fSoundTrackLength = 0.0f;

                if (fSoundTrackLength > 0.0f) {

                    SetCutsceneEndTimeFromRealTimeDuration(fSoundTrackLength);
                }
            }
        }
        else {


            ASURA_ASSERTF(false, "Failed to find soundtrack '%s' for cutscene '%s'.", szSoundName, GetName().GetString());
        }
    }



    if (m_fCutsceneStartTime != 0.0f) {

        AdvanceToTime(m_fCutsceneStartTime);
    }
    else if (bDoInitialUpdate) {

        Update(-1.0f);
        m_bSkipNextUpdate = true;
        m_uSkipNextUpdateFrameStamp = Asura_Timers::GetFrameNumber();
    }

    Asura_Cutscene_System::CutsceneStarted(this);
























}
// match: 0x00D28D30
void Asura_Cutscene::Finish()
{
    if (!Playing) { return; }

    Playing = false;

    int i;
    for (i = 0; i < NumberOfEvents; ++i) {

        Events[i]->Finish();
    }
    for (i = 0; i < NumberOfActors; ++i) {

        Actors[i]->Finish();
    }


    Asura_Cutscene_System::SetCutscenePlayingSoundTrack(this, false);

    if (ShouldUseSoundTrack()) {

        if (SoundTrackHandle != ASURA_INVALID_HANDLE) {

            Asura_Audio_System::DestroyVoice(SoundTrackHandle);
            SoundTrackHandle = ASURA_INVALID_HANDLE;
        }
    }











    SetMixerPreset(0u);


    UpdateClipPlanes(-1.0f, -1.0f);

    if (ControlsCamera()) {

        Asura_Render::SetCutsceneHasCameraControl(false);
    }
    m_bIsControllingCamera = false;


    Asura_Cutscene_System::CutsceneFinished(this);

    if (m_pxProfileData != NULL && m_pxProfileData->bProfiling) {


        float fAvgFPS = m_pxProfileData->uNumSamples ? m_pxProfileData->fFPSSum / m_pxProfileData->uNumSamples : 0.0f;








        Asura_CommandConsole::Printf("Cutscene '%s' finished. Average FPS: %.1f. Min FPS: %.1f. Max tris: %u. Avg tris: %u.", CutsceneName.GetString(), Asura_Maths::FtoD(fAvgFPS), Asura_Maths::FtoD(m_pxProfileData->fMinFPS), m_pxProfileData->uMaxTris, m_pxProfileData->uTotalTris / Asura_Maths::Max(1u, m_pxProfileData->uNumSamples));









        m_pxProfileData->bProfiling = false;
    }













}

// match: 0x00D29120
void Asura_Cutscene::PerformEndOfCutsceneTasks()
{






    if (Asura_Network::IsServer() && !m_bSkipMessagesAfterLoad) {

        m_xEndCutsceneMessageBlock.SendMessages(m_uGuid, 0.0f);
    }

}



// match: 0x00D291B0
void Asura_Cutscene::Update(float fFrameTime)
{
    if (m_bSkipNextUpdate) {


        m_bSkipNextUpdate = false;
        if (m_uSkipNextUpdateFrameStamp == Asura_Timers::GetFrameNumber()) {

            ASURA_ASSERT(fFrameTime<=0, "Not really expecting to skip cutscene updates that are called with a non-default frame time.");
            return;
        }
    }


    if (SoundTrackHandle != ASURA_INVALID_HANDLE && m_bWaitingForSoundTrack && !m_bAdvancingToTime) {







        if (m_bHadAnUpdate) {

            Asura_Audio_Voice *const pxVoice = Asura_Audio_System::GetVoice(SoundTrackHandle);
            if (pxVoice != NULL) {

                if (!pxVoice->IsPreparing()) {

                    pxVoice->Start();
                    m_bWaitingForSoundTrack = false;
                }

            } else {


                SoundTrackHandle = ASURA_INVALID_HANDLE;
                m_bWaitingForSoundTrack = false;
            }
        }



        if (!ToolsPlayback) {

            fFrameTime = 0.0f;
        }
    }

    if (SoundTrackHandle != ASURA_INVALID_HANDLE) {

        UpdateVolume(false);
    }

    if (dbg_fCutsceneForceFrameTime >= 0.0f && !m_bWaitingForSoundTrack) {

        fFrameTime = dbg_fCutsceneForceFrameTime;
    }

    ASURA_ASSERT(Playing, "");


    if ((m_iCutsceneFlags & 2) == 0) {

        if (CutsceneEndTime != 0.0f && Timer == CutsceneEndTime && !ToolsPlayback) {





            Finish();

            PerformEndOfCutsceneTasks();

            return;
        }
    }


    if (fFrameTime < 0.0f) {

        if (m_iCutsceneFlags & 0x10000) {


            if ((m_iCutsceneFlags & 0x20000) && Asura_GUIMenu_System::ShouldPause()) {

                fFrameTime = 0.0f;

            } else {

                fFrameTime = Asura_Timers::GetFrameTime();
            }

        } else {


            fFrameTime = Asura_Timers::GetGameTimeSlice();
        }
    }


    Timer += fFrameTime;

    if (CutsceneEndTime != 0.0f && Timer >= CutsceneEndTime) {

        if (m_iCutsceneFlags & 2) {


            float fLoopPoint = (m_iCutsceneFlags & 0x8000) ? m_fCutsceneStartTime : 0.0f;
            float fCutsceneLength = CutsceneEndTime - fLoopPoint;

            if (fCutsceneLength > 0.0f) {

                Timer = Asura_Maths::FloatMod(Timer - fLoopPoint, fCutsceneLength);
                Timer += fLoopPoint;
                Timer = Asura_Maths::ClampToRange<float>(Timer, fLoopPoint, CutsceneEndTime);

            } else {

                Timer = fLoopPoint;
            }


            fFrameTime = Timer;



            float fStartTimeCopy = m_fCutsceneStartTime;
            m_fCutsceneStartTime = 0.0f;
            Finish();

            Initialise(false);
            m_fCutsceneStartTime = fStartTimeCopy;

            Timer = fFrameTime;
        }
        else {


            fFrameTime -= Timer - CutsceneEndTime;
            if (fFrameTime < 0.0f) { fFrameTime = 0.0f; }
            Timer = CutsceneEndTime;
        }
    }



    for (int i = 0; i < NumberOfEvents; ++i) {

        Events[i]->Update(this);
    }

    unsigned int uNumBBs = 0;

    for (int i = 0; i < NumberOfActors; ++i) {

        Asura_Cutscene_Actor *pxActor = Actors[i];

        if (pxActor != NULL) {




            pxActor->Update(fFrameTime);
            Asura_Bounding_Box xActorAABB;

            if (pxActor->GetCoarseBoundingBox(xActorAABB)) {

                if (uNumBBs == 0) {

                    m_xCoarseBoundingBox = xActorAABB;

                } else {

                    m_xCoarseBoundingBox.Set(xActorAABB);
                }

                ++uNumBBs;
            }
        }
    }

    if (m_pxProfileData != NULL && m_pxProfileData->bProfiling) {

        unsigned int uTris = Asura_Render::GetNumberOfTrianglesRendered();

        m_pxProfileData->uTotalTris += uTris;

        if (uTris > m_pxProfileData->uMaxTris) {

            m_pxProfileData->uMaxTris = uTris;
        }

        const float fFPS = Asura_Timers::GetFrameRate();

        if (m_pxProfileData->fMinFPS > fFPS) {

            m_pxProfileData->fMinFPS = fFPS;
        }

        m_pxProfileData->fFPSSum += fFPS;

        ++m_pxProfileData->uNumSamples;
    }

    m_bHadAnUpdate = true;
}
// match: 0x00D29D30
void Asura_Cutscene::AdvanceToTime(float time)
{
    ASURA_ASSERT(Playing, "cannot advance to time in cutscene that's not playing.");
    if (!Playing) return;

    ASURA_ASSERT(time>=0, "");
    if (Timer > time) {

        Finish();
        Initialise(false);
    }
    m_bAdvancingToTime = true;
    Update(time - Timer);

    if (m_bSkipMessagesAfterLoad) {


        Update(0.0f);
    }

    m_bAdvancingToTime = false;
}
// match: 0x00D29F30
void Asura_Cutscene::SkipToEndOfCutscene()
{
    if (Playing) {


        if (CutsceneEndTime != 0.0f && (m_iCutsceneFlags & 2) == 0) {



            AdvanceToTime(CutsceneEndTime + 1.0f);

            if (Playing) {



                Update(-1.0f);
            }

        } else {


            Finish();

            if (!ToolsPlayback) {

                PerformEndOfCutsceneTasks();
            }
        }
    }
}
// match: 0x00D2A060
void Asura_Cutscene::Render()
{
    if (!Playing) return;

    ASURA_ASSERT(m_bHadAnUpdate, "Cutscene being rendered without having at least one Update()");

    int i;
    for (i = 0; i < NumberOfActors; ++i) {

        Actors[i]->Render();
    }



    for (i = 0; i < NumberOfEvents; ++i) {

        Events[i]->Render(this);
    }

}
// match: 0x00D2A1C0
void Asura_Cutscene::SetTexturePriority()
{


    if (!Playing) { return; }

    for (int i = 0; i < NumberOfActors; ++i) {

        Actors[i]->SetTexturePriority();
    }
}
// match: 0x00D2A280
void Asura_Cutscene::RenderShadows()
{
    if (!Playing) { return; }

    for (int i = 0; i < NumberOfActors; ++i) {

        Actors[i]->RenderShadow();
    }
}
// match: 0x00D2A340
void Asura_Cutscene::SetSubtitle(unsigned int uTextHash, float fEndTime)
{
    m_uSubtitleHash = uTextHash;
    m_fSubtitleStartTime = Timer;
    m_fSubtitleEndTime = fEndTime;
}
// match: 0x00D2A3B0
void Asura_Cutscene::RenderSubtitles()
{

    if (m_uSubtitleHash == 0u) { return; }

    if (Timer > m_fSubtitleEndTime) { return; }





    const wchar_t *wszText = Asura_HashedLocalisedText::GetString(0x25C2AF8A, m_uSubtitleHash);
    if (wszText == NULL) { return; }


    float fTimeFromEnd = Asura_Maths::Min<float>(Timer - m_fSubtitleStartTime, m_fSubtitleEndTime - Timer);
    float fAlpha = Asura_Maths::Min<float>(1.0f, fTimeFromEnd / fASURA_DEFAULT_SUBTITLE_FADE_TIME);

    RenderSubtitle(wszText, fAlpha);
}


// match: 0x00D2A540
void Asura_Cutscene::GetSubtitleRect(Asura_Bounding_Rectangle &xRect)
{
    xRect.MinX = 0.06f;
    xRect.MaxX = 0.94f;


    xRect.MinY = Asura_Maths::Min<float>(1.0f - dbg_fMinSubtitleRectHeight, 1.0f - Asura_Cutscene_System::GetWidescreenBarHeight());
    xRect.MaxY = 1.0f;
}

// match: 0x00D2A610
void Asura_Cutscene::RenderSubtitle(const wchar_t *wszText, float fAlpha) const
{
    Asura_Bounding_Rectangle xRect;
    GetSubtitleRect(xRect);

    Asura_Font_System::SetFont(Asura_Cutscene_System::GetSubtitleFontIndex());

    unsigned int uColour = 0xFFFFFF;
    uColour = (Asura_Maths::FloatToInt(fAlpha * 255.0f) << 24) | uColour;



    Asura_Font_System::Print(xRect, 0.0f, 0.0f, 0.75f, 0.9f, uColour, 197u, wszText);
}









































































































































































































































// match: 0x00D2A800
void Asura_Cutscene::SetProfiling(bool bProfiling)
{

    if (bProfiling && !Asura_Network::IsClient()) {

        ASURA_ASSERT(false, "Shouldn't be activating cutscene profiling on server-only machines.");
        bProfiling = false;
    }

    if (bProfiling) {

        if (m_pxProfileData == NULL) {

            m_pxProfileData = new ProfileData;
        }

        if (m_pxProfileData != NULL) {

            m_pxProfileData->bProfiling = true;
            m_pxProfileData->uTotalTris = 0u;
            m_pxProfileData->uMaxTris = 0u;
            m_pxProfileData->fMinFPS = LargeFloat;
            m_pxProfileData->fFPSSum = 0.0f;
            m_pxProfileData->uNumSamples = 0u;
        }
    }
    else if (m_pxProfileData != NULL) {

        m_pxProfileData->bProfiling = false;
    }
}
// match: 0x00D2A9D0
void Asura_Cutscene::ResetEventsForActor(Asura_Cutscene_Actor *pxActor)
{
    for (int i = 0; i < NumberOfEvents; ++i) {

        if (Events[i]->m_pxTargetActor == pxActor) {

            Events[i]->Finish();
            Events[i]->Initialise();
            Events[i]->m_fNextTriggerTime += Timer;
        }
    }
}






















// match: 0x00D2AB00
bool Asura_Cutscene::ControlsCamera() const
{
    if (m_iCutsceneFlags & 0x2000) { return false; }
    return 0u < GetNumberOfCameras();
}
// match: 0x00D2AB70
bool Asura_Cutscene::WouldCutsceneBePlayingAtThisTime(float fTimer) const
{
    if (CutsceneEndTime == 0.0f) { return true; }
    if ((m_iCutsceneFlags & 2) != 0) { return true; }
    return CutsceneEndTime > fTimer;
}

// match: 0x00D2AC10
void Asura_Cutscene::SendAllMessages()
{

    for (int i = 0; i < NumberOfEvents; ++i) {

        if (Events[i]->m_iType == ACET_Trigger) {

            if (!Events[i]->ShouldSkipWhenAdvancingTime()) {

                Events[i]->Trigger(this);
            }
        }
    }



    PerformEndOfCutsceneTasks();
}
// match: 0x00D2AD50
void Asura_Cutscene::LocaliseSoundName(const char *pszInput, char *pszOutputBuffer, unsigned int uOutputBufferSize) const
{

    if (pszInput != NULL) {

        ASURA_ASSERT(uOutputBufferSize > strlen(pszInput), "");
        strcpy(pszOutputBuffer, pszInput);
    }
}





















// match: 0x00D2AE20
Asura_Cutscene_Actor *Asura_Cutscene::FindCutsceneActor(unsigned int uiGuid)
{
    for (int i = 0; i < NumberOfActors; ++i) {

        if (Actors[i]->m_uGuid == uiGuid) {

            return Actors[i];
        }
    }

    return NULL;
}
// match: 0x00D2AEB0
Asura_Cutscene_Actor *Asura_Cutscene::GetActorByName(const char *pszName)
{
    if (pszName == NULL) { return NULL; }

    for (int i = 0; i < NumberOfActors; ++i) {

        if (strcmp(pszName, Actors[i]->ActorName.GetString()) == 0) {

            return Actors[i];
        }
    }
    return NULL;
}
// match: 0x00D2AF70
Asura_Cutscene_Actor *Asura_Cutscene::GetActorByHash(unsigned int uHash)
{
    Asura_Cutscene_Actor *pxResult = NULL;

    if (uHash != 0u) {

        for (int i = 0; i < NumberOfActors; ++i) {

            if (uHash == Actors[i]->ActorName.GetHash()) {

                pxResult = Actors[i];
                break;
            }
        }
    }

    return pxResult;
}
// match: 0x00D2B030
bool Asura_Cutscene::SetActiveCamera(Asura_Cutscene_Actor_Camera *pxActor)
{
    if (pxActor == NULL || !pxActor->IsCamera() || !IsPlaying()) {

        ASURA_ASSERT(pxActor, "Not expecting to remove camera control using this");
        ASURA_ASSERT(pxActor->IsCamera(), "Not a camera actor");
        ASURA_ASSERT(IsPlaying(), "Can't set camera while not playing");
        return false;
    }

    m_pxActiveCamera = pxActor;
    return true;
}
// match: 0x00D2B250
bool Asura_Cutscene::SetActiveCameraByName(const char *pszName)
{

    for (int i = 0; i < NumberOfActors; ++i) {

        if (Actors[i]->IsCamera()) {

            if (!stricmp(pszName, Actors[i]->ActorName.GetString())) {

                return SetActiveCamera(static_cast<Asura_Cutscene_Actor_Camera *>(Actors[i]));
            }
        }
    }

    return false;
}
// match: 0x00D2B360
bool Asura_Cutscene::SetActiveCameraByHash(unsigned int uHash)
{

    for (int i = 0; i < NumberOfActors; ++i) {

        if (Actors[i]->IsCamera()) {

            if (Asura_GetHashID(Actors[i]->ActorName.GetString()) == uHash) {

                return SetActiveCamera(static_cast<Asura_Cutscene_Actor_Camera *>(Actors[i]));
            }
        }
    }

    return false;
}

// match: 0x00D2B460
bool Asura_Cutscene::SetActiveCameraByIndex(unsigned int uIndex)
{
    Asura_Cutscene_Actor_Camera *pxCamera = GetCameraByIndex(uIndex);
    if (pxCamera == NULL) { return false; }

    return SetActiveCamera(pxCamera);

}
// match: 0x00D2B4E0
unsigned int Asura_Cutscene::GetNumberOfCameras() const
{
    if (m_iNumberOfCameras < 0) {


        m_iNumberOfCameras = 0;
        for (int i = 0; i < NumberOfActors; ++i) {

            if (Actors[i]->IsCamera()) {

                ++m_iNumberOfCameras;
            }
        }
    }
    return m_iNumberOfCameras;
}
// match: 0x00D2B5D0
Asura_Cutscene_Actor_Camera *Asura_Cutscene::GetCameraByIndex(unsigned int uIndex)
{
    unsigned int uCameraIndex = 0u;
    for (int i = 0; i < NumberOfActors; ++i) {

        if (Actors[i]->IsCamera()) {

            if (uCameraIndex == uIndex) {


                return static_cast<Asura_Cutscene_Actor_Camera *>(Actors[i]);
            }
            ++uCameraIndex;
        }
    }
    return NULL;
}

// match: 0x00D2B6B0
const Asura_Cutscene_Actor_Camera *Asura_Cutscene::GetCameraByIndex(unsigned int uIndex) const
{
    return const_cast<Asura_Cutscene *>(this)->GetCameraByIndex(uIndex);
}
// match: 0x00D2B710
bool Asura_Cutscene::ShouldRenderWidescreenBars() const
{







    return ControlsCamera() && (m_iCutsceneFlags & 4) != 0;
}












































// match: 0x00D2B7A0
void Asura_Cutscene::SetCutsceneEndTimeFromRealTimeDuration(float fRealTimeDuration)
{
    float fTimeScale = 1.0f;
    float fRealTime = 0.0f;
    float fCutsceneTime = m_fCutsceneStartTime;


    for (int i = 0; i < NumberOfEvents; ++i) {

        Asura_Cutscene_Event *pxEvent = Events[i];

        if (pxEvent->m_iType == ACET_TimeScale) {


            if (pxEvent->m_fTriggerTime > fCutsceneTime) {

                float fTimeDiff = pxEvent->m_fTriggerTime - fCutsceneTime;
                fRealTime += fTimeDiff / fTimeScale;
                fCutsceneTime = pxEvent->m_fTriggerTime;
            }

            if (fRealTime >= fRealTimeDuration) {


                break;
            }


            Asura_Cutscene_Event_TimeScale *pxTimeScaleEvent = static_cast<Asura_Cutscene_Event_TimeScale *>(pxEvent);
            fTimeScale = pxTimeScaleEvent->m_fTimeScale;
            ASURA_ASSERT(fTimeScale > 0.0f, "");
        }
    }



    fCutsceneTime += (fRealTimeDuration - fRealTime) * fTimeScale;

    CutsceneEndTime = fCutsceneTime;
}
// match: 0x00D2B980
void Asura_Cutscene::UpdateVolume(bool bForceUpdate)
{
    if (SoundTrackHandle == ASURA_INVALID_HANDLE) {

        return;
    }

    float fVolume = GetVolume() * m_fSoundTrackVolume;
    const Asura_Sound_Mixer_Channel *pxMixer = Asura_Sound_Mixer_System::FindChannel(Asura_Sound_Mixer_System::GetCutsceneChannel());
    fVolume *= Asura_Sound_Mixer_System::GetMixerVolume(pxMixer);

    Asura_Audio_Voice *const pxVoice = Asura_Audio_System::GetVoice(SoundTrackHandle);
    if (pxVoice != NULL) {


        pxVoice->SetVolume(fVolume);

        pxVoice->SetMasterDSPWetDry(Asura_Sound_Mixer_System::GetMixerMasterDSPWetDryMix(pxMixer));
    }
}






























































































































// match: 0x00D2BA80
void Asura_Cutscene::UpdateClipPlanes(float fNearClip, float fFarClip)
{
    Asura_Camera::SetCameraIndex(0u);

    if (fNearClip >= 0.0f || m_fInitialNearClip >= 0.0f) {


        if (m_fInitialNearClip < 0.0f) {

            m_fInitialNearClip = Asura_Camera::GetNearClip();
        }
        if (fNearClip < 0.0f) {


            fNearClip = m_fInitialNearClip;
        }

        if (fNearClip != Asura_Camera::GetNearClip()) {

            Asura_Camera::SetNearClip(fNearClip);
        }
    }

    if (fFarClip >= 0.0f || m_fInitialFarClip >= 0.0f) {


        if (m_fInitialFarClip < 0.0f) {

            m_fInitialFarClip = Asura_Camera::GetFarClip();
        }
        if (fFarClip < 0.0f) {


            fFarClip = m_fInitialFarClip;
        }

        if (fFarClip != Asura_Camera::GetFarClip()) {

            Asura_Camera::SetFarClip(fFarClip);
        }
    }
}
// match: 0x00D2BC20
void Asura_Cutscene::SetMixerPreset(unsigned int uMixerPreset)
{

    if (uMixerPreset == m_uMixerPresetUsed) { return; }


    if (m_uMixerPresetUsed != 0u) {

        Asura_Sound_Mixer_System::UnqueuePreset(m_uMixerPresetUsed, -1.0f);
        m_uMixerPresetUsed = 0u;
    }


    if (uMixerPreset != 0u && uMixerPreset != 0x5C13D641) {

        Asura_Sound_Mixer_System::QueuePreset(uMixerPreset, -1.0f);
        m_uMixerPresetUsed = uMixerPreset;
    }
}

// match: 0x00D2BD00
float Asura_Cutscene::ConvertHorizontalToVerticalFOV(float fFOV, float fRatio)
{

    float fW = Asura_Maths::Tangent(fFOV / 2.0f);
    float fH = fW / fRatio;
    float fVerFOV = Asura_Maths::ArcTangent(fH, 1.0f) * 2.0f;
    return fVerFOV;
}
// match: 0x00D2BE60
float Asura_Cutscene::ConvertVerticalToHorizontalFOV(float fFOV, float fRatio)
{

    float fH = Asura_Maths::Tangent(fFOV / 2.0f);
    float fW = fH * fRatio;
    float fHorFOV = Asura_Maths::ArcTangent(fW, 1.0f) * 2.0f;
    return fHorFOV;
}
