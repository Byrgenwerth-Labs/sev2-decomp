#include "SpecialFX/EffectVolume/Asura_EffectVolume_EffectState.h"
#include "FSFX/Asura_FSFX_System.h"
#include "FSFX/Asura_FSFX_Template.h"
#include "Rendering/Asura_Fog.h"
#include "Camera/Asura_Camera.h"
#include "SpecialFX/Asura_Weather_System.h"
#include "Entity/ParticleGenerator/Asura_ClientEntity_PFX_Effect.h"



























// match: 0x0121E3F0
Asura_EffectVolume_EffectState_FSFX::Asura_EffectVolume_EffectState_FSFX()
    : Asura_EffectVolume_EffectState(0x2A7B5F72)
{
}

// match: 0x0121E530
void Asura_EffectVolume_EffectState_FSFX::BlendStrengthOnly(float fStrength)
{
    float fFinalStrength = m_xTemplateParameter.GetStrength() * fStrength;
    m_xTemplateParameter.SetStrength(fFinalStrength);
}

// match: 0x0121E640
void Asura_EffectVolume_EffectState_FSFX::ApplyToCamera(unsigned int uCameraIndex)
{
    unsigned int uTemplateHash = m_xTemplateParameter.GetTemplateHash();
    if (uTemplateHash != 0u) {
        const Asura_FSFX_Template *pxTemplate = Asura_FSFX_System::FindTemplate(uTemplateHash);
        if (pxTemplate != NULL) {
            float fStrength = m_xTemplateParameter.GetStrength();
            Asura_FSFX_System::SetValueInDefaultHandler(uTemplateHash, fStrength, 0.0f);
        }
    }
}

// match: 0x0121E730
bool Asura_EffectVolume_EffectState_FSFX::Blend(Asura_EffectVolume_EffectState &xNewEffectState, float fStrength)
{
    if (!m_xTemplateParameter.GetTemplateHash()) {
        Asura_EffectVolume_EffectState_FSFX &xCurrentFSFX = static_cast<Asura_EffectVolume_EffectState_FSFX &>(xNewEffectState);
        xCurrentFSFX.BlendStrengthOnly(fStrength);
        m_xTemplateParameter = xCurrentFSFX.m_xTemplateParameter;
        return true;
    }

    return false;
}

















// match: 0x0121E7D0
Asura_EffectVolume_EffectState_Fog::Asura_EffectVolume_EffectState_Fog()
    : Asura_EffectVolume_EffectState(0x857FD94B)
{
}

// match: 0x0121E920
void Asura_EffectVolume_EffectState_Fog::InitialiseToCurrentExistingFog()
{
    m_xFogParameters = Asura_Fog::GetFog();
}

// match: 0x0121E9C0
void Asura_EffectVolume_EffectState_Fog::ApplyToCamera(unsigned int uCameraIndex)
{
    Asura_Fog::SetFog(m_xFogParameters);
}

// match: 0x0121EA20
bool Asura_EffectVolume_EffectState_Fog::Blend(Asura_EffectVolume_EffectState &xNewEffectState, float fStrength)
{
    Asura_EffectVolume_EffectState_Fog &xCurrentFog = static_cast<Asura_EffectVolume_EffectState_Fog &>(xNewEffectState);
    m_xFogParameters.BlendParameters(xCurrentFog.m_xFogParameters, fStrength);
    return true;
}

// match: 0x0121EA90
void Asura_EffectVolume_EffectState::ApplyToCamera(unsigned int uCameraIndex)
{
}

// match: 0x0121EAD0
bool Asura_EffectVolume_EffectState::Blend(Asura_EffectVolume_EffectState &xNewEffectState, float fStrength)
{
    return false;
}

// match: 0x0121EB10
Asura_EffectVolume_EffectState::Asura_EffectVolume_EffectState(unsigned int uEffectTypeHash)
    : m_bHashData(false), m_uEffectTypeHash(uEffectTypeHash)
{
}

// match: 0x0121EBE0
Asura_EffectVolume_EffectState::~Asura_EffectVolume_EffectState()
{
}

// match: 0x0121EC20
Asura_EffectVolume_EffectState_HDRBloom::Asura_EffectVolume_EffectState_HDRBloom()
    : Asura_EffectVolume_EffectState(0x7FB62060)
{
}

// match: 0x0121ED60
void Asura_EffectVolume_EffectState_HDRBloom::ApplyToCamera(unsigned int uCameraIndex)
{
    Asura_Camera::SetHDRSettings(m_xSettings);
}

// match: 0x0121EDC0
bool Asura_EffectVolume_EffectState_HDRBloom::Blend(Asura_EffectVolume_EffectState &xNewEffectState, float fStrength)
{
    Asura_EffectVolume_EffectState_HDRBloom &xCurrentHDRBloom = static_cast<Asura_EffectVolume_EffectState_HDRBloom &>(xNewEffectState);

    m_xSettings.m_fKeyValue = Asura_Maths::Lerp(m_xSettings.m_fKeyValue, xCurrentHDRBloom.m_xSettings.m_fKeyValue, fStrength);
    m_xSettings.m_fWhitePoint = Asura_Maths::Lerp(m_xSettings.m_fWhitePoint, xCurrentHDRBloom.m_xSettings.m_fWhitePoint, fStrength);
    m_xSettings.m_fBlackPoint = Asura_Maths::Lerp(m_xSettings.m_fBlackPoint, xCurrentHDRBloom.m_xSettings.m_fBlackPoint, fStrength);

    if (m_xSettings.m_bDynamicExposure && !xCurrentHDRBloom.m_xSettings.m_bDynamicExposure) {
        m_xSettings.m_bDynamicExposure = true;
        m_xSettings.m_fAdaptationRate = Asura_Maths::Lerp(m_xSettings.m_fAdaptationRate, 0.0f, fStrength);
        m_xSettings.m_fMinLuminance = Asura_Maths::Lerp(m_xSettings.m_fMinLuminance, 0.0f, fStrength);
        m_xSettings.m_fMaxLuminance = Asura_Maths::Lerp(m_xSettings.m_fMaxLuminance, 0.0f, fStrength);
    } else if (!m_xSettings.m_bDynamicExposure && xCurrentHDRBloom.m_xSettings.m_bDynamicExposure) {
        m_xSettings.m_bDynamicExposure = true;
        m_xSettings.m_fAdaptationRate = Asura_Maths::Lerp(0.0f, xCurrentHDRBloom.m_xSettings.m_fAdaptationRate, fStrength);
        m_xSettings.m_fMinLuminance = Asura_Maths::Lerp(0.0f, xCurrentHDRBloom.m_xSettings.m_fMinLuminance, fStrength);
        m_xSettings.m_fMaxLuminance = Asura_Maths::Lerp(0.0f, xCurrentHDRBloom.m_xSettings.m_fMaxLuminance, fStrength);
    } else if (m_xSettings.m_bDynamicExposure && xCurrentHDRBloom.m_xSettings.m_bDynamicExposure) {
        m_xSettings.m_bDynamicExposure = true;
        m_xSettings.m_fAdaptationRate = Asura_Maths::Lerp(m_xSettings.m_fAdaptationRate, xCurrentHDRBloom.m_xSettings.m_fAdaptationRate, fStrength);
        m_xSettings.m_fMinLuminance = Asura_Maths::Lerp(m_xSettings.m_fMinLuminance, xCurrentHDRBloom.m_xSettings.m_fMinLuminance, fStrength);
        m_xSettings.m_fMaxLuminance = Asura_Maths::Lerp(m_xSettings.m_fMaxLuminance, xCurrentHDRBloom.m_xSettings.m_fMaxLuminance, fStrength);
    } else {
        m_xSettings.m_bDynamicExposure = false;
        m_xSettings.m_fFixedLuminance = Asura_Maths::Lerp(m_xSettings.m_fFixedLuminance, xCurrentHDRBloom.m_xSettings.m_fFixedLuminance, fStrength);
    }

    if (m_xSettings.m_bBloomEnabled && !xCurrentHDRBloom.m_xSettings.m_bBloomEnabled) {
        m_xSettings.m_bBloomEnabled = true;
        m_xSettings.m_fBloomCutoff = m_xSettings.m_fBloomCutoff; // RULE-EXCEPTION: R17, target literally self-assigns unchanged bloom fields
        m_xSettings.m_fBloomStrength = Asura_Maths::Lerp(m_xSettings.m_fBloomStrength, 0.0f, fStrength);
        m_xSettings.m_fBloomRadius = m_xSettings.m_fBloomRadius; // RULE-EXCEPTION: R17, target literally self-assigns unchanged bloom fields
        m_xSettings.m_iBloomBlurPasses = m_xSettings.m_iBloomBlurPasses; // RULE-EXCEPTION: R17, target literally self-assigns unchanged bloom fields
        m_xSettings.m_fBloomBlurAlphaBlend = m_xSettings.m_fBloomBlurAlphaBlend; // RULE-EXCEPTION: R17, target literally self-assigns unchanged bloom fields
    } else if (!m_xSettings.m_bBloomEnabled && xCurrentHDRBloom.m_xSettings.m_bBloomEnabled) {
        m_xSettings.m_bBloomEnabled = true;
        m_xSettings.m_fBloomCutoff = xCurrentHDRBloom.m_xSettings.m_fBloomCutoff;
        m_xSettings.m_fBloomStrength = Asura_Maths::Lerp(0.0f, xCurrentHDRBloom.m_xSettings.m_fBloomStrength, fStrength);
        m_xSettings.m_fBloomRadius = xCurrentHDRBloom.m_xSettings.m_fBloomRadius;
        m_xSettings.m_iBloomBlurPasses = xCurrentHDRBloom.m_xSettings.m_iBloomBlurPasses;
        m_xSettings.m_fBloomBlurAlphaBlend = xCurrentHDRBloom.m_xSettings.m_fBloomBlurAlphaBlend;
    } else if (m_xSettings.m_bBloomEnabled && xCurrentHDRBloom.m_xSettings.m_bBloomEnabled) {
        m_xSettings.m_bBloomEnabled = true;
        m_xSettings.m_fBloomCutoff = Asura_Maths::Lerp(m_xSettings.m_fBloomCutoff, xCurrentHDRBloom.m_xSettings.m_fBloomCutoff, fStrength);
        m_xSettings.m_fBloomStrength = Asura_Maths::Lerp(m_xSettings.m_fBloomStrength, xCurrentHDRBloom.m_xSettings.m_fBloomStrength, fStrength);
        m_xSettings.m_fBloomRadius = Asura_Maths::Lerp(m_xSettings.m_fBloomRadius, xCurrentHDRBloom.m_xSettings.m_fBloomRadius, fStrength);
        m_xSettings.m_iBloomBlurPasses = Asura_Maths::Lerp(m_xSettings.m_iBloomBlurPasses, xCurrentHDRBloom.m_xSettings.m_iBloomBlurPasses, fStrength);
        m_xSettings.m_fBloomBlurAlphaBlend = Asura_Maths::Lerp(m_xSettings.m_fBloomBlurAlphaBlend, xCurrentHDRBloom.m_xSettings.m_fBloomBlurAlphaBlend, fStrength);
    } else {
        m_xSettings.m_bBloomEnabled = false;
    }

    return true;
}

// match: 0x0121F5B0
Asura_EffectVolume_EffectState_Weather::Asura_EffectVolume_EffectState_Weather()
    : Asura_EffectVolume_EffectState(0x16277601), m_uWeatherHash(0u)
{
}

// match: 0x0121F6E0
bool Asura_EffectVolume_EffectState_Weather::Blend(Asura_EffectVolume_EffectState &xNewEffectState, float fStrength)
{
    Asura_Weather_System::SetWeatherCylinder(m_uWeatherHash);

    if (m_uWeatherHash != 0u) {
        Asura_Weather_System::SetWeatherCylinderStrength(fStrength);
    } else {
        Asura_Weather_System::SetWeatherCylinderStrength(0.0f);
    }

    return false;
}

// match: 0x0121F770
Asura_EffectVolume_EffectState_Shelter::Asura_EffectVolume_EffectState_Shelter()
    : Asura_EffectVolume_EffectState(0x47E1FAF2)
{
}

// match: 0x0121F8A0
bool Asura_EffectVolume_EffectState_Shelter::Blend(Asura_EffectVolume_EffectState &xNewEffectState, float fStrength)
{
    if (fStrength > 0.0f) {
        Asura_Weather_System::SetWeatherCylinderStrength(1.0f - fStrength);
    }

    return true;
}

// match: 0x0121F920
Asura_EffectVolume_EffectState_PFX::Asura_EffectVolume_EffectState_PFX()
    : Asura_EffectVolume_EffectState(0x857FFDCF), m_uPFXGuid(0u)
{
}

// match: 0x0121FA50
bool Asura_EffectVolume_EffectState_PFX::Blend(Asura_EffectVolume_EffectState &xNewEffectState, float fStrength)
{
    Asura_ClientEntity_PFX_Effect *pxPFXEffect = Asura_ClientEntity_PFX_Effect::FindEntity(m_uPFXGuid);
    if (pxPFXEffect != NULL) {
        bool bActive = (fStrength > 0.0f) ? true : false;
        pxPFXEffect->Activate(bActive);
    }

    return false;
}

// match: 0x0121FB00
void Asura_EffectVolume_EffectState_PFX::SetPFXGuid(unsigned int uGuid)
{
    m_uPFXGuid = uGuid;
}
