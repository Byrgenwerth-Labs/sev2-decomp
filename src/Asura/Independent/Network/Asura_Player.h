#pragma once

#include "Entity/Asura_Entity.h"
template <typename T> class Asura_Hashed_List;
// vtable: 0x01986630
// vtable: 0x019866A0
// pdbx: 0xB225, 32 bytes
class Asura_Entity_Player : virtual public Asura_Entity {
public:
    Asura_Entity_Player(unsigned short usClassification, unsigned int uForcedGUID, bool bShouldSendPlayerConnectedMsg);
    virtual ~Asura_Entity_Player();
    virtual void Render() = 0; // vtable +0x00
    void SendPlayerConnectedMsg();
    virtual void SetCamera() = 0; // vtable +0x04
protected:
    virtual void MakeCommandMessageForServer() = 0; // vtable +0x08
public:
    // match: 0x00D821D0
    static Asura_Entity_Player *FindEntity(unsigned int uGuid) { return s_xList.FindEntity(uGuid, true); }
    // match: 0x00D43F40
    static const Asura_Hashed_List<Asura_Entity_Player> *GetList() { return &s_xList; }
private:
    static Asura_Hashed_List<Asura_Entity_Player> s_xList;
};
// guess: Asura_MsgData_PlayerConnected: read by 62 modules; narrowest common header (70 readers)
// pdbx: 0xB2C7, 4 bytes
class Asura_MsgData_PlayerConnected {
public:
    /* 0x0000 */ unsigned int PlayerGuid;
};
