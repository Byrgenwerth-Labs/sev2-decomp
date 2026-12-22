#include "Sound/Asura_Dialogue_Playback.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_Maths.h"
#include "Core/Asura_Timers.h"
#include "Cutscene/Asura_Cutscene_Actor.h"
#include "Cutscene/Asura_Cutscene_System.h"
#include "Entity/Asura_Entity.h"
#include "FacialAnimation/Asura_FacialAnimation_AnimationHandler.h"
#include "FacialAnimation/Asura_FacialAnimation_System.h"
#include "Network/Asura_Network.h"
#include "Network/Asura_Player.h"
#include "Sound/Asura_Audio_System.h"
#include "Sound/Asura_Audio_Voice.h"
#include "Sound/Asura_Dialogue.h"
#include "Sound/Asura_Dialogue_System.h"
#include "Sound/Asura_Sound_Event_Storage.h"
#include "Sound/Asura_Sound_Event_System.h"
#include "Sound/Asura_Sound_Mixer.h"






















// match: 0x01194DE0
Asura_Dialogue_ActiveLine::Asura_Dialogue_ActiveLine(int iHandle)
    : m_uLineHash(0),
      m_uSpeaker(ASURA_GUID_UNREGISTERED),
      m_uEventTemplate(0),
      m_iDialogueVoice(ASURA_INVALID_HANDLE),
      m_iSoundEventHandle(ASURA_INVALID_HANDLE),
      m_bNeedToPerformPostPlayActions(false),
      m_bUsePositionOverride(false),
      m_bHasAppliedMixerPreset(false),
      m_bIsReleased(false),
      m_uGuidForNotification(ASURA_GUID_UNREGISTERED),
      m_iNotificationData(0),
      m_ucPriority(0),
      m_fSubtitleTimer(0.0f),
      m_iHandle(iHandle),
      m_eState(STATE_IDLE),
      m_bPaused(false)







{
    ASURA_ASSERT(iHandle != ASURA_INVALID_HANDLE, "Active dialogue line given an invalid handle");
}

// match: 0x01194F50
Asura_Dialogue_ActiveLine::~Asura_Dialogue_ActiveLine()
{


    const Asura_Dialogue_Event_Template *pxTemplate = Asura_Dialogue_Storage::FindEventTemplate(m_uEventTemplate);
    if (pxTemplate != NULL && m_bHasAppliedMixerPreset)
    {
        Asura_Sound_Mixer_System::UnqueuePreset(pxTemplate->m_uMixerPreset, -1.0f);
    }



    StopPlayback();
}

// match: 0x01194FF0
void Asura_Dialogue_ActiveLine::Play(const unsigned int uLineHash, const unsigned int uSpeaker, const unsigned int uEventTemplate)
{
    ASURA_ASSERT(m_iDialogueVoice == ASURA_INVALID_HANDLE, "Audio voice handle is still valid in active dialogue line");
    ASURA_ASSERT(m_iSoundEventHandle == ASURA_INVALID_HANDLE, "Audio voice handle is still valid in active dialogue line");
    ASURA_ASSERT(m_eState == STATE_IDLE, "Active dialogue line should be idle");



    m_uLineHash = uLineHash;
    m_uSpeaker = uSpeaker;
    m_uEventTemplate = uEventTemplate;



    ChangeState(STATE_INTRO);
}
// match: 0x01195190
bool Asura_Dialogue_ActiveLine::PlayLine()
{


    const Asura_Dialogue_Line *pxLine = Asura_Dialogue_Storage::FindLine(m_uLineHash);

    if (pxLine == NULL)
    {
        ASURA_ASSERT(false, "Failed to find dialogue line");
        return false;
    }

    const Asura_Dialogue_Event_Template *pxEventTemplate = Asura_Dialogue_Storage::FindEventTemplate(m_uEventTemplate);

    if (pxEventTemplate == NULL)
    {
        ASURA_ASSERT(false, "Failed to find dialogue event template, using default");

        pxEventTemplate = Asura_Dialogue_Storage::FindEventTemplate(0x5C13D641);
        if (pxEventTemplate == NULL)
        {
            ASURA_ASSERT(false, "Fauled to find default dialogue event template");
            return false;
        }
    }

    const Asura_Dialogue_Line_Template *pxLineTemplate = Asura_Dialogue_Storage::FindLineTemplate(pxLine->GetLineTemplateHash());

    if (pxLineTemplate == NULL)
    {
        ASURA_ASSERT(false, "Failed to find dialogue line template, using default");

        pxLineTemplate = Asura_Dialogue_Storage::FindLineTemplate(0x5C13D641);
        if (pxLineTemplate == NULL)
        {
            ASURA_ASSERT(false, "Fauled to find default dialogue line template");
            return false;
        }
    }



    if (Asura_Dialogue_System::GetProjectVoiceCreateEvent())
    {
        m_iDialogueVoice = Asura_Dialogue_System::GetProjectVoiceCreateEvent()(*pxLine, m_uSpeaker, 1.0f);

        if (!StartVoice(*pxLine))
        {
            return false;
        }
    }

    unsigned int uWave = pxLine->GetSoundHash();
















    Asura_Vector_3 xPosition;
    bool bHavePosition = GetSoundPosition(xPosition);

    if (pxEventTemplate != NULL && !pxEventTemplate->m_bVoiceover)
    {





        if (!bHavePosition)
        {

            return false;
        }
    }


    bool bUseOcclusion = true;
    bUseOcclusion &= !pxEventTemplate->m_bVoiceover;
    bUseOcclusion &= pxEventTemplate->m_bUseOcclusion;
    bUseOcclusion &= Asura_Sound_Mixer_System::GetMixerUseOcclusion(pxEventTemplate->GetMixerChannel());
    bUseOcclusion &= bHavePosition;

    bool bUseDistanceFiltering = true;
    bUseDistanceFiltering &= !pxEventTemplate->m_bVoiceover;
    bUseDistanceFiltering &= pxEventTemplate->m_bUseDistanceFilter;
    bUseDistanceFiltering &= Asura_Sound_Mixer_System::GetMixerUseDistanceFilter(pxEventTemplate->GetMixerChannel());
    bUseDistanceFiltering &= bHavePosition;

    const bool bUseVoiceFilter = bHavePosition || bUseOcclusion || bUseDistanceFiltering;

    if (pxLineTemplate->m_bStreamed)
    {
        m_iDialogueVoice = Asura_Audio_System::CreateStreamingVoice(uWave, bUseVoiceFilter, false, 0.0f, pxEventTemplate->m_uDSPChain);
    }
    else
    {
        m_iDialogueVoice = Asura_Audio_System::CreateVoice(uWave, bUseVoiceFilter, false, pxEventTemplate->m_uDSPChain);
    }

    if (m_iDialogueVoice == ASURA_INVALID_HANDLE)
    {
        return false;
    }



    Asura_Audio_Voice *const pxVoice = Asura_Audio_System::GetVoice(m_iDialogueVoice);

    if (pxVoice == NULL)
    {
        return false;
    }

    const float fVolume = Asura_Sound_Mixer_System::GetMixerVolume(pxEventTemplate->GetMixerChannel()) * pxEventTemplate->m_fGain;
    const bool bIgnoreGameSpeedPitch = Asura_Sound_Mixer_System::IsIgnoreGameSpeedPitch(pxEventTemplate->GetMixerChannel());
    const bool bSidechain = pxEventTemplate->m_bSidechainSource && Asura_Sound_Mixer_System::GetMixerUseSidechainCompression();

    const float fReverbSendLevel = pxEventTemplate->m_bUseEnvironmentalReverb && Asura_Sound_Mixer_System::GetMixerReverbSendLevel(pxEventTemplate->GetMixerChannel()) != 0.0f;
    const float fMasterDSPWetDry = Asura_Sound_Mixer_System::GetMixerMasterDSPWetDryMix(pxEventTemplate->GetMixerChannel());

    pxVoice->SetVolume(fVolume);
    pxVoice->SetReverbSendLevel(fReverbSendLevel);
    pxVoice->SetUsingOcclusion(bUseOcclusion);
    pxVoice->SetUsingDistanceFiltering(bUseDistanceFiltering);
    pxVoice->SetPitchUsesTimescale(!bIgnoreGameSpeedPitch);
    pxVoice->SetIsSidechainSource(bSidechain);
    pxVoice->SetMasterDSPWetDry(fMasterDSPWetDry);

    if (!IsVoiceOver() && bHavePosition)
    {
        pxVoice->SetSpeakerMappingType(ASURA_ASM_SPATIAL);
        pxVoice->SetHasPosition(true);
        pxVoice->SetPos(xPosition);
        pxVoice->SetRadii(pxEventTemplate->m_fInnerRange, pxEventTemplate->m_fOuterRange);
    }

    if (m_bPaused)
    {
        pxVoice->Pause();
    }
    StartVoice(*pxLine);

    m_bNeedToPerformPostPlayActions = true;

    return true;
}
// match: 0x01195AE0
void Asura_Dialogue_ActiveLine::PlaySoundEvent(unsigned int uEvent)
{
    if (uEvent == 0)
    {
        return;
    }

    const Asura_Dialogue_Event_Template *pxEventTemplate = Asura_Dialogue_Storage::FindEventTemplate(m_uEventTemplate);
    m_iSoundEventHandle = ASURA_INVALID_HANDLE;

    const Asura_Sound_Event *pxEvent = Asura_Sound_Event_Storage::FindEvent(uEvent);
    if (pxEvent)
    {
        Asura_Vector_3 xPosition;
        bool bHavePosition = GetSoundPosition(xPosition);

        if (pxEventTemplate != NULL && !pxEventTemplate->m_bVoiceover)
        {





            if (!bHavePosition)
            {
                return;
            }
        }


        Asura_Sound_Event_System::PlayEvent(pxEvent, &m_iSoundEventHandle, bHavePosition ? &xPosition : NULL, 1.0f, ASURA_GUID_UNREGISTERED, 1.0f);
    }
}
// match: 0x01195C30
void Asura_Dialogue_ActiveLine::ChangeState(Asura_Dialogue_ActiveLine::STATE eNewState)
{
    StopPlayback();

    const Asura_Dialogue_Event_Template *pxEventTemplate = Asura_Dialogue_Storage::FindEventTemplate(m_uEventTemplate);
    ASURA_ASSERTF((pxEventTemplate != NULL), "Failed to find event template '0x%x'", m_uEventTemplate);
    if (pxEventTemplate)
    {
        switch (eNewState)
        {


        // guess: STATE_IDLE: the target has a case that only breaks here (+0x00CD, line 310), and no compare that tells its value
        case STATE_IDLE:
            break;

        case STATE_INTRO:

            PlaySoundEvent(pxEventTemplate->m_uIntroSoundEvent);

            break;

        case STATE_PLAY_LINE:

            PlaySoundEvent(pxEventTemplate->m_uDuringSoundEvent);
            PlayLine();

            break;

        case STATE_OUTRO:

            PlaySoundEvent(pxEventTemplate->m_uOutroSoundEvent);

            break;
        }
    }







    m_eState = eNewState;
}
// match: 0x01195DA0
void Asura_Dialogue_ActiveLine::Update()
{
    if (m_fSubtitleTimer > 0.0f)
    {
        m_fSubtitleTimer -= Asura_Timers::GetGameTimeSlice();
    }

    if (m_eState == STATE_IDLE)
    {
        return;
    }

    if (m_bPaused)
    {
        return;
    }



    Asura_Audio_Voice *pxDlgVoice = Asura_Audio_System::GetVoice(m_iDialogueVoice);
    if (!IsVoiceOver())
    {
        Asura_Vector_3 xPosition;
        if (GetSoundPosition(xPosition))
        {
            if (pxDlgVoice)
            {
                pxDlgVoice->SetPos(xPosition);
            }
            if (Asura_Sound_Event_System::IsPlaying(m_iSoundEventHandle))
            {
                Asura_Sound_Event_System::UpdatePosition(m_iSoundEventHandle, xPosition);
            }
        }
        else
        {






            ChangeState(STATE_IDLE);
            return;
        }
    }




    switch (m_eState)
    {
    case STATE_INTRO:

        if (!Asura_Sound_Event_System::IsPlaying(m_iSoundEventHandle))
        {
            ChangeState(STATE_PLAY_LINE);
        }

        break;

    case STATE_PLAY_LINE:

        if (pxDlgVoice == NULL || !pxDlgVoice->IsPlaying())
        {
            ChangeState(STATE_OUTRO);
            break;
        }



        if (!pxDlgVoice->IsPreparing() && m_bNeedToPerformPostPlayActions)
        {
            PerformPostPlayActions();
        }

        if (pxDlgVoice && pxDlgVoice->IsPlaying())
        {
            const Asura_Dialogue_Event_Template *pxEventTemplate = Asura_Dialogue_Storage::FindEventTemplate(m_uEventTemplate);
            if (pxEventTemplate)
            {
                const float fVolume = Asura_Sound_Mixer_System::GetMixerVolume(pxEventTemplate->GetMixerChannel()) * pxEventTemplate->m_fGain;
                const float fReverbSendLevel = pxEventTemplate->m_bUseEnvironmentalReverb && Asura_Sound_Mixer_System::GetMixerReverbSendLevel(pxEventTemplate->GetMixerChannel()) != 0.0f;
                const float fMasterDSPWetDry = Asura_Sound_Mixer_System::GetMixerMasterDSPWetDryMix(pxEventTemplate->GetMixerChannel());

                pxDlgVoice->SetVolume(fVolume);
                pxDlgVoice->SetReverbSendLevel(fReverbSendLevel);
                pxDlgVoice->SetMasterDSPWetDry(fMasterDSPWetDry);
            }
        }

        break;

    case STATE_OUTRO:

        if (!Asura_Sound_Event_System::IsPlaying(m_iSoundEventHandle))
        {
            ChangeState(STATE_IDLE);
        }

        break;

    case STATE_RESTORING:



        ChangeState(STATE_INTRO);
        break;
    default:
        break;
    }

}

// match: 0x01196190
bool Asura_Dialogue_ActiveLine::IsPlaying() const
{
    if (m_fSubtitleTimer > 0.0f)
    {
        return true;
    }

    return m_eState != STATE_IDLE;
}

// match: 0x011961F0
bool Asura_Dialogue_ActiveLine::GetSoundPosition(Asura_Vector_3 &xPos) const
{


    if (m_uSpeaker != ASURA_GUID_UNREGISTERED)
    {
        bool bFoundSpeaker = false;

        const Asura_Entity_Client *pxEntity = FindEntity();
        if (pxEntity)
        {
            bFoundSpeaker = pxEntity->GetPositionForDialogue(xPos);

            ASURA_ASSERTF(bFoundSpeaker, "Entity %d (Classification %s) does not support character mappings", pxEntity->GetGuid(), Asura_Network::GetEntityClassificationDesc(pxEntity->GetClassification()));
        }
        if (!bFoundSpeaker)
        {
            const Asura_Cutscene_Actor *pxActor = FindActor();
            if (pxActor)
            {
                xPos = pxActor->GetPositionForDialogue();
                bFoundSpeaker = true;
            }
        }
        if (!bFoundSpeaker)
        {
            const Asura_Entity_Player *pxPlayer = FindPlayer();
            if (pxPlayer)
            {
                bFoundSpeaker = pxPlayer->GetPositionForDialogue(xPos);

                ASURA_ASSERTF(bFoundSpeaker, "Entity %d (Classification %s) does not support character mappings", pxPlayer->GetGuid(), Asura_Network::GetEntityClassificationDesc(pxPlayer->GetClassification()));
            }
        }














        if (!bFoundSpeaker)
        {
            return false;
        }

        if (m_bUsePositionOverride)
        {
            xPos = m_xPosition;
        }

        return true;
    }

    if (m_bUsePositionOverride)
    {
        xPos = m_xPosition;
        return true;
    }

    return false;
}

// match: 0x01196550
const Asura_Entity_Client *Asura_Dialogue_ActiveLine::FindEntity() const
{
    const Asura_Entity_Client *pxClient = Asura_Entity_Client::FindEntity(m_uSpeaker, true);

    if (pxClient == NULL || !pxClient->GetCanPlayDialogue())
    {

        return NULL;
    }

    return pxClient;
}
// match: 0x011965F0
const Asura_Cutscene_Actor *Asura_Dialogue_ActiveLine::FindActor() const
{
    const Asura_Cutscene_Actor *pxActor = Asura_Cutscene_System::FindCutsceneActor(m_uSpeaker);
    return pxActor;
}
// match: 0x011966B0
const Asura_Entity_Player *Asura_Dialogue_ActiveLine::FindPlayer() const
{
    const Asura_Entity_Player *pxPlayer = Asura_Entity_Player::FindEntity(m_uSpeaker);
    return pxPlayer;
}

// match: 0x01196710
void Asura_Dialogue_ActiveLine::PerformPostPlayActions()
{
    m_bNeedToPerformPostPlayActions = false;

    const Asura_Dialogue_Line *pxLine = Asura_Dialogue_Storage::FindLine(m_uLineHash);

    if (pxLine == NULL)
    {
        return;
    }

    const Asura_Dialogue_Event_Template *pxTemplate = Asura_Dialogue_Storage::FindEventTemplate(m_uEventTemplate);



    if (m_uSpeaker != ASURA_GUID_UNREGISTERED && pxLine->GetAnimation())
    {
        Asura_Dialogue_System::TriggerAnimation(m_uSpeaker, pxLine->GetAnimation());
    }



    bool bShowSubtitle = !(pxTemplate && pxTemplate->m_bNoSubtitle);

    if ((bShowSubtitle && Asura_Dialogue_System::GetShowSubtitles()) || pxLine->GetAlwaysShowSubtitle())
    {
        const wchar_t *wszText = pxLine->GetText();
        if (wszText && wszText[0])
        {
            float fSubtitleDuration = pxLine->GetSoundLength();
            const bool bBaseSubtitleOnText = pxTemplate && pxTemplate->m_bBaseSubtitleDurationOnText;
            if (bBaseSubtitleOnText)
            {

                fSubtitleDuration = CalculateSubtitleDuration(wszText);
                m_fSubtitleTimer = fSubtitleDuration;
            }

            Asura_Dialogue_System::SetCurrentDialogueLine(pxLine, m_uSpeaker, fSubtitleDuration, bBaseSubtitleOnText);
        }
    }
















    if (m_uSpeaker != ASURA_GUID_UNREGISTERED)
    {
        Asura_FacialAnimation_AnimationHandler *pxAnimationHandler = Asura_FacialAnimation_System::FindAnimationHandler(m_uSpeaker);

        if (pxAnimationHandler)
        {
            pxAnimationHandler->PlayFaceAnimation(*pxLine, m_iDialogueVoice);
        }
    }




    const unsigned int uMixerPreset = pxTemplate ? pxTemplate->m_uMixerPreset : 0;
    if (uMixerPreset && !m_bHasAppliedMixerPreset)
    {
        m_bHasAppliedMixerPreset = Asura_Sound_Mixer_System::QueuePreset(uMixerPreset, -1.0f);
    }
}

// match: 0x01196B00
float Asura_Dialogue_ActiveLine::CalculateSubtitleDuration(const wchar_t *wszText)
{
    ASURA_ASSERT(wszText, "");


    int iLength = Asura_StringUtil::GetLength(wszText);
    return Asura_Maths::Max<float>(1.0f, iLength / 12.0f);
}

// match: 0x01196C70
void Asura_Dialogue_ActiveLine::SetPosition(const Asura_Vector_3 &xPosition)
{
    m_xPosition = xPosition;
    m_bUsePositionOverride = true;
}

// match: 0x01196CE0
bool Asura_Dialogue_ActiveLine::IsVoiceOver() const
{
    const Asura_Dialogue_Event_Template *pxEventTemplate = Asura_Dialogue_Storage::FindEventTemplate(m_uEventTemplate);
    if (pxEventTemplate)
    {
        return pxEventTemplate->m_bVoiceover;
    }
    return false;
}

// match: 0x01196D60
void Asura_Dialogue_ActiveLine::Release()
{
    m_bIsReleased = true;
}

// match: 0x01196DA0
bool Asura_Dialogue_ActiveLine::IsReleased() const
{
    return m_bIsReleased;
}

// match: 0x01196DE0
bool Asura_Dialogue_ActiveLine::IsGuidSpeaking(unsigned int uGuid) const
{
    return IsPlaying() && m_uSpeaker == uGuid;
}
// match: 0x01196E70
void Asura_Dialogue_ActiveLine::SetGuidForNotifiction(unsigned int uGuid, int iData)
{
    ASURA_ASSERT(m_uGuidForNotification == ASURA_GUID_UNREGISTERED, "Guid for notification already set");
    m_uGuidForNotification = uGuid;
    m_iNotificationData = iData;
}

// match: 0x01196F40
bool Asura_Dialogue_ActiveLine::GetGuidForNotification(unsigned int &uGuid, int &iData) const
{
    if (m_uGuidForNotification == ASURA_GUID_UNREGISTERED)
    {
        uGuid = ASURA_GUID_UNREGISTERED;
        iData = 0;
        return false;
    }

    uGuid = m_uGuidForNotification;
    iData = m_iNotificationData;

    return true;
}

// match: 0x01196FC0
unsigned int Asura_Dialogue_ActiveLine::GetSpeaker() const
{
    return m_uSpeaker;
}

// match: 0x01197000
unsigned int Asura_Dialogue_ActiveLine::GetLineHash() const
{
    return m_uLineHash;
}

// match: 0x01197040
void Asura_Dialogue_ActiveLine::SetPriority(unsigned char ucPriority)
{
    m_ucPriority = ucPriority;
}

// match: 0x01197090
unsigned char Asura_Dialogue_ActiveLine::GetPriority() const
{
    return m_ucPriority;
}
// match: 0x011970D0
int Asura_Dialogue_ActiveLine::GetHandle() const
{
    return m_iHandle;
}
// match: 0x01197110
void Asura_Dialogue_ActiveLine::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uIN_GAME_CHUNK_VERSION;
    xStream << m_iHandle;
    xStream << m_uLineHash;
    xStream << m_uSpeaker;
    xStream << m_uEventTemplate;
    xStream << m_xPosition;
    xStream << m_bUsePositionOverride;
    xStream << m_bIsReleased;
    xStream << m_uGuidForNotification;
    xStream << m_iNotificationData;
    xStream << m_ucPriority;



}
// match: 0x01197230
bool Asura_Dialogue_ActiveLine::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion != uIN_GAME_CHUNK_VERSION)
    {
        return false;
    }

    xStream >> m_iHandle;
    xStream >> m_uLineHash;
    xStream >> m_uSpeaker;
    xStream >> m_uEventTemplate;
    xStream >> m_xPosition;
    xStream >> m_bUsePositionOverride;
    xStream >> m_bIsReleased;
    xStream >> m_uGuidForNotification;
    xStream >> m_iNotificationData;
    xStream >> m_ucPriority;




    m_eState = STATE_RESTORING;

    return true;
}
// match: 0x011973A0
void Asura_Dialogue_ActiveLine::Pause()
{
    if (m_bPaused)
    {
        return;
    }

    if (m_iDialogueVoice != ASURA_INVALID_HANDLE)
    {
        Asura_Audio_Voice *pxDlgVoice = Asura_Audio_System::GetVoice(m_iDialogueVoice);
        if (pxDlgVoice)
        {
            pxDlgVoice->Pause();
        }
    }

    m_bPaused = true;
}
// match: 0x01197450
void Asura_Dialogue_ActiveLine::Unpause()
{
    if (!m_bPaused)
    {
        return;
    }

    if (m_iDialogueVoice != ASURA_INVALID_HANDLE)
    {
        Asura_Audio_Voice *pxDlgVoice = Asura_Audio_System::GetVoice(m_iDialogueVoice);
        if (pxDlgVoice)
        {
            pxDlgVoice->Unpause();
        }
    }

    m_bPaused = false;
}
// match: 0x01197500
bool Asura_Dialogue_ActiveLine::StartVoice(const Asura_Dialogue_Line &xLine)
{
    if (m_iDialogueVoice == ASURA_INVALID_HANDLE)
    {
        return false;
    }
    else
    {
        Asura_Audio_Voice *const pxVoice = Asura_Audio_System::GetVoice(m_iDialogueVoice);
        pxVoice->Start();
























        return true;
    }
}
// match: 0x01197590
void Asura_Dialogue_ActiveLine::StopPlayback()
{
    const Asura_Dialogue_Line *pxLine = Asura_Dialogue_Storage::FindLine(m_uLineHash);





    if (m_uSpeaker != ASURA_GUID_UNREGISTERED)
    {
        Asura_FacialAnimation_AnimationHandler *pxAnimationHandler = Asura_FacialAnimation_System::FindAnimationHandler(m_uSpeaker);

        if (pxAnimationHandler)
        {
            const unsigned int uFaceAnimationHash = !pxLine ? 0 : pxAnimationHandler->GetFaceAnimationHash(*pxLine);

            if (uFaceAnimationHash)
            {
                pxAnimationHandler->StopFaceAnimation(uFaceAnimationHash);
            }
        }
    }





    if (m_uSpeaker != ASURA_GUID_UNREGISTERED && pxLine && pxLine->GetAnimation())
    {
        Asura_Dialogue_System::TriggerAnimation(m_uSpeaker, 0);
    }














    Asura_Audio_System::DestroyVoice(m_iDialogueVoice);
    Asura_Sound_Event_System::Stop(m_iSoundEventHandle, -1.0f, true);

    m_iDialogueVoice = ASURA_INVALID_HANDLE;
    m_iSoundEventHandle = ASURA_INVALID_HANDLE;













    if (pxLine)
    {
        Asura_Dialogue_System::RemoveCurrentDialogueLine(pxLine);
    }
}



// match: 0x01197770
Asura_Dialogue_ActiveEvent::Asura_Dialogue_ActiveEvent(int iHandle)
    : m_uEventHash(0),
      m_iLastLinePlayed(-1),
      m_pxActiveLine(NULL),
      m_fDelayCounter(0.0f),
      m_uSpeakerGuid(ASURA_GUID_UNREGISTERED),
      m_pxCharacterMap(NULL),
      m_bUsePositionOverride(false),
      m_bIsReleased(false),
      m_eState(STATE_COMPLETED),
      m_iHandle(iHandle),
      m_bPaused(false)

{
    ASURA_ASSERT(iHandle != ASURA_INVALID_HANDLE, "Active dialogue event given an invalid handle");
}

// match: 0x011978B0
Asura_Dialogue_ActiveEvent::~Asura_Dialogue_ActiveEvent()
{
    if (m_eState == STATE_PLAYLINE)
    {


        const Asura_Dialogue_Event *pxEvent = Asura_Dialogue_Storage::FindEvent(m_uEventHash);
        if (pxEvent)
        {
            pxEvent->DecrementBufferReferenceCount(m_iLastLinePlayed);
        }

        delete m_pxActiveLine;
    }

    delete m_pxCharacterMap;
}




// match: 0x01197AB0
bool Asura_Dialogue_ActiveEvent::Play(const unsigned int uEventHash, const Asura_Dialogue_CharacterMappingList *pxCharacterMap, const unsigned int *puSpeakerGuid, const Asura_Vector_3 *pxPositionOverride)
{
    m_uEventHash = uEventHash;


    ASURA_ASSERT(pxCharacterMap || puSpeakerGuid || pxPositionOverride || IsVoiceOver(), "No character mapping, speaker or position specified for dialogue playback");

    ASURA_ASSERT(m_iLastLinePlayed == -1, "Triggering active event to play more than once?");

    const Asura_Dialogue_Event *pxEvent = Asura_Dialogue_Storage::FindEvent(m_uEventHash);
    if (!pxEvent)
    {
        ASURA_ASSERT(false, "Failed to find event");
        m_eState = STATE_COMPLETED;
        return false;
    }

    pxEvent->UpdateLastPlayedTime();

    if (puSpeakerGuid)
    {
        m_uSpeakerGuid = *puSpeakerGuid;
    }

    if (pxCharacterMap)
    {
        m_pxCharacterMap = new Asura_Dialogue_CharacterMappingList(pxCharacterMap);
    }

    if (pxPositionOverride)
    {
        m_xPositionOverride = *pxPositionOverride;
        m_bUsePositionOverride = true;
    }

    if (pxEvent->GetPlaybackDelayMax() > 0.0f)
    {
        m_fDelayCounter = Asura_Random::GetFloat(pxEvent->GetPlaybackDelayMin(), pxEvent->GetPlaybackDelayMax());
        m_eState = STATE_DELAYED;
    }
    else
    {
        PlayNextLine();
    }

    return m_eState != STATE_COMPLETED;
}

// match: 0x01197E20
void Asura_Dialogue_ActiveEvent::Update()
{
    switch (m_eState)
    {
    case STATE_PLAYLINE:
    {
        if (m_pxActiveLine)
        {
            m_pxActiveLine->Update();

            if (!m_pxActiveLine->IsPlaying())
            {

                delete m_pxActiveLine;
                m_pxActiveLine = NULL;

                const Asura_Dialogue_Event *pxEvent = Asura_Dialogue_Storage::FindEvent(m_uEventHash);


                if (IsSequentialPlayback())
                {
                    const Asura_Dialogue_EventLine *pxEventLine = pxEvent->GetEventLinePointerByIndex(m_iLastLinePlayed);
                    m_fDelayCounter = pxEventLine ? pxEventLine->GetDelay() : 0.0f;
                    m_eState = STATE_DELAYED;
                }
                else
                {
                    m_eState = STATE_COMPLETED;
                }



                pxEvent->DecrementBufferReferenceCount(m_iLastLinePlayed);
            }
        }
        else
        {

            ASURA_ASSERT(false, "Dialogue active event in 'play line' state with no active line");
            m_eState = STATE_COMPLETED;
        }

        break;
    }
    case STATE_DELAYED:

        m_fDelayCounter -= Asura_Timers::GetFrameTime();
        if (m_fDelayCounter <= 0.0f)
        {
            m_fDelayCounter = 0.0f;
            PlayNextLine();
        }
    }








}

// match: 0x011980A0
void Asura_Dialogue_ActiveEvent::Release()
{
    m_bIsReleased = true;
}

// match: 0x011980E0
void Asura_Dialogue_ActiveEvent::PlayNextLine()
{
    if (m_pxActiveLine)
    {
        ASURA_ASSERT(false, "Trying to 'play next line' for dialogue event when one is already playing");
        return;
    }



    const Asura_Dialogue_Event *pxEvent = Asura_Dialogue_Storage::FindEvent(m_uEventHash);
    if (!pxEvent)
    {
        ASURA_ASSERT(false, "Failed to find event");
        m_eState = STATE_COMPLETED;
        return;
    }

    int iNextLine;

    if (m_iLastLinePlayed == -1)
    {

        iNextLine = pxEvent->UpdateNextLineIndexToPlay();
    }
    else
    {



        ASURA_ASSERT(IsSequentialPlayback(), "Event is not sequential but is calling PlayNextLine() multiple times");

        iNextLine = m_iLastLinePlayed + 1;
        if (iNextLine >= static_cast<int>(pxEvent->GetNumEventLines()))
        {
            iNextLine = -1;
        }
    }

    if (iNextLine == -1)
    {
        m_eState = STATE_COMPLETED;
        return;
    }

    ASURA_ASSERT(!m_pxActiveLine, "Dialogue active line pointer should be NULL");
    delete m_pxActiveLine;

    const Asura_Dialogue_EventLine *pxEventLine = pxEvent->GetEventLinePointerByIndex(iNextLine);
    if (!pxEventLine)
    {
        ASURA_ASSERT(false, "Failed to find event line");
        m_eState = STATE_COMPLETED;
        return;
    }



    pxEvent->IncrementBufferReferenceCount(iNextLine);



    m_pxActiveLine = new Asura_Dialogue_ActiveLine(0);
    if (m_bPaused)
    {
        m_pxActiveLine->Pause();
    }
    m_pxActiveLine->Play(pxEventLine->GetLineHash(), GetSpeakerForLine(pxEventLine->GetLineHash()), pxEvent->GetEventTemplateHash());

    m_iLastLinePlayed = iNextLine;

    m_eState = STATE_PLAYLINE;
}

// match: 0x01198510
bool Asura_Dialogue_ActiveEvent::IsSequentialPlayback() const
{
    const Asura_Dialogue_Event *pxEvent = Asura_Dialogue_Storage::FindEvent(m_uEventHash);
    if (pxEvent)
    {
        return !pxEvent->GetPlaybackType();
    }
    return false;
}

// match: 0x01198590
bool Asura_Dialogue_ActiveEvent::IsReleased() const
{
    return m_bIsReleased;
}

// match: 0x011985D0
bool Asura_Dialogue_ActiveEvent::IsCompleted() const
{
    return m_eState == STATE_COMPLETED;
}

// match: 0x01198620
bool Asura_Dialogue_ActiveEvent::IsGuidSpeaking(unsigned int uGuid) const
{
    if (IsCompleted())
    {
        return false;
    }

    if (m_pxActiveLine)
    {
        return m_pxActiveLine->IsGuidSpeaking(uGuid);
    }

    return false;
}

// match: 0x011986B0
unsigned int Asura_Dialogue_ActiveEvent::GetSpeakerForLine(unsigned int uLineHash)
{
    if (m_pxCharacterMap)
    {
        const Asura_Dialogue_Line *pxLine = Asura_Dialogue_Storage::FindLine(uLineHash);
        if (pxLine)
        {
            unsigned int uChar = m_pxCharacterMap->GetGuidForCharacter(pxLine->GetCharacter());
            if (uChar != ASURA_GUID_UNREGISTERED)
            {
                return uChar;
            }
        }
    }

    return m_uSpeakerGuid;
}
// match: 0x01198760
const Asura_Dialogue_CharacterMappingList *Asura_Dialogue_ActiveEvent::GetCharacterMappings() const
{
    return m_pxCharacterMap;
}
// match: 0x011987A0
unsigned int Asura_Dialogue_ActiveEvent::GetSpeaker() const
{
    return m_uSpeakerGuid;
}
// match: 0x011987E0
unsigned int Asura_Dialogue_ActiveEvent::GetEventHash() const
{
    return m_uEventHash;
}

// match: 0x01198820
void Asura_Dialogue_ActiveEvent::SetPosition(const Asura_Vector_3 &xPosition)
{
    m_xPositionOverride = xPosition;
    m_bUsePositionOverride = true;


    if (m_pxActiveLine)
    {
        m_pxActiveLine->SetPosition(xPosition);
    }
}

// match: 0x011988A0
int Asura_Dialogue_ActiveEvent::GetHandle() const
{
    return m_iHandle;
}
// match: 0x011988E0
const Asura_Dialogue_ActiveLine *Asura_Dialogue_ActiveEvent::GetActiveLine() const
{
    return m_pxActiveLine;
}
// match: 0x01198920
void Asura_Dialogue_ActiveEvent::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uIN_GAME_CHUNK_VERSION;

    bool bHasLine = m_pxActiveLine != NULL;
    xStream << bHasLine;
    if (bHasLine)
    {
        m_pxActiveLine->WriteToChunkStream(xStream);
    }

    xStream << m_uEventHash;
    xStream << m_iLastLinePlayed;
    xStream << m_fDelayCounter;
    xStream << m_uSpeakerGuid;
    bool bHasCharMap = m_pxCharacterMap != NULL;
    xStream << bHasCharMap;
    if (bHasCharMap)
    {
        m_pxCharacterMap->WriteToChunkStream(xStream);
    }
    xStream << m_xPositionOverride;
    xStream << m_bUsePositionOverride;
    xStream << m_bIsReleased;
    xStream << m_eState;
    xStream << m_iHandle;
}

// match: 0x01198AB0
bool Asura_Dialogue_ActiveEvent::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion != uIN_GAME_CHUNK_VERSION)
    {
        return false;
    }

    bool bHasLine;
    xStream >> bHasLine;
    if (bHasLine)
    {
        m_pxActiveLine = new Asura_Dialogue_ActiveLine(0);
        if (!m_pxActiveLine->ReadFromChunkStream(xStream))
        {
            return false;
        }
    }

    xStream >> m_uEventHash;
    xStream >> m_iLastLinePlayed;
    xStream >> m_fDelayCounter;
    xStream >> m_uSpeakerGuid;
    bool bHasCharMap;
    xStream >> bHasCharMap;
    if (bHasCharMap)
    {
        m_pxCharacterMap = new Asura_Dialogue_CharacterMappingList;
        if (!m_pxCharacterMap->ReadFromChunkStream(xStream))
        {
            return false;
        }
    }
    xStream >> m_xPositionOverride;
    xStream >> m_bUsePositionOverride;
    xStream >> m_bIsReleased;
    int iState;
    xStream >> iState;
    m_eState = static_cast<STATE>(iState);
    xStream >> m_iHandle;

    return true;
}
// match: 0x01198DA0
void Asura_Dialogue_ActiveEvent::Pause()
{
    if (m_bPaused)
    {
        return;
    }

    if (m_pxActiveLine)
    {
        m_pxActiveLine->Pause();
    }

    m_bPaused = true;
}
// match: 0x01198E20
void Asura_Dialogue_ActiveEvent::Unpause()
{
    if (!m_bPaused)
    {
        return;
    }

    if (m_pxActiveLine)
    {
        m_pxActiveLine->Unpause();
    }

    m_bPaused = false;
}
// match: 0x01198EA0
bool Asura_Dialogue_ActiveEvent::IsVoiceOver() const
{
    const Asura_Dialogue_Event *pxEvent = Asura_Dialogue_Storage::FindEvent(GetEventHash());
    if (pxEvent)
    {
        const Asura_Dialogue_Event_Template *pxEventTemplate = Asura_Dialogue_Storage::FindEventTemplate(pxEvent->GetEventTemplateHash());
        if (pxEventTemplate)
        {
            return pxEventTemplate->m_bVoiceover;
        }
    }
    return false;
}
