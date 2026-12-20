#pragma once

class Asura_Animation;
class Sniper2_SkinEffect;

// pdbx: 0x96AF, 1 bytes
class Sniper2_Platform_SkinEffect_CustomMeshRenderer {
public:
    bool SetSkinEffect(const Sniper2_SkinEffect *pxSkinEffect);
    void Render(const Asura_Animation &xAnimation, bool bRenderAttachments, bool bRenderingShadow);
};
