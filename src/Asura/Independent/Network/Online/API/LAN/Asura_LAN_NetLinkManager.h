#pragma once

#include "Network/Asura_NetLinkManager.h"

// pdbx: 0x18221, 4 bytes, vtable 0x01991AC8
class Asura_LAN_NetLinkManager : public Asura_NetLinkManager {
public:
    enum ASURA_PC_NETLINK_PHASE {
        ASURA_PC_NETLINK_PHASE_IDLE = 0,
        ASURA_PC_NETLINK_PHASE_STARTING = 1,
    };
    // match: 0x010CA320
    static unsigned int GetStaticClassHash() { return 0xA842B699u; }
    // match: 0x010CA460
    virtual unsigned int GetClassHash() const { return GetStaticClassHash(); }
    // match: 0x010CA400
    Asura_LAN_NetLinkManager() {}
    // match: 0x010CA520
    virtual ~Asura_LAN_NetLinkManager() {}
protected:
    virtual void API_UpdateConnecting();
    virtual void API_UpdateDisconnecting();
    virtual void API_UpdateConnected();
    virtual ASURA_NETLINK_ERROR API_InitiateConnection();
    virtual void API_InitiateDisconnection();
    virtual bool API_ShouldShowPrompt();
    bool Platform_UpdateConnecting();
    bool Platform_UpdateDisconnecting();
    void Platform_UpdateConnected();
    bool Platform_InitiateConnection();
    void Platform_InitiateDisconnection();
    static Asura_LAN_NetLinkManager::ASURA_PC_NETLINK_PHASE s_eNetlinkPhase;
};
