#include "SpecialFX/Pfx/Sniper2_GlintPFX_Source.h"
#include "SpecialFX/Pfx/Asura_PFX_Classes.h"

















// match: 0x01698F80
Sniper2_GlintPFX_Particle_Source::Sniper2_GlintPFX_Particle_Source(Asura_PFX_Effect *pxEffect, const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xDirection, unsigned int uTemplateNameHash, const Asura_PFX_Volume &xVolume)
    : Asura_PFX_Particle_Source(pxEffect, xPosition, xDirection, uTemplateNameHash, xVolume)
    , m_bParticleAgeSet(false)
    , m_bNeedsToSetAge(false)
{
}

// match: 0x01699090
Sniper2_GlintPFX_Particle_Source::~Sniper2_GlintPFX_Particle_Source()
{
}

// match: 0x016990F0
void Sniper2_GlintPFX_Particle_Source::Update(bool bVisible, const Asura_Spline<Asura_Vector_3> *pxSpline)
{
    Asura_PFX_Particle_Source::Update(bVisible, pxSpline);

    if (m_pxParticles != NULL && !m_bParticleAgeSet && m_bNeedsToSetAge && IsRunning()) {

        for (unsigned int u = 0; u < GetNumParticles(); ++u) {

            m_pxParticles[u].m_fAge = GetAge();
        }

        m_bParticleAgeSet = true;
    }
}

// match: 0x01699240
void Sniper2_GlintPFX_Particle_Source::Render()
{
    if (m_bParticleAgeSet || !m_bNeedsToSetAge) {

        Asura_PFX_Particle_Source::Render();
    }
}
