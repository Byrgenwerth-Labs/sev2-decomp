#pragma once

#include "Network/Asura_ReliableSocket_TCP.h"
#include "steam/steamclientpublic.h"

// vtable: 0x019C1838
class Asura_ReliableSocket_Client_Steamworks_TCP : public Asura_ReliableSocket_Client_TCP {
public:
    Asura_ReliableSocket_Client_Steamworks_TCP();
    virtual void Update();
private:
    static void DisconnectCallbackOverride(Asura_ReliableConnectionID xConnectionID, ASURA_TCP_DISCONNECT_REASON eReason, void *pUserData);
    static void MessageCallbackOverride(Asura_ReliableConnectionID xConnectionID, unsigned short usMsgID, unsigned short usMsgBodySize, const char *pcMsgBody, void *pUserData);
    bool m_bRegisteredWithServer;
};

// vtable: 0x019C1A04
class Asura_ReliableSocket_Listener_Steamworks_TCP : public Asura_ReliableSocket_Listener_TCP {
public:
    Asura_ReliableSocket_Listener_Steamworks_TCP();
    void EnableAuthentication();
private:
    static void MessageCallbackOverride(Asura_ReliableConnectionID xConnectionID, unsigned short usMsgID, unsigned short usMsgBodySize, const char *pcMsgBody, void *pUserData);
    static void DisconnectCallbackOverride(Asura_ReliableConnectionID xConnectionID, ASURA_TCP_DISCONNECT_REASON eReason, void *pUserData);
    static void InitialDataCallbackOverride(Asura_ReliableConnectionID xConnectionID, void *pUserData);
    static void SteamAuthCallback_Accept(const CSteamID xSteamID, void *pUserData);
    static void SteamAuthCallback_Reject(const CSteamID xSteamID, const unsigned int uReason, void *pUserData);
    bool m_bAuthenticate;
};
