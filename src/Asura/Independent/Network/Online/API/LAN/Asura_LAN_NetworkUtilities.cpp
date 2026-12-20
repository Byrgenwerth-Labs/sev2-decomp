#include "Network/Online/API/LAN/Asura_LAN_NetworkUtilities.h"
#include "Network/Asura_ReliableSocket_TCP.h"
#include "Network/Asura_NetSocket_BSD.h"
#include "Core/Asura_ClassFactory.h"






















// data: 0x01BCF608
static Asura_AbstractClassFactory_CreationFunctor<Asura_LAN_NetworkUtilities> g_xAsura_AbstractClassFactory_Registration27;






// match: 0x010CA890
void Asura_LAN_NetworkUtilities::API_ClearID(Asura_NetPlayerID &xID) const
{
    xID.m_xLANID.m_dwProcessID = 0;
    xID.m_xLANID.m_uComputerName = 0;
}

// match: 0x010CA8E0
bool Asura_LAN_NetworkUtilities::API_Compare(const Asura_NetPlayerID &xID, const Asura_NetPlayerID &xOtherID) const
{
    return xID.m_xLANID.m_dwProcessID == xOtherID.m_xLANID.m_dwProcessID && xID.m_xLANID.m_uComputerName == xOtherID.m_xLANID.m_uComputerName;
}

// match: 0x010CA960
bool Asura_LAN_NetworkUtilities::API_FillIDWithLocalPlayer(Asura_NetPlayerID &xID) const
{
    return Platform_FillIDWithLocalPlayer(xID);
}

// match: 0x010CA9C0
Asura_ReliableSocket_Listener *Asura_LAN_NetworkUtilities::API_CreateReliableListenerSocket(bool bEnableAuthentication) const
{
    return new Asura_ReliableSocket_Listener_TCP(SOCK_STREAM, IPPROTO_TCP);
}
// match: 0x010CAA70
Asura_ReliableSocket_Client *Asura_LAN_NetworkUtilities::API_CreateReliableClientSocket(bool bForceTCP) const
{
    return new Asura_ReliableSocket_Client_TCP(SOCK_STREAM, IPPROTO_TCP);
}

// match: 0x010CAB20
// stop: PCH winsock.h emits direct inet_addr call; target uses WSOCK32 import with _RTC_CheckEsp.
const Asura_NetAddress &Asura_LAN_NetworkUtilities::API_GetLoopbackAddress() const
{
    static Asura_NetAddress ls_xAddress;
    ls_xAddress = inet_addr("127.0.0.1");
    return ls_xAddress;
}






// match: 0x010CABA0
Asura_NetSocket *Asura_LAN_NetworkUtilities::API_CreateNetSocket() const
{
    return new Asura_NetSocket_BSD(SOCK_DGRAM, IPPROTO_UDP);
}

// match: 0x010CAD80
unsigned short Asura_LAN_NetworkUtilities::API_GetNetSocketDefaultPort() const
{
    return 3658;
}

// match: 0x010CADC0
int Asura_LAN_NetworkUtilities::API_GetNetSocketProtocolHeaderSize() const
{
    return 28;
}

// match: 0x010CAE00
const char *Asura_LAN_NetworkUtilities::API_GetStringFromAddress(Asura_NetAddress xAddress, unsigned short usPort) const
{
    return Asura_NetSocket_BSD::GetStringFromAddress(xAddress, usPort);
}

// match: 0x010CAE70
void Asura_LAN_NetworkUtilities::API_GetAddressFromString(const char *szAddress, Asura_NetAddress *pxAddress, unsigned short *pusPort) const
{
    unsigned int uAddress = *pxAddress;
    Asura_NetSocket_BSD::GetAddressFromString(szAddress, &uAddress, pusPort);
    *pxAddress = uAddress;
}
