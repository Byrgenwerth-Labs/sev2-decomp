#include "Input/Asura_ControlMapping_TapKey.h"
#include "Input/Asura_ControlMap.h"
#include "Input/Asura_Input.h"
#include "Core/Asura_Timers.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"

// data: 0x01A2EE28
float Asura_ControlMapping_TapKey::s_fPressedThreshold = 0.1f;





























// match: 0x00FFDED0
Asura_ControlMapping_TapKey::Asura_ControlMapping_TapKey(const Asura_ControlMappingSetup &xMappingSetup)
    : PARENT(xMappingSetup.m_fScale),
      m_iKeyID(xMappingSetup.GetKeyID()),
      m_uNumTaps(xMappingSetup.m_uNumTaps),
      m_eHoldType(xMappingSetup.m_eHoldType),
      m_fMaxPressDuration(xMappingSetup.m_fMaxPressDuration),
      m_fMaxReleaseDuration(xMappingSetup.m_fMaxReleaseDuration),
      m_eState(INACTIVE),
      m_uCurrentNumTaps(0),
      m_fCurrentDuration(0.0f)
{

    ASURA_ASSERT(m_iKeyID < 1000, "invalid controller key ID - trying to use character?");
    SetPauseWhileInactive(xMappingSetup.m_bPauseWhileInactive);
}

















































































// match: 0x00FFE170
void Asura_ControlMapping_TapKey::UpdateValue(const bool bActive, float &fValue)
{
    const float fTimeStep = Asura_Timers::GetFrameTime();

    const float fRawNewValue = Asura_Input::GetKeyValue(m_pxOwner->GetControllerIndex(), m_iKeyID);
    float fThreshold = 0.0f;
    if (!GetIgnoreDeadZone()) {

        fThreshold = Asura_Input::GetDeadZoneForKey(m_pxOwner->GetControllerIndex(), m_iKeyID);
    }





    const float fNormalisedNewValue = (fRawNewValue - fThreshold) / (1.0f - fThreshold);


    if (bActive) {

        if (!m_bActive) {



            if (m_eState == RELEASING || m_eState == INACTIVE) {

                m_bActive = true;
            }
        }

    } else {

        m_bActive = false;
    }


    if (!m_bActive && GetPauseWhileInactive()) {

        fValue = 0.0f;

    } else {


        switch (m_eState) {


        case INACTIVE: {

            if (fNormalisedNewValue > 0.0f) {


                m_eState = PRESSING;
                m_uCurrentNumTaps = 1;
                m_fCurrentDuration = fTimeStep;



                if (m_uCurrentNumTaps >= m_uNumTaps && (m_eHoldType == ON_PRESS || m_eHoldType == ON_DEBOUNCED_PRESS)) {

                    fValue = 1.0f;
                    return;

                } else {

                    fValue = 0.0f;
                    return;
                }

            } else {

                fValue = 0.0f;
                return;
            }
        }


        case PRESSING: {

            if (fNormalisedNewValue > 0.0f) {


                m_fCurrentDuration += fTimeStep;

                if (m_uCurrentNumTaps >= m_uNumTaps && m_eHoldType == ON_PRESS) {

                    fValue = 1.0f;
                    return;

                } else {

                    fValue = 0.0f;
                    return;
                }

            } else {

                if (m_fCurrentDuration <= m_fMaxPressDuration) {


                    m_eState = RELEASING;
                    m_fCurrentDuration = fTimeStep;



                    if (m_uCurrentNumTaps >= m_uNumTaps && (m_eHoldType == ON_RELEASE || m_eHoldType == ON_DEBOUNCED_RELEASE)) {

                        fValue = 1.0f;
                        return;

                    } else {

                        fValue = 0.0f;
                        return;
                    }

                } else {


                    m_eState = INACTIVE;
                    fValue = 0.0f;
                    return;
                }
            }
        }


        case RELEASING: {

            if (fNormalisedNewValue > 0.0f) {




                if (m_fCurrentDuration <= m_fMaxReleaseDuration && m_uCurrentNumTaps < m_uNumTaps) {


                    m_eState = PRESSING;
                    ++m_uCurrentNumTaps;
                    m_fCurrentDuration = fTimeStep;

                } else {


                    m_eState = PRESSING;
                    m_uCurrentNumTaps = 1;
                    m_fCurrentDuration = fTimeStep;
                }



                if (m_uCurrentNumTaps >= m_uNumTaps && (m_eHoldType == ON_PRESS || m_eHoldType == ON_DEBOUNCED_PRESS)) {

                    fValue = 1.0f;
                    return;

                } else {

                    fValue = 0.0f;
                    return;
                }

            } else {


                m_fCurrentDuration += fTimeStep;

                if (m_uCurrentNumTaps >= m_uNumTaps && m_eHoldType == ON_RELEASE) {

                    fValue = 1.0f;
                    return;

                } else {

                    fValue = 0.0f;
                    return;
                }
            }
        }

        default: {

            ASURA_ASSERT(false, "Unexpected state found.");
            fValue = 0.0f;
            break;
        }
        }
    }
}


// match: 0x00FFE6F0
void Asura_ControlMapping_TapKey::ResetValue()
{
    m_bActive = false;
    m_uCurrentNumTaps = 0;
    m_fCurrentDuration = 0.0f;
    m_eState = INACTIVE;
}
// match: 0x00FFE770
void Asura_ControlMapping_TapKey::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    PARENT::WriteToChunkStream(xStream);
    xStream << m_iKeyID;
    xStream << m_uNumTaps;
    xStream << static_cast<unsigned int>(m_eHoldType);
    xStream << m_fMaxPressDuration;
    xStream << m_fMaxReleaseDuration;
}
// match: 0x00FFE840
void Asura_ControlMapping_TapKey::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    unsigned int uHoldType;

    xStream >> uVersion;
    PARENT::ReadFromChunkStream(xStream);
    xStream >> m_iKeyID;
    xStream >> m_uNumTaps;
    xStream >> uHoldType;
    m_eHoldType = static_cast<KeyHoldType>(uHoldType);
    xStream >> m_fMaxPressDuration;
    xStream >> m_fMaxReleaseDuration;
}
