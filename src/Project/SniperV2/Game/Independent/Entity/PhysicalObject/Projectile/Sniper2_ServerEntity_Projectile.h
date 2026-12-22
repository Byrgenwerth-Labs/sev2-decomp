#pragma once

#include "Core/Asura_HashedList.h"
#include "Entity/PhysicalObject/Sniper2_ServerEntity_PhysicalObject.h"
class Asura_Matrix_3x3;
class Asura_Vector_3;
class Sniper2_EntityDamage_ApplyToEntity;
// vtable: 0x019E7010
// vtable: 0x019E70A8
// vtable: 0x019E7140
class Sniper2_ServerEntity_Projectile : public Sniper2_ServerEntity_PhysicalObject {
public:

































    virtual void Update();
    virtual void Launch(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation, const Asura_Vector_3 &xVelocity, const unsigned int uGuidToIgnore, float fDamageMultiplier, float fTimer); // vtable +0x58
    // match: 0x015C3010
    bool IsLaunched() const { return m_bIsLaunched; }
    // match: 0x015C3050
    float GetDamageMultiplier() const { return m_fDamageMultiplier; }
    // match: 0x0157E7D0
    static Sniper2_ServerEntity_Projectile *FindEntity(const unsigned int uGuid) { return s_xList.FindEntity(uGuid, true); }
    static const Asura_Hashed_List<Sniper2_ServerEntity_Projectile> *GetList();
protected:
    /* 0x007C */ float m_fDamageMultiplier;
    /* 0x0080 */ bool m_bIsLaunched;
    /* 0x0084 */ unsigned int m_uLastHitGuid;
    /* 0x0088 */ float m_fTimeSinceLastHit;
    /* 0x008C */ float m_fTimer;
    Sniper2_ServerEntity_Projectile(unsigned short usClassification, const unsigned int uGuid, const unsigned int uOwnerGuid);
private:
    Sniper2_ServerEntity_Projectile();
    Sniper2_ServerEntity_Projectile(const Sniper2_ServerEntity_Projectile &);
protected:
    virtual ~Sniper2_ServerEntity_Projectile();

    // match: 0x015C3CA0
    virtual void OnApplyDamage(const Sniper2_EntityDamage_ApplyToEntity &xDamage) { PARENT::OnApplyDamage(xDamage); }
    // match: 0x015C3D00
    virtual void OnLaunch() {} // vtable +0x5C
    unsigned int GetLastHitGuid();
    float GetTimeSinceLastHit();
    // match: 0x015C6FB0
    float GetTimer() const { return m_fTimer; }
    // match: 0x015C6FF0
    void SetTimer(float fTimer) { m_fTimer = fTimer; }
    virtual void MakeClientUpdateMessage();
public:
    typedef Sniper2_ServerEntity_PhysicalObject PARENT;
private:
    static Asura_Hashed_List<Sniper2_ServerEntity_Projectile> s_xList;
    Sniper2_ServerEntity_Projectile &operator=(const Sniper2_ServerEntity_Projectile &);
};
