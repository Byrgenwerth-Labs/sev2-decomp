#pragma once

#include "Network/Online/Asura_FriendsList.h"

class Asura_Lobby_Player;

// pdbx: 0x1D301, 4 bytes, vtable 0x01991390
class Asura_LAN_FriendsList : public Asura_FriendsList {
public:
    // match: 0x010C4550
    static unsigned int GetStaticClassHash() { return 0xA842B699u; }
    // match: 0x010C4690
    virtual unsigned int GetClassHash() const { return GetStaticClassHash(); }
    // match: 0x010C4630
    Asura_LAN_FriendsList() {}
    // match: 0x010C4750
    virtual ~Asura_LAN_FriendsList() {}
protected:
    virtual void API_Initialise();
    virtual void API_Shutdown();
    virtual void API_Refresh();
    virtual bool API_ShowFriendsGUI();
    virtual bool API_IsPlayerAFriend(const Asura_Lobby_Player &xPlayer);
    virtual bool API_IsPlayerBlocked(const Asura_Lobby_Player &xPlayer);
};
