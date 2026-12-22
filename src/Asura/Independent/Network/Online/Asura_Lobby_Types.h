#pragma once

#include "Network/Asura_NetworkUtilities.h"

// pdbx: 0x9B1F, 40 bytes
class Asura_Lobby_GameConnectData {
public:
    void Fill() { m_xPlayerID.FillWithLocalPlayer(); } // match: 0x0106E7D0
    void ChangeByteOrder();
    union {
        /* 0x0000 */ Asura_NetPlayerID m_xPlayerID;
        /* 0x0000 */ unsigned int m_auDummy[10];
    };
    bool operator==(const Asura_Lobby_GameConnectData &) const;
    bool operator!=(const Asura_Lobby_GameConnectData &) const;
};

// pdbx: 0x9B25, 48 bytes
class Asura_Lobby_MigrationConnectData : public Asura_Lobby_GameConnectData {
public:
    typedef Asura_Lobby_GameConnectData PARENT;
    // match: 0x010A6C40
    void Fill(bool bInGame) { PARENT::Fill(); m_bInGame = bInGame; }
    void ChangeByteOrder();
    /* 0x0028 */ bool m_bInGame;
};














































// match: 0x0103AB80
inline void Asura_Lobby_GameConnectData::ChangeByteOrder() { m_xPlayerID.ChangeByteOrder(); }
