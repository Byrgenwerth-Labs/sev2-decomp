#include "Network/Online/API/LAN/Asura_LAN_NetLinkManager.h"


























// match: 0x013FA1D0
bool Asura_LAN_NetLinkManager::Platform_UpdateConnecting()
{
    return true;
}

// match: 0x013FA210
bool Asura_LAN_NetLinkManager::Platform_UpdateDisconnecting()
{
    return true;
}

// match: 0x013FA250
void Asura_LAN_NetLinkManager::Platform_UpdateConnected()
{
}

// match: 0x013FA290
// stop: PCH includes winsock.h via windows.h instead of winsock2.h (missing DECLSPEC_IMPORT on WSAStartup/WSAGetLastError)
bool Asura_LAN_NetLinkManager::Platform_InitiateConnection()
{
    WSAData data;
    const bool bSucess = WSAStartup(MAKEWORD(1, 1), &data) == 0;


    ASURA_ASSERTF(bSucess, "Error %d at WSAStartup", WSAGetLastError());

    return bSucess;
}

// match: 0x013FA3F0
// stop: PCH includes winsock.h via windows.h instead of winsock2.h (missing DECLSPEC_IMPORT on WSACleanup/WSAGetLastError)
void Asura_LAN_NetLinkManager::Platform_InitiateDisconnection()
{
    const int iResult = WSACleanup();

    if (iResult != 0) {

        ASURA_ASSERTF(0, "Error %d at WSACleanup()", WSAGetLastError());
    }
}
