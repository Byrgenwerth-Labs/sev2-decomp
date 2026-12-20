#include "Network/Asura_TCPSocket.h"
#include "Network/Asura_NetTransport_System.h"
#include "Core/Asura_CommandLine.h"
#include "Core/Asura_Hash.h"
#include "Core/Asura_String.h"
#include "Core/Asura_Timers.h"
#include "Core/Memory/Asura_Mem.h"
#include "Debugging/Asura_Assert.h"
#include "Debugging/Asura_LogFile.h"
#include "Main/Asura_PC-CLI_Manager.h"

static const unsigned short ASURA_TCP_MESSAGE_FIRST_RESERVED_ID = 61440;
static const unsigned short ASURA_TCP_MESSAGE_CONNECT_REQUEST = 61440;
static const unsigned short ASURA_TCP_MESSAGE_CONNECT_CONFIRM = 61441;
static const unsigned short ASURA_TCP_MESSAGE_DISCONNECT = 61442;
static const unsigned short ASURA_TCP_MESSAGE_KEEP_ALIVE = 61443;

static const unsigned int uASURA_TCP_SOCKET_MAX_MESSAGE_SIZE = 1024;

// data: 0x01986FA0
static const char *const szASURA_TCP_LOGFILE = "logfiles/tcp.txt";

// data: 0x01A2F51C
ASURA_TCP_LOGGING_LEVEL Asura_TCPSocket::s_eLoggingLevel = ASURA_TCP_LOG_EVENTS;

union Asura_TCP_AddressUnion {
    sockaddr_in xSockAddrIn;
    sockaddr xSockAddr;
};










































// match: 0x01088750
// stop: PCH winsock.h emits direct calls, target uses WS2_32 imports with _RTC_CheckEsp
static void InitialiseSockAddr(sockaddr_in &xSockAddr, unsigned int uAddress, const Asura_NetPort &xPort)
{
    Asura_Mem::Set(&xSockAddr, 0, sizeof(sockaddr_in));
    xSockAddr.sin_family = AF_INET;
    xSockAddr.sin_port = htons(xPort.GetPort());
    xSockAddr.sin_addr.s_addr = uAddress;
}





// match: 0x01087930
Asura_TCPSocket::Asura_TCPSocket(int iType, int iProtocol)
    : m_xSocketHandle(INVALID_SOCKET)
    , m_iType(iType)
    , m_iProtocol(iProtocol)
{
}

// match: 0x01087A10
Asura_TCPSocket::~Asura_TCPSocket()
{
    ASURA_ASSERT(m_xSocketHandle == INVALID_SOCKET, "Socket is still bound");
}
// match: 0x01087AC0
// stop: PCH winsock.h emits direct calls, target uses WS2_32 imports with _RTC_CheckEsp
bool Asura_TCPSocket::CreateSocket()
{
    m_xSocketHandle = socket(AF_INET, m_iType, m_iProtocol);
    ASURA_ASSERT(m_xSocketHandle != INVALID_SOCKET, "Failed to create socket");
    if (m_xSocketHandle != INVALID_SOCKET) {
        unsigned long uNonBlocking = 1;
        int iResult = ioctlsocket(m_xSocketHandle, FIONBIO, &uNonBlocking);
        ASURA_ASSERTF(iResult > SOCKET_ERROR, "Error setting socket to non blocking (0x%x)", WSAGetLastError());
        return true;
    }
    return false;
}

























// match: 0x01087CB0
// stop: PCH winsock.h emits direct calls, target uses WS2_32 imports with _RTC_CheckEsp
bool Asura_TCPSocket::CloseSocket()
{
    ASURA_ASSERT(m_xSocketHandle != INVALID_SOCKET, "Invalid socket");
    const int iCloseResult = closesocket(m_xSocketHandle);
    ASURA_ASSERTF(iCloseResult >= 0, "closesocket() returned an error: %i", WSAGetLastError());
    m_xSocketHandle = INVALID_SOCKET;
    if (GetLoggingLevel() >= ASURA_TCP_LOG_EVENTS) {
        __Asura_LogfileOutput(szASURA_TCP_LOGFILE, "Socket closed\n");
    }
    return iCloseResult >= 0;
}






















// match: 0x01087E80
const char *Asura_TCPSocket::GetMsgIDDesc(unsigned int uMsgID)
{
    static char acBuffer[32];
    const char *szDesc = NULL;
    Asura_PrintfToBfr(acBuffer, "[misc (%d)]", sizeof(acBuffer), true, uMsgID);
    szDesc = acBuffer;
    switch (uMsgID) {
    case ASURA_TCP_MESSAGE_CONNECT_REQUEST:
        szDesc = "ASURA_TCP_MESSAGE_CONNECT_REQUEST";
        break;
    case ASURA_TCP_MESSAGE_CONNECT_CONFIRM:
        szDesc = "ASURA_TCP_MESSAGE_CONNECT_CONFIRM";
        break;
    case ASURA_TCP_MESSAGE_DISCONNECT:
        szDesc = "ASURA_TCP_MESSAGE_DISCONNECT";
        break;
    default:
        break;
    }
    return szDesc;
}

// data: 0x01BCED90
Asura_ReliableConnectionID Asura_TCPSocket_Listener::s_xNextConnectionID(1);





// match: 0x01087F60
Asura_TCPSocket_Listener::Asura_TCPSocket_Listener(
    void (__cdecl *pfnMessageCallback)(Asura_ReliableConnectionID, unsigned short, unsigned short, const char *, void *),
    void (__cdecl *pfnInitialDataCallback)(Asura_ReliableConnectionID, void *),
    int (__cdecl *pfnConnectionCallback)(Asura_ReliableConnectionID, unsigned short, const char *, void *),
    void (__cdecl *pfnDisconnectionCallback)(Asura_ReliableConnectionID, ASURA_TCP_DISCONNECT_REASON, void *),
    int iType,
    int iProtocol)
    : Asura_TCPSocket(iType, iProtocol)
    , m_uNumConnections(0)
    , m_bActive(false)
    , m_uLastSuspectListCheck(0)
{
    for (unsigned int u = 0; u < 32; ++u) {

        m_apxConnections[u] = new Asura_TCPSocket_Connection(pfnMessageCallback, pfnInitialDataCallback, pfnConnectionCallback, pfnDisconnectionCallback, iType, iProtocol, this);
    }
}






// match: 0x01088130
void Asura_TCPSocket_Listener::SetCallbackUserData(void *pUserData)
{
    for (unsigned int u = 0; u < 32; ++u) {
        m_apxConnections[u]->SetCallbackUserData(pUserData);
    }
}

// match: 0x010881B0
Asura_TCPSocket_Listener::~Asura_TCPSocket_Listener()
{
    for (unsigned int u = 0; u < 32; ++u) {
        delete m_apxConnections[u];
    }
}
// match: 0x010882B0
// stop: PCH winsock.h emits direct calls, target uses WS2_32 imports with _RTC_CheckEsp
bool Asura_TCPSocket_Listener::Listen(const Asura_NetPort &xPort)
{
    unsigned int uIP = INADDR_ANY;
    char acIP[32];
    if (Asura_CommandLine::GetStringArgument("ip", acIP, sizeof(acIP))) {
        uIP = inet_addr(acIP);
    } else if (Asura_PCCLI_Manager::GetIPToBindTo(acIP, sizeof(acIP))) {
        uIP = inet_addr(acIP);
    }
    return Listen(uIP, xPort);
}







// match: 0x010883E0
// stop: PCH winsock.h emits direct calls, target uses WS2_32 imports with _RTC_CheckEsp
bool Asura_TCPSocket_Listener::Listen(unsigned int uAddress, const Asura_NetPort &xPort)
{
    ASURA_ASSERT(!IsActive(), "already listening");
    CreateSocket();
    Asura_TCP_AddressUnion xSockAddr;
    InitialiseSockAddr(xSockAddr.xSockAddrIn, uAddress, xPort);
    const int iBindResult = bind(m_xSocketHandle, &xSockAddr.xSockAddr, sizeof(xSockAddr.xSockAddr));
    if (iBindResult < 0) {
        if (GetLoggingLevel() >= ASURA_TCP_LOG_ERRORS) {
            __Asura_LogfileOutput(szASURA_TCP_LOGFILE, "Listen failed: bind error 0x%08x\n", WSAGetLastError());
        }
        ASURA_ASSERTF(0, "Failed to bind socket: %i", WSAGetLastError());
        CloseSocket();
        return false;
    }
    const int iListenResult = listen(m_xSocketHandle, 32);
    if (iListenResult < 0) {
        if (GetLoggingLevel() >= ASURA_TCP_LOG_ERRORS) {
            __Asura_LogfileOutput(szASURA_TCP_LOGFILE, "Listen failed: 0x%08x\n", WSAGetLastError());
        }
        ASURA_ASSERTF(0, "Failed to listen on socket: %i", WSAGetLastError());
        CloseSocket();
        return false;
    }
    if (GetLoggingLevel() >= ASURA_TCP_LOG_EVENTS) {
        __Asura_LogfileOutput(szASURA_TCP_LOGFILE, "Socket listening.\n");
    }
    m_bActive = true;
    return true;
}


// match: 0x01088830
bool Asura_TCPSocket_Listener::SendToAll(unsigned short usMsgID, unsigned short usMsgBodySize, const void *pMsgBody)
{
    ASURA_ASSERT(m_xSocketHandle != INVALID_SOCKET, "Invalid socket");
    bool bSuccess = true;
    for (unsigned int u = 0; u < m_uNumConnections; ++u) {
        Asura_TCPSocket_Connection *pxConnection = m_apxConnections[u];
        if (pxConnection != NULL && pxConnection->IsConnected()) {
            bSuccess &= pxConnection->SendMessageA(usMsgID, usMsgBodySize, pMsgBody);


            ASURA_ASSERTF(bSuccess, "Failed to send data on connection ID %i", pxConnection->GetIDAsInt());
        }
    }
    return bSuccess;
}

// match: 0x01088AA0
bool Asura_TCPSocket_Listener::SendToAllExcept(unsigned short usMsgID, unsigned short usMsgBodySize, const void *pMsgBody, Asura_ReliableConnectionID xConnectionID)
{
    ASURA_ASSERT(m_xSocketHandle != INVALID_SOCKET, "Invalid socket");
    bool bSuccess = true;
    for (unsigned int u = 0; u < m_uNumConnections; ++u) {
        Asura_TCPSocket_Connection *pxConnection = m_apxConnections[u];
        if (pxConnection != NULL && pxConnection->IsConnected() && pxConnection->GetID() != xConnectionID) {
            bSuccess &= pxConnection->SendMessageA(usMsgID, usMsgBodySize, pMsgBody);


            ASURA_ASSERTF(bSuccess, "Failed to send data on connection ID %i", pxConnection->GetIDAsInt());
        }
    }
    return bSuccess;
}
// match: 0x01088D40
bool Asura_TCPSocket_Listener::SendMessageA(Asura_ReliableConnectionID xConnectionID, unsigned short usMsgID, unsigned short usMsgBodySize, const void *pMsgBody)
{
    ASURA_ASSERT(m_xSocketHandle != INVALID_SOCKET, "Invalid socket");
    Asura_TCPSocket_Connection *pxConnection = GetConnection(xConnectionID);

    ASURA_ASSERT(pxConnection, "No connection for given address");
    if (pxConnection != NULL) {
        return pxConnection->SendMessageA(usMsgID, usMsgBodySize, pMsgBody);
    }
    return false;
}

// match: 0x01088E80
Asura_TCPSocket_Connection *Asura_TCPSocket_Listener::GetConnection(Asura_ReliableConnectionID xID)
{
    for (unsigned int u = 0; u < m_uNumConnections; ++u) {
        Asura_TCPSocket_Connection *pxConnection = m_apxConnections[u];


        ASURA_ASSERT(pxConnection, "No connection");
        if (pxConnection != NULL && pxConnection->GetID() == xID) {
            return pxConnection;
        }
    }
    return NULL;
}


// match: 0x01088FA0
Asura_TCPSocket_Connection *Asura_TCPSocket_Listener::GetConnection(CSteamID xSteamID)
{
    ASURA_ASSERT(xSteamID.IsValid(), "Not a valid steam ID to search with");
    for (unsigned int u = 0; u < m_uNumConnections; ++u) {
        Asura_TCPSocket_Connection *pxConnection = m_apxConnections[u];


        ASURA_ASSERT(pxConnection, "No connection");
        if (pxConnection != NULL && pxConnection->GetRemoteSteamID() == xSteamID) {
            return pxConnection;
        }
    }
    return NULL;
}

// match: 0x01089330
// stop: PCH winsock.h emits direct calls, target uses WS2_32 imports with _RTC_CheckEsp
void Asura_TCPSocket_Listener::Update()
{
    ASURA_ASSERT(m_xSocketHandle != INVALID_SOCKET, "Invalid socket");
    fd_set xFDSet;
    FD_ZERO(&xFDSet);
    FD_SET(m_xSocketHandle, &xFDSet);
    timeval timeout;
    timeout.tv_sec = 0;
    timeout.tv_usec = 0;
    int iSelectResult = 0;
    do {
        iSelectResult = select(0, &xFDSet, NULL, NULL, &timeout);
        if (iSelectResult > 0) {
            if (m_uNumConnections < 32) {
                Asura_TCPSocket_Connection *pxConnection = m_apxConnections[m_uNumConnections];
                ASURA_ASSERT(pxConnection, "No connection");
                if (pxConnection != NULL) {
                    if (pxConnection->Accept(*this, s_xNextConnectionID++)) {
                        ++m_uNumConnections;
                    }
                }
            } else {
                Asura_TCP_AddressUnion xSockAddr;
                int xAddressSize = sizeof(xSockAddr);
                SOCKET xSocketHandle = accept(m_xSocketHandle, &xSockAddr.xSockAddr, &xAddressSize);
                closesocket(xSocketHandle);
                Asura_NetAddress xAddress;
                xAddress = xSockAddr.xSockAddrIn.sin_addr.s_addr;
                if (GetLoggingLevel() >= ASURA_TCP_LOG_ERRORS) {
                    __Asura_LogfileOutput(szASURA_TCP_LOGFILE, "rejected new connection from %s: already maxed out\n", Asura_NetworkUtilities::GetStringFromAddress(xAddress, 0));
                }
            }
        }
    } while (iSelectResult > 0);

    if (iSelectResult < 0) {
        int iLastError = WSAGetLastError();
        ASURA_ASSERTF(false, "TCP Listener: Error %d calling select", iLastError);
    }

    for (unsigned int u = m_uNumConnections; u-- > 0;) {
        Asura_TCPSocket_Connection *pxConnection = m_apxConnections[u];
        ASURA_ASSERT(pxConnection, "No connection");
        if (pxConnection != NULL) {
            pxConnection->Update();
            if (!pxConnection->IsActive()) {
                if (GetLoggingLevel() >= ASURA_TCP_LOG_EVENTS) {
                    __Asura_LogfileOutput(szASURA_TCP_LOGFILE, "closing connection %u (no longer active)\n", pxConnection->GetIDAsInt());
                }
                --m_uNumConnections;
                Asura_TCPSocket_Connection *pxTemp = m_apxConnections[m_uNumConnections];
                m_apxConnections[m_uNumConnections] = m_apxConnections[u];
                m_apxConnections[u] = pxTemp;
            }
        }
    }
    UpdateSuspectList();
}





























// match: 0x01089B00
void Asura_TCPSocket_Listener::Close()
{
    ASURA_ASSERT(IsActive(), "Close() called on inactive socket");
    while (m_uNumConnections != 0) {
        --m_uNumConnections;
        m_apxConnections[m_uNumConnections]->Disconnect(true, ASURA_TCP_DISCONNECT_SHUTDOWN);
    }
    CloseSocket();
    m_bActive = false;
}



// match: 0x01089C10
void Asura_TCPSocket_Listener::Disconnect(Asura_ReliableConnectionID xConnectionID, ASURA_TCP_DISCONNECT_REASON eReason)
{
    Asura_TCPSocket_Connection *pxConnection = GetConnection(xConnectionID);
    ASURA_ASSERT(pxConnection, "No connection with that ID");
    if (pxConnection != NULL) {
        if (GetLoggingLevel() >= ASURA_TCP_LOG_EVENTS) {
            __Asura_LogfileOutput(szASURA_TCP_LOGFILE, "Disconnect connection %u, reason %u\n", xConnectionID.AsInt(), eReason);
        }
        pxConnection->Disconnect(false, eReason);
    }
}
// match: 0x01089D20
// stop: PCH winsock.h emits direct calls, target uses WS2_32 imports with _RTC_CheckEsp
unsigned short Asura_TCPSocket_Listener::GetListenPort() const
{
    if (m_xSocketHandle == INVALID_SOCKET) {
        return 0;
    }
    Asura_TCP_AddressUnion xSockAddr;
    int iAddressSize = sizeof(xSockAddr);
    int iRet = getsockname(m_xSocketHandle, &xSockAddr.xSockAddr, &iAddressSize);
    if (iRet < 0) {
        ASURA_ASSERTF(false, "getsockname() failed (0x%x)", WSAGetLastError());
        return 0;
    }
    return ntohs(xSockAddr.xSockAddrIn.sin_port);
}

// match: 0x01089EE0
void Asura_TCPSocket_Listener::AddStrike(const unsigned int uAddress)
{
    Asura_NetAddress xAddress;
    xAddress = uAddress;
    __Asura_OutputToDebugger("Added a suspicious connection strike for %s\n", Asura_NetTransport_System::GetStringFromAddress(xAddress, 0));
    Asura_List_It<SuspiciousConnection> xIter(m_xSuspects);
    while (!xIter.Done()) {
        SuspiciousConnection *pxConnection = xIter.GetCurrent();
        if (pxConnection != NULL && pxConnection->m_uAddress == uAddress) {
            ++pxConnection->m_uStrikes;
            pxConnection->m_uLastStrikeTime = Asura_Timers::GetMSecsSinceStart_Continuous();
            return;
        }
        xIter.Next();
    }









    SuspiciousConnection *pxConnection = new SuspiciousConnection;
    if (pxConnection != NULL) {
        pxConnection->m_uLastStrikeTime = Asura_Timers::GetMSecsSinceStart_Continuous();
        pxConnection->m_uStrikes = 1;
        pxConnection->m_uAddress = uAddress;
        m_xSuspects.AddToList(pxConnection, true);
    }
}



// match: 0x0108A0C0
bool Asura_TCPSocket_Listener::AddressIsBanned(const unsigned int uAddress)
{
    Asura_List_It<SuspiciousConnection> xIter(m_xSuspects);
    while (!xIter.Done()) {
        SuspiciousConnection *pxConnection = xIter.GetCurrent();
        if (pxConnection != NULL && pxConnection->m_uAddress == uAddress) {
            return pxConnection->m_uStrikes >= 3;
        }
    }
    return false;
}




// match: 0x0108A1A0
void Asura_TCPSocket_Listener::UpdateSuspectList()
{
    if (Asura_Timers::GetMSecsSinceStart_Continuous() - m_uLastSuspectListCheck > 120000) {
        m_uLastSuspectListCheck = Asura_Timers::GetMSecsSinceStart_Continuous();
        Asura_List_ReverseIt<SuspiciousConnection> xIter(m_xSuspects);
        while (!xIter.Done()) {
            SuspiciousConnection *pxConnection = xIter.GetCurrent();
            if (pxConnection != NULL && pxConnection->m_uStrikes >= 3 && Asura_Timers::GetMSecsSinceStart_Continuous() - pxConnection->m_uLastStrikeTime > 600000) {
                xIter.DeleteCurrent();
                delete pxConnection;
            } else {
                xIter.Next();
            }
        }
    }
}








// match: 0x0108A2F0
Asura_TCPSocket_Connection::Asura_TCPSocket_Connection(
    void (__cdecl *pfnCallback)(Asura_ReliableConnectionID, unsigned short, unsigned short, const char *, void *),
    void (__cdecl *pfnInitialDataCallback)(Asura_ReliableConnectionID, void *),
    int (__cdecl *pfnConnectionCallback)(Asura_ReliableConnectionID, unsigned short, const char *, void *),
    void (__cdecl *pfnDisconnectionCallback)(Asura_ReliableConnectionID, ASURA_TCP_DISCONNECT_REASON, void *),
    int iType,
    int iProtocol,
    Asura_TCPSocket_Listener *pxListener)
    : Asura_TCPSocket(iType, iProtocol)
    , m_pfnMessageCallback(pfnCallback)
    , m_pfnInitialDataCallback(pfnInitialDataCallback)
    , m_pfnConnectionCallback(pfnConnectionCallback)
    , m_pfnDisconnectionCallback(pfnDisconnectionCallback)
    , m_uRemoteAddress(0)
    , m_usRemotePort(0)
    , m_eState(STATE_DISCONNECTED)
    , m_uTimeOfLastSend(0)
    , m_uTimeOfLastRecv(0)
    , m_uFrameNumberOfLastRecv(0)
    , m_xIncomingDataBuffer(0, ASURA_ALIGN_8_BYTE)
    , m_bWaitingForMessageBody(false)
    , m_usConnectionDataSize(0)
    , m_pConnectionData(NULL)
    , m_pCallbackUserData(NULL)
    , m_pxListener(pxListener)
{
    m_xIncomingDataBuffer.Create(2048, ASURA_ALIGN_8_BYTE);
    Asura_Mem::Set(&m_xCurrentMessageHeader, 0, sizeof(m_xCurrentMessageHeader));
}
// match: 0x0108A570
Asura_TCPSocket_Connection::~Asura_TCPSocket_Connection()
{
    m_xIncomingDataBuffer.Destroy();
    Asura_Deallocate(m_pConnectionData, __FILE__, __LINE__);
}
// match: 0x0108A610
// stop: PCH winsock.h emits direct calls, target uses WS2_32 imports with _RTC_CheckEsp
void Asura_TCPSocket_Connection::Update()
{
    ASURA_ASSERT(IsActive(), "Should not be updating connection if not connected");
    ASURA_ASSERT(m_xSocketHandle != INVALID_SOCKET, "Invalid socket");
    if (m_xSocketHandle == INVALID_SOCKET) {
        return;
    }
    switch (m_eState) {
    case STATE_CONNECTING:
        {
            timeval xTimeout;
            xTimeout.tv_sec = 0;
            xTimeout.tv_usec = 0;
            fd_set xWriteFDSet;
            FD_ZERO(&xWriteFDSet);
            FD_SET(m_xSocketHandle, &xWriteFDSet);
            fd_set xExceptFDSet;
            FD_ZERO(&xExceptFDSet);
            FD_SET(m_xSocketHandle, &xExceptFDSet);
            int iRet = select(0, NULL, &xWriteFDSet, &xExceptFDSet, &xTimeout);
            if (iRet < 0) {
                int iLastError = WSAGetLastError();
                ASURA_ASSERTF(false, "TCP Connection: Error %d calling select", iLastError);
            }
            if (iRet > 0) {
                if (FD_ISSET(m_xSocketHandle, &xExceptFDSet)) {
                    Asura_Deallocate(m_pConnectionData, __FILE__, __LINE__);
                    m_pConnectionData = NULL;
                    m_usConnectionDataSize = 0;
                    Disconnect(true, ASURA_TCP_DISCONNECT_CONNECTION_TIMEOUT);
                } else if (FD_ISSET(m_xSocketHandle, &xWriteFDSet)) {
                    m_eState = STATE_REQUESTING;
                    ASURA_ASSERT(m_usConnectionDataSize && m_pConnectionData, "no connection data?");
                    SendMessageA(ASURA_TCP_MESSAGE_CONNECT_REQUEST, m_usConnectionDataSize, m_pConnectionData);
                    Asura_Deallocate(m_pConnectionData, __FILE__, __LINE__);
                    m_pConnectionData = NULL;
                    m_usConnectionDataSize = 0;
                }
            }
        }
        return;
    case STATE_DISCONNECTING:
        {
            const unsigned int uCurTicks = Asura_Timers::GetMSecsSinceStart();
            const unsigned int uTimeToDisconnect = m_uTimeOfLastRecv + 15000;
            if (uCurTicks > uTimeToDisconnect && m_uTimeOfLastRecv < uTimeToDisconnect) {
                if (Asura_Timers::GetFrameNumber() > m_uFrameNumberOfLastRecv + 100) {
                    Disconnect(true, ASURA_TCP_DISCONNECT_SHUTDOWN);
                }
            }
        }
        break;
    default:
        break;
    }
    UpdateKeepAlive();
    UpdateIncomingData();
    HandleMessages();
}























// match: 0x0108AC30
// stop: PCH winsock.h emits direct calls, target uses WS2_32 imports with _RTC_CheckEsp
void Asura_TCPSocket_Connection::UpdateIncomingData()
{
    if (m_eState == STATE_DISCONNECTED) {
        return;
    }
    timeval xTimeout;
    xTimeout.tv_sec = 0;
    xTimeout.tv_usec = 0;
    fd_set xFDSet;
    FD_ZERO(&xFDSet);
    FD_SET(m_xSocketHandle, &xFDSet);
    while (select(0, &xFDSet, NULL, NULL, &xTimeout) > 0) {
        m_uTimeOfLastRecv = Asura_Timers::GetMSecsSinceStart();
        m_uFrameNumberOfLastRecv = Asura_Timers::GetFrameNumber();
        char acTempBuffer[1024];
        unsigned int uMaxToReceive = m_bWaitingForMessageBody ? uASURA_TCP_SOCKET_MAX_MESSAGE_SIZE : sizeof(Asura_TCP_MessageHeader);
        const int iBytesReceived = recv(m_xSocketHandle, acTempBuffer, uMaxToReceive, 0);
        if (iBytesReceived > 0) {
            Asura_NetAddress xAddress;
            xAddress = m_uRemoteAddress;
            Asura_ReliableSocket_Info::RecordData(xAddress, iBytesReceived, Asura_ReliableSocket_Info::DIRECTION_RECV);
        }
        if (iBytesReceived > static_cast<int>(m_xIncomingDataBuffer.GetUnusedSpace())) {
            HandleMessages();
            if (iBytesReceived > static_cast<int>(m_xIncomingDataBuffer.GetUnusedSpace())) {
                ASURA_ASSERT(false, "Disconnecting due to buffer overflow");
                Disconnect(false, ASURA_TCP_DISCONNECT_BUFFER_FULL);
            }
        } else if (iBytesReceived == 0) {
            Disconnect(true, ASURA_TCP_DISCONNECT_SHUTDOWN);
            return;
        } else if (iBytesReceived == SOCKET_ERROR) {
            int iLastError = WSAGetLastError();
            if (iLastError == WSAECONNRESET) {
                Disconnect(true, ASURA_TCP_DISCONNECT_SHUTDOWN);
            } else if (iLastError == WSAETIMEDOUT) {
                Disconnect(true, ASURA_TCP_DISCONNECT_CONNECTION_TIMEOUT);
            } else {
                ASURA_ASSERTF(false, "TCP connection closed with error: %i", iLastError);
                Disconnect(true, ASURA_TCP_DISCONNECT_SOCKET_ERROR);
            }
            return;
        } else {
            ASURA_ASSERTF(iBytesReceived > 0, "Bad return value from recv(): %i", iBytesReceived);
            const unsigned int uBytesWritten = m_xIncomingDataBuffer.Write(acTempBuffer, iBytesReceived, true);
            ASURA_ASSERT(static_cast<int>(uBytesWritten) == iBytesReceived, "Did not write expected number of bytes");
            HandleMessages();
        }
    }
}






































// match: 0x0108B1E0
void Asura_TCPSocket_Connection::UpdateKeepAlive()
{
    if (m_eState == STATE_CONNECTED) {
        const unsigned int uCurTicks = Asura_Timers::GetMSecsSinceStart();
        const unsigned int uNextKeepAlive = m_uTimeOfLastSend + 5000;
        if (uCurTicks > uNextKeepAlive && m_uTimeOfLastSend < uNextKeepAlive) {
            SendMessageA(ASURA_TCP_MESSAGE_KEEP_ALIVE, 0, NULL);
        }
        if (Asura_NetTransport_System::CanConnectionsTimeOut()) {
            const unsigned int uTimeToDisconnect = m_uTimeOfLastRecv + Asura_NetTransport_System::GetConnectionsTimeOutLimit();
            if (uCurTicks > uTimeToDisconnect && m_uTimeOfLastRecv < uTimeToDisconnect) {
                if (Asura_Timers::GetFrameNumber() > m_uFrameNumberOfLastRecv + 100) {
                    Disconnect(true, ASURA_TCP_DISCONNECT_CONNECTION_TIMEOUT);
                }
            }
        }
    }
}









// match: 0x0108B2E0
void Asura_TCPSocket_Connection::HandleMessages()
{
    while (true && m_eState != STATE_DISCONNECTED) {
        const unsigned int uDataAvailable = m_xIncomingDataBuffer.GetCount();
        if (uDataAvailable == 0) {
            return;
        }
        if (m_bWaitingForMessageBody) {
            const unsigned short usDataSize = m_xCurrentMessageHeader.m_usDataSize;
            if (uDataAvailable >= usDataSize) {






                char *pcMessageData = new char[usDataSize];
                m_xIncomingDataBuffer.Read(pcMessageData, usDataSize);
                const unsigned int uCheckSum = Asura_GetHashID_Binary(pcMessageData, usDataSize);



                ASURA_ASSERT(uCheckSum == m_xCurrentMessageHeader.m_uCheckSum, "Checksum does not match");
                if (uCheckSum == m_xCurrentMessageHeader.m_uCheckSum) {
                    HandleMessage(m_xCurrentMessageHeader.m_usMessageID, usDataSize, pcMessageData);
                } else {
                    if (m_pxListener != NULL) {
                        m_pxListener->AddStrike(m_uRemoteAddress);
                    }
                    Disconnect(true, ASURA_TCP_DISCONNECT_MESSAGE_CHECKSUM_ERROR);
                }
                m_bWaitingForMessageBody = false;
                delete[] pcMessageData;
            } else {
                return;
            }
        } else {
            if (uDataAvailable >= sizeof(m_xCurrentMessageHeader)) {
                m_xIncomingDataBuffer.Read(static_cast<char *>(static_cast<void *>(&m_xCurrentMessageHeader)), sizeof(m_xCurrentMessageHeader));
                if (m_xCurrentMessageHeader.m_usDataSize != 0) {
                    if (m_xCurrentMessageHeader.m_usDataSize > uASURA_TCP_SOCKET_MAX_MESSAGE_SIZE) {
                        if (m_pxListener != NULL) {
                            m_pxListener->AddStrike(m_uRemoteAddress);
                        }
                        Disconnect(true, ASURA_TCP_DISCONNECT_SOCKET_ERROR);
                        return;
                    }
                    m_bWaitingForMessageBody = true;
                } else {
                    HandleMessage(m_xCurrentMessageHeader.m_usMessageID, 0, NULL);
                }
            } else {
                return;
            }
        }
    }
}
























// match: 0x0108B5A0
// stop: CRC relocation symbol numbering in switch (ucIgnore scopes; bytes and referents identical)
void Asura_TCPSocket_Connection::HandleMessage(unsigned short usMsgID, unsigned short usMsgBodySize, const char *pcMsgBody)
{
    if (usMsgID >= ASURA_TCP_MESSAGE_FIRST_RESERVED_ID) {
        switch (usMsgID) {
        case ASURA_TCP_MESSAGE_CONNECT_REQUEST:
            {
                if (m_eState != STATE_AWAITING_REQUEST) {




                    ASURA_ASSERT(false, "Got a message that is not valid for this reliable socket state");
                    if (m_pxListener != NULL) {
                        m_pxListener->AddStrike(m_uRemoteAddress);
                    }
                    Disconnect(true, ASURA_TCP_DISCONNECT_CONNECTION_REJECTED);
                    return;
                }




                ASURA_ASSERT(m_pfnConnectionCallback, "No connection callback");
                const unsigned int *puVersion = static_cast<const unsigned int *>(static_cast<const void *>(pcMsgBody));
                ASURA_TCP_DISCONNECT_REASON eResponse = ASURA_TCP_DISCONNECT_SOCKET_ERROR;
                if (!puVersion || (usMsgBodySize < sizeof(unsigned int)) || (*puVersion != Asura_NetTransport_System::Project_GetVersionID())) {
                    eResponse = ASURA_TCP_DISCONNECT_WRONG_VERSION;
                } else if (m_pfnConnectionCallback != NULL) {
                    eResponse = static_cast<ASURA_TCP_DISCONNECT_REASON>(m_pfnConnectionCallback(m_xID, usMsgBodySize - sizeof(unsigned int), pcMsgBody + sizeof(unsigned int), m_pCallbackUserData));
                }
                if (eResponse == ASURA_TCP_DISCONNECT_NOT_DISCONNECTED) {
                    if (SendMessageA(ASURA_TCP_MESSAGE_CONNECT_CONFIRM, 0, NULL)) {
                        m_eState = STATE_CONNECTED;
                        if (m_pfnInitialDataCallback != NULL) {
                            m_pfnInitialDataCallback(m_xID, m_pCallbackUserData);
                        }
                    }
                } else {
                    Disconnect(false, eResponse);
                }
            }
            break;
        case ASURA_TCP_MESSAGE_CONNECT_CONFIRM:
            if (m_eState != STATE_REQUESTING) {


















                ASURA_ASSERT(false, "Got a message that is not valid for this reliable socket state");
                if (m_pxListener != NULL) {
                    m_pxListener->AddStrike(m_uRemoteAddress);
                }
                Disconnect(true, ASURA_TCP_DISCONNECT_CONNECTION_REJECTED);
            }
            m_eState = STATE_CONNECTED;
            break;
        case ASURA_TCP_MESSAGE_DISCONNECT:
            {
                const ASURA_TCP_DISCONNECT_REASON *peReason = Asura_ReliableSocket_CheckAndExtractData<ASURA_TCP_DISCONNECT_REASON>(pcMsgBody, usMsgBodySize);
                Disconnect(true, peReason != NULL ? *peReason : ASURA_TCP_DISCONNECT_UNKNOWN);
            }
            break;
        default:
            break;
        }
    } else {
        Asura_ReliableSocket_Info::RecordMessageDetails(usMsgID, usMsgBodySize, Asura_ReliableSocket_Info::DIRECTION_RECV);










        ASURA_ASSERT(IsConnected() || (m_eState == STATE_DISCONNECTING), "Trying to handle a message when not connected");
        if (IsConnected()) {

            ASURA_ASSERT(m_pfnMessageCallback, "No message callback");
            if (m_pfnMessageCallback != NULL) {
                m_pfnMessageCallback(m_xID, usMsgID, usMsgBodySize, pcMsgBody, m_pCallbackUserData);
            }
        } else if (m_eState != STATE_DISCONNECTING) {



            ASURA_ASSERT(false, "Got a message that is not valid for this reliable socket state");
            if (m_pxListener != NULL) {
                m_pxListener->AddStrike(m_uRemoteAddress);
            }
            Disconnect(true, ASURA_TCP_DISCONNECT_CONNECTION_REJECTED);
        }
    }
}




// match: 0x0108BB50
bool Asura_TCPSocket_Connection::SendMessageA(unsigned short usMsgID, unsigned short usMsgBodySize, const void *pMsgBody)
{
    ASURA_ASSERT(usMsgBodySize <= uASURA_TCP_SOCKET_MAX_MESSAGE_SIZE, "message too big, closing connection");
    if (usMsgBodySize > uASURA_TCP_SOCKET_MAX_MESSAGE_SIZE) {
        Disconnect(true, ASURA_TCP_DISCONNECT_MESSAGE_TOO_BIG);
        return false;
    }
    if (usMsgID < ASURA_TCP_MESSAGE_FIRST_RESERVED_ID) {
        Asura_ReliableSocket_Info::RecordMessageDetails(usMsgID, usMsgBodySize, Asura_ReliableSocket_Info::DIRECTION_SEND);
    }




    ASURA_ASSERT(IsConnected() || (usMsgID >= ASURA_TCP_MESSAGE_FIRST_RESERVED_ID), "Trying to send data when not connected");
    if (IsConnected() || usMsgID >= ASURA_TCP_MESSAGE_FIRST_RESERVED_ID) {
        Asura_TCP_MessageHeader xHeader;
        xHeader.m_usMessageID = usMsgID;
        xHeader.m_usDataSize = usMsgBodySize;
        xHeader.m_uCheckSum = Asura_GetHashID_Binary(pMsgBody, usMsgBodySize);
        if (Send(&xHeader, sizeof(xHeader))) {
            return usMsgBodySize ? Send(pMsgBody, usMsgBodySize) : true;
        }
    }
    Disconnect(true, ASURA_TCP_DISCONNECT_SOCKET_ERROR);
    return false;
}


// match: 0x0108BDB0
// stop: PCH winsock.h emits direct calls, target uses WS2_32 imports with _RTC_CheckEsp
bool Asura_TCPSocket_Connection::Connect(unsigned int uAddress, const Asura_NetPort &xPort, unsigned short usConnectionDataSize, const void *pConnectionData)
{
    CreateSocket();
    m_uRemoteAddress = uAddress;
    m_usRemotePort = xPort.GetPort();
    Asura_NetAddress xAddress;
    xAddress = m_uRemoteAddress;
    Asura_ReliableSocket_Info::RegisterMachine(xAddress);
    Asura_TCP_AddressUnion xSockAddr;
    InitialiseSockAddr(xSockAddr.xSockAddrIn, uAddress, xPort);
    const int iConnectResult = connect(m_xSocketHandle, &xSockAddr.xSockAddr, sizeof(xSockAddr.xSockAddr));
    const int iLastError = WSAGetLastError();
    ASURA_ASSERTF(iConnectResult >= 0 || iLastError == WSAEWOULDBLOCK || iLastError == WSAEINPROGRESS, "connect() returned an error: %i", iLastError);
    if (iConnectResult < 0 && iLastError != WSAEWOULDBLOCK && iLastError != WSAEINPROGRESS) {
        if (GetLoggingLevel() >= ASURA_TCP_LOG_ERRORS) {
            __Asura_LogfileOutput(szASURA_TCP_LOGFILE, "connect() failed: 0x%08x\n", iLastError);
        }
        Disconnect(true, ASURA_TCP_DISCONNECT_SOCKET_ERROR);
        return false;
    }
    m_xID.Invalidate();
    m_eState = STATE_CONNECTING;
    m_usConnectionDataSize = static_cast<unsigned short>(usConnectionDataSize + sizeof(unsigned int));
    m_pConnectionData = Asura_Allocate(m_usConnectionDataSize, __FILE__, __LINE__, 0);
    unsigned int *puVersion = static_cast<unsigned int *>(m_pConnectionData);
    *puVersion = Asura_NetTransport_System::Project_GetVersionID();
    Asura_Mem::Copy(puVersion + 1, pConnectionData, usConnectionDataSize);
    m_xIncomingDataBuffer.Reset();
    m_bWaitingForMessageBody = false;
    return true;
}












// match: 0x0108C0B0
// stop: PCH winsock.h emits direct calls, target uses WS2_32 imports with _RTC_CheckEsp
bool Asura_TCPSocket_Connection::Accept(Asura_TCPSocket_Listener &xListenerSocket, Asura_ReliableConnectionID xID)
{
    Asura_TCP_AddressUnion xSockAddr;
    int xAddressSize = sizeof(xSockAddr);
    m_xID = xID;
    m_xSocketHandle = accept(xListenerSocket.GetSocket(), &xSockAddr.xSockAddr, &xAddressSize);
    ASURA_ASSERT(m_xSocketHandle != INVALID_SOCKET, "Invalid socket");
    m_eState = STATE_AWAITING_REQUEST;
    bool bOK = (m_xSocketHandle != INVALID_SOCKET);
    if (bOK) {
        if (m_pxListener != NULL && m_pxListener->AddressIsBanned(xSockAddr.xSockAddrIn.sin_addr.s_addr)) {
            Asura_NetAddress xAddress;
            xAddress = xSockAddr.xSockAddrIn.sin_addr.s_addr;
            if (GetLoggingLevel() >= ASURA_TCP_LOG_ERRORS) {
                __Asura_LogfileOutput(szASURA_TCP_LOGFILE, "rejected connection from %s: address is banned\n", Asura_NetworkUtilities::GetStringFromAddress(xAddress, 0));
            }
            bOK = false;
            CloseSocket();
        } else {
            m_uRemoteAddress = xSockAddr.xSockAddrIn.sin_addr.s_addr;
            m_usRemotePort = xSockAddr.xSockAddrIn.sin_port;
            Asura_NetAddress xRemoteAddress;
            xRemoteAddress = m_uRemoteAddress;
            if (GetLoggingLevel() >= ASURA_TCP_LOG_EVENTS) {
                __Asura_LogfileOutput(szASURA_TCP_LOGFILE, "accepted new connection (%u) from %s\n", m_xID.AsInt(), Asura_NetworkUtilities::GetStringFromAddress(xRemoteAddress, 0));
            }
            Asura_ReliableSocket_Info::RegisterMachine(xRemoteAddress);
        }
    } else {
        Asura_NetAddress xAddress;
        xAddress = xSockAddr.xSockAddrIn.sin_addr.s_addr;
        if (GetLoggingLevel() >= ASURA_TCP_LOG_ERRORS) {
            __Asura_LogfileOutput(szASURA_TCP_LOGFILE, "rejected connection from %s: accept failed\n", Asura_NetworkUtilities::GetStringFromAddress(xAddress, 0));
        }
    }
    return bOK;
}

















// match: 0x0108C4C0
// stop: PCH winsock.h emits direct calls, target uses WS2_32 imports with _RTC_CheckEsp
bool Asura_TCPSocket_Connection::Send(const void *pData, unsigned int uBytes)
{
    ASURA_ASSERT(m_xSocketHandle != INVALID_SOCKET, "Invalid socket");
    const int iBytesSent = send(m_xSocketHandle, static_cast<const char *>(pData), uBytes, 0);
    Asura_NetAddress xRemoteAddress;
    xRemoteAddress = m_uRemoteAddress;
    Asura_ReliableSocket_Info::RecordData(xRemoteAddress, uBytes, Asura_ReliableSocket_Info::DIRECTION_SEND);
    ASURA_ASSERTF(iBytesSent > 0, "Failed to send data. Error code: %i", WSAGetLastError());
    m_uTimeOfLastSend = Asura_Timers::GetMSecsSinceStart();
    return iBytesSent == static_cast<int>(uBytes);
}




// match: 0x0108C6B0
bool Asura_TCPSocket_Connection::GetIncomingData(char *pcBuffer, unsigned int uNumBytes)
{
    ASURA_ASSERT(uNumBytes <= m_xIncomingDataBuffer.GetCount(), "Requested more data than we have available");
    const unsigned int uBytesRead = m_xIncomingDataBuffer.Read(pcBuffer, uNumBytes);
    return uBytesRead == uNumBytes;
}
// match: 0x0108C790
void Asura_TCPSocket_Connection::Disconnect(bool bImmediate, ASURA_TCP_DISCONNECT_REASON eReason)
{
    ASURA_ASSERT(m_eState != STATE_DISCONNECTED, "Trying to disconnect or start disconnecting when already disconnected");
    if (m_eState != STATE_DISCONNECTED) {
        if (bImmediate) {
            m_xIncomingDataBuffer.Reset();
            m_bWaitingForMessageBody = false;
            Asura_NetAddress xAddress;
            xAddress = m_uRemoteAddress;
            Asura_ReliableSocket_Info::UnregisterMachine(xAddress);
            CloseSocket();
            m_eState = STATE_DISCONNECTED;
            m_uRemoteAddress = 0;
            m_usRemotePort = 0;
            if (m_pfnDisconnectionCallback != NULL) {
                m_pfnDisconnectionCallback(m_xID, eReason, m_pCallbackUserData);
            }
        } else {










            ASURA_ASSERT(m_eState != STATE_DISCONNECTING, "Trying to start disconnecting while already disconnecting");
            if (m_eState != STATE_DISCONNECTING) {
                if (SendMessageA(ASURA_TCP_MESSAGE_DISCONNECT, sizeof(eReason), &eReason)) {
                    m_eState = STATE_DISCONNECTING;
                }
            }
        }
    }
}
