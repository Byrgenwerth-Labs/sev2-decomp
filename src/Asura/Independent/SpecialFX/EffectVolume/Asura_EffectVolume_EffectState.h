#pragma once



































// vtable: 0x019A3AC4
class Asura_EffectVolume_EffectState {
public:
    virtual void ApplyToCamera(unsigned int);
    virtual bool Blend(Asura_EffectVolume_EffectState &, float);

    unsigned int GetEffectTypeHash();
    Asura_EffectVolume_EffectState(unsigned int);
    virtual ~Asura_EffectVolume_EffectState();

protected:
    bool m_bHashData;
    unsigned int m_uEffectTypeHash;
};
