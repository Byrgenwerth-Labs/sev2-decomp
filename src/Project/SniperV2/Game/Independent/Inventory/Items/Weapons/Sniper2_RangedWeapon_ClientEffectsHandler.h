#pragma once

#include "Core/Asura_Maths.h"
#include "SpecialFX/Pfx/Asura_PFX_Effect.h"
#ifdef PlaySound
#undef PlaySound
#endif

template <typename T> class Asura_HashTable;
template <typename T> class Asura_Spline;
class Asura_Animation;
class Asura_AnimationAttachment;
class Asura_Blueprint;
class Asura_Matrix_3x3;
class Asura_Physics_Object;
class Sniper2_Ephemeron_Emitter;
class Sniper2_InventoryWeapon_RangedWeapon;
class Sniper2_BulletPathNode;
// vtable: 0x01A03C4C
// pdbx: 0x2477A, 124 bytes, vtable 0x01A019AC
class Sniper2_RangedWeapon_ClientEffectsHandler {
public:
    enum EffectType {
        EFFECT_ANY = -1,
        EFFECT_IDLE = 0,
        EFFECT_IDLE_EMPTY = 1,
        EFFECT_IDLE_STOWED = 2,
        EFFECT_RELOAD_BEGIN = 3,
        EFFECT_RELOAD_ROUND = 4,
        EFFECT_RELOAD_END = 5,
        EFFECT_RELOAD_ROUND_EMPTY = 6,
        EFFECT_FIRE_BEGIN = 7,
        EFFECT_FIRE_LOOP = 8,
        EFFECT_FIRE_SHOT = 9,
        EFFECT_FIRE_SHOT_LAST = 10,
        EFFECT_FIRE_CHAMBER = 11,
        EFFECT_FIRE_END = 12,
        EFFECT_ZOOM_IN = 13,
        EFFECT_ZOOM_OUT = 14,
        EFFECT_RELOAD_CLIPOUT = 15,
        EFFECT_RELOAD_CLIPIN = 16,
        EFFECT_RELOAD_RECHAMBER = 17,
        EFFECT_UNSTOW = 18,
        NUM_EFFECT_TYPES = 19,
    };
    // pdbx: 0xAE0D, 264 bytes
    struct Sniper2_RangedWeapon_ClientData {
        Sniper2_RangedWeapon_ClientData(const Asura_Blueprint *pxBlueprint);
        unsigned int GetHashID() const;
        unsigned int GetMuzzleMarker() const;
        unsigned int GetScopeGlintMarker() const;
        /* 0x0000 */ unsigned int m_uBulletBySoundHash;
        /* 0x0004 */ float m_fBulletByRadius;
        /* 0x0008 */ unsigned int m_auSoundEventHash[19];
        /* 0x0054 */ unsigned int m_auSoundEventHashDirect[19];
        /* 0x00A0 */ unsigned int m_uMuzzleMarkerHash;
        /* 0x00A4 */ unsigned int m_uMuzzleFlashPFXHash;
        /* 0x00A8 */ unsigned int m_uScopeGlintMarkerHash;
        /* 0x00AC */ unsigned int m_uScopeGlintPFXHash;
        /* 0x00B0 */ unsigned int m_auAnimHash[19];
        /* 0x00FC */ unsigned int m_uCameraShakeHash;
        /* 0x0100 */ unsigned int m_uCameraShakeOnlyHash;
        /* 0x0104 */ unsigned int m_uBlueprintHash;
    };
    Sniper2_RangedWeapon_ClientEffectsHandler(Sniper2_InventoryWeapon_RangedWeapon &, const unsigned int, Asura_AnimationAttachment *);
    virtual ~Sniper2_RangedWeapon_ClientEffectsHandler();
    void PlaySound(const EffectType, float);
    void StopSound(const EffectType);
    void UpdateSound(const EffectType);
    bool IsSoundPlaying(const EffectType) const;
    unsigned int GetActorAnimForEffectType(const EffectType, float *, float *, bool *, unsigned int *) const;
    void PlayActorAnim(const EffectType, float);
    void StopActorAnim(const bool);
    bool IsActorAnimPlaying(const EffectType) const;
    // match: 0x0174F6A0
    EffectType GetEffectForLastActorAnim() const { return m_eEffectForLastActorAnim; }
    unsigned int GetActorAnimFlagsForLastFrame() const;
    bool IsLocalPlayer();
    // match: 0x016C8180
    void SetWeaponAnimAttachment(Asura_AnimationAttachment *pxWeaponAnimAttachment) { m_pxWeaponAnimAttachment = pxWeaponAnimAttachment; }
    void PlayWeaponAnim(const EffectType);
    void StopWeaponAnim(bool);
    void RemoveWeaponAnims();
    bool IsWeaponAnimPlaying(const EffectType) const;
    unsigned int GetWeaponAnimFlagsForLastFrame() const;
    float GetWeaponAnimDuration(const EffectType) const;
    void PlayEffect(const EffectType);
    void StopEffect(const bool);
    void UpdateEffect(const EffectType);
    bool IsEffectPlaying(const EffectType) const;
    void DoRecoilCameraShake(unsigned int);
    void StopCameraShake();
    void DoMuzzleFlash(unsigned int);
    void DoScopeGlint();
    void ClearActiveWeaponData();
    bool GetMuzzleLocation(Asura_Vector_3 *, Asura_Matrix_3x3 *);
    static void ResetStorage();
    static void AddConsoleCmdsAndVars();
    /* 0x0004 */ Sniper2_RangedWeapon_ClientData *m_pxClientData;
    void DoWeaponRecoilGrunt(float);
    static float GetGlintConeOuterRadius();
protected:
    /* 0x0008 */ unsigned int m_uOwnerGuid;
    /* 0x000C */ Sniper2_InventoryWeapon_RangedWeapon &m_xParentWeapon;
    /* 0x0010 */ Asura_AnimationAttachment *m_pxWeaponAnimAttachment;
private:
    unsigned int GetWeaponAnimForEffectType(const EffectType) const;
    void PlayPFXOnMarker(unsigned int, unsigned int, float, float);
    /* 0x0014 */ int m_aiSoundHandles[19];
    /* 0x0060 */ unsigned int m_uActorAnimControllerHash;
    /* 0x0064 */ unsigned int m_uActorDeltaAnimControllerHash;
    /* 0x0068 */ unsigned int m_uWeaponAnimControllerHash;
    /* 0x006C */ unsigned int m_uCurrentActorAnimHash;
    /* 0x0070 */ unsigned int m_uCurrentWeaponAnimHash;
    /* 0x0074 */ int m_iShakeHandle;
    /* 0x0078 */ EffectType m_eEffectForLastActorAnim;
    static float s_fGlintConeInnerRadius;
    static float s_fGlintConeOuterRadius;
    static float s_fGlintInnerMinBrightness;
    static float s_fGlintOuterMinBrightness;
    static float s_fGlintAboutFireBrightness;
    static Asura_HashTable<Sniper2_RangedWeapon_ClientData> s_xClientDataTree;
public:
    // match: 0x016D5A80
    const Sniper2_RangedWeapon_ClientData *GetClientData() const { return m_pxClientData; }
};
class Sniper2_BulletTrail_Data {
public:
    unsigned int m_uPoints;
    unsigned int m_uRicochet;
    Asura_Vector_3 m_xDirection;
    Asura_Vector_3 m_axPos[20];
    unsigned int m_uPFXHash;
    unsigned int m_uRicochetPFXHash;
};



















































// match: 0x016E1950
inline unsigned int Sniper2_RangedWeapon_ClientEffectsHandler::Sniper2_RangedWeapon_ClientData::GetHashID() const { return m_uBlueprintHash; }

// match: 0x016DF520
inline unsigned int Sniper2_RangedWeapon_ClientEffectsHandler::Sniper2_RangedWeapon_ClientData::GetScopeGlintMarker() const { return m_uScopeGlintMarkerHash; }

// pdbx: 0x24C9F, 1 bytes
class Sniper2_BulletTrail_Manager {
public:
    static void Initialise();
    static void Shutdown();
    static void AddNewTrail(const Asura_Vector_3 &xDirection, const Asura_Vector_3 *pxPositions, unsigned int uNumPositions, unsigned int uPFXHash, unsigned int uRicochet, unsigned int uRicochetPFXHash);
    static unsigned int ConvertNodesToPositions(const Sniper2_BulletPathNode *pxNodes, unsigned int uNumNodes, Asura_Vector_3 *pxOutPositions);
    static void Update();
    static void CleanUnusedPFX(bool bForce);
    static unsigned int GetNewSplineIndex();
private:
    Sniper2_BulletTrail_Manager();
    static Asura_Spline<Asura_Vector_3> *s_axBulletTracerSplines[100];
    static unsigned int s_auBulletPFXID[100];
    static float s_afPFXAge[100];
};
// vtable: 0x01A03D34
// pdbx: 0x24789, 48 bytes
class Sniper2_Ephemeron_Emitter {
public:
    Sniper2_Ephemeron_Emitter(unsigned int uOwnerGuid, unsigned int uModelHash, unsigned int uMaxItems, bool bSphereStack);
    virtual ~Sniper2_Ephemeron_Emitter();
    void Render();
    void Launch(const Asura_Vector_3 &xPos, const Asura_Matrix_3x3 &xOri, const Asura_Vector_3 &xVel);
    // match: 0x016C81D0
    void SetMaxTime(float fMaxTime) { m_fMaxTime = fMaxTime; }
    void SetMaxImpactsForSound(unsigned int uMaxImpacts);
    // match: 0x016C8220
    void SetSoundEventHash(unsigned int uSoundHash) { m_uSoundEventHash = uSoundHash; }
    void SetFOVScaledVisibleDistanceFromCam(float fDist);
    // match: 0x016CD210
    bool NeedsRender() const { return m_bNeedsRender; }
private:
    void PlayImpactSound(const Asura_Vector_3 &xPosition, float fVol);
    // pdbx: 0x2478A, 12 bytes
    struct Item {
        /* 0x0000 */ Asura_Physics_Object *m_pxDynamicObject;
        /* 0x0004 */ float m_fTimer;
        /* 0x0008 */ unsigned int m_uNumImpacts;
    };
    /* 0x0004 */ Sniper2_Ephemeron_Emitter::Item *m_pxItems;
    /* 0x0008 */ Asura_Animation **m_ppxAnimations;
    /* 0x000C */ unsigned int m_uNextIndex;
    /* 0x0010 */ unsigned int m_uOwnerGuid;
    /* 0x0014 */ bool m_bSphereStack;
    /* 0x0015 */ bool m_bNeedsRender;
    /* 0x0018 */ unsigned int m_uMaxNumItems;
    /* 0x001C */ unsigned int m_uMaxImpactsForSound;
    /* 0x0020 */ unsigned int m_uSoundEventHash;
    /* 0x0024 */ float m_fMaxTime;
    /* 0x0028 */ float m_fFOVScaledVisibleDistanceFromCam;
    /* 0x002C */ float m_fYOffset;
};

// match: 0x01458710
inline float Sniper2_RangedWeapon_ClientEffectsHandler::GetGlintConeOuterRadius() { return s_fGlintConeOuterRadius; }
