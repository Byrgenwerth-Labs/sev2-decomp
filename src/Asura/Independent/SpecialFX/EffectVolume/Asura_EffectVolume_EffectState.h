#pragma once

#include "Entity/Triggers/EffectVolume/Asura_EffectVolume_Effect.h"



































// vtable: 0x019A3AC4
class Asura_EffectVolume_EffectState {
public:
    virtual void ApplyToCamera(unsigned int);
    virtual bool Blend(Asura_EffectVolume_EffectState &, float);

    // match: 0x01219ED0
    unsigned int GetEffectTypeHash() { return m_uEffectTypeHash; }
    Asura_EffectVolume_EffectState(unsigned int);
    virtual ~Asura_EffectVolume_EffectState();

protected:
    bool m_bHashData;
    unsigned int m_uEffectTypeHash;
};
// vtable: 0x019A3AB4
class Asura_EffectVolume_EffectState_Fog : public Asura_EffectVolume_EffectState {
    friend class Asura_EffectVolume_Effect_Fog;
public:
    virtual void ApplyToCamera(unsigned int);
    virtual bool Blend(Asura_EffectVolume_EffectState &, float);
    void InitialiseToCurrentExistingFog();
    Asura_EffectVolume_EffectState_Fog();
protected:
    Asura_Fog_Parameters m_xFogParameters;
    typedef Asura_EffectVolume_EffectState PARENT;
};
// vtable: 0x019A3AA4
class Asura_EffectVolume_EffectState_FSFX : public Asura_EffectVolume_EffectState {
public:
    virtual void ApplyToCamera(unsigned int);
    virtual bool Blend(Asura_EffectVolume_EffectState &, float);
    void BlendStrengthOnly(float);
    // match: 0x00E96150
    void SetTemplateParameter(const Asura_FSFXTemplate_Parameters &xTemplateParameter) { m_xTemplateParameter = xTemplateParameter; }
    Asura_EffectVolume_EffectState_FSFX();
private:
    Asura_FSFXTemplate_Parameters m_xTemplateParameter;
    typedef Asura_EffectVolume_EffectState PARENT;
};
// vtable: 0x019A3AD4
class Asura_EffectVolume_EffectState_HDRBloom : public Asura_EffectVolume_EffectState {
public:
    Asura_EffectVolume_EffectState_HDRBloom();
    virtual void ApplyToCamera(unsigned int);
    virtual bool Blend(Asura_EffectVolume_EffectState &, float);
    // match: 0x00E96710
    void SetHDRSettings(const Asura_CameraData::HDRSettings &xSettings) { m_xSettings = xSettings; }
private:
    Asura_CameraData::HDRSettings m_xSettings;
    typedef Asura_EffectVolume_EffectState PARENT;
};
// vtable: 0x019A3AE4
class Asura_EffectVolume_EffectState_Weather : public Asura_EffectVolume_EffectState {
public:
    Asura_EffectVolume_EffectState_Weather();
    virtual bool Blend(Asura_EffectVolume_EffectState &, float);
    // match: 0x00E96DB0
    void SetParameters(unsigned int uWeatherHash) { m_uWeatherHash = uWeatherHash; }
protected:
    unsigned int m_uWeatherHash;
    typedef Asura_EffectVolume_EffectState PARENT;
};
// vtable: 0x019A3AF4
class Asura_EffectVolume_EffectState_Shelter : public Asura_EffectVolume_EffectState {
public:
    Asura_EffectVolume_EffectState_Shelter();
    virtual bool Blend(Asura_EffectVolume_EffectState &, float);
    typedef Asura_EffectVolume_EffectState PARENT;
};
// vtable: 0x019A3B04
class Asura_EffectVolume_EffectState_PFX : public Asura_EffectVolume_EffectState {
public:
    Asura_EffectVolume_EffectState_PFX();
    virtual bool Blend(Asura_EffectVolume_EffectState &, float);
    void SetPFXGuid(unsigned int uGuid);
protected:
    unsigned int m_uPFXGuid;
    typedef Asura_EffectVolume_EffectState PARENT;
};
