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
    unsigned int GetTypeHash() const;
    void SetTypeHash(unsigned int);
    unsigned int GetImpactDamageTypeHash() const;
    void SetImpactDamageTypeHash(unsigned int uType);
    unsigned int GetCollisionTypeHash() const;
    void SetCollisionTypeHash(unsigned int uType);
    unsigned int GetRicochetCollisionTypeHash() const;
    void SetRicochetCollisionTypeHash(unsigned int uType);
    unsigned int GetExitCollisionTypeHash() const;
    void SetExitCollisionTypeHash(unsigned int uType);
    unsigned int GetTrailPFXHash() const;
    void SetTrailPFXHash(unsigned int uHash);
    unsigned int GetTrailRicochetPFXHash() const;
    void SetTrailRicochetPFXHash(unsigned int uHash);
    unsigned int GetWhizzBySoundHash() const;
    void SetWhizzBySoundHash(unsigned int uHash);
    unsigned int GetMuzzleFlashHash() const;
    void SetMuzzleFlashHash(unsigned int uHash);
    unsigned int GetShellCasingHash() const;
    void SetShellCasingHash(unsigned int uHash);
    unsigned int GetAmmoQuantity() const;
    void SetAmmoQuantity(unsigned int uAmmo);
    void AddAmmoQuantity(unsigned int uAmmo);
    void ReduceAmmoQuantity(unsigned int uAmmo);
    unsigned int GetMaxQuantity() const;
    void SetMaxQuantity(unsigned int uAmmo);
    bool GetUnlimited() const;
    void SetUnlimited(bool bUnlimited);
    float GetWindDrift() const;
    void SetWindDrift(float fDrift);
    float GetBulletGravity() const;
    void SetBulletGravity(float fGravity);
    float GetDamageModifier() const;
    void SetDamageModifier(float fDamage);
    float GetDamageRadius() const;
    void SetDamageRadius(float fRadius);
    float GetWhizzByModifier() const;
    void SetWhizzByModifier(float fRadius);
    float GetMaxSpreadModifier() const;
    void SetMaxSpreadModifier(float fSpread);
    float GetMinSpreadModifier() const;
    void SetMinSpreadModifier(float fSpread);
    float GetSpreadHeatUpModifier() const;
    void SetSpreadHeatUpModifier(float fHeatUp);
    float GetRecoilModifier() const;
    void SetRecoilModifier(float fRecoil);
    float GetPenetrationModifier() const;
    void SetPenetrationModifier(float fPenetration);
    float GetSurfaceTypeRicochetModifier() const;
    void SetSurfaceTypeRicochetModifier(float fMod);
    float GetImpulseStrength() const;
    void SetImpulseStrength(float fImpulse);
    void Reset();
    void OverrideEffects(Sniper2_RangedWeapon_ClientEffectsHandler *pxClientEffectsHandler);
private:
    bool InitFromBlueprint();
    static const unsigned int uCURRENT_CHUNK_VERSION;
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
