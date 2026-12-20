#pragma once

#include "SpecialFX/Pfx/Asura_PFX_Effect.h"

// vtable: 0x01A00408
class Sniper2_GlintPFX_Effect : public Asura_PFX_Effect {
    typedef Asura_PFX_Effect PARENT;
public:
    virtual ~Sniper2_GlintPFX_Effect();
    virtual void Update();
    static unsigned int Create(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xDirection, unsigned int uTemplate, float fStartAge, float fEndAge, unsigned short usPFXFlags, unsigned int uCreatorGuid);
protected:
    Sniper2_GlintPFX_Effect(unsigned short usPFXFlags, float fEndAge);
    virtual Asura_PFX_Particle_Source *CreateParticleSource(Asura_PFX_Effect *pxEffect, const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xDirection, unsigned int uTemplateNameHash, const Asura_PFX_Volume &xVolume);
    /* 0x0134 */ float m_fEndingAge;
};
