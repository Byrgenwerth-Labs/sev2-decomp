#pragma once

#include "SpecialFX/Pfx/Asura_PFX_Source.h"

class Asura_Matrix_3x3;
class Asura_PFX_Effect;
class Asura_PFX_Volume;
template <typename T> class Asura_Spline;
class Asura_Vector_3;

// pdbx: 0x13B38, 144 bytes, vtable 0x01A0055C
class Sniper2_GlintPFX_Particle_Source : public Asura_PFX_Particle_Source {
public:
    typedef Asura_PFX_Particle_Source PARENT;
    Sniper2_GlintPFX_Particle_Source(Asura_PFX_Effect *pxEffect, const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xDirection, unsigned int uTemplateNameHash, const Asura_PFX_Volume &xVolume);
    virtual ~Sniper2_GlintPFX_Particle_Source();
    virtual void Update(bool bVisible, const Asura_Spline<Asura_Vector_3> *pxSpline);
    virtual void Render();
    void SetNeedsToSetAge(bool bNeed);
private:
    /* 0x008C */ bool m_bParticleAgeSet;
    /* 0x008D */ bool m_bNeedsToSetAge;
};








// match: 0x01698CE0
inline void Sniper2_GlintPFX_Particle_Source::SetNeedsToSetAge(bool bNeed) { m_bNeedsToSetAge = bNeed; }
