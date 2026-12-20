#pragma once

#include "Network/Asura_ReliableSocket.h"
#include "Network/Asura_TCPSocket.h"

// vtable: 0x01986C2C
class Asura_ReliableSocket_Client_TCP : public Asura_ReliableSocket_Client {
public:
    Asura_ReliableSocket_Client_TCP(int iType, int iProtocol);
    Asura_ReliableSocket_Client_TCP(
        void (__cdecl *pfnMessageCallback)(Asura_ReliableConnectionID, unsigned short, unsigned short, const char *, void *),
        void (__cdecl *pfnDisconnectionCallback)(Asura_ReliableConnectionID, ASURA_TCP_DISCONNECT_REASON, void *),
        int iType,
        int iProtocol);
    virtual bool Connect(const Asura_NetAddress &xAddress, Asura_NetPort &xPort, const void *pConnectionData, const unsigned short usConnectionDataSize);
    virtual void Disconnect(const bool bGraceful, const ASURA_RELIABLE_SOCKET_DISCONNECT_REASON eReason);
    virtual void Update();
    virtual bool SendMessageA(const unsigned short usMessageID, const unsigned short usDataSize, const void *pData);
    virtual ASURA_RELIABLE_SOCKET_CLIENT_STATE GetState();
    virtual bool GetConnectionAddress(Asura_NetAddress &xAddress, Asura_NetPort &xPort) const;
protected:
    static void MessageCallback(Asura_ReliableConnectionID xConnectionID, unsigned short usMessageID, unsigned short usDataSize, const char *pData, void *pUserData);
    static void DisconnectCallback(Asura_ReliableConnectionID xConnectionID, ASURA_TCP_DISCONNECT_REASON eReason, void *pUserData);
    Asura_TCPSocket_Connection m_xTCPSocket;
    Asura_NetAddress m_xConnectionAddress;
    Asura_NetPort m_xConnectionPort;
};

// vtable: 0x01986CFC
class Asura_ReliableSocket_Listener_TCP : public Asura_ReliableSocket_Listener {
public:
    Asura_ReliableSocket_Listener_TCP(int iType, int iProtocol);
    Asura_ReliableSocket_Listener_TCP(
        void (__cdecl *pfnMessageCallback)(Asura_ReliableConnectionID, unsigned short, unsigned short, const char *, void *),
        void (__cdecl *pfnInitialDataCallback)(Asura_ReliableConnectionID, void *),
        int (__cdecl *pfnConnectionCallback)(Asura_ReliableConnectionID, unsigned short, const char *, void *),
        void (__cdecl *pfnDisconnectionCallback)(Asura_ReliableConnectionID, ASURA_TCP_DISCONNECT_REASON, void *),
        int iType,
        int iProtocol);
    virtual bool Listen(const Asura_NetPort &xPort);
    virtual bool Listen(const Asura_NetAddress &xAddress, const Asura_NetPort &xPort);
    virtual void Close();
    virtual void Disconnect(const Asura_ReliableConnectionID &xConnectionID, const ASURA_RELIABLE_SOCKET_DISCONNECT_REASON eReason);
    virtual void Update();
    virtual bool SendMessageA(const Asura_ReliableConnectionID &xConnectionID, const unsigned short usMessageID, const unsigned short usDataSize, const void *pData);
    virtual bool SendMessageToAll(const unsigned short usMessageID, const unsigned short usDataSize, const void *pData);
    virtual bool SendMessageToAllExcept(const unsigned short usMessageID, const unsigned short usDataSize, const void *pData, const Asura_ReliableConnectionID &xExceptID);
    virtual unsigned short GetListenPort() const;
    virtual unsigned int GetNumConnections() const;
    virtual ASURA_RELIABLE_SOCKET_LISTENER_STATE GetState();
protected:
    static int ConnectCallback(Asura_ReliableConnectionID xConnectionID, unsigned short usDataSize, const char *pData, void *pUserData);
    static void InitialDataCallback(Asura_ReliableConnectionID xConnectionID, void *pUserData);
    static void DisconnectCallback(Asura_ReliableConnectionID xConnectionID, ASURA_TCP_DISCONNECT_REASON eReason, void *pUserData);
    static void MessageCallback(Asura_ReliableConnectionID xConnectionID, unsigned short usMessageID, unsigned short usDataSize, const char *pData, void *pUserData);
    Asura_TCPSocket_Listener m_xTCPSocket;
};
