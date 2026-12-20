#pragma once

#include "steam/SteamClientpublic.h"

enum EP2PSend {
    k_EP2PSendUnreliable = 0,
    k_EP2PSendUnreliableNoDelay = 1,
    k_EP2PSendReliable = 2,
    k_EP2PSendReliableWithBuffering = 3,
};

enum EP2PSessionError {
    k_EP2PSessionErrorNone = 0,
    k_EP2PSessionErrorNotRunningApp = 1,
    k_EP2PSessionErrorNoRightsToApp = 2,
    k_EP2PSessionErrorDestinationNotLoggedIn = 3,
    k_EP2PSessionErrorTimeout = 4,
    k_EP2PSessionErrorMax = 5,
};

enum ESNetSocketConnectionType {
    k_ESNetSocketConnectionTypeNotConnected = 0,
    k_ESNetSocketConnectionTypeUDP = 1,
    k_ESNetSocketConnectionTypeUDPRelay = 2,
};

struct P2PSessionState_t {
    unsigned char m_bConnectionActive;
    unsigned char m_bConnecting;
    unsigned char m_eP2PSessionError;
    unsigned char m_bUsingRelay;
    int m_nBytesQueuedForSend;
    int m_nPacketsQueuedForSend;
    unsigned int m_nRemoteIP;
    unsigned short m_nRemotePort;
};

struct P2PSessionRequest_t {
    enum { k_iCallback = 1202 };
    CSteamID m_steamIDRemote;
};

struct P2PSessionConnectFail_t {
    enum { k_iCallback = 1203 };
    CSteamID m_steamIDRemote;
    unsigned char m_eP2PSessionError;
};

class ISteamNetworking {
public:
    virtual bool SendP2PPacket(CSteamID, const void *, unsigned int, EP2PSend, int = 0) = 0;
    virtual bool IsP2PPacketAvailable(unsigned int *, int = 0) = 0;
    virtual bool ReadP2PPacket(void *, unsigned int, unsigned int *, CSteamID *, int = 0) = 0;
    virtual bool AcceptP2PSessionWithUser(CSteamID) = 0;
    virtual bool CloseP2PSessionWithUser(CSteamID) = 0;
    virtual bool CloseP2PChannelWithUser(CSteamID, int) = 0;
    virtual bool GetP2PSessionState(CSteamID, P2PSessionState_t *) = 0;
    virtual bool AllowP2PPacketRelay(bool) = 0;
    virtual unsigned int CreateListenSocket(int, unsigned int, unsigned short, bool) = 0;
    virtual unsigned int CreateP2PConnectionSocket(CSteamID, int, int, bool) = 0;
    virtual unsigned int CreateConnectionSocket(unsigned int, unsigned short, int) = 0;
    virtual bool DestroySocket(unsigned int, bool) = 0;
    virtual bool DestroyListenSocket(unsigned int, bool) = 0;
    virtual bool SendDataOnSocket(unsigned int, void *, unsigned int, bool) = 0;
    virtual bool IsDataAvailableOnSocket(unsigned int, unsigned int *) = 0;
    virtual bool RetrieveDataFromSocket(unsigned int, void *, unsigned int, unsigned int *) = 0;
    virtual bool IsDataAvailable(unsigned int, unsigned int *, unsigned int *) = 0;
    virtual bool RetrieveData(unsigned int, void *, unsigned int, unsigned int *, unsigned int *) = 0;
    virtual bool GetSocketInfo(unsigned int, CSteamID *, int *, unsigned int *, unsigned short *) = 0;
    virtual bool GetListenSocketInfo(unsigned int, unsigned int *, unsigned short *) = 0;
    virtual ESNetSocketConnectionType GetSocketConnectionType(unsigned int) = 0;
    virtual int GetMaxPacketSize(unsigned int) = 0;
};
