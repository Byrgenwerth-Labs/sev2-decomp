#include "Network/Asura_Network_Session.h"
#include "Network/Asura_NetTransport_System.h"
#include "Network/Steamworks/Asura_PC_Steamworks.h"
#include "Network/Steamworks/Asura_PC_SteamworksClient.h"























// match: 0x013F9B70
void Asura_Network_Session_System::Platform_Initialise()
{
    Asura_NetTransport_System::Initialise();


    if (Asura_PC_Steamworks::IsSteamworksEnabled()) {
        if (Asura_PC_Steamworks::IsUsingGameSocket(ASURA_PC_STEAMWORKS_GAMESOCKET_STEAMWORKS)) {
            if (!Asura_PC_SteamworksClient::IsConnectedToServer()) {
                Asura_NetTransport_System::StartSessionManager(true);
                return;
            }
        }
    }
    Asura_NetTransport_System::StartSessionManager(false);

}


// match: 0x013F9C50
void Asura_Network_Session_System::Platform_Shutdown()
{
    Asura_NetTransport_System::Shutdown();
    Asura_NetTransport_System::StopSessionManager();
}

// match: 0x013F9CA0
void Asura_Network_Session_System::Platform_Update()
{
    Asura_NetTransport_System::Update();
    Asura_NetTransport_System::UpdateLANSessions();
}

// match: 0x013F9CF0
void Asura_Network_Session::Platform_PrepareConnection() const
{

}
