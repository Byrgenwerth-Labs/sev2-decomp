#include "Multiplayer/Sniper2_Multiplayer_Game.h"
#include "Network/Sniper2_Stats.h"
#include "Multiplayer/Sniper2_Multiplayer_GameMessageSystem.h"
#include "Multiplayer/Sniper2_Multiplayer_GameRules.h"
#include "Blueprint/Asura_Blueprint.h"
#include "Blueprint/Asura_Blueprint_System.h"
#include "Camera/Asura_Camera.h"
#include "Collections/Asura_Collection_ArrayWrapper.h"
#include "Core/Asura_Classified_List.h"
#include "Core/Asura_HashedList.h"
#include "Core/Asura_Hash.h"
#include "Core/Asura_SortAndSearch.h"
#include "Core/Asura_String.h"
#include "Core/Asura_TextureManagement.h"
#include "Core/Asura_Timers.h"
#include "Core/Sniper2_Core.h"
#include "Core/Sniper2_Game.h"
#include "Core/Sniper2_Game_Core.h"
#include "Core/Sniper2_PlayerStats.h"
#include "Core/Sniper2_Settings.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ClientEntity_Actor.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ServerEntity_Actor.h"
#include "Entity/PhysicalObject/Sniper2_ClientEntity_PhysicalObject.h"
#include "Entity/PlayerInfo/Sniper2_ClientEntity_PlayerInfo.h"
#include "Entity/PlayerInfo/Sniper2_PlayerInfo_Stats.h"
#include "Entity/PlayerInfo/Sniper2_ServerEntity_PlayerInfo.h"
#include "Entity/Sniper2_Messages.h"
#include "Entity/Sniper2_StaticMessage_Classes.h"
#include "FrontEnd/Sniper2_FrontEnd_InGame.h"
#include "FrontEnd/Sniper2_FrontEnd_Lobby.h"
#include "FrontEnd/Sniper2_Frontend_Multiplayer.h"
#include "GUIMenu/Asura_GUIMenu_Element_Image.h"
#include "GUIMenu/Asura_GUIMenu_System.h"
#include "GUIMenu/Asura_GUIMenu_Widget_ListBox.h"
#include "Interface/Asura_CommandConsole.h"
#include "Network/Asura_NetLinkManager.h"
#include "Network/Asura_Network.h"
#include "Network/Online/Asura_Lobby.h"
#include "Network/Sniper2_Leaderboards.h"
#include "Rendering/Asura_Viewport.h"
#include "SpecialFX/Asura_FullScreenSFX_System.h"

// guess: macros in this file: the assert texts name them, the PDB records no constant
#define SNIPER2_LOBBY_MAX_TEAMS 2
#define SNIPER2_LOBBY_MAX_PLAYERS 2

// data: 0x01A3A624
static float dbg_fOverLoadTimeout = 3.0f;
// data: 0x01A3A5A4
static unsigned int g_auFixedStats[4][3] = {{SNIPER2_STATID_TOTAL_MISSION_SCORE, SNIPER2_STATID_HIGHEST_SCORE_SNIPER_SHOT, SNIPER2_STATID_LONGEST_DISTANCE_SNIPER_SHOT}, {SNIPER2_STATID_KILLS, SNIPER2_STATID_WAVES_COMPLETED, SNIPER2_STATID_PLAYER_REVIVALS}, {SNIPER2_STATID_TOTAL_MISSION_SCORE, SNIPER2_STATID_PARTS_COLLECTED, SNIPER2_STATID_INVALID}, {SNIPER2_STATID_TOTAL_MISSION_SCORE, SNIPER2_STATID_TAGGED_KILLS, SNIPER2_STATID_INVALID}};

// data: 0x01E6A720
bool Sniper2_Multiplayer_Game::s_bInitialised;
// data: 0x01E6A721
bool Sniper2_Multiplayer_Game::s_bMultiplayerMatchInProgress;
// data: 0x01E6A722
bool Sniper2_Multiplayer_Game::s_bAllPlayersLoadedIntoGame;
// data: 0x01E6A723
bool Sniper2_Multiplayer_Game::s_bEndGameMessageSent;
// data: 0x01E6A724
unsigned int Sniper2_Multiplayer_Game::s_uInitialPlayerCount;
// data: 0x01E6A728
bool Sniper2_Multiplayer_Game::s_bEndGameStatsCalculated;
// data: 0x01A3A628
unsigned int Sniper2_Multiplayer_Game::s_uEndGameState = SNIPER2_NUM_ENDGAME_STATES;
// data: 0x01E6A72C
int Sniper2_Multiplayer_Game::s_iRemainingEnemies;
// data: 0x01E6A730
int Sniper2_Multiplayer_Game::s_iKillTallyAutoTagThreshold;
// data: 0x01E6A734
float Sniper2_Multiplayer_Game::m_fMVPRatio;
// data: 0x01A3A62C
Sniper2_Settings::Team Sniper2_Multiplayer_Game::m_eWinningTeam = Sniper2_Settings::SNIPER2_NUM_TEAMS;






// data: 0x01E6A760
Asura_Collection_ArrayWrapper<wchar_t,32> Sniper2_Multiplayer_Game::m_aswzPlayerNameMVP;



// data: 0x01E6A7A0
Asura_Collection_ArrayWrapper<Sniper2_Multiplayer_Team *,2> Sniper2_Multiplayer_Game::m_apxTeams;



// match: 0x017AACA0
void Sniper2_Multiplayer_Game::Initialise()
{

















    s_bMultiplayerMatchInProgress = false;
    s_bAllPlayersLoadedIntoGame = false;
    s_bEndGameMessageSent = false;
    s_bEndGameStatsCalculated = false;
    SetEndGameState(SNIPER2_NUM_ENDGAME_STATES);


    for (unsigned int uidx = 0u; uidx < SNIPER2_LOBBY_MAX_TEAMS; ++uidx) {

        m_apxTeams[uidx] = new Sniper2_Multiplayer_Team(static_cast<Sniper2_Settings::Team>(uidx), SNIPER2_LOBBY_MAX_PLAYERS);
    }

    const Asura_Blueprint *pxTaggingBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(0xA3B4CCB5, 0x2E06D1);
    if (pxTaggingBlueprint != NULL) {

        s_iKillTallyAutoTagThreshold = pxTaggingBlueprint->GetParameterAsInt(0x2170E140, 5);
    }

    ResetRemainingEnemies();




    const Sniper2_Lobby_Player_Data *pxPlayerData = reinterpret_cast<const Sniper2_Lobby_Player_Data *>(Asura_Lobby_System::GetLocalPlayersProjectData()); // RULE-EXCEPTION: R4, Asura lobby API returns const unsigned char* project client data buffer
    if (pxPlayerData != NULL) {

        Sniper2_Lobby_Player_Data xNewPlayerData = *pxPlayerData;
        xNewPlayerData.m_cKillCount = 0;
        xNewPlayerData.m_uStat0 = 0u;
        xNewPlayerData.m_uStat1 = 0u;
        xNewPlayerData.m_uStat2 = 0u;
        Asura_Lobby_System::SetLocalPlayersProjectData(&xNewPlayerData);
    }


    s_bInitialised = true;
}
// match: 0x017AAEA0
void Sniper2_Multiplayer_Game::Update()
{
    if (!Sniper2_Settings::IsMultiPlayer()) {

        return;
    }






    if (s_bInitialised) {

        for (unsigned int uidx = 0u; uidx < SNIPER2_LOBBY_MAX_TEAMS; ++uidx) {

            if (m_apxTeams[uidx] != NULL) {

                m_apxTeams[uidx]->Update();
            }
        }
    }




    const Sniper2_Lobby_Player_Data *pxPlayerData = reinterpret_cast<const Sniper2_Lobby_Player_Data *>(Asura_Lobby_System::GetLocalPlayersProjectData()); // RULE-EXCEPTION: R4, Asura lobby API returns const unsigned char* project client data buffer



    if (pxPlayerData != NULL) {

        Sniper2_Lobby_Player_Data xNewPlayerData = *pxPlayerData;
        xNewPlayerData.m_cKillCount = static_cast<char>(Sniper2_PlayerStats_System::GetSessionStats().GetStat(SNIPER2_SD_KILLS));
        Asura_Lobby_System::SetLocalPlayersProjectData(&xNewPlayerData);
    }



    if (Sniper2_Game::GetState() != SNIPER2_GAMESTATE_PLAYING || !Asura_FullScreenSFX_System::IsFadeComplete()) {


        if (Sniper2_Game_Core::AnyPlayerPaused() && !Sniper2_FrontEnd_InGame::IsPauseMenuOpen(true)) {

            Sniper2_FrontEnd_InGame::RequestPauseMenu();
        }
    }


    if (GetEndGameState() != SNIPER2_NUM_ENDGAME_STATES && !s_bEndGameStatsCalculated) {

        if (GetMatchEndTimeElapsed() > 1.0f) {

            CalculateEndGameStats();
        }
    }



    if (Asura_Network::IsDedicatedServer()) {

        if (Sniper2_FrontEnd_Multiplayer::GetMatchEndCountdownTime() - GetMatchEndTimeElapsed() <= 0.0f) {

            if (Sniper2_Core::GetGamestate() == SNIPER2_GAMESTATE_IN_GAME && Sniper2_Core::GetPendingGamestate() != SNIPER2_GAMESTATE_FRONT_END) {

                Sniper2_Core::RequestState(SNIPER2_GAMESTATE_DEDICATEDLOBBY);
            }
        }
    }

}
// match: 0x017AB140
void Sniper2_Multiplayer_Game::Shutdown()
{


    if (Asura_Lobby_System::IsInitialised() && Asura_Lobby_System::GetState() == ASURA_LOBBY_STATE_PLAYING_GAME && Asura_NetLinkManager::IsConnected(ASURA_NETLINK_FULL)) {

        Asura_Lobby_System::CompletedGame(false);
        Asura_Lobby_System::EndGame();
    }
    Asura_Lobby_System::LeavePostGameState(false);


    for (unsigned int uidx = 0u; uidx < SNIPER2_LOBBY_MAX_TEAMS; ++uidx) {

        delete m_apxTeams[uidx];
        m_apxTeams[uidx] = NULL;
    }










    s_bInitialised = false;
}
// match: 0x017AB2E0
void Sniper2_Multiplayer_Game::Reset()
{
    s_bMultiplayerMatchInProgress = true;

    s_bEndGameMessageSent = false;
    s_bEndGameStatsCalculated = false;


    SetEndGameState(SNIPER2_NUM_ENDGAME_STATES);
    Sniper2_Settings::SetIsGameEnding(false);

    s_iRemainingEnemies = -1;
}
// match: 0x017AB360
void Sniper2_Multiplayer_Game::AddConsoleCmdsAndVars()
{
    Asura_CommandConsole::AddVar(L"Sniper2.Multiplayer.EndGameStatsCalculated", &s_bEndGameStatsCalculated);

    Asura_CommandConsole::AddCmd(L"Sniper2.Multiplayer.MVPName", Cmd_GetMVPName);
    Asura_CommandConsole::AddCmd(L"Sniper2.Multiplayer.MVPScore", Cmd_GetMVPScore);
}
// match: 0x017AB3F0
void Sniper2_Multiplayer_Game::BeginMultiplayerMatch()
{

    s_bMultiplayerMatchInProgress = true;


    Sniper2_ServerEntity_PlayerInfo::ResetMultiplayerInfoForAllPlayers();

    s_bEndGameMessageSent = false;
    s_bEndGameStatsCalculated = false;


    Sniper2_Multiplayer_GameRules::SetForceEndMatch(false);
    SetEndGameState(SNIPER2_NUM_ENDGAME_STATES);


    s_uInitialPlayerCount = Sniper2_ClientEntity_PlayerInfo::GetList()->GetNumEntries();

    Asura_GUIMenu_System::OpenMenuPage(0x960D01FE, false, false);
}
// match: 0x017AB4E0
bool Sniper2_Multiplayer_Game::CheckMultiplayerMatchStatus()
{
    if (!Asura_Network::IsServer()) {

        ASURA_ASSERT(!Asura_Network::IsServer(), "Only the server should be checking the status of a multiplayer match");
        return false;
    }

    bool bShouldEndGame = false;
    if (!s_bEndGameMessageSent) {

        bShouldEndGame = ShouldEndMultiplayerMatch();
        if (bShouldEndGame) {

            Asura_Message *pxMsg = Asura_Network::CreateMessage(SNIPER2_MSGID_END_LEVEL, sizeof(Sniper2_Message_EndLevel), 0, NULL);
            if (pxMsg != NULL) {

                Sniper2_Message_EndLevel *pxMsgData = static_cast<Sniper2_Message_EndLevel *>(pxMsg->GetData());
                pxMsgData->Initialise(NULL);

                const unsigned int uEndGameState = GetEndGameState();



                pxMsgData->SetIsSuccess(uEndGameState != SNIPER2_ENDGAME_PLAYER_DIED && uEndGameState != SNIPER2_ENDGAME_ALL_PLAYERS_INCAPACITATED && uEndGameState != SNIPER2_ENDGAME_LACKOFPLAYERS && uEndGameState != SNIPER2_ENDGAME_PLAYERALONE);
                pxMsgData->SetEndGameState(uEndGameState);

                pxMsg->SetToGuid(0u);
                pxMsg->SetFromGuid(0u);

                pxMsg->UseGuaranteedDelivery();
                Asura_Network::Send(pxMsg, true, true);
            }


            Asura_CommandConsole::PrintRaw(L"Match ending.");

            s_bEndGameMessageSent = true;
        }
    }
    return bShouldEndGame;
}
// match: 0x017AB6C0
void Sniper2_Multiplayer_Game::EndMultiplayerMatch()
{

    if (!s_bMultiplayerMatchInProgress) {

        return;
    }


    s_bMultiplayerMatchInProgress = false;

    Asura_GUIMenu_System::CloseMenuPage(0x960D01FE, false);


    bool bGameCompleted = true;
    if (GetEndGameState() == SNIPER2_NUM_ENDGAME_STATES) {

        bGameCompleted = false;
        Asura_Message *pxMessage = Asura_Network::CreateMessage(ASURA_MSG_DESTRUCT, 0u, 0, NULL);
        if (pxMessage != NULL) {

            pxMessage->SetToGuid(Sniper2_Game_Core::GetPlayerGuid());
            pxMessage->SetFromGuid(Sniper2_Game_Core::GetPlayerGuid());
            pxMessage->UseGuaranteedDelivery();
            Asura_Network::Send(pxMessage, true, true);
        }
    }


    if (Asura_Lobby_System::IsInitialised() && Asura_NetLinkManager::IsConnected(ASURA_NETLINK_FULL)) {

        Asura_Lobby_System::CompletedGame(bGameCompleted);
        Asura_Lobby_System::EndGame();
    }

}
// match: 0x017AB7E0
float Sniper2_Multiplayer_Game::GetMatchTimeRemaining()
{
    float fMatchTime = Sniper2_Game_Core::GetMatchTimeElapsed();
    float fRemainingMatchTime = Sniper2_Multiplayer_GameRules::GetTimeLimitSecs() - fMatchTime;
    return (0.0f > fRemainingMatchTime) ? 0.0f : fRemainingMatchTime;
}
// match: 0x017AB8A0
float Sniper2_Multiplayer_Game::GetMatchEndTimeElapsed()
{
    if (Sniper2_Game_Core::GetGameEndTime() != 0.0f) {

        return Asura_Timers::GetServerAbsoluteTime() - Sniper2_Game_Core::GetGameEndTime();
    }

    return 0.0f;
}
// match: 0x017AB960
bool Sniper2_Multiplayer_Game::CheckOtherPlayerBackInLobby()
{

    return CheckOtherPlayerLobbyState(ASURA_LOBBY_STATE_PRE_GAME);



}
// match: 0x017AB9B0
bool Sniper2_Multiplayer_Game::CheckOtherPlayerLeftLobby()
{

    if (Asura_Lobby_System::IsInitialised()) {

        return Asura_Lobby_System::GetNumPlayers() < s_uInitialPlayerCount;
    }


    return false;
}
// match: 0x017ABA20
bool Sniper2_Multiplayer_Game::CheckOtherPlayerLobbyState(unsigned int uLobbyState)
{

    if (Asura_Lobby_System::IsInitialised()) {

        unsigned int uLocalPlayerGuid = Sniper2_Game_Core::GetPlayerGuid();
        for (unsigned int uPlayerIndex = 0u; uPlayerIndex < Asura_Lobby_System::GetNumPlayers(); ++uPlayerIndex) {

            const Asura_Lobby_Player *pxPlayer = Asura_Lobby_System::GetPlayerByIndex(uPlayerIndex);
            if (pxPlayer != NULL && pxPlayer->GetClientGuid() != uLocalPlayerGuid) {

                const Sniper2_Lobby_Player_Data *pxPlayerData = reinterpret_cast<const Sniper2_Lobby_Player_Data *>(pxPlayer->GetProjectClientData()); // RULE-EXCEPTION: R4, Asura lobby API returns const unsigned char* project client data buffer
                if (pxPlayerData != NULL && pxPlayerData->m_cPlayerLobbyStatus == static_cast<int>(uLobbyState)) {


                    return true;
                }
            }
        }
    }


    return false;
}

// match: 0x017ABB00
void Sniper2_Multiplayer_Game::AddPlayerToTeam(Sniper2_Settings::Team eTeam, unsigned int uPlayerGuid)
{
    ASURA_ASSERT(eTeam < SNIPER2_LOBBY_MAX_TEAMS, "Invalid team.");
    if (eTeam < Sniper2_Settings::SNIPER2_TEAM_ONE || eTeam >= SNIPER2_LOBBY_MAX_TEAMS || !s_bInitialised) {

        return;
    }

    if (m_apxTeams[eTeam] != NULL) {

        m_apxTeams[eTeam]->AddPlayer(uPlayerGuid);
    }
}
// match: 0x017ABC00
void Sniper2_Multiplayer_Game::RemovePlayerFromTeam(Sniper2_Settings::Team eTeam, unsigned int uPlayerGuid)
{
    ASURA_ASSERT(eTeam < SNIPER2_LOBBY_MAX_TEAMS, "Invalid team.");
    if (eTeam < Sniper2_Settings::SNIPER2_TEAM_ONE || eTeam >= SNIPER2_LOBBY_MAX_TEAMS || !s_bInitialised) {

        return;
    }

    if (m_apxTeams[eTeam] != NULL) {

        m_apxTeams[eTeam]->RemovePlayer(uPlayerGuid);
    }
}
// match: 0x017ABD00
unsigned int Sniper2_Multiplayer_Game::GetTeamPoints(Sniper2_Settings::Team eTeam)
{
    ASURA_ASSERT(eTeam < SNIPER2_LOBBY_MAX_TEAMS, "Invalid team.");
    if (eTeam < Sniper2_Settings::SNIPER2_TEAM_ONE || eTeam >= SNIPER2_LOBBY_MAX_TEAMS || !s_bInitialised) {

        return 0u;
    }

    return (m_apxTeams[eTeam] != NULL) ? m_apxTeams[eTeam]->GetTeamPoints() : 0u;
}
// match: 0x017ABE50
unsigned int Sniper2_Multiplayer_Game::GetTeamColour(Sniper2_Settings::Team eTeam)
{
    ASURA_ASSERT(eTeam < SNIPER2_LOBBY_MAX_TEAMS, "Invalid team.");
    if (eTeam < Sniper2_Settings::SNIPER2_TEAM_ONE || eTeam >= SNIPER2_LOBBY_MAX_TEAMS || !s_bInitialised) {

        return 0xFFFFFFFF;
    }

    return (m_apxTeams[eTeam] != NULL) ? m_apxTeams[eTeam]->GetTeamColour() : 0xFFFFFFFF;
}
// match: 0x017ABFA0
void Sniper2_Multiplayer_Game::IncreaseTeamPoints(Sniper2_Settings::Team eTeam, unsigned int uPoints)
{
    ASURA_ASSERT(eTeam < SNIPER2_LOBBY_MAX_TEAMS, "Invalid team.");
    if (eTeam < Sniper2_Settings::SNIPER2_TEAM_ONE || eTeam >= SNIPER2_LOBBY_MAX_TEAMS || !s_bInitialised) {

        return;
    }

    if (m_apxTeams[eTeam] != NULL) {

        m_apxTeams[eTeam]->IncreaseTeamPoints(uPoints);
    }
}
// match: 0x017AC150
unsigned int Sniper2_Multiplayer_Game::GetTeamPlayerIndex(Sniper2_Settings::Team eTeam, unsigned int uIndexInTeam)
{
    ASURA_ASSERT(eTeam < SNIPER2_LOBBY_MAX_TEAMS, "Invalid team.");
    ASURA_ASSERT(uIndexInTeam < SNIPER2_LOBBY_MAX_PLAYERS, "Invalid team player index.");
    if (eTeam < Sniper2_Settings::SNIPER2_TEAM_ONE || eTeam >= SNIPER2_LOBBY_MAX_TEAMS || !s_bInitialised) {

        return ASURA_GUID_UNREGISTERED;
    }

    return (m_apxTeams[eTeam] != NULL) ? m_apxTeams[eTeam]->GetPlayerMapping(uIndexInTeam) : ASURA_GUID_UNREGISTERED;
}
// match: 0x017AC2D0
void Sniper2_Multiplayer_Game::DataUpdatedForTeam(Sniper2_Settings::Team eTeam)
{
    ASURA_ASSERT(eTeam < SNIPER2_LOBBY_MAX_TEAMS, "Invalid team.");
    if (eTeam < Sniper2_Settings::SNIPER2_TEAM_ONE || eTeam >= SNIPER2_LOBBY_MAX_TEAMS || !s_bInitialised) {

        return;
    }

    if (m_apxTeams[eTeam] != NULL) {

        m_apxTeams[eTeam]->DataUpdated();
    }
}
// match: 0x017AC3C0
unsigned int Sniper2_Multiplayer_Game::GetNumPlayersForTeam(Sniper2_Settings::Team eTeam)
{
    ASURA_ASSERT(eTeam < SNIPER2_LOBBY_MAX_TEAMS, "Invalid team.");
    if (eTeam < Sniper2_Settings::SNIPER2_TEAM_ONE || eTeam >= SNIPER2_LOBBY_MAX_TEAMS || !s_bInitialised) {

        return 0u;
    }

    return (m_apxTeams[eTeam] != NULL) ? m_apxTeams[eTeam]->GetNumPlayers() : 0u;
}
// match: 0x017AC510
Sniper2_Team_Player_Mapping_Data *Sniper2_Multiplayer_Game::GetTeamPlayerMappingData(Sniper2_Settings::Team eTeam, unsigned int uIndexInTeam)
{
    ASURA_ASSERT(eTeam < SNIPER2_LOBBY_MAX_TEAMS, "Invalid team.");
    ASURA_ASSERT(uIndexInTeam < SNIPER2_LOBBY_MAX_PLAYERS, "Invalid team player index.");
    if (eTeam < Sniper2_Settings::SNIPER2_TEAM_ONE || eTeam >= SNIPER2_LOBBY_MAX_TEAMS || !s_bInitialised) {

        return NULL;
    }

    return (m_apxTeams[eTeam] != NULL) ? m_apxTeams[eTeam]->GetPlayerMappingData(uIndexInTeam) : NULL;
}
// match: 0x017AC680
bool Sniper2_Multiplayer_Game::ShouldEndMultiplayerMatch()
{



    if (!s_bAllPlayersLoadedIntoGame) {


        if (Asura_Lobby_System::IsInitialised() && Sniper2_Settings::GetIsUsingGameFrontEnd()) {

            unsigned int uNumGamePlayers = 0u;
            Asura_Hashed_List_ConstIt<Sniper2_ServerEntity_PlayerInfo> xPlayerIt(Sniper2_ServerEntity_PlayerInfo::GetList(), true);
            for (; !xPlayerIt.Done(); xPlayerIt.Next()) {

                if (!xPlayerIt.GetCurrent()->IsAI()) {

                    ++uNumGamePlayers;
                }
            }

            if (uNumGamePlayers >= Asura_Lobby_System::GetNumPlayers()) {

                ASURA_ASSERT(uNumGamePlayers == Asura_Lobby_System::GetNumPlayers(), "More game players than lobby players, should be impossible.");
                s_bAllPlayersLoadedIntoGame = true;
            }
        }
    }





    SetEndGameState(SNIPER2_NUM_ENDGAME_STATES);


    if (Asura_Network::IsServer()) {

        if (Sniper2_Multiplayer_GameRules::GetForceEndMatch()) {

            SetEndGameState(SNIPER2_ENDGAME_FORCEENDMATCH);
            Sniper2_Multiplayer_GameRules::SetForceEndMatch(false);
            return true;
        }

        if (CheckTimeLimit()) {

            SetEndGameState(SNIPER2_ENDGAME_TIMELIMIT);
            return true;
        }

        if (CheckScoreLimit()) {

            SetEndGameState(SNIPER2_ENDGAME_SCORELIMIT);
            return true;
        }


        if (!Asura_Lobby_System::IsHostingDedicatedServer()) {



            if (CheckEmptyGame()) {

                SetEndGameState(SNIPER2_ENDGAME_LACKOFPLAYERS);
                return true;
            }
        }

        if (Sniper2_Settings::IsCoop()) {

            if (CheckAnyPlayerDied()) {

                SetEndGameState(SNIPER2_ENDGAME_PLAYER_DIED);
                return true;
            }

            if (CheckAllPlayersIncapacitated()) {

                SetEndGameState(SNIPER2_ENDGAME_ALL_PLAYERS_INCAPACITATED);
                return true;
            }
        }
    }


    return false;
}
// match: 0x017AC980
bool Sniper2_Multiplayer_Game::CheckTimeLimit()
{

    if (Sniper2_Multiplayer_GameRules::GetTimeLimitSecs() > 0) {

        float fMatchTime = Sniper2_Game_Core::GetMatchTimeElapsed();


        if (fMatchTime >= Sniper2_Multiplayer_GameRules::GetTimeLimitSecs()) {

            return true;
        }
    }

    return false;
}
// match: 0x017ACA10
bool Sniper2_Multiplayer_Game::CheckScoreLimit()
{


    if (Sniper2_Multiplayer_GameRules::GetScoreLimit() > 0) {

        unsigned int uMaxScore = 0u;
        if (Sniper2_Settings::IsTeamGameType(SNIPER2_NUM_GAMETYPES)) {

            for (unsigned int uIdx = 0u; uIdx < SNIPER2_LOBBY_MAX_TEAMS; ++uIdx) {

                uMaxScore = Asura_Maths::Max(uMaxScore, GetTeamPoints(static_cast<Sniper2_Settings::Team>(uIdx)));
            }
        }
        else {

            Asura_Hashed_List_ConstIt<Sniper2_ServerEntity_PlayerInfo> xPlayerInfoConstIt(Sniper2_ServerEntity_PlayerInfo::GetList(), true);

            while (!xPlayerInfoConstIt.Done()) {

                const Sniper2_ServerEntity_PlayerInfo *pxPlayerInfo = xPlayerInfoConstIt.GetCurrent();
                ASURA_ASSERT(pxPlayerInfo, "Invalid player info pointer");
                if (pxPlayerInfo != NULL) {

                    uMaxScore = Asura_Maths::Max(uMaxScore, GetGameModeScore(&pxPlayerInfo->GetStats()));
                }
                xPlayerInfoConstIt.Next();
            }
        }

        if (uMaxScore >= Sniper2_Multiplayer_GameRules::GetScoreLimit()) {

            return true;
        }
    }

    return false;
}

// match: 0x017ACC80
bool Sniper2_Multiplayer_Game::CheckEmptyGame()
{
    GameType eGameType = Sniper2_Settings::GetGameType();
    unsigned int uMinNumPlayers = Sniper2_Settings::GetGameTypeMinimumPlayers(eGameType);
    if (eGameType == SNIPER2_NUM_GAMETYPES) {


        uMinNumPlayers = Sniper2_Settings::GetGameTypeMinimumPlayers(SNIPER2_GAMETYPE_COOP);
    }
    if (s_bAllPlayersLoadedIntoGame) {

        unsigned int uPlayerCount = 0u;
        Asura_Hashed_List_ConstIt<Sniper2_ServerEntity_PlayerInfo> xListIt(Sniper2_ServerEntity_PlayerInfo::GetList(), true);
        while (!xListIt.Done()) {

            ++uPlayerCount;
            xListIt.Next();
        }
        if (uPlayerCount < uMinNumPlayers) {

            return true;
        }






        if (Asura_Lobby_System::IsInitialised()) {

            if (Asura_Lobby_System::GetNumPlayers() < uMinNumPlayers) {

                return true;
            }
        }

    }

    return false;
}
// match: 0x017ACE00
bool Sniper2_Multiplayer_Game::CheckAnyPlayerDied()
{
    Asura_Hashed_List_ConstIt<Sniper2_ServerEntity_PlayerInfo> xIt(Sniper2_ServerEntity_PlayerInfo::GetList(), true);
    while (!xIt.Done()) {

        const Sniper2_ServerEntity_PlayerInfo *pxInfo = xIt.GetCurrent();
        xIt.Next();
        if (pxInfo != NULL && !pxInfo->IsPlayerAlive()) return true;
    }

    return false;
}
// match: 0x017ACF10
bool Sniper2_Multiplayer_Game::CheckAllPlayersIncapacitated()
{
    Asura_Hashed_List_ConstIt<Sniper2_ServerEntity_PlayerInfo> xIt(Sniper2_ServerEntity_PlayerInfo::GetList(), true);
    bool bAllPlayersIncapacitated = true;
    while (!xIt.Done()) {

        const Sniper2_ServerEntity_PlayerInfo *pxInfo = xIt.GetCurrent();
        xIt.Next();

        if (pxInfo != NULL) {

            const Sniper2_ServerEntity_Actor *pxActor = pxInfo->GetPuppet();
            if (pxActor != NULL && !pxActor->IsIncapacitated()) {

                bAllPlayersIncapacitated = false;
                break;
            }
        }
    }

    return bAllPlayersIncapacitated;
}
// match: 0x017AD020
unsigned int Sniper2_Multiplayer_Game::GetGameModeScoreType()
{
    unsigned int uScoreType = SNIPER2_NUM_SCORETYPES;

    switch (Sniper2_Settings::GetGameType()) {

    case SNIPER2_GAMETYPE_COOP:
        uScoreType = SNIPER2_SCORETYPE_KILLS;
    }




    return uScoreType;
}
// match: 0x017AD090
unsigned int Sniper2_Multiplayer_Game::GetGameModeScore(const Sniper2_PlayerInfo_Stats *pxPlayerStats)
{
    unsigned int uScore = 0u;
    return uScore;
}
// match: 0x017AD0D0
void Sniper2_Multiplayer_Game::CalculateEndGameStats()
{
    if (s_bEndGameStatsCalculated) {

        return;
    }




    const Sniper2_Lobby_Player_Data *pxPlayerData = reinterpret_cast<const Sniper2_Lobby_Player_Data *>(Asura_Lobby_System::GetLocalPlayersProjectData()); // RULE-EXCEPTION: R4, Asura lobby API returns const unsigned char* project client data buffer
    if (pxPlayerData != NULL) {

        Sniper2_Lobby_Player_Data xNewPlayerData = *pxPlayerData;
        unsigned int uCurrentGameType = Sniper2_Settings::GetGameType();
        if (uCurrentGameType < SNIPER2_NUM_GAMETYPES) {


            unsigned int uStatID = g_auFixedStats[uCurrentGameType][0];
            xNewPlayerData.m_uStat0 = Sniper2_Leaderboards::GetStatResultById(uStatID, ASURA_GUID_UNREGISTERED);

            uStatID = g_auFixedStats[uCurrentGameType][1];
            xNewPlayerData.m_uStat1 = Sniper2_Leaderboards::GetStatResultById(uStatID, ASURA_GUID_UNREGISTERED);


            uStatID = g_auFixedStats[uCurrentGameType][2];
            xNewPlayerData.m_uStat2 = 0u;
            if (uStatID != SNIPER2_STATID_INVALID) {

                xNewPlayerData.m_uStat2 = Sniper2_Leaderboards::GetStatResultById(uStatID, ASURA_GUID_UNREGISTERED);
            }

            Asura_Lobby_System::SetLocalPlayersProjectData(&xNewPlayerData);
        }
    }


    s_bEndGameStatsCalculated = true;
}
// match: 0x017AD260
bool Sniper2_Multiplayer_Game::Cmd_GetMVPName(unsigned int uIndex, bool bInterrogate, bool bHelp)
{
    if (bHelp || bInterrogate) {

        Asura_CommandConsole::PrintRaw(L"List most valuable players name.");
        return true;

    } else {

        if (uIndex == 0u) {

            Asura_CommandConsole::PrintRaw(m_aswzPlayerNameMVP.GetFront());
            return true;
        }
    }

    return false;
}
// match: 0x017AD300
bool Sniper2_Multiplayer_Game::Cmd_GetMVPScore(unsigned int uIndex, bool bInterrogate, bool bHelp)
{
    if (bHelp || bInterrogate) {

        Asura_CommandConsole::PrintRaw(L"List most valuable players score.");
        return true;

    } else {

        if (uIndex == 0u) {

            Asura_CommandConsole::Printf("%.2f", m_fMVPRatio);
            return true;
        }
    }

    return false;
}
// match: 0x017AD3A0
void Sniper2_Multiplayer_Game::CalculateRemainingEnemies()
{

    s_iRemainingEnemies = 0;


    Asura_Classified_List_It<Sniper2_ClientEntity_PhysicalObject> xPhysObjIt(Sniper2_ClientEntity_PhysicalObject::GetList(), true);
    while (!xPhysObjIt.Done()) {

        const Sniper2_ClientEntity_PhysicalObject *pxPhysicalObject = xPhysObjIt.GetCurrent();
        xPhysObjIt.Next();

        if (pxPhysicalObject->IsHostileToPlayer(true)) {

            ++s_iRemainingEnemies;
        }
    }
}

// match: 0x017AD4B0
Sniper2_Multiplayer_Team::Sniper2_Multiplayer_Team(Sniper2_Settings::Team eTeam, unsigned int uMaxPlayers)
    : m_eTeam(eTeam),
      m_uMaxPlayers(uMaxPlayers),
      m_uNumPlayersInTeam(0u),
      m_uTeamPoints(0u),
      m_uTeamColour(0xFFFFFFFF)
{
    m_pxSortedPlayerMapping = new Sniper2_Team_Player_Mapping_Data[uMaxPlayers];


    switch (m_eTeam) {



    case Sniper2_Settings::SNIPER2_TEAM_ONE: {
        AddTeamConsoleCmdsAndVars<Sniper2_Multiplayer_Team1>();
        m_uTeamColour = 0xFF0000FF;
        break;
    }


    case Sniper2_Settings::SNIPER2_TEAM_TWO: {
        AddTeamConsoleCmdsAndVars<Sniper2_Multiplayer_Team2>();
        m_uTeamColour = 0xFFFF0000;
        break;
    }



















    default:
        ASURA_ASSERT(m_eTeam < Sniper2_Settings::SNIPER2_NUM_TEAMS, "Invalid team number, no console commands or variables will be created for team");
    }

}

// match: 0x017AD640
Sniper2_Multiplayer_Team::~Sniper2_Multiplayer_Team()
{
    switch (m_eTeam) {


    case Sniper2_Settings::SNIPER2_TEAM_ONE:
        RemoveTeamConsoleCmdsAndVars<Sniper2_Multiplayer_Team1>();
        break;

    case Sniper2_Settings::SNIPER2_TEAM_TWO:
        RemoveTeamConsoleCmdsAndVars<Sniper2_Multiplayer_Team2>();
        break;













    default:
        ASURA_ASSERT(m_eTeam < Sniper2_Settings::SNIPER2_NUM_TEAMS, "Invalid team number, no team console commands or variables will be removed.");
    }


    delete [] m_pxSortedPlayerMapping;
}
// match: 0x017AD740
void Sniper2_Multiplayer_Team::AddPlayer(unsigned int uPlayerGuid)
{
    ASURA_ASSERT(m_uNumPlayersInTeam < m_uMaxPlayers, "Too many players on team.");
    if (m_uNumPlayersInTeam < m_uMaxPlayers && m_pxSortedPlayerMapping != NULL) {

        const unsigned int uTeamMappingIndex = m_uNumPlayersInTeam++;
        m_pxSortedPlayerMapping[uTeamMappingIndex].m_uPlayerGuid = uPlayerGuid;
        m_pxSortedPlayerMapping[uTeamMappingIndex].m_bIsPlayerMarkerInScreen = false;
        m_pxSortedPlayerMapping[uTeamMappingIndex].m_bIsLocalPlayerLookingAtPlayer = false;


        char acBuffer[256];
        Asura_PrintfToBfr(acBuffer, "%s%d%s%d", 256u, true, "IDMarkers/IDMarker_Team", m_eTeam + 1, "_Player", uTeamMappingIndex + 1);
        Asura_GUIMenu_Widget_ListBox *pxMarkerListbox = static_cast<Asura_GUIMenu_Widget_ListBox *>(Asura_GUIMenu_System::FindWidgetObjectByID(Asura_GetHashID(acBuffer)));
        if (pxMarkerListbox != NULL) {

            pxMarkerListbox->SetMaxAllowedEntries(uTeamMappingIndex + 1);
            pxMarkerListbox->SetSelectedIndex(uTeamMappingIndex);
        }

        DataUpdated();
    }
}
// match: 0x017AD980
void Sniper2_Multiplayer_Team::RemovePlayer(unsigned int uPlayerGuid)
{
    if (m_uNumPlayersInTeam > 0u && m_pxSortedPlayerMapping != NULL) {


        unsigned int uTeamMappingIndex = 0u;
        for (; uTeamMappingIndex < m_uNumPlayersInTeam; ++uTeamMappingIndex) {

            if (m_pxSortedPlayerMapping[uTeamMappingIndex].m_uPlayerGuid == uPlayerGuid) {

                break;
            }
        }

        if (uTeamMappingIndex < m_uNumPlayersInTeam) {


            for (; uTeamMappingIndex < m_uNumPlayersInTeam - 1; ++uTeamMappingIndex) {

                m_pxSortedPlayerMapping[uTeamMappingIndex].m_uPlayerGuid = m_pxSortedPlayerMapping[uTeamMappingIndex + 1].m_uPlayerGuid;
            }


            --m_uNumPlayersInTeam;
            DataUpdated();
        }
    }
}
// match: 0x017ADAA0
unsigned int Sniper2_Multiplayer_Team::GetPlayerMapping(unsigned int uTeamPlayerIndex) const
{
    ASURA_ASSERT(uTeamPlayerIndex < m_uNumPlayersInTeam, "Invalid player.");
    if (uTeamPlayerIndex < m_uNumPlayersInTeam && m_pxSortedPlayerMapping != NULL) {

        return m_pxSortedPlayerMapping[uTeamPlayerIndex].m_uPlayerGuid;
    }

    return ASURA_GUID_UNREGISTERED;
}
// match: 0x017ADB80
Sniper2_Team_Player_Mapping_Data *Sniper2_Multiplayer_Team::GetPlayerMappingData(unsigned int uTeamPlayerIndex) const
{
    ASURA_ASSERT(uTeamPlayerIndex < m_uNumPlayersInTeam, "Invalid player.");
    if (uTeamPlayerIndex < m_uNumPlayersInTeam && m_pxSortedPlayerMapping != NULL) {

        return &m_pxSortedPlayerMapping[uTeamPlayerIndex];
    }

    return NULL;
}
// match: 0x017ADC60
void Sniper2_Multiplayer_Team::Update()
{
    if (m_bRequestUpdate) {

        SortPlayerMapping();
        m_bRequestUpdate = false;
    }

    if (Sniper2_Settings::IsTeamGameType(SNIPER2_NUM_GAMETYPES)) {

        char acBuffer[256];


        for (unsigned int uPlayer = 0u; uPlayer < GetNumPlayers(); ++uPlayer) {


            m_pxSortedPlayerMapping[uPlayer].m_bIsPlayerMarkerInScreen = false;
            m_pxSortedPlayerMapping[uPlayer].m_bIsLocalPlayerLookingAtPlayer = false;

            unsigned int uPlayerGuid = GetPlayerMapping(uPlayer);
            unsigned int uLocalPlayer = Sniper2_Game_Core::GetPlayerGuid();
            Sniper2_PlayerInfo_Stats *pxLocalPlayerStats = Sniper2_Game_Core::GetPlayerInfoStats(uLocalPlayer);
            if (uPlayerGuid != uLocalPlayer && pxLocalPlayerStats->GetMultiplayerTeam() == m_eTeam) {


                Sniper2_ClientEntity_PlayerInfo *pxPlayerInfo = Sniper2_ClientEntity_PlayerInfo::FindEntity(uPlayerGuid);
                const Sniper2_ClientEntity_Actor *pxPlayerPuppet = pxPlayerInfo != NULL ? Sniper2_ClientEntity_Actor::FindEntity(pxPlayerInfo->GetPuppetGuid()) : NULL;
                if (pxPlayerPuppet != NULL && !pxPlayerPuppet->IsDead()) {

                    Asura_Vector_3 xPlayerWorldPosition;
                    pxPlayerPuppet->GetMarkerLocationFromHash(0x2fbc62u, &xPlayerWorldPosition, NULL, true, -1, false);
                    xPlayerWorldPosition.SetY(xPlayerWorldPosition.GetY() - 0.15f);

                    bool bIsMarkerInScreen = Asura_Camera::IsSphereInFrustum(xPlayerWorldPosition, 0.25f);
                    if (bIsMarkerInScreen) {

                        m_pxSortedPlayerMapping[uPlayer].m_bIsPlayerMarkerInScreen = true;

                        Asura_PrintfToBfr(acBuffer, "%s%d%s%d", 256u, true, "IDMarkers/IDMarker_Team", m_eTeam + 1, "_Player", uPlayer + 1);
                        Asura_GUIMenu_Widget_ListBox *pxMarkerListbox = static_cast<Asura_GUIMenu_Widget_ListBox *>(Asura_GUIMenu_System::FindWidgetObjectByID(Asura_GetHashID(acBuffer)));
                        if (pxMarkerListbox != NULL) {


                            Asura_Vector_3 xPlayerScreenPosition(xPlayerWorldPosition);
                            Asura_Camera::ProjectWorldCoordsToScreenSpace(xPlayerScreenPosition, true);
                            xPlayerScreenPosition.x -= pxMarkerListbox->GetScaledWorldBounds().GetWidth() * 0.5f;
                            xPlayerScreenPosition.y -= pxMarkerListbox->GetScaledWorldBounds().GetHeight();
                            pxMarkerListbox->Reposition(xPlayerScreenPosition.x, xPlayerScreenPosition.y);


                            int iOneFifthOfView = Asura_Maths::FloatToInt_Chop(Asura_Viewport::GetWidth() * 0.2f);
                            if (xPlayerScreenPosition.x > Asura_Viewport::CentreX - iOneFifthOfView && xPlayerScreenPosition.x < Asura_Viewport::CentreX + iOneFifthOfView) {

                                m_pxSortedPlayerMapping[uPlayer].m_bIsLocalPlayerLookingAtPlayer = true;
                            }
                        }
                    }
                }
            }
        }
    }
}
// match: 0x017AE290
void Sniper2_Multiplayer_Team::SortPlayerMapping()
{
    for (unsigned int uIndex = 0u; uIndex < GetNumPlayers(); ++uIndex) {

        Sniper2_ClientEntity_PlayerInfo *pxPlayerInfo = Sniper2_ClientEntity_PlayerInfo::FindEntity(m_pxSortedPlayerMapping[uIndex].m_uPlayerGuid);

        m_pxSortedPlayerMapping[uIndex].m_uComparatorValue = pxPlayerInfo != NULL ? Sniper2_Multiplayer_Game::GetGameModeScore(&pxPlayerInfo->GetStats()) : 0u;
    }

    Asura_SortAndSearch::Quicksort(m_pxSortedPlayerMapping, GetNumPlayers(), LocalSortComparator);
}
// match: 0x017AE3E0
int Sniper2_Multiplayer_Team::LocalSortComparator(const void *pData1, const void *pData2)
{
    ASURA_ASSERT(pData1 && pData2, "Null pointer from sort, should be impossible");
    if (pData1 != NULL && pData2 != NULL) {

        const Sniper2_Team_Player_Mapping_Data *pxSortData1 = static_cast<const Sniper2_Team_Player_Mapping_Data *>(pData1);
        const Sniper2_Team_Player_Mapping_Data *pxSortData2 = static_cast<const Sniper2_Team_Player_Mapping_Data *>(pData2);


        if (pxSortData1->m_uComparatorValue < pxSortData2->m_uComparatorValue) {

            return 1;
        }
        if (pxSortData1->m_uComparatorValue > pxSortData2->m_uComparatorValue) {

            return -1;
        }


        if (pxSortData1->m_uPlayerGuid < pxSortData2->m_uPlayerGuid) {

            return 1;

        } else {

            return -1;
        }
    }

    return 0;
}

// match: 0x017AE6A0
template <class T>
void Sniper2_Multiplayer_Team::AddTeamConsoleCmdsAndVars()
{
    wchar_t awcBuffer[256];

    Asura_PrintfToBfr(awcBuffer, L"%S%d%S", 256u, true, "Sniper2.MP.Team", T::s_eTEAM + 1, ".GetTeamSize");
    if (!Asura_CommandConsole::CmdExists(awcBuffer)) {

        Asura_CommandConsole::AddCmd(awcBuffer, Cmd_GetTeamSize<T>);

        Asura_PrintfToBfr(awcBuffer, L"%S%d%S", 256u, true, "Sniper2.MP.Team", T::s_eTEAM + 1, ".GetTeamPoints");
        Asura_CommandConsole::AddCmd(awcBuffer, Cmd_GetTeamPoints<T>);

        Asura_PrintfToBfr(awcBuffer, L"%S%d%S", 256u, true, "Sniper2.MP.Team", T::s_eTEAM + 1, ".GetPlayerName");
        Asura_CommandConsole::AddCmd(awcBuffer, Cmd_GetPlayerName<T>);

        Asura_PrintfToBfr(awcBuffer, L"%S%d%S", 256u, true, "Sniper2.MP.Team", T::s_eTEAM + 1, ".GetPlayerKills");
        Asura_CommandConsole::AddCmd(awcBuffer, Cmd_GetPlayerKills<T>);

        Asura_PrintfToBfr(awcBuffer, L"%S%d%S", 256u, true, "Sniper2.MP.Team", T::s_eTEAM + 1, ".PopulatePlayerIcon");
        Asura_CommandConsole::AddCmd(awcBuffer, Cmd_PopulatePlayerIcon<T>);

        Asura_PrintfToBfr(awcBuffer, L"%S%d%S", 256u, true, "Sniper2.MP.Team", T::s_eTEAM + 1, ".IsPlayerMarkerInScreen");
        Asura_CommandConsole::AddCmd(awcBuffer, Cmd_IsPlayerMarkerInScreen<T>);

        Asura_PrintfToBfr(awcBuffer, L"%S%d%S", 256u, true, "Sniper2.MP.Team", T::s_eTEAM + 1, ".IsLocalPlayerLookingAtPlayer");
        Asura_CommandConsole::AddCmd(awcBuffer, Cmd_IsLocalPlayerLookingAtPlayer<T>);
    }
}
// match: 0x017AEC20
template <class T> void Sniper2_Multiplayer_Team::RemoveTeamConsoleCmdsAndVars()
{
    wchar_t awcBuffer[256];

    Asura_PrintfToBfr(awcBuffer, L"%S%d%S", 256u, true, "Sniper2.MP.Team", T::s_eTEAM + 1, ".GetTeamSize");
    Asura_CommandConsole::RemoveCmd(awcBuffer);

    Asura_PrintfToBfr(awcBuffer, L"%S%d%S", 256u, true, "Sniper2.MP.Team", T::s_eTEAM + 1, ".GetTeamPoints");
    Asura_CommandConsole::RemoveCmd(awcBuffer);

    Asura_PrintfToBfr(awcBuffer, L"%S%d%S", 256u, true, "Sniper2.MP.Team", T::s_eTEAM + 1, ".GetPlayerName");
    Asura_CommandConsole::RemoveCmd(awcBuffer);

    Asura_PrintfToBfr(awcBuffer, L"%S%d%S", 256u, true, "Sniper2.MP.Team", T::s_eTEAM + 1, ".GetPlayerKills");
    Asura_CommandConsole::RemoveCmd(awcBuffer);

    Asura_PrintfToBfr(awcBuffer, L"%S%d%S", 256u, true, "Sniper2.MP.Team", T::s_eTEAM + 1, ".PopulatePlayerIcon");
    Asura_CommandConsole::RemoveCmd(awcBuffer);

    Asura_PrintfToBfr(awcBuffer, L"%S%d%S", 256u, true, "Sniper2.MP.Team", T::s_eTEAM + 1, ".IsPlayerMarkerInScreen");
    Asura_CommandConsole::RemoveCmd(awcBuffer);

    Asura_PrintfToBfr(awcBuffer, L"%S%d%S", 256u, true, "Sniper2.MP.Team", T::s_eTEAM + 1, ".IsLocalPlayerLookingAtPlayer");
    Asura_CommandConsole::RemoveCmd(awcBuffer);
}
// match: 0x017AF1B0
template <class T>
bool Sniper2_Multiplayer_Team::Cmd_GetTeamSize(unsigned int uIndex, bool bInterrogate, bool bHelp)
{
    if (bHelp || bInterrogate) {

        Asura_CommandConsole::Printf("%s%d%s", "List team", T::s_eTEAM, " size.");
        return true;

    } else {

        if (uIndex == 0u) {

            Asura_CommandConsole::Printf(L"%d", Sniper2_Multiplayer_Game::GetNumPlayersForTeam(T::s_eTEAM));
            return true;
        }
    }

    return false;
}
// match: 0x017AF260
template <class T> bool Sniper2_Multiplayer_Team::Cmd_GetTeamPoints(unsigned int uIndex, bool bInterrogate, bool bHelp) {
    if (bHelp || bInterrogate) {

        Asura_CommandConsole::Printf("%s%d%s", "List team points", T::s_eTEAM, " size.");
        return true;

    } else {

        if (uIndex == 0u) {

            Asura_CommandConsole::Printf(L"%d", Sniper2_Multiplayer_Game::GetTeamPoints(T::s_eTEAM));
            return true;
        }
    }

    return false;
}
// match: 0x017AF310
template <class T>
bool Sniper2_Multiplayer_Team::Cmd_GetPlayerName(unsigned int uIndex, bool bInterrogate, bool bHelp)
{
    if (bHelp || bInterrogate) {

        Asura_CommandConsole::Printf("%s%d%s", "List player name in team", T::s_eTEAM, " of current game");
        return true;

    } else {

        if (uIndex < Sniper2_Multiplayer_Game::GetNumPlayersForTeam(T::s_eTEAM)) {

            unsigned int uPlayerGuid = Sniper2_Multiplayer_Game::GetTeamPlayerIndex(T::s_eTEAM, uIndex);
            Sniper2_ClientEntity_PlayerInfo *pxPlayerInfo = Sniper2_ClientEntity_PlayerInfo::FindEntity(uPlayerGuid);

            Asura_CommandConsole::PrintRaw(pxPlayerInfo != NULL ? pxPlayerInfo->GetPlayerName() : L"Unknown Soldier");
            return true;
        }
    }

    return false;
}
// match: 0x017AF410
template <class T> bool Sniper2_Multiplayer_Team::Cmd_GetPlayerKills(unsigned int uIndex, bool bInterrogate, bool bHelp)
{
    if (bHelp || bInterrogate) {

        Asura_CommandConsole::Printf("%s%d%s", "List player kills in team", T::s_eTEAM, " of current game");
        return true;
    }
    else {

        if (uIndex < Sniper2_Multiplayer_Game::GetNumPlayersForTeam(T::s_eTEAM)) {





            return true;
        }
    }

    return false;
}
// match: 0x017AF4B0
template <class T> bool Sniper2_Multiplayer_Team::Cmd_PopulatePlayerIcon(unsigned int uIndex, bool bInterrogate, bool bHelp)
{
    if (bHelp || bInterrogate) {

        Asura_CommandConsole::Printf("%s%d%s", "Populate players icon in team", T::s_eTEAM, " of current game");
        return true;
    }
    else {


        if (uIndex < Sniper2_Multiplayer_Game::GetNumPlayersForTeam(T::s_eTEAM)) {

            unsigned int uPlayerGuid = Sniper2_Multiplayer_Game::GetTeamPlayerIndex(T::s_eTEAM, uIndex);
            Sniper2_ClientEntity_PlayerInfo *pxPlayerInfo = Sniper2_ClientEntity_PlayerInfo::FindEntity(uPlayerGuid);
            if (pxPlayerInfo != NULL) {


                const Sniper2_Multiplayer_GameMessageSystem::MessageEntryIcon &xPatchIcon = pxPlayerInfo->GetPatchIcon();
                int iIconTexID = Asura_Texture_Management::GetIndexFromHashID(xPatchIcon.m_uTextureNameHash);
                if (iIconTexID > -1) {





                    Asura_GUIMenu_ImageDesc xImageDesc(iIconTexID, xPatchIcon.m_xTopLeftUV.u, xPatchIcon.m_xTopLeftUV.v, xPatchIcon.m_xBottomRightUV.u, xPatchIcon.m_xBottomRightUV.v);
                    Asura_GUIMenu_Widget_ListBoxEntry::AddImageElementCallback(xImageDesc);
                }
            }

            return true;
        }
    }


    return false;
}
// match: 0x017AF680
template <class T> bool Sniper2_Multiplayer_Team::Cmd_IsPlayerMarkerInScreen(unsigned int uIndex, bool bInterrogate, bool bHelp)
{
    if (bHelp || bInterrogate) {

        Asura_CommandConsole::Printf("%s%d%s", "List if player is in local players view on team ", T::s_eTEAM, " of current game");
        return true;
    }
    else {

        if (uIndex < Sniper2_Multiplayer_Game::GetNumPlayersForTeam(T::s_eTEAM)) {

            Sniper2_Team_Player_Mapping_Data *pxMappingData = Sniper2_Multiplayer_Game::GetTeamPlayerMappingData(T::s_eTEAM, uIndex);
            if (pxMappingData != NULL) {

                Asura_CommandConsole::Printf(pxMappingData->m_bIsPlayerMarkerInScreen ? L"1" : L"0");
            }
            else {

                Asura_CommandConsole::Printf(L"0");
            }

            return true;
        }
    }

    return false;
}
// match: 0x017AF780
template <class T> bool Sniper2_Multiplayer_Team::Cmd_IsLocalPlayerLookingAtPlayer(unsigned int uIndex, bool bInterrogate, bool bHelp)
{
    if (bHelp || bInterrogate) {

        Asura_CommandConsole::Printf("%s%d%s", "List if local player is in looking at the player on team ", T::s_eTEAM, " of current game");
        return true;
    }
    else {

        if (uIndex < Sniper2_Multiplayer_Game::GetNumPlayersForTeam(T::s_eTEAM)) {

            Sniper2_Team_Player_Mapping_Data *pxMappingData = Sniper2_Multiplayer_Game::GetTeamPlayerMappingData(T::s_eTEAM, uIndex);
            if (pxMappingData != NULL) {

                Asura_CommandConsole::Printf(pxMappingData->m_bIsLocalPlayerLookingAtPlayer ? L"1" : L"0");
            }
            else {

                Asura_CommandConsole::Printf(L"0");
            }

            return true;
        }
    }

    return false;
}
