#include "FrontEnd/Sniper2_Frontend_Multiplayer.h"
#include "FrontEnd/Sniper2_FrontEnd_InGame.h"
#include "FrontEnd/Sniper2_FrontEnd_Lobby.h"
#include "Interface/Asura_CommandConsole.h"
#include "Network/Asura_NetLinkManager.h"
#include "Network/Online/Asura_Lobby.h"
#include "Network/Online/Asura_Chat.h"
#include "GUIMenu/Asura_GUIMenu_System.h"
#include "Core/Sniper2_Settings.h"
#include "Core/Sniper2_Game_Core.h"
#include "Core/Sniper2_PlayerStats.h"
#include "Multiplayer/Sniper2_Multiplayer_Game.h"
#include "Multiplayer/Sniper2_Multiplayer_GameRules.h"
#include "Entity/PlayerInfo/Sniper2_ClientEntity_PlayerInfo.h"
#include "Entity/PlayerInfo/Sniper2_PlayerInfo_Stats.h"

// data: 0x019F6AC0
const float fSNIPER2_MATCH_END_COUNTDOWN_TIME = 15.0f;



























// match: 0x0166AC60
void Sniper2_FrontEnd_Multiplayer::AddCommands()
{

    Asura_CommandConsole::AddCmd(L"Sniper2.NetLink.Connect", Sniper2_FrontEnd_Multiplayer::Cmd_NetLinkConnect);
    Asura_CommandConsole::AddCmd(L"Sniper2.NetLink.IsConnected", Sniper2_FrontEnd_Multiplayer::Cmd_NetLinkIsConnected);
    Asura_CommandConsole::AddCmd(L"Sniper2.NetLink.IsConnectedFull", Sniper2_FrontEnd_Multiplayer::Cmd_NetLinkIsConnectedFull);

    Asura_CommandConsole::AddCmd(L"Frontend.MP.GameTimeRemaining", Sniper2_FrontEnd_Multiplayer::Cmd_GameTimeRemaining);
    Asura_CommandConsole::AddCmd(L"Frontend.MP.LocalPlayerKills", Sniper2_FrontEnd_Multiplayer::Cmd_LocalPlayerKills);
    Asura_CommandConsole::AddCmd(L"Frontend.MP.RemotePlayerKills", Sniper2_FrontEnd_Multiplayer::Cmd_RemotePlayerKills);
    Asura_CommandConsole::AddCmd(L"Frontend.MP.PlayerKills", Sniper2_FrontEnd_Multiplayer::Cmd_PlayerKills);

    Asura_CommandConsole::AddCmd(L"Frontend.MP.EndMatchCountdownZero", Sniper2_FrontEnd_Multiplayer::Cmd_EndMatchCountdownZero);
    Asura_CommandConsole::AddCmd(L"Frontend.MP.PopulateMatchEndTimer", Sniper2_FrontEnd_Multiplayer::Cmd_PopulateMatchEndTimer);

    Asura_CommandConsole::AddCmd(L"Frontend.MP.IsTeamVictorious", Sniper2_FrontEnd_Multiplayer::Cmd_IsTeamVictorious);
    Asura_CommandConsole::AddCmd(L"Frontend.MP.IsTeamMatchADraw", Sniper2_FrontEnd_Multiplayer::Cmd_IsTeamMatchADraw);
    Asura_CommandConsole::AddCmd(L"Frontend.MP.MatchEndPosition", Sniper2_FrontEnd_Multiplayer::Cmd_MatchEndPosition);
}
// match: 0x0166ADB0
void Sniper2_FrontEnd_Multiplayer::AddVariables()
{
}
// match: 0x0166ADE0
bool Sniper2_FrontEnd_Multiplayer::Cmd_NetLinkConnect(int iType, bool bHelp, bool bInterrogate)
{
    if (bHelp || bInterrogate)
    {
        Asura_CommandConsole::Printf("Initiate network startup with type (0 = Internet, 1 = LAN)");
    }
    else
    {
        if (iType < 0 || iType >= ASURA_NETLINK_NUM_TYPES)
        {
            Asura_CommandConsole::Printf("Invalid NetLink type");
            return false;
        }
        else
        {
            Sniper2_Settings::SetExternalNetworkActive(true);

            if (!Asura_NetLinkManager::IsConnected(ASURA_NETLINK_FULL))
            {


                Asura_NetLinkManager::Connect(0);
            }
        }
    }

    return true;
}
// match: 0x0166AEA0
bool Sniper2_FrontEnd_Multiplayer::Cmd_NetLinkIsConnected(bool bHelp)
{
    if (bHelp)
    {
        Asura_CommandConsole::Printf("Check if we have at least a basic connection to the back end");
    }
    else
    {
        bool bIsConnectedBasic = Asura_NetLinkManager::IsConnected(ASURA_NETLINK_BASIC);
        Asura_CommandConsole::PrintRaw(bIsConnectedBasic ? L"1" : L"0");
    }

    return true;
}
// match: 0x0166AF50
bool Sniper2_FrontEnd_Multiplayer::Cmd_NetLinkIsConnectedFull(bool bHelp)
{
    if (bHelp)
    {
        Asura_CommandConsole::Printf("Check if we have a full connection to the back end");
    }
    else
    {
        bool bIsConnectedFull = Asura_NetLinkManager::IsConnected(ASURA_NETLINK_FULL);
        Asura_CommandConsole::PrintRaw(bIsConnectedFull ? L"1" : L"0");
    }

    return true;
}
// match: 0x0166B000
bool Sniper2_FrontEnd_Multiplayer::Cmd_GameTimeRemaining(unsigned int uIndex, bool bInterrogate, bool bHelp) {
    if (bHelp || bInterrogate)
    {
        Asura_CommandConsole::Printf("List time remaining in match");
        return true;
    }
    else
    {
        if (uIndex == 0)
        {

            if (Sniper2_Multiplayer_GameRules::GetTimeLimitSecs() > 0)
            {
                float fMatchTimeRemaining = Sniper2_Multiplayer_Game::GetMatchTimeRemaining();

                if (fMatchTimeRemaining == 0.0f)
                {
                    Asura_CommandConsole::PrintRaw(L"00:00");
                }
                else
                {
                    int iMinutes = Asura_Maths::FloatToInt_Chop(fMatchTimeRemaining / 60.0f);
                    int iSeconds = Asura_Maths::FloatToInt_Chop(fMatchTimeRemaining - static_cast<float>(iMinutes * 60));
                    Asura_CommandConsole::Printf(L"%02d:%02d", iMinutes, iSeconds);
                }
            }
            else
            {
                Asura_CommandConsole::PrintRaw(L"");
            }
            return true;
        }
    }

    return false;
}
// match: 0x0166B1D0
bool Sniper2_FrontEnd_Multiplayer::Cmd_LocalPlayerKills(unsigned int uIndex, bool bInterrogate, bool bHelp)
{
    if (bHelp || bInterrogate)
    {
        Asura_CommandConsole::Printf("Return local players kill count in current game");
        return true;
    }
    else
    {
        if (uIndex == 0)
        {
            unsigned int uNumKills = Sniper2_PlayerStats_System::GetSessionStats().GetStat(SNIPER2_SD_KILLS);
            Asura_CommandConsole::Printf(L"%d", uNumKills);

            return true;
        }
    }

    return false;
}
// match: 0x0166B280
bool Sniper2_FrontEnd_Multiplayer::Cmd_RemotePlayerKills(unsigned int uIndex, bool bInterrogate, bool bHelp)
{
    if (bHelp || bInterrogate)
    {
        Asura_CommandConsole::Printf("Return remote players kill count in current game");
        return true;
    }
    else
    {

        const Asura_Lobby *pxLobby = Asura_Lobby_System::GetLobby();
        if (pxLobby != NULL)
        {
            Asura_Lobby_Player *pxOtherPlayer = pxLobby->FindPlayer(Sniper2_Game_Core::FindOtherPlayerGuid());
            if (pxOtherPlayer != NULL)
            {


                const Sniper2_Lobby_Player_Data *pxOtherPlayerData = reinterpret_cast<const Sniper2_Lobby_Player_Data *>(pxOtherPlayer->GetProjectClientData()); // RULE-EXCEPTION: R4, GetProjectClientData returns const unsigned char *
                if (pxOtherPlayerData != NULL)
                {
                    unsigned int uNumKills = pxOtherPlayerData->m_cKillCount;
                    Asura_CommandConsole::Printf(L"%d", uNumKills);
                    return true;
                }
            }
        }
    }


    return false;
}
// match: 0x0166B360
bool Sniper2_FrontEnd_Multiplayer::Cmd_PlayerKills(unsigned int uIndex, bool bInterrogate, bool bHelp)
{
    if (bHelp || bInterrogate)
    {
        Asura_CommandConsole::Printf("Return remote players kill count in current game");
    }
    else
    {

        const Asura_Lobby_Player *pxLobbyPlayer = Asura_Lobby_System::GetPlayerByIndex(uIndex);
        if (pxLobbyPlayer != NULL)
        {

            const Sniper2_Lobby_Player_Data *pxLobbyPlayerData = reinterpret_cast<const Sniper2_Lobby_Player_Data *>(pxLobbyPlayer->GetProjectClientData()); // RULE-EXCEPTION: R4, GetProjectClientData returns const unsigned char *
            if (pxLobbyPlayerData != NULL)
            {
                unsigned int uNumKills = pxLobbyPlayerData->m_cKillCount;
                Asura_CommandConsole::Printf(L"%d", uNumKills);
                return true;
            }
        }
    }


    return true;
}
// match: 0x0166B420
bool Sniper2_FrontEnd_Multiplayer::Cmd_EndMatchCountdownZero(bool bHelp)
{
    if (bHelp)
    {
        Asura_CommandConsole::Printf("Return true if time to return to lobby.");
    }
    else
    {
        Asura_CommandConsole::PrintRaw((Sniper2_FrontEnd_Multiplayer::GetMatchEndCountdownTime() - Sniper2_Multiplayer_Game::GetMatchEndTimeElapsed()) <= 0.0f ? L"1" : L"0");
    }

    return true;
}
// match: 0x0166B4E0
bool Sniper2_FrontEnd_Multiplayer::Cmd_PopulateMatchEndTimer(unsigned int uIndex, bool bInterrogate, bool bHelp)
{
    if (bHelp || bInterrogate)
    {
        Asura_CommandConsole::Printf("Populate listbox with end game time.");
    }
    else
    {
        if (uIndex == 0)
        {
            Asura_CommandConsole::Printf(L"%d", Asura_Maths::FloatToInt_Ceil(Sniper2_FrontEnd_Multiplayer::GetMatchEndCountdownTime() - Sniper2_Multiplayer_Game::GetMatchEndTimeElapsed()));
        }
        else
        {
            return false;
        }
    }

    return true;
}
// match: 0x0166B680
bool Sniper2_FrontEnd_Multiplayer::Cmd_IsTeamVictorious(bool bHelp)
{
    if (bHelp)
    {
        Asura_CommandConsole::Printf("Return true if local players team is victorious.");
        return true;
    }
    else
    {
        if (Sniper2_Settings::IsTeamGameType(4))
        {
            Sniper2_ClientEntity_PlayerInfo *pxClientPlayer = Sniper2_ClientEntity_PlayerInfo::FindEntity(Sniper2_Game_Core::GetPlayerGuid());
            if (pxClientPlayer != NULL)
            {
                Asura_CommandConsole::PrintRaw(Sniper2_Multiplayer_Game::GetWinningTeam() == pxClientPlayer->GetMultiplayerTeam() ? L"1" : L"0");
                return true;
            }
        }
    }

    return false;
}
// match: 0x0166B7A0
bool Sniper2_FrontEnd_Multiplayer::Cmd_IsTeamMatchADraw(bool bHelp)
{
    if (bHelp)
    {
        Asura_CommandConsole::Printf("Return true if team match is a draw.");
        return true;
    }
    else
    {
        if (Sniper2_Settings::IsTeamGameType(4))
        {
            Asura_CommandConsole::PrintRaw(Sniper2_Multiplayer_Game::GetWinningTeam() == Sniper2_Settings::SNIPER2_NUM_TEAMS ? L"1" : L"0");
            return true;
        }
    }

    return false;
}
// match: 0x0166B860
bool Sniper2_FrontEnd_Multiplayer::Cmd_MatchEndPosition(bool bHelp)
{
    if (bHelp)
    {
        Asura_CommandConsole::Printf("Return local players match position if a non-team game.");
        return true;
    }
    else
    {
        if (!Sniper2_Settings::IsTeamGameType(4))
        {
            unsigned int uNumPlayersInTeam = Sniper2_Multiplayer_Game::GetNumPlayersForTeam(Sniper2_Settings::SNIPER2_TEAM_ONE);
            for (unsigned int uIndex = 0; uIndex < uNumPlayersInTeam; ++uIndex)
            {
                if (Sniper2_Multiplayer_Game::GetTeamPlayerIndex(Sniper2_Settings::SNIPER2_TEAM_ONE, uIndex) == Sniper2_Game_Core::GetPlayerGuid())
                {
                    Asura_CommandConsole::Printf(L"%d", uIndex + 1);
                    return true;
                }
            }
        }
    }

    return false;
}
// match: 0x0166B950
float Sniper2_FrontEnd_Multiplayer::GetMatchEndCountdownTime()
{
    return fSNIPER2_MATCH_END_COUNTDOWN_TIME;
}
// match: 0x0166B990
bool Sniper2_FrontEnd_Multiplayer::IsScoreboardOpen()
{
    return Asura_GUIMenu_System::IsMenuPageOpenByID(Sniper2_FrontEnd_Multiplayer::GetScoreboardMenuID());
}
// match: 0x0166B9E0
void Sniper2_FrontEnd_Multiplayer::RequestScoreboardMenu()
{
    if (Sniper2_Settings::IsMultiPlayer())
    {
        unsigned int uScoreboard_Menu_ID = Sniper2_FrontEnd_Multiplayer::GetScoreboardMenuID();
        if (!Asura_GUIMenu_System::IsMenuPageOpenByID(uScoreboard_Menu_ID))
        {
            if (Sniper2_Settings::GetIsGameEnding())
            {
                Asura_GUIMenu_System::OpenMenuPage(uScoreboard_Menu_ID, false, false);
            }
        }
    }
}
// match: 0x0166BA80
void Sniper2_FrontEnd_Multiplayer::ReleaseScoreboardMenu(bool bCloseImediate)
{
    if (Sniper2_Settings::IsMultiPlayer() && !Sniper2_Settings::GetIsGameEnding())
    {
        Asura_GUIMenu_System::CloseMenuPage(Sniper2_FrontEnd_Multiplayer::GetScoreboardMenuID(), bCloseImediate);
    }
}
// match: 0x0166BB00
unsigned int Sniper2_FrontEnd_Multiplayer::GetScoreboardMenuID()
{
    switch (Sniper2_Settings::GetNumOfTeams())
    {
    case 1:
        return 0x34DCC046;
        break;

    case 2:
        return 0x34DCC047;
        break;

    case 3:
        return 0x34DCC048;
        break;

    case 4:
        return 0x34DCC049;
        break;

    default:
        break;
    }

    return 0;
}
// match: 0x0166BBD0
void Sniper2_FrontEnd_Multiplayer::RequestRespawnMenu()
{
    if (!Sniper2_Settings::GetIsGameEnding())
    {
        Sniper2_FrontEnd_InGame::ReleasePauseMenu(true);

        if (!Asura_GUIMenu_System::IsMenuPageOpenByID(0xFEBA0F94))
        {
            Asura_GUIMenu_System::OpenMenuPage(0xFEBA0F94, !(Sniper2_Settings::UseKillCamera() && Sniper2_Settings::UseBulletCamera()), false);
        }
    }
}
// match: 0x0166BCE0
void Sniper2_FrontEnd_Multiplayer::ReleaseRespawnMenu(bool bCloseImediate)
{
    if (Asura_GUIMenu_System::IsMenuPageOpenByID(0xFEBA0F94))
    {
        Asura_GUIMenu_System::CloseMenuPage(0xFEBA0F94, bCloseImediate);
    }
}
// match: 0x0166BD50
void Sniper2_FrontEnd_Multiplayer::RequestEndGameMenu()
{
    if (Sniper2_Settings::IsMultiPlayer() && Sniper2_Settings::GetIsGameEnding())
    {
        if (!Asura_GUIMenu_System::IsMenuPageOpenByID(0xCAD7D594))
        {
            Asura_GUIMenu_System::OpenMenuPage(0xCAD7D594, true, false);
        }
    }
}
// match: 0x0166BDE0
void Sniper2_FrontEnd_Multiplayer::ReleaseEndGameMenu(bool bCloseImediate)
{
    if (Sniper2_Settings::IsMultiPlayer())
    {
        Asura_GUIMenu_System::CloseMenuPage(0xCAD7D594, bCloseImediate);
    }
}
// match: 0x0166BE50
bool Sniper2_FrontEnd_Multiplayer::IsEndGameMenuOpen()
{
    return Asura_GUIMenu_System::IsMenuPageOpenByID(0xCAD7D594);
}

// match: 0x0166BEA0
void Sniper2_FrontEnd_Multiplayer::RequestSpamBox()
{
    if (!Asura_GUIMenu_System::IsMenuPageActive(0x881555E2))
    {
        Asura_GUIMenu_System::OpenMenuPage(0x881555E2, false, false);
    }
}
// match: 0x0166BF10
void Sniper2_FrontEnd_Multiplayer::ReleaseSpamBox(bool bCloseImediate)
{
    if (Asura_GUIMenu_System::IsMenuPageOpenByID(0x881555E2))
    {
        Asura_GUIMenu_System::CloseMenuPage(0x881555E2, bCloseImediate);
    }
}
// match: 0x0166BF80
void Sniper2_FrontEnd_Multiplayer::RequestChatEntry(bool bTeam)
{
    if (bTeam && !Sniper2_Settings::IsTeamGameType(4))
    {
        return;
    }

    if (!Asura_GUIMenu_System::IsMenuPageActive(0x8AD3AF4A))
    {
        unsigned char uVoiceChannel = 6;

        Sniper2_PlayerInfo_Stats *pxLocalStats = Sniper2_Game_Core::GetPlayerInfoStats(Sniper2_Game_Core::GetPlayerGuid());
        if (bTeam && pxLocalStats != NULL)
        {
            switch (pxLocalStats->GetMultiplayerTeam())
            {
            case Sniper2_Settings::SNIPER2_TEAM_ONE:
                uVoiceChannel = 1;
                break;
            case Sniper2_Settings::SNIPER2_TEAM_TWO:
                uVoiceChannel = 2;
                break;
            case Sniper2_Settings::SNIPER2_TEAM_THREE:
                uVoiceChannel = 3;
                break;
            case Sniper2_Settings::SNIPER2_TEAM_FOUR:
                uVoiceChannel = 4;
                break;
            }
        }

        Asura_Chat_System::SetLocalPlayersActiveChannel(ASURA_CHAT_ALL, uVoiceChannel);
        Asura_GUIMenu_System::OpenMenuPage(0x8AD3AF4A, true, false);
    }
}
// match: 0x0166C120
void Sniper2_FrontEnd_Multiplayer::ReleaseChatEntry()
{
    if (Asura_GUIMenu_System::IsMenuPageActive(0x8AD3AF4A))
    {
        Asura_GUIMenu_System::CloseMenuPage(0x8AD3AF4A, false);
        Asura_Chat_System::SetLocalPlayersActiveChannel(ASURA_CHAT_ALL, 6);
    }
}
