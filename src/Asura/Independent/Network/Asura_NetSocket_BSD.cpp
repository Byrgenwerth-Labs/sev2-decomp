#include "Network/Asura_NetSocket_BSD.h"
#include "Network/Asura_NetworkUtilities.h"
#include "Network/Asura_InternetSimulation.h"
#include "Core/Asura_CommandLine.h"
#include "Main/Asura_PC-CLI_Manager.h"

#define ASURA_NETSOCKET_IS_ERROR_CODE(x) ((x) == SOCKET_ERROR)
#define ASURA_NETSOCKET_FIRST_DYNAMIC_PORT 27015
#define ASURA_NETSOCKET_MAX_DYNAMIC_PORTS 8
#define ASURA_RECEIVE_BUFFER_SIZE 8192

union Asura_NetSocket_BSD_AddressUnion {
    sockaddr_in xSockAddrIn;
    sockaddr xSockAddr;
};






























// match: 0x01067B60
// stop: PCH winsock.h emits direct calls, target uses WSOCK32 imports with _RTC_CheckEsp (socket, WSAGetLastError, inet_addr, htons, bind, closesocket, getsockname, ntohs).
bool Asura_NetSocket_BSD::API_Bind(Asura_NetAddress xInAddress, unsigned short &usPort)
{
    Asura_NetSocket_BSD_AddressUnion xAddress;
    int iLength;
    bool bAllowPortScan = false;
    if (!usPort) {
        usPort = static_cast<unsigned short>(Asura_NetworkUtilities::GetNetSocketDefaultPort());
        ASURA_ASSERT(usPort < ASURA_NETSOCKET_FIRST_DYNAMIC_PORT, "first dynamic port must be higher than default port");
        bAllowPortScan = true;
    }

    int iErrorCode;
    do {
        iErrorCode = 0;
        m_xAddress = xInAddress;
        m_usPort = usPort;
        m_xSocket = INVALID_SOCKET;
        m_bCloseRequested = false;
        m_bError = false;
        m_bConnected = false;

        m_xSocket = socket(AF_INET, m_iType, m_iProtocol);
        if (m_xSocket == INVALID_SOCKET) {
            iErrorCode = WSAGetLastError();
            switch (iErrorCode) {
            case WSAENETDOWN:
                ASURA_ASSERT(0, "Failed to create socket: WSAENETDOWN");
                break;
            case WSAEAFNOSUPPORT:
                ASURA_ASSERT(0, "Failed to create socket: WSAEAFNOSUPPORT");
                break;
            case WSAENOBUFS:
                ASURA_ASSERT(0, "Failed to create socket: WSAENOBUFS");
                break;
            case WSAEPROTONOSUPPORT:
                ASURA_ASSERT(0, "Failed to create socket: WSAEPROTONOSUPPORT");
                break;
            default:
                ASURA_ASSERT(0, "Failed to create socket: Unknown error");
                break;
            }
            return false;
        }

        unsigned int uIP = INADDR_ANY;
        {
            char acIP[32];
            if (Asura_CommandLine::GetStringArgument("ip", acIP, sizeof(acIP))) {
                uIP = inet_addr(acIP);
            } else if (Asura_PCCLI_Manager::GetIPToBindTo(acIP, sizeof(acIP))) {
                uIP = inet_addr(acIP);
            }
        }

        Asura_Mem::Set(&xAddress, 0, sizeof(xAddress));
        xAddress.xSockAddrIn.sin_family = AF_INET;
        xAddress.xSockAddrIn.sin_addr.s_addr = uIP;
        xAddress.xSockAddrIn.sin_port = htons(usPort);

        int iRet = bind(m_xSocket, &xAddress.xSockAddr, sizeof(xAddress.xSockAddr));
        if (iRet == SOCKET_ERROR) {
            iErrorCode = WSAGetLastError();
            switch (iErrorCode) {
            case WSAEADDRINUSE:
                break;
            case WSAENETDOWN:
                ASURA_ASSERT(0, "Failed to create socket: WSAENETDOWN");
                break;
            case WSAEAFNOSUPPORT:
                ASURA_ASSERT(0, "Failed to create socket: WSAEAFNOSUPPORT");
                break;
            case WSAENOBUFS:
                ASURA_ASSERT(0, "Failed to create socket: WSAENOBUFS");
                break;
            case WSAEPROTONOSUPPORT:
                ASURA_ASSERT(0, "Failed to create socket: WSAEPROTONOSUPPORT");
                break;
            default:
                ASURA_ASSERT(0, "Failed to create socket: Unknown error");
                break;
            }
            ASURA_ASSERT(iErrorCode == WSAEADDRINUSE, "Failed to bind socket.");
            closesocket(m_xSocket);
            m_xSocket = INVALID_SOCKET;
            if (!bAllowPortScan || usPort >= (ASURA_NETSOCKET_FIRST_DYNAMIC_PORT + ASURA_NETSOCKET_MAX_DYNAMIC_PORTS) || iErrorCode != WSAEADDRINUSE) {
                ASURA_ASSERTF(usPort < (ASURA_NETSOCKET_FIRST_DYNAMIC_PORT + ASURA_NETSOCKET_MAX_DYNAMIC_PORTS), "Ran out of dynamic ports to bind the NetSocket to, consider increasing ASURA_NETSOCKET_MAX_DYNAMIC_PORTS (current value %d)", ASURA_NETSOCKET_MAX_DYNAMIC_PORTS);
                return false;
            }
            if (usPort == Asura_NetworkUtilities::GetNetSocketDefaultPort()) {
                usPort = ASURA_NETSOCKET_FIRST_DYNAMIC_PORT;
            } else {
                ++usPort;
            }
        }
    } while (iErrorCode != 0);

    iLength = sizeof(xAddress.xSockAddr);
    getsockname(m_xSocket, &xAddress.xSockAddr, &iLength);
    m_xAddress = xAddress.xSockAddrIn.sin_addr.s_addr;
    m_usPort = ntohs(xAddress.xSockAddrIn.sin_port);
    m_bConnected = true;
    m_bListening = false;
    m_uNumConnections = 0u;
    Platform_SetToNonBlocking();

    return true;
}
















// match: 0x010685C0
// stop: PCH winsock.h emits direct calls, target uses WSOCK32 imports with _RTC_CheckEsp (closesocket).
void Asura_NetSocket_BSD::API_Close()
{
    if (m_bConnected) {
        closesocket(m_xSocket);
        m_bConnected = false;
    }
}

// match: 0x01068640
// stop: PCH winsock.h emits direct calls, target uses WSOCK32 imports with _RTC_CheckEsp (select, recvfrom, WSAGetLastError, ntohs).
bool Asura_NetSocket_BSD::API_ReceiveMessages()
{
    Asura_InternetSimulation::Update(this, Asura_NetSocket::HandleMessage_Callback);

    fd_set xFDSet;
    timeval timeout;
    timeout.tv_sec = 0;
    timeout.tv_usec = 0;

    FD_ZERO(&xFDSet);
    FD_SET(m_xSocket, &xFDSet);

    int iNumSockets;
    while ((iNumSockets = select(FD_SETSIZE, &xFDSet, NULL, NULL, &timeout)) > 0) {
        Asura_NetSocket_BSD_AddressUnion xAddress;
        int iAddressLength = sizeof(xAddress.xSockAddr);
        char pcBuffer[ASURA_RECEIVE_BUFFER_SIZE];
        int iBytesReceived = recvfrom(m_xSocket, pcBuffer, sizeof(pcBuffer), 0, &xAddress.xSockAddr, &iAddressLength);
        if (iBytesReceived == SOCKET_ERROR) {
            int iLastError = WSAGetLastError();
            if (iLastError == WSAECONNRESET) {
                Asura_NetAddress xNetAddress;
                xNetAddress = xAddress.xSockAddrIn.sin_addr.s_addr;
                if (!ResetConnection(xNetAddress, ntohs(xAddress.xSockAddrIn.sin_port))) {
                    return false;
                }
            } else if (iLastError != WSAEMSGSIZE) {
                FatalError();
                return false;
            }
        } else {
            ASURA_ASSERT(iBytesReceived < ASURA_RECEIVE_BUFFER_SIZE, "Message too large - buffer over-run. Will probably crash soon");
            Asura_NetAddress xNetAddress;
            xNetAddress = xAddress.xSockAddrIn.sin_addr.s_addr;
            if (!Asura_InternetSimulation::AddToBuffer(pcBuffer, iBytesReceived, xNetAddress, ntohs(xAddress.xSockAddrIn.sin_port))) {
                if (!HandleMessage(pcBuffer, iBytesReceived, xNetAddress, ntohs(xAddress.xSockAddrIn.sin_port))) {
                    return false;
                }
            }
        }
    }

    ASURA_ASSERT(!ASURA_NETSOCKET_IS_ERROR_CODE(iNumSockets), "Error selecting socket.");
    return true;
}

















// match: 0x01068C60
// stop: PCH winsock.h emits direct calls, target uses WSOCK32 imports with _RTC_CheckEsp (select).
bool Asura_NetSocket_BSD::API_SendTo(const Asura_NetSocket_MessageInfo *pxMessageInfo)
{
    fd_set xFDSet;
    timeval xTimeOut;
    xTimeOut.tv_sec = 0;
    xTimeOut.tv_usec = 0;

    FD_ZERO(&xFDSet);
    FD_SET(m_xSocket, &xFDSet);

    int iNumSockets = select(FD_SETSIZE, NULL, &xFDSet, NULL, &xTimeOut);
    ASURA_ASSERT(!ASURA_NETSOCKET_IS_ERROR_CODE(iNumSockets), "Error selecting socket");
    if (iNumSockets == 0) {
        return false;
    }

    return Platform_SendTo(pxMessageInfo);
}

// match: 0x01068E80
// stop: PCH winsock.h emits direct calls, target uses WSOCK32 imports with _RTC_CheckEsp (setsockopt).
void Asura_NetSocket_BSD::API_SetBroadcastEnabled(bool bEnabled)
{
    int iBroadcast = bEnabled ? 1 : 0;
    int iRcode = setsockopt(m_xSocket, SOL_SOCKET, SO_BROADCAST, reinterpret_cast<const char *>(&iBroadcast), sizeof(iBroadcast)); // RULE-EXCEPTION: R4, WinSock setsockopt takes const char * for int option.
    ASURA_ASSERT(!ASURA_NETSOCKET_IS_ERROR_CODE(iRcode), "setsockopt error");
}





// match: 0x01068FA0
// stop: PCH winsock.h emits direct calls, target uses WSOCK32 imports with _RTC_CheckEsp (WSAGetLastError).
int Asura_NetSocket_BSD::API_GetLastError()
{
    return WSAGetLastError();
}

// match: 0x01069000
// stop: PCH winsock.h emits direct calls, target uses WSOCK32 imports with _RTC_CheckEsp (inet_addr).
void Asura_NetSocket_BSD::GetAddressFromString(const char *szAddress, unsigned int *puAddress, unsigned short *pusPort)
{
    if (szAddress != NULL) {
        unsigned int uIP;
        unsigned short usPort;
        if (!*szAddress) {
            uIP = 0u;
            usPort = 0;
        } else {
            char szAddressCopy[32];
            strcpy(szAddressCopy, szAddress);
            char *szPort = strchr(szAddressCopy, ':');
            if (szPort == NULL) {
                usPort = 0;
            } else {
                int iPort = atoi(szPort + 1);
                if (iPort < 0 || iPort > 65535) {
                    usPort = 0;
                } else {
                    usPort = static_cast<unsigned short>(iPort);
                }
                *szPort = '\0';
            }
            uIP = inet_addr(szAddressCopy);
            if (uIP == INADDR_NONE) {
                uIP = 0u;
            }
        }
        if (puAddress != NULL) {
            *puAddress = uIP;
        }
        if (pusPort != NULL) {
            *pusPort = usPort;
        }
    }
}












// match: 0x01069210
// stop: PCH winsock.h emits direct calls, target uses WSOCK32 imports with _RTC_CheckEsp (inet_ntoa).
const char *Asura_NetSocket_BSD::GetStringFromAddress(unsigned int uAddress, unsigned short usPort)
{
    static char szAddress[22];
    in_addr xAddr;
    xAddr.s_addr = uAddress;
    Asura_PrintfToBfr(szAddress, "%s:%u", sizeof(szAddress), true, inet_ntoa(xAddr), usPort);
    return szAddress;
}
