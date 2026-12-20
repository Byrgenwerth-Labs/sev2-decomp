#include "Network/Asura_Network.h"
#include "Network/Asura_NetTransport_System.h"
#include "Network/Asura_Message.h"
#include "Debugging/Asura_Logfile.h"

// data: 0x01E611C3
static bool dbg_bLogAsuraMessages = false;


















// match: 0x013F9460
// LogMessage
static void LogMessage(const Asura_Message *pxMessage)
{
    if (dbg_bLogAsuraMessages)
    {
        const char *szMessage = "?";
        Asura_Network::GetMsgIDDesc(pxMessage->GetMsgID(), &szMessage);
        ASURA_OUTPUT_TO_DEBUGGER("ID: %i (%s)\tSize: %i\tTo: %6i\tFrom: %6i\n",
            pxMessage->GetMsgID(), szMessage, pxMessage->GetDataSize(),
            pxMessage->GetToGuid(), pxMessage->GetFromGuid());
    }
}

// match: 0x013F9090
// Asura_Network::PlatformInitialise
void Asura_Network::PlatformInitialise()
{
    Asura_NetTransport_System::InitialiseGameNetworking();
}

// match: 0x013F90E0
// Asura_Network::PlatformShutdown
void Asura_Network::PlatformShutdown()
{
    Asura_NetTransport_System::ShutdownGameNetworking();
}

// match: 0x013F9130
// Asura_Network::PlatformUpdate
void Asura_Network::PlatformUpdate()
{
    Asura_NetTransport_System::Update();
}

// match: 0x013F9180
// Asura_Network::Platform_StartGame
void Asura_Network::Platform_StartGame()
{
    Asura_NetTransport_System::StartGame();
}

// match: 0x013F91D0
// Asura_Network::PlatformStartClient
void Asura_Network::PlatformStartClient(const char *szIPAddressToConnectTo)
{
    Asura_NetAddress uIP;
    unsigned short usPort;
    Asura_NetTransport_System::GetAddressFromString(szIPAddressToConnectTo, &uIP, &usPort);
    if (usPort)
    {
        Asura_NetTransport_System::SetServerPort(usPort);
    }
    Asura_NetTransport_System::StartClient(uIP);
}

// match: 0x013F9300
// Asura_Network::PlatformStopClient
void Asura_Network::PlatformStopClient()
{
    Asura_NetTransport_System::StopClient();
}

// match: 0x013F9350
// Asura_Network::PlatformStartServer
bool Asura_Network::PlatformStartServer()
{
    bool bSuccess = Asura_NetTransport_System::StartServerAndHostSession(s_bIsPlayingOnInternet);
    return bSuccess;
}

// match: 0x013F93B0
// Asura_Network::PlatformStopServer
void Asura_Network::PlatformStopServer()
{
    Asura_NetTransport_System::StopServer();
}

// match: 0x013F9400
// Asura_Network::Platform_SendMessageToServer
void Asura_Network::Platform_SendMessageToServer(const Asura_Message *pxMessage)
{
    LogMessage(pxMessage);
    Asura_NetTransport_System::SendMessageToServer(pxMessage);
}

// match: 0x013F9560
// Asura_Network::Platform_SendMessageToAllClients
void Asura_Network::Platform_SendMessageToAllClients(const Asura_Message *pxMessage)
{
    LogMessage(pxMessage);
    Asura_NetTransport_System::SendMessageToAllClients(pxMessage);
}












// match: 0x013F95C0
// Asura_Network::Platform_SendMessageToClientMachine
void Asura_Network::Platform_SendMessageToClientMachine(const Asura_Message *pxMessage, int iMachine)
{

    ASURA_ASSERT(iMachine>=0 && iMachine<(int)Asura_Network::GetMaxNumberOfMachines(), "invalid machine");
    LogMessage(pxMessage);
    Asura_NetTransport_System::SendMessageToClient(iMachine, pxMessage);
}

// match: 0x013F9690
// Asura_Network::Platform_LockMessageQueue
void Asura_Network::Platform_LockMessageQueue() {}

// match: 0x013F96C0
// Asura_Network::Platform_UnlockMessageQueue
void Asura_Network::Platform_UnlockMessageQueue() {}

// match: 0x013F96F0
// Asura_Network::Platform_GetLatency
float Asura_Network::Platform_GetLatency()
{
    if (s_bServer)
    {
        return 0.0f;
    }
    unsigned int uLatency = Asura_NetTransport_System::GetLatency();
    return uLatency / 1000.0f;
}



// match: 0x013F9780
// Asura_Network::Platform_GetLatencyForPlayer
unsigned int Asura_Network::Platform_GetLatencyForPlayer(unsigned int uPlayerGuid)
{

    ASURA_ASSERT(IsServer(), "not a server, don't know other machine's pings");
    unsigned int uMachineIndex = GetMachineForPlayer(uPlayerGuid, true);
    if (uMachineIndex > 0 && uMachineIndex < GetMaxNumberOfMachines())
    {
        return Asura_NetTransport_System::GetLatencyForMachine(uMachineIndex);
    }
    return 0;
}

// match: 0x013F9860
// Asura_Network::Platform_GetOutgoingBufferState
bool Asura_Network::Platform_GetOutgoingBufferState(unsigned int uPlayerGuid)
{
    return Asura_NetTransport_System::GetOutgoingBufferState(uPlayerGuid);
}

// match: 0x013F98B0
// Asura_Network::Platform_GetNetworkBandwidthUsage
void Asura_Network::Platform_GetNetworkBandwidthUsage(unsigned int &uSend, unsigned int &uReceive)
{
    Asura_NetTransport_System::GetNetworkBandwidthUsage(uSend, uReceive);
}

// match: 0x013F9910
// Asura_Network::Platform_GetPeakNetworkBandwidthUsage
void Asura_Network::Platform_GetPeakNetworkBandwidthUsage(unsigned int &uSend, unsigned int &uReceive)
{
    Asura_NetTransport_System::GetPeakNetworkBandwidthUsage(uSend, uReceive);
}

// match: 0x013F9970
// Asura_Network::Platform_GetPacketLossPercent
float Asura_Network::Platform_GetPacketLossPercent()
{
    return Asura_NetTransport_System::GetPacketLossPercent();
}

// match: 0x013F99C0
// Asura_Network::Platform_ResetNetworkBandwidthStats
void Asura_Network::Platform_ResetNetworkBandwidthStats()
{
    Asura_NetTransport_System::ResetNetworkBandwidthStats();
}

// match: 0x013F9A10
// Asura_Network::Platform_SetServerName
void Asura_Network::Platform_SetServerName(const wchar_t *wszServerName)
{
    Asura_NetTransport_System::SetServerName(wszServerName);
}

// match: 0x013F9A60
// Asura_Network::Platform_EndOfFrame
void Asura_Network::Platform_EndOfFrame()
{
    Asura_NetTransport_System::EndOfFrame();
}

// match: 0x013F9AB0
// Asura_Network::Platform_ClientMessageHandler
bool Asura_Network::Platform_ClientMessageHandler(const Asura_Message *pxMessage)
{
    return false;
}

// match: 0x013F9AE0
// Asura_Network::Platform_ServerMessageHandler
bool Asura_Network::Platform_ServerMessageHandler(const Asura_Message *pxMessage)
{
    return false;
}

// match: 0x013F9B10
// Asura_Network::Platform_RemoveMachineFromGame
void Asura_Network::Platform_RemoveMachineFromGame(int iMachine, float fDelay)
{
    Asura_NetTransport_System::CloseConnection(iMachine, fDelay);
}
