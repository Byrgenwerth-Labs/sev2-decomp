#pragma once

#include "Rendering/Asura_SortedRender.h"

class Asura_Animation;
class Asura_Blueprint;
class Sniper2_MeshRenderEffect;
class Sniper2_SkinEffect;











// vtable: 0x019D5BEC
// 0xAD24: 28 bytes, unique name VSniper2_Animation_ProjectData@@, property 0x0226
class Sniper2_Animation_ProjectData : public Asura_SortedRender_CustomRenderer {
    // base Asura_SortedRender_CustomRenderer at 0
public:
    Sniper2_Animation_ProjectData();
    virtual ~Sniper2_Animation_ProjectData();
    // match: 0x01644300
    // Sniper2_Animation_ProjectData::GetSkinEffect
    Sniper2_SkinEffect *GetSkinEffect() { return m_pxSkinEffect; }
    const Sniper2_SkinEffect *GetSkinEffect() const;
    void CreateSkinEffectFromBlueprint(const Asura_Blueprint &, Asura_Animation *const);
    void SetSkinEffect(Sniper2_SkinEffect *, bool);
    void SetMeshRenderEffect(Sniper2_MeshRenderEffect *);
    Sniper2_MeshRenderEffect *GetMeshRenderEffect();
    Sniper2_MeshRenderEffect *GetMeshRenderEffect() const;
    bool RenderUsingMeshRenderEffect(const Asura_Animation &, unsigned int, unsigned int) const;
    bool RenderUsingSkinEffect(const Asura_Animation &, unsigned int, unsigned int) const;
    bool HasAnyCustomRendersActive() const;



    // match: 0x016448B0
    // Sniper2_Animation_ProjectData::SetAnimation
    void SetAnimation(Asura_Animation *pxAnimation) { m_pxAnimation = pxAnimation; }
    // match: 0x01643E60
    // Sniper2_Animation_ProjectData::GetAnimation
    Asura_Animation *GetAnimation() const { return m_pxAnimation; }  // pdbx: line 45
    virtual bool ShouldReplaceAsuraRender(Asura_Animation *);
    virtual void RenderOpaque();
    virtual void RenderTransparent();
private:
    /* 0x0010 */ Asura_Animation *m_pxAnimation;
    /* 0x0014 */ Sniper2_MeshRenderEffect *m_pxMeshRenderEffect;
    /* 0x0018 */ Sniper2_SkinEffect *m_pxSkinEffect;
};



// match: 0x01776510
// Sniper2_Animation_ProjectData::GetMeshRenderEffect
inline Sniper2_MeshRenderEffect *Sniper2_Animation_ProjectData::GetMeshRenderEffect()
{
    return m_pxMeshRenderEffect;
}
