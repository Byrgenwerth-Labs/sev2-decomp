#pragma once

#include "Entity/PhysicalObject/Asura_ServerEntity_PhysicalObject.h"

class Asura_NetMsg;
class Asura_Quat;
class Asura_Vector_3;
class Sniper2_ServerEntity_Projectile;
class Sniper2_ServerProjectile_GenericProjectile;

// pdbx: 0x24CA1, 100 bytes
class Sniper2_Message_ProjectileClientUpdate : public Asura_Message_PhysicalObject_ClientUpdate {
public:
    // match: 0x015BD800
    unsigned int GetOwnerGuid() const { return m_uOwnerGuid; }
    // match: 0x015BE940
    float GetScale() const { return m_fScale; }
    // match: 0x015BD840
    bool IsLaunched() const { return m_bLaunched; }
    // match: 0x015BE980
    unsigned int GetBPType() const { return m_uBPType; }
    // match: 0x015BE9C0
    unsigned int GetMyBP() const { return m_uMyBP; }
    void SetOwnerGuid(unsigned int);
    void SetScale(float);
    void SetLaunched(bool);
    void FillProjectile(const Sniper2_ServerEntity_Projectile *pxData);
    static void RegisterFields(unsigned short usMsgID, unsigned short usEntityClassification);
    static void RegisterFields(Asura_NetMsg *pxNetMsg);
    static unsigned char GetNumFields();
    typedef Asura_Message_PhysicalObject_ClientUpdate PARENT;
protected:
    /* 0x0050 */ unsigned int m_uOwnerGuid;
    /* 0x0054 */ float m_fScale;
    /* 0x0058 */ bool m_bLaunched;
    /* 0x005C */ unsigned int m_uBPType;
    /* 0x0060 */ unsigned int m_uMyBP;
};

// pdbx: 0x24CA3, 104 bytes
class Sniper2_Message_GenericProjectileClientUpdate : public Sniper2_Message_ProjectileClientUpdate {
public:
    // match: 0x015BFB70
    unsigned int GetTargetGuid() const { return m_uTargetGuid; }
    void SetTargetGuid(unsigned int);
    void FillGenericProjectile(const Sniper2_ServerProjectile_GenericProjectile *pxData);
    static void RegisterFields(unsigned short usMsgID, unsigned short usEntityClassification);
    static void RegisterFields(Asura_NetMsg *pxNetMsg);
    static unsigned char GetNumFields();
    typedef Sniper2_Message_ProjectileClientUpdate PARENT;
protected:
    /* 0x0064 */ unsigned int m_uTargetGuid;
};

// pdbx: 0x1302F, 60 bytes
class Sniper2_Message_CreateGenericProjectile {
public:
    void SetPosition(const Asura_Vector_3 &xPos);
    const Asura_Vector_3 &GetPosition() const;
    void SetOrientation(const Asura_Quat &xOri);
    const Asura_Quat &GetOrientation() const;
    void SetDamageScale(const float fScale);
    float GetDamageScale() const;
    void SetProjectileHash(const unsigned int uHash);
    unsigned int GetProjectileHash() const;
    void SetLaunch(const bool bLaunch);
    bool GetLaunch() const;
    // match: 0x016D7380
    void SetActorVelocity(const Asura_Vector_3 &ActorVel) { m_xActorVel = ActorVel; }
    const Asura_Vector_3 &GetActorVelocity() const;
    // match: 0x016D73E0
    void SetTargetGuid(const unsigned int uGuid) { m_uTargetGuid = uGuid; }
    unsigned int GetTargetGuid() const;
    void SetExplodeImmediately(const bool bExplodeImmediately);
    bool GetExplodeImmediately() const;
protected:
    /* 0x0000 */ Asura_Vector_3 m_xPosition;
    /* 0x000C */ Asura_Vector_3 m_xActorVel;
    /* 0x0018 */ Asura_Quat m_xOrientation;
    /* 0x0028 */ float m_fDamageScale;
    /* 0x002C */ unsigned int m_uHash;
    /* 0x0030 */ bool m_bLaunch;
    /* 0x0034 */ unsigned int m_uTargetGuid;
    /* 0x0038 */ bool m_bExplodeImmediately;
};

// match: 0x015C3240
inline unsigned char Sniper2_Message_ProjectileClientUpdate::GetNumFields() { return Asura_Message_PhysicalObject_ClientUpdate::GetNumFields() + 5; }
// match: 0x015C36C0
inline unsigned char Sniper2_Message_GenericProjectileClientUpdate::GetNumFields() { return Sniper2_Message_ProjectileClientUpdate::GetNumFields() + 1; }
