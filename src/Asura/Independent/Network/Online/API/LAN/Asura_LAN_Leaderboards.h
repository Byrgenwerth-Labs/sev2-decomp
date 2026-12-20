#pragma once

#include "Network/Online/Asura_Leaderboards.h"

// pdbx: 0x1D2B9, 4 bytes, vtable 0x01991458
class Asura_LAN_Leaderboard_System : public Asura_Leaderboard_System {
public:
    // match: 0x010C50A0
    static unsigned int GetStaticClassHash() { return 0xA842B699u; }
    // match: 0x010C51E0
    virtual unsigned int GetClassHash() const { return GetStaticClassHash(); }
    // match: 0x010C5180
    Asura_LAN_Leaderboard_System() {}
    // match: 0x010C52A0
    virtual ~Asura_LAN_Leaderboard_System() {}
protected:
    virtual void API_Initialise();
    virtual void API_Shutdown();
    virtual Asura_Leaderboard *API_AllocateLeaderboard(unsigned int uLeaderboardIndex, bool bFriendsOnly);
    virtual void API_DoPlayerListAction(const unsigned int uIndex);
};

// pdbx: 0x1D2CD, 4 bytes, vtable 0x0199148C
class Asura_LAN_Leaderboard_PreGameReader : public Asura_Leaderboard_PreGameReader {
public:
    // match: 0x010C5730
    static unsigned int GetStaticClassHash() { return 0xA842B699u; }
    // match: 0x010C5870
    virtual unsigned int GetClassHash() const { return GetStaticClassHash(); }
    // match: 0x010C5810
    Asura_LAN_Leaderboard_PreGameReader() {}
    // match: 0x010C5930
    virtual ~Asura_LAN_Leaderboard_PreGameReader() {}
protected:
    virtual bool API_IsReady();
    virtual void API_FetchCurrentUser();
    virtual unsigned int API_GetUserUintStat(unsigned int uLeaderboard, unsigned int uColumn);
    virtual float API_GetUserFloatStat(unsigned int uLeaderboard, unsigned int uColumn);
};

// pdbx: 0x1D2DA, 56 bytes, vtable 0x01991430
class Asura_LAN_Leaderboard : public Asura_Leaderboard {
public:
    // match: 0x010C4C40
    Asura_LAN_Leaderboard(unsigned int uLeaderboardIndex, bool bFriendsOnly)
        : Asura_Leaderboard(uLeaderboardIndex, bFriendsOnly)
    {}
    // match: 0x010C4D20
    virtual ~Asura_LAN_Leaderboard() {}
protected:
    virtual void API_Initialise();
    virtual void API_Shutdown();
    virtual bool API_Update();
    virtual bool API_FetchData();
};
