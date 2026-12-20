#pragma once

#include "Network/Asura_TCPSocket_Types.h"
#include "Network/Asura_ReliableSocket.h"
#include "Network/Asura_NetSocket.h"
#include "Network/Asura_NetworkUtilities.h"
#include "Collections/Deprecated/Asura_RingBuffer.h"
#include "Collections/Deprecated/Asura_List.h"
#include "steam/steamclientpublic.h"

class Asura_TCPSocket_Listener;

// vtable: 0x01986FA4
class Asura_TCPSocket {
public:
    static void UnitTest();
    // match: 0x01087E40
    static ASURA_TCP_LOGGING_LEVEL GetLoggingLevel() { return s_eLoggingLevel; }
    static void SetLoggingLevel(ASURA_TCP_LOGGING_LEVEL eLevel);
    // match: 0x0108C480
    unsigned int GetSocket() const { return m_xSocketHandle; }
protected:
    Asura_TCPSocket(int iType, int iProtocol);
    virtual ~Asura_TCPSocket();
    bool CreateSocket();
    bool CloseSocket();
    const char *GetMsgIDDesc(unsigned int uMsgID);
    unsigned int m_xSocketHandle;
    int m_iType;
    int m_iProtocol;
    static ASURA_TCP_LOGGING_LEVEL s_eLoggingLevel;
};

// vtable: 0x01987498
class Asura_TCPSocket_Connection : public Asura_TCPSocket {
public:
    enum CONNECTION_STATE {
        STATE_DISCONNECTED = 0,
        STATE_CONNECTING = 1,
        STATE_REQUESTING = 2,
        STATE_AWAITING_REQUEST = 3,
        STATE_CONNECTED = 4,
        STATE_DISCONNECTING = 5,
    };

    Asura_TCPSocket_Connection(
        void (__cdecl *pfnMessageCallback)(Asura_ReliableConnectionID, unsigned short, unsigned short, const char *, void *),
        void (__cdecl *pfnInitialDataCallback)(Asura_ReliableConnectionID, void *),
        int (__cdecl *pfnConnectionCallback)(Asura_ReliableConnectionID, unsigned short, const char *, void *),
        void (__cdecl *pfnDisconnectionCallback)(Asura_ReliableConnectionID, ASURA_TCP_DISCONNECT_REASON, void *),
        int iType,
        int iProtocol,
        Asura_TCPSocket_Listener *pxListener = NULL);
    virtual ~Asura_TCPSocket_Connection();
    // match: 0x01085550
    void SetCallbackUserData(void *pUserData) { m_pCallbackUserData = pUserData; }
    bool Accept(Asura_TCPSocket_Listener &xListener, Asura_ReliableConnectionID xID);
    bool Connect(unsigned int uAddress, const Asura_NetPort &xPort, unsigned short usConnectionDataSize, const void *pConnectionData);
    void Disconnect(bool bGraceful, ASURA_TCP_DISCONNECT_REASON eReason);
    void Update();
    bool SendMessageA(unsigned short usMessageID, unsigned short usDataSize, const void *pData);
    // match: 0x01085B90
    bool IsActive() const { return m_eState != STATE_DISCONNECTED; }
    // match: 0x01085BE0
    bool IsConnected() const { return m_eState == STATE_CONNECTED; }
    Asura_ReliableConnectionID GetID() const;
    int GetIDAsInt() const;
    unsigned int GetRemoteAddress() const;
    unsigned short GetRemotePort() const;
    void SetRemoteSteamID(CSteamID xSteamID);
    CSteamID GetRemoteSteamID() const;

    void (__cdecl *m_pfnMessageCallback)(Asura_ReliableConnectionID, unsigned short, unsigned short, const char *, void *);
    void (__cdecl *m_pfnInitialDataCallback)(Asura_ReliableConnectionID, void *);
    int (__cdecl *m_pfnConnectionCallback)(Asura_ReliableConnectionID, unsigned short, const char *, void *);
    void (__cdecl *m_pfnDisconnectionCallback)(Asura_ReliableConnectionID, ASURA_TCP_DISCONNECT_REASON, void *);
protected:
    bool Send(const void *pData, unsigned int uSize);
    void UpdateIncomingData();
    void UpdateKeepAlive();
    void HandleMessages();
    void HandleMessage(unsigned short usMessageID, unsigned short usDataSize, const char *pData);
    unsigned int GetIncomingNumBytes() const;
    bool GetIncomingData(char *pBuffer, unsigned int uSize);
    unsigned int m_uRemoteAddress;
    unsigned short m_usRemotePort;
    Asura_ReliableConnectionID m_xID;
    CONNECTION_STATE m_eState;
    unsigned int m_uTimeOfLastSend;
    unsigned int m_uTimeOfLastRecv;
    unsigned int m_uFrameNumberOfLastRecv;
    Asura_RingBuffer<char, 0> m_xIncomingDataBuffer;
    Asura_TCP_MessageHeader m_xCurrentMessageHeader;
    bool m_bWaitingForMessageBody;
    unsigned short m_usConnectionDataSize;
    void *m_pConnectionData;
    void *m_pCallbackUserData;
    CSteamID m_xSteamID;
    Asura_TCPSocket_Listener *m_pxListener;
};

// vtable: 0x019871B8
class Asura_TCPSocket_Listener : public Asura_TCPSocket {
public:
    Asura_TCPSocket_Listener(
        void (__cdecl *pfnMessageCallback)(Asura_ReliableConnectionID, unsigned short, unsigned short, const char *, void *),
        void (__cdecl *pfnInitialDataCallback)(Asura_ReliableConnectionID, void *),
        int (__cdecl *pfnConnectionCallback)(Asura_ReliableConnectionID, unsigned short, const char *, void *),
        void (__cdecl *pfnDisconnectionCallback)(Asura_ReliableConnectionID, ASURA_TCP_DISCONNECT_REASON, void *),
        int iType,
        int iProtocol);
    virtual ~Asura_TCPSocket_Listener();
    void SetCallbackUserData(void *pUserData);
    void Close();
    bool Listen(const Asura_NetPort &xPort);
    bool Listen(unsigned int uAddress, const Asura_NetPort &xPort);
    bool SendToAll(unsigned short usMessageID, unsigned short usDataSize, const void *pData);
    bool SendToAllExcept(unsigned short usMessageID, unsigned short usDataSize, const void *pData, Asura_ReliableConnectionID xExceptID);
    bool SendMessageA(Asura_ReliableConnectionID xID, unsigned short usMessageID, unsigned short usDataSize, const void *pData);
    void Update();
    void Disconnect(Asura_ReliableConnectionID xID, ASURA_TCP_DISCONNECT_REASON eReason);
    unsigned short GetListenPort() const;
    // match: 0x010866F0
    unsigned int GetNumConnections() const { return m_uNumConnections; }
    // match: 0x010867A0
    bool IsActive() const { return m_bActive; }
    Asura_TCPSocket_Connection *GetConnection(Asura_ReliableConnectionID xID);
    Asura_TCPSocket_Connection *GetConnection(CSteamID xSteamID);
    void AddStrike(const unsigned int uAddress);
    bool AddressIsBanned(const unsigned int uAddress);
protected:
    void UpdateSuspectList();
    Asura_TCPSocket_Connection *m_apxConnections[32];
    unsigned int m_uNumConnections;
    bool m_bActive;
    Asura_List<SuspiciousConnection> m_xSuspects;
    unsigned int m_uLastSuspectListCheck;
    static Asura_ReliableConnectionID s_xNextConnectionID;
};
















// match: 0x01088CF0
inline Asura_ReliableConnectionID Asura_TCPSocket_Connection::GetID() const { return m_xID; }
// match: 0x01088A00
inline int Asura_TCPSocket_Connection::GetIDAsInt() const { return m_xID.AsInt(); }
// match: 0x0141A790
inline unsigned int Asura_TCPSocket_Connection::GetRemoteAddress() const { return m_uRemoteAddress; }
// match: 0x0141A7D0
inline unsigned short Asura_TCPSocket_Connection::GetRemotePort() const { return m_usRemotePort; }
// match: 0x0141A810
inline void Asura_TCPSocket_Connection::SetRemoteSteamID(CSteamID xSteamID) { m_xSteamID = xSteamID; }
// match: 0x010892E0
inline CSteamID Asura_TCPSocket_Connection::GetRemoteSteamID() const { return m_xSteamID; }
