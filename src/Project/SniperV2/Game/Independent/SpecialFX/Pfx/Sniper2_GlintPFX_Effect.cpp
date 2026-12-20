#include "SpecialFX/Pfx/Sniper2_GlintPFX_Effect.h"

#include "SpecialFX/Pfx/Asura_PFX_System.h"
#include "SpecialFX/Pfx/Sniper2_GlintPFX_Source.h"





























// match: 0x016988A0
Sniper2_GlintPFX_Effect::Sniper2_GlintPFX_Effect(unsigned short usPFXFlags, float fEndAge)
    : PARENT(usPFXFlags)
    , m_fEndingAge(fEndAge)
{
}
// match: 0x01698990
Sniper2_GlintPFX_Effect::~Sniper2_GlintPFX_Effect()
{
}






// match: 0x016989F0
unsigned int Sniper2_GlintPFX_Effect::Create(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xDirection, unsigned int uTemplate, float fStartAge, float fEndAge, unsigned short usPFXFlags, unsigned int uCreatorGuid)
{
    ASURA_ASSERTF(uTemplate!=ASURA_HASH_ID_UNSET, "Sniper_GlintPFX::Create called with unset template hash. Creator Guid %u", uCreatorGuid);
    ASURA_ASSERT(fStartAge < fEndAge, "Sniper_GlintPFX::Create ending age is less that starting age");

    if (uTemplate != ASURA_HASH_ID_UNSET && Asura_PFX_System::CanCreateEffect())
    {
        unsigned short usFlags = usPFXFlags;
        if (!(usFlags & 0x0400))
        {
            usFlags |= 0x0400;
        }

        Sniper2_GlintPFX_Effect *pxEffect = new Sniper2_GlintPFX_Effect(usFlags, fEndAge);
        pxEffect->InitialiseFromTemplate(xPosition, xDirection, uTemplate, NULL, usFlags, uCreatorGuid);
        if (pxEffect != NULL && pxEffect->GetState() != ASURA_PFX_EFFECT_DESTROYED)
        {
            if (fStartAge > 0.0f)
            {
                pxEffect->SetAge(fStartAge);
                for (SourceCollection::Iterator xIterator = pxEffect->m_xSources.GetBegin(); xIterator.IsIterating(); xIterator.Next())
                {
                    Sniper2_GlintPFX_Particle_Source *pxSource = static_cast<Sniper2_GlintPFX_Particle_Source *>(xIterator.GetData());
                    if (pxSource != NULL)
                    {
                        pxSource->SetNeedsToSetAge(true);
                    }
                }
            }

            return pxEffect->GetID();
        }
    }

    return ASURA_PFX_INVALID_EFFECT_ID;
}

// match: 0x01698D30
void Sniper2_GlintPFX_Effect::Update()
{
    PARENT::Update();

    if (GetAge() >= m_fEndingAge && !IsStopping() && !IsDestroyed())
    {
        Stop(true);
    }
}



// match: 0x01698DD0
Asura_PFX_Particle_Source *Sniper2_GlintPFX_Effect::CreateParticleSource(Asura_PFX_Effect *pxEffect, const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xDirection, unsigned int uTemplateNameHash, const Asura_PFX_Volume &xVolume)
{
    return new Sniper2_GlintPFX_Particle_Source(pxEffect, xPosition, xDirection, uTemplateNameHash, xVolume);
}
