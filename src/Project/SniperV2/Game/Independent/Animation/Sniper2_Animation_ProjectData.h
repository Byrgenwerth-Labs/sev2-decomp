#pragma once

#include "Rendering/Asura_SortedRender.h"

class Asura_Animation;
class Asura_Blueprint;
class Sniper2_MeshRenderEffect;
class Sniper2_SkinEffect;

// vtable: 0x019D5BEC
class Sniper2_Animation_ProjectData : public Asura_SortedRender_CustomRenderer {
public:
    Sniper2_Animation_ProjectData();
    virtual ~Sniper2_Animation_ProjectData();













    // match: 0x01644300
    Sniper2_SkinEffect *GetSkinEffect() { return m_pxSkinEffect; }
    const Sniper2_SkinEffect *GetSkinEffect() const;
    void CreateSkinEffectFromBlueprint(const Asura_Blueprint &xBlueprint, Asura_Animation *const pxAnimation);
    void SetSkinEffect(Sniper2_SkinEffect *pxSkinEffect, bool bDeleteCurrent);
    void SetMeshRenderEffect(Sniper2_MeshRenderEffect *pxMeshRenderEffect);
    Sniper2_MeshRenderEffect *GetMeshRenderEffect();
    Sniper2_MeshRenderEffect *GetMeshRenderEffect() const;
    bool RenderUsingMeshRenderEffect(const Asura_Animation &xAnimation, unsigned int uCamVisFlags, unsigned int uRenderFlags) const;
    bool RenderUsingSkinEffect(const Asura_Animation &xAnimation, unsigned int uCamVisFlags, unsigned int uRenderFlags) const;
    bool HasAnyCustomRendersActive() const;




    // match: 0x016448B0
    void SetAnimation(Asura_Animation *pxAnimation) { m_pxAnimation = pxAnimation; }
    // match: 0x01643E60
    Asura_Animation *GetAnimation() const { return m_pxAnimation; }
    virtual bool ShouldReplaceAsuraRender(Asura_Animation *pxAnimation);
    virtual void RenderOpaque();
    virtual void RenderTransparent();
private:
    /* 0x0010 */ Asura_Animation *m_pxAnimation;
    /* 0x0014 */ Sniper2_MeshRenderEffect *m_pxMeshRenderEffect;
    /* 0x0018 */ Sniper2_SkinEffect *m_pxSkinEffect;
};





// match: 0x01776510
inline Sniper2_MeshRenderEffect *Sniper2_Animation_ProjectData::GetMeshRenderEffect()
{
    return m_pxMeshRenderEffect;
}
