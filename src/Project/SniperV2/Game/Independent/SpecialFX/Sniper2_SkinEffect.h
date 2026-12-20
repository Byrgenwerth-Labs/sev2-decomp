#pragma once

#include "Rendering/Asura_Colour.h"

class Asura_AVector4;
class Asura_Animation;
class Asura_Blueprint;
class Asura_Hierarchy_Skin;
class Asura_Mempool;
class Sniper2_PFX_SkinEffect;
class Sniper2_SkinEffect;

// guess: SNIPER2_SKIN_EFFECT_DISTORTION: read by 8 modules; narrowest common header (8 readers)
// pdbx: 0x9291, 4 bytes
enum SNIPER2_SKIN_EFFECT_DISTORTION {
    SNIPER2_SKIN_EFFECT_DISTORTION_NONE = 0,
    SNIPER2_SKIN_EFFECT_DISTORTION_WATER = 1,
    SNIPER2_SKIN_EFFECT_DISTORTION_XRAY = 2,
    SNIPER2_SKIN_EFFECT_NUM_DISTORTION_TYPES = 3,
};

// guess: SNIPER2_SKIN_EFFECT_TRANSITION: read by 8 modules; narrowest common header (8 readers)
// pdbx: 0x928F, 4 bytes
enum SNIPER2_SKIN_EFFECT_TRANSITION {
    SNIPER2_SKIN_EFFECT_TRANSITION_SNAP = 0,
    SNIPER2_SKIN_EFFECT_TRANSITION_NOISE = 1,
    SNIPER2_SKIN_EFFECT_TRANSITION_PLANE = 2,
    SNIPER2_SKIN_EFFECT_TRANSITION_PFXONLY = 3,
    SNIPER2_SKIN_EFFECT_NUM_TRANSITION_TYPES = 4,
};

// pdbx: 0x966C, 88 bytes
struct Sniper2_SkinEffect_Parameters {
    /* 0x0000 */ float m_fTextureScale;
    /* 0x0004 */ float m_fTransitionScale;
    /* 0x0008 */ float m_fVariationSpeed;
    /* 0x000C */ float m_fTransitionLength;
    /* 0x0010 */ float m_fMaxVisibilityDistance;
    /* 0x0014 */ float m_fMaxVisibilityAngle;
    /* 0x0018 */ float m_fPFXStart;
    /* 0x001C */ float m_fPFXEnd;
    /* 0x0020 */ Asura_RGBA m_xTransitionColour;
    /* 0x0030 */ SNIPER2_SKIN_EFFECT_TRANSITION m_eTransitionType;
    /* 0x0034 */ SNIPER2_SKIN_EFFECT_DISTORTION m_eDistortionType;
    /* 0x0038 */ bool m_bUseSecondaryTexture;
    /* 0x0039 */ bool m_bUseSkeleton;
    /* 0x003C */ unsigned int m_uNoiseTextureHash;
    /* 0x0040 */ Asura_AVector4 m_xPlane;
    /* 0x0050 */ unsigned int m_uPFXHash;
    /* 0x0054 */ float m_fMinVolume;
    Sniper2_SkinEffect_Parameters();
};

// pdbx: 0x967C, 16 bytes
class Sniper2_SkinEffect_SortedItem {
public:
    void Initialise(Sniper2_SkinEffect_SortedItem *&pxHead, Sniper2_SkinEffect_SortedItem *&pxTail, const Sniper2_SkinEffect *pxSkinEffect, const Asura_Animation &xAnimation);
    Sniper2_SkinEffect_SortedItem *GetNext();
    const Sniper2_SkinEffect *GetSkinEffect() const;
    const Asura_Animation &GetAnimation() const;
private:
    /* 0x0000 */ Sniper2_SkinEffect_SortedItem *m_pxNext;
    /* 0x0004 */ Sniper2_SkinEffect_SortedItem *m_pxPrev;
    /* 0x0008 */ const Sniper2_SkinEffect *m_pxSkinEffect;
    /* 0x000C */ const Asura_Animation *m_pxAnimation;
};

// pdbx: 0x96A7, 128 bytes
class Sniper2_SkinEffect {
public:
    enum SNIPER2_SKIN_EFFECT_STATE {
        SNIPER2_SKIN_EFFECT_STATE_ENABLED = 0,
        SNIPER2_SKIN_EFFECT_STATE_DISABLED = 1,
        SNIPER2_SKIN_EFFECT_STATE_ENABLING = 2,
        SNIPER2_SKIN_EFFECT_STATE_DISABLING = 3,
        MAX_STATES = 4,
    };
    ~Sniper2_SkinEffect();
    static Sniper2_SkinEffect *CreateFromBlueprint(const Asura_Blueprint &xBlueprint, Asura_Animation *const pxAnim);
    static void Initialise();
    static void Shutdown();
    static void RenderTransparentPasses();
    void SetupPFXEffect();
    bool Trigger();
    bool Reset(bool bInstant);
    bool Update();
    bool UpdateAnimated();
    bool UpdateStatic();
    void Render(const Asura_Animation &xAnimation, const unsigned int uCamVisFlags, const unsigned int uRenderFlags) const;
    bool IsEffected() const;
    bool IsCompletelyEffected() const;
    bool IsActive() const;
    bool IsTransitionAnimated() const;
    void UpdateTransition();
    float GetTransitionTime() const;
    void SetTransitionTime(float);
    float GetTransitionValue(const bool bForSkeleton) const;
    void SetTransitionValue(float);
    Sniper2_SkinEffect::SNIPER2_SKIN_EFFECT_STATE GetState() const;
    void SetState(Sniper2_SkinEffect::SNIPER2_SKIN_EFFECT_STATE eNewState);
    unsigned int GetSeed() const;
    void SetSeed(unsigned int);
    unsigned int GetBlueprintID() const;
    float GetMaxVisibilityDistance() const;
    float GetMaxVisibilityAngle() const;
    float GetTextureScale() const;
    const Asura_RGBA &GetTransitionColour() const;
    float GetTransitionLength() const;
    float GetTransitionScale() const;
    float GetVariationSpeed() const;
    SNIPER2_SKIN_EFFECT_TRANSITION GetTransitionType() const;
    SNIPER2_SKIN_EFFECT_DISTORTION GetDistortionType() const;
    unsigned int GetNoiseTextureID() const;
    const Asura_AVector4 &GetPlane() const;
    Sniper2_PFX_SkinEffect *GetPFXEffect() const;
    bool UsesSecondaryTexture() const;
    bool IsRequestedByServer() const;
    void SetRequestedByServer(bool);
    static void SetIsFinalPass(const bool bIsFinalPass);
    static bool IsFinalPass();
protected:
    Sniper2_SkinEffect(Asura_Animation *const pxAnim, const unsigned int uBPHashID, const Sniper2_SkinEffect_Parameters &xParameters);
    static void Platform_Initialise();
    static void Platform_Shutdown();
    void Platform_BeginRender() const;
    void Platform_RenderSkin(const Asura_Animation &xAnimation, const Asura_Hierarchy_Skin &xSkin) const;
    void Platform_EndRender() const;
    static Asura_Mempool *g_pxItemPool;
    static Sniper2_SkinEffect_SortedItem *g_pxFirstItem;
    static Sniper2_SkinEffect_SortedItem *g_pxLastItem;
    static bool s_bIsFinalPass;
    /* 0x0000 */ unsigned int m_uBlueprintID;
    /* 0x0004 */ Sniper2_SkinEffect::SNIPER2_SKIN_EFFECT_STATE m_eState;
    /* 0x0008 */ float m_fTransitionTime;
    /* 0x000C */ float m_fTransitionValue;
    /* 0x0010 */ unsigned int m_uSeed;
    /* 0x0014 */ int m_iNoiseTextureID;
    /* 0x0018 */ int m_iSecondaryTextureID;
    /* 0x001C */ unsigned int m_uPFXEffectID;
    /* 0x0020 */ bool m_bRequestedByServer;
    /* 0x0024 */ Asura_Animation *m_pxAnimation;
    /* 0x0028 */ Sniper2_SkinEffect_Parameters m_xParameters;
};
