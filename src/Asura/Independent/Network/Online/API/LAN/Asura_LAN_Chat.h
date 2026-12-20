#pragma once

#include "Network/Online/Asura_Chat.h"

class Asura_NetPlayerID;

// pdbx: 0x1D32A, 4 bytes, vtable 0x01991350
class Asura_LAN_Chat_System : public Asura_Chat_System {
public:
    // match: 0x010C3D40
    static unsigned int GetStaticClassHash() { return 0xA842B699u; }
    // match: 0x010C3E80
    virtual unsigned int GetClassHash() const { return GetStaticClassHash(); }
    // match: 0x010C3E20
    Asura_LAN_Chat_System() {}
    // match: 0x010C3F40
    virtual ~Asura_LAN_Chat_System() {}
protected:
    virtual void API_Initialise();
    virtual void API_Shutdown();
    virtual void API_Update();
    virtual void API_AddPlayer(const Asura_NetPlayerID &xPlayerID);
    virtual void API_RemovePlayer(const Asura_NetPlayerID &xPlayerID);
    virtual bool API_IsPlayerTalking(const Asura_NetPlayerID &xPlayerID);
    virtual bool API_IsMicrophoneAttached();
};
