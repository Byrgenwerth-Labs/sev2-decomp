#include "Sound/Asura_Phonon.h"

#include "Core/Asura_Maths.h"
#include "Core/Asura_String.h"
#include "Core/Asura_Time_System.h"
#include "Core/Asura_Timers.h"
#include "Network/Asura_Guid.h"
#include "Sound/Asura_Audio_System.h"
#include "Sound/Asura_Sound_Event.h"
#include "Sound/Asura_Sound_Event_System.h"
#include "Volume/Asura_VolumeGroup.h"

// data: 0x01A302EC
unsigned int Asura_Phonon_System::s_uNextCommonGuid = 100000;
// data: 0x01A302F0
unsigned int Asura_Phonon_System::s_uNextMissionGuid = 200000;
// data: 0x01A302F4
float Asura_Phonon_System::s_fVolumeScale = 1.0f;
// data: 0x01BE9840
bool Asura_Phonon_System::s_bDisablePhonons = false;
// data: 0x01BE9841
bool Asura_Phonon_System::s_bPausePhononUpdates = false;
// data: 0x01BE9844
unsigned int Asura_Phonon_System::s_uNumPlayingPhonons = 0;
// data: 0x01BE984C
Asura_Phonon_Handler Asura_Phonon_System::s_xHandler;

// match: 0x011AEC20
static bool IsSphereInRange(const Asura_Vector_3 &xPosition, float fRadius)
{
    for (unsigned int uListenerIdx = 0; uListenerIdx < Asura_Audio_System::GetNumberOfListeners(); ++uListenerIdx) {
        if (!Asura_Audio_System::IsListenerActive(uListenerIdx)) {
            continue;
        }

        Asura_Vector_3 xListenerPosition;
        Asura_Audio_System::GetListenerPosition(&xListenerPosition, NULL, uListenerIdx);

        if ((xPosition - xListenerPosition).Magnitude() < fRadius) {
            return true;
        }
    }
    return false;
}

// match: 0x011AEDE0
static bool IsCuboidVolumeInRange(const Asura_Vector_3 &xPosition, const Asura_Vector_3 &xExtents, const Asura_Quat *pxOrient)
{
    if (pxOrient != NULL) {
        Asura_Quat xInverseOrient = *pxOrient;
        xInverseOrient.Invert();
        for (unsigned int uListenerIdx = 0; uListenerIdx < Asura_Audio_System::GetNumberOfListeners(); ++uListenerIdx) {
            if (!Asura_Audio_System::IsListenerActive(uListenerIdx)) {
                continue;
            }
            Asura_Vector_3 xListenerPosition;
            Asura_Audio_System::GetListenerPosition(&xListenerPosition, NULL, uListenerIdx);
            Asura_Vector_3 xRelativePosition = xPosition - xListenerPosition;
            xRelativePosition = xInverseOrient.RotateVector(xRelativePosition);

            if (Asura_Maths::Abs(xRelativePosition.x) <= xExtents.x &&
                Asura_Maths::Abs(xRelativePosition.y) <= xExtents.y &&
                Asura_Maths::Abs(xRelativePosition.z) <= xExtents.z) {
                return true;
            }
        }
    } else {
        for (unsigned int uListenerIdx = 0; uListenerIdx < Asura_Audio_System::GetNumberOfListeners(); ++uListenerIdx) {
            if (!Asura_Audio_System::IsListenerActive(uListenerIdx)) {
                continue;
            }

            Asura_Vector_3 xListenerPosition;
            Asura_Audio_System::GetListenerPosition(&xListenerPosition, NULL, uListenerIdx);

            Asura_Vector_3 xRelativePosition = xPosition - xListenerPosition;

            if (Asura_Maths::Abs(xRelativePosition.x) <= xExtents.x &&
                Asura_Maths::Abs(xRelativePosition.y) <= xExtents.y &&
                Asura_Maths::Abs(xRelativePosition.z) <= xExtents.z) {
                return true;
            }
        }
    }
    return false;
}

// match: 0x011AF190
static bool IsBBInRange(const Asura_Bounding_Box &xBB)
{
    for (unsigned int uListenerIdx = 0; uListenerIdx < Asura_Audio_System::GetNumberOfListeners(); ++uListenerIdx) {
        if (!Asura_Audio_System::IsListenerActive(uListenerIdx)) {
            continue;
        }
        Asura_Vector_3 xListenerPosition;
        Asura_Audio_System::GetListenerPosition(&xListenerPosition, NULL, uListenerIdx);
        if (xBB.Contains(xListenerPosition)) {
            return true;
        }
    }
    return false;
}


















































































// match: 0x011AE5C0
void Asura_Phonon_Handler::UpdatePhonon(unsigned int /*uHash*/, Asura_Phonon *pxPhonon)
{
    bool bDisabled = Asura_Phonon_System::ArePhononsDisabled();
    if (bDisabled) {
        pxPhonon->DestroySound(false);
        return;
    }

    bool bPhononInRange;
    if (pxPhonon->m_bUseCuboidFalloff) {
        const Asura_Quat *pxOrient = pxPhonon->m_bUseOrient ? &pxPhonon->m_xOrient : NULL;
        bPhononInRange = IsCuboidVolumeInRange(pxPhonon->m_xPosition, pxPhonon->m_xOuterCuboidRadius, pxOrient);
    } else {
        bPhononInRange = IsSphereInRange(pxPhonon->m_xPosition, pxPhonon->m_fLargestRadius);
    }

    bool bPhononInPlayRadius = bPhononInRange;
    if (!bPhononInPlayRadius && pxPhonon->m_bUsePlayRadius) {
        bPhononInPlayRadius = IsSphereInRange(pxPhonon->m_xPosition, pxPhonon->m_fPlayRadius);
    }

    bool bShouldTrigger = pxPhonon->m_bShouldTrigger;
    if (bPhononInRange || !pxPhonon->m_bDelayTriggerUntilInRange) {
        pxPhonon->m_bShouldTrigger = false;
    }

    if (!pxPhonon->HasValidSoundHandle()) {
        if (!pxPhonon->m_bIsActive)
            return;

    } else {
        if (!pxPhonon->m_bIsActive) {
            pxPhonon->DestroySound(true);
            return;
        } else if (!bPhononInPlayRadius) {
            pxPhonon->DestroySound(false);
        }
    }

    if (pxPhonon->m_bHasChanged) {
        if (pxPhonon->CurrentlyPlaying()) {
            Asura_Sound_Event_System::UpdatePhononInstanceParameters(pxPhonon->m_iSoundEventHandle, pxPhonon);
        }
        pxPhonon->m_bHasChanged = false;
    }

    if (pxPhonon->m_bIsActive) {
        if (!pxPhonon->CurrentlyPlaying()) {
            if (pxPhonon->m_pxEvent == NULL) {
                char szTmp[128];
                Asura_PrintfToBfr(szTmp, "Phonon with GUID=%d has a missing sound event", sizeof(szTmp), true, pxPhonon->GetGuid());







































                ASURA_ASSERT(false, szTmp);
            } else {
                if (pxPhonon->m_pxEvent->IsEndlessPlayback()) {
                    if (bPhononInRange) {
                        pxPhonon->m_bShouldTrigger = true;
                    }
                } else if (pxPhonon->m_bRetriggerable) {
                    if (pxPhonon->m_fReplayDelay == 0.0f || pxPhonon->m_fReplayDelay + pxPhonon->m_fLastPlayedTime < Asura_Timers::GetLocalUnscaledTime()) {
                        bool bInsideRetriggerVolume;
                        if (pxPhonon->m_bUseRetriggerRadius) {
                            bInsideRetriggerVolume = IsSphereInRange(pxPhonon->m_xPosition, pxPhonon->m_fRetriggerRadius);
                        } else if (pxPhonon->m_bUseRetriggerBoundingBox) {
                            bInsideRetriggerVolume = IsBBInRange(pxPhonon->m_xRetriggerBoundingBox);
                        } else {
                            bInsideRetriggerVolume = bPhononInRange;
                        }

                        if (bInsideRetriggerVolume) {
                            if (pxPhonon->m_bHasLeftRetriggerVolume) {
                                pxPhonon->m_bShouldTrigger = true;
                            }
                        } else {
                            pxPhonon->m_bHasLeftRetriggerVolume = true;
                        }
                    }
                }

                if (pxPhonon->m_bShouldTrigger || bShouldTrigger) {
                    if (bPhononInRange || !pxPhonon->m_bDelayTriggerUntilInRange) {
                        if (!pxPhonon->HasValidSoundHandle()) {
                            pxPhonon->CreateSound();
























                            ASURA_ASSERT(pxPhonon->HasValidSoundHandle(), "Failed to create sound for phonon.");
                        }

                        Asura_Sound_Event_System::TriggerPhononInstanceEventPlay(pxPhonon->m_iSoundEventHandle, pxPhonon);
                        pxPhonon->m_bShouldTrigger = false;
                        pxPhonon->m_bHasLeftRetriggerVolume = false;
                    }
                }
            }
        }

        if (!pxPhonon->CurrentlyPlaying()) {
            pxPhonon->DestroySound(false);
        }
    } else {
        pxPhonon->DestroySound(true);
    }

    if (pxPhonon->IsPlaying()) {
        Asura_Phonon_System::s_uNumPlayingPhonons++;
    }
}

// match: 0x011AF2A0
void Asura_Phonon_Handler::SilencePhonon(unsigned int /*uHash*/, Asura_Phonon *pxPhonon)
{
    pxPhonon->DestroySound(false);
}

// match: 0x011AF2F0
Asura_Phonon *Asura_Phonon_Handler::AllocatePhonon(bool bMissionFile)
{
    unsigned int &uNextGuid = bMissionFile ? Asura_Phonon_System::s_uNextMissionGuid : Asura_Phonon_System::s_uNextCommonGuid;
    while (GetPhonon(uNextGuid)) {
        uNextGuid++;
    }
    return AllocatePhonon(uNextGuid++);
}








// match: 0x011AF3E0
Asura_Phonon *Asura_Phonon_Handler::AllocatePhonon(unsigned int uGuid)
{
    if (uGuid == ASURA_GUID_UNREGISTERED) {

        ASURA_ASSERT(uGuid != ASURA_GUID_UNREGISTERED, "Guid should have been assigned already");
        return AllocatePhonon(false);
    }

    if (uGuid >= 200000) {
        if (uGuid >= Asura_Phonon_System::s_uNextMissionGuid) {
            Asura_Phonon_System::s_uNextMissionGuid = uGuid + 1;
        }
    } else {
        if (uGuid >= Asura_Phonon_System::s_uNextCommonGuid) {
            Asura_Phonon_System::s_uNextCommonGuid = uGuid + 1;
        }
    }

    Asura_Phonon *pxPhonon = m_xPhononTree.AddNode(uGuid);











    ASURA_ASSERT(pxPhonon, "m_xPhononTree.AddNode() failed, probably duplicate phonon guid");
    if (pxPhonon == NULL) {
        return NULL;
    }

    pxPhonon->Initialise();
    pxPhonon->m_uGuid = uGuid;
    pxPhonon->m_bShouldTrigger = true;
    pxPhonon->m_bHasLeftRetriggerVolume = false;
    pxPhonon->m_iSoundEventHandle = -1;
    pxPhonon->m_bIsActive = false;

    return pxPhonon;
}

// match: 0x011AF5B0
void Asura_Phonon_Handler::DeallocatePhonon(Asura_Phonon *pxPhonon)
{
    pxPhonon->DestroySound(false);
    m_xPhononTree.DeleteNodeByHash(pxPhonon->m_uGuid);
}

// match: 0x011AF620
void Asura_Phonon_System::Initialise()
{
}

// match: 0x011AF650
void Asura_Phonon_System::Update()
{
    if (!AreUpdatesPaused()) {
        ResetNumPlayingPhonons();
        GetCurrentHandler().Update();
    }
}

// match: 0x011AF7A0
void Asura_Phonon_System::Shutdown()
{
    Asura_Phonon_Handler &xHandler = GetCurrentHandler();
    xHandler.Reset();
    s_uNextCommonGuid = 100000;
    s_uNextMissionGuid = 200000;
}

// match: 0x011AF8D0
void Asura_Phonon_System::Reset()
{
    GetCurrentHandler().Reset();
    s_uNextCommonGuid = 100000;
    s_uNextMissionGuid = 200000;
}

// match: 0x011AF940
void Asura_Phonon_System::Silence()
{
    s_xHandler.Silence();
}

// match: 0x011AF990
unsigned int Asura_Phonon_System::AllocatePhononGuid(bool bMissionFile)
{
    unsigned int &uNextGuid = bMissionFile ? s_uNextMissionGuid : s_uNextCommonGuid;
    while (GetPhonon(uNextGuid)) {
        uNextGuid++;
    }
    return uNextGuid++;
}
















































































































































































































































// match: 0x011AFA60
void Asura_Phonon::Initialise()
{
    m_pxClipVolume = new Asura_VolumeGroup;
}

// match: 0x011AFB10
void Asura_Phonon::Shutdown()
{
    delete m_pxClipVolume;
    m_pxClipVolume = NULL;
}

// match: 0x011AFBD0
void Asura_Phonon::Activate()
{
    m_bIsActive = true;
}

// match: 0x011AFC20
void Asura_Phonon::Deactivate()
{
    m_bIsActive = false;
}

// match: 0x011AFC70
void Asura_Phonon::Trigger()
{
    Activate();
    if (m_fReplayDelay == 0.0f || m_fReplayDelay + m_fLastPlayedTime < Asura_Timers::GetLocalUnscaledTime()) {
        m_bShouldTrigger = true;
    }
}

// match: 0x011AFD20
void Asura_Phonon::Restart()
{
    m_bShouldTrigger = true;
    DestroySound(false);
}

// match: 0x011AFD80
void Asura_Phonon::SetPosition(const Asura_Vector_3 &xPos)
{
    m_xPosition = xPos;
    if (m_iSoundEventHandle != -1) {
        Asura_Sound_Event_System::UpdatePosition(m_iSoundEventHandle, m_xPosition);
    }
}

// match: 0x011AFE00
bool Asura_Phonon::IsPlaying() const
{
    if (m_iSoundEventHandle == -1) {
        return false;
    }
    return Asura_Sound_Event_System::IsPlaying(m_iSoundEventHandle);
}

// match: 0x011AFE70
void Asura_Phonon::CalculateLargestRadius()
{
    if (m_bUseCuboidFalloff) {
        m_fLargestRadius = m_xOuterCuboidRadius.Magnitude();
    } else {
        m_fLargestRadius = m_fOuterRadius;
    }
}

// match: 0x011AFEF0
bool Asura_Phonon::CurrentlyPlaying() const
{
    return Asura_Sound_Event_System::IsPlaying(m_iSoundEventHandle);
}

// match: 0x011AFF50
bool Asura_Phonon::HasValidSoundHandle() const
{
    return m_iSoundEventHandle != -1;
}

// match: 0x011AFFA0
void Asura_Phonon::CreateSound()
{
    m_fLastPlayedTime = Asura_Timers::GetLocalUnscaledTime();
    m_iSoundEventHandle = Asura_Sound_Event_System::CreatePhononInstance(this);
}

// match: 0x011B0010
void Asura_Phonon::DestroySound(bool bAllowOutro)
{
    Asura_Sound_Event_System::Stop(m_iSoundEventHandle, -1.0f, bAllowOutro);
}
















// match: 0x011B0080
const Asura_Phonon &Asura_Phonon::operator=(const Asura_Phonon &xPhonon)
{
    if (this != &xPhonon) {
        m_uGuid = xPhonon.m_uGuid;
        m_pxEvent = xPhonon.m_pxEvent;
        m_xPosition = xPhonon.m_xPosition;
        m_fInnerRadius = xPhonon.m_fInnerRadius;
        m_fOuterRadius = xPhonon.m_fOuterRadius;
        m_fPlayRadius = xPhonon.m_fPlayRadius;
        m_xInnerCuboidRadius = xPhonon.m_xInnerCuboidRadius;
        m_xOuterCuboidRadius = xPhonon.m_xOuterCuboidRadius;
        m_fLargestRadius = xPhonon.m_fLargestRadius;
        m_xOrient = xPhonon.m_xOrient;



        ASURA_ASSERT(m_pxClipVolume && xPhonon.m_pxClipVolume, "Source or destination phonon not initialised correctly");
        m_pxClipVolume->Copy(xPhonon.m_pxClipVolume);
        m_fClipFadeRange = xPhonon.m_fClipFadeRange;
        m_fReplayDelay = xPhonon.m_fReplayDelay;
        m_uFlags = xPhonon.m_uFlags;
        m_fRetriggerRadius = xPhonon.m_fRetriggerRadius;
        m_xRetriggerBoundingBox = xPhonon.m_xRetriggerBoundingBox;
        m_iSoundEventHandle = xPhonon.m_iSoundEventHandle;
        m_fLastPlayedTime = xPhonon.m_fLastPlayedTime;
        m_bShouldTrigger = xPhonon.m_bShouldTrigger;
        m_bHasLeftRetriggerVolume = xPhonon.m_bHasLeftRetriggerVolume;
        m_bHasChanged = xPhonon.m_bHasChanged;
        m_bIsActive = xPhonon.m_bIsActive;
    }
    return *this;
}

// match: 0x011B0310
void Asura_Phonon::Set(const Asura_Phonon &xNewSettings)
{
    Restart();

    m_pxEvent = xNewSettings.m_pxEvent;
    m_xPosition = xNewSettings.m_xPosition;
    m_fInnerRadius = xNewSettings.m_fInnerRadius;
    m_fOuterRadius = xNewSettings.m_fOuterRadius;
    m_fPlayRadius = xNewSettings.m_fPlayRadius;
    m_xInnerCuboidRadius = xNewSettings.m_xInnerCuboidRadius;
    m_xOuterCuboidRadius = xNewSettings.m_xOuterCuboidRadius;
    m_xOrient = xNewSettings.m_xOrient;

    m_pxClipVolume->Copy(xNewSettings.m_pxClipVolume);
    m_fClipFadeRange = xNewSettings.m_fClipFadeRange;
    m_fReplayDelay = xNewSettings.m_fReplayDelay;

    m_uFlags = xNewSettings.m_uFlags;

    m_fRetriggerRadius = xNewSettings.m_fRetriggerRadius;
    m_xRetriggerBoundingBox = xNewSettings.m_xRetriggerBoundingBox;

    CalculateLargestRadius();

    m_bHasChanged = true;
}
