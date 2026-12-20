#include "Network/Asura_DLC_System.h"
#include "Network/Steamworks/Asura_PC_SteamworksDLC.h"














// match: 0x013F7D30
void Asura_DLC_System::Platform_Initialise()
{

    if (Asura_PC_Steamworks::IsInUse()) {

        Asura_PC_SteamworksDLC::Initialise();
    }

}
// match: 0x013F7D90
void Asura_DLC_System::Platform_Shutdown()
{

    if (Asura_PC_Steamworks::IsInUse()) {

        Asura_PC_SteamworksDLC::Shutdown();
    }

}
// match: 0x013F7DF0
void Asura_DLC_System::Platform_UpdateDownloadedFiles()
{

    if (Asura_PC_Steamworks::IsInUse()) {

        Asura_PC_SteamworksDLC::UpdateDownloadedFiles(s_xDLCFiles);
    }

}
// match: 0x013F7E50
bool Asura_DLC_System::Platform_IsNewContentAvailable()
{

    if (Asura_PC_Steamworks::IsInUse()) {

        return !Asura_PC_SteamworksDLC::UserHasAllContent();
    }


    return false;
}
// match: 0x013F7EC0
void Asura_DLC_System::Platform_OpenStore()
{

    if (Asura_PC_Steamworks::IsInUse()) {

        Asura_PC_Steamworks::ShowSteamOverlay(ASURA_PC_STEAMWORKS_OVERLAY_STORE);
    }

}
// match: 0x013F7F20
void Asura_DLC_System::Platform_ClearDownloadedFileData()
{

}
