#pragma once

class Asura_Animation;
class Sniper2_SkinEffect;















// 0x96AF: 1 bytes, unique name VSniper2_Platform_SkinEffect_CustomMeshRenderer@@, property 0x0200
class Sniper2_Platform_SkinEffect_CustomMeshRenderer {
public:
    // match: 0x016976F0
    // Sniper2_Platform_SkinEffect_CustomMeshRenderer::SetSkinEffect
    bool SetSkinEffect(const Sniper2_SkinEffect *pxSkinEffect) { return false; }
    // match: 0x01697730
    // Sniper2_Platform_SkinEffect_CustomMeshRenderer::Render
    void Render(const Asura_Animation &xAnimation, bool bRenderAttachments, bool bRenderingShadow) { }
};
