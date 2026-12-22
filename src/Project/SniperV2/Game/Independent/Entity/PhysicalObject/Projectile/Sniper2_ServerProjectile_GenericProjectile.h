#pragma once

#include "Entity/PhysicalObject/Projectile/Sniper2_ServerEntity_Projectile.h"

class Asura_Blueprint;
class Asura_Chunk_Stream;
template <typename T> class Asura_Hashed_List;
class Asura_Matrix_3x3;
class Asura_Message;
class Asura_Vector_3;
class Sniper2_EntityDamage_ApplyToEntity;
class Sniper2_GenericProjectileData;
class Sniper2_Message_CreateGenericProjectile;
// vtable: 0x019E73B0
// vtable: 0x019E7448
// vtable: 0x019E74E0
class Sniper2_ServerProjectile_GenericProjectile : public Sniper2_ServerEntity_Projectile {
public:
    static Sniper2_ServerProjectile_GenericProjectile *Create(const Asura_Message *pxMsg);
    static Sniper2_ServerProjectile_GenericProjectile *Create(const Sniper2_Message_CreateGenericProjectile *pxData, const unsigned int uFirerGuid);
    bool IsAvoidedByAI() const;
    bool IsForwardPredictedByAI() const;
    virtual void Launch(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation, const Asura_Vector_3 &xVelocity, const unsigned int uGuidToIgnore, float fDamageMultiplier, float fTimer);
    virtual void Update();
    virtual void OnApplyDamage(const Sniper2_EntityDamage_ApplyToEntity &xDamage);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;




























    // match: 0x015C8E00
    virtual bool CanBeSavedToChunk() const { return false; }
    void SetTargetGuid(unsigned int);
    // match: 0x015C34D0
    unsigned int GetTargetGuid() const { return m_uTargetGuid; }
    virtual void Explode(); // vtable +0x60
    // match: 0x015C7040
    bool IsDisarmed() const { return m_bIsDisarmed; }
    void SetDisarmed(bool bDisarmed);
    float GetSelfDamageScale();
    void SetBlueprintHashes(unsigned int uBPType, unsigned int uBP);

    // match: 0x0153B3E0
    const Sniper2_GenericProjectileData *GetProjectileData() const { return m_pxProjectileData; }
    // match: 0x0143D140
    static Sniper2_ServerProjectile_GenericProjectile *FindEntity(const unsigned int uGuid) { return s_xList.FindEntity(uGuid, true); }
    static const Asura_Hashed_List<Sniper2_ServerProjectile_GenericProjectile> *GetList();
protected:
    Sniper2_ServerProjectile_GenericProjectile(unsigned short usClassification, const unsigned int uGuid, const Sniper2_Message_CreateGenericProjectile *pxData, const unsigned int uFirerGuid);
private:
    Sniper2_ServerProjectile_GenericProjectile();
    Sniper2_ServerProjectile_GenericProjectile(const Sniper2_ServerProjectile_GenericProjectile &);
protected:
    virtual ~Sniper2_ServerProjectile_GenericProjectile();
    virtual void InitialiseFromBlueprint(const Asura_Blueprint &xBlueprint);
    void OnImpact(const Asura_Vector_3 &xImpactNormal);
    void OnObjImpact(unsigned int uImpacted, int iPhysicsHandle);
    virtual void MakeClientUpdateMessage();
    virtual unsigned int GetImpactDamageType() const; // vtable +0x64
    virtual unsigned int GetRadialDamageType() const; // vtable +0x68



    // match: 0x015C5290
    virtual bool ShouldHitEntity(const unsigned int uGuid) const { return true; } // vtable +0x6C
    /* 0x0090 */ const Sniper2_GenericProjectileData *m_pxProjectileData;
    /* 0x0094 */ unsigned int m_uTargetGuid;
    /* 0x0098 */ float m_fTargetSeekingAngle;
    /* 0x009C */ float m_fTargetTurningPerSecond;
    /* 0x00A0 */ float m_fTargetBlindDistanceSq;
    /* 0x00A4 */ float m_fSelfDamageScale;
    /* 0x00A8 */ bool m_bOrientToVelocity;
    /* 0x00A9 */ bool m_bReverseProjectile;
    /* 0x00AC */ unsigned int m_uPhysicsCounter;
    /* 0x00B0 */ bool m_bImpacted;
    /* 0x00B1 */ bool m_bIsDisarmed;
    /* 0x00B4 */ Asura_Vector_3 m_xLastCollisionNormal;
    /* 0x00C0 */ float m_fAge;
public:
    typedef Sniper2_ServerEntity_Projectile PARENT;
private:
    static Asura_Hashed_List<Sniper2_ServerProjectile_GenericProjectile> s_xList;
    Sniper2_ServerProjectile_GenericProjectile &operator=(const Sniper2_ServerProjectile_GenericProjectile &);
};
