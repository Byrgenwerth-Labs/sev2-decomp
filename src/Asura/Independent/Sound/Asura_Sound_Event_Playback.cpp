#include "Sound/Asura_Sound_Event_Playback.h"
#include "Core/Asura_Handle.h"
#include "Core/Asura_Maths.h"
#include "Core/Asura_Mempool.h"
#include "Core/Asura_Timers.h"
#include "Debugging/Asura_Logfile.h"
#include "Sound/Asura_Audio_System.h"
#include "Sound/Asura_Audio_Voice.h"
#include "Sound/Asura_Phonon.h"
#include "Sound/Asura_Sound_Event.h"
#include "Sound/Asura_Sound_Event_Storage.h"
#include "Sound/Asura_Sound_Event_System.h"
#include "Sound/Asura_Sound_Mixer.h"
#include "Network/Asura_Guid.h"
static const unsigned int uASURA_SOUND_EVENT_MAX_FOR_SIMULTANEOUS_PLAY = 8;
class Asura_Sound_VariablePlayParams {
public:
    float m_fVolume;
    float m_fPitch;
    float m_fTargetVolume;
    float m_fTargetPitch;
    float m_fVolumeTimer;
    float m_fPitchTimer;
    float m_fVolumeRateOfChange;
    float m_fPitchRateOfChange;
    float m_fSampleVolume;
    float m_fSamplePitch;
};
class Asura_Sound_Event_Controller {
    Asura_Sound_Event_Controller(const Asura_Sound_Event_Controller &);
public:
    Asura_Sound_Event_Controller();
    ~Asura_Sound_Event_Controller();
    void Initialise();
    void Shutdown();
    void Play(const Asura_Sound_Playable *pxPlayable, bool bGeneratePlayParams, const Asura_Sound_Event *pxEvent, Asura_Sound_Event_Instance *pxOwner);
    bool Update(bool bMixerChanged);
    bool IsLooping() const;
































    // match: 0x011B6E10
    float GetOuterRadius() const { return m_pxEvent ? m_pxEvent->GetOuterRadius() : 0.0f; }
    // match: 0x011B6C50
    float GetInnerRadius() const { return m_pxEvent ? m_pxEvent->GetInnerRadius() : 0.0f; }
    void VolumeScaleUpdated(float fNewVolScale);
    void PitchScaleUpdated(float fNewPitchScale);
    void PositionUpdated(const Asura_Vector_3 &xNewPos);




    // match: 0x011B59E0
    void SetCurrentItem(unsigned int uCurrentItem) { m_uCurrentItem = uCurrentItem; }
    // match: 0x011B5CD0
    const Asura_Sound_Event *GetEvent() const { return m_pxEvent; }
    unsigned int GetNumSubControllers() const;
    bool IsUsingVoice() const;
private:
    void CreateSound(const Asura_Sound_Sample *pxSample, bool bLooping, const Asura_Sound_PlayParams &xParams);
    void StartPlaying();
    void StopPlaying();
    void StartFadeOut();
    void PlayNextIfRequired();
    void UpdateWhilePlaying(bool bMixerChanged);
    bool IsPlaying() const;
    void InitialiseVariablePlayback(const Asura_Sound_PlayParams *pxPlayParams, const Asura_Sound_Sample *pxSample);
    enum STATE {
        ASEC_INITIAL_DELAY = 0,
        ASEC_FADE_IN = 1,
        ASEC_PLAYING = 2,
        ASEC_FADE_OUT = 3,
        ASEC_STOPPED = 4
    };
    const Asura_Sound_Event *m_pxEvent;
    Asura_Sound_Event_Instance *m_pxOwner;
    STATE m_eState;
    unsigned int m_bSoundIsLooping : 1;
    unsigned int m_bSoundUsesPosition : 1;
    unsigned int m_bActive : 1;
    unsigned int m_bUseEventDuration : 1;
    unsigned int m_bUseSampleDuration : 1;
    float m_fRemainingDelayTime;
    float m_fEventDurationLeft;
    float m_fSampleDurationLeft;
    float m_fSoundPlayVolume;
    float m_fSoundPlayPitch;
    float m_fFadeDuration;
    float m_fFadeTimer;
    unsigned int m_uCurrentItem;
    Asura_Sound_PlayParams m_xPlayParams;
    Asura_Sound_PlayParams m_xInitialPlayParams;
    Asura_Vector_3 m_xRandomPos;
    Asura_Sound_VariablePlayParams *m_pxVariablePlayParams;
    int m_iSoundSystemHandle;
    Asura_Sound_Event_Controller *m_apxNextController[8];
    Asura_Sound_Event_Controller *operator=(const Asura_Sound_Event_Controller &);
};
// data: 0x01BE98B8
static Asura_Mempool g_xSoundEventControllerMempool(sizeof(Asura_Sound_Event_Controller), 128, false);
























// match: 0x011B5B80
static void DumpControllers()
{
    const char *szLogfile = "logfiles\\SoundEvents.txt";
    Asura_Mempool_ConstIterator xIterator(g_xSoundEventControllerMempool);
    __Asura_LogfileOutput(szLogfile, " >> Start dump of sound event controllers \n\n ");
    __Asura_LogfileOutput(szLogfile, "%d sound-event controllers present:\n", g_xSoundEventControllerMempool.GetNumAllocated());
    while (!xIterator.Done()) {
        const unsigned char *pucElement = xIterator.GetCurrent();
        const Asura_Sound_Event_Controller *pxController = reinterpret_cast<const Asura_Sound_Event_Controller *>(pucElement); // RULE-EXCEPTION: R4, Asura_Mempool_ConstIterator::GetCurrent returns raw const unsigned char * slot pointer
        const Asura_Sound_Event *pxEvent = pxController->GetEvent();
        __Asura_LogfileOutput(szLogfile, "- %s\n", pxEvent->GetName());
        xIterator.Next();
    }
    __Asura_LogfileOutput(szLogfile, " >> End dump of sound event controllers \n\n ");
}








// match: 0x011B5A30
static bool AllocateController(Asura_Sound_Event_Controller *&pxController)
{
    ASURA_ASSERT(!pxController, "controller ptr not NULL, possible overwrite?");
    pxController = static_cast<Asura_Sound_Event_Controller *>(g_xSoundEventControllerMempool.Allocate());
    if (pxController != NULL) {
        pxController->Initialise();
        return true;
    } else {
        static bool ls_bDumpControllers = true;
        if (ls_bDumpControllers) {
            ls_bDumpControllers = false;
            DumpControllers();
        }









        ASURA_ASSERT(false, "Run out of sound event controllers; possible leak?");
        return false;
    }
}
// match: 0x011B6060
static void DeallocateController(Asura_Sound_Event_Controller *&pxController)
{
    if (pxController != NULL) {
        pxController->Shutdown();
        g_xSoundEventControllerMempool.Deallocate(pxController);
        pxController = NULL;
    }
}




// match: 0x011B49B0
Asura_Sound_Event_Instance::Asura_Sound_Event_Instance()
{
    m_bWaitingToBeReleased = false;
    m_bNoExternalHandle = true;
    m_pxPhonon = NULL;
    for (unsigned int u = 0; u < uASURA_SOUND_EVENT_MAX_FOR_SIMULTANEOUS_PLAY; ++u) {
        m_apxFirstController[u] = NULL;
        m_apxPlayController[u] = NULL;
    }
    m_uNumPlayControllers = 0;
    m_iIntroSoundHandle = ASURA_INVALID_HANDLE;
    m_uNumSoundRegistryUpdates = 1;
    m_uSourceGuid = ASURA_GUID_UNREGISTERED;
    Reset();
}



// match: 0x011B4AB0
Asura_Sound_Event_Instance::~Asura_Sound_Event_Instance()
{
    Reset();
}
// match: 0x011B4B00
void Asura_Sound_Event_Instance::Update(bool bMixerChanged)
{
    if (m_bFadingOut) {


        ASURA_ASSERT(m_fVolumeFadeRate > 0.0f && m_bNoExternalHandle, "shouldn't be fading out");
        m_fVolumeFadeScale -= Asura_Timers::GetFrameTime() * m_fVolumeFadeRate;
        if (m_fVolumeFadeScale <= 0.0f) {
            Stop();
            return;
        } else {
            SetVolumeScale(m_fVolumeScale);
        }
    }
    if (m_bManageCulling) {
        UpdateRangeCulling(false);
        m_bPlaying = true;
    } else {
        m_bPlaying = false;
    }
    if (m_bPlayingInternal) {
        if (m_iIntroSoundHandle != ASURA_INVALID_HANDLE) {
            if (!Asura_Sound_Event_System::IsPlaying(m_iIntroSoundHandle)) {
                Asura_Sound_Event_System::FinishedWithHandle(m_iIntroSoundHandle);
                if (!m_bFadingOut && m_pxEvent != NULL && m_pxEvent->GetPlayAfterIntro()) {
                    PlayMainEvent();
                }
            }
        }
        for (unsigned int u = 0; u < uASURA_SOUND_EVENT_MAX_FOR_SIMULTANEOUS_PLAY; ++u) {
            if (m_apxFirstController[u] != NULL) {
                bool bControllerPlaying = m_apxFirstController[u]->Update(bMixerChanged);
                m_bPlaying = m_bPlaying || bControllerPlaying;
            } else {
                break;
            }
        }
        if (!m_bPlaying && !m_bFadingOut) {
            if (m_pxEvent != NULL && m_pxEvent->GetOutroEvent() != 0) {
                PlayOutroEvent();
            }
            StopInternal();
        }
    }
}



























// match: 0x011B4E80
void Asura_Sound_Event_Instance::Play(const Asura_Sound_Event *pxEvent, const Asura_Vector_3 *pxPos, float fVolumeScale, float fPitchScale)
{
    ASURA_ASSERT(!m_bWaitingToBeReleased, "Sound instance being reused before it has been properly released");
    ASURA_ASSERT(!m_uNumPlayControllers, "already playing");
    m_pxEvent = pxEvent;
    m_bEndlessPlayback = pxEvent->IsEndlessPlayback();
    m_fMaxOuterRadius = pxEvent->GetMaxOuterRadius();
    m_uInstanceGroupID = pxEvent->GetInstanceGroupID();
    if (pxPos != NULL) {
        m_xPosition = *pxPos;
        m_bUsePosition = true;
    } else {
        m_bUsePosition = false;
    }
    m_fVolumeScale = fVolumeScale;
    m_fPitchScale = fPitchScale;
    m_bPlaying = true;
    m_bManageCulling = m_bEndlessPlayback && m_bUsePosition && m_pxPhonon == NULL;
    if (m_bManageCulling) {
        UpdateRangeCulling(true);
        return;
    }
    PlayInternal(true);
}




















// match: 0x011B5140
void Asura_Sound_Event_Instance::Play(const Asura_Phonon *pxPhonon)
{
    ASURA_ASSERT(!m_bWaitingToBeReleased, "Sound instance being reused before it has been properly released");
    m_pxPhonon = pxPhonon;
    Play(pxPhonon->GetEvent(), pxPhonon->GetPositionPtr(), 1.0f, 1.0f);
}
// match: 0x011B52B0
void Asura_Sound_Event_Instance::PlayInternal(bool bAllowIntro)
{
    ASURA_ASSERT(!m_bPlayingInternal, "PlayInternal() - sound event already playing");
    m_bPlayingInternal = true;
    if (m_uInstanceGroupID != 0) {
        Asura_Sound_Event_System::AddToActiveInstanceCount(m_uInstanceGroupID);
    }
    if (m_pxEvent != NULL && m_pxEvent->GetMixerPresetToQueue() != 0) {
        if (Asura_Sound_Mixer_System::QueuePreset(m_pxEvent->GetMixerPresetToQueue(), m_pxEvent->GetMixerPresetFadeInOverride())) {
            const Asura_Sound_Mixer_Preset *pxNewPreset = Asura_Sound_Mixer_System::FindPreset(m_pxEvent->GetMixerPresetToQueue());
            if (pxNewPreset != NULL && pxNewPreset->GetLifeTime() <= 0.0f) {
                m_uQueuedMixerPreset = m_pxEvent->GetMixerPresetToQueue();
            }
        }
    }
    if (m_pxEvent != NULL) {
        m_pxEvent->SetLastPlayTime(static_cast<float>(Asura_Timers::GetMSecsSinceStart()) * 0.001f);
        if (bAllowIntro && m_pxEvent->GetIntroEvent() != 0) {
            PlayIntroEvent();
        }
        if (m_iIntroSoundHandle == ASURA_INVALID_HANDLE || !m_pxEvent->GetPlayAfterIntro()) {
            PlayMainEvent();
        }
    }
}





















// match: 0x011B5670
void Asura_Sound_Event_Instance::PlayIntroEvent()
{
    if (m_iIntroSoundHandle != ASURA_INVALID_HANDLE) { return; }
    if (m_pxEvent == NULL) {
        return;
    }
    const Asura_Sound_Event *pxIntroEvent = Asura_Sound_Event_Storage::FindEvent(m_pxEvent->GetIntroEvent());
    if (pxIntroEvent == NULL) {
        return;
    }
    if (pxIntroEvent->IsEndlessPlayback() || pxIntroEvent->GetIntroEvent() != 0 || pxIntroEvent->GetOutroEvent() != 0) {
        return;
    }
    Asura_Sound_Event_System::PlayEvent(pxIntroEvent, &m_iIntroSoundHandle, m_bUsePosition ? &m_xPosition : NULL, m_fVolumeScale, m_uSourceGuid, 1.0f);
}

// match: 0x011B57B0
void Asura_Sound_Event_Instance::PlayMainEvent()
{
    m_fStartTime = Asura_Timers::GetLocalScaledTime();
    m_fVolumeFadeScale = 1.0f;
    if (m_pxEvent == NULL) {
        return;
    }
    if (m_pxEvent->GetPlaybackType() != ASURA_PT_SIMULTANEOUS && m_pxEvent->GetPlaybackType() != ASURA_PT_VARIABLE) {
        if (AllocateController(m_apxFirstController[0])) {
            m_apxFirstController[0]->Play(m_pxEvent->GetPlayableSound(), true, m_pxEvent, this);
        }
    } else {
        for (unsigned int u = 0; u < m_pxEvent->GetNumPlayables(); ++u) {











            ASURA_ASSERT(u < uASURA_SOUND_EVENT_MAX_FOR_SIMULTANEOUS_PLAY, "too many events for simultaneous play");
            if (u >= uASURA_SOUND_EVENT_MAX_FOR_SIMULTANEOUS_PLAY) {
                return;
            }
            if (AllocateController(m_apxFirstController[u])) {
                m_apxFirstController[u]->SetCurrentItem(u);
                m_apxFirstController[u]->Play(m_pxEvent->GetPlayableSound(u), true, m_pxEvent, this);
            }
        }
    }
}



// match: 0x011B5D10
void Asura_Sound_Event_Instance::PlayOutroEvent()
{
    if (m_pxEvent == NULL) {
        return;
    }
    const Asura_Sound_Event *pxOutroEvent = Asura_Sound_Event_Storage::FindEvent(m_pxEvent->GetOutroEvent());
    if (pxOutroEvent == NULL) {
        return;
    }
    if (pxOutroEvent->IsEndlessPlayback() || pxOutroEvent->GetOutroEvent() != 0 || pxOutroEvent->GetOutroEvent() != 0) {
        return;
    }
    Asura_Sound_Event_System::PlayEvent(pxOutroEvent, NULL, m_bUsePosition ? &m_xPosition : NULL, m_fVolumeScale, m_uSourceGuid, 1.0f);
}



// match: 0x011B5E30
void Asura_Sound_Event_Instance::Stop()
{
    if (m_uInstanceGroupID != 0 && m_bPlayingInternal) {
        Asura_Sound_Event_System::RemoveFromActiveInstanceCount(m_uInstanceGroupID);
    }
    if (m_uQueuedMixerPreset != 0) {
        Asura_Sound_Mixer_System::UnqueuePreset(m_uQueuedMixerPreset, -1.0f);
        m_uQueuedMixerPreset = 0;
    }
    Reset();
}










// match: 0x011B5EF0
void Asura_Sound_Event_Instance::StopInternal()
{
    if (m_uQueuedMixerPreset != 0) {
        Asura_Sound_Mixer_System::UnqueuePreset(m_uQueuedMixerPreset, -1.0f);
        m_uQueuedMixerPreset = 0;
    }
    if (m_uInstanceGroupID != 0)
        if (m_bPlayingInternal)
            Asura_Sound_Event_System::RemoveFromActiveInstanceCount(m_uInstanceGroupID);


    for (unsigned int u = 0; u < uASURA_SOUND_EVENT_MAX_FOR_SIMULTANEOUS_PLAY; ++u) {
        if (m_apxFirstController[u] != NULL) {
            DeallocateController(m_apxFirstController[u]);










            ASURA_ASSERT(!m_apxFirstController[u], "DeallocateController should NULLify ptr");
        } else {
            break;
        }
    }
    m_bPlayingInternal = false;
}


// match: 0x011B60E0
void Asura_Sound_Event_Instance::UpdateRangeCulling(bool bAllowIntro)
{
    if (!m_bManageCulling) {
        return;
    }
    bool bInRange = true;
    if (m_fMaxOuterRadius < LargeFloat) {
        bInRange = Asura_Sound_Event_System::IsSphereInRange(m_xPosition, m_fMaxOuterRadius);
    }
    if (m_bPlayingInternal) {
        if (!bInRange) {
            StopInternal();
        }
        return;
    }
    if (bInRange) {
        if (m_uInstanceGroupID != 0) {
            unsigned int uMaxAllowedInstances = m_pxEvent->GetMaxInstances();
            if (uMaxAllowedInstances == 0) {
                uMaxAllowedInstances = Asura_Sound_Event_System::GetDefaultMaxInstances();
            }
            if (uMaxAllowedInstances != 0) {
                if (Asura_Sound_Event_System::GetNumActiveInstances(m_uInstanceGroupID) >= uMaxAllowedInstances) {
                    return;
                }
            }
        }
        PlayInternal(bAllowIntro);
    }
}















// match: 0x011B62A0
void Asura_Sound_Event_Instance::FadeOut(float fFadeTime, bool bAllowOutro)
{
    ASURA_ASSERT(m_bNoExternalHandle, "Shouldn't start fading out while there is still an external handle");
    if (m_bPlayingInternal) {
        if (bAllowOutro && m_bPlayingInternal && m_pxEvent != NULL && m_pxEvent->GetOutroEvent() != 0 && fFadeTime != 0.0f) {
            PlayOutroEvent();
        }
        if (fFadeTime < 0.0f) {
            fFadeTime = GetEventFadeOut();
        }
        if (fFadeTime > 0.0f) {
            m_bFadingOut = true;
            m_fVolumeFadeRate = 1.0f / fFadeTime;
        } else {
            Stop();
        }
        return;
    }
    Stop();
}




















// match: 0x011B6500
void Asura_Sound_Event_Instance::SetInitialPosition(const Asura_Vector_3 &xPosition)
{
    ASURA_ASSERT(!m_bPlayingInternal, "Attempting to set the initial position of a sound event that is already playing.");
    m_xPosition = xPosition;
    m_bUsePosition = true;
}

// match: 0x011B65D0
void Asura_Sound_Event_Instance::SetPosition(const Asura_Vector_3 &xPos)
{
    if (!IsPlaying()) {



        ASURA_ASSERTF(false, "Calling SetPosition on a sound event (%s), but the event is not playing.", m_pxEvent ? m_pxEvent->GetName() : "Unknown");
    } else {






        ASURA_ASSERTF(m_bUsePosition, "Calling SetPosition on a sound event (%s), but the event was not started with a position", m_pxEvent ? m_pxEvent->GetName() : "Unknown");
    }
    m_xPosition = xPos;
    for (unsigned int u = 0; u < m_uNumPlayControllers; ++u) {






        ASURA_ASSERT(m_apxPlayController[u], "array size and contents out of sync");
        m_apxPlayController[u]->PositionUpdated(xPos);
    }
    if (m_iIntroSoundHandle != ASURA_INVALID_HANDLE) {
        if (Asura_Sound_Event_System::IsPlaying(m_iIntroSoundHandle)) {
            Asura_Sound_Event_System::UpdatePosition(m_iIntroSoundHandle, xPos);
        }
    }
}



// match: 0x011B68E0
void Asura_Sound_Event_Instance::SetVolumeScale(float fVolScale)
{
    m_fVolumeScale = fVolScale;
    float fVolumeScaleIncludingFade = m_fVolumeScale * m_fVolumeFadeScale;
    for (unsigned int u = 0; u < m_uNumPlayControllers; ++u) {

        ASURA_ASSERT(m_apxPlayController[u], "array size and contents out of sync");
        m_apxPlayController[u]->VolumeScaleUpdated(fVolumeScaleIncludingFade);
    }
    if (m_iIntroSoundHandle != ASURA_INVALID_HANDLE) {
        Asura_Sound_Event_System::SetVolumeScale(m_iIntroSoundHandle, fVolScale);
    }
}


// match: 0x011B6A20
void Asura_Sound_Event_Instance::SetPitchScale(float fPitchScale)
{
    m_fPitchScale = fPitchScale;
    for (unsigned int u = 0; u < m_uNumPlayControllers; ++u) {

        ASURA_ASSERT(m_apxPlayController[u], "array size and contents out of sync");
        m_apxPlayController[u]->PitchScaleUpdated(m_fPitchScale);
    }
    if (m_iIntroSoundHandle != ASURA_INVALID_HANDLE) {
        Asura_Sound_Event_System::SetPitchScale(m_iIntroSoundHandle, fPitchScale);
    }
}




















// match: 0x011B6B50
float Asura_Sound_Event_Instance::GetInnerRadius() const
{
    float fRadius = 0.0f;
    for (unsigned int u = 0; u < uASURA_SOUND_EVENT_MAX_FOR_SIMULTANEOUS_PLAY; ++u) {
        if (m_apxFirstController[u] == NULL) {
            break;
        }
        fRadius = Asura_Maths::Max(fRadius, m_apxFirstController[u]->GetInnerRadius());
    }
    return fRadius;
}
// match: 0x011B6D10
float Asura_Sound_Event_Instance::GetOuterRadius() const
{
    float fRadius = 0.0f;
    for (unsigned int u = 0; u < uASURA_SOUND_EVENT_MAX_FOR_SIMULTANEOUS_PLAY; ++u) {
        if (m_apxFirstController[u] == NULL) {
            break;
        }
        fRadius = Asura_Maths::Max(fRadius, m_apxFirstController[u]->GetOuterRadius());
    }
    return fRadius;
}






















// match: 0x011B6ED0
void Asura_Sound_Event_Instance::AddPlayController(Asura_Sound_Event_Controller *pxController)
{
    ASURA_ASSERT(m_uNumPlayControllers < uASURA_SOUND_EVENT_MAX_FOR_SIMULTANEOUS_PLAY, "too many simultaneous sounds");
    if (m_uNumPlayControllers < uASURA_SOUND_EVENT_MAX_FOR_SIMULTANEOUS_PLAY) {
        m_apxPlayController[m_uNumPlayControllers++] = pxController;
    }
}

// match: 0x011B6FB0
void Asura_Sound_Event_Instance::RemovePlayController(Asura_Sound_Event_Controller *pxController)
{
    bool bFound = false;
    for (unsigned int u = 0; u < m_uNumPlayControllers; ++u) {



        ASURA_ASSERT(m_apxPlayController[u], "null play controller");
        if (m_apxPlayController[u] == pxController) {
            m_apxPlayController[u] = m_apxPlayController[m_uNumPlayControllers - 1];
            m_apxPlayController[m_uNumPlayControllers - 1] = NULL;
            m_uNumPlayControllers--;
            bFound = true;
        }
    }





    ASURA_ASSERT(bFound, "failed to find play controller");
}
// match: 0x011B7150
unsigned int Asura_Sound_Event_Instance::GetNumControllers() const
{
    unsigned int uNum = 0;
    for (unsigned int u = 0; u < uASURA_SOUND_EVENT_MAX_FOR_SIMULTANEOUS_PLAY; ++u) {
        if (m_apxFirstController[u] != NULL) {
            uNum += m_apxFirstController[u]->GetNumSubControllers() + 1;
        } else {
            break;
        }
    }
    return uNum;
}




// match: 0x011B7200
unsigned int Asura_Sound_Event_Instance::GetNumVoices() const
{
    unsigned int uNum = 0;
    for (unsigned int u = 0; u < m_uNumPlayControllers; ++u) {
        if (m_apxPlayController[u]->IsUsingVoice()) {
            uNum++;
        }
    }
    return uNum;
}


// match: 0x011B72A0
void Asura_Sound_Event_Instance::Reset()
{
    m_pxEvent = NULL;
    m_pxPhonon = NULL;
    m_bPlaying = false;
    m_bPlayingInternal = false;
    m_bEndlessPlayback = false;
    m_bManageCulling = false;
    m_bUsePosition = false;
    m_bFadingOut = false;
    m_fVolumeScale = 1.0f;
    m_fPitchScale = 1.0f;
    m_fVolumeFadeRate = 0.0f;
    m_fVolumeFadeScale = 1.0f;
    m_fMaxOuterRadius = 0.0f;
    m_uInstanceGroupID = 0;
    m_fStartTime = 0.0f;
    m_uQueuedMixerPreset = 0;
    if (m_iIntroSoundHandle != ASURA_INVALID_HANDLE) {
        Asura_Sound_Event_System::Stop(m_iIntroSoundHandle, 0.0f, true);
    }
    for (unsigned int u = 0; u < uASURA_SOUND_EVENT_MAX_FOR_SIMULTANEOUS_PLAY; ++u) {
        if (m_apxFirstController[u] != NULL) {
            DeallocateController(m_apxFirstController[u]);





            ASURA_ASSERT(!m_apxFirstController[u], "DeallocateController should NULLify ptr");
        } else {
            break;
        }
    }
    for (unsigned int u = 0; u < uASURA_SOUND_EVENT_MAX_FOR_SIMULTANEOUS_PLAY; ++u) {





        ASURA_ASSERT(!m_apxPlayController[u], "shutdown of first controller didn't clear play controller");
    }
}



// match: 0x011B7540
Asura_Sound_Event_Controller::Asura_Sound_Event_Controller()
{
    Initialise();
}
// match: 0x011B7620
Asura_Sound_Event_Controller::~Asura_Sound_Event_Controller()
{
    Shutdown();
}
// match: 0x011B7670
void Asura_Sound_Event_Controller::Initialise()
{
    m_eState = ASEC_INITIAL_DELAY;
    m_pxEvent = NULL;
    m_pxOwner = NULL;
    m_bSoundIsLooping = false;
    m_bSoundUsesPosition = false;
    m_bActive = false;
    m_bUseSampleDuration = false;
    m_bUseEventDuration = false;
    m_fRemainingDelayTime = 0.0f;
    m_fEventDurationLeft = 0.0f;
    m_fSampleDurationLeft = 0.0f;
    m_fSoundPlayVolume = 0.0f;
    m_fSoundPlayPitch = 0.0f;
    m_fFadeTimer = 0.0f;
    m_fFadeDuration = 0.0f;
    m_uCurrentItem = 0;
    m_xPlayParams.Initialise();
    m_pxVariablePlayParams = NULL;
    m_xRandomPos.RandomDirection();
    m_iSoundSystemHandle = ASURA_INVALID_HANDLE;
    for (unsigned int u = 0; u < uASURA_SOUND_EVENT_MAX_FOR_SIMULTANEOUS_PLAY; ++u) {
        m_apxNextController[u] = NULL;
    }
}







// match: 0x011B79F0
void Asura_Sound_Event_Controller::Shutdown()
{
    StopPlaying();
    delete m_pxVariablePlayParams;
    m_pxVariablePlayParams = NULL;
}


// match: 0x011B7A70
// stop: 100% byte-identical (0 bytes differ); internal ucIgnore scope and $LN label numbering differs (relocation CRC 0xAD91B40D vs 0x7E4C1C3A)
void Asura_Sound_Event_Controller::Play(const Asura_Sound_Playable *pxPlayable, bool bGeneratePlayParams, const Asura_Sound_Event *pxEvent, Asura_Sound_Event_Instance *pxOwner)
{
    if (pxPlayable == NULL) {
        return;
    }
    m_pxEvent = pxEvent;
    m_pxOwner = pxOwner;
    if (!m_bUseEventDuration && m_pxEvent->HasDuration()) {
        m_bUseEventDuration = true;
        m_fEventDurationLeft = m_pxEvent->GetRandomDuration();
    }
    m_bUseSampleDuration = false;
    if (bGeneratePlayParams) {
        m_xInitialPlayParams = m_xPlayParams;
        pxEvent->FillInPlayParams(m_xPlayParams);
        if (pxEvent->GetUsePostitionDelay() && pxOwner != NULL && pxOwner->GetUsePosition()) {
            for (unsigned int uListenerIdx = 0; uListenerIdx < Asura_Audio_System::GetNumberOfListeners(); ++uListenerIdx) {
                if (Asura_Audio_System::IsListenerActive(uListenerIdx)) {
                    Asura_Vector_3 xDisplacement;
                    Asura_Audio_System::GetListenerPosition(&xDisplacement, NULL, uListenerIdx);
                    xDisplacement -= pxOwner->GetPosition();
                    float fDelay = xDisplacement.Magnitude() / Asura_Sound_Event_System::GetPosDelaySpeedOfSound();
                    m_xPlayParams.m_fDelay += fDelay;
                    break;
                }
            }
        }
    }
    if (pxPlayable->IsEvent()) {
        pxEvent = static_cast<const Asura_Sound_Event *>(pxPlayable);
        if (pxEvent->GetPlaybackType() != ASURA_PT_SIMULTANEOUS && pxEvent->GetPlaybackType() != ASURA_PT_VARIABLE) {
            if (AllocateController(m_apxNextController[0])) {
                m_apxNextController[0]->m_xPlayParams = m_xPlayParams;
                m_apxNextController[0]->Play(pxEvent->GetPlayableSound(), true, pxEvent, pxOwner);
            }
        } else {
            for (unsigned int u = 0; u < pxEvent->GetNumPlayables(); ++u) {






























                ASURA_ASSERT(u < uASURA_SOUND_EVENT_MAX_FOR_SIMULTANEOUS_PLAY, "too many events for simultaneous play");
                if (u >= uASURA_SOUND_EVENT_MAX_FOR_SIMULTANEOUS_PLAY) {
                    break;
                }
                if (AllocateController(m_apxNextController[u])) {
                    m_apxNextController[u]->m_uCurrentItem = u;
                    m_apxNextController[u]->Play(pxEvent->GetPlayableSound(u), true, pxEvent, pxOwner);
                }
            }
        }
        m_eState = ASEC_PLAYING;
        m_bActive = true;
        return;
    }





    ASURA_ASSERT(pxPlayable->IsSample(), "must be a sample if not an event");
    const Asura_Sound_Sample *pxSample = static_cast<const Asura_Sound_Sample *>(pxPlayable);
    Asura_Sound_PlayParams xParams = m_xPlayParams;
    pxPlayable->FillInPlayParams(xParams);
    if (pxSample->m_fDuration != 0.0f) {
        m_bUseSampleDuration = true;
        m_fSampleDurationLeft = pxSample->m_fDuration;
    }
    if (m_pxEvent->GetPlaybackType() == ASURA_PT_VARIABLE) {
        InitialiseVariablePlayback(&xParams, pxSample);
    }
    CreateSound(pxSample, pxSample->GetLooping(), xParams);
    m_bActive = (m_iSoundSystemHandle != ASURA_INVALID_HANDLE);
    if (m_bActive) {
        pxOwner->AddPlayController(this);
    }
}













// match: 0x011B82F0
bool Asura_Sound_Event_Controller::Update(bool bMixerChanged)
{
    for (unsigned int u = 0; u < uASURA_SOUND_EVENT_MAX_FOR_SIMULTANEOUS_PLAY; ++u) {
        if (m_apxNextController[u] != NULL) {
            m_apxNextController[u]->Update(bMixerChanged);
        } else {
            break;
        }
    }
    if (m_bActive) {
        if (m_bUseEventDuration) {
            m_fEventDurationLeft -= Asura_Timers::GetFrameTime();
        }
        if (m_bUseEventDuration && m_fEventDurationLeft <= 0.0f) {
            StartFadeOut();
        }
        const bool bIgnoreGameSpeedPitch = Asura_Sound_Mixer_System::IsIgnoreGameSpeedPitch(m_xPlayParams.m_pxMixingChannel);
        switch (m_eState) {
            case ASEC_INITIAL_DELAY:
                m_fRemainingDelayTime -= bIgnoreGameSpeedPitch ? Asura_Timers::GetFrameTime() : Asura_Timers::GetGameTimeSlice();
                if (m_fRemainingDelayTime <= 0.0f) {
                    m_fRemainingDelayTime = 0.0f;
                    UpdateWhilePlaying(true);
                    StartPlaying();
                }
                break;
            case ASEC_FADE_IN:
            case ASEC_PLAYING: {
                bool bUpdateVolume = bMixerChanged;
                if (m_eState == ASEC_FADE_IN) {
                    m_fFadeTimer += bIgnoreGameSpeedPitch ? Asura_Timers::GetFrameTime() : Asura_Timers::GetGameTimeSlice();
                    if (m_fFadeTimer >= m_fFadeDuration) {
                        m_eState = ASEC_PLAYING;
                        m_fFadeTimer = 0.0f;
                        m_fFadeDuration = 0.0f;
                    }
                    bUpdateVolume = true;
                }
                bool bStopSample = false;
                if (m_bUseSampleDuration) {
                    m_fSampleDurationLeft -= Asura_Timers::GetFrameTime();
                    if (m_fSampleDurationLeft <= 0.0f) {
                        bStopSample = true;
                    }
                }
                if (IsPlaying() && !bStopSample) {
                    UpdateWhilePlaying(bUpdateVolume);
                } else if (bStopSample) {
                    StartFadeOut();
                } else {
                    StopPlaying();
                    PlayNextIfRequired();
                }
                break;
            }
            case ASEC_FADE_OUT:
                m_fFadeTimer -= bIgnoreGameSpeedPitch ? Asura_Timers::GetFrameTime() : Asura_Timers::GetGameTimeSlice();
                if (m_fFadeTimer <= 0.0f) {
                    StopPlaying();
                    PlayNextIfRequired();
                } else {
                    UpdateWhilePlaying(true);
                }
                break;
            case ASEC_STOPPED:
                m_bActive = false;
                break;
        }
    }
    return m_bActive;
}











































// match: 0x011B86E0
bool Asura_Sound_Event_Controller::IsPlaying() const
{
    if (m_apxNextController[0] != NULL) {
        for (unsigned int u = 0; u < uASURA_SOUND_EVENT_MAX_FOR_SIMULTANEOUS_PLAY; ++u) {
            if (m_apxNextController[u] != NULL) {
                if (m_apxNextController[u]->m_bActive) {
                    return true;
                }
            } else {
                break;
            }
        }
        return false;
    } else if (m_iSoundSystemHandle != ASURA_INVALID_HANDLE) {
        const Asura_Audio_Voice *const pxVoice = Asura_Audio_System::GetVoice(m_iSoundSystemHandle);
        return m_bSoundIsLooping ? true : (pxVoice ? pxVoice->IsPlaying() : false);
    } else {
        return false;
    }
}



















// match: 0x011B8840
void Asura_Sound_Event_Controller::StartPlaying()
{
    if (m_eState == ASEC_STOPPED && m_fFadeDuration == 0.0f) {
        m_eState = ASEC_PLAYING;
    } else {
        m_fFadeDuration = m_pxEvent->GetFadeInDuration();
        m_fFadeTimer = 0.0f;
        if (m_fFadeDuration > 0.0f) {
            m_eState = ASEC_FADE_IN;
        } else {
            m_eState = ASEC_PLAYING;
        }
    }
    if (m_iSoundSystemHandle != ASURA_INVALID_HANDLE) {
        Asura_Audio_Voice *const pxVoice = Asura_Audio_System::GetVoice(m_iSoundSystemHandle);
        if (pxVoice != NULL) {
            if (m_eState != ASEC_PLAYING) {
                pxVoice->SetVolume(0.0f);
            }
            pxVoice->Start();
        }
    }
}















// match: 0x011B89C0
void Asura_Sound_Event_Controller::StopPlaying()
{
    for (unsigned int u = 0; u < uASURA_SOUND_EVENT_MAX_FOR_SIMULTANEOUS_PLAY; ++u) {
        if (m_apxNextController[u] != NULL) {
            DeallocateController(m_apxNextController[u]);
        } else {
            break;
        }
    }
    if (m_iSoundSystemHandle != ASURA_INVALID_HANDLE) {
        Asura_Audio_System::DestroyVoice(m_iSoundSystemHandle);
        m_pxOwner->RemovePlayController(this);
    }
    m_bActive = false;
    m_eState = ASEC_STOPPED;
}







// match: 0x011B8AB0
void Asura_Sound_Event_Controller::StartFadeOut()
{
    if (m_eState == ASEC_FADE_OUT) {
        return;
    }
    float fCurrentFadeMultiplier = 1.0f;
    if (m_eState == ASEC_INITIAL_DELAY) {
        fCurrentFadeMultiplier = 0.0f;
    } else if (m_eState == ASEC_FADE_IN && m_fFadeDuration > 0.0f) {
        fCurrentFadeMultiplier = m_fFadeTimer / m_fFadeDuration;
    }
    m_eState = ASEC_FADE_OUT;
    m_fFadeDuration = m_pxEvent->GetFadeOutDuration();
    m_fFadeTimer = fCurrentFadeMultiplier * m_fFadeDuration;
    if (m_fFadeTimer <= 0.0f) {
        StopPlaying();
        PlayNextIfRequired();
    }
}












// match: 0x011B8BE0
void Asura_Sound_Event_Controller::PlayNextIfRequired()
{
    if (m_bUseEventDuration && m_fEventDurationLeft <= 0.0f) {
        return;
    }
    bool bFinished;
    if (m_pxEvent->GetPlaybackType() == ASURA_PT_ALLSEQUENTIAL) {
        unsigned int uNextSample = m_uCurrentItem + 1;
        if (uNextSample < m_pxEvent->GetNumPlayables()) {
            m_uCurrentItem = uNextSample;
            const Asura_Sound_Playable *pxPlayable = m_pxEvent->GetPlayableSound(uNextSample);
            Play(pxPlayable, false, m_pxEvent, m_pxOwner);
            bFinished = false;
        } else {
            bFinished = true;
        }
    } else {
        bFinished = true;
    }
    if (bFinished) {
        if (m_pxEvent->IsLooping()) {
            m_xPlayParams = m_xInitialPlayParams;
            if (m_pxEvent->GetPlaybackType() != ASURA_PT_SIMULTANEOUS && m_pxEvent->GetPlaybackType() != ASURA_PT_VARIABLE) {
                m_uCurrentItem = 0;
                const Asura_Sound_Playable *pxPlayable = m_pxEvent->GetPlayableSound();
                Play(pxPlayable, true, m_pxEvent, m_pxOwner);
            } else {
                const Asura_Sound_Playable *pxPlayable = m_pxEvent->GetPlayableSound(m_uCurrentItem);
                Play(pxPlayable, true, m_pxEvent, m_pxOwner);
            }
            return;
        }
        m_bActive = false;
    }
}





















// match: 0x011B8E30
void Asura_Sound_Event_Controller::UpdateWhilePlaying(bool bMixerChanged)
{
    if (m_iSoundSystemHandle != ASURA_INVALID_HANDLE) {
        Asura_Audio_Voice *const pxVoice = Asura_Audio_System::GetVoice(m_iSoundSystemHandle);
        if (m_pxEvent->GetPlaybackType() == ASURA_PT_VARIABLE) {
            if (m_pxVariablePlayParams == NULL) {







                ASURA_ASSERT(m_pxVariablePlayParams, "");
                StopPlaying();
                return;
            }
            const bool bIgnoreGameSpeedPitch = Asura_Sound_Mixer_System::IsIgnoreGameSpeedPitch(m_xPlayParams.m_pxMixingChannel);
            const float fFrameTime = bIgnoreGameSpeedPitch ? Asura_Timers::GetFrameTime() : Asura_Timers::GetGameTimeSlice();
            bool bVolumeChanged = bMixerChanged || (m_pxVariablePlayParams->m_fTargetVolume != m_pxVariablePlayParams->m_fVolume);
            bool bPitchChanged = (m_pxVariablePlayParams->m_fTargetPitch != m_pxVariablePlayParams->m_fPitch);
            const Asura_Sound_VariableParams *pxVariableParams = m_pxEvent->GetVariableParams();
            m_pxVariablePlayParams->m_fVolumeTimer -= fFrameTime;
            if (m_pxVariablePlayParams->m_fVolumeTimer < 0.0f) {
                m_pxVariablePlayParams->m_fVolume = m_pxVariablePlayParams->m_fTargetVolume;
                m_pxVariablePlayParams->m_fTargetVolume = Asura_Random::GetFloat(m_pxEvent->GetMinVolume(), m_pxEvent->GetMaxVolume()) * m_xInitialPlayParams.m_fVolume * m_pxVariablePlayParams->m_fSampleVolume;
                m_pxVariablePlayParams->m_fVolumeTimer = Asura_Random::GetFloat(pxVariableParams->m_fMinInterval, pxVariableParams->m_fMaxInterval);
                float fTime = m_pxVariablePlayParams->m_fVolumeTimer * Asura_Random::GetFloat(pxVariableParams->m_fMinVolumeChangeTime, pxVariableParams->m_fMaxVolumeChangeTime);
                if (fTime > 0.0f) {
                    m_pxVariablePlayParams->m_fVolumeRateOfChange = (m_pxVariablePlayParams->m_fTargetVolume - m_pxVariablePlayParams->m_fVolume) / fTime;
                } else {
                    m_pxVariablePlayParams->m_fVolume = m_pxVariablePlayParams->m_fTargetVolume;
                    bVolumeChanged = true;
                }
            } else if (m_pxVariablePlayParams->m_fTargetVolume != m_pxVariablePlayParams->m_fVolume) {
                m_pxVariablePlayParams->m_fVolume += m_pxVariablePlayParams->m_fVolumeRateOfChange * fFrameTime;
                if ((m_pxVariablePlayParams->m_fVolume > m_pxVariablePlayParams->m_fTargetVolume && m_pxVariablePlayParams->m_fVolumeRateOfChange > 0.0f) ||
                    (m_pxVariablePlayParams->m_fVolume < m_pxVariablePlayParams->m_fTargetVolume && m_pxVariablePlayParams->m_fVolumeRateOfChange < 0.0f)) {
                    m_pxVariablePlayParams->m_fVolume = m_pxVariablePlayParams->m_fTargetVolume;
                }
            }
            m_fSoundPlayVolume = m_pxVariablePlayParams->m_fVolume;
            m_pxVariablePlayParams->m_fPitchTimer -= fFrameTime;
            if (m_pxVariablePlayParams->m_fPitchTimer < 0.0f) {
                m_pxVariablePlayParams->m_fPitch = m_pxVariablePlayParams->m_fTargetPitch;
                m_pxVariablePlayParams->m_fTargetPitch = Asura_Random::GetFloat(m_pxEvent->GetMinPitch(), m_pxEvent->GetMaxPitch()) * m_xInitialPlayParams.m_fPitch * m_pxVariablePlayParams->m_fSamplePitch;
                m_pxVariablePlayParams->m_fPitchTimer = Asura_Random::GetFloat(pxVariableParams->m_fMinInterval, pxVariableParams->m_fMaxInterval);
                float fTime = m_pxVariablePlayParams->m_fPitchTimer * Asura_Random::GetFloat(pxVariableParams->m_fMinPitchChangeTime, pxVariableParams->m_fMaxPitchChangeTime);
                if (fTime > 0.0f) {
                    m_pxVariablePlayParams->m_fPitchRateOfChange = (m_pxVariablePlayParams->m_fTargetPitch - m_pxVariablePlayParams->m_fPitch) / fTime;
                } else {
                    m_pxVariablePlayParams->m_fPitch = m_pxVariablePlayParams->m_fTargetPitch;
                    bPitchChanged = true;
                }
            } else if (m_pxVariablePlayParams->m_fTargetPitch != m_pxVariablePlayParams->m_fPitch) {
                m_pxVariablePlayParams->m_fPitch += m_pxVariablePlayParams->m_fPitchRateOfChange * fFrameTime;
                if ((m_pxVariablePlayParams->m_fPitch > m_pxVariablePlayParams->m_fTargetPitch && m_pxVariablePlayParams->m_fPitchRateOfChange > 0.0f) ||
                    (m_pxVariablePlayParams->m_fPitch < m_pxVariablePlayParams->m_fTargetPitch && m_pxVariablePlayParams->m_fPitchRateOfChange < 0.0f)) {
                    m_pxVariablePlayParams->m_fPitch = m_pxVariablePlayParams->m_fTargetPitch;
                }
            }
            m_fSoundPlayPitch = m_pxVariablePlayParams->m_fPitch;
            if (bVolumeChanged) {
                float fMixerVolumeScale = Asura_Sound_Mixer_System::GetMixerVolume(m_xPlayParams.m_pxMixingChannel);
                float fVolume = m_pxVariablePlayParams->m_fVolume * m_pxOwner->GetVolumeScaleIncludingFade() * fMixerVolumeScale;
                if (m_eState == ASEC_FADE_IN || m_eState == ASEC_FADE_OUT) {
                    fVolume *= (m_fFadeTimer / m_fFadeDuration);
                }
                if (pxVoice != NULL) {
                    pxVoice->SetVolume(fVolume);
                }
            }
            if (bPitchChanged) {
                float fPitch = m_pxVariablePlayParams->m_fPitch * m_pxOwner->GetPitchScale();
                if (pxVoice != NULL) {
                    pxVoice->SetPitch(fPitch);
                }
            }
            return;
        }
        if (bMixerChanged) {
            const bool bIgnoreGameSpeedPitch = Asura_Sound_Mixer_System::IsIgnoreGameSpeedPitch(m_xPlayParams.m_pxMixingChannel);
            float fMixerVolumeScale = Asura_Sound_Mixer_System::GetMixerVolume(m_xPlayParams.m_pxMixingChannel);
            float fVolume = m_pxOwner->GetVolumeScaleIncludingFade() * m_fSoundPlayVolume * fMixerVolumeScale;
            if (m_eState == ASEC_FADE_IN || m_eState == ASEC_FADE_OUT) {
                fVolume *= (m_fFadeTimer / m_fFadeDuration);
            }
            if (pxVoice != NULL) {
                pxVoice->SetVolume(fVolume);
                pxVoice->SetPitchUsesTimescale(!bIgnoreGameSpeedPitch);
                const float fMasterDSPWetDry = (m_xPlayParams.m_bUseMasterDSP ? 1.0f : 0.0f) * Asura_Sound_Mixer_System::GetMixerMasterDSPWetDryMix(m_xPlayParams.m_pxMixingChannel);
                const float fReverbSendLevel = (m_xPlayParams.m_bUseEnvReverb ? 1.0f : 0.0f) * Asura_Sound_Mixer_System::GetMixerReverbSendLevel(m_xPlayParams.m_pxMixingChannel);
                pxVoice->SetMasterDSPWetDry(fMasterDSPWetDry);
                pxVoice->SetReverbSendLevel(fReverbSendLevel);
            }
        }
    }
}





















































































// match: 0x011B9910
void Asura_Sound_Event_Controller::CreateSound(const Asura_Sound_Sample *pxSample, bool bLooping, const Asura_Sound_PlayParams &xParams)
{
    ASURA_ASSERT(m_iSoundSystemHandle == ASURA_INVALID_HANDLE, "handle already set");
    const bool bIsSpatial = (m_pxEvent->GetSpeakerMapping() == ASURA_ASM_SPATIAL);
    const bool bFilter = bIsSpatial;
    if (pxSample->m_bStreaming) {
        m_iSoundSystemHandle = Asura_Audio_System::CreateStreamingVoice(pxSample->GetWaveHash(), bFilter, false, 0.0f, m_pxEvent->GetDSPChainHash());
    } else {
        m_iSoundSystemHandle = Asura_Audio_System::CreateVoice(pxSample->GetWaveHash(), bFilter, false, m_pxEvent->GetDSPChainHash());
    }


























    ASURA_ASSERT(m_iSoundSystemHandle != ASURA_INVALID_HANDLE || !Asura_Audio_System::InitialisedOK(), "failed to create sound for sound event");
    if (m_iSoundSystemHandle == ASURA_INVALID_HANDLE) {
        return;
    }
    Asura_Audio_Voice *const pxVoice = Asura_Audio_System::GetVoice(m_iSoundSystemHandle);
    if (pxVoice == NULL) {
        return;
    }
    m_bSoundIsLooping = bLooping;
    m_fRemainingDelayTime = xParams.m_fDelay;
    m_fSoundPlayVolume = xParams.m_fVolume;
    float fMixerVolumeScale = Asura_Sound_Mixer_System::GetMixerVolume(xParams.m_pxMixingChannel);
    float fVolume = m_pxOwner->GetVolumeScaleIncludingFade() * xParams.m_fVolume * fMixerVolumeScale;
    pxVoice->SetVolume(fVolume);
    m_fSoundPlayPitch = xParams.m_fPitch;
    float fPitch = m_pxOwner->GetPitchScale() * xParams.m_fPitch;
    pxVoice->SetPitch(fPitch);
    const bool bIgnoreGameSpeedPitch = Asura_Sound_Mixer_System::IsIgnoreGameSpeedPitch(m_xPlayParams.m_pxMixingChannel);
    pxVoice->SetPitchUsesTimescale(!bIgnoreGameSpeedPitch);
    const bool bDoppler = xParams.m_bUseDoppler && Asura_Sound_Mixer_System::GetMixerUseDoppler(m_xPlayParams.m_pxMixingChannel);
    const bool bDistanceFilter = bIsSpatial && xParams.m_bUseDistanceFilter && Asura_Sound_Mixer_System::GetMixerUseDistanceFilter(m_xPlayParams.m_pxMixingChannel);
    const bool bOcclusion = bIsSpatial && xParams.m_bUseOcclusion && Asura_Sound_Mixer_System::GetMixerUseOcclusion(m_xPlayParams.m_pxMixingChannel);
    const bool bSideChainSource = xParams.m_bIsSideChainSource && Asura_Sound_Mixer_System::GetMixerUseSidechainCompression();
    const float fMasterDSPWetDry = (xParams.m_bUseMasterDSP ? 1.0f : 0.0f) * Asura_Sound_Mixer_System::GetMixerMasterDSPWetDryMix(m_xPlayParams.m_pxMixingChannel);
    const float fReverbSendLevel = (xParams.m_bUseEnvReverb ? 1.0f : 0.0f) * Asura_Sound_Mixer_System::GetMixerReverbSendLevel(m_xPlayParams.m_pxMixingChannel);
    pxVoice->SetReverbSendLevel(fReverbSendLevel);
    pxVoice->SetUsingDistanceFiltering(bDistanceFilter);
    pxVoice->SetUsingDoppler(bDoppler);
    pxVoice->SetUsingOcclusion(bOcclusion);
    pxVoice->SetMasterDSPWetDry(fMasterDSPWetDry);
    pxVoice->SetIsSidechainSource(bSideChainSource);
    pxVoice->SetInnerRadiusDoesNotSpacialise(!xParams.m_bSpatialiseInner);
    const Asura_Phonon *pxPhonon = m_pxOwner->GetPhonon();
    if (pxPhonon != NULL) {
        m_bSoundUsesPosition = true;
        pxVoice->SetPos(pxPhonon->GetPosition());
        bool bUseCuboidFalloff = pxPhonon->GetUseCuboidFalloff();
        if (bUseCuboidFalloff) {
            const Asura_Quat &xOrient = pxPhonon->GetUseOrient() ? pxPhonon->GetOrient() : Asura_Maths::IdentityQuat;
            pxVoice->SetCuboid(pxPhonon->GetInnerCuboidRadius(), pxPhonon->GetOuterCuboidRadius(), xOrient);
        } else {
            pxVoice->SetRadii(pxPhonon->GetInnerRadius(), pxPhonon->GetOuterRadius());
        }
        if (pxPhonon->GetUseClipVolume()) {
            pxVoice->SetInvertClipVolume(pxPhonon->GetInvertClipVolume());
            pxVoice->SetClipVolume(pxPhonon->GetClipVolume());
            pxVoice->SetClipFadeRange(pxPhonon->GetClipFadeRange());
        }
    } else if (m_pxOwner->GetUsePosition()) {
        m_bSoundUsesPosition = true;
        pxVoice->SetPos(m_pxOwner->GetPosition());
        pxVoice->SetRadii(m_pxEvent->GetInnerRadius(), m_pxEvent->GetOuterRadius());
    }
    pxVoice->SetHasPosition(m_bSoundUsesPosition);
    if (m_bSoundUsesPosition) {
        pxVoice->SetAxDGraph(xParams.m_pxAxDGraph);
    }
    pxVoice->SetSpeakerMappingType(m_pxEvent->GetSpeakerMapping());
    if (m_pxEvent->GetSpeakerMapping() == ASURA_ASM_SPATIAL) {
        pxVoice->SetSpatialisationSource(m_pxEvent->GetSpatialSource());
        if (m_pxEvent->GetSpatialSource() == ASURA_SS_FIXED) {
            pxVoice->SetFixedSoundFieldPos(Asura_Vector_2(xParams.m_xSurroundPan.m_fPan * 2.0f - 1.0f, xParams.m_xSurroundPan.m_fFade * 2.0f - 1.0f));
        } else if (m_pxEvent->GetSpatialSource() == ASURA_SS_RANDOM) {
            pxVoice->SetRandomPos(m_xRandomPos);
        }
    } else {
        pxVoice->SetRearFill(m_pxEvent->GetUpmix() == ASURA_AU_QUAD);
    }
    if (m_fRemainingDelayTime == 0.0f) {
        StartPlaying();
        return;
    }
    m_eState = ASEC_INITIAL_DELAY;
}














































// match: 0x011BA730
bool Asura_Sound_Event_Controller::IsLooping() const
{
    return m_pxEvent->IsEndlessPlayback();
}




























// match: 0x011BA790
void Asura_Sound_Event_Controller::VolumeScaleUpdated(float fNewVolScale)
{
    if (m_iSoundSystemHandle != ASURA_INVALID_HANDLE) {
        float fMixerVolumeScale = Asura_Sound_Mixer_System::GetMixerVolume(m_xPlayParams.m_pxMixingChannel);
        const float fVolume = m_fSoundPlayVolume * fNewVolScale * fMixerVolumeScale;
        Asura_Audio_Voice *const pxVoice = Asura_Audio_System::GetVoice(m_iSoundSystemHandle);
        if (pxVoice != NULL) {
            pxVoice->SetVolume(fVolume);
        }
    }
}



// match: 0x011BA850
void Asura_Sound_Event_Controller::PitchScaleUpdated(float fNewPitchScale)
{
    if (m_iSoundSystemHandle != ASURA_INVALID_HANDLE) {
        const float fPitch = m_fSoundPlayPitch * fNewPitchScale;
        Asura_Audio_Voice *const pxVoice = Asura_Audio_System::GetVoice(m_iSoundSystemHandle);
        if (pxVoice != NULL) {
            pxVoice->SetPitch(fPitch);
        }
    }
}



// match: 0x011BA900
void Asura_Sound_Event_Controller::PositionUpdated(const Asura_Vector_3 &xNewPos)
{
    if (m_iSoundSystemHandle != ASURA_INVALID_HANDLE && m_bSoundUsesPosition) {
        Asura_Audio_Voice *const pxVoice = Asura_Audio_System::GetVoice(m_iSoundSystemHandle);
        if (pxVoice != NULL) {
            pxVoice->SetPos(xNewPos);
        }
    }
}
























// match: 0x011BA9A0
unsigned int Asura_Sound_Event_Controller::GetNumSubControllers() const
{
    unsigned int uNum = 0;
    for (unsigned int u = 0; u < uASURA_SOUND_EVENT_MAX_FOR_SIMULTANEOUS_PLAY; ++u) {
        if (m_apxNextController[u] != NULL) {
            uNum += m_apxNextController[u]->GetNumSubControllers() + 1;
        } else {
            break;
        }
    }
    return uNum;
}




// match: 0x011BAA50
bool Asura_Sound_Event_Controller::IsUsingVoice() const
{
    return true;
}
// match: 0x011BAA90
void Asura_Sound_Event_Controller::InitialiseVariablePlayback(const Asura_Sound_PlayParams *pxPlayParams, const Asura_Sound_Sample *pxSample)
{
    if (m_pxVariablePlayParams == NULL) {
        m_pxVariablePlayParams = new Asura_Sound_VariablePlayParams;
    }
    m_pxVariablePlayParams->m_fPitch = pxPlayParams->m_fPitch;
    m_pxVariablePlayParams->m_fVolume = pxPlayParams->m_fVolume;
    m_pxVariablePlayParams->m_fTargetPitch = pxPlayParams->m_fPitch;
    m_pxVariablePlayParams->m_fTargetVolume = pxPlayParams->m_fVolume;
    m_pxVariablePlayParams->m_fSampleVolume = pxSample->m_fVolume;
    m_pxVariablePlayParams->m_fSamplePitch = pxSample->m_fPitch;
    m_pxVariablePlayParams->m_fVolumeTimer = 0.0f;
    m_pxVariablePlayParams->m_fPitchTimer = 0.0f;
    m_pxVariablePlayParams->m_fVolumeRateOfChange = 0.0f;
    m_pxVariablePlayParams->m_fPitchRateOfChange = 0.0f;
}
