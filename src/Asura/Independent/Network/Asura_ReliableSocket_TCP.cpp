#include "Network/Asura_ReliableSocket_TCP.h"























// match: 0x01085890
static ASURA_TCP_DISCONNECT_REASON ConvertDisconnectReason(ASURA_RELIABLE_SOCKET_DISCONNECT_REASON eReason)
{
    switch (eReason) {
    case ASURA_RS_DISCONNECT_NOT_DISCONNECTED:
    {
        return ASURA_TCP_DISCONNECT_NOT_DISCONNECTED;
    }
    case ASURA_RS_DISCONNECT_SHUTDOWN:
    {
        return ASURA_TCP_DISCONNECT_SHUTDOWN;
    }
    case ASURA_RS_DISCONNECT_REJECTED:
    {
        return ASURA_TCP_DISCONNECT_CONNECTION_REJECTED;
    }
    case ASURA_RS_DISCONNECT_UNKNOWN:
    {
        return ASURA_TCP_DISCONNECT_UNKNOWN;
    }
    case ASURA_RS_DISCONNECT_TIMEOUT:
    {
        return ASURA_TCP_DISCONNECT_CONNECTION_TIMEOUT;
    }
    case ASURA_RS_DISCONNECT_SOCKET_ERROR:
    {
        return ASURA_TCP_DISCONNECT_SOCKET_ERROR;
    }
    case ASURA_RS_DISCONNECT_SERVER_FULL:
    {
        return ASURA_TCP_DISCONNECT_SERVER_FULL;
    }
    case ASURA_RS_DISCONNECT_WRONG_VERSION:
    {
        return ASURA_TCP_DISCONNECT_WRONG_VERSION;
    }
    case ASURA_RS_DISCONNECT_MATCHMAKING_SERVERQUIT:
    {
        return ASURA_TCP_DISCONNECT_MATCHMAKING_SERVERQUIT;
    }
    case ASURA_RS_DISCONNECT_GAME_IN_PROGRESS:
    {
        return ASURA_TCP_DISCONNECT_GAME_IN_PROGRESS;
    }
    case ASURA_RS_DISCONNECT_MISSING_CONTENT:
    {
        return ASURA_TCP_DISCONNECT_MISSING_CONTENT;
    }
    case ASURA_RS_DISCONNECT_PASSWORD:
    {
        return ASURA_TCP_DISCONNECT_PASSWORD;
    }
    case ASURA_RS_DISCONNECT_USER_BLOCKED:
    {
        return ASURA_TCP_DISCONNECT_USER_BLOCKED;
    }
    default:
    {

        ASURA_ASSERT(false, "unexpected disconnect reason");
        return ASURA_TCP_DISCONNECT_UNKNOWN;
    }
    }
}
// match: 0x01085DD0
static ASURA_RELIABLE_SOCKET_DISCONNECT_REASON ConvertDisconnectReason(ASURA_TCP_DISCONNECT_REASON eReason)
{
    switch (eReason) {
    case ASURA_TCP_DISCONNECT_NOT_DISCONNECTED:
    {
        return ASURA_RS_DISCONNECT_NOT_DISCONNECTED;
    }
    case ASURA_TCP_DISCONNECT_UNKNOWN:
    {
        return ASURA_RS_DISCONNECT_UNKNOWN;
    }
    case ASURA_TCP_DISCONNECT_SHUTDOWN:
    {
        return ASURA_RS_DISCONNECT_SHUTDOWN;
    }
    case ASURA_TCP_DISCONNECT_CONNECTION_REJECTED:
    {
        return ASURA_RS_DISCONNECT_REJECTED;
    }
    case ASURA_TCP_DISCONNECT_CONNECTION_TIMEOUT:
    {
        return ASURA_RS_DISCONNECT_TIMEOUT;
    }
    case ASURA_TCP_DISCONNECT_SOCKET_ERROR:
    {
        return ASURA_RS_DISCONNECT_SOCKET_ERROR;
    }
    case ASURA_TCP_DISCONNECT_SERVER_FULL:
    {
        return ASURA_RS_DISCONNECT_SERVER_FULL;
    }
    case ASURA_TCP_DISCONNECT_WRONG_VERSION:
    {
        return ASURA_RS_DISCONNECT_WRONG_VERSION;
    }
    case ASURA_TCP_DISCONNECT_MATCHMAKING_SERVERQUIT:
    {
        return ASURA_RS_DISCONNECT_MATCHMAKING_SERVERQUIT;
    }
    case ASURA_TCP_DISCONNECT_GAME_IN_PROGRESS:
    {
        return ASURA_RS_DISCONNECT_GAME_IN_PROGRESS;
    }
    case ASURA_TCP_DISCONNECT_MISSING_CONTENT:
    {
        return ASURA_RS_DISCONNECT_MISSING_CONTENT;
    }
    case ASURA_TCP_DISCONNECT_PASSWORD:
    {
        return ASURA_RS_DISCONNECT_PASSWORD;
    }
    case ASURA_TCP_DISCONNECT_USER_BLOCKED:
    {
        return ASURA_RS_DISCONNECT_USER_BLOCKED;
    }
    case ASURA_TCP_DISCONNECT_MESSAGE_CHECKSUM_ERROR:
    {
        return ASURA_RS_DISCONNECT_REJECTED;
    }
    default:
    {

        ASURA_ASSERT(false, "unexpected disconnect reason");
        return ASURA_RS_DISCONNECT_UNKNOWN;
    }
    }
}

// match: 0x01085300
Asura_ReliableSocket_Client_TCP::Asura_ReliableSocket_Client_TCP(int iType, int iProtocol)
    : m_xTCPSocket(MessageCallback, NULL, NULL, DisconnectCallback, iType, iProtocol, NULL)
{
    m_xTCPSocket.SetCallbackUserData(this);
}

// match: 0x01085670
Asura_ReliableSocket_Client_TCP::Asura_ReliableSocket_Client_TCP(
    void (__cdecl *pfnMessageCallback)(Asura_ReliableConnectionID, unsigned short, unsigned short, const char *, void *),
    void (__cdecl *pfnDisconnectCallback)(Asura_ReliableConnectionID, ASURA_TCP_DISCONNECT_REASON, void *),
    int iType,
    int iProtocol)
    : m_xTCPSocket(pfnMessageCallback, NULL, NULL, pfnDisconnectCallback, iType, iProtocol, NULL)
{
    m_xTCPSocket.SetCallbackUserData(this);
}

// match: 0x01085720
bool Asura_ReliableSocket_Client_TCP::Connect(const Asura_NetAddress &xAddress, Asura_NetPort &xPort, const void *pConnectData, const unsigned short usConnectDataSize)
{
    m_xConnectionAddress = xAddress;
    m_xConnectionPort = xPort;
    const unsigned int uAddress = xAddress;
    return m_xTCPSocket.Connect(uAddress, xPort, usConnectDataSize, pConnectData);
}

// match: 0x01085820
void Asura_ReliableSocket_Client_TCP::Disconnect(const bool bImmediate, ASURA_RELIABLE_SOCKET_DISCONNECT_REASON eReason)
{
    m_xTCPSocket.Disconnect(bImmediate, ConvertDisconnectReason(eReason));
}

// match: 0x01085A30
void Asura_ReliableSocket_Client_TCP::Update()
{
    m_xTCPSocket.Update();
}

// match: 0x01085A90
bool Asura_ReliableSocket_Client_TCP::SendMessageA(const unsigned short usMsgID, const unsigned short usMsgBodySize, const void *pMsgBody)
{
    return m_xTCPSocket.SendMessageA(usMsgID, usMsgBodySize, pMsgBody);
}

// match: 0x01085B00
ASURA_RELIABLE_SOCKET_CLIENT_STATE Asura_ReliableSocket_Client_TCP::GetState()
{
    if (m_xTCPSocket.IsConnected()) {
        return ASURA_RS_CLIENT_STATE_CONNECTED;
    } else if (m_xTCPSocket.IsActive()) {
        return ASURA_RS_CLIENT_STATE_CONNECTING;
    } else {
        return ASURA_RS_CLIENT_STATE_INACTIVE;
    }
}

// match: 0x01085C30
bool Asura_ReliableSocket_Client_TCP::GetConnectionAddress(Asura_NetAddress &xAddress, Asura_NetPort &xPort) const
{
    xAddress = m_xConnectionAddress;
    xPort = m_xConnectionPort;
    return true;
}

// match: 0x01085CB0
void Asura_ReliableSocket_Client_TCP::MessageCallback(Asura_ReliableConnectionID xConnectionID, unsigned short usMsgID, unsigned short usMsgBodySize, const char *pcMsgBody, void *pUserData)
{
    Asura_ReliableSocket_Client_TCP *pxThis = static_cast<Asura_ReliableSocket_Client_TCP *>(pUserData);
    if (pxThis && pxThis->m_pfnCallback_Message) {
        pxThis->m_pfnCallback_Message(usMsgID, usMsgBodySize, pcMsgBody);
    }
}

// match: 0x01085D40
void Asura_ReliableSocket_Client_TCP::DisconnectCallback(Asura_ReliableConnectionID xConnectionID, ASURA_TCP_DISCONNECT_REASON eReason, void *pUserData)
{
    Asura_ReliableSocket_Client_TCP *pxThis = static_cast<Asura_ReliableSocket_Client_TCP *>(pUserData);
    if (pxThis && pxThis->m_pfnCallback_Disconnection) {
        pxThis->m_pfnCallback_Disconnection(ConvertDisconnectReason(eReason));
    }
}

// match: 0x01085F90
Asura_ReliableSocket_Listener_TCP::Asura_ReliableSocket_Listener_TCP(int iType, int iProtocol)
    : m_xTCPSocket(MessageCallback, InitialDataCallback, ConnectCallback, DisconnectCallback, iType, iProtocol)
{
    m_xTCPSocket.SetCallbackUserData(this);
}

// match: 0x01086240
Asura_ReliableSocket_Listener_TCP::Asura_ReliableSocket_Listener_TCP(
    void (__cdecl *pfnMessageCallback)(Asura_ReliableConnectionID, unsigned short, unsigned short, const char *, void *),
    void (__cdecl *pfnDataCallback)(Asura_ReliableConnectionID, void *),
    int (__cdecl *pfnConnectionCallback)(Asura_ReliableConnectionID, unsigned short, const char *, void *),
    void (__cdecl *pfnDisconnectCallback)(Asura_ReliableConnectionID, ASURA_TCP_DISCONNECT_REASON, void *),
    int iType,
    int iProtocol)
    : m_xTCPSocket(pfnMessageCallback, pfnDataCallback, pfnConnectionCallback, pfnDisconnectCallback, iType, iProtocol)
{
    m_xTCPSocket.SetCallbackUserData(this);
}

// match: 0x010862E0
bool Asura_ReliableSocket_Listener_TCP::Listen(const Asura_NetPort &xPort)
{
    return m_xTCPSocket.Listen(xPort);
}

// match: 0x01086340
bool Asura_ReliableSocket_Listener_TCP::Listen(const Asura_NetAddress &xAddress, const Asura_NetPort &xPort)
{
    const unsigned int uAddress = xAddress;
    return m_xTCPSocket.Listen(uAddress, xPort);
}

// match: 0x010863B0
void Asura_ReliableSocket_Listener_TCP::Close()
{
    m_xTCPSocket.Close();
}

// match: 0x01086410
void Asura_ReliableSocket_Listener_TCP::Disconnect(const Asura_ReliableConnectionID &xConnectionID, ASURA_RELIABLE_SOCKET_DISCONNECT_REASON eReason)
{
    m_xTCPSocket.Disconnect(xConnectionID, ConvertDisconnectReason(eReason));
}

// match: 0x01086480
void Asura_ReliableSocket_Listener_TCP::Update()
{
    m_xTCPSocket.Update();
}

// match: 0x010864E0
bool Asura_ReliableSocket_Listener_TCP::SendMessageA(const Asura_ReliableConnectionID &xConnectionID, const unsigned short usMsgID, const unsigned short usMsgBodySize, const void *pMsgBody)
{
    return m_xTCPSocket.SendMessageA(xConnectionID, usMsgID, usMsgBodySize, pMsgBody);
}

// match: 0x01086550
bool Asura_ReliableSocket_Listener_TCP::SendMessageToAll(const unsigned short usMsgID, const unsigned short usMsgBodySize, const void *pMsgBody)
{
    return m_xTCPSocket.SendToAll(usMsgID, usMsgBodySize, pMsgBody);
}

// match: 0x010865C0
bool Asura_ReliableSocket_Listener_TCP::SendMessageToAllExcept(const unsigned short usMsgID, const unsigned short usMsgBodySize, const void *pMsgBody, const Asura_ReliableConnectionID &xException)
{
    return m_xTCPSocket.SendToAllExcept(usMsgID, usMsgBodySize, pMsgBody, xException);
}

// match: 0x01086630
unsigned short Asura_ReliableSocket_Listener_TCP::GetListenPort() const
{
    return m_xTCPSocket.GetListenPort();
}

// match: 0x01086690
unsigned int Asura_ReliableSocket_Listener_TCP::GetNumConnections() const
{
    return m_xTCPSocket.GetNumConnections();
}

// match: 0x01086730
ASURA_RELIABLE_SOCKET_LISTENER_STATE Asura_ReliableSocket_Listener_TCP::GetState()
{
    if (m_xTCPSocket.IsActive()) {
        return ASURA_RS_LISTENER_STATE_LISTENING;
    } else {
        return ASURA_RS_LISTENER_STATE_INACTIVE;
    }
}




// match: 0x010867E0
int Asura_ReliableSocket_Listener_TCP::ConnectCallback(Asura_ReliableConnectionID xConnectionID, unsigned short usMsgSize, const char *pcMsgBody, void *pUserData)
{
    Asura_ReliableSocket_Listener_TCP *pxThis = static_cast<Asura_ReliableSocket_Listener_TCP *>(pUserData);
    ASURA_ASSERT(pxThis->m_pfnCallback_Connection, "listener socket must have connect callback");
    int iRSDisconnectReason = pxThis->m_pfnCallback_Connection(xConnectionID, usMsgSize, pcMsgBody);
    return ConvertDisconnectReason(static_cast<ASURA_RELIABLE_SOCKET_DISCONNECT_REASON>(iRSDisconnectReason));
}

// match: 0x010868D0
void Asura_ReliableSocket_Listener_TCP::InitialDataCallback(Asura_ReliableConnectionID xConnectionID, void *pUserData)
{
    Asura_ReliableSocket_Listener_TCP *pxThis = static_cast<Asura_ReliableSocket_Listener_TCP *>(pUserData);
    if (pxThis->m_pfnCallback_InitialData) {
        pxThis->m_pfnCallback_InitialData(xConnectionID);
    }
}

// match: 0x01086940
void Asura_ReliableSocket_Listener_TCP::DisconnectCallback(Asura_ReliableConnectionID xConnectionID, ASURA_TCP_DISCONNECT_REASON eReason, void *pUserData)
{
    Asura_ReliableSocket_Listener_TCP *pxThis = static_cast<Asura_ReliableSocket_Listener_TCP *>(pUserData);
    if (pxThis->m_pfnCallback_Disconnection) {
        pxThis->m_pfnCallback_Disconnection(xConnectionID, ConvertDisconnectReason(eReason));
    }
}




// match: 0x010869C0
void Asura_ReliableSocket_Listener_TCP::MessageCallback(Asura_ReliableConnectionID xConnectionID, unsigned short usMsgID, unsigned short usMsgBodySize, const char *pcMsgBody, void *pUserData)
{
    Asura_ReliableSocket_Listener_TCP *pxThis = static_cast<Asura_ReliableSocket_Listener_TCP *>(pUserData);
    ASURA_ASSERT(pxThis->m_pfnCallback_Message, "listener socket must have message callback");
    pxThis->m_pfnCallback_Message(xConnectionID, usMsgID, usMsgBodySize, pcMsgBody);
}
