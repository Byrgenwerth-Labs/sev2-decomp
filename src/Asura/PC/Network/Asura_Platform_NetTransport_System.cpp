#include "Network/Asura_NetTransport_System.h"
#include "Network/Asura_Network_Session.h"
#include "Network/Asura_LanGameFinder.h"
#include "Network/Online/Asura_Lobby.h"
#include "Network/Online/Asura_Chat.h"
#include "Network/Online/API/Asura_NetAPIManager.h"
#include "Network/Steamworks/Asura_PC_Steamworks.h"
#include "Debugging/Asura_Logfile.h"






















































































































// match: 0x013F8880
void Asura_NetTransport_System::Platform_Initialise()
{
    if (Asura_NetAPIManager::GetActiveAPI() != 0xA2DAA650 || Asura_Lobby_System::IsHostingDedicatedServer() || Asura_Lobby_System::IsConnectedToDedicatedServer()) {
        Asura_PC_Steamworks::SetGameSocketType(ASURA_PC_STEAMWORKS_GAMESOCKET_BSD);
    } else {
        Asura_PC_Steamworks::SetGameSocketType(ASURA_PC_STEAMWORKS_GAMESOCKET_STEAMWORKS);
    }
}
// match: 0x013F8910
void Asura_NetTransport_System::Platform_Update()
{
}
// match: 0x013F8940
void Asura_NetTransport_System::Platform_Shutdown()
{
    Asura_PC_Steamworks::SetGameSocketType(ASURA_PC_STEAMWORKS_GAMESOCKET_STEAMWORKS);
}
// match: 0x013F8990
void Asura_NetTransport_System::Platform_StartServer(bool bInternetGame)
{
}
// match: 0x013F89C0
void Asura_NetTransport_System::Platform_StopServer()
{
}
// match: 0x013F89F0
bool Asura_NetTransport_System::Platform_SendEnumHostsBroadcast()
{
    return Asura_LanGameFinder::SendEnumHostsBroadcast();
}
// match: 0x013F8A40
void Asura_NetTransport_System::Platform_ProcessEnumHostsRequest(Asura_NetAddress xAddress, unsigned short usPort, const char *pcData, unsigned int uDataLength)
{
    Asura_LanGameFinder::ProcessEnumHostsRequest(xAddress, usPort, pcData, uDataLength);
}
// match: 0x013F8AC0
void Asura_NetTransport_System::Platform_SendEnumHostsResponse(Asura_NetAddress xAddress, unsigned short usPort)
{
    Asura_LanGameFinder::SendEnumHostsResponse(xAddress, usPort);
}
// match: 0x013F8B40
void Asura_NetTransport_System::Platform_ProcessEnumHostsResponse(Asura_NetAddress xAddress, unsigned short usPort, const char *pcData, int iDataSize)
{
    Asura_LanGameFinder::ProcessEnumHostsResponse(xAddress, usPort, pcData, iDataSize);
}
// match: 0x013F8BC0
void Asura_NetTransport_System::Platform_Client_ClientConnected(Asura_NetConnection *pxConnection)
{
}
// match: 0x013F8BF0
void Asura_NetTransport_System::Platform_Client_ClientDisconnected(Asura_NetConnection *pxConnection)
{
}
// match: 0x013F8C20
void Asura_NetTransport_System::Platform_StartGame()
{
}
// match: 0x013F8C50
bool Asura_NetTransport_System::Platform_HandleMessage(Asura_NetAddress xAddress, unsigned short usPort, const char *pcMessage, int iLength)
{
    return Asura_Chat_System::HandleData(pcMessage, iLength);
}
// match: 0x013F8CB0
// stop: PCH winsock.h emits direct calls, target uses WSOCK32 imports with _RTC_CheckEsp
unsigned int Asura_NetTransport_System::Platform_GetNetAdaptorIP(int iAdapter)
{
    char ac[80];
    if (gethostname(ac, sizeof(ac)) == SOCKET_ERROR)
    {
        ASURA_ASSERTF(false, "WINSOCK : Error (%d) retriving the Local Host Name", WSAGetLastError());
        return 0u;
    }

    __Asura_OutputToDebugger("WINSOCK : Local Host Name : \"%s\"\n", ac);

    hostent *phe = gethostbyname(ac);
    if (phe == NULL)
    {
        ASURA_ASSERTF(false, "WINSOCK : Error (%d) in Host Name Lookup", WSAGetLastError());
        return 0u;
    }

    __Asura_OutputToDebugger("WINSOCK : Known IP Addresses :\n");

    in_addr addr;
    for (int i = 0; phe->h_addr_list[i] != 0; ++i) {
        in_addr temp;
        memcpy(&temp, phe->h_addr_list[i], sizeof(in_addr));
        __Asura_OutputToDebugger("- Adapter [%d] : IP %s\n", i, inet_ntoa(temp));
        if (i == iAdapter) {
            addr = temp;
        }
    }

    __Asura_OutputToDebugger("WINSOCK : Using Adapter [%d] : IP %s\n", iAdapter, inet_ntoa(addr));

    return addr.S_un.S_addr;
}
// match: 0x013F8FF0
bool Asura_Network_SessionInfo::Platform_IsSameHost(Asura_Network_SessionInfo *pxSession)
{
    return m_xHostAddr == pxSession->m_xHostAddr && m_usHostPort == pxSession->m_usHostPort;
}
