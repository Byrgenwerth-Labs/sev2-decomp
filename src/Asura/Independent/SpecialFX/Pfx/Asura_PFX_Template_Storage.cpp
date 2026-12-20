#include "SpecialFX/Pfx/Asura_PFX_Template_Storage.h"
#include "SpecialFX/Pfx/Asura_PFX_Templates.h"



















// data: 0x01BF11A0
Asura_ResourceSetWithOverride<Asura_PFX_Effect_Template, 9> Asura_PFX_TemplateStorage<Asura_PFX_Effect_Template, 9>::s_xResourceSet("Asura_PFX_Effect_Template");
// data: 0x01BEFE20
Asura_ResourceSetWithOverride<Asura_PFX_Source_Template, 10> Asura_PFX_TemplateStorage<Asura_PFX_Source_Template, 10>::s_xResourceSet("Asura_PFX_Source_Template");
// data: 0x01BEEAA0
Asura_ResourceSetWithOverride<Asura_PFX_Particle_Template, 10> Asura_PFX_TemplateStorage<Asura_PFX_Particle_Template, 10>::s_xResourceSet("Asura_PFX_Particle_Template");
// data: 0x01BEE920
Asura_ResourceSetWithOverride<Asura_PFX_Trail_Template, 6> Asura_PFX_TemplateStorage<Asura_PFX_Trail_Template, 6>::s_xResourceSet("Asura_PFX_Trail_Template");

// match: 0x01209E90
template <>
Asura_PFX_Particle_Template *Asura_PFX_TemplateStorage<Asura_PFX_Particle_Template, 10>::GetTemplateByHash(unsigned int uHash, bool bCheckForOverrides)
{
    return GetTemplateByHash_Internal(uHash, bCheckForOverrides);
}

// match: 0x01209EF0
template <>
Asura_PFX_Source_Template *Asura_PFX_TemplateStorage<Asura_PFX_Source_Template, 10>::GetTemplateByHash(unsigned int uHash, bool bCheckForOverrides)
{
    return GetTemplateByHash_Internal(uHash, bCheckForOverrides);
}

// match: 0x01209F50
template <>
Asura_PFX_Trail_Template *Asura_PFX_TemplateStorage<Asura_PFX_Trail_Template, 6>::GetTemplateByHash(unsigned int uHash, bool bCheckForOverrides)
{
    return GetTemplateByHash_Internal(uHash, bCheckForOverrides);
}

// match: 0x01209FB0
template <>
Asura_PFX_Effect_Template *Asura_PFX_TemplateStorage<Asura_PFX_Effect_Template, 9>::GetTemplateByHash(unsigned int uHash, bool bCheckForOverrides)
{
    Asura_PFX_Effect_Template *pxTemplate = GetTemplateByHash_Internal(uHash, bCheckForOverrides);
    return pxTemplate;
}
