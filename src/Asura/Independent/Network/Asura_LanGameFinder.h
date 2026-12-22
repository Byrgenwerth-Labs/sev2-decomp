#pragma once

#include "Network/Online/Asura_Lobby.h"

struct Asura_NetAddress;



























// pdbx: 0x1828A, 1 bytes
class Asura_LanGameFinder {
public:
    static bool SendEnumHostsBroadcast();
    static void ProcessEnumHostsRequest(Asura_NetAddress xAddress, unsigned short usPort, const char *pcData, unsigned int uDataLength);
    static void SendEnumHostsResponse(Asura_NetAddress xAddress, unsigned short usPort);
    static void ProcessEnumHostsResponse(Asura_NetAddress xAddress, unsigned short usPort, const char *pcData, int iDataSize);
    // match: 0x010C5F90
    static void SetRequestedServerSessionID(unsigned int uServerSessionID) { s_uServerSessionID = uServerSessionID; }
private:
    static unsigned int s_uServerSessionID;
};

// guess: Asura_Network_LANBroadcastServerReplyHeader: read by 1 modules; narrowest common header (3 readers)
// pdbx: 0x1D7B8, 152 bytes
class Asura_Network_LANBroadcastServerReplyHeader {
public:
    /* 0x0000 */ unsigned short m_usNBOSequenceNumber;
    /* 0x0002 */ unsigned short m_usNBOChecksum;
    /* 0x0004 */ unsigned short m_usNBOMagicID;
    /* 0x0006 */ unsigned short m_usNBOGameVersion;
    /* 0x0008 */ unsigned int m_uNBOApplicationGuid;
    /* 0x000C */ unsigned int m_uNBOServerSessionID;
    /* 0x0010 */ unsigned short m_usNBODataSize;
    /* 0x0012 */ wchar_t m_wszNBOSessionName[32];
    /* 0x0052 */ unsigned char m_ucNumPlayers;
    /* 0x0053 */ unsigned char m_ucMaxPlayers;
    /* 0x0054 */ unsigned char m_ucIsLobbySystemInitialised;
    /* 0x0056 */ unsigned short m_usNBOLobbyPort;
    /* 0x0058 */ unsigned short m_usNBOQosPort;
    /* 0x005C */ Asura_Lobby_Attributes m_xLobbyAttributes;
    /* 0x0090 */ char m_acRequestingAddress[6];
    /* 0x0096 */ unsigned short m_usRequestingPort;
};

// guess: Asura_Network_LANBroadcastServerRequest: read by 1 modules; narrowest common header (3 readers)
// pdbx: 0x1D7B1, 20 bytes
class Asura_Network_LANBroadcastServerRequest {
public:
    /* 0x0000 */ unsigned short m_usNBOSequenceNumber;
    /* 0x0002 */ unsigned short m_usNBOChecksum;
    /* 0x0004 */ unsigned short m_usNBOMagicID;
    /* 0x0006 */ unsigned short m_usNBOGameVersion;
    /* 0x0008 */ unsigned char m_ucIsLobbySystemInitialised;
    /* 0x0009 */ unsigned char m_acPadding[3];
    /* 0x000C */ unsigned int m_uNBOServerSessionID;
    /* 0x0010 */ unsigned int m_uNBOApplicationGuid;
};
