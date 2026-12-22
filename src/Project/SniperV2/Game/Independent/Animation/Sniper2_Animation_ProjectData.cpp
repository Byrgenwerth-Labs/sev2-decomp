#include "Animation/Sniper2_Animation_ProjectData.h"
#include "Animation/Asura_Hierarchy.h"
#include "SpecialFX/Sniper2_MeshRenderEffect.h"
#include "SpecialFX/Sniper2_SkinEffect.h"
#include "Animation/Asura_Hierarchy_Tween.h"
#include "Entity/Container/Asura_ContainerState.h"
#include "SpecialFX/Pfx/Asura_PFX_Enums.h"





















// match: 0x014DDB70
Sniper2_Animation_ProjectData::Sniper2_Animation_ProjectData()
    : m_pxAnimation(NULL), m_pxMeshRenderEffect(NULL), m_pxSkinEffect(NULL)
{
}
// match: 0x014DDC70
Sniper2_Animation_ProjectData::~Sniper2_Animation_ProjectData()
{
    if (m_pxMeshRenderEffect != NULL) {
        m_pxMeshRenderEffect->Release();
    }

    if (m_pxSkinEffect != NULL) {
        delete m_pxSkinEffect;
    }
}

// match: 0x014DDDB0
void Sniper2_Animation_ProjectData::SetMeshRenderEffect(Sniper2_MeshRenderEffect *pxMeshRenderEffect)
{
    if (m_pxMeshRenderEffect != NULL && pxMeshRenderEffect != m_pxMeshRenderEffect) {
        m_pxMeshRenderEffect->Release();
    }

    m_pxMeshRenderEffect = pxMeshRenderEffect;
}
// match: 0x014DDE30
bool Sniper2_Animation_ProjectData::RenderUsingMeshRenderEffect(const Asura_Animation &xAnimation, unsigned int uCamVisFlags, unsigned int uRenderFlags) const
{
    if (m_pxMeshRenderEffect != NULL && m_pxMeshRenderEffect->IsEnabled()) {
        if (m_pxMeshRenderEffect->IsVisible()) {
            if (!Asura_SortedRender::IsObjectInstanced() || Asura_SortedRender::GetCurrentInstanceStrip() == 0) {
                m_pxMeshRenderEffect->Render(xAnimation, uCamVisFlags, uRenderFlags);
            }
        }
        return true;
    }

    return false;
}
// match: 0x014DDF90
void Sniper2_Animation_ProjectData::CreateSkinEffectFromBlueprint(const Asura_Blueprint &xBlueprint, Asura_Animation *const pxAnimation)
{
    SetSkinEffect(Sniper2_SkinEffect::CreateFromBlueprint(xBlueprint, pxAnimation), true);
}
// match: 0x014DE000
void Sniper2_Animation_ProjectData::SetSkinEffect(Sniper2_SkinEffect *pxSkinEffect, bool bDeleteCurrent)
{
    if (bDeleteCurrent) {
        delete m_pxSkinEffect;
    }

    m_pxSkinEffect = pxSkinEffect;
}
// match: 0x014DE0B0
bool Sniper2_Animation_ProjectData::RenderUsingSkinEffect(const Asura_Animation &xAnimation, unsigned int uCamVisFlags, unsigned int uRenderFlags) const
{
    if (m_pxSkinEffect != NULL && m_pxSkinEffect->IsEffected()) {
        m_pxSkinEffect->Render(xAnimation, uCamVisFlags, uRenderFlags);
        return true;
    }

    return false;
}
// match: 0x014DE140
bool Sniper2_Animation_ProjectData::HasAnyCustomRendersActive() const
{
    return (m_pxMeshRenderEffect != NULL && m_pxMeshRenderEffect->IsEnabled()) ||
           (m_pxSkinEffect != NULL && m_pxSkinEffect->IsEffected());
}
// match: 0x014DE1F0
bool Sniper2_Animation_ProjectData::ShouldReplaceAsuraRender(Asura_Animation *pxAnimation)
{
    return HasAnyCustomRendersActive();
}
// match: 0x014DE250
void Sniper2_Animation_ProjectData::RenderOpaque()
{
    if (!RenderUsingMeshRenderEffect(*m_pxAnimation, 0, 0)) {
        RenderUsingSkinEffect(*m_pxAnimation, 0, 0);
    }
}
// match: 0x014DE2D0
void Sniper2_Animation_ProjectData::RenderTransparent()
{
    if (!RenderUsingMeshRenderEffect(*m_pxAnimation, 0, 0)) {
        RenderUsingSkinEffect(*m_pxAnimation, 0, 0);
    }
}
