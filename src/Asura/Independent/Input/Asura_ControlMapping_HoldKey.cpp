#include "Input/Asura_ControlMapping_HoldKey.h"
#include "Input/Asura_ControlMap.h"
#include "Input/Asura_Input.h"
#include "Core/Asura_Timers.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"

// data: 0x01A2EE14
float Asura_ControlMapping_HoldKey::s_fPressedThreshold = 0.1f;











































// match: 0x00FFC930
Asura_ControlMapping_HoldKey::Asura_ControlMapping_HoldKey(const Asura_ControlMappingSetup &xMappingSetup)
    : PARENT(xMappingSetup.m_fScale),
      m_iKeyID(xMappingSetup.GetKeyID()),
      m_fMinDuration(xMappingSetup.m_fMinDuration),
      m_fValueToReport(0.0f),
      m_eHoldType(xMappingSetup.m_eHoldType),
      m_eRampType(xMappingSetup.m_eRampType),
      m_fCurrentDuration(0.0f)
{
    ASURA_ASSERT(m_iKeyID < 1000, "invalid controller key ID - trying to use character?");
    SetPauseWhileInactive(xMappingSetup.m_bPauseWhileInactive);
}




























// match: 0x00FFCBC0
void Asura_ControlMapping_HoldKey::UpdateValue(const bool bActive, float &fValue)
{

    const float fRawNewValue = Asura_Input::GetKeyValue(m_pxOwner->GetControllerIndex(), m_iKeyID);
    float fThreshold = 0.0f;
    if (!GetIgnoreDeadZone()) {

        fThreshold = Asura_Input::GetDeadZoneForKey(m_pxOwner->GetControllerIndex(), m_iKeyID);
    }





    const float fNormalisedNewValue = (fRawNewValue - fThreshold) / (1.0f - fThreshold);
    const float fNormalisedOldValue = m_fValueToReport;

    if (m_bActive || !GetPauseWhileInactive()) {


        if (fNormalisedNewValue > 0.0f) {

            const float fTimeStep = Asura_Timers::GetFrameTime();


            m_fCurrentDuration += fTimeStep;


            if (m_fCurrentDuration >= m_fMinDuration) {


                switch (m_eRampType) {

                case NO_RAMPING:
                case LINEAR_RAMPING: {

                    m_fValueToReport = 1.0f;
                    break;
                }

                case KEY_SCALED_NO_RAMPING:
                case KEY_SCALED_LINEAR_RAMPING: {

                    m_fValueToReport = fNormalisedNewValue;
                    break;
                }

                default: {

                    ASURA_ASSERT(false, "Unexpected hold-key ramping type specified.");
                    m_fValueToReport = 0.0f;
                    break;
                }
                }

            } else {


                switch (m_eRampType) {

                case NO_RAMPING:
                case KEY_SCALED_NO_RAMPING: {

                    m_fValueToReport = 0.0f;
                    break;
                }

                case LINEAR_RAMPING: {

                    m_fValueToReport = m_fCurrentDuration / m_fMinDuration;
                    break;
                }

                case KEY_SCALED_LINEAR_RAMPING: {

                    m_fValueToReport = (m_fCurrentDuration / m_fMinDuration) * fNormalisedNewValue;
                    break;
                }

                default: {

                    ASURA_ASSERT(false, "Unexpected hold-key ramping type specified.");
                    m_fValueToReport = 0.0f;
                    break;
                }
                }
            }

        } else {


            m_fCurrentDuration = 0.0f;


            if (m_eHoldType != ON_DEBOUNCED_RELEASE) {

                m_fValueToReport = 0.0f;
            }
        }
    }


    if (bActive) {

        if (!m_bActive && fNormalisedNewValue <= 0.0f) {

            m_bActive = true;
        }

    } else {

        m_bActive = false;
    }


    switch (m_eHoldType) {

    case ON_PRESS: {

        fValue = m_fValueToReport;
        return;
    }

    case ON_DEBOUNCED_PRESS: {

        if (fNormalisedNewValue > 0.0f && fNormalisedOldValue > 0.0f) {

            fValue = 0.0f;

        } else {

            fValue = m_fValueToReport;
        }

        return;
    }

    case ON_RELEASE: {

        if (fNormalisedNewValue > 0.0f) {

            fValue = 0.0f;
            return;

        } else {

            m_fValueToReport = 1.0f;
            fValue = m_fValueToReport;
            return;
        }
    }


    case ON_DEBOUNCED_RELEASE: {

        if (fNormalisedNewValue > 0.0f) {

            fValue = 0.0f;
            return;

        } else {


            fValue = m_fValueToReport;
            m_fValueToReport = 0.0f;
            return;
        }
    }

    default: {

        ASURA_ASSERT(false, "Unexpected hold type found.");
        fValue = 0.0f;
        break;
    }
    }
}




// match: 0x00FFD170
void Asura_ControlMapping_HoldKey::ResetValue()
{
    m_bActive = false;
    m_fValueToReport = 0.0f;
    m_fCurrentDuration = 0.0f;
}
// match: 0x00FFD1E0
void Asura_ControlMapping_HoldKey::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    PARENT::WriteToChunkStream(xStream);
    xStream << m_iKeyID;
    xStream << m_fMinDuration;
    xStream << m_fValueToReport;
    xStream << static_cast<unsigned int>(m_eHoldType);
    xStream << static_cast<unsigned int>(m_eRampType);

}
// match: 0x00FFD2B0
void Asura_ControlMapping_HoldKey::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    unsigned int uHoldType;
    unsigned int uRampType;
    xStream >> uVersion;
    PARENT::ReadFromChunkStream(xStream);
    xStream >> m_iKeyID;
    xStream >> m_fMinDuration;
    xStream >> m_fValueToReport;
    xStream >> uHoldType;
    xStream >> uRampType;
    m_eHoldType = static_cast<KeyHoldType>(uHoldType);
    m_eRampType = static_cast<RampType>(uRampType);
}
