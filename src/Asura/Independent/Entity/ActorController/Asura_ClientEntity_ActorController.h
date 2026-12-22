#pragma once

#include "Entity/Asura_Entity.h"
#include "Core/Asura_HashedList.h"
class Asura_Message;
// vtable: 0x019644C0
// vtable: 0x01964530
// pdbx: 0xFBEF, 48 bytes
class Asura_ClientEntity_ActorController : public Asura_Entity_Client {
public:
    typedef Asura_Entity_Client PARENT;
    virtual ~Asura_ClientEntity_ActorController();
    virtual bool HandleMessage(const Asura_Message *pxMessage);
    // match: 0x00F3C8B0
    virtual void ChangePuppetGuid(const unsigned int uGuid) { m_uPuppetGuid = uGuid; } // vtable +0x04
    unsigned int GetPuppetGuid() const;
    Asura_Entity_Client *GetPuppet() const;
    void SetLastUpdateTime(const float fTime);
    float GetLastUpdateTime() const;
    static Asura_ClientEntity_ActorController *FindEntity(const unsigned int uGuid);
    static Asura_Hashed_List<Asura_ClientEntity_ActorController> *GetList();
protected:
    Asura_ClientEntity_ActorController(unsigned short usClassification, unsigned int uGuid);
private:
    /* 0x000C */ unsigned int m_uPuppetGuid;
    /* 0x0010 */ float m_fLastUpdateTime;
    static Asura_Hashed_List<Asura_ClientEntity_ActorController> s_xList;
};
















// match: 0x00D2D9E0
inline unsigned int Asura_ClientEntity_ActorController::GetPuppetGuid() const { return m_uPuppetGuid; }

// match: 0x00F3E550
inline void Asura_ClientEntity_ActorController::SetLastUpdateTime(const float fTime) { m_fLastUpdateTime = fTime; }
inline float Asura_ClientEntity_ActorController::GetLastUpdateTime() const { return m_fLastUpdateTime; } // match: 0x00F3E5A0
// match: 0x00D2DA20
inline Asura_ClientEntity_ActorController *Asura_ClientEntity_ActorController::FindEntity(const unsigned int uGuid) { return s_xList.FindEntity(uGuid); }
