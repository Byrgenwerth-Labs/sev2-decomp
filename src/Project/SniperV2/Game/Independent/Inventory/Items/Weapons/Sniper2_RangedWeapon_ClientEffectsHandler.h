#pragma once

#include "Core/Asura_Maths.h"

template <typename T> class Asura_HashTable;
class Asura_AnimationAttachment;
class Asura_Blueprint;
class Asura_Matrix_3x3;
class Sniper2_Ephemeron_Emitter;
class Sniper2_InventoryWeapon_RangedWeapon;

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
    struct Sniper2_RangedWeapon_ClientData {
        Sniper2_RangedWeapon_ClientData(const Asura_Blueprint *);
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
    EffectType GetEffectForLastActorAnim() const;
    unsigned int GetActorAnimFlagsForLastFrame() const;
    bool IsLocalPlayer();
    void SetWeaponAnimAttachment(Asura_AnimationAttachment *);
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
    const Sniper2_RangedWeapon_ClientData *GetClientData() const;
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
