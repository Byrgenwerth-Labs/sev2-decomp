#pragma once

#include "Rendering/Asura_SortedRender.h"

class Asura_Animation;
class Asura_Blueprint;
class Sniper2_MeshRenderEffect;
class Sniper2_SkinEffect;

// pdbx: 0xAD24, 28 bytes, vtable 0x019D5BEC
class Sniper2_Animation_ProjectData : public Asura_SortedRender_CustomRenderer {
public:
    Sniper2_Animation_ProjectData();
    virtual ~Sniper2_Animation_ProjectData();
    Sniper2_SkinEffect *GetSkinEffect();
    const Sniper2_SkinEffect *GetSkinEffect() const;
    void CreateSkinEffectFromBlueprint(const Asura_Blueprint &xBlueprint, Asura_Animation *const pxAnimation);
    void SetSkinEffect(Sniper2_SkinEffect *pxSkinEffect, bool bDeleteCurrent);
    void SetMeshRenderEffect(Sniper2_MeshRenderEffect *pxMeshRenderEffect);
    Sniper2_MeshRenderEffect *GetMeshRenderEffect();
    Sniper2_MeshRenderEffect *GetMeshRenderEffect() const;
    bool RenderUsingMeshRenderEffect(const Asura_Animation &xAnimation, unsigned int uCamVisFlags, unsigned int uRenderFlags) const;
    bool RenderUsingSkinEffect(const Asura_Animation &xAnimation, unsigned int uCamVisFlags, unsigned int uRenderFlags) const;
    bool HasAnyCustomRendersActive() const;
    void SetAnimation(Asura_Animation *pxAnimation);
    Asura_Animation *GetAnimation() const;
    virtual bool ShouldReplaceAsuraRender(Asura_Animation *pxAnimation);
    virtual void RenderOpaque();
    virtual void RenderTransparent();
private:
    /* 0x0010 */ Asura_Animation *m_pxAnimation;
    /* 0x0014 */ Sniper2_MeshRenderEffect *m_pxMeshRenderEffect;
    /* 0x0018 */ Sniper2_SkinEffect *m_pxSkinEffect;
};
