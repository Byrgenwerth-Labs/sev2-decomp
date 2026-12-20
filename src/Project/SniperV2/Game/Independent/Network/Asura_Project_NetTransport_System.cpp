#include "Network/Asura_NetTransport_System.h"
#include "Network/Asura_Network.h"
#include "Network/Sniper2_Server.h"
#include "Core/Sniper2_Settings.h"


































// match: 0x01677230
// Asura_NetTransport_System::Project_GetVersionID
unsigned short Asura_NetTransport_System::Project_GetVersionID()
{
    return 54;
}

// match: 0x01677270
// Asura_NetTransport_System::Project_GetApplicationGuid
unsigned int Asura_NetTransport_System::Project_GetApplicationGuid()
{
    return 0x1E9B63AB;
}

// match: 0x016772B0
// Asura_NetTransport_System::Project_RefreshSessionData
void Asura_NetTransport_System::Project_RefreshSessionData()
{
    const unsigned int uNumBytes = sizeof(Sniper2_NetworkSession);
    if (s_pucSessionData != NULL)
    {
        ASURA_ASSERT(s_uSessionDataSize == uNumBytes, "wrong session data size");
    }
    else
    {
        s_pucSessionData = new unsigned char[uNumBytes];
        s_uSessionDataSize = uNumBytes;
    }
    Sniper2_NetworkSession *pxSessionData = reinterpret_cast<Sniper2_NetworkSession *>(s_pucSessionData); // RULE-EXCEPTION: R4, s_pucSessionData is raw unsigned char* buffer holding Sniper2_NetworkSession
    pxSessionData->Set();
}

// match: 0x016773D0
// Asura_NetTransport_System::Project_GetExtraConnectDataSize
unsigned int Asura_NetTransport_System::Project_GetExtraConnectDataSize()
{
    return 0;
}

// match: 0x01677400
// Asura_NetTransport_System::Project_FillOutExtraConnectData
void Asura_NetTransport_System::Project_FillOutExtraConnectData(void *pData)
{
}

// match: 0x01677430
// Asura_NetTransport_System::Project_CheckExtraConnectData
bool Asura_NetTransport_System::Project_CheckExtraConnectData(const void *pData, unsigned int &uDisconnectReason)
{
    uDisconnectReason = 0;
    return true;
}

// match: 0x01677470
// Asura_NetTransport_System::Project_ProcessConnection
void Asura_NetTransport_System::Project_ProcessConnection(Asura_NetAddress xAddress, unsigned short usPort, unsigned int uGuid, const void *pConnectData)
{
    if (Asura_Network::GetMachineForPlayer(uGuid, false) > 0) {
        Sniper2_Server::PlayerConnected(uGuid);
    }
}

// match: 0x016774E0
// Asura_NetTransport_System::Project_ProcessDisconnection
void Asura_NetTransport_System::Project_ProcessDisconnection(unsigned int uGuid)
{
}

// match: 0x01677510
// Asura_NetTransport_System::PlatformProject_UpdateInternetSession
void Asura_NetTransport_System::PlatformProject_UpdateInternetSession()
{
}

// match: 0x01677540
// Asura_NetTransport_System::Project_ShouldAddMessageToQueue
bool Asura_NetTransport_System::Project_ShouldAddMessageToQueue(unsigned int uMsgID)
{
    return true;
}
