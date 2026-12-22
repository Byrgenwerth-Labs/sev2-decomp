#pragma once

#include "Collections/Asura_Collection_HashTable.h"

class Asura_Chunk_Memory_Stream;
class Asura_Chunk_Stream;
class Sniper2_Inventory_System;
class Sniper2_RangedWeapon_ClientEffectsHandler;

// pdbx: 0x107AE, 108 bytes
class Sniper2_AmmoType {
public:
    Sniper2_AmmoType();
    Sniper2_AmmoType(unsigned int uTypeHash);
    static Sniper2_AmmoType *CreateAmmoFromBlueprint(unsigned int uHash);
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    void ReadFromClientCreateStream(Asura_Chunk_Memory_Stream &xStream);
    void WriteToClientCreateStream(Asura_Chunk_Memory_Stream &xStream) const;
    bool IsDestroyed() const;
    bool IsFull() const;
    // match: 0x0154FE70
    unsigned int GetTypeHash() const { return m_uTypeHash; }
    void SetTypeHash(unsigned int);
    unsigned int GetImpactDamageTypeHash() const;
    // match: 0x0169F0B0
    void SetImpactDamageTypeHash(unsigned int uType) { m_uImpactTypeHash = uType; }
    unsigned int GetCollisionTypeHash() const;
    // match: 0x0169F100
    void SetCollisionTypeHash(unsigned int uType) { m_uCollisionTypeHash = uType; }
    unsigned int GetRicochetCollisionTypeHash() const;
    // match: 0x0169F150
    void SetRicochetCollisionTypeHash(unsigned int uType) { m_uRicochetCollisionTypeHash = uType; }
    unsigned int GetExitCollisionTypeHash() const;
    // match: 0x0169F1A0
    void SetExitCollisionTypeHash(unsigned int uType) { m_uExitCollisionTypeHash = uType; }
    unsigned int GetTrailPFXHash() const;
    // match: 0x0169F1F0
    void SetTrailPFXHash(unsigned int uHash) { m_uTrailPFXHash = uHash; }
    unsigned int GetTrailRicochetPFXHash() const;
    // match: 0x0169F240
    void SetTrailRicochetPFXHash(unsigned int uHash) { m_uTrailRicochetPFXHash = uHash; }
    // match: 0x0169F830
    unsigned int GetWhizzBySoundHash() const { return m_uWhizzBySoundHashModifier; }
    // match: 0x0169F290
    void SetWhizzBySoundHash(unsigned int uHash) { m_uWhizzBySoundHashModifier = uHash; }
    // match: 0x0169F870
    unsigned int GetMuzzleFlashHash() const { return m_uMuzzleFlashPFX; }
    // match: 0x0169F2E0
    void SetMuzzleFlashHash(unsigned int uHash) { m_uMuzzleFlashPFX = uHash; }
    unsigned int GetShellCasingHash() const;
    // match: 0x0169F330
    void SetShellCasingHash(unsigned int uHash) { m_uShellCasingHash = uHash; }
    unsigned int GetAmmoQuantity() const;
    void SetAmmoQuantity(unsigned int uAmmo);
    void AddAmmoQuantity(unsigned int uAmmo);
    void ReduceAmmoQuantity(unsigned int uAmmo);
    // match: 0x0169EAB0
    unsigned int GetMaxQuantity() const { return m_uMaxQuantity; }
    // match: 0x0169F380
    void SetMaxQuantity(unsigned int uAmmo) { m_uMaxQuantity = uAmmo; }
    bool GetUnlimited() const { return m_bUnlimited; }
    // match: 0x0169EB60
    void SetUnlimited(bool bUnlimited) { m_bUnlimited = bUnlimited; }
    float GetWindDrift() const;
    // match: 0x0169F3D0
    void SetWindDrift(float fDrift) { m_fBulletWindDrift = fDrift; }
    float GetBulletGravity() const;
    // match: 0x0169F420
    void SetBulletGravity(float fGravity) { m_fBulletGravity = fGravity; }
    float GetDamageModifier() const;
    // match: 0x0169F470
    void SetDamageModifier(float fDamage) { m_fDamageModifier = fDamage; }
    float GetDamageRadius() const;
    // match: 0x0169F4C0
    void SetDamageRadius(float fRadius) { m_fDamageRadius = fRadius; }
    float GetWhizzByModifier() const;
    // match: 0x0169F510
    void SetWhizzByModifier(float fRadius) { m_fWhizzByRadiusModifier = fRadius; }
    float GetMaxSpreadModifier() const;
    // match: 0x0169F560
    void SetMaxSpreadModifier(float fSpread) { m_fMaxSpreadModifier = fSpread; }
    float GetMinSpreadModifier() const;
    // match: 0x0169F5B0
    void SetMinSpreadModifier(float fSpread) { m_fMinSpreadModifier = fSpread; }
    float GetSpreadHeatUpModifier() const;
    // match: 0x0169F600
    void SetSpreadHeatUpModifier(float fHeatUp) { m_fSpreadHeatUpModifier = fHeatUp; }
    float GetRecoilModifier() const;
    // match: 0x0169F650
    void SetRecoilModifier(float fRecoil) { m_fRecoilModifier = fRecoil; }
    float GetPenetrationModifier() const;
    // match: 0x0169F6A0
    void SetPenetrationModifier(float fPenetration) { m_fPenetrationModifier = fPenetration; }
    float GetSurfaceTypeRicochetModifier() const;
    // match: 0x0169F6F0
    void SetSurfaceTypeRicochetModifier(float fMod) { m_fSurfaceTypeRicochetModifier = fMod; }
    float GetImpulseStrength() const;
    // match: 0x0169F740
    void SetImpulseStrength(float fImpulse) { m_fImpulseStrength = fImpulse; }
    void Reset();
    void OverrideEffects(Sniper2_RangedWeapon_ClientEffectsHandler *pxClientEffectsHandler);
private:
    bool InitFromBlueprint();
    static const unsigned int uCURRENT_CHUNK_VERSION = 14;
    static const unsigned int uMIN_SUPPORTED_CHUNK_VERSION;
    /* 0x0000 */ unsigned int m_uTypeHash;
    /* 0x0004 */ unsigned int m_uImpactTypeHash;
    /* 0x0008 */ unsigned int m_uCollisionTypeHash;
    /* 0x000C */ unsigned int m_uRicochetCollisionTypeHash;
    /* 0x0010 */ unsigned int m_uExitCollisionTypeHash;
    /* 0x0014 */ unsigned int m_uTrailPFXHash;
    /* 0x0018 */ unsigned int m_uTrailRicochetPFXHash;
    /* 0x001C */ unsigned int m_uWhizzBySoundHashModifier;
    /* 0x0020 */ unsigned int m_uMuzzleFlashPFX;
    /* 0x0024 */ unsigned int m_uShellCasingHash;
    /* 0x0028 */ unsigned int m_uBulletSkinHash;
    /* 0x002C */ unsigned int m_uBulletSkinActorImpactHash;
    /* 0x0030 */ unsigned int m_uQuantity;
    /* 0x0034 */ unsigned int m_uMaxQuantity;
    /* 0x0038 */ bool m_bUnlimited;
    /* 0x003C */ float m_fBulletWindDrift;
    /* 0x0040 */ float m_fBulletGravity;
    /* 0x0044 */ float m_fDamageModifier;
    /* 0x0048 */ float m_fDamageRadius;
    /* 0x004C */ float m_fWhizzByRadiusModifier;
    /* 0x0050 */ float m_fMaxSpreadModifier;
    /* 0x0054 */ float m_fMinSpreadModifier;
    /* 0x0058 */ float m_fSpreadHeatUpModifier;
    /* 0x005C */ float m_fRecoilModifier;
    /* 0x0060 */ float m_fPenetrationModifier;
    /* 0x0064 */ float m_fSurfaceTypeRicochetModifier;
    /* 0x0068 */ float m_fImpulseStrength;
};
// pdbx: 0x10986, 20 bytes
class Sniper2_AmmoStore {
public:
    enum {
        CHUNK_VERSION = 0,
    };
    Sniper2_AmmoStore(Sniper2_Inventory_System &xSystem);
    ~Sniper2_AmmoStore();
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    void ReadFromClientCreateStream(Asura_Chunk_Memory_Stream &xStream);
    void WriteToClientCreateStream(Asura_Chunk_Memory_Stream &xStream) const;
    void ClearAllAmmoTypes();
    bool AddAmmoQuantity(unsigned int uQuantity, unsigned int uTypeHash);
    void AddUnlimitedAmmo(unsigned int uTypeHash);
    Sniper2_AmmoType *GetAmmoType(unsigned int uType);
    const Sniper2_AmmoType *FindAmmoType(unsigned int uType) const;
    typedef Asura_Collection_HashTable<unsigned int,Sniper2_AmmoType *,Asura_Default_Hash<unsigned int> > AmmoTree;
    Asura_Collection_HashTable<unsigned int,Sniper2_AmmoType *,Asura_Default_Hash<unsigned int> > *GetTree();
private:
    /* 0x0000 */ Asura_Collection_HashTable<unsigned int,Sniper2_AmmoType *,Asura_Default_Hash<unsigned int> > m_xAmmoTree;
};

// guess: Sniper2_Message_Near_Miss_Message: read by 3 modules; narrowest common header (12 readers)
// pdbx: 0x13091, 28 bytes
struct Sniper2_Message_Near_Miss_Message {
    /* 0x0000 */ unsigned int m_uSoundEventHash;
    /* 0x0004 */ bool m_bUsePosition;
    /* 0x0008 */ Asura_Vector_3 m_xPosition;
    /* 0x0014 */ float m_fVolume;
    /* 0x0018 */ unsigned int m_uShooter;
    static const unsigned int uCURRENTVERSION;
};

// guess: Sniper2_Msg_RemoteLocalBulletCam: read by 2 modules; narrowest common header (12 readers)
// pdbx: 0x24A48, 4 bytes
class Sniper2_Msg_RemoteLocalBulletCam {
public:
    /* 0x0000 */ float m_fDuration;
};
