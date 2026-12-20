#pragma once

#include "Entity/ActorController/Asura_ServerEntity_ActorController.h"

class Asura_NetMsg;
class Sniper2_ClientEntity_PlayerInfo;
class Sniper2_ServerEntity_PlayerInfo;

// pdbx: 0x24D77, 8 bytes
class Sniper2_Message_PlayerInfo_ClientUpdate : public Asura_Msg_ActorController_ClientUpdate {
public:
    typedef Asura_Msg_ActorController_ClientUpdate PARENT;
    bool GetAllowToRespawn() const;
    void SetAllowToRespawn(bool bAllowToRespawn);
    bool GetPlayerPaused() const;
    void SetPlayerPaused(bool bPlayerPaused);
    void SetHasCheckpoint(bool bHasCheckpoint);
    bool GetHasCheckpoint() const;
    static bool RegisterFields(unsigned short usMsgID, unsigned short usEntityClassification);
    static void RegisterFields(Asura_NetMsg *pxNetMsg);
    static unsigned char GetNumFields();
protected:
    union {
        struct {
            /* 0x0004:0 */ unsigned int m_bAllowToRespawn : 1;
            /* 0x0004:1 */ unsigned int m_bPlayerPaused : 1;
            /* 0x0004:2 */ unsigned int m_bHasCheckpoint : 1;
            /* 0x0004:3 */ unsigned int _UNUSED : 29;
        };
        /* 0x0004 */ unsigned int m_uPlayerInfoFlags;
    };
};

// guess: Sniper2_Message_PlayerInfo_ClientCreate: out-of-line functions in Sniper2_PlayerInfo_Messages.cpp (2)
// pdbx: 0x24D79, 80 bytes
class Sniper2_Message_PlayerInfo_ClientCreate : public Sniper2_Message_PlayerInfo_ClientUpdate {
public:
    void Fill(const Sniper2_ServerEntity_PlayerInfo *pxEntity);
    void Extract(Sniper2_ClientEntity_PlayerInfo *pxEntity) const;
protected:
    /* 0x0008 */ wchar_t m_awcPlayerName[32];
    /* 0x0048 */ unsigned int m_uMultiPlayerTeam;
    /* 0x004C */ unsigned int m_uPlayerSlot;
};
