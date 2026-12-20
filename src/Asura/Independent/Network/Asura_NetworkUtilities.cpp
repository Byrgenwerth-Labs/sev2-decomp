#include "Network/Asura_NetworkUtilities.h"
#include "Network/Online/API/Asura_NetAPIManager.h"
#include "Network/Asura_NetSocket.h"

// data: 0x01BCE778
Asura_NetPlayerID Asura_NetworkUtilities::s_xPlayerID;
// data: 0x01BCE780
Asura_NetworkUtilities *Asura_NetworkUtilities::s_pxInstance = NULL;













// match: 0x0107E930
// Asura_NetworkUtilities::Asura_NetworkUtilities
Asura_NetworkUtilities::Asura_NetworkUtilities()
{
    Asura_NetAPIManager::InstanceHelper::Set(s_pxInstance, this);
}
// match: 0x0107EBA0
// Asura_NetworkUtilities::~Asura_NetworkUtilities
Asura_NetworkUtilities::~Asura_NetworkUtilities()
{
    Asura_NetAPIManager::InstanceHelper::Clear(s_pxInstance);
}

// match: 0x0107EC00
// Asura_NetworkUtilities::GetInstance
Asura_NetworkUtilities *Asura_NetworkUtilities::GetInstance()
{

    ASURA_ASSERT(s_pxInstance, "Trying to use an Asura_NetPlayerID before initilising Asura_NetUtilities API (byconnecting to netlink). Will crash now.");

    return s_pxInstance;
}

// match: 0x0107ECB0
// Asura_NetworkUtilities::GetLocalPlayerID
const Asura_NetPlayerID *Asura_NetworkUtilities::GetLocalPlayerID() { return s_xPlayerID.FillWithLocalPlayer() ? &s_xPlayerID : NULL; }

// match: 0x0107ED10
// Asura_NetworkUtilities::IsLocalPlayerID
bool Asura_NetworkUtilities::IsLocalPlayerID(const Asura_NetPlayerID &xPlayerID)
{
    const Asura_NetPlayerID *pxLocalPlayer = GetLocalPlayerID();
    ASURA_ASSERT(pxLocalPlayer, "Couldn't get local player ID");
    return pxLocalPlayer && (*pxLocalPlayer == xPlayerID);
}

// match: 0x0107EEA0
// Asura_NetworkUtilities::CreateReliableListenerSocket
Asura_ReliableSocket_Listener *Asura_NetworkUtilities::CreateReliableListenerSocket(bool bEnableAuthentication)
{
    return s_pxInstance->API_CreateReliableListenerSocket(bEnableAuthentication);
}

// match: 0x0107EF10
// Asura_NetworkUtilities::CreateReliableClientSocket
Asura_ReliableSocket_Client *Asura_NetworkUtilities::CreateReliableClientSocket(bool bForceTCP)
{
    return s_pxInstance->API_CreateReliableClientSocket(bForceTCP);
}

// match: 0x0107EF80
// Asura_NetworkUtilities::GetLoopbackAddress
const Asura_NetAddress &Asura_NetworkUtilities::GetLoopbackAddress()
{
    return s_pxInstance->API_GetLoopbackAddress();
}

// match: 0x0107EFE0
// Asura_NetworkUtilities::CreateNetSocket
Asura_NetSocket *Asura_NetworkUtilities::CreateNetSocket()
{
    return s_pxInstance->API_CreateNetSocket();
}

// match: 0x0107F040
// Asura_NetworkUtilities::GetNetSocketDefaultPort
unsigned short Asura_NetworkUtilities::GetNetSocketDefaultPort()
{
    return s_pxInstance->API_GetNetSocketDefaultPort();
}

// match: 0x0107F0A0
// Asura_NetworkUtilities::GetNetSocketProtocolHeaderSize
int Asura_NetworkUtilities::GetNetSocketProtocolHeaderSize()
{
    return s_pxInstance->API_GetNetSocketProtocolHeaderSize();
}

// match: 0x0107F100
// Asura_NetworkUtilities::GetStringFromAddress
const char *Asura_NetworkUtilities::GetStringFromAddress(Asura_NetAddress xAddress, unsigned short usPort)
{
    return s_pxInstance->API_GetStringFromAddress(xAddress, usPort);
}

// match: 0x0107F190
// Asura_NetworkUtilities::GetAddressFromString
void Asura_NetworkUtilities::GetAddressFromString(const char *szAddress, Asura_NetAddress *pxAddress, unsigned short *pusPort)
{
    s_pxInstance->API_GetAddressFromString(szAddress, pxAddress, pusPort);
}
