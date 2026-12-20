#include "Input/Asura_ControlMapping_Key.h"
#include "Input/Asura_ControlMap.h"
#include "Input/Asura_Input.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
















































// match: 0x00FFD400
Asura_ControlMapping_Key::Asura_ControlMapping_Key(const Asura_ControlMappingSetup &xMappingSetup) : PARENT(xMappingSetup.m_fScale),
      m_iKeyID(xMappingSetup.GetKeyID()),
      m_eKeyHoldType(xMappingSetup.m_eHoldType),
      m_fMinActivateThreshold(xMappingSetup.m_fMinActivateThreshold),
      m_fMinThreshold(xMappingSetup.m_fMinThreshold),
      m_fMaxThreshold(xMappingSetup.m_fMaxThreshold),
      m_fRawOldValue(0.0f),
      m_fRawNewValue(0.0f),
      m_fLastValue(0.0f)
{
    ASURA_ASSERT(m_iKeyID < 1000, "invalid controller key ID - trying to use character?");
    SetPauseWhileInactive(xMappingSetup.m_bPauseWhileInactive);
}

















// match: 0x00FFD700
void Asura_ControlMapping_Key::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    PARENT::WriteToChunkStream(xStream);
    xStream << m_iKeyID;
    xStream << static_cast<unsigned int>(m_eKeyHoldType);

    xStream << m_fMinActivateThreshold;
    xStream << m_fMinThreshold;
    xStream << m_fMaxThreshold;

}
// match: 0x00FFD7D0
void Asura_ControlMapping_Key::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    unsigned int uKeyHoldType;
    xStream >> uVersion;
    PARENT::ReadFromChunkStream(xStream);
    xStream >> m_iKeyID;
    xStream >> uKeyHoldType;
    m_eKeyHoldType = static_cast<KeyHoldType>(uKeyHoldType);

    if (uVersion >= 2)
    {
        xStream >> m_fMinActivateThreshold;
    }
    xStream >> m_fMinThreshold;
    xStream >> m_fMaxThreshold;

}





// match: 0x00FFD900
void Asura_ControlMapping_Key::UpdateValue(const bool bActive, float &fValue)
{

    m_fRawOldValue = m_fRawNewValue;
    if (m_bActive || !GetPauseWhileInactive())
    {
        m_fRawNewValue = Asura_Input::GetKeyValue(m_pxOwner->GetControllerIndex(), m_iKeyID);
    }

    fValue = CalculateValue(m_eKeyHoldType, m_fRawOldValue, m_fRawNewValue);






















    m_fLastValue = fValue;


    switch (m_eKeyHoldType)
    {
    case ON_RELEASE:
    case ON_DEBOUNCED_RELEASE:


        m_bActive = bActive;
        break;

    default:


        if (bActive)
        {


            if (!m_bActive && (fValue <= 0.0f || GetPauseWhileInactive()))
            {
                m_bActive = true;
            }
        }
        else
        {
            m_bActive = false;
        }
        break;
    }

}



















// match: 0x00FFDA90
float Asura_ControlMapping_Key::CalculateValue(const KeyHoldType eHoldType, const float fRawOldValue, const float fRawNewValue)
{

    float fMinThreshold = m_fMinThreshold;
    if (!GetIgnoreDeadZone())
    {
        fMinThreshold = Asura_Maths::Max(fMinThreshold, Asura_Input::GetDeadZoneForKey(m_pxOwner->GetControllerIndex(), m_iKeyID));
    }
    float fMaxThreshold = 1.0f;
    if (m_fMaxThreshold > 0.0f)
    {

        fMaxThreshold = m_fMaxThreshold;
    }
    float fNormalisedNewValue = (fRawNewValue - fMinThreshold) / (fMaxThreshold - fMinThreshold);
    float fNormalisedOldValue = (fRawOldValue - fMinThreshold) / (fMaxThreshold - fMinThreshold);
    if (m_fMaxThreshold > 0.0f)
    {

        if (fNormalisedNewValue > 1.0f)
        {
            fNormalisedNewValue = 0.0f;
        }
        if (fNormalisedOldValue > 1.0f)
        {
            fNormalisedOldValue = 0.0f;
        }
    }


    if (fRawNewValue < m_fMinActivateThreshold && m_fLastValue <= 0.0f)
    {
        fNormalisedNewValue = 0.0f;
    }








    switch (eHoldType)
    {
    case ON_PRESS:
    {

        if (fNormalisedNewValue > 0.0f)
        {
            return fNormalisedNewValue;
        }
        else
        {
            return 0.0f;
        }
    }
    case ON_RELEASE:
    {


        if (fNormalisedNewValue > 0.0f)
        {
            return 1.0f - fNormalisedNewValue;
        }
        else
        {
            return 1.0f;
        }
    }
    case ON_DEBOUNCED_PRESS:
    {


        if (fNormalisedOldValue <= 0.0f && fNormalisedNewValue > 0.0f)
        {
            return 1.0f;
        }

        else
        {
            return 0.0f;
        }
    }
    case ON_DEBOUNCED_RELEASE:
    {


        if (fNormalisedOldValue > 0.0f && fNormalisedNewValue <= 0.0f)
        {
            return 1.0f;
        }

        else
        {
            return 0.0f;
        }
    }
    default:
    {

        ASURA_ASSERT(false, "Unexpected key hold-type specified.");
        return 0.0f;
    }
    }
}




// match: 0x00FFDDF0
void Asura_ControlMapping_Key::ResetValue()
{
    m_bActive = false;
    m_fRawNewValue = 0.0f;
    m_fRawOldValue = 0.0f;
}
