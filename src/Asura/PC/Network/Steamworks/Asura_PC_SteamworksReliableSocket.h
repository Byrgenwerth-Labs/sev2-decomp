#pragma once

#include "Network/Asura_ReliableSocket.h"
#include "Network/Asura_Platform_NetSocket.h"
#include "Collections/Deprecated/Asura_List.h"
#include "steam/steam_api.h"

enum ASURA_STEAM_RELIABLESOCKET_MESSAGE {
    ASRS_MESSAGE_CHALLENGE = 1,
    ASRS_MESSAGE_PEER_CHALLENGE_RESPONSE = 2,
    ASRS_MESSAGE_PEER_AUTH_BLOB = 3,
    ASRS_MESSAGE_SERVER_CHALLENGE_RESPONSE = 4,
    ASRS_MESSAGE_SERVER_AUTH_BLOB = 5,
    ASRS_MESSAGE_AUTH_RESULT = 6,
    ASRS_MESSAGE_CONNECT = 7,
    ASRS_MESSAGE_CONNECT_RESULT = 8,
    ASRS_MESSAGE_EXTERNAL = 9,
    ASRS_MESSAGE_DISCONNECT = 10,
    ASRS_MESSAGE_DISCONNECT_ACK = 11,
    ASRS_MESSAGE_KEEP_ALIVE = 12,
};

enum ASURA_STEAM_RELIABLESOCKET_CLIENT_STATE {
    ASRSC_STATE_INACTIVE = 0,
    ASRSC_STATE_AWAITING_CALLBACK = 1,
    ASRSC_STATE_AWAITING_CHALLENGE = 2,
    ASRSC_STATE_AWAITING_AUTH = 3,
    ASRSC_STATE_AWAITING_CONNECT = 4,
    ASRSC_STATE_CONNECTED = 5,
    ASRSC_STATE_DISCONNECTING = 6,
};

enum ASURA_STEAM_RELIABLESOCKET_LISTENER_STATE {
    ASRSL_STATE_INACTIVE = 0,
    ASRSL_STATE_LISTENING = 1,
};

class Asura_SteamReliableSocket_Listener;

class Asura_SteamReliableSocket_Connection {
    friend class Asura_SteamReliableSocket_Listener;
    Asura_SteamReliableSocket_Connection();
    ~Asura_SteamReliableSocket_Connection();
    bool BufferMessage(const void *, unsigned int);
    void Update(Asura_SteamReliableSocket_Listener &);
    bool IsLocalUser() const;
    // match: 0x01416850
    void FlagForDeletion() { m_bFlaggedForDeletion = true; }
    // match: 0x01415960
    bool IsFlaggedForDeletion() const { return m_bFlaggedForDeletion; }

    bool m_bFlaggedForDeletion;
    char *m_pcBuffer;
    char *m_pcBufferPos;
    unsigned int m_uNumPackets;
    Asura_ReliableConnectionID m_xID;
    Asura_NetAddress m_xAddress;
    Asura_NetPort m_xPort;
    float m_fTimeout;
    float m_fKeepAliveTimer;
    ASURA_STEAM_RELIABLESOCKET_CLIENT_STATE m_eState;
    ASURA_RELIABLE_SOCKET_DISCONNECT_REASON m_eDisconnectReason;
    static Asura_ReliableConnectionID s_uNextConnectionID;

    // match: 0x01415610
    static Asura_ReliableConnectionID GetNextConnectionID()
    {
        ++s_uNextConnectionID;
        return s_uNextConnectionID;
    }
};

class Asura_SteamP2PReliableSocketMsg;

// vtable: 0x019C03A0
class Asura_SteamReliableSocket_Client : public Asura_ReliableSocket_Client {
public:
    Asura_SteamReliableSocket_Client();
private:
    Asura_SteamReliableSocket_Client(const Asura_SteamReliableSocket_Client &);
public:
    virtual ~Asura_SteamReliableSocket_Client();
    virtual bool Connect(const Asura_NetAddress &, Asura_NetPort &, const void *, const unsigned short);
    virtual void Disconnect(const bool, const ASURA_RELIABLE_SOCKET_DISCONNECT_REASON);
    virtual void Update();
    virtual bool SendMessageA(const unsigned short, const unsigned short, const void *);
    virtual ASURA_RELIABLE_SOCKET_CLIENT_STATE GetState();
    static bool BufferMessage(const void *, unsigned int, unsigned __int64, unsigned short);
    static void PeerConnectionLost(const CSteamID &);
private:
    bool BufferMessageInternal(const void *, unsigned int);
    bool SendData(unsigned short, unsigned short, unsigned short, const void *);
    void ReceiveMessages();
    void HandleMessage(const Asura_SteamP2PReliableSocketMsg &);
    void SendChallenge();
    void SendPeerAuthData(const CSteamID);
    void SendServerAuthData();
    void SendConnectData();
    void SendDisconnecting(const ASURA_RELIABLE_SOCKET_DISCONNECT_REASON);
    void SendDisconnectAck();
    void ClearConnectData();
    static void _ClientAccepted(const CSteamID, void *);
    static void _ClientRejected(const CSteamID, EAuthSessionResponse, void *);
    void ClientAccepted(const CSteamID);
    void ClientRejected(const CSteamID, EAuthSessionResponse);
    Asura_SteamReliableSocket_Client &operator=(const Asura_SteamReliableSocket_Client &);
    char *m_pcBuffer;
    char *m_pcBufferPos;
    unsigned int m_uNumPackets;
    float m_fTimeout;
    char *m_pcConnectData;
    unsigned short m_usConnectDataSize;
    Asura_NetAddress m_xAddress;
    Asura_NetPort m_xPort;
    bool m_bAuthenticate;
    ASURA_STEAM_RELIABLESOCKET_CLIENT_STATE m_eState;
    ASURA_RELIABLE_SOCKET_DISCONNECT_REASON m_eDisconnectReason;
    float m_fKeepAliveTimer;
    static unsigned int s_uNumInstances;
    static Asura_SteamReliableSocket_Client *s_pxInstances[2];
};

// vtable: 0x019C0DD4
class Asura_SteamReliableSocket_Listener : public Asura_ReliableSocket_Listener {
public:
    Asura_SteamReliableSocket_Listener();
private:
    Asura_SteamReliableSocket_Listener(const Asura_SteamReliableSocket_Listener &);
public:
    virtual ~Asura_SteamReliableSocket_Listener();
    virtual bool Listen(const Asura_NetPort &);
    virtual bool Listen(const Asura_NetAddress &, const Asura_NetPort &);
    virtual void Close();
    virtual void Disconnect(const Asura_ReliableConnectionID &, const ASURA_RELIABLE_SOCKET_DISCONNECT_REASON);
    virtual void Update();
    virtual bool SendMessageA(const Asura_ReliableConnectionID &, const unsigned short, const unsigned short, const void *);
private:
    bool SendMessageA(Asura_SteamReliableSocket_Connection *, const unsigned short, const unsigned short, const void *);
public:
    virtual bool SendMessageToAll(const unsigned short, const unsigned short, const void *);
    virtual bool SendMessageToAllExcept(const unsigned short, const unsigned short, const void *, const Asura_ReliableConnectionID &);
    void EnableAuthentication(const bool);
    virtual ASURA_RELIABLE_SOCKET_LISTENER_STATE GetState();
    virtual unsigned short GetListenPort() const;
    virtual unsigned int GetNumConnections() const;
    virtual bool PrintConnectionDetails(Asura_ReliableConnectionID, wchar_t *, const unsigned int) const;
    void HandleMessage(const Asura_SteamP2PReliableSocketMsg &, Asura_SteamReliableSocket_Connection *);
    static bool BufferMessage(const void *, unsigned int, unsigned __int64, unsigned short);
    static void PeerConnectionLost(const CSteamID &);
private:
    void FlushDeletedConnections();
    void Disconnect_Internal(const Asura_ReliableConnectionID &, const ASURA_RELIABLE_SOCKET_DISCONNECT_REASON);
    bool SendData(Asura_SteamReliableSocket_Connection *, unsigned short, unsigned short, unsigned short, const void *);
    Asura_SteamReliableSocket_Connection *AddConnection(unsigned __int64, unsigned short);
    Asura_SteamReliableSocket_Connection *FindConnection(const Asura_ReliableConnectionID);
    const Asura_SteamReliableSocket_Connection *FindConnection(const Asura_ReliableConnectionID) const;
    Asura_SteamReliableSocket_Connection *FindConnection(const CSteamID);
    Asura_SteamReliableSocket_Connection *FindConnection(const unsigned int, const unsigned short);
    void SendChallengeResponse(Asura_SteamReliableSocket_Connection *);
    void SendAuthDataResponse(Asura_SteamReliableSocket_Connection *, const bool, EAuthSessionResponse);
    void SendConnectDataResponse(Asura_SteamReliableSocket_Connection *, ASURA_RELIABLE_SOCKET_DISCONNECT_REASON);
    void SendDisconnecting(Asura_SteamReliableSocket_Connection *, const ASURA_RELIABLE_SOCKET_DISCONNECT_REASON);
    void SendDisconnectAck(Asura_SteamReliableSocket_Connection *);
    static void _PeerClientAccepted(const CSteamID, void *);
    static void _PeerClientRejected(const CSteamID, EAuthSessionResponse, void *);
    static void _ServerClientAccepted(const CSteamID, void *);
    static void _ServerClientRejected(const CSteamID, EAuthSessionResponse, void *);
    void PeerClientAccepted(const CSteamID);
    void PeerClientRejected(const CSteamID, EAuthSessionResponse);
    void ServerClientAccepted(const CSteamID);
    void ServerClientRejected(const CSteamID, EAuthSessionResponse);
    Asura_SteamReliableSocket_Listener &operator=(const Asura_SteamReliableSocket_Listener &);
    Asura_NetAddress m_xAddress;
    Asura_NetPort m_xPort;
    bool m_bAuthenticate;
    ASURA_STEAM_RELIABLESOCKET_LISTENER_STATE m_eState;
    Asura_List<Asura_SteamReliableSocket_Connection> m_xConnections;
    static unsigned int s_uNumInstances;
    static Asura_SteamReliableSocket_Listener *s_pxInstances[2];
};
