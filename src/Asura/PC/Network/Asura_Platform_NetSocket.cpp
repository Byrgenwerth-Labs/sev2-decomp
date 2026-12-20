#include "Network/Asura_NetSocket.h"
#include "Network/Asura_ReliableSocket.h"
#include "Network/Steamworks/Asura_PC_Steamworks.h"
#include "steam/SteamClientpublic.h"





















// match: 0x013F8060
// stop: PCH winsock.h emits direct calls, target uses WSOCK32 imports with _RTC_CheckEsp (htons, sendto, WSAGetLastError).
bool Asura_NetSocket::Platform_SendTo(const Asura_NetSocket_MessageInfo *pxMessageInfo)
{


    if (Asura_PC_Steamworks::IsSteamworksEnabled() && Asura_PC_Steamworks::IsUsingGameSocket(ASURA_PC_STEAMWORKS_GAMESOCKET_STEAMWORKS)) {

        ASURA_ASSERT(false, "Unexpected call");
        return false;

    } else {

        sockaddr_in xAddress;

        memset(&xAddress, 0, sizeof(xAddress));
        xAddress.sin_family = AF_INET;
        xAddress.sin_addr.s_addr = pxMessageInfo->m_xAddress.m_uAddress;
        xAddress.sin_port = htons(pxMessageInfo->m_usPort);

        unsigned int uResult = sendto(m_xSocket, pxMessageInfo->m_pcMessage, pxMessageInfo->m_iLength, 0,
                                      reinterpret_cast<const sockaddr *>(&xAddress), sizeof(xAddress)); // RULE-EXCEPTION: R4, WinSock sendto requires a generic sockaddr for the IPv4 endpoint.
        if (uResult == SOCKET_ERROR) {

            ASURA_ASSERTF(false, "wsa = %d", WSAGetLastError());
            return false;
        }

        return true;
    }
}
// match: 0x013F8300
bool Asura_NetSocket::Platform_GetData(const char *&pcMessage, int &iLength) {
    return true;
}
// match: 0x013F8340
// stop: PCH winsock.h emits direct calls, target uses WSOCK32 imports with _RTC_CheckEsp (ioctlsocket).
bool Asura_NetSocket::Platform_SetToNonBlocking()
{
    unsigned long dwNonBlocking = 1;
    int iResult = ioctlsocket(m_xSocket, FIONBIO, &dwNonBlocking);
    ASURA_ASSERT(iResult != SOCKET_ERROR, "Error setting socket to non blocking");
    return iResult != SOCKET_ERROR;
}

// match: 0x013F8460
void Asura_NetSocket::Platform_Update()
{
}

// match: 0x013F84A0
const CSteamID &Asura_NetAddress::GetAsCSteamID() const
{
    return reinterpret_cast<const CSteamID &>(m_uSteamID); // RULE-EXCEPTION: R4, the target returns a CSteamID reference into the 64-bit ID storage.
}
// match: 0x013F84E0
void Asura_NetAddress::SetFromCSteamID(const CSteamID &xOther)
{
    m_uSteamID = xOther.ConvertToUint64();
}

// match: 0x013F8580
bool Asura_NetAddress::operator==(const Asura_NetAddress &m_xOther) const
{



    if (GetAsCSteamID().IsValid() && m_xOther.GetAsCSteamID().IsValid()) {

        return m_uSteamID == m_xOther.m_uSteamID;

    } else {


        return m_uAddress == m_xOther.m_uAddress;
    }
}
// match: 0x013F8690
bool Asura_NetAddress::operator<(const Asura_NetAddress &m_xOther) const
{


    if (GetAsCSteamID().IsValid() && m_xOther.GetAsCSteamID().IsValid()) {

        return m_uSteamID < m_xOther.m_uSteamID;

    } else {


        return m_uAddress < m_xOther.m_uAddress;
    }
}
// match: 0x013F87A0
void Asura_NetAddress::operator=(const unsigned int &uOther)
{
    m_uAddress = uOther;

    m_uSteamID = CSteamID().ConvertToUint64();

}
// match: 0x013F8820
void Asura_NetPort::Platform_Set(unsigned short usPort)
{

    m_usPort = usPort;
    m_usVPort = usPort;
}
