#pragma once

#include "Entity/PhysicalObject/Sniper2_ClientEntity_PhysicalObject.h"
template <typename T> class Asura_Hashed_List;
class Asura_Message;
class Sniper2_Message_ProjectileClientUpdate;
// vtable: 0x019E6748
// vtable: 0x019E6800
// vtable: 0x019E6870
class Sniper2_ClientEntity_Projectile : public Sniper2_ClientEntity_PhysicalObject {
public:
    virtual bool HandleMessage(const Asura_Message *pxMessage);
    static Sniper2_ClientEntity_Projectile *FindEntity(const unsigned int);
    static const Asura_Hashed_List<Sniper2_ClientEntity_Projectile> *GetList();
    // match: 0x01563A80
    unsigned int GetOwnerGuid() { return m_uOwnerGuid; }
    // match: 0x016FF1E0
    bool IsLaunched() const { return m_bIsLaunched; }
protected:
    /* 0x007C */ unsigned int m_uOwnerGuid;
    /* 0x0080 */ unsigned int m_uParentMarkerHashID;
    /* 0x0084 */ bool m_bIsLaunched;
    void ProcessClientUpdate(const Sniper2_Message_ProjectileClientUpdate *pxData, float fServerTime, const bool bProcessPosAndOri);
    Sniper2_ClientEntity_Projectile(unsigned short usClassification);
private:
    Sniper2_ClientEntity_Projectile(const Sniper2_ClientEntity_Projectile &);
protected:
    virtual ~Sniper2_ClientEntity_Projectile();
public:
    typedef Sniper2_ClientEntity_PhysicalObject PARENT;
private:
    static Asura_Hashed_List<Sniper2_ClientEntity_Projectile> s_xList;
    Sniper2_ClientEntity_Projectile &operator=(const Sniper2_ClientEntity_Projectile &);
};
