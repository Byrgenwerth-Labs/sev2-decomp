#include "Main/Asura_PC-CLI_Manager.h"
#include "Core/Asura_StringBuffer.h"
#include "Core/Asura_Timers.h"
#include "Core/Sniper2_Core.h"
#include "Core/Sniper2_MapRotation.h"
#include "Core/Sniper2_Settings.h"
#include "Debugging/Asura_Version.h"
#include "DLC/DLC_Assets/Sniper2_Asset_MetaData_Level.h"
#include "FileAccess/Asura_AsyncLoader.h"
#include "FrontEnd/Sniper2_FrontEnd_Lobby.h"
#include "Interface/Asura_CommandConsole.h"
#include "Multiplayer/Sniper2_Multiplayer_Game.h"
#include "Multiplayer/Sniper2_Multiplayer_GameRules.h"
#include "Network/Asura_NetTransport_System.h"
#include "Network/Asura_Network.h"
#include "Network/Online/Asura_Lobby.h"
#include "Network/Steamworks/Asura_PC_SteamworksServer.h"
#include "Blueprint/Sniper2_Blueprint_HashIDs.h"

































// match: 0x017D9B30
void Asura_PCCLI_Manager::Project_EarlyInitialise()
{
    Sniper2_Core::ForbidLeavingVoidState(true);
}

// match: 0x017D9B80
void Asura_PCCLI_Manager::Project_LateInitialise()
{
    Sniper2_FrontEnd_Lobby::Dedicated_ResetLobbySettings();
}

// match: 0x017D9C20
void Asura_PCCLI_Manager::Project_Update()
{
    if (Asura_AsyncLoader::IsLoading()) {
        Asura_AsyncLoader::Update();
    }

    Asura_StringBuffer<256> xTitle("Sniper Elite 2 Dedicated Server ");

    if (Asura_PC_SteamworksServer::GetServerName() != NULL) {
        xTitle += Asura_PC_SteamworksServer::GetServerName();
        xTitle += " ";
    } else {
        char szServerName[15];
        Asura_PrintfToBfr(szServerName, "%S", 15, true, Asura_Network::GetServerName());
        xTitle += "- ";
        xTitle += szServerName;
        xTitle += " - ";
    }

    if (Asura_Lobby_System::GetLobby() != NULL) {
        switch (Asura_Lobby_System::GetState()) {
        case ASURA_LOBBY_STATE_PRE_GAME:
            xTitle += "(Pre-game) ";
            break;

        case ASURA_LOBBY_STATE_STARTING_GAME:
            xTitle += "(Starting game) ";
            break;

        case ASURA_LOBBY_STATE_PLAYING_GAME:
            if (Sniper2_Multiplayer_Game::IsMultiplayerMatchInProgress()) {
                if (Sniper2_Multiplayer_Game::GetEndGameState() != 8) {
                    xTitle += "(Ending-game) ";
                } else {
                    xTitle += "(In-game) ";
                }
            } else {
                xTitle += "(Starting game) ";
            }
            break;

        case ASURA_LOBBY_STATE_ENDING_GAME:
        case ASURA_LOBBY_STATE_POST_GAME:
            xTitle += "(Post-game) ";
            break;

        default:
            break;
        }
    } else {
        xTitle += "(Not-hosting) ";
    }

    char acTemp[64];
    const Asura_Lobby *pxLobby = Asura_Lobby_System::GetLobby();
    unsigned int uNumPlayers = 0;
    unsigned int uMaxPlayers = 0;
    if (pxLobby != NULL) {
        uNumPlayers = pxLobby->GetNumPlayers();
        uMaxPlayers = pxLobby->GetMaxPlayers();
    }

    unsigned int uBytesIn;
    unsigned int uBytesOut;
    Asura_NetTransport_System::GetNetworkBandwidthUsage(uBytesOut, uBytesIn);

    Asura_PrintfToBfr(acTemp, "%u/%u players - %.0ffps - in/out %u/%u bps", 64, true, uNumPlayers, uMaxPlayers, Asura_Timers::GetSmoothedFrameRate(), uBytesIn, uBytesOut);
    xTitle += acTemp;

    SetConsoleTitleA(xTitle.GetString());
}

// match: 0x017DA150
static bool ConsoleCmd_Host(bool bHelp)
{
    if (bHelp) {
        Asura_CommandConsole::Printf("Start hosting an online game.");
    } else {
        if (Asura_PCCLI_Manager::IsHosting()) {
            Asura_CommandConsole::Printf("A game is already being hosted.");
            return false;
        }

        if (Sniper2_MapRotation::GetNumMapsInRotation() == 0) {
            Asura_CommandConsole::Printf("Cannot host, no maps in map rotation");
            return false;
        }

        Asura_CommandConsole::Printf("Starting server...\n");

        Sniper2_Settings::SetNumberOfLocalPlayers(0);
        Sniper2_Settings::SetIsServer(true);
        Sniper2_Settings::SetExternalNetworkActive(true);
        Sniper2_Settings::SetIsSinglePlayer(false);

        Sniper2_Core::ForbidLeavingVoidState(false);
        Asura_PCCLI_Manager::SetHosting(true);
    }

    return true;
}

// match: 0x017DA320
static bool ConsoleCmd_StartMatch(bool bHelp)
{
    if (bHelp) {
        Asura_CommandConsole::Printf("Causes the game to switch from pre-game lobby to the load up the next map.");
    } else {
        if (!Asura_PCCLI_Manager::IsHosting()) {
            Asura_CommandConsole::PrintRaw(L"You must host before starting the match.");
            return false;
        }

        switch (Asura_Lobby_System::GetGameState()) {
        case ASURA_LOBBY_GAMESTATE_PLAYING:
            if (!Sniper2_Multiplayer_Game::IsMultiplayerMatchInProgress()) {
                Asura_CommandConsole::PrintRaw(L"Match still starting.");
                return false;
            }

            if (!Sniper2_Multiplayer_GameRules::GetForceEndMatch() && Sniper2_Multiplayer_Game::IsMultiplayerMatchInProgress()) {
                Asura_CommandConsole::PrintRaw(L"Match already started.");
                return false;
            }
            // fallthrough

        case ASURA_LOBBY_GAMESTATE_ENDING:
            Asura_CommandConsole::PrintRaw(L"Match currently ending.");
            return false;

        case ASURA_LOBBY_GAMESTATE_INVALID:
            break;

        default:
            Asura_CommandConsole::PrintRaw(L"Match still starting.");
            return false;
        }

        if (!Sniper2_FrontEnd_Lobby::Dedicated_CanStartGame()) {
            Asura_CommandConsole::Printf("Cannot start the match yet, check there are enough players and no team is empty.");
            return false;
        }

        Sniper2_FrontEnd_Lobby::Dedicated_RequestStartGame();
    }

    return true;
}

// match: 0x017DA530
static bool ConsoleCmd_EndMatch(bool bHelp)
{
    if (bHelp) {
        Asura_CommandConsole::Printf("Forces all players back to the pre-game screen");
    } else {
        switch (Asura_Lobby_System::GetGameState()) {
        case ASURA_LOBBY_GAMESTATE_PLAYING:
            if (!Sniper2_Multiplayer_Game::IsMultiplayerMatchInProgress()) {
                Asura_CommandConsole::PrintRaw(L"Match still starting.");
                return false;
            }

            if (!Sniper2_Multiplayer_GameRules::GetForceEndMatch() && Sniper2_Multiplayer_Game::GetEndGameState() == 8) {
                Sniper2_Multiplayer_GameRules::SetForceEndMatch(true);
                Asura_CommandConsole::PrintRaw(L"Ending the match...");
                return true;
            }
            // fallthrough

        case ASURA_LOBBY_GAMESTATE_ENDING:
            Asura_CommandConsole::PrintRaw(L"Match already ending.");
            break;

        case ASURA_LOBBY_GAMESTATE_INVALID:
            Asura_CommandConsole::PrintRaw(L"The match is not in progress");
            break;

        default:
            Asura_CommandConsole::PrintRaw(L"Match still starting.");
            break;
        }

        return false;
    }

    return true;
}

// match: 0x017DA660
static bool ConsoleCmd_MatchInfo(bool bHelp)
{
    if (bHelp) {
        Asura_CommandConsole::Printf("List current match settings.");
    } else {
        unsigned int uCurrentMap = Sniper2_MapRotation::GetMapRotationMapHashID(Sniper2_MapRotation::GetCurrentMapRotationSlot());
        GameType eGameType = Sniper2_MapRotation::GetMapRotationGametype(Sniper2_MapRotation::GetCurrentMapRotationSlot());

        const Sniper2_Asset_MetaData_Level *pxMapHeader = Sniper2_Asset_MetaData_Level::GetEnvironmentHeader(uCurrentMap, static_cast<unsigned char>(eGameType));
        if (pxMapHeader != NULL) {
            Asura_CommandConsole::Printf("    Current Map: %S (%S)  (%-2u players max) ", pxMapHeader->GetLocalisedName(), Sniper2_MapRotation::GetGametypeAbbreviatedName(eGameType), Sniper2_FrontEnd_Lobby::Dedicated_GetMaxPlayers());
        }

        Asura_CommandConsole::Printf(" Map time limit: %d minutes", Sniper2_FrontEnd_Lobby::Dedicated_GetTimeLimitSecs() / 60);
        Asura_CommandConsole::Printf("Map score limit: %d", Sniper2_FrontEnd_Lobby::Dedicated_GetScoreLimit());
    }

    return true;
}

// match: 0x017DA840
static bool ConsoleCmd_MaxPlayers(const unsigned int uPlayers, bool bInterrogate, bool bHelp)
{
    if (bHelp) {
        Asura_CommandConsole::Printf("Set the maximum number of players (%d-%d)", 1, 12);
    } else if (bInterrogate) {
        Asura_CommandConsole::Printf("Max players is currently %u", Sniper2_FrontEnd_Lobby::Dedicated_GetMaxPlayers());
        return false;
    } else {
        if (Asura_PCCLI_Manager::IsHosting()) {
            Asura_CommandConsole::Printf("Max players must be set before hosting");
            return false;
        }

        if (uPlayers < 1 || uPlayers > 12) {
            Asura_CommandConsole::Printf("Max players must be in the range %d - %d", 1, 12);
            return false;
        }

        Sniper2_FrontEnd_Lobby::Dedicated_SetMaxPlayers(uPlayers);
        Asura_CommandConsole::Printf("Max players is currently %u", Sniper2_FrontEnd_Lobby::Dedicated_GetMaxPlayers());
    }

    return true;
}

// match: 0x017DA070
void Asura_PCCLI_Manager::Project_AddConsoleCommands()
{
    Asura_CommandConsole::AddCmd(L"Dedicated.Host", ConsoleCmd_Host);
    Asura_CommandConsole::AddCmd(L"Dedicated.StartMatch", ConsoleCmd_StartMatch);
    Asura_CommandConsole::AddCmd(L"Dedicated.EndMatch", ConsoleCmd_EndMatch);
    Asura_CommandConsole::AddCmd(L"Dedicated.MatchInfo", ConsoleCmd_MatchInfo);
    Asura_CommandConsole::AddCmd(L"Dedicated.MaxPlayers", ConsoleCmd_MaxPlayers);

    Sniper2_MapRotation::AddConsoleCmdsAndVars();

    Asura_CommandConsole::RemoveCmd(L"ListVars");
    Asura_CommandConsole::RemoveCmd(L"Mute");
}

// match: 0x017DA940
bool Asura_PCCLI_Manager::Project_ShouldExecuteDefaultConfig()
{
    return false;
}

// match: 0x017DA970
bool Asura_PCCLI_Manager::Project_ShouldParseCommandLine()
{
    return false;
}

// match: 0x017DA9A0
bool Asura_PCCLI_Manager::Project_DisplayIntroText()
{
    Asura_CommandConsole::Printf(L"-----------------------------------------------");
    Asura_CommandConsole::Printf(L"      Sniper Elite 2 Dedicated Server");
    Asura_CommandConsole::Printf(L"-----------------------------------------------");
    Asura_CommandConsole::Printf(L" Build        - %S", Asura_BuildTimeAndDate);
    Asura_CommandConsole::Printf(L" Network ID   - %d", Asura_NetTransport_System::Project_GetVersionID());
    Asura_CommandConsole::Printf(L"-----------------------------------------------");
    Asura_CommandConsole::Printf(L" ");
    return true;
}
