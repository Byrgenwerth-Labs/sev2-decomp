#include "Entity/PhysicalObject/Asura_ApplyForce_Messages.h"
#include "Blueprint/Asura_Blueprint.h"
#include "Blueprint/Asura_Blueprint_System.h"

























// match: 0x00E10420
bool ApplyForceMsg_ImpulseData::FillFromBlueprint(const unsigned int uExtraInfoBPHash)
{
    const Asura_Blueprint *pxBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(0xB45FD2E8, uExtraInfoBPHash);
    if (pxBlueprint) {

        m_uExtraInfoBPHash = uExtraInfoBPHash;

        Asura_Value xValue;

        if (pxBlueprint->GetParameterValueByHashID(0x2E590A59, xValue)) {

            m_uDamageTypeBPHash = xValue.GetHashIDValue();

            if (m_uDamageTypeBPHash == 1) {

                m_uDamageTypeBPHash = 0;
            }
        }

        if (pxBlueprint->GetParameterValueByHashID(0x89C29598, xValue)) {

            m_fDamageAtFarRange = xValue.GetFloatValue();
        }

        if (pxBlueprint->GetParameterValueByHashID(0x6DD81B43, xValue)) {

            m_fDamageAtNearRange = xValue.GetFloatValue();
        }

        if (pxBlueprint->GetParameterValueByHashID(0xE8A46C52, xValue)) {

            m_fImpulseAtFarRange = xValue.GetFloatValue();
        }

        if (pxBlueprint->GetParameterValueByHashID(0xEB311BC9, xValue)) {

            m_fImpulseAtNearRange = xValue.GetFloatValue();
        }

        if (pxBlueprint->GetParameterValueByHashID(0xD321C6E6, xValue)) {

            m_fFarRange = xValue.GetFloatValue();
        }

        if (pxBlueprint->GetParameterValueByHashID(0x911AC639, xValue)) {

            m_fNearRange = xValue.GetFloatValue();
        }

        if (pxBlueprint->GetParameterValueByHashID(0xE294E98E, xValue)) {

            m_uPlayPFXHash = xValue.GetHashIDValue();
        }

        if (pxBlueprint->GetParameterValueByHashID(0x912F1E5B, xValue)) {

            m_uPlaySoundHash = xValue.GetHashIDValue();
        }

        if (pxBlueprint->GetParameterValueByHashID(0x26650A5F, xValue)) {

            m_bIgnoreMass = xValue.GetBoolValue();
        }

        return true;
    }

    ASURA_ASSERTF(false, "Failed to extract data from FORCES blueprint %d", uExtraInfoBPHash);
    return false;
}

// match: 0x00E10770
float ApplyForceMsg_ImpulseData::CalculateImpulsePower(float fLength) const
{
    if (fLength <= m_fNearRange) {

        return m_fImpulseAtNearRange;
    }

    if (fLength >= m_fFarRange) {

        return m_fImpulseAtFarRange;
    }

    const float fStrength = (fLength - m_fNearRange) / (m_fFarRange - m_fNearRange);

    const float fImpulsePower = Asura_Maths::Lerp(m_fImpulseAtNearRange, m_fImpulseAtFarRange, fStrength);

    return fImpulsePower;
}

// match: 0x00E10A00
float ApplyForceMsg_ImpulseData::CalculateDamagePower(float fLength) const
{
    if (fLength <= m_fNearRange) {

        return m_fDamageAtNearRange;
    }

    if (fLength >= m_fFarRange) {

        return m_fDamageAtFarRange;
    }

    const float fStrength = (fLength - m_fNearRange) / (m_fFarRange - m_fNearRange);

    const float fImpulsePower = Asura_Maths::Lerp(m_fDamageAtNearRange, m_fDamageAtFarRange, fStrength);

    return fImpulsePower;
}
// match: 0x00E10AE0
void Asura_Msg_ApplyForce_Radial_Extended::SetDefaults()
{
    m_xSourcePosition.Zero();
    m_uExtraInfoBPHash = 0;
    m_uIgnoreGuid = 999;
    m_uTargetGuid = 999;
    m_uExtraInfoBPHash = 0; // NOTE: the target clears the hash again after both GUIDs.

}
