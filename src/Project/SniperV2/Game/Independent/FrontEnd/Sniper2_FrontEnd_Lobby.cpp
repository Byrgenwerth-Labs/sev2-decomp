#include "FrontEnd/Sniper2_FrontEnd_Lobby.h"
#include "FrontEnd/Sniper2_FrontEnd.h"
#include "FrontEnd/Sniper2_FrontEnd_3DMenuHandler.h"
#include "FrontEnd/Sniper2_FrontEnd_HashIDs.h"
#include "FrontEnd/Sniper2_DevelopmentFrontEnd.h"
#include "Core/Sniper2_Core.h"
#include "Core/Sniper2_Settings.h"
#include "Core/Sniper2_MapRotation.h"
#include "Core/Sniper2_PlayerStats.h"
#include "Core/Profile/Sniper2_PlayerProfile.h"
#include "Multiplayer/Sniper2_Multiplayer_GameRules.h"
#include "Multiplayer/Sniper2_Multiplayer_GameMessageSystem.h"
#include "GUIMenu/Sniper2_GUIMenu_MessageBox_Confirm.h"
#include "GUIMenu/Sniper2_GUIMenu_MessageBox_Quickmatch.h"
#include "DLC/DLC_Assets/Sniper2_Asset_Metadata_Level.h"
#include "Network/Online/Asura_Lobby.h"
#include "Network/Online/Asura_Matchmaking_System.h"
#include "Network/Online/Asura_Party.h"
#include "Network/Steamworks/Asura_PC_Steamworks.h"
#include "Network/Asura_Network_Session.h"
#include "Network/Asura_NetworkUtilities.h"
#include "Network/Asura_NetLinkManager.h"
#include "Network/Asura_NetTransport_System.h"
#include "GUIMenu/Asura_GUIMenu_Includes.h"
#include "GUIMenu/Asura_GUIMenu_System.h"
#include "GUIMenu/Asura_GUIMenu_Widget_ListBox.h"
#include "GUIMenu/Asura_GUIMenu_Widget_TextBox.h"
#include "GUIMenu/Asura_GUIMenu_Element_Image.h"
#include "GUIMenu/Asura_GUIMenu_MessageBoxes.h"
#include "GUIMenu/Asura_GUIMenu_CommandConsole.h"
#include "Interface/Asura_CommandConsole.h"
#include "Core/Asura_LocalisedText.h"
#include "Core/Asura_HashedLocalisedText.h"
#include "Core/Asura_TextureManagement.h"
#include "Core/Asura_Timers.h"
#include "FileAccess/Asura_FileAccess.h"
#include "ChunkSystem/Asura_Chunk_Loaders.h"

static const unsigned int uSNIPER2_LOBBY_MATCHMAKING_OUTPUT_ENTRIES = 10u;
#define SNIPER2_LOBBY_NUM_ATTRIBUTES 5
#define SNIPER2_LOBBY_MIN_PLAYERS 1
#define SNIPER2_LOBBY_MAX_PLAYERS 2

// data: 0x019F2D94
static const float fMIN_TIME_FOR_STARTING_GAME_SCREEN = 1.0f;
// data: 0x019F2D98
static const float fSNIPER2_READYUP_MATCH_START_COUNTDOWN_TIME = 5.0f;
// data: 0x019F2D9C
static const float fSNIPER2_LOBBY_ATTRIBUTES_UPDATE_INTERVALS = 0.25f;
// data: 0x019F2DA0
static const unsigned int s_auSNIPER2_LOBBY_PLAYERLIST_TEAM_MENUS[4] = {
    0x2C356652u, 0x2C356653u, 0x2C356654u, 0x2C356655u
};
// data: 0x019F2DB0
static const float s_fMATCHMAKING_STATE_OUTPUT_DELAY = 2.0f;

// data: 0x01A3737C
short Sniper2_FrontEnd_Lobby::s_asPingThresholds[4] = { 40, 80, 150, 400 };
// data: 0x01A37384
bool Sniper2_FrontEnd_Lobby::m_bFirstMatch = true;
// data: 0x01A37388
unsigned int Sniper2_LobbySettings::s_uDefaultMaxPlayers = 2u;
// data: 0x01E668DC
float Sniper2_FrontEnd_Lobby::s_fMatchmakingStateOutputDelay = 0.0f;
// data: 0x01E668E0
ASURA_MATCHMAKING_STATE Sniper2_FrontEnd_Lobby::s_ePreviousMatchmakingState = (ASURA_MATCHMAKING_STATE)0;
// data: 0x01E668E4
ASURA_MATCHMAKING_STATE Sniper2_FrontEnd_Lobby::s_eMatchmakingState = (ASURA_MATCHMAKING_STATE)0;
// data: 0x01E668E8
unsigned int Sniper2_FrontEnd_Lobby::s_uNumMatchmakingOutput = 0u;
// data: 0x01E668EC
unsigned int Sniper2_FrontEnd_Lobby::s_uLastMatchmakingOutput = 0u;
// data: 0x01E668F0
wchar_t *Sniper2_FrontEnd_Lobby::s_awcMatchmakingOutput = NULL;
// data: 0x01E668F4
wchar_t Sniper2_FrontEnd_Lobby::m_awcScoreLimit[10] = { 0 };
// data: 0x01E66908
int Sniper2_FrontEnd_Lobby::s_aiLobbySearchFilters[5] = { 0 };
// data: 0x01E6691C
Sniper2_LobbySettings Sniper2_FrontEnd_Lobby::s_xLobbySettings;
// data: 0x01E6694C
bool Sniper2_FrontEnd_Lobby::s_bIsInitialised = false;
// data: 0x01E6694D
bool Sniper2_FrontEnd_Lobby::s_bQuitRequested = false;
// data: 0x01E6694E
bool Sniper2_FrontEnd_Lobby::s_bSetupComplete = false;
// data: 0x01E6694F
bool Sniper2_FrontEnd_Lobby::s_bReturningFromGame = false;
// data: 0x01E66950
bool Sniper2_FrontEnd_Lobby::s_bConfirmMatch = false;
// data: 0x01E66951
bool Sniper2_FrontEnd_Lobby::s_bRequestLobbyEntry = false;
// data: 0x01E66952
bool Sniper2_FrontEnd_Lobby::s_bMapIndexForFilterChanged = false;
// data: 0x01E66953
bool Sniper2_FrontEnd_Lobby::s_bGameTypeIndexForFilterChanged = false;
// data: 0x01E66954
int Sniper2_FrontEnd_Lobby::s_iWidenSearch = 0;
// data: 0x01E66958
int Sniper2_FrontEnd_Lobby::s_iMapIndexForFilter = 0;
// data: 0x01E6695C
int Sniper2_FrontEnd_Lobby::s_iGameTypeIndexForFilter = 0;
// data: 0x01E66960
bool Sniper2_FrontEnd_Lobby::s_bMapIndexForLobbyChanged = false;
// data: 0x01E66961
bool Sniper2_FrontEnd_Lobby::s_bGameTypeIndexForLobbyChanged = false;
// data: 0x01E66962
bool Sniper2_FrontEnd_Lobby::s_bGameTypeSettingsChanged = false;
// data: 0x01E66963
bool Sniper2_FrontEnd_Lobby::s_bAllowJoinInProgress = false;
// data: 0x01E66964
int Sniper2_FrontEnd_Lobby::s_iMapIndexForLobby = 0;
// data: 0x01E66968
int Sniper2_FrontEnd_Lobby::s_iGameTypeIndexForLobby = 0;
// data: 0x01E6696C
bool Sniper2_FrontEnd_Lobby::s_bInBrowseFilterMenu = false;
// data: 0x01E6696D
bool Sniper2_FrontEnd_Lobby::s_bRequestLobbyAttributesUpdate = false;
// data: 0x01E6696E
bool Sniper2_FrontEnd_Lobby::s_bPreviewImagesLoaded = false;
// data: 0x01E66970
int Sniper2_FrontEnd_Lobby::s_iServerTypeForSearch = 0;
// data: 0x01E66974
int Sniper2_FrontEnd_Lobby::s_iBrowseSelectedGame = 0;
// data: 0x01E66978
unsigned int *Sniper2_FrontEnd_Lobby::s_puGotPingTime = NULL;
// data: 0x01E6697C
float Sniper2_FrontEnd_Lobby::m_fMatchStartTime = 0.0f;
// data: 0x01E66980
unsigned int Sniper2_FrontEnd_Lobby::s_uDedicatedMapHash = 0u;
// data: 0x01E66984
float Sniper2_FrontEnd_Lobby::s_fLastLobbyAttributesUpdateTime = 0.0f;
// data: 0x01E66988
unsigned int Sniper2_Lobby_BinaryData::s_uDefaultTimeLimitSecs = 0u;
// data: 0x01E6698C
unsigned int Sniper2_Lobby_BinaryData::s_uDefaultScoreLimit = 0u;
// data: 0x01E66990
unsigned char Sniper2_LobbySettings::s_ucDefaultGametype = 0u;




























// match: 0x0165FA90
// Asura_Lobby_Attributes::Project_ChangeByteOrder
void Asura_Lobby_Attributes::Project_ChangeByteOrder()
{





}
// match: 0x0165FAD0
// Asura_Lobby_System::Project_GetInviteText
void Asura_Lobby_System::Project_GetInviteText(const wchar_t *&wszSubject, const wchar_t *&wszBody)
{
    wszSubject = L"Subject";
    wszBody = L"Body";
}
// match: 0x0165FB20
// Asura_Lobby_System::Project_IsTeamChangeAllowed
bool Asura_Lobby_System::Project_IsTeamChangeAllowed(unsigned char ucNewTeam)
{
    ASURA_ASSERT(IsHost(), "only expected on host");
    return true;
} // pdbx: the closing brace's line entry is line 191
// match: 0x0165FBD0
// Asura_Lobby_System::Project_GetMessageDebugText
const char *Asura_Lobby_System::Project_GetMessageDebugText(unsigned int uMsgID)
{
    return NULL;
} // pdbx: the closing brace's line entry is line 196
// match: 0x0165FC00
// Asura_Matchmaking_System::Project_PrintAutomatchStatusToConsole
bool Asura_Matchmaking_System::Project_PrintAutomatchStatusToConsole(unsigned int uIndex)
{
    return Sniper2_FrontEnd_Lobby::PopulateMatchmakingOutput(uIndex);
} // pdbx: the closing brace's line entry is line 201



// match: 0x0165FC50
// Sniper2_Lobby_BinaryData::Reset
void Sniper2_Lobby_BinaryData::Reset()
{
    m_aucBinaryData[0] = 0;
    m_aucBinaryData[1] = 0;
    m_aucBinaryData[2] = 1;
    m_aucBinaryData[3] = 0;
    m_uTimeLimitSecs = Sniper2_Lobby_BinaryData::s_uDefaultTimeLimitSecs;
    m_uScoreLimit = Sniper2_Lobby_BinaryData::s_uDefaultScoreLimit;
    m_uRespawnTimeSecs = 5u;
    m_fMatchStartTime = 0.0f;
    m_uWindStrength = 0u;
    m_uDifficultyHash = 0xBFBE8F75;
} // pdbx: the closing brace's line entry is line 220




// match: 0x0165FD00
// Sniper2_LobbySettings::Reset
void Sniper2_LobbySettings::Reset()
{
    m_uMaxPlayers = Sniper2_LobbySettings::s_uDefaultMaxPlayers;
    m_uPrivateSlots = 0u;
    m_ucQuickmatch = 1;
    m_ucGametype = Sniper2_LobbySettings::s_ucDefaultGametype;
    m_uMapHash = 0u;
    m_xBinaryData.Reset();
}
// match: 0x0165FDA0
bool Sniper2_FrontEnd_Lobby::Initialise()
{
    ASURA_ASSERT(!s_bIsInitialised, "already initialised");
    Sniper2_FrontEnd_Lobby::s_bQuitRequested = false;
    Sniper2_FrontEnd_Lobby::s_bSetupComplete = false;
    Sniper2_FrontEnd_Lobby::s_bRequestLobbyEntry = false;
    Sniper2_FrontEnd_Lobby::s_bAllowJoinInProgress = true;
    Sniper2_FrontEnd_Lobby::m_awcScoreLimit[0] = 0;
    if (!Sniper2_FrontEnd_Lobby::s_bIsInitialised) {
        Sniper2_FrontEnd_Lobby::s_bIsInitialised = true;
        for (unsigned int u = 0u; u < 5u; u = u + 1) {
            Sniper2_FrontEnd_Lobby::s_aiLobbySearchFilters[u] = -1;
        }







        ASURA_ASSERT(!s_puGotPingTime, "still allocated");
        if (Sniper2_FrontEnd_Lobby::s_puGotPingTime == NULL) {

            Sniper2_FrontEnd_Lobby::s_puGotPingTime = new unsigned int[100];
        }

        Sniper2_FrontEnd_Lobby::m_bFirstMatch = true;
        Sniper2_FrontEnd_Lobby::m_fMatchStartTime = 0.0f;
        Sniper2_FrontEnd_Lobby::s_bRequestLobbyAttributesUpdate = false;
        Sniper2_FrontEnd_Lobby::s_fLastLobbyAttributesUpdateTime = 0.0f;






        const bool bLobbySystemWasInitialised = Asura_Lobby_System::IsInitialised();
        if (!bLobbySystemWasInitialised) {

            Asura_Lobby_System::Initialise();
        } else {
            if (Asura_Lobby_System::IsHost()) {

                Sniper2_FrontEnd_Lobby::ResetCountdownTimer();

                Sniper2_FrontEnd_Lobby::SetupTeamNames();
            }
        }

        Asura_Lobby_System::SetAllowReturnToLobbyAfterGame(true);

        Asura_Matchmaking_System::Initialise(NULL);
        Asura_Matchmaking_System::SetMinAndMaxPlayers(2u, 2u);




        Asura_Matchmaking_System::SetMatchQualityThresholdIncrement(0.150000006f);

        Asura_Matchmaking_System::SetProjectCallback(Sniper2_FrontEnd_Lobby::MatchmakingEventCallback);

        Sniper2_FrontEnd_Lobby::Filter_Init();
    }


    Sniper2_FrontEnd_Lobby::Platform_Initialise();

    if (Sniper2_FrontEnd_Lobby::s_awcMatchmakingOutput == NULL) {


        Sniper2_FrontEnd_Lobby::s_awcMatchmakingOutput = new wchar_t[1000];
    }

    Sniper2_FrontEnd_Lobby::LoadPreviewImages();

    Asura_Lobby_System::SetProjectCallback(Sniper2_FrontEnd_Lobby::LobbyEventCallback);

    return Sniper2_FrontEnd_Lobby::s_bIsInitialised;
}
// match: 0x01660120
void Sniper2_FrontEnd_Lobby::Shutdown(const bool bForced)
{
    delete[] Sniper2_FrontEnd_Lobby::s_puGotPingTime;
    Sniper2_FrontEnd_Lobby::s_puGotPingTime = NULL;

    ASURA_ASSERT(s_bIsInitialised, "not initialised");
    Sniper2_FrontEnd_Lobby::s_bIsInitialised = false;
    Asura_Matchmaking_System::Shutdown();


    if (Sniper2_FrontEnd_Lobby::IsQuitRequested() || Sniper2_Core::HasQuitBeenRequested() || bForced) {
        Asura_Lobby_System::Shutdown();
    }
    if (Sniper2_FrontEnd_Lobby::s_awcMatchmakingOutput != NULL) {

        delete[] Sniper2_FrontEnd_Lobby::s_awcMatchmakingOutput;
        Sniper2_FrontEnd_Lobby::s_awcMatchmakingOutput = NULL;
    }
    Sniper2_FrontEnd_Lobby::Platform_Shutdown();
} // pdbx: the closing brace's line entry is line 339


// match: 0x016602B0
// Sniper2_FrontEnd_Lobby::AddConsoleCmdsAndVars
void Sniper2_FrontEnd_Lobby::AddConsoleCmdsAndVars()
{
    Asura_CommandConsole::AddCmd(L"Frontend.Lobby.Initialise", Sniper2_FrontEnd_Lobby::StartLobbyMenus);
    Asura_CommandConsole::AddCmd(L"Frontend.Lobby.Shutdown", Sniper2_FrontEnd_Lobby::ShutdownLobbyMenus);
    Asura_CommandConsole::AddCmd(L"Frontend.Lobby.ShutdownAndOnBackCutscene", Sniper2_FrontEnd_Lobby::ShutdownLobbyMenusAndOnBackCutscene);
    Asura_CommandConsole::AddCmd(L"Frontend.Lobby.EnterLobby", Sniper2_FrontEnd_Lobby::Lobby_EnterLobby);
    Asura_CommandConsole::AddCmd(L"Frontend.Lobby.UpdateLobby", Sniper2_FrontEnd_Lobby::Lobby_UpdateLobby);
    Asura_CommandConsole::AddCmd(L"Frontend.Lobby.LeaveLobby", Sniper2_FrontEnd_Lobby::Lobby_LeaveLobby);
    Asura_CommandConsole::AddCmd(L"Frontend.Lobby.CreateGame", Sniper2_FrontEnd_Lobby::CreateLobby);
    Asura_CommandConsole::AddCmd(L"Frontend.Lobby.LeaveGameLobby", Sniper2_FrontEnd_Lobby::LeaveGameLobby);
    Asura_CommandConsole::AddCmd(L"Frontend.Lobby.IsReady", Sniper2_FrontEnd_Lobby::Lobby_IsLocalPlayerReady);
    Asura_CommandConsole::AddCmd(L"Frontend.Lobby.CanStartGame", Sniper2_FrontEnd_Lobby::Lobby_CanStartGame);
    Asura_CommandConsole::AddCmd(L"Frontend.Lobby.ListScoreLimit", Sniper2_FrontEnd_Lobby::Lobby_ListScoreLimit);
    Asura_CommandConsole::AddCmd(L"Frontend.Lobby.ListTimeLimitMinutes", Sniper2_FrontEnd_Lobby::Lobby_ListTimeLimitMinutes);
    Asura_CommandConsole::AddCmd(L"Frontend.Lobby.ListRespawnTimeSeconds", Sniper2_FrontEnd_Lobby::Lobby_ListRespawnTimeSeconds);
    Asura_CommandConsole::AddCmd(L"Frontend.Lobby.OnBackKeypress", Sniper2_FrontEnd_Lobby::Lobby_OnBackKeypress);
    Asura_CommandConsole::AddCmd(L"Frontend.Lobby.PopulateMapName", Sniper2_FrontEnd_Lobby::Lobby_PopulateMapName);
    Asura_CommandConsole::AddCmd(L"Frontend.Lobby.PopulateMapGametype", Sniper2_FrontEnd_Lobby::Lobby_PopulateMapGametype);
    Asura_CommandConsole::AddCmd(L"Frontend.Lobby.PopulateMapPreviewImage", Sniper2_FrontEnd_Lobby::Lobby_PopulateMapPreviewImage);
    Asura_CommandConsole::AddCmd(L"Frontend.Lobby.PopulateMapList", Sniper2_FrontEnd_Lobby::Lobby_PopulateMapList);
    Asura_CommandConsole::AddCmd(L"Frontend.Lobby.PopulateGameTypeList", Sniper2_FrontEnd_Lobby::Lobby_PopulateGameTypeList);
    Asura_CommandConsole::AddCmd(L"Frontend.Lobby.IsMatchLaunching", Sniper2_FrontEnd_Lobby::Lobby_IsMatchLaunching);
    Asura_CommandConsole::AddCmd(L"Frontend.Lobby.PopulateCountdownTime", Sniper2_FrontEnd_Lobby::Lobby_PopulateCountdownTime);
    Asura_CommandConsole::AddCmd(L"Frontend.Lobby.ToggleBulletDrop", Sniper2_FrontEnd_Lobby::Lobby_ToggleBulletDrop);
    Asura_CommandConsole::AddCmd(L"Frontend.Lobby.ToggleFriendlyFire", Sniper2_FrontEnd_Lobby::Lobby_ToggleFriendlyFire);
    Asura_CommandConsole::AddCmd(L"Frontend.Lobby.GetPlayerSlot", Sniper2_FrontEnd_Lobby::Lobby_GetPlayerSlot);
    Asura_CommandConsole::AddCmd(L"Frontend.Lobby.GetPlayerRole", Sniper2_FrontEnd_Lobby::Lobby_GetPlayerRole);

    Asura_CommandConsole::AddCmd(L"Frontend.Lobby.ToggleLocalPlayerSlot", Sniper2_FrontEnd_Lobby::Lobby_ToggleLocalPlayerSlot);
    Asura_CommandConsole::AddCmd(L"Frontend.Lobby.Team1.GetTeamName", Sniper2_FrontEnd_Lobby::Lobby_Team1TeamName);
    Asura_CommandConsole::AddCmd(L"Frontend.Lobby.Team1.GetPlayerName", Sniper2_FrontEnd_Lobby::Lobby_Team1GetPlayerName);
    Asura_CommandConsole::AddCmd(L"Frontend.Lobby.Team1.GetPlayerLatency", Sniper2_FrontEnd_Lobby::Lobby_Team1GetPlayerLatency);
    Asura_CommandConsole::AddCmd(L"Frontend.Lobby.Team1.IsPlayerHost", Sniper2_FrontEnd_Lobby::Lobby_Team1IsPlayerHost);
    Asura_CommandConsole::AddCmd(L"Frontend.Lobby.Team1.IsPlayerReady", Sniper2_FrontEnd_Lobby::Lobby_Team1IsPlayerReady);
    Asura_CommandConsole::AddCmd(L"Frontend.Lobby.Team2.GetTeamName", Sniper2_FrontEnd_Lobby::Lobby_Team2TeamName);
    Asura_CommandConsole::AddCmd(L"Frontend.Lobby.Team2.GetPlayerName", Sniper2_FrontEnd_Lobby::Lobby_Team2GetPlayerName);
    Asura_CommandConsole::AddCmd(L"Frontend.Lobby.Team2.GetPlayerLatency", Sniper2_FrontEnd_Lobby::Lobby_Team2GetPlayerLatency);
    Asura_CommandConsole::AddCmd(L"Frontend.Lobby.Team2.IsPlayerHost", Sniper2_FrontEnd_Lobby::Lobby_Team2IsPlayerHost);
    Asura_CommandConsole::AddCmd(L"Frontend.Lobby.Team2.IsPlayerReady", Sniper2_FrontEnd_Lobby::Lobby_Team2IsPlayerReady);
    Asura_CommandConsole::AddCmd(L"Frontend.Lobby.Team3.GetTeamName", Sniper2_FrontEnd_Lobby::Lobby_Team3TeamName);
    Asura_CommandConsole::AddCmd(L"Frontend.Lobby.Team3.GetPlayerName", Sniper2_FrontEnd_Lobby::Lobby_Team3GetPlayerName);
    Asura_CommandConsole::AddCmd(L"Frontend.Lobby.Team3.GetPlayerLatency", Sniper2_FrontEnd_Lobby::Lobby_Team3GetPlayerLatency);
    Asura_CommandConsole::AddCmd(L"Frontend.Lobby.Team3.IsPlayerHost", Sniper2_FrontEnd_Lobby::Lobby_Team3IsPlayerHost);
    Asura_CommandConsole::AddCmd(L"Frontend.Lobby.Team3.IsPlayerReady", Sniper2_FrontEnd_Lobby::Lobby_Team3IsPlayerReady);
    Asura_CommandConsole::AddCmd(L"Frontend.Lobby.Team4.GetTeamName", Sniper2_FrontEnd_Lobby::Lobby_Team4TeamName);
    Asura_CommandConsole::AddCmd(L"Frontend.Lobby.Team4.GetPlayerName", Sniper2_FrontEnd_Lobby::Lobby_Team4GetPlayerName);
    Asura_CommandConsole::AddCmd(L"Frontend.Lobby.Team4.GetPlayerLatency", Sniper2_FrontEnd_Lobby::Lobby_Team4GetPlayerLatency);
    Asura_CommandConsole::AddCmd(L"Frontend.Lobby.Team4.IsPlayerHost", Sniper2_FrontEnd_Lobby::Lobby_Team4IsPlayerHost);
    Asura_CommandConsole::AddCmd(L"Frontend.Lobby.Team4.IsPlayerReady", Sniper2_FrontEnd_Lobby::Lobby_Team4IsPlayerReady);
    Asura_CommandConsole::AddCmd(L"Frontend.Lobby.CanSelectRole", Sniper2_FrontEnd_Lobby::Lobby_CanSelectRole);
    Asura_CommandConsole::AddCmd(L"Frontend.Lobby.InvalidRoleSelection", Sniper2_FrontEnd_Lobby::Lobby_InvalidRoleSelection);
    Asura_CommandConsole::AddCmd(L"Frontend.Lobby.GetPlayerName", Sniper2_FrontEnd_Lobby::Lobby_GetPlayerName);
    Asura_CommandConsole::AddCmd(L"Frontend.Lobby.GetLocalPlayerIndex", Sniper2_FrontEnd_Lobby::Lobby_GetLocalPlayerIndex);

    Asura_CommandConsole::AddVar(L"Frontend.Lobby.MaxPlayers", &Sniper2_FrontEnd_Lobby::s_xLobbySettings.m_uMaxPlayers, 1u, 2u);
    Asura_CommandConsole::AddVar(L"Frontend.Lobby.PrivateSlots", &Sniper2_FrontEnd_Lobby::s_xLobbySettings.m_uPrivateSlots, 0u, 2u);
    Asura_CommandConsole::AddVar(L"Frontend.Lobby.ScoreLimit", &Sniper2_FrontEnd_Lobby::s_xLobbySettings.m_xBinaryData.m_uScoreLimit, 0u, 99u);
    Asura_CommandConsole::AddVar(L"Frontend.Lobby.TimeLimitSeconds", &Sniper2_FrontEnd_Lobby::s_xLobbySettings.m_xBinaryData.m_uTimeLimitSecs, 0u, 36000u);
    Asura_CommandConsole::AddVar(L"Frontend.Lobby.RespawnTimeSeconds", &Sniper2_FrontEnd_Lobby::s_xLobbySettings.m_xBinaryData.m_uRespawnTimeSecs, 1u, 30u);
    Asura_CommandConsole::AddVar(L"Frontend.Lobby.MatchStartTime", &Sniper2_FrontEnd_Lobby::s_xLobbySettings.m_xBinaryData.m_fMatchStartTime, 0.0f, LargeFloat);
    Asura_CommandConsole::AddVar(L"Frontend.Lobby.WindSpeedStrength", &Sniper2_FrontEnd_Lobby::s_xLobbySettings.m_xBinaryData.m_uWindStrength, 0u, 3u);
    Asura_CommandConsole::AddVar(L"Frontend.Lobby.BulletDrop", &Sniper2_FrontEnd_Lobby::s_xLobbySettings.m_xBinaryData.m_bBulletDrop);
    Asura_CommandConsole::AddVar(L"Frontend.Lobby.FriendlyFire", &Sniper2_FrontEnd_Lobby::s_xLobbySettings.m_xBinaryData.m_bFriendlyFire);

    Asura_CommandConsole::AddVar(L"Frontend.Lobby.MapIndex", &Sniper2_FrontEnd_Lobby::s_iMapIndexForLobby, 0, 100).SetPointerToModifiedFlag(&Sniper2_FrontEnd_Lobby::s_bMapIndexForLobbyChanged);

    Asura_CommandConsole::AddVar(L"Frontend.Lobby.GameTypeIndex", &Sniper2_FrontEnd_Lobby::s_iGameTypeIndexForLobby, 0, 100).SetPointerToModifiedFlag(&Sniper2_FrontEnd_Lobby::s_bGameTypeIndexForLobbyChanged);



    Asura_CommandConsole::AddCmd(L"Frontend.Filter.Init", Sniper2_FrontEnd_Lobby::Filter_Init);
    Asura_CommandConsole::AddCmd(L"Frontend.Filter.Update", Sniper2_FrontEnd_Lobby::Filter_Update);
    Asura_CommandConsole::AddCmd(L"Frontend.Filter.DeInit", Sniper2_FrontEnd_Lobby::Filter_DeInit);
    Asura_CommandConsole::AddCmd(L"Frontend.Filter.AddMapToRotation", Sniper2_FrontEnd_Lobby::Filter_AddMapToRotation);
    Asura_CommandConsole::AddCmd(L"Frontend.Filter.RemoveMapFromRotation", Sniper2_FrontEnd_Lobby::Filter_RemoveMapFromRotation);
    Asura_CommandConsole::AddCmd(L"Frontend.Filter.ClearMapRotation", Sniper2_FrontEnd_Lobby::Filter_ClearMapRotation);
    Asura_CommandConsole::AddCmd(L"Frontend.Filter.PopulateMapDisplayName", Sniper2_FrontEnd_Lobby::PopulateMapDisplayName);
    Asura_CommandConsole::AddCmd(L"Frontend.Filter.PopulateMapPreviewImage", Sniper2_FrontEnd_Lobby::PopulateMapPreviewImage);
    Asura_CommandConsole::AddCmd(L"Frontend.Filter.IsEditingScoreLimitText", Sniper2_FrontEnd_Lobby::Filter_IsEditingScoreLimitText);
    Asura_CommandConsole::AddCmd(L"Frontend.Filter.ConsumeScoreLimitText", Sniper2_FrontEnd_Lobby::Filter_ConsumeScoreLimitText);
    Asura_CommandConsole::AddCmd(L"Frontend.Filter.PopulateScoreLimitText", Sniper2_FrontEnd_Lobby::Filter_PopulateScoreLimitText);
    Asura_CommandConsole::AddCmd(L"Frontend.Filter.PopulateMapFilterName", Sniper2_FrontEnd_Lobby::Filter_PopulateMapFilterName);
    Asura_CommandConsole::AddCmd(L"Frontend.Filter.PopulateGameTypeFilterName", Sniper2_FrontEnd_Lobby::Filter_PopulateGameTypeFilterName);


    Asura_CommandConsole::AddVar(L"Frontend.Filter.MapIndex", &Sniper2_FrontEnd_Lobby::s_iMapIndexForFilter, 0, 100).SetPointerToModifiedFlag(&Sniper2_FrontEnd_Lobby::s_bMapIndexForFilterChanged);

    Asura_CommandConsole::AddVar(L"Frontend.Filter.GameTypeIndex", &Sniper2_FrontEnd_Lobby::s_iGameTypeIndexForFilter, 0, 100).SetPointerToModifiedFlag(&Sniper2_FrontEnd_Lobby::s_bGameTypeIndexForFilterChanged);


    Asura_CommandConsole::AddVar(L"Frontend.Filter.ScoreLimitText", Sniper2_FrontEnd_Lobby::m_awcScoreLimit, 10u);



    Asura_CommandConsole::AddCmd(L"Frontend.Browse.Init", Sniper2_FrontEnd_Lobby::Browse_Init);
    Asura_CommandConsole::AddCmd(L"Frontend.Browse.DeInit", Sniper2_FrontEnd_Lobby::Browse_DeInit);
    Asura_CommandConsole::AddCmd(L"Frontend.Browse.EnterBrowse", Sniper2_FrontEnd_Lobby::Browse_EnterBrowse);
    Asura_CommandConsole::AddCmd(L"Frontend.Browse.Refresh", Sniper2_FrontEnd_Lobby::Browse_Refresh);
    Asura_CommandConsole::AddCmd(L"Frontend.Browse.CanRefresh", Sniper2_FrontEnd_Lobby::Browse_CanRefresh);
    Asura_CommandConsole::AddCmd(L"Frontend.Browse.IsRefreshing", Sniper2_FrontEnd_Lobby::Browse_IsRefreshing);
    Asura_CommandConsole::AddCmd(L"Frontend.Browse.NoResults", Sniper2_FrontEnd_Lobby::Browse_NoResults);
    Asura_CommandConsole::AddCmd(L"Frontend.Browse.ExitBrowse", Sniper2_FrontEnd_Lobby::Browse_ExitBrowse);
    Asura_CommandConsole::AddCmd(L"Frontend.Browse.FindQuickmatch", Sniper2_FrontEnd_Lobby::Browse_FindQuickMatch);
    Asura_CommandConsole::AddCmd(L"Frontend.Browse.DoListAction", Sniper2_FrontEnd_Lobby::Browse_DoListAction);

    Asura_CommandConsole::AddCmd(L"Frontend.Browse.ListJoinGame", Sniper2_FrontEnd_Lobby::Browse_ListGameJoin);
    Asura_CommandConsole::AddCmd(L"Frontend.Browse.ListDesc", Sniper2_FrontEnd_Lobby::Browse_ListDescription);
    Asura_CommandConsole::AddCmd(L"Frontend.Browse.ListMapName", Sniper2_FrontEnd_Lobby::Browse_ListMapName);
    Asura_CommandConsole::AddCmd(L"Frontend.Browse.ListGameType", Sniper2_FrontEnd_Lobby::Browse_ListGameType);
    Asura_CommandConsole::AddCmd(L"Frontend.Browse.ListNumPlayers", Sniper2_FrontEnd_Lobby::Browse_ListNumPlayers);
    Asura_CommandConsole::AddCmd(L"Frontend.Browse.InLobby", Sniper2_FrontEnd_Lobby::Browse_ListInLobby);
    Asura_CommandConsole::AddCmd(L"Frontend.Browse.InProgress", Sniper2_FrontEnd_Lobby::Browse_ListInProgress);
    Asura_CommandConsole::AddCmd(L"Frontend.Browse.ListPingA", Sniper2_FrontEnd_Lobby::Browse_ListPing_A);
    Asura_CommandConsole::AddCmd(L"Frontend.Browse.ListPingB", Sniper2_FrontEnd_Lobby::Browse_ListPing_B);
    Asura_CommandConsole::AddCmd(L"Frontend.Browse.ListPingC", Sniper2_FrontEnd_Lobby::Browse_ListPing_C);
    Asura_CommandConsole::AddCmd(L"Frontend.Browse.ListPingD", Sniper2_FrontEnd_Lobby::Browse_ListPing_D);
    Asura_CommandConsole::AddCmd(L"Frontend.Browse.ListPingE", Sniper2_FrontEnd_Lobby::Browse_ListPing_E);

    Asura_CommandConsole::AddVar(L"Frontend.Browse.ServerType", &Sniper2_FrontEnd_Lobby::s_iServerTypeForSearch, 0, 2);
    Asura_CommandConsole::AddVar(L"Frontend.Browse.SelectedGame", &Sniper2_FrontEnd_Lobby::s_iBrowseSelectedGame, 0x80000000, 0x7FFFFFFF);
}






// match: 0x01660D20
// Sniper2_FrontEnd_Lobby::Update
bool Sniper2_FrontEnd_Lobby::Update()
{
    if (!Asura_NetLinkManager::IsConnected(ASURA_NETLINK_FULL)) {




        Sniper2_FrontEnd_Lobby::s_bQuitRequested = true;
        return true;
    }

    if (!Asura_Matchmaking_System::IsIdle()) {

        bool bFinished = Sniper2_FrontEnd_Lobby::UpdateMatchmaking();
        if (!bFinished) {

            return false;
        }
    }


    Sniper2_FrontEnd_Lobby::UpdateLobbySettings();


    Sniper2_FrontEnd_Lobby::UpdateMatchStartCountdown();


    if (Asura_Lobby_System::IsReadyToJoinGame() && Asura_Lobby_System::GetStateTime() > fMIN_TIME_FOR_STARTING_GAME_SCREEN) {
        Sniper2_FrontEnd_Lobby::ResetCountdownTimer();
        Sniper2_FrontEnd_Lobby::InitialiseGameSettings();
        Sniper2_FrontEnd_Lobby::s_bSetupComplete = true;
    }
    if (Asura_Lobby_System::IsHost() && Sniper2_FrontEnd_Lobby::s_bRequestLobbyAttributesUpdate && (Asura_Timers::GetServerAbsoluteTime() - Sniper2_FrontEnd_Lobby::s_fLastLobbyAttributesUpdateTime) > fSNIPER2_LOBBY_ATTRIBUTES_UPDATE_INTERVALS) {
        Sniper2_FrontEnd_Lobby::UpdateLobbyAttributes();
    }
    return Sniper2_FrontEnd_Lobby::s_bSetupComplete || Sniper2_FrontEnd_Lobby::s_bQuitRequested;
} // pdbx: the closing brace's line entry is line 516









// match: 0x01660EC0
// Sniper2_FrontEnd_Lobby::GetLastMatchmakingOutput
const wchar_t *Sniper2_FrontEnd_Lobby::GetLastMatchmakingOutput()
{
    if (Sniper2_FrontEnd_Lobby::s_awcMatchmakingOutput != NULL && Sniper2_FrontEnd_Lobby::s_uNumMatchmakingOutput > 0u && Sniper2_FrontEnd_Lobby::s_uLastMatchmakingOutput < 10u) {
        return &Sniper2_FrontEnd_Lobby::s_awcMatchmakingOutput[Sniper2_FrontEnd_Lobby::s_uLastMatchmakingOutput * 100];
    }
    return L"";
} // pdbx: the closing brace's line entry is line 527

// match: 0x01660F30
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
// Sniper2_FrontEnd_Lobby::PopulateMatchmakingOutput
bool Sniper2_FrontEnd_Lobby::PopulateMatchmakingOutput(unsigned int uIndex)
{
    bool bLastItem = false;
    if (Sniper2_FrontEnd_Lobby::s_awcMatchmakingOutput == NULL || uIndex >= Sniper2_FrontEnd_Lobby::s_uNumMatchmakingOutput) {
        return false;
    } else if (uIndex == Sniper2_FrontEnd_Lobby::s_uNumMatchmakingOutput - 1) {
        bLastItem = true;
    }
    uIndex = Sniper2_FrontEnd_Lobby::s_uNumMatchmakingOutput - 1 - uIndex;
    int iOutput = Sniper2_FrontEnd_Lobby::s_uLastMatchmakingOutput - uIndex;
    if (iOutput < 0) {
        iOutput = iOutput + 10;
    }










    ASURA_ASSERT(iOutput >= 0 && iOutput < static_cast<int>(uSNIPER2_LOBBY_MATCHMAKING_OUTPUT_ENTRIES), "Invalid index");
    if (iOutput >= 0 && iOutput < 10) {
        if (!bLastItem) {
            Asura_CommandConsole::PrintRaw(&Sniper2_FrontEnd_Lobby::s_awcMatchmakingOutput[iOutput * 100]);
        } else {
            static const wchar_t *wszEllipsis = L"...";
            static const unsigned int uInterval = 255u;
            unsigned int uCurrentChar = 3 - Asura_Maths::Min<unsigned int>((Asura_Timers::GetMSecsSinceStart() & 1023) / uInterval, 3u);
            Asura_CommandConsole::Printf(L"%s%s", &Sniper2_FrontEnd_Lobby::s_awcMatchmakingOutput[iOutput * 100], &wszEllipsis[uCurrentChar]);
        }
    }
    return true;
} // pdbx: the closing brace's line entry is line 569




// match: 0x01661110
// Sniper2_FrontEnd_Lobby::AddMatchmakingOutput
bool Sniper2_FrontEnd_Lobby::AddMatchmakingOutput(unsigned int uOutput, ...)
{
    if (Sniper2_FrontEnd_Lobby::s_awcMatchmakingOutput != NULL) {
        const wchar_t *wszOutput = Asura_HashedLocalisedText::GetString(0x33155F, uOutput);

        ASURA_ASSERTF(wszOutput, "Couldn't get output text 0x%08x", uOutput);
        if (wszOutput != NULL) {
            Sniper2_FrontEnd_Lobby::s_uLastMatchmakingOutput = Sniper2_FrontEnd_Lobby::s_uLastMatchmakingOutput + 1;
            if (Sniper2_FrontEnd_Lobby::s_uLastMatchmakingOutput >= 10u) {
                Sniper2_FrontEnd_Lobby::s_uLastMatchmakingOutput = 0u;
            }
            va_list xArgs;
            va_start(xArgs, uOutput);
            Asura_PrintfToBfr(&Sniper2_FrontEnd_Lobby::s_awcMatchmakingOutput[Sniper2_FrontEnd_Lobby::s_uLastMatchmakingOutput * 100], wszOutput, xArgs, 100u, true);
            va_end(xArgs);
            if (Sniper2_FrontEnd_Lobby::s_uNumMatchmakingOutput < 10u) {
                Sniper2_FrontEnd_Lobby::s_uNumMatchmakingOutput = Sniper2_FrontEnd_Lobby::s_uNumMatchmakingOutput + 1;
            }
            return true;
        }
    }
    return false;
} // pdbx: the closing brace's line entry is line 599





// match: 0x01661290
// Sniper2_FrontEnd_Lobby::AddMatchmakingRejectMessage
void Sniper2_FrontEnd_Lobby::AddMatchmakingRejectMessage()
{
    Sniper2_FrontEnd_Lobby::AddMatchmakingOutput(0x67EF8BC9);
    Sniper2_FrontEnd_Lobby::s_bConfirmMatch = false;
} // pdbx: the closing brace's line entry is line 605
// match: 0x016612F0
unsigned int Sniper2_FrontEnd_Lobby::GetNDRText(int iError, const wchar_t **pwszText)
{
    static char ls_acName[20];
    if (iError < 0) {
        iError = Asura_Lobby_System::GetErrorCode();
    }
    Asura_PrintfToBfr(ls_acName, "Lobby_NDR_%d", 20u, true, iError);
    unsigned int uName = Asura_GetHashID(ls_acName);
    const wchar_t *wszLocalText = NULL;
    if (Asura_HashedLocalisedText::IsValidString(0x33155F, uName)) {
        wszLocalText = Asura_HashedLocalisedText::GetString(0x33155F, uName);
    }
    if (wszLocalText == NULL && iError != 1) {
        return Sniper2_FrontEnd_Lobby::GetNDRText(1, pwszText);
    }










    ASURA_ASSERTF(wszLocalText, "Couldn't find default lobby error text, expecting it to be called '%s'", ls_acName);
    if (wszLocalText != NULL && pwszText != NULL) {
        *pwszText = wszLocalText;
    }
    return uName;
} // pdbx: the closing brace's line entry is line 639

// match: 0x01661470
// Sniper2_FrontEnd_Lobby::Filter_Init
void Sniper2_FrontEnd_Lobby::Filter_Init()
{
    Asura_CommandConsole_VarRepository::Var *pxVar;
    if (Sniper2_Settings::GetIsUsingGameFrontEnd()) {
        Sniper2_FrontEnd_Lobby::s_bMapIndexForFilterChanged = true;
        Sniper2_FrontEnd_Lobby::s_bMapIndexForLobbyChanged = true;
        Sniper2_FrontEnd_Lobby::s_bGameTypeIndexForFilterChanged = true;
    }
    Sniper2_FrontEnd_Lobby::s_iMapIndexForFilter = 0;
    Sniper2_FrontEnd_Lobby::s_iGameTypeIndexForFilter = 0;
    Sniper2_FrontEnd_Lobby::s_xLobbySettings.m_xBinaryData.Reset();
    Sniper2_FrontEnd_Lobby::s_xLobbySettings.m_uMaxPlayers = 2u;
    Sniper2_FrontEnd_Lobby::s_xLobbySettings.m_uPrivateSlots = 0u;
    Sniper2_FrontEnd_Lobby::s_xLobbySettings.m_ucGametype = 0;
    Sniper2_Settings::SetGameType(static_cast<GameType>(Sniper2_FrontEnd_Lobby::s_xLobbySettings.m_ucGametype));
    Sniper2_FrontEnd_Lobby::m_awcScoreLimit[0] = 48;
    Sniper2_FrontEnd_Lobby::m_awcScoreLimit[1] = 0;
    pxVar = Asura_CommandConsole_VarRepository::Find(L"Frontend.Lobby.ScoreLimit");
    if (pxVar != NULL) {
        pxVar->m_xData.iUpperLimit = Sniper2_Settings::GetGameTypeMaxScoreLimit(Sniper2_Settings::GetGameType());
    }
    Sniper2_FrontEnd_Lobby::s_xLobbySettings.m_xBinaryData.m_uWindStrength = 0u;
    Sniper2_FrontEnd_Lobby::s_xLobbySettings.m_xBinaryData.m_bBulletDrop = 1;
    Sniper2_Settings::SetNumOfTeams(2);
    Sniper2_FrontEnd_Lobby::Filter_Update();
}





















// match: 0x01661610
// Sniper2_FrontEnd_Lobby::Filter_Update
void Sniper2_FrontEnd_Lobby::Filter_Update()
{
    Asura_CommandConsole_VarRepository::Var *pxVar;
    int iMaxScoreLimit;
    if (Sniper2_FrontEnd_Lobby::s_bMapIndexForFilterChanged) {
        if (Sniper2_FrontEnd_Lobby::s_iMapIndexForFilter > 0) {

            Sniper2_FrontEnd_Lobby::s_xLobbySettings.m_uMapHash = Sniper2_Asset_MetaData_Level::GetCoopMissionByIndex(Sniper2_FrontEnd_Lobby::s_iMapIndexForFilter - 1, Sniper2_FrontEnd_Lobby::s_iGameTypeIndexForFilter - 1);
            Sniper2_FrontEnd_Lobby::s_aiLobbySearchFilters[4] = Sniper2_FrontEnd_Lobby::s_xLobbySettings.m_uMapHash;

        } else {

            Sniper2_FrontEnd_Lobby::s_aiLobbySearchFilters[4] = -1;
        }
        Sniper2_FrontEnd_Lobby::s_bMapIndexForFilterChanged = false;
    }

    if (Sniper2_FrontEnd_Lobby::s_bGameTypeIndexForFilterChanged) {


        if (Sniper2_FrontEnd_Lobby::s_iGameTypeIndexForFilter > 0) {

            Sniper2_FrontEnd_Lobby::s_aiLobbySearchFilters[1] = Sniper2_FrontEnd_Lobby::s_iGameTypeIndexForFilter - 1;

        } else {

            Sniper2_FrontEnd_Lobby::s_aiLobbySearchFilters[1] = -1;
        }
        Sniper2_FrontEnd_Lobby::s_bGameTypeIndexForFilterChanged = false;
    }

    if (Sniper2_FrontEnd_Lobby::s_bGameTypeSettingsChanged) {


        pxVar = Asura_CommandConsole_VarRepository::Find(L"Frontend.Lobby.ScoreLimit");
        if (pxVar != NULL) {

            iMaxScoreLimit = Sniper2_Settings::GetGameTypeMaxScoreLimit(Sniper2_Settings::GetGameType());
            if (iMaxScoreLimit != pxVar->m_xData.iUpperLimit) {

                pxVar->m_xData.iUpperLimit = iMaxScoreLimit;

                Sniper2_FrontEnd_Lobby::s_xLobbySettings.m_xBinaryData.m_uScoreLimit = Asura_Maths::Min<unsigned int>(Sniper2_FrontEnd_Lobby::s_xLobbySettings.m_xBinaryData.m_uScoreLimit, pxVar->m_xData.iUpperLimit);

                Asura_PrintfToBfr(Sniper2_FrontEnd_Lobby::m_awcScoreLimit, L"%d", 10u, true, Sniper2_FrontEnd_Lobby::s_xLobbySettings.m_xBinaryData.m_uScoreLimit);
            }
        }

        Sniper2_FrontEnd_Lobby::s_bGameTypeSettingsChanged = false;
    }
}

// match: 0x016617B0
// Sniper2_FrontEnd_Lobby::Filter_DeInit
void Sniper2_FrontEnd_Lobby::Filter_DeInit()
{
} // pdbx: the closing brace's line entry is line 746
// match: 0x016617E0
// Sniper2_FrontEnd_Lobby::LobbyEventCallback
void Sniper2_FrontEnd_Lobby::LobbyEventCallback(ASURA_LOBBY_EVENT eCallback, const void *pParam)
{
    bool bIsMatchmaking = Asura_Matchmaking_System::IsActive();
    switch (eCallback) {
    case ASURA_LOBBY_EVENT_CHANGE_GAMESTATE:
    case ASURA_LOBBY_EVENT_CHANGE_SEARCHSTATE:
        break;
    case ASURA_LOBBY_EVENT_CHANGE_NUMPLAYERSAWAITED:
        break;
    case ASURA_LOBBY_EVENT_PLAYER_JOINED:
    {
        if (bIsMatchmaking) {
            const Asura_Lobby_Player *pxPlayer = static_cast<const Asura_Lobby_Player *>(pParam);
            if (pxPlayer != NULL && !pxPlayer->IsLocalPlayer()) {
                Sniper2_FrontEnd_Lobby::AddMatchmakingOutput(0xC41F1554, pxPlayer->GetName());
            }
        }
        break;
    }
    case ASURA_LOBBY_EVENT_PLAYER_LEFT:
    {
        if (bIsMatchmaking) {
            const Asura_Lobby_Player *pxPlayer = static_cast<const Asura_Lobby_Player *>(pParam);
            if (pxPlayer != NULL && !pxPlayer->IsLocalPlayer()) {
                Sniper2_FrontEnd_Lobby::AddMatchmakingOutput(0x464474D2, pxPlayer->GetName());
            }
        }
        if (Asura_Network::IsServer() && Asura_Network::IsExternalNetworkActive()) {
            const Asura_Lobby_Player *pxPlayer = static_cast<const Asura_Lobby_Player *>(pParam);
            Asura_Network::RemovePlayer(pxPlayer->GetClientGuid(), ASURA_NDR_UNKNOWN);
        }
        break;
    }
    case ASURA_LOBBY_EVENT_CHANGE_STATE:
    {
        if (Asura_Lobby_System::GetState() == ASURA_LOBBY_STATE_TERMINATING && Asura_Lobby_System::GetErrorCode()) {
            unsigned int uError = Sniper2_FrontEnd_Lobby::GetNDRText(-1, NULL);
            Sniper2_FrontEnd_Lobby::AddMatchmakingOutput(uError);
        }
        const Sniper2_Lobby_Player_Data *pxPlayerData = reinterpret_cast<const Sniper2_Lobby_Player_Data *>(Asura_Lobby_System::GetLocalPlayersProjectData()); // RULE-EXCEPTION: R4, Asura lobby API returns const unsigned char* project client data buffer
        if (pxPlayerData != NULL) {
            Sniper2_Lobby_Player_Data xNewPlayerData = *pxPlayerData;
            xNewPlayerData.m_cPlayerLobbyStatus = static_cast<char>(Asura_Lobby_System::GetState());
            Asura_Lobby_System::SetLocalPlayersProjectData(&xNewPlayerData);
        }
        break;
    }
    default:
    {




































        ASURA_ASSERTF(false, "Unhandled lobby event %d", eCallback);
        break; } } }
// match: 0x01661AB0
// stop: CRC: ucIgnore scope number differs (bytes identical)
void Sniper2_FrontEnd_Lobby::MatchmakingEventCallback(ASURA_MATCHMAKING_EVENT eCallback, const void *pParam)
{
    static unsigned int ls_uNumGames = 0u;
    static unsigned int ls_uGame = 0u;



    ASURA_ASSERT(Asura_Matchmaking_System::IsInitialised(), "Should not happen");
    switch (eCallback) {
    case ASURA_MATCHMAKING_EVENT_CHANGE_STATE:
    {
        const Asura_Matchmaking_States *peStates = static_cast<const Asura_Matchmaking_States *>(pParam);
        Sniper2_FrontEnd_Lobby::s_eMatchmakingState = peStates->m_eState;
        Sniper2_FrontEnd_Lobby::s_ePreviousMatchmakingState = peStates->m_ePreviousState;
        Sniper2_FrontEnd_Lobby::s_fMatchmakingStateOutputDelay = 0.0f;
        switch (peStates->m_eState) {
        case ASURA_MATCHMAKING_STATE_SEARCHING:
        case ASURA_MATCHMAKING_STATE_HOSTING:
        case ASURA_MATCHMAKING_STATE_WAITING_TO_SEARCH:
            Sniper2_FrontEnd_Lobby::s_fMatchmakingStateOutputDelay = s_fMATCHMAKING_STATE_OUTPUT_DELAY;
            break;
        case ASURA_MATCHMAKING_STATE_CREATING:
            Sniper2_FrontEnd_Lobby::AddMatchmakingOutput(0x5686D48F);
            break;
        case ASURA_MATCHMAKING_STATE_CONNECTING:
            ls_uGame = ls_uGame + 1;
            Sniper2_FrontEnd_Lobby::AddMatchmakingOutput(0x22B84F43, ls_uGame, ls_uNumGames);
            break;
        case ASURA_MATCHMAKING_STATE_CHOOSING:
            if (peStates->m_ePreviousState != ASURA_MATCHMAKING_STATE_CONNECTING) {
                ls_uGame = 0u;
                Sniper2_FrontEnd_Lobby::AddMatchmakingOutput((ls_uNumGames == 1) ? 0x06DD563Eu : 0x81FA5C17u, ls_uNumGames);
            }
            break;
        case ASURA_MATCHMAKING_STATE_NONE:
            Sniper2_FrontEnd_Lobby::s_uNumMatchmakingOutput = 0u;
            ls_uGame = 0u;
            ls_uNumGames = 0u;
            Sniper2_FrontEnd_Lobby::s_iWidenSearch = 0;
            break;
        case ASURA_MATCHMAKING_STATE_FINISHED:
            ls_uGame = 0u;
            ls_uNumGames = 0u;
            if (!Asura_Lobby_System::IsHost()) {
                Sniper2_FrontEnd_Lobby::s_uNumMatchmakingOutput = 0u;
                Sniper2_FrontEnd_Lobby::s_iWidenSearch = 0;
                Sniper2_FrontEnd_Lobby::s_bConfirmMatch = Sniper2_FrontEnd_Lobby::IsMismatchedGame();
            }
            break;
        case ASURA_MATCHMAKING_STATE_PROMPTING_TO_CREATE:
        case ASURA_MATCHMAKING_STATE_WAITING:
            break;
        }
        break;
    }
    case ASURA_MATCHMAKING_EVENT_REDUCE_QUALITY:
        Sniper2_FrontEnd_Lobby::s_iWidenSearch = Sniper2_FrontEnd_Lobby::s_iWidenSearch + 1;
        break;
    case ASURA_MATCHMAKING_EVENT_SEARCH_COMPLETE:
    {
        const unsigned int *puResults = static_cast<const unsigned int *>(pParam);
        ls_uNumGames = *puResults;
        break;
    }
    case ASURA_MATCHMAKING_EVENT_START:
        Sniper2_FrontEnd_Lobby::s_uNumMatchmakingOutput = 0u;
        break;
    default:






































        ASURA_ASSERTF(false, "Unhandled matchmaking event %d", eCallback);
        break;
    }

}

// match: 0x01661E90
bool Sniper2_FrontEnd_Lobby::IsMismatchedGame()
{
    if (Asura_Lobby_System::IsHost()) {
        return false;
    }
    if (!Asura_Lobby_System::IsConnected()) {





        ASURA_ASSERT(0, "Lobby not connected!");
        return false;
    }
    const Asura_Lobby *pxLobby = Asura_Lobby_System::GetLobby();

    ASURA_ASSERT(pxLobby, "need a valid lobby pointer!");
    if (pxLobby == NULL)
        return false;
    const Asura_Lobby_Attributes &xAttributes = pxLobby->GetAttributes();
    const void *pData = xAttributes.GetBinaryData();
    const Sniper2_Lobby_BinaryData *pxData = static_cast<const Sniper2_Lobby_BinaryData *>(pData);
    ASURA_ASSERT(pxData, "Null lobby binary data");
    if (pxData == NULL) {
        return false;
    }
    bool bExactMatch = true;
    for (unsigned int u = 0u; u < 5u; u = u + 1) {
        bExactMatch = bExactMatch && (Sniper2_FrontEnd_Lobby::s_aiLobbySearchFilters[u] == xAttributes.GetIntAttribute(u));
    }
    return !bExactMatch;
} // pdbx: the closing brace's line entry is line 996













// match: 0x01662130
// Sniper2_FrontEnd_Lobby::UpdateMatchmaking
bool Sniper2_FrontEnd_Lobby::UpdateMatchmaking()
{
    if (Asura_Matchmaking_System::ShouldPromptToCreateGame()) {
        Asura_Matchmaking_System::AcceptCreateGamePrompt();
    }
    Asura_Matchmaking_System::Update();


    if (Asura_Matchmaking_System::HasErrorOccurred()) {

        Sniper2_FrontEnd_Lobby::s_bQuitRequested = true;
        return true;
    }


    if (Sniper2_FrontEnd_Lobby::s_fMatchmakingStateOutputDelay >= 0.0f && Sniper2_FrontEnd_Lobby::s_eMatchmakingState != Sniper2_FrontEnd_Lobby::s_ePreviousMatchmakingState) {


        if (Sniper2_FrontEnd_Lobby::s_eMatchmakingState == ASURA_MATCHMAKING_STATE_WAITING_TO_SEARCH || (Sniper2_FrontEnd_Lobby::s_eMatchmakingState == ASURA_MATCHMAKING_STATE_SEARCHING && Sniper2_FrontEnd_Lobby::s_ePreviousMatchmakingState != ASURA_MATCHMAKING_STATE_WAITING_TO_SEARCH)) {
            Sniper2_FrontEnd_Lobby::s_fMatchmakingStateOutputDelay = Sniper2_FrontEnd_Lobby::s_fMatchmakingStateOutputDelay - Asura_Timers::GetFrameTime();
            if (0.0f >= Sniper2_FrontEnd_Lobby::s_fMatchmakingStateOutputDelay) {

                Sniper2_FrontEnd_Lobby::AddMatchmakingOutput(0xE22F8EDE);
            }
        } else if (Sniper2_FrontEnd_Lobby::s_eMatchmakingState == ASURA_MATCHMAKING_STATE_HOSTING) {

            Sniper2_FrontEnd_Lobby::s_fMatchmakingStateOutputDelay = Sniper2_FrontEnd_Lobby::s_fMatchmakingStateOutputDelay - Asura_Timers::GetFrameTime();
            if (0.0f >= Sniper2_FrontEnd_Lobby::s_fMatchmakingStateOutputDelay) {

                Sniper2_FrontEnd_Lobby::AddMatchmakingOutput(0xDDEFC933);
            }
        }
    }
    return Asura_Matchmaking_System::IsFinished();
} // pdbx: the closing brace's line entry is line 1041









// match: 0x01662290
// Sniper2_FrontEnd_Lobby::UpdateLobbySettings
void Sniper2_FrontEnd_Lobby::UpdateLobbySettings()
{
    const Asura_Lobby *pxLobby;
    unsigned int uMissionHash;
    const Sniper2_Asset_MetaData_Level *pxMapHeader;
    Sniper2_FrontEnd_Lobby::s_xLobbySettings.m_uPrivateSlots = Asura_Maths::Min<unsigned int>(Sniper2_FrontEnd_Lobby::s_xLobbySettings.m_uPrivateSlots, Sniper2_FrontEnd_Lobby::s_xLobbySettings.m_uMaxPlayers);
    pxLobby = Asura_Lobby_System::GetLobby();
    if (pxLobby != NULL) {
        if (!Asura_Lobby_System::IsHost()) {
            Sniper2_FrontEnd_Lobby::SetupGameFromLobbyAttributes(pxLobby->GetAttributes());
            return;
        }

        if (Sniper2_FrontEnd_Lobby::s_bMapIndexForLobbyChanged || Sniper2_FrontEnd_Lobby::s_bGameTypeIndexForLobbyChanged) {
            uMissionHash = Sniper2_Asset_MetaData_Level::GetCoopMissionByIndex(Sniper2_FrontEnd_Lobby::s_iMapIndexForLobby, Sniper2_FrontEnd_Lobby::s_iGameTypeIndexForLobby);
            if (uMissionHash != 0u) {

                Sniper2_FrontEnd_Lobby::RequestMap(uMissionHash);


                pxMapHeader = Sniper2_Asset_MetaData_Level::GetEnvironmentHeader(uMissionHash, static_cast<unsigned char>(Sniper2_FrontEnd_Lobby::s_iGameTypeIndexForLobby));
                if (pxMapHeader != NULL) {

                    Sniper2_FrontEnd_Lobby::RequestGametype(static_cast<unsigned char>(pxMapHeader->GetGameModes()));
                }
            }


            Sniper2_FrontEnd_Lobby::s_bMapIndexForLobbyChanged = false;
            Sniper2_FrontEnd_Lobby::s_bGameTypeIndexForLobbyChanged = false;
        }
    }
} // pdbx: the closing brace's line entry is line 1082





// match: 0x016623D0
// Sniper2_FrontEnd_Lobby::UpdateLobbyAttributes
void Sniper2_FrontEnd_Lobby::UpdateLobbyAttributes()
{
    if (Asura_Lobby_System::GetLobby()) {
        Asura_Lobby_Attributes xAttributes;
        Sniper2_FrontEnd_Lobby::CopyGameSettingsToAttributes(xAttributes);
        Asura_Lobby_System::SetLobbyAttributes(xAttributes);
        Sniper2_FrontEnd_Lobby::s_bRequestLobbyAttributesUpdate = false;
        Sniper2_FrontEnd_Lobby::s_fLastLobbyAttributesUpdateTime = Asura_Timers::GetServerAbsoluteTime();
    }
}



// match: 0x016624C0
// Sniper2_FrontEnd_Lobby::StartLobbyMenus
bool Sniper2_FrontEnd_Lobby::StartLobbyMenus(bool bHelp)
{
    if (!bHelp) {
        if (!Sniper2_FrontEnd_Lobby::IsInitialised()) {
            Sniper2_FrontEnd_Lobby::Initialise();
        }
    }
    return true;
} // pdbx: the closing brace's line entry is line 1106
// match: 0x01662520
// Sniper2_FrontEnd_Lobby::ShutdownLobbyMenus
bool Sniper2_FrontEnd_Lobby::ShutdownLobbyMenus(bool bHelp)
{
    if (!bHelp) {
        if (Sniper2_FrontEnd_Lobby::IsInitialised()) {
            Sniper2_FrontEnd_Lobby::s_bQuitRequested = true;
            Sniper2_FrontEnd_Lobby::Shutdown(false);
            Asura_NetLinkManager::Disconnect(false);
        }
    }
    return true;
} // pdbx: the closing brace's line entry is line 1117
// match: 0x016625A0
// Sniper2_FrontEnd_Lobby::ShutdownLobbyMenusAndOnBackCutscene
bool Sniper2_FrontEnd_Lobby::ShutdownLobbyMenusAndOnBackCutscene(const char *szArg, bool bInterrogate, bool bHelp)
{
    Sniper2_FrontEnd_Lobby::ShutdownLobbyMenus(bHelp);
    return Sniper2_FrontEnd_3DMenuHandler::Cmd_ActivateCutscene(szArg, bInterrogate, bHelp);
} // pdbx: the closing brace's line entry is line 1123
// match: 0x01662610
// Sniper2_FrontEnd_Lobby::Lobby_EnterLobby
bool Sniper2_FrontEnd_Lobby::Lobby_EnterLobby(bool bHelp)
{
    const Sniper2_Lobby_Player_Data *pxPlayerData;
    Sniper2_Lobby_Player_Data xNewPlayerData;
    if (bHelp) {
        Asura_CommandConsole::Printf("Called when entering a lobby menu.");
    } else {
        Asura_Chat_System::DisconnectLocalPlayerFromChannel(ASURA_CHAT_ALL, 1);
        Asura_Chat_System::DisconnectLocalPlayerFromChannel(ASURA_CHAT_ALL, 2);
        Asura_Chat_System::DisconnectLocalPlayerFromChannel(ASURA_CHAT_ALL, 6);
        Asura_Chat_System::ConnectLocalPlayerToChannel(ASURA_CHAT_ALL, 0);
        Asura_Chat_System::SetLocalPlayersActiveChannel(ASURA_CHAT_ALL, 0);
        Sniper2_FrontEnd_Lobby::LoadPreviewImages();
        pxPlayerData = reinterpret_cast<const Sniper2_Lobby_Player_Data *>(Asura_Lobby_System::GetLocalPlayersProjectData()); // RULE-EXCEPTION: R4, Asura lobby API returns const unsigned char* project client data buffer
        xNewPlayerData = *pxPlayerData;
        xNewPlayerData.m_cLatestLevelIndex = static_cast<char>(Sniper2_Settings::GetPlayerProfile().GetGeneralGameSettings().GetLatestMissionIndex());
        Asura_Lobby_System::SetLocalPlayersProjectData(&xNewPlayerData);
    }
    return true;
} // pdbx: the closing brace's line entry is line 1151

// match: 0x01662760
// Sniper2_FrontEnd_Lobby::Lobby_UpdateLobby
bool Sniper2_FrontEnd_Lobby::Lobby_UpdateLobby(bool bHelp)
{
    // pdbx: partial lift (1 of 45 instructions unrecognised)
    unsigned int uLobbyPlayerlist_Menu_ID;
    unsigned int t;
    if (bHelp) {
        Asura_CommandConsole::Printf("Called when in the lobby menu.");
    } else {
        uLobbyPlayerlist_Menu_ID = Sniper2_FrontEnd_Lobby::GetLobbyPlayerlistMenuID();
        t = 0u;
        for (; t < 4u; t = t + 1) {
            if (s_auSNIPER2_LOBBY_PLAYERLIST_TEAM_MENUS[t] == uLobbyPlayerlist_Menu_ID && !Asura_GUIMenu_System::IsMenuPageOpenByID(s_auSNIPER2_LOBBY_PLAYERLIST_TEAM_MENUS[t])) { // RULE-EXCEPTION: R17, PC-CLI dedicated server omits OpenMenuPage in if-branch
            } else if (Asura_GUIMenu_System::IsMenuPageOpenByID(s_auSNIPER2_LOBBY_PLAYERLIST_TEAM_MENUS[t])) {
                Asura_GUIMenu_System::CloseMenuPage(s_auSNIPER2_LOBBY_PLAYERLIST_TEAM_MENUS[t], true);
            }
        }
    }
    return true;
} // pdbx: the closing brace's line entry is line 1177





// match: 0x01662860
// Sniper2_FrontEnd_Lobby::Lobby_LeaveLobby
bool Sniper2_FrontEnd_Lobby::Lobby_LeaveLobby(bool bHelp)
{
    if (bHelp) {
        Asura_CommandConsole::Printf("Called when leaving a lobby menu.");
    } else {
        Asura_Chat_System::DisconnectLocalPlayerFromChannel(ASURA_CHAT_ALL, 0);
        Asura_GUIMenu_System::CloseMenuPage(Sniper2_FrontEnd_Lobby::GetLobbyPlayerlistMenuID(), true);
        Sniper2_FrontEnd_Lobby::ClearLobbyRequest();
        Sniper2_FrontEnd_Lobby::s_bPreviewImagesLoaded = false;
    }
    return true;
} // pdbx: the closing brace's line entry is line 1197






// match: 0x016628F0
// Sniper2_FrontEnd_Lobby::CreateLobby
bool Sniper2_FrontEnd_Lobby::CreateLobby(bool bHelp)
{
    if (bHelp) {
        Asura_CommandConsole::Printf("Create Lobby from hosts settings.");
    } else {
        Sniper2_FrontEnd_Lobby::CreateLobby();
    }
    return true;
}



// match: 0x01662960
// stop: CRC: ucIgnore scope 0x19 vs 0x1A (1 extra scope before assert; bytes identical)
void Sniper2_FrontEnd_Lobby::CreateLobby()
{
    int iGameType;
    unsigned char uNumTeams;
    Asura_Lobby_System::SetAllowJoinInProgress(Sniper2_FrontEnd_Lobby::s_bAllowJoinInProgress);
    iGameType = Sniper2_LobbySettings::GetDefaultGametype();
    uNumTeams = 1;
    if (Asura_Matchmaking_System::IsActive()) {
        Sniper2_FrontEnd_Lobby::s_iMapIndexForLobby = Sniper2_FrontEnd_Lobby::s_iMapIndexForFilter - 1;
        if (Sniper2_FrontEnd_Lobby::s_iGameTypeIndexForFilter > 0) {
            iGameType = Sniper2_FrontEnd_Lobby::s_iGameTypeIndexForFilter - 1;

        } else {

            iGameType = -1;
        }
    }

    if (Sniper2_Settings::GetIsUsingGameFrontEnd()) {

        unsigned int uMissionHash = Sniper2_Asset_MetaData_Level::GetCoopMissionByIndex(Sniper2_FrontEnd_Lobby::s_iMapIndexForLobby, iGameType);
        if (uMissionHash == 0u) {


            unsigned int uNumberCoopMissions = Sniper2_Asset_MetaData_Level::GetNumberOfCoopMissions(iGameType);
            unsigned int uRandom = Asura_Random::GetIntU(0u, uNumberCoopMissions - 1);
            uMissionHash = Sniper2_Asset_MetaData_Level::GetCoopMissionByIndex(uRandom, iGameType);


            Sniper2_FrontEnd_Lobby::s_iMapIndexForLobby = uRandom;
        }

        Sniper2_FrontEnd_Lobby::RequestMap(uMissionHash);


        const Sniper2_Asset_MetaData_Level *pxMapHeader = Sniper2_Asset_MetaData<Sniper2_Asset_MetaData_Level>::GetEntryByBPHash(uMissionHash);
        if (pxMapHeader != NULL) {

            iGameType = pxMapHeader->GetGameModes();
            if (iGameType == 4) {


                iGameType = 0;
            }

        } else {









            ASURA_ASSERT(false, "Couldn't find map header, game mode is likely to be incorrect");
        }

        Sniper2_FrontEnd_Lobby::s_iGameTypeIndexForLobby = iGameType;
    }



    Sniper2_FrontEnd_Lobby::m_bFirstMatch = true;

    Sniper2_FrontEnd_Lobby::ResetCountdownTimer();

    Sniper2_FrontEnd_Lobby::s_xLobbySettings.m_xBinaryData.m_aucBinaryData[1] = static_cast<unsigned char>(Sniper2_Settings::GetIsChallengeMode());

    Sniper2_Settings::SetGameType(static_cast<GameType>(iGameType));
    Sniper2_FrontEnd_Lobby::RequestGametype(static_cast<unsigned char>(iGameType));

    bool bPublicGame = Asura_Matchmaking_System::IsActive() || Sniper2_Settings::GetIsDevelopment();
    Sniper2_FrontEnd_Lobby::s_xLobbySettings.m_ucQuickmatch = bPublicGame ? 1 : 0;
    Sniper2_FrontEnd_Lobby::s_xLobbySettings.m_uPrivateSlots = bPublicGame ? 0 : Sniper2_FrontEnd_Lobby::s_xLobbySettings.m_uMaxPlayers;
    Sniper2_Settings::SetWindStrength(Sniper2_FrontEnd_Lobby::s_xLobbySettings.m_xBinaryData.m_uWindStrength);
    Sniper2_Settings::SetWindEnabled(Sniper2_Settings::GetWindStrength() != 0);
    Sniper2_Settings::SetBulletDropEnabled(Sniper2_FrontEnd_Lobby::s_xLobbySettings.m_xBinaryData.m_bBulletDrop);

    Sniper2_Settings::SetNumOfTeams(uNumTeams);
    Sniper2_Settings::SetDifficultyBP(Sniper2_FrontEnd_Lobby::s_xLobbySettings.m_xBinaryData.m_uDifficultyHash);
    Sniper2_Settings::SetFriendlyFire(Sniper2_FrontEnd_Lobby::s_xLobbySettings.m_xBinaryData.m_bFriendlyFire);

    Asura_Lobby_Attributes xAttributes;
    Sniper2_FrontEnd_Lobby::CopyGameSettingsToAttributes(xAttributes);






    Asura_Lobby_System::CreateLobby(Sniper2_FrontEnd_Lobby::s_xLobbySettings.m_uMaxPlayers, Sniper2_FrontEnd_Lobby::s_xLobbySettings.m_uPrivateSlots, Sniper2_Settings::GetNumOfTeams(), xAttributes);


    Sniper2_FrontEnd_Lobby::SetupTeamNames();



    Sniper2_FrontEnd_Lobby::ValidateCurrentSetup();
}



// match: 0x01662F50
// Sniper2_FrontEnd_Lobby::RequestStartGame
void Sniper2_FrontEnd_Lobby::RequestStartGame()
{
    Asura_Lobby_System::StartGame();
    if (Asura_Lobby_System::GetState() == ASURA_LOBBY_STATE_WAITING_FOR_PLAYERS) {
        Sniper2_FrontEnd_Lobby::m_bFirstMatch = false;
    }
}

// match: 0x01662FB0
// Sniper2_FrontEnd_Lobby::LeaveGameLobby
bool Sniper2_FrontEnd_Lobby::LeaveGameLobby(bool bHelp)
{
    if (!bHelp) {
        Asura_Lobby_System::LeaveLobby(27);
        Sniper2_FrontEnd_3DMenuHandler::Cmd_ActivateCutscene(szSNIPER2_PREGAME_MULTIPLAYER_CUTSCENE, false, false);
    }

    return true;
}

// match: 0x01663020
// Sniper2_FrontEnd_Lobby::Lobby_IsLocalPlayerReady
bool Sniper2_FrontEnd_Lobby::Lobby_IsLocalPlayerReady(bool bHelp)
{
    if (bHelp) {
        Asura_CommandConsole::Printf("Checks if local player is ready.");
    } else {

        Asura_CommandConsole::Printf(Sniper2_FrontEnd_Lobby::IsLocalPlayerReady() ? L"1" : L"0");
    }

    return true;
}

// match: 0x016630C0
// Sniper2_FrontEnd_Lobby::AllPlayersReady
bool Sniper2_FrontEnd_Lobby::AllPlayersReady()
{
    bool bAllPlayersReady;
    const Asura_Lobby *xLobby;
    unsigned int uPlayerIndex;
    bAllPlayersReady = true;
    xLobby = Asura_Lobby_System::GetLobby();
    if (xLobby != NULL) {
        uPlayerIndex = 0u;
        for (; bAllPlayersReady && uPlayerIndex < xLobby->GetNumPlayers(); uPlayerIndex = uPlayerIndex + 1) {
            bAllPlayersReady = xLobby->GetPlayerByIndex(uPlayerIndex).GetReadyStatus();
        }
    }
    return bAllPlayersReady;
} // pdbx: the closing brace's line entry is line 1369
// match: 0x01663170
// Sniper2_FrontEnd_Lobby::CanStartGame
bool Sniper2_FrontEnd_Lobby::CanStartGame()
{
    bool bCanStartGame;
    const Asura_Lobby *xLobby;
    unsigned int uCurrentPlayerCount;
    unsigned int uMinimumPlayers;
    bCanStartGame = false;
    if (Sniper2_Asset_MetaData_Level::GetNumberOfCoopMissions(-1) > 0) {
        xLobby = Asura_Lobby_System::GetLobby();
        if (xLobby != NULL) {
            if (xLobby->GetNumPlayers() > 1u) {
                if (!Asura_Lobby_System::IsHost() || Asura_Lobby_System::CanStartGame()) {
                    uCurrentPlayerCount = xLobby->GetNumPlayers();
                    uMinimumPlayers = Sniper2_Settings::GetGameTypeMinimumPlayers(static_cast<GameType>(Sniper2_FrontEnd_Lobby::s_xLobbySettings.m_ucGametype));
                    if (uCurrentPlayerCount >= uMinimumPlayers) {
                        if (uCurrentPlayerCount >= Sniper2_Settings::GetNumOfTeams()) {
                            bCanStartGame = true;
                        }
                    }
                }
            }
        }
    }
    bCanStartGame = bCanStartGame && Sniper2_FrontEnd_Lobby::ValidatePlayerSetup();
    return bCanStartGame;
} // pdbx: the closing brace's line entry is line 1408











// match: 0x016632F0
// Sniper2_FrontEnd_Lobby::IsLocalPlayerReady
bool Sniper2_FrontEnd_Lobby::IsLocalPlayerReady()
{
    const Asura_Lobby *pxLobby;
    const Asura_Lobby_Player *pxLocalPlayer;
    pxLobby = Asura_Lobby_System::GetLobby();
    if (pxLobby != NULL) {
        pxLocalPlayer = pxLobby->FindLocalPlayer();
        if (pxLocalPlayer != NULL) {
            return pxLocalPlayer->GetReadyStatus();
        }
    }
    return false;
} // pdbx: the closing brace's line entry is line 1423
// match: 0x01663370
// Sniper2_FrontEnd_Lobby::ValidatePlayerSetup
bool Sniper2_FrontEnd_Lobby::ValidatePlayerSetup()
{
    bool bSetupOK;
    bSetupOK = true;
    if (!Sniper2_FrontEnd_Lobby::ValidateRoleSelection()) {
        bSetupOK = false;
    }
    return bSetupOK;
} // pdbx: the closing brace's line entry is line 1435

// match: 0x016633D0
// Sniper2_FrontEnd_Lobby::ValidateRoleSelection
bool Sniper2_FrontEnd_Lobby::ValidateRoleSelection()
{
    bool bValid;
    const Asura_Lobby *pxLobby;
    unsigned char ucLastPlayerSlot;
    unsigned int uIndex;
    const Asura_Lobby_Player *pxPlayer;
    const Sniper2_Lobby_Player_Data *pxPlayerData;
    bValid = true;
    pxLobby = Asura_Lobby_System::GetLobby();
    if (pxLobby != NULL) {
        if (Sniper2_FrontEnd_Lobby::CanSelectRole()) {
            ucLastPlayerSlot = 2;
            uIndex = 0u;
            for (; uIndex < pxLobby->GetNumPlayers(); uIndex = uIndex + 1) {
                pxPlayer = Asura_Lobby_System::GetPlayerByIndex(uIndex);
                if (pxPlayer != NULL) {
                    pxPlayerData = reinterpret_cast<const Sniper2_Lobby_Player_Data *>(pxPlayer->GetProjectClientData()); // RULE-EXCEPTION: R4, Asura lobby API returns const unsigned char* project client data buffer
                    bValid = bValid && (pxPlayerData->m_cReqPlayerSlot != ucLastPlayerSlot);
                    ucLastPlayerSlot = pxPlayerData->m_cReqPlayerSlot;
                }
            }
        }
    }
    return bValid;
} // pdbx: the closing brace's line entry is line 1464

// match: 0x016634F0
// Sniper2_FrontEnd_Lobby::Lobby_CanStartGame
bool Sniper2_FrontEnd_Lobby::Lobby_CanStartGame(bool bHelp)
{
    if (bHelp) {
        Asura_CommandConsole::Printf("Checks if lobby is in a state for host to begin a match.");
    } else {
        Asura_CommandConsole::Printf(Sniper2_FrontEnd_Lobby::CanStartGame() ? L"1" : L"0");
    }
    return true;
} // pdbx: the closing brace's line entry is line 1478



// match: 0x01663590
// Sniper2_FrontEnd_Lobby::Lobby_ListScoreLimit
bool Sniper2_FrontEnd_Lobby::Lobby_ListScoreLimit(unsigned int uIndex, bool bInterrogate, bool bHelp)
{
    if (bHelp || bInterrogate) {
            Asura_CommandConsole::Printf("Display score limit set for lobby");
            return true;
        } else {
            if (uIndex == 0u) {
                Asura_CommandConsole::Printf(L"%d", Sniper2_FrontEnd_Lobby::s_xLobbySettings.m_xBinaryData.m_uScoreLimit);
                return true;
            }
        }
    return false;
} // pdbx: the closing brace's line entry is line 1497




// match: 0x01663630
// Sniper2_FrontEnd_Lobby::Lobby_ListTimeLimitMinutes
bool Sniper2_FrontEnd_Lobby::Lobby_ListTimeLimitMinutes(unsigned int uIndex, bool bInterrogate, bool bHelp)
{
    if (bHelp || bInterrogate) {
            Asura_CommandConsole::Printf("Display time limit in seconds set for lobby");
            return true;
        } else {
            if (uIndex == 0u) {
                Asura_CommandConsole::Printf(L"%d", Sniper2_FrontEnd_Lobby::s_xLobbySettings.m_xBinaryData.m_uTimeLimitSecs);
                return true;
            }
        }
    return false;
} // pdbx: the closing brace's line entry is line 1516




// match: 0x016636D0
// Sniper2_FrontEnd_Lobby::Lobby_ListRespawnTimeSeconds
bool Sniper2_FrontEnd_Lobby::Lobby_ListRespawnTimeSeconds(unsigned int uIndex, bool bInterrogate, bool bHelp)
{
    if (bHelp || bInterrogate) {
            Asura_CommandConsole::Printf("Display respawn time in seconds set for lobby");
            return true;
        } else {
            if (uIndex == 0u) {
                Asura_CommandConsole::Printf(L"%d", Sniper2_FrontEnd_Lobby::s_xLobbySettings.m_xBinaryData.m_uRespawnTimeSecs);
                return true;
            }
        }
    return false;
} // pdbx: the closing brace's line entry is line 1535




// match: 0x01663770
// Sniper2_FrontEnd_Lobby::Lobby_OnBackKeypress
bool Sniper2_FrontEnd_Lobby::Lobby_OnBackKeypress(bool bHelp)
{
    if (bHelp) {
        Asura_CommandConsole::Printf("Responds to the user pressing back to get out of the lobby");
    } else {
        Sniper2_GUIMenu_MessageBox_Confirm::GetInstance().OpenConfirmGoingBack(Asura_GUIMenu_MessageBox::BUTTON_YESNO);
    }
    return true;
} // pdbx: the closing brace's line entry is line 1549



// match: 0x016637E0
// Sniper2_FrontEnd_Lobby::Lobby_PopulateMapName
bool Sniper2_FrontEnd_Lobby::Lobby_PopulateMapName(unsigned int uIndex, bool bInterrogate, bool bHelp)
{
    const Sniper2_Asset_MetaData_Level *pxMapHeader;
    if (bHelp || bInterrogate) {
            Asura_CommandConsole::Printf("Populate listbox with current map localised name.");
        } else {
            if (uIndex == 0u) {
                pxMapHeader = Sniper2_Asset_MetaData<Sniper2_Asset_MetaData_Level>::GetEntryByBPHash(Sniper2_FrontEnd_Lobby::s_xLobbySettings.m_uMapHash);
                if (pxMapHeader != NULL) {
                    Asura_CommandConsole::Printf(L"%s", pxMapHeader->GetLocalisedName());
                } else {





                    Asura_CommandConsole::Printf(L"%s", L"NAME MISSING");
                }


            } else {

                return false;
            }
        }

    return true;
} // pdbx: the closing brace's line entry is line 1583




// match: 0x016638B0
// Sniper2_FrontEnd_Lobby::Lobby_PopulateMapGametype
bool Sniper2_FrontEnd_Lobby::Lobby_PopulateMapGametype(unsigned int uIndex, bool bInterrogate, bool bHelp)
{
    if (bHelp || bInterrogate) {
            Asura_CommandConsole::Printf("Populate listbox with current map gametype.");
        } else {
            if (uIndex == 0u) {
                Asura_CommandConsole::Printf(L"%s", Sniper2_Multiplayer_GameRules::GetGametypeName(static_cast<GameType>(Sniper2_FrontEnd_Lobby::s_xLobbySettings.m_ucGametype)));

            } else {

                return false;
            }
        }

    return true;
} // pdbx: the closing brace's line entry is line 1604



// match: 0x01663950
// Sniper2_FrontEnd_Lobby::Lobby_PopulateMapPreviewImage
bool Sniper2_FrontEnd_Lobby::Lobby_PopulateMapPreviewImage(unsigned int uIndex, bool bInterrogate, bool bHelp)
{
    // pdbx: partial lift (1 of 116 instructions unrecognised)
    int iMapDisplayTexture;
    const Sniper2_Asset_MetaData_Level *pxMapHeader;
    if (bHelp || bInterrogate) {
            Asura_CommandConsole::PrintRaw(L"Populates a list box with the preview image of a map");
        } else {
            if (uIndex == 0u) {
                iMapDisplayTexture = -1;
                pxMapHeader = Sniper2_Asset_MetaData_Level::GetEnvironmentHeader(Sniper2_FrontEnd_Lobby::s_xLobbySettings.m_uMapHash, static_cast<unsigned char>(Sniper2_FrontEnd_Lobby::s_xLobbySettings.m_ucGametype));
                if (pxMapHeader != NULL) {
                    iMapDisplayTexture = pxMapHeader->GetPreviewTexture();





                    ASURA_ASSERTF(iMapDisplayTexture > ASURA_TEXTURE_NONE, "Map Header for %S is missing preview image", pxMapHeader->GetLocalisedName());
                }
                if (iMapDisplayTexture <= -1) {
                    iMapDisplayTexture = Asura_Texture_Management::GetTextureIndex("\\MapHeader\\MH_Placeholder.tga");



                    ASURA_ASSERT(iMapDisplayTexture > ASURA_TEXTURE_NONE, "Placeholder Map Header preview image is missing");
                }
                if (iMapDisplayTexture > -1) {
                    Asura_GUIMenu_ImageDesc xImageDesc(iMapDisplayTexture);
                    Asura_GUIMenu_Widget_ListBoxEntry::AddImageElementCallback(xImageDesc);
                } else {




                    ASURA_ASSERT(false, "Map header preview image could not be found");
                }
            } else {
                return false;
            }
        }

    return true;
} // pdbx: the closing brace's line entry is line 1651

// match: 0x01663BD0
// Sniper2_FrontEnd_Lobby::Lobby_PopulateMapList
bool Sniper2_FrontEnd_Lobby::Lobby_PopulateMapList(unsigned int uIndex, bool bInterrogate, bool bHelp)
{
    unsigned int uMissionHash;
    int iCoopCampaignIndex;
    const Sniper2_Asset_MetaData_Level *pxMapHeader;
    if (bHelp || bInterrogate) {
            Asura_CommandConsole::PrintRaw(L"Populates a list box with a list of available maps to play");
        } else {
            if (uIndex < Sniper2_Asset_MetaData_Level::GetNumberOfCoopMissions(Sniper2_FrontEnd_Lobby::s_iGameTypeIndexForLobby)) {
                uMissionHash = Sniper2_Asset_MetaData_Level::GetCoopMissionByIndex(uIndex, Sniper2_FrontEnd_Lobby::s_iGameTypeIndexForLobby);
                iCoopCampaignIndex = Sniper2_Asset_MetaData_Level::FindCampaignMissionIndex(uMissionHash, false);
                if (iCoopCampaignIndex <= Sniper2_FrontEnd_Lobby::GetLatestLevelIndex() || Sniper2_FrontEnd::GetCheatUnlockLevels()) {
                    pxMapHeader = Sniper2_Asset_MetaData<Sniper2_Asset_MetaData_Level>::GetEntryByBPHash(uMissionHash);
                    if (pxMapHeader != NULL) {
                        Asura_CommandConsole::Printf(L"%s", pxMapHeader->GetLocalisedName());
                    } else {





                        Asura_CommandConsole::Printf(L"%s", L"NAME MISSING");
                    }

                    return true;
                }
            }
        }
    return false;
} // pdbx: the closing brace's line entry is line 1687




// match: 0x01663D40
// Sniper2_FrontEnd_Lobby::Lobby_PopulateGameTypeList
bool Sniper2_FrontEnd_Lobby::Lobby_PopulateGameTypeList(unsigned int uIndex, bool bInterrogate, bool bHelp)
{
    GameType eGameType;
    if (bHelp) {
        Asura_CommandConsole::PrintRaw(L"Prints the name of the currently selected game type lobby index");
    } else {
        if (uIndex < 4u) {
            eGameType = static_cast<GameType>(uIndex);
            Asura_CommandConsole::Printf(L"%s", Sniper2_Multiplayer_GameRules::GetGametypeName(static_cast<GameType>(eGameType)));
            return true;
        } else {




            Asura_CommandConsole::Printf(L"%s", L"NAME MISSING");
        }
    }


    return false;
}





// match: 0x01663DF0
// Sniper2_FrontEnd_Lobby::Lobby_IsMatchLaunching
bool Sniper2_FrontEnd_Lobby::Lobby_IsMatchLaunching(bool bHelp)
{
    if (bHelp) {
        Asura_CommandConsole::Printf("Returns true if the match launch countdown has begun.");
    } else {


        bool bLaunching = (Asura_Lobby_System::IsJoiningGameInProgress() && !Sniper2_FrontEnd_Lobby::IsLocalPlayerReady()) ? false : (Sniper2_FrontEnd_Lobby::s_xLobbySettings.m_xBinaryData.m_fMatchStartTime != 0.0f);
        Asura_CommandConsole::PrintRaw(bLaunching ? L"1" : L"0");
    }
    return true;
} // pdbx: the closing brace's line entry is line 1734




// match: 0x01663F10
// Sniper2_FrontEnd_Lobby::Lobby_PopulateCountdownTime
bool Sniper2_FrontEnd_Lobby::Lobby_PopulateCountdownTime(unsigned int uIndex, bool bInterrogate, bool bHelp)
{
    bool bStartTimeSet;
    float fTimeToStartGame;
    unsigned int uCountDownTimer;
    if (bHelp || bInterrogate) {
            Asura_CommandConsole::Printf("Populate listbox with current countdown time.");
        } else {
            if (uIndex == 0u) {
                bStartTimeSet = Sniper2_FrontEnd_Lobby::s_xLobbySettings.m_xBinaryData.m_fMatchStartTime != 0.0f;
                fTimeToStartGame = Asura_Maths::Max<float>(0.0f, Sniper2_FrontEnd_Lobby::s_xLobbySettings.m_xBinaryData.m_fMatchStartTime - Asura_Timers::GetServerAbsoluteTime());
                uCountDownTimer = Asura_Maths::FloatToInt_Ceil(bStartTimeSet ? fTimeToStartGame : Sniper2_FrontEnd_Lobby::GetMatchStartCountdownTime());
                Asura_CommandConsole::Printf(L"%02d", uCountDownTimer);
            } else {
                return false;
            }
        }
    return true;
} // pdbx: the closing brace's line entry is line 1758



// match: 0x016641D0
// Sniper2_FrontEnd_Lobby::Lobby_ToggleBulletDrop
bool Sniper2_FrontEnd_Lobby::Lobby_ToggleBulletDrop(bool bHelp)
{
    if (bHelp) {
        Asura_CommandConsole::Printf("Toggle bullet drop on/off");
    } else {
        Sniper2_FrontEnd_Lobby::s_xLobbySettings.m_xBinaryData.m_bBulletDrop = Sniper2_FrontEnd_Lobby::s_xLobbySettings.m_xBinaryData.m_bBulletDrop == 0;
    }
    return true;
} // pdbx: the closing brace's line entry is line 1772



// match: 0x01664250
// Sniper2_FrontEnd_Lobby::Lobby_ToggleFriendlyFire
bool Sniper2_FrontEnd_Lobby::Lobby_ToggleFriendlyFire(bool bHelp)
{
    if (bHelp) {
        Asura_CommandConsole::Printf("Toggle Friendly Fire on/off");
    } else {
        Sniper2_FrontEnd_Lobby::s_xLobbySettings.m_xBinaryData.m_bFriendlyFire = Sniper2_FrontEnd_Lobby::s_xLobbySettings.m_xBinaryData.m_bFriendlyFire == 0;
    }
    return true;
} // pdbx: the closing brace's line entry is line 1786



// match: 0x016642D0
// Sniper2_FrontEnd_Lobby::Lobby_GetPlayerSlot
bool Sniper2_FrontEnd_Lobby::Lobby_GetPlayerSlot(unsigned int uIndex, bool bInterrogate, bool bHelp)
{
    // pdbx: partial lift (1 of 64 instructions unrecognised)
    const Asura_Lobby_Player *pxPlayer;
    const Sniper2_Lobby_Player_Data *pxPlayerData;
    unsigned char ucPlayerSlot;
    const wchar_t *wszPlayerSlotName;
    if (bHelp || bInterrogate) {
            Asura_CommandConsole::Printf("Populate list box with player slot");
            return true;
        }
        if (uIndex < Asura_Lobby_System::GetNumPlayers()) {
            pxPlayer = Asura_Lobby_System::GetPlayerByIndex(uIndex);
            if (pxPlayer != NULL) {
                pxPlayerData = reinterpret_cast<const Sniper2_Lobby_Player_Data *>(pxPlayer->GetProjectClientData()); // RULE-EXCEPTION: R4, Asura lobby API returns const unsigned char* project client data buffer
                ucPlayerSlot = pxPlayerData->m_cReqPlayerSlot;
                if (!Sniper2_FrontEnd_Lobby::CanSelectRole()) {
                    ucPlayerSlot = 0;
                }
                wszPlayerSlotName = NULL;
                switch (ucPlayerSlot) {
                case 0:
                    wszPlayerSlotName = Asura_HashedLocalisedText::GetString(0x33155F, 0xD5ECC9F1);
                    break;
                case 1:
                    wszPlayerSlotName = Asura_HashedLocalisedText::GetString(0x33155F, 0xEB6CBB1D);
                    break;
                }
                Asura_CommandConsole::PrintRaw(wszPlayerSlotName != NULL ? wszPlayerSlotName : L"");
            }
            return true;
        }
    return false;
} // pdbx: the closing brace's line entry is line 1837















// match: 0x01664440
// Sniper2_FrontEnd_Lobby::Lobby_GetPlayerRole
bool Sniper2_FrontEnd_Lobby::Lobby_GetPlayerRole(unsigned int uIndex, bool bInterrogate, bool bHelp)
{
    const Asura_Lobby_Player *pxPlayer;
    const Sniper2_Lobby_Player_Data *pxPlayerData;
    unsigned char ucPlayerSlot;
    if (bHelp || bInterrogate) {
            Asura_CommandConsole::Printf("Returns player role, Sniper=0, Spotter=1");
            return true;
        }
        if (uIndex < Asura_Lobby_System::GetNumPlayers()) {
            pxPlayer = Asura_Lobby_System::GetPlayerByIndex(uIndex);
            if (pxPlayer != NULL) {
                pxPlayerData = reinterpret_cast<const Sniper2_Lobby_Player_Data *>(pxPlayer->GetProjectClientData()); // RULE-EXCEPTION: R4, Asura lobby API returns const unsigned char* project client data buffer
                ucPlayerSlot = pxPlayerData->m_cReqPlayerSlot;
                if (!Sniper2_FrontEnd_Lobby::CanSelectRole()) {
                    ucPlayerSlot = 0;
                }
                Asura_CommandConsole::Printf(L"%d", ucPlayerSlot);
            }
            return true;
        }
    return false;
} // pdbx: the closing brace's line entry is line 1868






// match: 0x01664520
// Sniper2_FrontEnd_Lobby::Lobby_SelectLocalPlayerSlot
bool Sniper2_FrontEnd_Lobby::Lobby_SelectLocalPlayerSlot(unsigned int uIndex, bool bInterrogate, bool bHelp)
{
    const Sniper2_Lobby_Player_Data *pxPlayerData;
    unsigned char ucPlayerSlot;
    unsigned char ucNewPlayerSlot;
    Sniper2_Lobby_Player_Data xNewPlayerData;
    if (bHelp || bInterrogate) {
            Asura_CommandConsole::Printf("Select / unselect a player slot");
            return true;
        }
        if (uIndex < 2u) {
            pxPlayerData = reinterpret_cast<const Sniper2_Lobby_Player_Data *>(Asura_Lobby_System::GetLocalPlayersProjectData()); // RULE-EXCEPTION: R4, Asura lobby API returns const unsigned char* project client data buffer
            ucPlayerSlot = pxPlayerData->m_cReqPlayerSlot;
            ucNewPlayerSlot = 2;
            if (uIndex != ucPlayerSlot) {
                ucNewPlayerSlot = static_cast<unsigned char>(uIndex);
            }

            xNewPlayerData = *pxPlayerData;
            xNewPlayerData.m_cReqPlayerSlot = ucNewPlayerSlot;
            Asura_Lobby_System::SetLocalPlayersProjectData(&xNewPlayerData);
            return true;
        }
    return false;
} // pdbx: the closing brace's line entry is line 1899




// match: 0x01664640
// Sniper2_FrontEnd_Lobby::Lobby_ToggleLocalPlayerSlot
bool Sniper2_FrontEnd_Lobby::Lobby_ToggleLocalPlayerSlot(bool bHelp)
{
    // pdbx: partial lift (5 of 37 instructions unrecognised)
    const Sniper2_Lobby_Player_Data *pxPlayerData;
    unsigned char ucPlayerSlot;
    unsigned char ucNewPlayerSlot;
    Sniper2_Lobby_Player_Data xNewPlayerData;
    if (bHelp) {
        Asura_CommandConsole::Printf("Toggle player slot");
        return true;
    }
    pxPlayerData = reinterpret_cast<const Sniper2_Lobby_Player_Data *>(Asura_Lobby_System::GetLocalPlayersProjectData()); // RULE-EXCEPTION: R4, Asura lobby API returns const unsigned char* project client data buffer
    ucPlayerSlot = pxPlayerData->m_cReqPlayerSlot;
    ucNewPlayerSlot = static_cast<unsigned char>((ucPlayerSlot + 1) % 2);
    xNewPlayerData = *pxPlayerData;
    xNewPlayerData.m_cReqPlayerSlot = ucNewPlayerSlot;
    Asura_Lobby_System::SetLocalPlayersProjectData(&xNewPlayerData);
    return true;
} // pdbx: the closing brace's line entry is line 1921

// match: 0x01664750
// Sniper2_FrontEnd_Lobby::Lobby_Team1TeamName
bool Sniper2_FrontEnd_Lobby::Lobby_Team1TeamName(unsigned int uIndex, bool bInterrogate, bool bHelp)
{
    const Asura_Lobby *pxLobby;
    if (bHelp || bInterrogate) {
            Asura_CommandConsole::Printf("Populate listbox with players name.");
            return true;
        } else {
            if (uIndex == 0u) {
                pxLobby = Asura_Lobby_System::GetLobby();
                if (pxLobby != NULL) {
                    Asura_CommandConsole::PrintRaw(pxLobby->GetTeamName(0));
                    return true;
                }
            }
        }
    return false;
} // pdbx: the closing brace's line entry is line 1944




// match: 0x01664800
// Sniper2_FrontEnd_Lobby::Lobby_Team1GetPlayerName
bool Sniper2_FrontEnd_Lobby::Lobby_Team1GetPlayerName(unsigned int uIndex, bool bInterrogate, bool bHelp)
{
    const wchar_t *pwcPlayerName;
    if (bHelp || bInterrogate) {
            Asura_CommandConsole::Printf("Populate listbox with players name.");
            return true;
        } else {
            pwcPlayerName = Sniper2_FrontEnd_Lobby::GetTeamPlayerNameByIndex(0, uIndex);
            if (pwcPlayerName != NULL) {
                Asura_CommandConsole::PrintRaw(pwcPlayerName);
                return true;
            }
        }
    return false;
} // pdbx: the closing brace's line entry is line 1964



// match: 0x016648A0
// Sniper2_FrontEnd_Lobby::Lobby_GetLocalPlayerIndex
bool Sniper2_FrontEnd_Lobby::Lobby_GetLocalPlayerIndex(bool bHelp)
{
    const Asura_Lobby *pxLobby;
    unsigned int uLocalPlayerIndex;
    unsigned int uPlayer;
    if (bHelp) {
        Asura_CommandConsole::Printf("Get local player index");
        return true;
    } else {
        pxLobby = Asura_Lobby_System::GetLobby();
        uLocalPlayerIndex = 0u;
        if (pxLobby != NULL) {
            uPlayer = 0u;
            for (; uPlayer < pxLobby->GetNumPlayers(); uPlayer = uPlayer + 1) {
                const Asura_Lobby_Player &xPlayer = pxLobby->GetPlayerByIndex(uPlayer);
                if (xPlayer.IsLocalPlayer()) {
                    uLocalPlayerIndex = uPlayer;
                    break;
                }
            }
            Asura_CommandConsole::Printf("%d", uLocalPlayerIndex);
            return true;
        }
    }
    return false;
} // pdbx: the closing brace's line entry is line 1994


// match: 0x01664990
// Sniper2_FrontEnd_Lobby::GetLatestLevelIndex
int Sniper2_FrontEnd_Lobby::GetLatestLevelIndex()
{
    int iLatestLevel;
    unsigned int uPlayerIndex;
    const Asura_Lobby_Player *pxPlayer;
    const Sniper2_Lobby_Player_Data *pxPlayerData;
    iLatestLevel = 1;
    if (Asura_Lobby_System::IsInitialised()) {
        uPlayerIndex = 0u;
        for (; uPlayerIndex < Asura_Lobby_System::GetNumPlayers(); uPlayerIndex = uPlayerIndex + 1) {
            pxPlayer = Asura_Lobby_System::GetPlayerByIndex(uPlayerIndex);
            if (pxPlayer != NULL) {
                pxPlayerData = reinterpret_cast<const Sniper2_Lobby_Player_Data *>(pxPlayer->GetProjectClientData()); // RULE-EXCEPTION: R4, Asura lobby API returns const unsigned char* project client data buffer
                if (pxPlayerData != NULL) {
                    iLatestLevel = Asura_Maths::Max<int>(iLatestLevel, pxPlayerData->m_cLatestLevelIndex);
                }
            }
        }
    }
    return iLatestLevel;
} // pdbx: the closing brace's line entry is line 2015
// match: 0x01664AB0
// Sniper2_FrontEnd_Lobby::Lobby_Team1GetPlayerLatency
bool Sniper2_FrontEnd_Lobby::Lobby_Team1GetPlayerLatency(unsigned int uIndex, bool bInterrogate, bool bHelp)
{
    short sPlayerLatency;
    if (bHelp || bInterrogate) {
            Asura_CommandConsole::Printf("Populate listbox with players latency.");
            return true;
        } else {
            sPlayerLatency = static_cast<short>(Sniper2_FrontEnd_Lobby::GetTeamPlayerLatencyByIndex(0, uIndex));
            if (sPlayerLatency > 0) {
                Asura_CommandConsole::Printf(L"%d ms", sPlayerLatency);
                return true;
            }
            Asura_CommandConsole::PrintRaw(L"");
            if (!sPlayerLatency) {
                return true;
            }
        }
    return false;
} // pdbx: the closing brace's line entry is line 2041



// match: 0x01664B80
// Sniper2_FrontEnd_Lobby::Lobby_Team1IsPlayerHost
bool Sniper2_FrontEnd_Lobby::Lobby_Team1IsPlayerHost(unsigned int uIndex, bool bInterrogate, bool bHelp)
{
    const Asura_Lobby *pxLobby;
    if (bHelp || bInterrogate) {
            Asura_CommandConsole::Printf("Return if player is host.");
            return true;
        } else {
            pxLobby = Asura_Lobby_System::GetLobby();
            if (pxLobby != NULL) {
                if (uIndex < pxLobby->GetNumPlayersForTeam(0)) {
                    Asura_CommandConsole::PrintRaw(Sniper2_FrontEnd_Lobby::GetTeamsIsPlayerHostByIndex(0, uIndex) ? L"1" : L"0");
                    return true;
                }
            }
        }
    return false;
} // pdbx: the closing brace's line entry is line 2061

// match: 0x01664C60
// Sniper2_FrontEnd_Lobby::Lobby_Team1IsPlayerReady
bool Sniper2_FrontEnd_Lobby::Lobby_Team1IsPlayerReady(unsigned int uIndex, bool bInterrogate, bool bHelp)
{
    const Asura_Lobby *pxLobby;
    if (bHelp || bInterrogate) {
            Asura_CommandConsole::Printf("Return if player is ready.");
            return true;
        } else {
            pxLobby = Asura_Lobby_System::GetLobby();
            if (pxLobby != NULL) {
                if (uIndex < pxLobby->GetNumPlayersForTeam(0)) {
                    Asura_CommandConsole::PrintRaw(Sniper2_FrontEnd_Lobby::GetTeamIsPlayerReadyByIndex(0, uIndex) ? L"1" : L"0");
                    return true;
                }
            }
        }
    return false;
} // pdbx: the closing brace's line entry is line 2081

// match: 0x01664D40
// Sniper2_FrontEnd_Lobby::Lobby_Team2TeamName
bool Sniper2_FrontEnd_Lobby::Lobby_Team2TeamName(unsigned int uIndex, bool bInterrogate, bool bHelp)
{
    const Asura_Lobby *pxLobby;
    if (bHelp || bInterrogate) {
            Asura_CommandConsole::Printf("Populate listbox with players name.");
            return true;
        } else {
            if (uIndex == 0u) {
                pxLobby = Asura_Lobby_System::GetLobby();
                if (pxLobby != NULL) {
                    Asura_CommandConsole::PrintRaw(pxLobby->GetTeamName(1));
                    return true;
                }
            }
        }
    return false;
} // pdbx: the closing brace's line entry is line 2104




// match: 0x01664DF0
// Sniper2_FrontEnd_Lobby::Lobby_Team2GetPlayerName
bool Sniper2_FrontEnd_Lobby::Lobby_Team2GetPlayerName(unsigned int uIndex, bool bInterrogate, bool bHelp)
{
    const wchar_t *pwcPlayerName;
    if (bHelp || bInterrogate) {
            Asura_CommandConsole::Printf("Populate listbox with players name.");
            return true;
        } else {
            pwcPlayerName = Sniper2_FrontEnd_Lobby::GetTeamPlayerNameByIndex(1, uIndex);
            if (pwcPlayerName != NULL) {
                Asura_CommandConsole::PrintRaw(pwcPlayerName);
                return true;
            }
        }
    return false;
} // pdbx: the closing brace's line entry is line 2124



// match: 0x01664E90
// Sniper2_FrontEnd_Lobby::Lobby_Team2GetPlayerLatency
bool Sniper2_FrontEnd_Lobby::Lobby_Team2GetPlayerLatency(unsigned int uIndex, bool bInterrogate, bool bHelp)
{
    short sPlayerLatency;
    if (bHelp || bInterrogate) {
            Asura_CommandConsole::Printf("Populate listbox with players latency.");
            return true;
        } else {
            sPlayerLatency = static_cast<short>(Sniper2_FrontEnd_Lobby::GetTeamPlayerLatencyByIndex(1, uIndex));
            if (sPlayerLatency > 0) {
                Asura_CommandConsole::Printf(L"%d ms", sPlayerLatency);
                return true;
            }
            Asura_CommandConsole::PrintRaw(L"");
            if (!sPlayerLatency) {
                return true;
            }
        }
    return false;
} // pdbx: the closing brace's line entry is line 2150





// match: 0x01664F60
// Sniper2_FrontEnd_Lobby::Lobby_Team2IsPlayerHost
bool Sniper2_FrontEnd_Lobby::Lobby_Team2IsPlayerHost(unsigned int uIndex, bool bInterrogate, bool bHelp)
{
    const Asura_Lobby *pxLobby;
    if (bHelp || bInterrogate) {
            Asura_CommandConsole::Printf("Return if player is host.");
            return true;
        } else {
            pxLobby = Asura_Lobby_System::GetLobby();
            if (pxLobby != NULL) {
                if (uIndex < pxLobby->GetNumPlayersForTeam(1)) {
                    Asura_CommandConsole::PrintRaw(Sniper2_FrontEnd_Lobby::GetTeamsIsPlayerHostByIndex(1, uIndex) ? L"1" : L"0");
                    return true;
                }
            }
        }
    return false;
} // pdbx: the closing brace's line entry is line 2170

// match: 0x01665040
// Sniper2_FrontEnd_Lobby::Lobby_Team2IsPlayerReady
bool Sniper2_FrontEnd_Lobby::Lobby_Team2IsPlayerReady(unsigned int uIndex, bool bInterrogate, bool bHelp)
{
    const Asura_Lobby *pxLobby;
    if (bHelp || bInterrogate) {
            Asura_CommandConsole::Printf("Return if player is ready.");
            return true;
        } else {
            pxLobby = Asura_Lobby_System::GetLobby();
            if (pxLobby != NULL) {
                if (uIndex < pxLobby->GetNumPlayersForTeam(1)) {
                    Asura_CommandConsole::PrintRaw(Sniper2_FrontEnd_Lobby::GetTeamIsPlayerReadyByIndex(1, uIndex) ? L"1" : L"0");
                    return true;
                }
            }
        }
    return false;
} // pdbx: the closing brace's line entry is line 2190

// match: 0x01665120
// Sniper2_FrontEnd_Lobby::Lobby_Team3TeamName
bool Sniper2_FrontEnd_Lobby::Lobby_Team3TeamName(unsigned int uIndex, bool bInterrogate, bool bHelp)
{
    const Asura_Lobby *pxLobby;
    if (bHelp || bInterrogate) {
            Asura_CommandConsole::Printf("Populate listbox with players name.");
            return true;
        } else {
            if (uIndex == 0u) {
                pxLobby = Asura_Lobby_System::GetLobby();
                if (pxLobby != NULL) {
                    Asura_CommandConsole::PrintRaw(pxLobby->GetTeamName(2));
                    return true;
                }
            }
        }
    return false;
} // pdbx: the closing brace's line entry is line 2213




// match: 0x016651D0
// Sniper2_FrontEnd_Lobby::Lobby_Team3GetPlayerName
bool Sniper2_FrontEnd_Lobby::Lobby_Team3GetPlayerName(unsigned int uIndex, bool bInterrogate, bool bHelp)
{
    const wchar_t *pwcPlayerName;
    if (bHelp || bInterrogate) {
            Asura_CommandConsole::Printf("Populate listbox with players name.");
            return true;
        } else {
            pwcPlayerName = Sniper2_FrontEnd_Lobby::GetTeamPlayerNameByIndex(2, uIndex);
            if (pwcPlayerName != NULL) {
                Asura_CommandConsole::PrintRaw(pwcPlayerName);
                return true;
            }
        }
    return false;
} // pdbx: the closing brace's line entry is line 2233



// match: 0x01665270
// Sniper2_FrontEnd_Lobby::Lobby_Team3GetPlayerLatency
bool Sniper2_FrontEnd_Lobby::Lobby_Team3GetPlayerLatency(unsigned int uIndex, bool bInterrogate, bool bHelp)
{
    short sPlayerLatency;
    if (bHelp || bInterrogate) {
            Asura_CommandConsole::Printf("Populate listbox with players latency.");
            return true;
        } else {
            sPlayerLatency = static_cast<short>(Sniper2_FrontEnd_Lobby::GetTeamPlayerLatencyByIndex(2, uIndex));
            if (sPlayerLatency > 0) {
                Asura_CommandConsole::Printf(L"%d ms", sPlayerLatency);
                return true;
            }
            Asura_CommandConsole::PrintRaw(L"");
            if (!sPlayerLatency) {
                return true;
            }
        }
    return false;
} // pdbx: the closing brace's line entry is line 2259





// match: 0x01665340
// Sniper2_FrontEnd_Lobby::Lobby_Team3IsPlayerHost
bool Sniper2_FrontEnd_Lobby::Lobby_Team3IsPlayerHost(unsigned int uIndex, bool bInterrogate, bool bHelp)
{
    const Asura_Lobby *pxLobby;
    if (bHelp || bInterrogate) {
            Asura_CommandConsole::Printf("Return if player is host.");
            return true;
        } else {
            pxLobby = Asura_Lobby_System::GetLobby();
            if (pxLobby != NULL) {
                if (uIndex < pxLobby->GetNumPlayersForTeam(2)) {
                    Asura_CommandConsole::PrintRaw(Sniper2_FrontEnd_Lobby::GetTeamsIsPlayerHostByIndex(2, uIndex) ? L"1" : L"0");
                    return true;
                }
            }
        }
    return false;
} // pdbx: the closing brace's line entry is line 2279

// match: 0x01665420
// Sniper2_FrontEnd_Lobby::Lobby_Team3IsPlayerReady
bool Sniper2_FrontEnd_Lobby::Lobby_Team3IsPlayerReady(unsigned int uIndex, bool bInterrogate, bool bHelp)
{
    const Asura_Lobby *pxLobby;
    if (bHelp || bInterrogate) {
            Asura_CommandConsole::Printf("Return if player is ready.");
            return true;
        } else {
            pxLobby = Asura_Lobby_System::GetLobby();
            if (pxLobby != NULL) {
                if (uIndex < pxLobby->GetNumPlayersForTeam(2)) {
                    Asura_CommandConsole::PrintRaw(Sniper2_FrontEnd_Lobby::GetTeamIsPlayerReadyByIndex(2, uIndex) ? L"1" : L"0");
                    return true;
                }
            }
        }
    return false;
} // pdbx: the closing brace's line entry is line 2299

// match: 0x01665500
// Sniper2_FrontEnd_Lobby::Lobby_Team4TeamName
bool Sniper2_FrontEnd_Lobby::Lobby_Team4TeamName(unsigned int uIndex, bool bInterrogate, bool bHelp)
{
    const Asura_Lobby *pxLobby;
    if (bHelp || bInterrogate) {
            Asura_CommandConsole::Printf("Populate listbox with players name.");
            return true;
        } else {
            if (uIndex == 0u) {
                pxLobby = Asura_Lobby_System::GetLobby();
                if (pxLobby != NULL) {
                    Asura_CommandConsole::PrintRaw(pxLobby->GetTeamName(3));
                    return true;
                }
            }
        }
    return false;
} // pdbx: the closing brace's line entry is line 2322




// match: 0x016655B0
// Sniper2_FrontEnd_Lobby::Lobby_Team4GetPlayerName
bool Sniper2_FrontEnd_Lobby::Lobby_Team4GetPlayerName(unsigned int uIndex, bool bInterrogate, bool bHelp)
{
    const wchar_t *pwcPlayerName;
    if (bHelp || bInterrogate) {
            Asura_CommandConsole::Printf("Populate listbox with players name.");
            return true;
        } else {
            pwcPlayerName = Sniper2_FrontEnd_Lobby::GetTeamPlayerNameByIndex(3, uIndex);
            if (pwcPlayerName != NULL) {
                Asura_CommandConsole::PrintRaw(pwcPlayerName);
                return true;
            }
        }
    return false;
} // pdbx: the closing brace's line entry is line 2342



// match: 0x01665650
// Sniper2_FrontEnd_Lobby::Lobby_Team4GetPlayerLatency
bool Sniper2_FrontEnd_Lobby::Lobby_Team4GetPlayerLatency(unsigned int uIndex, bool bInterrogate, bool bHelp)
{
    short sPlayerLatency;
    if (bHelp || bInterrogate) {
            Asura_CommandConsole::Printf("Populate listbox with players latency.");
            return true;
        } else {
            sPlayerLatency = static_cast<short>(Sniper2_FrontEnd_Lobby::GetTeamPlayerLatencyByIndex(3, uIndex));
            if (sPlayerLatency > 0) {
                Asura_CommandConsole::Printf(L"%d ms", sPlayerLatency);
                return true;
            }
            Asura_CommandConsole::PrintRaw(L"");
            if (!sPlayerLatency) {
                return true;
            }
        }
    return false;
} // pdbx: the closing brace's line entry is line 2368





// match: 0x01665720
// Sniper2_FrontEnd_Lobby::Lobby_Team4IsPlayerHost
bool Sniper2_FrontEnd_Lobby::Lobby_Team4IsPlayerHost(unsigned int uIndex, bool bInterrogate, bool bHelp)
{
    const Asura_Lobby *pxLobby;
    if (bHelp || bInterrogate) {
            Asura_CommandConsole::Printf("Return if player is host.");
            return true;
        } else {
            pxLobby = Asura_Lobby_System::GetLobby();
            if (pxLobby != NULL) {
                if (uIndex < pxLobby->GetNumPlayersForTeam(3)) {
                    Asura_CommandConsole::PrintRaw(Sniper2_FrontEnd_Lobby::GetTeamsIsPlayerHostByIndex(3, uIndex) ? L"1" : L"0");
                    return true;
                }
            }
        }
    return false;
} // pdbx: the closing brace's line entry is line 2388

// match: 0x01665800
// Sniper2_FrontEnd_Lobby::Lobby_Team4IsPlayerReady
bool Sniper2_FrontEnd_Lobby::Lobby_Team4IsPlayerReady(unsigned int uIndex, bool bInterrogate, bool bHelp)
{
    const Asura_Lobby *pxLobby;
    if (bHelp || bInterrogate) {
            Asura_CommandConsole::Printf("Return if player is ready.");
            return true;
        } else {
            pxLobby = Asura_Lobby_System::GetLobby();
            if (pxLobby != NULL) {
                if (uIndex < pxLobby->GetNumPlayersForTeam(3)) {
                    Asura_CommandConsole::PrintRaw(Sniper2_FrontEnd_Lobby::GetTeamIsPlayerReadyByIndex(3, uIndex) ? L"1" : L"0");
                    return true;
                }
            }
        }
    return false;
} // pdbx: the closing brace's line entry is line 2408

// match: 0x016658E0
// Sniper2_FrontEnd_Lobby::CanSelectRole
bool Sniper2_FrontEnd_Lobby::CanSelectRole()
{
    unsigned int uMapHeaderHash;
    const Sniper2_Asset_MetaData_Level *pxMapHeader;
    uMapHeaderHash = Sniper2_FrontEnd_Lobby::s_xLobbySettings.m_uMapHash;
    pxMapHeader = Sniper2_Asset_MetaData<Sniper2_Asset_MetaData_Level>::GetEntryByBPHash(uMapHeaderHash);
    if (pxMapHeader != NULL) {
        return pxMapHeader->GetGameModes() == 3u;
    }
    return false;
} // pdbx: the closing brace's line entry is line 2421
// match: 0x01665960
// Sniper2_FrontEnd_Lobby::Lobby_CanSelectRole
bool Sniper2_FrontEnd_Lobby::Lobby_CanSelectRole(bool bHelp)
{
    if (bHelp) {
        Asura_CommandConsole::Printf("Return if player can select role.");
    } else {
        Asura_CommandConsole::PrintRaw(Sniper2_FrontEnd_Lobby::CanSelectRole() ? L"1" : L"0");
    }
    return true;
} // pdbx: the closing brace's line entry is line 2435



// match: 0x01665A00
// Sniper2_FrontEnd_Lobby::Lobby_InvalidRoleSelection
bool Sniper2_FrontEnd_Lobby::Lobby_InvalidRoleSelection(bool bHelp)
{
    if (bHelp) {
        Asura_CommandConsole::Printf("Return if both players have selected the same role, which is invalid");
    } else {
        Asura_CommandConsole::PrintRaw(Sniper2_FrontEnd_Lobby::ValidateRoleSelection() ? L"0" : L"1");
    }
    return true;
} // pdbx: the closing brace's line entry is line 2449



// match: 0x01665AA0
// Sniper2_FrontEnd_Lobby::Lobby_GetPlayerName
bool Sniper2_FrontEnd_Lobby::Lobby_GetPlayerName(unsigned int uIndex, bool bInterrogate, bool bHelp)
{
    const Asura_Lobby *pxLobby;
    if (bHelp || bInterrogate) {
        Asura_CommandConsole::Printf("Project version of GetPlayerName, updating always");
        return false;
    } else {
        pxLobby = Asura_Lobby_System::GetLobby();
        if (pxLobby != NULL && uIndex < pxLobby->GetNumPlayers()) {
            Asura_CommandConsole::PrintRaw(pxLobby->GetPlayerNameByIndex(uIndex));
        } else {
            Asura_CommandConsole::PrintRaw(L"");
        }
        return true;
    }
} // pdbx: the closing brace's line entry is line 2471




// match: 0x01665B60
// Sniper2_FrontEnd_Lobby::CreateLobbyForAutomatch
void Sniper2_FrontEnd_Lobby::CreateLobbyForAutomatch()
{
    Sniper2_FrontEnd_Lobby::CreateLobby();
} // pdbx: the closing brace's line entry is line 2480



// match: 0x01665BB0
// Sniper2_FrontEnd_Lobby::SetSearchFilters
void Sniper2_FrontEnd_Lobby::SetSearchFilters(unsigned int uSkillThreshold, Asura_Lobby_SearchCriterion *axFilters, unsigned int &uNumFilters)
{
    unsigned int uNumSearchCriteria;
    Sniper2_Lobby_SearchSpace_Union xSearchSpace;
    unsigned int u;
    uNumSearchCriteria = 0u;
    xSearchSpace.m_iSearchSpace = 0;
    xSearchSpace.m_usGameVer = Asura_NetTransport_System::Project_GetVersionID();
    xSearchSpace.m_bRanked = Asura_Lobby_System::IsUsingRankedLobbies() ? 1 : 0;
    xSearchSpace.m_bQuickmatch = Asura_Matchmaking_System::IsActive() || Sniper2_Settings::GetIsDevelopment();
    Sniper2_FrontEnd_Lobby::s_aiLobbySearchFilters[0] = xSearchSpace.m_iSearchSpace;
    u = 0u;
    for (; u < 5u; u = u + 1) {
        if (Sniper2_FrontEnd_Lobby::s_aiLobbySearchFilters[u] != -1) {
            axFilters[uNumSearchCriteria].Set(u, ASURA_LOBBY_SEARCH_OPERATOR_EQ, Sniper2_FrontEnd_Lobby::s_aiLobbySearchFilters[u]);
            uNumSearchCriteria = uNumSearchCriteria + 1;
        }
    }
    uNumFilters = uNumSearchCriteria;
} // pdbx: the closing brace's line entry is line 2515













// match: 0x01665DE0
// Sniper2_FrontEnd_Lobby::IsRequested
bool Sniper2_FrontEnd_Lobby::IsRequested()
{
    return Asura_NetLinkManager::IsInvitationPending() || Asura_Lobby_System::IsInvitationPending();
} // pdbx: the closing brace's line entry is line 2520
// match: 0x01665EA0
// Sniper2_FrontEnd_Lobby::InitialiseGameSettings
void Sniper2_FrontEnd_Lobby::InitialiseGameSettings()
{
    const Asura_Lobby *pxLobby = Asura_Lobby_System::GetLobby();
    ASURA_ASSERT(pxLobby, "need a valid lobby pointer!");
    bool bServer;
    if (pxLobby != NULL) {
        Sniper2_Settings::SetMaxNetPlayers(pxLobby->GetMaxPlayers());
        Sniper2_FrontEnd_Lobby::SetupGameFromLobbyAttributes(pxLobby->GetAttributes());
        bServer = Asura_Lobby_System::IsHost();
        Sniper2_Settings::SetIsServer(bServer);
        Sniper2_Settings::SetExternalNetworkActive(true);
        if (!bServer) {
            if (Asura_Lobby_System::GetGameAddress()) {
                Sniper2_Settings::SetAddressToConnectTo(Asura_Lobby_System::GetGameAddress());
            }
        }
        if (Sniper2_Settings::IsTeamGameType(4)) {
            switch (Sniper2_Settings::GetRequestedMultiplayerTeam()) {
            case Sniper2_Settings::SNIPER2_TEAM_ONE:
                Asura_Chat_System::ConnectLocalPlayerToChannel(ASURA_CHAT_ALL, 1);
                break;
            case Sniper2_Settings::SNIPER2_TEAM_TWO:
                Asura_Chat_System::ConnectLocalPlayerToChannel(ASURA_CHAT_ALL, 2);
                break;
            case Sniper2_Settings::SNIPER2_TEAM_THREE:
                Asura_Chat_System::ConnectLocalPlayerToChannel(ASURA_CHAT_ALL, 3);
                break;
            case Sniper2_Settings::SNIPER2_TEAM_FOUR:
                Asura_Chat_System::ConnectLocalPlayerToChannel(ASURA_CHAT_ALL, 4);
                break;
            default:
                break;
            }
        }





        Asura_Chat_System::ConnectLocalPlayerToChannel(ASURA_CHAT_ALL, 6);
        Asura_Chat_System::SetLocalPlayersActiveChannel(ASURA_CHAT_ALL, 6);
    }
}









// match: 0x01666150
// Sniper2_FrontEnd_Lobby::CopyGameSettingsToAttributes
void Sniper2_FrontEnd_Lobby::CopyGameSettingsToAttributes(Asura_Lobby_Attributes &xAttributes)
{
    Sniper2_Lobby_SearchSpace_Union xSearchSpace;
    xAttributes.SetIntAttribute(1u, Sniper2_FrontEnd_Lobby::s_xLobbySettings.m_ucGametype);
    xAttributes.SetIntAttribute(2u, Asura_Lobby_System::GetPlayerSkillForMatchmaking());
    xAttributes.SetIntAttribute(3u, Sniper2_FrontEnd_Lobby::s_xLobbySettings.m_uMaxPlayers);
    xAttributes.SetIntAttribute(4u, Sniper2_FrontEnd_Lobby::s_xLobbySettings.m_uMapHash);


    xSearchSpace.m_iSearchSpace = 0;
    xSearchSpace.m_usGameVer = Asura_NetTransport_System::Project_GetVersionID();
    xSearchSpace.m_bRanked = Asura_Lobby_System::IsUsingRankedLobbies() ? 1 : 0;
    xSearchSpace.m_bQuickmatch = Sniper2_FrontEnd_Lobby::s_xLobbySettings.m_ucQuickmatch ? 1 : 0;
    xAttributes.SetIntAttribute(0u, xSearchSpace.m_iSearchSpace);


    xAttributes.SetBinaryData(&Sniper2_FrontEnd_Lobby::s_xLobbySettings.m_xBinaryData);
}
// match: 0x01666340
// Sniper2_FrontEnd_Lobby::SetupGameFromLobbyAttributes
bool Sniper2_FrontEnd_Lobby::SetupGameFromLobbyAttributes(const Asura_Lobby_Attributes &xAttributes)
{
    Sniper2_Lobby_SearchSpace_Union xSearchSpace;
    const Sniper2_Lobby_BinaryData *pxBinData;
    int iTeam;
    const Asura_Lobby *pxLobby;
    const Asura_Lobby_Player *pxLobbyPlayer;
    Sniper2_FrontEnd_Lobby::s_xLobbySettings.m_ucGametype = static_cast<unsigned char>(xAttributes.GetIntAttribute(1u));
    Sniper2_FrontEnd_Lobby::s_xLobbySettings.m_uMaxPlayers = xAttributes.GetIntAttribute(3u);
    Sniper2_FrontEnd_Lobby::s_xLobbySettings.m_uMapHash = xAttributes.GetIntAttribute(4u);
    xSearchSpace.m_iSearchSpace = xAttributes.GetIntAttribute(0u);
    Sniper2_FrontEnd_Lobby::s_xLobbySettings.m_ucQuickmatch = static_cast<unsigned char>(xSearchSpace.m_bQuickmatch);
    pxBinData = static_cast<const Sniper2_Lobby_BinaryData *>(xAttributes.GetBinaryData());
    Sniper2_FrontEnd_Lobby::s_xLobbySettings.m_xBinaryData = *pxBinData;
    Sniper2_Settings::SetGameType(static_cast<GameType>(Sniper2_FrontEnd_Lobby::s_xLobbySettings.m_ucGametype));
    Sniper2_Settings::SetDifficultyBP(Sniper2_FrontEnd_Lobby::s_xLobbySettings.m_xBinaryData.m_uDifficultyHash);
    Sniper2_Multiplayer_GameRules::SetTimeLimitSecs(Sniper2_FrontEnd_Lobby::s_xLobbySettings.m_xBinaryData.m_uTimeLimitSecs);
    Sniper2_Multiplayer_GameRules::SetScoreLimit(Sniper2_FrontEnd_Lobby::s_xLobbySettings.m_xBinaryData.m_uScoreLimit);
    Sniper2_Multiplayer_GameRules::SetRespawnTimeSecs(Sniper2_FrontEnd_Lobby::s_xLobbySettings.m_xBinaryData.m_uRespawnTimeSecs);
    Sniper2_Settings::SetWindStrength(Sniper2_FrontEnd_Lobby::s_xLobbySettings.m_xBinaryData.m_uWindStrength);
    Sniper2_Settings::SetWindEnabled(Sniper2_Settings::GetWindStrength() != 0);
    Sniper2_Settings::SetBulletDropEnabled(Sniper2_FrontEnd_Lobby::s_xLobbySettings.m_xBinaryData.m_bBulletDrop);
    Sniper2_Settings::SetFriendlyFire(Sniper2_FrontEnd_Lobby::s_xLobbySettings.m_xBinaryData.m_bFriendlyFire);

    iTeam = 4;
    if (Sniper2_Settings::IsTeamGameType(4)) {

        pxLobby = Asura_Lobby_System::GetLobby();
        pxLobbyPlayer = (pxLobby != NULL) ? pxLobby->FindLocalPlayer() : NULL;
        if (pxLobbyPlayer != NULL) {
            iTeam = pxLobbyPlayer->GetTeamIndex();
        }

        Sniper2_FrontEnd_Lobby::SetupTeamNames();
    }

    Sniper2_Settings::SetRequestedMultiplayerTeam(static_cast<Sniper2_Settings::Team>(iTeam));


    Asura_String xLevelName;

    if (Sniper2_Asset_MetaData_Level::GetEnvironmentFilename(Sniper2_FrontEnd_Lobby::s_xLobbySettings.m_uMapHash, Sniper2_FrontEnd_Lobby::s_xLobbySettings.m_ucGametype, xLevelName, NULL)) {

        if (!xLevelName.IsBlank()) {

            Sniper2_Settings::SetLevelName(xLevelName.GetString());
            return true;
        }
    }



    if (Sniper2_Settings::GetIsDevelopment()) {

        xLevelName.MakeNull();
        Sniper2_DevelopmentFrontEnd::FindLevelName(Sniper2_FrontEnd_Lobby::s_xLobbySettings.m_uMapHash, xLevelName);
        Sniper2_Settings::SetLevelName(xLevelName.GetString());
        return true;
    }


    return false;
}



// match: 0x01666790
// Sniper2_FrontEnd_Lobby::UpdateMatchStartCountdown
void Sniper2_FrontEnd_Lobby::UpdateMatchStartCountdown()
{
    bool bPlayersReady;
    float fCountdownTime;
    if (Asura_Lobby_System::IsHost()) {
        if (Sniper2_FrontEnd_Lobby::CanStartGame()) {
            bPlayersReady = Sniper2_FrontEnd_Lobby::AllPlayersReady();
            if (bPlayersReady) {

                if (Sniper2_FrontEnd_Lobby::m_fMatchStartTime == 0.0f) {

                    Sniper2_FrontEnd_Lobby::m_fMatchStartTime = Asura_Timers::GetServerAbsoluteTime() + Sniper2_FrontEnd_Lobby::GetMatchStartCountdownTime();
                    Sniper2_FrontEnd_Lobby::s_xLobbySettings.m_xBinaryData.m_fMatchStartTime = Sniper2_FrontEnd_Lobby::m_fMatchStartTime;
                }

            } else {

                Sniper2_FrontEnd_Lobby::m_fMatchStartTime = 0.0f;
                Sniper2_FrontEnd_Lobby::s_xLobbySettings.m_xBinaryData.m_fMatchStartTime = Sniper2_FrontEnd_Lobby::m_fMatchStartTime;
            }

            fCountdownTime = Sniper2_FrontEnd_Lobby::m_fMatchStartTime - Asura_Timers::GetServerAbsoluteTime();
            if (Sniper2_FrontEnd_Lobby::m_fMatchStartTime != 0.0f && 0.0f >= fCountdownTime) {

                if (!Asura_Lobby_System::IsStartingGame()) {

                    Sniper2_FrontEnd_Lobby::RequestStartGame();
                }
            }

        } else {


            Sniper2_FrontEnd_Lobby::m_fMatchStartTime = 0.0f;
            Sniper2_FrontEnd_Lobby::s_xLobbySettings.m_xBinaryData.m_fMatchStartTime = Sniper2_FrontEnd_Lobby::m_fMatchStartTime;
        }


        Sniper2_FrontEnd_Lobby::RequestLobbyAttributesUpdate();
    }
}

// match: 0x01666950
// Sniper2_FrontEnd_Lobby::GetMatchStartCountdownTime
float Sniper2_FrontEnd_Lobby::GetMatchStartCountdownTime()
{
    return fSNIPER2_READYUP_MATCH_START_COUNTDOWN_TIME;
} // pdbx: the closing brace's line entry is line 2712
// match: 0x01666990
// Sniper2_FrontEnd_Lobby::GetTeamPlayerNameByIndex
const wchar_t *Sniper2_FrontEnd_Lobby::GetTeamPlayerNameByIndex(unsigned char ucTeam, unsigned int uIndexInTeam)
{
    const Asura_Lobby *pxLobby;
    pxLobby = Asura_Lobby_System::GetLobby();
    if (pxLobby != NULL) {
        if (uIndexInTeam < pxLobby->GetNumPlayersForTeam(ucTeam)) {
            return pxLobby->GetTeamPlayerByIndex(ucTeam, uIndexInTeam).GetName();
        }
    }
    return NULL;
} // pdbx: the closing brace's line entry is line 2726
// match: 0x01666A20
// Sniper2_FrontEnd_Lobby::GetTeamPlayerLatencyByIndex
short Sniper2_FrontEnd_Lobby::GetTeamPlayerLatencyByIndex(unsigned char ucTeam, unsigned int uIndexInTeam)
{
    // pdbx: partial lift (1 of 20 instructions unrecognised)
    const Asura_Lobby *pxLobby;
    pxLobby = Asura_Lobby_System::GetLobby();
    if (pxLobby != NULL) {
        if (uIndexInTeam < pxLobby->GetNumPlayersForTeam(ucTeam)) {
            return pxLobby->GetTeamPlayerByIndex(ucTeam, uIndexInTeam).GetLatency();
        }
    }
    return -1;
} // pdbx: the closing brace's line entry is line 2740
// match: 0x01666AB0
// Sniper2_FrontEnd_Lobby::GetTeamsIsPlayerHostByIndex
bool Sniper2_FrontEnd_Lobby::GetTeamsIsPlayerHostByIndex(unsigned char ucTeam, unsigned int uIndexInTeam)
{
    const Asura_Lobby *pxLobby;
    pxLobby = Asura_Lobby_System::GetLobby();
    if (pxLobby != NULL) {
        if (uIndexInTeam < pxLobby->GetNumPlayersForTeam(ucTeam)) {
            return pxLobby->GetTeamPlayerByIndex(ucTeam, uIndexInTeam).GetID() == pxLobby->GetHostID();
        }
    }
    return false;
} // pdbx: the closing brace's line entry is line 2754

// match: 0x01666B60
// Sniper2_FrontEnd_Lobby::GetTeamIsPlayerReadyByIndex
bool Sniper2_FrontEnd_Lobby::GetTeamIsPlayerReadyByIndex(unsigned char ucTeam, unsigned int uIndexInTeam)
{
    const Asura_Lobby *pxLobby;
    pxLobby = Asura_Lobby_System::GetLobby();
    if (pxLobby != NULL) {
        if (uIndexInTeam < pxLobby->GetNumPlayersForTeam(ucTeam)) {
            return pxLobby->GetTeamPlayerByIndex(ucTeam, uIndexInTeam).GetReadyStatus();
        }
    }
    return false;
} // pdbx: the closing brace's line entry is line 2768

// match: 0x01666BF0
// Sniper2_FrontEnd_Lobby::GetLobbyPlayerlistMenuID
unsigned int Sniper2_FrontEnd_Lobby::GetLobbyPlayerlistMenuID()
{
    unsigned int uTeamMenu;
    uTeamMenu = Sniper2_Settings::GetNumOfTeams() - 1;
    if (uTeamMenu < 4u) {
        return s_auSNIPER2_LOBBY_PLAYERLIST_TEAM_MENUS[uTeamMenu];
    }
    return 0u;
} // pdbx: the closing brace's line entry is line 2779
// match: 0x01666C60
// Sniper2_FrontEnd_Lobby::SetupTeamNames
void Sniper2_FrontEnd_Lobby::SetupTeamNames()
{
    unsigned char ucActualNumTeams = static_cast<unsigned char>(Asura_Lobby_System::GetNumTeams());
    if (ucActualNumTeams > 1) {
        for (unsigned char ucTeam = 0; ucTeam < ucActualNumTeams; ++ucTeam) {
            switch (ucTeam) {
            case 0:
                Asura_Lobby_System::SetTeamName(ucTeam, Asura_HashedLocalisedText::GetString(0x33155F, 0x5D66616B));
                break;
            case 1:
                Asura_Lobby_System::SetTeamName(ucTeam, Asura_HashedLocalisedText::GetString(0x33155F, 0x5D66616C));
                break;
            case 2:
                Asura_Lobby_System::SetTeamName(ucTeam, Asura_HashedLocalisedText::GetString(0x33155F, 0x5D66616D));
                break;
            case 3:
                Asura_Lobby_System::SetTeamName(ucTeam, Asura_HashedLocalisedText::GetString(0x33155F, 0x5D66616E));
                break;
            default:
                break;
            }
        }
    }
} // pdbx: the closing brace's line entry is line 2814









// match: 0x01666DD0
// Sniper2_FrontEnd_Lobby::PopulateMapDisplayName
bool Sniper2_FrontEnd_Lobby::PopulateMapDisplayName(unsigned int uElementIndex, bool bInterrogate, bool bHelp)
{
    unsigned int uMapHeaderIndex;
    unsigned int uMissionHash;
    const Sniper2_Asset_MetaData_Level *pxMapHeader;
    if (bHelp || bInterrogate) {
            Asura_CommandConsole::PrintRaw(L"Populates a list box with the localised name of a map");
            return true;
        } else {
            if (Sniper2_FrontEnd_Lobby::s_bInBrowseFilterMenu && uElementIndex == 0u) {
                Asura_CommandConsole::PrintRaw(L"");
                return true;
            }
            uMapHeaderIndex = Sniper2_FrontEnd_Lobby::s_bInBrowseFilterMenu ? (uElementIndex - 1) : uElementIndex;
            if (uMapHeaderIndex < Sniper2_Asset_MetaData_Level::GetNumberOfCoopMissions(-1)) {
                uMissionHash = Sniper2_Asset_MetaData_Level::GetCoopMissionByIndex(uMapHeaderIndex, -1);
                pxMapHeader = Sniper2_Asset_MetaData<Sniper2_Asset_MetaData_Level>::GetEntryByBPHash(uMissionHash);
                if (pxMapHeader != NULL) {
                    Asura_CommandConsole::Printf(L"%s", pxMapHeader->GetLocalisedName());
                } else {





                    Asura_CommandConsole::Printf(L"%s", L"NAME MISSING");
                }


                return true;
            }
        }

    return false;
} // pdbx: the closing brace's line entry is line 2857






// match: 0x01666F30
// Sniper2_FrontEnd_Lobby::PopulateMapPreviewImage
bool Sniper2_FrontEnd_Lobby::PopulateMapPreviewImage(unsigned int uElementIndex, bool bInterrogate, bool bHelp)
{
    if (bHelp || bInterrogate) {
        Asura_CommandConsole::PrintRaw(L"Populates a list box with the preview image of a map");
        return true;
    } else {
        if (Sniper2_FrontEnd_Lobby::s_bInBrowseFilterMenu && uElementIndex == 0u) {
            Asura_GUIMenu_ImageDesc xImageDesc(-1);
            Asura_GUIMenu_Widget_ListBoxEntry::AddImageElementCallback(xImageDesc);
            return true;
        }
        unsigned int uMapHeaderIndex = Sniper2_FrontEnd_Lobby::s_bInBrowseFilterMenu ? (uElementIndex - 1) : uElementIndex;
        if (uMapHeaderIndex < Sniper2_Asset_MetaData_Level::GetNumberOfCoopMissions(-1)) {
            int iMapDisplayTexture = -1;
            unsigned int uMissionHash = Sniper2_Asset_MetaData_Level::GetCoopMissionByIndex(uMapHeaderIndex, -1);
            const Sniper2_Asset_MetaData_Level *pxMapHeader = Sniper2_Asset_MetaData<Sniper2_Asset_MetaData_Level>::GetEntryByBPHash(uMissionHash);
                if (pxMapHeader != NULL) {
                    iMapDisplayTexture = pxMapHeader->GetPreviewTexture();











                    ASURA_ASSERTF(iMapDisplayTexture > ASURA_TEXTURE_NONE, "Map Header for %S is missing preview image", pxMapHeader->GetLocalisedName());
                }
                if (iMapDisplayTexture <= -1) {
                    iMapDisplayTexture = Asura_Texture_Management::GetTextureIndex("\\MapHeader\\MH_Placeholder.tga");



                    ASURA_ASSERT(iMapDisplayTexture > ASURA_TEXTURE_NONE, "Placeholder Map Header preview image is missing");
                }
                if (iMapDisplayTexture > -1) {
                    Asura_GUIMenu_ImageDesc xImageDesc(iMapDisplayTexture);
                    Asura_GUIMenu_Widget_ListBoxEntry::AddImageElementCallback(xImageDesc);
                } else {




                    ASURA_ASSERT(false, "Map header preview image could not be found");
                }
                return true;
            }
        }
    return false;
} // pdbx: the closing brace's line entry is line 2913

// match: 0x01667260
// Sniper2_FrontEnd_Lobby::Filter_Init
bool Sniper2_FrontEnd_Lobby::Filter_Init(bool bHelp)
{
    if (bHelp) {
        Asura_CommandConsole::PrintRaw(L"Called on entry to game create filter menu");
        return true;
    } else {
        Sniper2_FrontEnd_Lobby::Filter_Init();
    }
    return true;
}




// match: 0x016672D0
// Sniper2_FrontEnd_Lobby::Filter_Update
bool Sniper2_FrontEnd_Lobby::Filter_Update(bool bHelp)
{
    if (bHelp) {
        Asura_CommandConsole::PrintRaw(L"Called on update of game create filter menu");
        return true;
    } else {


        Sniper2_FrontEnd_Lobby::Filter_Update();
    }

    return true;
}

// match: 0x01667340
// Sniper2_FrontEnd_Lobby::Filter_DeInit
bool Sniper2_FrontEnd_Lobby::Filter_DeInit(bool bHelp)
{
    if (bHelp) {
        Asura_CommandConsole::PrintRaw(L"Called on closing of game create filter menu");
        return true;
    } else {


        Sniper2_FrontEnd_Lobby::Filter_DeInit();
    }

    return true;
}

// match: 0x016673B0
// Sniper2_FrontEnd_Lobby::Filter_AddMapToRotation
bool Sniper2_FrontEnd_Lobby::Filter_AddMapToRotation(bool bHelp)
{
    if (bHelp) {
        Asura_CommandConsole::PrintRaw(L"Add selected map and parameters to map rotation");
    } else {





        Sniper2_MapRotation::AddMapToRotation(Sniper2_FrontEnd_Lobby::s_xLobbySettings.m_uMapHash, static_cast<unsigned char>(Sniper2_Settings::GetGameType()), Sniper2_FrontEnd_Lobby::s_xLobbySettings.m_xBinaryData.m_uTimeLimitSecs, Sniper2_FrontEnd_Lobby::s_xLobbySettings.m_xBinaryData.m_uScoreLimit, 2);
    }

    return true;
}

// match: 0x01667440
// Sniper2_FrontEnd_Lobby::Filter_RemoveMapFromRotation
bool Sniper2_FrontEnd_Lobby::Filter_RemoveMapFromRotation(unsigned int uElementIndex, bool bInterrogate, bool bHelp)
{
    if (bHelp || bInterrogate) {
            Asura_CommandConsole::PrintRaw(L"Remove selected map and parameters from map rotation");
        } else {
            if (uElementIndex < Sniper2_MapRotation::GetNumMapsInRotation()) {

                Sniper2_MapRotation::RemoveMapRotationSlot(uElementIndex);
            }
        }

    return true;
} // pdbx: the closing brace's line entry is line 2996


// match: 0x016674D0
// Sniper2_FrontEnd_Lobby::Filter_ClearMapRotation
bool Sniper2_FrontEnd_Lobby::Filter_ClearMapRotation(bool bHelp)
{
    if (bHelp) {
        Asura_CommandConsole::PrintRaw(L"Clear map rotation");
    } else {
        Sniper2_MapRotation::ResetMapRotations();
    }

    return true;
}


// match: 0x01667540
// Sniper2_FrontEnd_Lobby::Filter_IsEditingScoreLimitText
bool Sniper2_FrontEnd_Lobby::Filter_IsEditingScoreLimitText(bool bHelp)
{
    Asura_GUIMenu_Widget_TextBox *pxTextBox;
    if (bHelp) {
        Asura_CommandConsole::PrintRaw(L"Returns true if the score limit text widget is in edit mode.");
    } else {

        pxTextBox = static_cast<Asura_GUIMenu_Widget_TextBox *>(Asura_GUIMenu_System::FindWidgetObjectByID(0x8CD9811F));
        if (pxTextBox != NULL) {

            Asura_CommandConsole::PrintRaw(pxTextBox->GetCurrentState() == ASURA_GUIMENU_WIDGET_STATE_EDITING ? L"1" : L"0");

        } else {

            Asura_CommandConsole::PrintRaw(L"0");
        }
    }

    return true;
}

// match: 0x01667610
// Sniper2_FrontEnd_Lobby::Filter_ConsumeScoreLimitText
bool Sniper2_FrontEnd_Lobby::Filter_ConsumeScoreLimitText(bool bHelp)
{
    int iScoreLimit;
    if (bHelp) {
        Asura_CommandConsole::PrintRaw(L"Coverts the score limit text into numerical score value. Also range checks.");
    } else {
        iScoreLimit = 0;
        Asura_StringUtil::GetIntValue(Sniper2_FrontEnd_Lobby::m_awcScoreLimit, &iScoreLimit, false);

        iScoreLimit = Asura_Maths::Max<int>(0, iScoreLimit);
        iScoreLimit = Asura_Maths::Min<int>(iScoreLimit, 0xF4240);

        Sniper2_FrontEnd_Lobby::s_xLobbySettings.m_xBinaryData.m_uScoreLimit = iScoreLimit;
        Asura_PrintfToBfr(Sniper2_FrontEnd_Lobby::m_awcScoreLimit, L"%d", 10u, true, Sniper2_FrontEnd_Lobby::s_xLobbySettings.m_xBinaryData.m_uScoreLimit);
    }

    return true;
}

// match: 0x01667750
// Sniper2_FrontEnd_Lobby::Filter_PopulateScoreLimitText
bool Sniper2_FrontEnd_Lobby::Filter_PopulateScoreLimitText(unsigned int uIndex, bool bInterrogate, bool bHelp)
{
    if (bHelp || bInterrogate) {
            Asura_CommandConsole::PrintRaw(L"Returns the score limit in a format a listbox can render.");
            return true;
        } else {
            if (uIndex == 0u) {

                Asura_CommandConsole::PrintRaw(Sniper2_FrontEnd_Lobby::m_awcScoreLimit);
                return true;
            }
        }

    return false;
} // pdbx: the closing brace's line entry is line 3073


// match: 0x016677E0
// Sniper2_FrontEnd_Lobby::Filter_PopulateMapFilterName
bool Sniper2_FrontEnd_Lobby::Filter_PopulateMapFilterName(unsigned int uIndex, bool bInterrogate, bool bHelp)
{
    int iSelectedGameType;
    unsigned int uNumberOfMissions;
    unsigned int uMissionHash;
    unsigned int uMapIndex;
    const Sniper2_Asset_MetaData_Level *pxMapHeader;
    if (bHelp) {
        Asura_CommandConsole::PrintRaw(L"Prints the name of the currently selected map filter index");
    } else {
        iSelectedGameType = Sniper2_FrontEnd_Lobby::s_iGameTypeIndexForFilter - 1;
        uNumberOfMissions = Sniper2_Asset_MetaData_Level::GetNumberOfCoopMissions(iSelectedGameType);
        uMissionHash = 0u;
        if (uIndex > 0u) {
            uMapIndex = uIndex - 1;
            uMissionHash = Sniper2_Asset_MetaData_Level::GetCoopMissionByIndex(uMapIndex, iSelectedGameType);
        } else {
            Asura_CommandConsole::PrintRaw(L"ANY");
            return true;
        }
        if (uIndex < uNumberOfMissions + 1) {

            pxMapHeader = Sniper2_Asset_MetaData<Sniper2_Asset_MetaData_Level>::GetEntryByBPHash(uMissionHash);
            if (pxMapHeader != NULL) {

                Asura_CommandConsole::Printf(L"%s", pxMapHeader->GetLocalisedName());

            } else {





                Asura_CommandConsole::Printf(L"%s", L"NAME MISSING");
            }


            return true;
        }
    }

    return false;
}


// match: 0x01667910
// Sniper2_FrontEnd_Lobby::Filter_PopulateGameTypeFilterName
bool Sniper2_FrontEnd_Lobby::Filter_PopulateGameTypeFilterName(unsigned int uIndex, bool bInterrogate, bool bHelp)
{
    GameType eGameType;
    if (bHelp) {
        Asura_CommandConsole::PrintRaw(L"Prints the name of the currently selected game type filter index");
    } else {

        if (uIndex == 0u) {

            Asura_CommandConsole::PrintRaw(L"ANY");
            return true;
        } else {

            if (uIndex <= 4u) {

                eGameType = static_cast<GameType>(uIndex - 1);
                Asura_CommandConsole::Printf(L"%s", Sniper2_Multiplayer_GameRules::GetGametypeName(static_cast<GameType>(eGameType)));
                return true;

            } else {





                Asura_CommandConsole::Printf(L"%s", L"NAME MISSING");
            }
        }
    }

    return false;
}

// match: 0x016679E0
// Sniper2_FrontEnd_Lobby::Browse_GetListGame
const Asura_Lobby_ListEntry *Sniper2_FrontEnd_Lobby::Browse_GetListGame(unsigned int uGameIndex)
{
    const Asura_Lobby_ListEntry *pxGame;
    pxGame = NULL;

    if (!Asura_Lobby_System::GetState()) {
        if (Asura_Lobby_System::GetSearchState() == ASURA_LOBBY_SEARCHSTATE_SEARCH_COMPLETE || Asura_Lobby_System::GetSearchState() == ASURA_LOBBY_SEARCHSTATE_GETTING_PINGS) {
            if (uGameIndex < Asura_Lobby_System::GetNumSearchResults()) {
                pxGame = &Asura_Lobby_System::GetSearchResultByIndex(uGameIndex, false);
            }
        }
    }
    return pxGame;
} // pdbx: the closing brace's line entry is line 3170
// match: 0x01667A80
bool Sniper2_FrontEnd_Lobby::Browse_ListPing(unsigned int uGameIndex, unsigned int uIcon)
{
    if (Asura_PC_Steamworks::IsSteamworksEnabled()) {
        Asura_CommandConsole::PrintRaw(L"0");
        return true;
    }
    bool bResult = false;
    const unsigned int uNUM_ICONS = 5u;
    const unsigned int uICON_TIME = 50u;
    const Asura_Lobby_ListEntry *pxGame = Sniper2_FrontEnd_Lobby::Browse_GetListGame(uGameIndex);







    ASURA_ASSERT(s_puGotPingTime, "not initialised");
    if (pxGame != NULL && Sniper2_FrontEnd_Lobby::s_puGotPingTime != NULL) {
        short sPing = pxGame->m_bIsBlacklisted ? static_cast<short>(-2) : static_cast<short>(pxGame->GetPing());
        if (Sniper2_FrontEnd_Lobby::s_puGotPingTime[uGameIndex] == 0u) {
            if (sPing != -1 && (0 - Asura_Timers::GetMSecsSinceStart() / uICON_TIME) % uNUM_ICONS == 1) {
                Sniper2_FrontEnd_Lobby::s_puGotPingTime[uGameIndex] = Asura_Timers::GetMSecsSinceStart();
            } else if ((0 - Asura_Timers::GetMSecsSinceStart() / uICON_TIME + uIcon) % uNUM_ICONS == 1) {
                bResult = true;
            }
        } else if (!pxGame->m_bIsBlacklisted && sPing != -2 && sPing >= 0) {
            if ((sPing > Sniper2_FrontEnd_Lobby::s_asPingThresholds[3] && uIcon <= 0u) ||
                (sPing < Sniper2_FrontEnd_Lobby::s_asPingThresholds[3] && uIcon <= 1u) ||
                (sPing < Sniper2_FrontEnd_Lobby::s_asPingThresholds[2] && uIcon <= 2u) ||
                (sPing < Sniper2_FrontEnd_Lobby::s_asPingThresholds[1] && uIcon <= 3u) ||
                (sPing < Sniper2_FrontEnd_Lobby::s_asPingThresholds[0] && uIcon <= 4u)) {
                if (Asura_Timers::GetMSecsSinceStart() > uIcon * uICON_TIME + Sniper2_FrontEnd_Lobby::s_puGotPingTime[uGameIndex]) {
                    bResult = true;
                }
            }
        }
        Asura_CommandConsole::PrintRaw(bResult ? L"1" : L"0");
        return true;
    }
    return false;
} // pdbx: the closing brace's line entry is line 3233



















// match: 0x01667D90
// Sniper2_FrontEnd_Lobby::Browse_CanRefresh
bool Sniper2_FrontEnd_Lobby::Browse_CanRefresh()
{
    if (Asura_Lobby_System::IsInitialised()) {
        if (Asura_Lobby_System::GetSearchState() != ASURA_LOBBY_SEARCHSTATE_SEARCHING) {
            if (Asura_Lobby_System::GetSearchState() != ASURA_LOBBY_SEARCHSTATE_GETTING_PINGS) {
                return true;
            }
        }
    }
    return false;
} // pdbx: the closing brace's line entry is line 3248



// match: 0x01667E00
// Sniper2_FrontEnd_Lobby::Browse_CanRefresh
bool Sniper2_FrontEnd_Lobby::Browse_CanRefresh(bool bHelp)
{
    if (!bHelp) {
        Asura_CommandConsole::PrintRaw(Sniper2_FrontEnd_Lobby::Browse_CanRefresh() ? L"1" : L"0");
    }
    return true;
} // pdbx: the closing brace's line entry is line 3259

// match: 0x01667E90
// Sniper2_FrontEnd_Lobby::Browse_Init
bool Sniper2_FrontEnd_Lobby::Browse_Init(bool bHelp)
{
    if (bHelp) {
        Asura_CommandConsole::PrintRaw(L"Called on initialise of browse filter menu");
    } else {
        Sniper2_FrontEnd_Lobby::s_bInBrowseFilterMenu = true;
        Sniper2_FrontEnd_Lobby::s_iMapIndexForFilter = 0;
        Sniper2_FrontEnd_Lobby::s_xLobbySettings.m_ucGametype = 4;
        Sniper2_Settings::SetGameType(static_cast<GameType>(SNIPER2_NUM_GAMETYPES));
        Asura_Lobby_System::SetLobbySearchType(static_cast<ASURA_LOBBY_SEARCH>(ASURA_LOBBY_SEARCH_P2PLOBBY));
    }
    return true;
} // pdbx: the closing brace's line entry is line 3283









// match: 0x01667F30
// Sniper2_FrontEnd_Lobby::Browse_DeInit
bool Sniper2_FrontEnd_Lobby::Browse_DeInit(bool bHelp)
{
    if (bHelp) {
        Asura_CommandConsole::PrintRaw(L"Called on closing of browse filter menu");
    } else {
        Sniper2_FrontEnd_Lobby::s_bInBrowseFilterMenu = false;
    }
    return true;
} // pdbx: the closing brace's line entry is line 3296


// match: 0x01667FA0
// Sniper2_FrontEnd_Lobby::Browse_EnterBrowse
bool Sniper2_FrontEnd_Lobby::Browse_EnterBrowse(bool bHelp)
{
    if (bHelp) {
        Asura_CommandConsole::PrintRaw(L"Called on initialise of browse menu");
    } else {

        Asura_Lobby_System::SetLobbySearchType(static_cast<ASURA_LOBBY_SEARCH>(Sniper2_FrontEnd_Lobby::s_iServerTypeForSearch));

        Sniper2_FrontEnd_Lobby::Browse_Refresh(false);
    }

    return true;

}


// match: 0x01668020
// Sniper2_FrontEnd_Lobby::Browse_ListGameJoin
void Sniper2_FrontEnd_Lobby::Browse_ListGameJoin(unsigned int uGameIndex)
{
    if (Sniper2_FrontEnd_Lobby::Browse_GetListGame(uGameIndex)) {
        Asura_Lobby_System::JoinLobby(uGameIndex, false);
    }
} // pdbx: the closing brace's line entry is line 3322
// match: 0x01668090
// Sniper2_FrontEnd_Lobby::Browse_Refresh
bool Sniper2_FrontEnd_Lobby::Browse_Refresh(bool bHelp)
{
    if (!bHelp) {


        ASURA_ASSERT(s_puGotPingTime, "not initialised");
        ASURA_ASSERT(!Asura_Lobby_System::IsUsingRankedLobbies(), "Can't browse ranked games");
        if (Sniper2_FrontEnd_Lobby::s_puGotPingTime != NULL && !Asura_Lobby_System::IsUsingRankedLobbies() && Sniper2_FrontEnd_Lobby::Browse_CanRefresh()) {
            Asura_Lobby_SearchCriterion axSearchCriteria[6];
            unsigned int uNumSearchCriteria = 0u;
            Sniper2_FrontEnd_Lobby::SetSearchFilters(19u, axSearchCriteria, uNumSearchCriteria);


            ASURA_ASSERT(uNumSearchCriteria <= SNIPER2_LOBBY_NUM_ATTRIBUTES+1, "array overwrite");
            Asura_Mem::Set(Sniper2_FrontEnd_Lobby::s_puGotPingTime, 0, 400u);
            Sniper2_FrontEnd_Lobby::s_iBrowseSelectedGame = 0;
            Asura_Lobby_System::SearchForLobby(axSearchCriteria, uNumSearchCriteria);
        }
    }
    return true;
} // pdbx: the closing brace's line entry is line 3346

// match: 0x01668320
// Sniper2_FrontEnd_Lobby::Browse_NoResults
bool Sniper2_FrontEnd_Lobby::Browse_NoResults(bool bHelp)
{
    if (!bHelp) {
        bool bNoResults = (Asura_Lobby_System::GetSearchState() != ASURA_LOBBY_SEARCHSTATE_SEARCHING) && (Asura_Lobby_System::GetNumSearchResults() == 0);
        Asura_CommandConsole::PrintRaw(bNoResults ? L"1" : L"0");
    }
    return true;
} // pdbx: the closing brace's line entry is line 3358


// match: 0x016683F0
// Sniper2_FrontEnd_Lobby::Browse_ExitBrowse
bool Sniper2_FrontEnd_Lobby::Browse_ExitBrowse(bool bHelp)
{
    if (bHelp) {
        Asura_CommandConsole::PrintRaw(L"Called on exit of browse menu");
    } else {
        Asura_Lobby_System::CancelSearch();

        Sniper2_FrontEnd_Lobby::s_iServerTypeForSearch = 0;
        Asura_Lobby_System::SetLobbySearchType(static_cast<ASURA_LOBBY_SEARCH>(ASURA_LOBBY_SEARCH_P2PLOBBY));
    }
    return true;
}





// match: 0x01668470
// Sniper2_FrontEnd_Lobby::Browse_FindQuickMatch
bool Sniper2_FrontEnd_Lobby::Browse_FindQuickMatch(bool bHelp)
{
    if (bHelp) {
        Asura_CommandConsole::PrintRaw(L"Begin searching for a quickmatch");
    } else {

        Sniper2_GUIMenu_MessageBox_Quickmatch::GetInstance().Open(false);
    }

    return true;
}

// match: 0x01668520
// Sniper2_FrontEnd_Lobby::Browse_DoListAction
bool Sniper2_FrontEnd_Lobby::Browse_DoListAction(bool bHelp)
{
    const Asura_Lobby_ListEntry *pxGame;
    if (!bHelp) {
        pxGame = Sniper2_FrontEnd_Lobby::Browse_GetListGame(Sniper2_FrontEnd_Lobby::s_iBrowseSelectedGame);
        if (pxGame != NULL) {
            pxGame->DoPlayerListAction();
        }
    }
    return true;
} // pdbx: the closing brace's line entry is line 3404
// match: 0x016685A0
// Sniper2_FrontEnd_Lobby::Browse_IsRefreshing
bool Sniper2_FrontEnd_Lobby::Browse_IsRefreshing(bool bHelp)
{
    if (!bHelp) {
        Asura_CommandConsole::PrintRaw(Asura_Lobby_System::GetSearchState() == ASURA_LOBBY_SEARCHSTATE_SEARCHING ? L"1" : L"0");
    }
    return true;
} // pdbx: the closing brace's line entry is line 3414

// match: 0x01668630
// Sniper2_FrontEnd_Lobby::Browse_ListGameJoin
bool Sniper2_FrontEnd_Lobby::Browse_ListGameJoin(unsigned int uGameIndex, bool bInterrogate, bool bHelp)
{
    const Asura_Lobby_ListEntry *pxGame;
    if (bHelp) {
        Asura_CommandConsole::Printf("Allows user to join a lobby game in the list if valid. Challenge mode games locked.");
    } else {
        pxGame = Sniper2_FrontEnd_Lobby::Browse_GetListGame(uGameIndex);
        if (pxGame != NULL) {
            const Asura_Lobby_Attributes &xAttributes = pxGame->GetAttributes();
            const Sniper2_Lobby_BinaryData *pxBinaryData = static_cast<const Sniper2_Lobby_BinaryData *>(xAttributes.GetBinaryData());
            if (pxBinaryData == NULL || !pxBinaryData->m_aucBinaryData[1]) {
                Asura_Lobby_System::JoinLobby(uGameIndex, false);
                Sniper2_FrontEnd_Lobby::s_iServerTypeForSearch = 0;
                Asura_Lobby_System::SetLobbySearchType(static_cast<ASURA_LOBBY_SEARCH>(ASURA_LOBBY_SEARCH_P2PLOBBY));
            }
        }
    }
    return true;
} // pdbx: the closing brace's line entry is line 3440





// match: 0x01668750
// Sniper2_FrontEnd_Lobby::Browse_ListDescription
bool Sniper2_FrontEnd_Lobby::Browse_ListDescription(unsigned int uGameIndex, bool bInterrogate, bool bHelp)
{
    const Asura_Lobby_ListEntry *pxGame;
    if (bHelp || bInterrogate) {
        Asura_CommandConsole::PrintRaw(L"Return the game description.");
    } else {
        pxGame = Sniper2_FrontEnd_Lobby::Browse_GetListGame(uGameIndex);
        if (pxGame != NULL) {
            const Asura_Lobby_Attributes &xAttributes = pxGame->GetAttributes();
            const Sniper2_Lobby_BinaryData *pxBinaryData = static_cast<const Sniper2_Lobby_BinaryData *>(xAttributes.GetBinaryData());
            if (pxBinaryData != NULL && pxBinaryData->m_aucBinaryData[1]) {
                Asura_CommandConsole::PrintRaw(L"Challenge Game - Locked");
                return true;
            } else {
                if (!Asura_PC_Steamworks::IsSteamworksEnabled()) {
                    int iPosition;
                    wchar_t m_awcDescription[40];
                    if (Asura_StringUtil::Contains(pxGame->GetDescription(), L"(", &iPosition)) {
                        Asura_PrintfToBfr(m_awcDescription, L"%s", iPosition, true, pxGame->GetDescription());
                    } else {
                        Asura_PrintfToBfr(m_awcDescription, L"%s", 40u, true, pxGame->GetDescription());
                    }
                    Asura_CommandConsole::PrintRaw(m_awcDescription);
                    return true;
                } else {
                    Asura_CommandConsole::PrintRaw(pxGame->GetDescription());
                    return true;
                }
            }
        } else {
            Asura_CommandConsole::PrintRaw(L"");
        }
    }
    return false;
} // pdbx: the closing brace's line entry is line 3497




















// match: 0x01668980
// Sniper2_FrontEnd_Lobby::Browse_ListMapName
bool Sniper2_FrontEnd_Lobby::Browse_ListMapName(unsigned int uGameIndex, bool bInterrogate, bool bHelp)
{
    const Asura_Lobby_ListEntry *pxGame;
    if (bHelp || bInterrogate) {
        Asura_CommandConsole::PrintRaw(L"Return the map name.");
    } else {
        pxGame = Sniper2_FrontEnd_Lobby::Browse_GetListGame(uGameIndex);
        if (pxGame != NULL) {
            const Asura_Lobby_Attributes &xAttributes = pxGame->GetAttributes();
            const Sniper2_Lobby_BinaryData *pxBinaryData = static_cast<const Sniper2_Lobby_BinaryData *>(xAttributes.GetBinaryData());
            if (pxBinaryData != NULL && pxBinaryData->m_aucBinaryData[1]) {
                Asura_CommandConsole::PrintRaw(L"");
                return true;
            } else {
                const Sniper2_Asset_MetaData_Level *pxMapHeader = Sniper2_Asset_MetaData_Level::GetEnvironmentHeader(xAttributes.GetIntAttribute(4u), static_cast<unsigned char>(xAttributes.GetIntAttribute(1u)));
                if (pxMapHeader != NULL) {
                    Asura_CommandConsole::Printf(L"%s", pxMapHeader->GetLocalisedName());
                } else {
                    Asura_CommandConsole::PrintRaw(L"");
                }
                return true;
            }
        } else {
            Asura_CommandConsole::PrintRaw(L"");
        }
    }
    return false;
} // pdbx: the closing brace's line entry is line 3541














// match: 0x01668AD0
// Sniper2_FrontEnd_Lobby::Browse_ListGameType
bool Sniper2_FrontEnd_Lobby::Browse_ListGameType(unsigned int uGameIndex, bool bInterrogate, bool bHelp)
{
    const Asura_Lobby_ListEntry *pxGame;
    if (bHelp || bInterrogate) {
        Asura_CommandConsole::PrintRaw(L"Return the gametype abbreviated name.");
    } else {
        pxGame = Sniper2_FrontEnd_Lobby::Browse_GetListGame(uGameIndex);
        if (pxGame != NULL) {
            const Asura_Lobby_Attributes &xAttributes = pxGame->GetAttributes();
            const Sniper2_Lobby_BinaryData *pxBinaryData = static_cast<const Sniper2_Lobby_BinaryData *>(xAttributes.GetBinaryData());
            if (pxBinaryData != NULL && pxBinaryData->m_aucBinaryData[1]) {
                Asura_CommandConsole::PrintRaw(L"");
                return true;
            } else {
                unsigned char ucGameType = static_cast<unsigned char>(xAttributes.GetIntAttribute(1u));
                if (Sniper2_Settings::IsTeamGameType(ucGameType)) {
                    Asura_CommandConsole::Printf(L"%d %s", 2, Sniper2_MapRotation::GetGametypeAbbreviatedName(static_cast<GameType>(ucGameType)));
                } else {
                    Asura_CommandConsole::Printf(L"%s", Sniper2_MapRotation::GetGametypeAbbreviatedName(static_cast<GameType>(xAttributes.GetIntAttribute(1u))));
                }
                return true;
            }
        } else {
            Asura_CommandConsole::PrintRaw(L"");
        }
    }
    return false;
} // pdbx: the closing brace's line entry is line 3583












// match: 0x01668C40
// Sniper2_FrontEnd_Lobby::Browse_ListNumPlayers
bool Sniper2_FrontEnd_Lobby::Browse_ListNumPlayers(unsigned int uGameIndex, bool bInterrogate, bool bHelp)
{
    const Asura_Lobby_ListEntry *pxGame;
    if (bHelp || bInterrogate) {
        Asura_CommandConsole::PrintRaw(L"Return the number of players and max players.");
    } else {
        pxGame = Sniper2_FrontEnd_Lobby::Browse_GetListGame(uGameIndex);
        if (pxGame != NULL) {
            const Asura_Lobby_Attributes &xAttributes = pxGame->GetAttributes();
            const Sniper2_Lobby_BinaryData *pxBinaryData = static_cast<const Sniper2_Lobby_BinaryData *>(xAttributes.GetBinaryData());
            if (pxBinaryData != NULL && pxBinaryData->m_aucBinaryData[1]) {
                Asura_CommandConsole::PrintRaw(L"");
                return true;
            } else {
                Asura_CommandConsole::Printf(L"%d/%d", pxGame->m_uNumPlayers, pxGame->m_uMaxPlayers);
                return true;
            }
        } else {
            Asura_CommandConsole::PrintRaw(L"");
        }
    }
    return false;
} // pdbx: the closing brace's line entry is line 3616








// match: 0x01668D50
// Sniper2_FrontEnd_Lobby::Browse_ListInLobby
bool Sniper2_FrontEnd_Lobby::Browse_ListInLobby(unsigned int uGameIndex, bool bInterrogate, bool bHelp)
{
    const Asura_Lobby_ListEntry *pxGame;
    if (bHelp || bInterrogate) {
        Asura_CommandConsole::PrintRaw(L"Return true if the game is currently in the lobby.");
    } else {
        pxGame = Sniper2_FrontEnd_Lobby::Browse_GetListGame(uGameIndex);
        if (pxGame != NULL) {
            const Asura_Lobby_Attributes &xAttributes = pxGame->GetAttributes();
            const Sniper2_Lobby_BinaryData *pxBinaryData = static_cast<const Sniper2_Lobby_BinaryData *>(xAttributes.GetBinaryData());
            if (pxBinaryData != NULL && !pxBinaryData->m_aucBinaryData[1]) {
                Asura_CommandConsole::PrintRaw((pxGame != NULL && !pxGame->m_xSteamData.m_bInProgress) ? L"1" : L"0");
                return true;
            }
        }
        Asura_CommandConsole::PrintRaw(L"0");
    }
    return false;
} // pdbx: the closing brace's line entry is line 3646









// match: 0x01668E60
// Sniper2_FrontEnd_Lobby::Browse_ListInProgress
bool Sniper2_FrontEnd_Lobby::Browse_ListInProgress(unsigned int uGameIndex, bool bInterrogate, bool bHelp)
{
    const Asura_Lobby_ListEntry *pxGame;
    if (bHelp || bInterrogate) {
        Asura_CommandConsole::PrintRaw(L"Return true if the game is currently in the lobby.");
    } else {
        pxGame = Sniper2_FrontEnd_Lobby::Browse_GetListGame(uGameIndex);
        if (pxGame != NULL) {
            const Asura_Lobby_Attributes &xAttributes = pxGame->GetAttributes();
            const Sniper2_Lobby_BinaryData *pxBinaryData = static_cast<const Sniper2_Lobby_BinaryData *>(xAttributes.GetBinaryData());
            if (pxBinaryData != NULL && !pxBinaryData->m_aucBinaryData[1]) {
                Asura_CommandConsole::PrintRaw((pxGame != NULL && pxGame->m_xSteamData.m_bInProgress) ? L"1" : L"0");
                return true;
            }
        }
        Asura_CommandConsole::PrintRaw(L"0");
    }
    return false;
} // pdbx: the closing brace's line entry is line 3676









// match: 0x01668F70
// Sniper2_FrontEnd_Lobby::Browse_ListPing_A
bool Sniper2_FrontEnd_Lobby::Browse_ListPing_A(unsigned int uGameIndex, bool bInterrogate, bool bHelp)
{
    if (bHelp || bInterrogate) {
            Asura_CommandConsole::Printf("Returns if ping level should be displayed.");
        } else {
            return Sniper2_FrontEnd_Lobby::Browse_ListPing(uGameIndex, 0u);
        }
    return false;
} // pdbx: the closing brace's line entry is line 3690


// match: 0x01668FF0
// Sniper2_FrontEnd_Lobby::Browse_ListPing_B
bool Sniper2_FrontEnd_Lobby::Browse_ListPing_B(unsigned int uGameIndex, bool bInterrogate, bool bHelp)
{
    if (bHelp || bInterrogate) {
            Asura_CommandConsole::Printf("Returns if ping level should be displayed.");
        } else {
            return Sniper2_FrontEnd_Lobby::Browse_ListPing(uGameIndex, 1u);
        }
    return false;
} // pdbx: the closing brace's line entry is line 3702

// match: 0x01669070
// Sniper2_FrontEnd_Lobby::Browse_ListPing_C
bool Sniper2_FrontEnd_Lobby::Browse_ListPing_C(unsigned int uGameIndex, bool bInterrogate, bool bHelp)
{
    if (bHelp || bInterrogate) {
            Asura_CommandConsole::Printf("Returns if ping level should be displayed.");
        } else {
            return Sniper2_FrontEnd_Lobby::Browse_ListPing(uGameIndex, 2u);
        }
    return false;
} // pdbx: the closing brace's line entry is line 3714

// match: 0x016690F0
// Sniper2_FrontEnd_Lobby::Browse_ListPing_D
bool Sniper2_FrontEnd_Lobby::Browse_ListPing_D(unsigned int uGameIndex, bool bInterrogate, bool bHelp)
{
    if (bHelp || bInterrogate) {
            Asura_CommandConsole::Printf("Returns if ping level should be displayed.");
        } else {
            return Sniper2_FrontEnd_Lobby::Browse_ListPing(uGameIndex, 3u);
        }
    return false;
} // pdbx: the closing brace's line entry is line 3726

// match: 0x01669170
// Sniper2_FrontEnd_Lobby::Browse_ListPing_E
bool Sniper2_FrontEnd_Lobby::Browse_ListPing_E(unsigned int uGameIndex, bool bInterrogate, bool bHelp)
{
    if (bHelp || bInterrogate) {
            Asura_CommandConsole::Printf("Returns if ping level should be displayed.");
        } else {
            return Sniper2_FrontEnd_Lobby::Browse_ListPing(uGameIndex, 4u);
        }
    return false;
} // pdbx: the closing brace's line entry is line 3738



// match: 0x016691F0
// Sniper2_FrontEnd_Lobby::RequestMap
bool Sniper2_FrontEnd_Lobby::RequestMap(const unsigned int uMapHash)
{
    if (Sniper2_FrontEnd_Lobby::IsInitialised()) {
        Sniper2_FrontEnd_Lobby::s_xLobbySettings.m_uMapHash = uMapHash;
        Sniper2_FrontEnd_Lobby::RequestLobbyAttributesUpdate();
        return uMapHash == Sniper2_FrontEnd_Lobby::s_xLobbySettings.m_uMapHash;
    } else {
        Sniper2_FrontEnd_Lobby::s_uDedicatedMapHash = uMapHash;
    }
    return true;
} // pdbx: the closing brace's line entry is line 3756




// match: 0x01669280
// Sniper2_FrontEnd_Lobby::RequestGametype
void Sniper2_FrontEnd_Lobby::RequestGametype(const unsigned char ucGametype)
{
    if (ucGametype < 4) {
        Sniper2_FrontEnd_Lobby::s_xLobbySettings.m_ucGametype = ucGametype;
        Sniper2_FrontEnd_Lobby::RequestLobbyAttributesUpdate();
    }
} // pdbx: the closing brace's line entry is line 3768



// match: 0x016692E0
// Sniper2_FrontEnd_Lobby::RequestTimeLimit
void Sniper2_FrontEnd_Lobby::RequestTimeLimit(unsigned int uTimeLimit)
{
    Sniper2_Multiplayer_GameRules::SetTimeLimitSecs(uTimeLimit);
    Sniper2_FrontEnd_Lobby::s_xLobbySettings.m_xBinaryData.m_uTimeLimitSecs = uTimeLimit;
    Sniper2_FrontEnd_Lobby::RequestLobbyAttributesUpdate();
}




// match: 0x01669340
// Sniper2_FrontEnd_Lobby::RequestScoreLimit
void Sniper2_FrontEnd_Lobby::RequestScoreLimit(unsigned int uScoreLimit)
{
    Sniper2_Multiplayer_GameRules::SetScoreLimit(uScoreLimit);

    Sniper2_FrontEnd_Lobby::s_xLobbySettings.m_xBinaryData.m_uScoreLimit = uScoreLimit;


    Sniper2_FrontEnd_Lobby::RequestLobbyAttributesUpdate();
}

// match: 0x016693A0
// Sniper2_FrontEnd_Lobby::RequestDifficulty
void Sniper2_FrontEnd_Lobby::RequestDifficulty(unsigned int uDifficultyHash)
{
    Sniper2_Settings::SetDifficultyBP(uDifficultyHash);

    Sniper2_FrontEnd_Lobby::s_xLobbySettings.m_xBinaryData.m_uDifficultyHash = uDifficultyHash;


    Sniper2_FrontEnd_Lobby::RequestLobbyAttributesUpdate();
}

// match: 0x01669400
// Sniper2_FrontEnd_Lobby::RequestNumOfTeams
void Sniper2_FrontEnd_Lobby::RequestNumOfTeams(unsigned char uNumOfTeams)
{
    ASURA_ASSERT(false, "Deprecated, use Asura_Lobby::SetNumTeams instead");
    if (uNumOfTeams > 0 && uNumOfTeams <= 4) {

        Sniper2_Settings::SetNumOfTeams(uNumOfTeams);
    }
}

// match: 0x016694D0
// Sniper2_FrontEnd_Lobby::ResetCountdownTimer
void Sniper2_FrontEnd_Lobby::ResetCountdownTimer()
{
    Sniper2_FrontEnd_Lobby::s_xLobbySettings.m_xBinaryData.m_aucBinaryData[0] = static_cast<unsigned char>(Sniper2_Settings::IsDedicatedServer());
    Sniper2_FrontEnd_Lobby::m_fMatchStartTime = 0.0f;
    Sniper2_FrontEnd_Lobby::s_xLobbySettings.m_xBinaryData.m_fMatchStartTime = 0.0f;
} // pdbx: the closing brace's line entry is line 3823
// match: 0x01669590
// Sniper2_FrontEnd_Lobby::ValidateCurrentSetup
void Sniper2_FrontEnd_Lobby::ValidateCurrentSetup()
{
    unsigned int uMapHash;
    if (!Sniper2_FrontEnd_Lobby::IsInitialised()) {
        return;
    }

    uMapHash = 0u;

    if (Sniper2_FrontEnd_Lobby::s_uDedicatedMapHash != 0u) {

        Sniper2_FrontEnd_Lobby::s_xLobbySettings.m_uMapHash = Sniper2_FrontEnd_Lobby::s_uDedicatedMapHash;
        Sniper2_FrontEnd_Lobby::s_uDedicatedMapHash = 0u;

    } else {

        uMapHash = Sniper2_FrontEnd_Lobby::s_xLobbySettings.m_uMapHash;
    }


    Asura_String xLevelName;
    if (Sniper2_Asset_MetaData_Level::GetEnvironmentFilename(Sniper2_FrontEnd_Lobby::s_xLobbySettings.m_uMapHash, Sniper2_FrontEnd_Lobby::s_xLobbySettings.m_ucGametype, xLevelName, NULL)) {

        if (!xLevelName.IsBlank()) {

            Sniper2_Settings::SetLevelName(xLevelName.GetString());
        }
    }

    Sniper2_Settings::SetGameType(static_cast<GameType>(Sniper2_FrontEnd_Lobby::s_xLobbySettings.m_ucGametype));
    const unsigned char ucNumTeams = static_cast<unsigned char>((Sniper2_Settings::IsTeamGameType(Sniper2_FrontEnd_Lobby::s_xLobbySettings.m_ucGametype) != 0) + 1);
    Sniper2_Settings::SetNumOfTeams(ucNumTeams);
    Asura_Lobby_System::SetForceTeamBalancingPreGame(true);
    Asura_Lobby_System::ChangeNumberOfTeams(Sniper2_Settings::GetNumOfTeams());
    Asura_Lobby_System::SetForceTeamBalancingPreGame(false);



    Sniper2_FrontEnd_Lobby::UpdateLobbyAttributes();
}



// match: 0x01669790
// Sniper2_FrontEnd_Lobby::LoadPreviewImage_Callback
void Sniper2_FrontEnd_Lobby::LoadPreviewImage_Callback(const char *szFilename)
{
    if (!LoadAsuraFile(szFilename)) {

        ASURA_ASSERTF(false, "Lobby: Failed to load %s when loading preview images.", szFilename);
    }
} // pdbx: the closing brace's line entry is line 3876
// match: 0x01669870
// Sniper2_FrontEnd_Lobby::LoadPreviewImages
void Sniper2_FrontEnd_Lobby::LoadPreviewImages()
{
} // pdbx: the closing brace's line entry is line 3891










// match: 0x016698A0
// Sniper2_FrontEnd_Lobby::Dedicated_SetMaxPlayers
void Sniper2_FrontEnd_Lobby::Dedicated_SetMaxPlayers(unsigned int uPlayers)
{
    ASURA_ASSERTF((uPlayers >= SNIPER2_LOBBY_MIN_PLAYERS) && (uPlayers <= SNIPER2_LOBBY_MAX_PLAYERS), "%u is not a valid value for max players", uPlayers);
    if (uPlayers >= 1u && uPlayers <= 2u) {
        Sniper2_FrontEnd_Lobby::s_xLobbySettings.m_uMaxPlayers = uPlayers;
    }
} // pdbx: the closing brace's line entry is line 3901

// pdbx: globals the PDB places in Sniper2_FrontEnd_Lobby.obj (their lines are not recorded):
//   0x019F2D90  const float fASURA_PFX_PHYSICS_FRAMERATE;
//   0x019F2D94  const float fMIN_TIME_FOR_STARTING_GAME_SCREEN;
//   0x019F2D98  const float fSNIPER2_READYUP_MATCH_START_COUNTDOWN_TIME;
//   0x019F2D9C  const float fSNIPER2_LOBBY_ATTRIBUTES_UPDATE_INTERVALS;
//   0x019F2DA0  const unsigned int s_auSNIPER2_LOBBY_PLAYERLIST_TEAM_MENUS[4];
//   0x019F2DB0  const float s_fMATCHMAKING_STATE_OUTPUT_DELAY;
//   0x019F2DB8  const float LargeFloat;
//   0x019F2DBC  const float Pi;
//   0x01A372F0  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_ANGLE_INITIAL;
//   0x01A372F4  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_ANGLE_FINAL;
//   0x01A372F8  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_OFFSET_INITIAL;
//   0x01A372FC  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_OFFSET_FINAL;
//   0x01A37300  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_FOV_INITIAL;
//   0x01A37304  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_FOV_FINAL;
//   0x01A37308  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_LOOKATBULLET;
//   0x01A3730C  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_TRACKBULLET;
//   0x01A37310  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_TIMESCALE_PREHIT;
//   0x01A37314  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_TIMESCALE_INTERNAL;
//   0x01A37318  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_TIMESCALE_POSTEXIT;
//   0x01A3731C  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_DURATION;
//   0x01A37320  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_IMPACTTIME;
//   0x01A37324  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_EXITTIME;
//   0x01A37328  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_INHERIT_CAMERA;
//   0x01A3732C  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_INHERIT_TIMESCALE;
//   0x01A37330  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_INHERIT_DURATION;
//   0x01A37334  const char *szSNIPER2_BP_PARAMEXT_BCSEQUENCE_MAXSCORE;
//   0x01A37338  const char *szSNIPER2_BP_PARAMEXT_BCSEQUENCE_MINSCORE;
//   0x01A3733C  const char *szSNIPER2_BP_PARAMEXT_BCSEQUENCE_WEIGHT;
//   0x01A37340  const char *szSNIPER2_DIFFICULTY_PREGAME_CUTSCENE_TRANSITION;
//   0x01A37344  const char *szSNIPER2_MAIN_MENU_CUTSCENE;
//   0x01A37348  const char *szSNIPER2_MULTIPLAYER_CUTSCENE;
//   0x01A3734C  const char *szSNIPER2_MAIN_MENU_CUTSCENE_TRANSITION;
//   0x01A37350  const char *szSNIPER2_PREGAME_CUTSCENE;
//   0x01A37354  const char *szSNIPER2_PREGAME_MULTIPLAYER_CUTSCENE;
//   0x01A37358  const char *szSNIPER2_MULTIPLAYER_PREGAME_CUTSCENE;
//   0x01A3735C  const char *szSNIPER2_MAINMULTIPLAYER_CUTSCENE;
//   0x01A37360  const char *szSNIPER2_MAINLEADERBOARDS_CUTSCENE;
//   0x01A37364  const char *szSNIPER2_SINGLEPLAYER_DIFFICULTY;
//   0x01A37368  const char *szSNIPER2_SEARCHING_QUICKMATCH;
//   0x01A3736C  const char *szSNIPER2_SEARCHING_PREGAME;
//   0x01A37370  const char *szSNIPER2_LEADERBOARDS_MAINMENU;
//   0x01A37374  const char *szSNIPER2_LEADERBOARDS_MULTIPLAYER;
//   0x01A37378  float dbg_fOverLoadTimeout;
//   0x01A3737C  short Sniper2_FrontEnd_Lobby::s_asPingThresholds[4];
//   0x01A37384  bool Sniper2_FrontEnd_Lobby::m_bFirstMatch;
//   0x01A37388  unsigned int Sniper2_LobbySettings::s_uDefaultMaxPlayers;
//   0x01E668DC  float Sniper2_FrontEnd_Lobby::s_fMatchmakingStateOutputDelay;
//   0x01E668E0  ASURA_MATCHMAKING_STATE Sniper2_FrontEnd_Lobby::s_ePreviousMatchmakingState;
//   0x01E668E4  ASURA_MATCHMAKING_STATE Sniper2_FrontEnd_Lobby::s_eMatchmakingState;
//   0x01E668E8  unsigned int Sniper2_FrontEnd_Lobby::s_uNumMatchmakingOutput;
//   0x01E668EC  unsigned int Sniper2_FrontEnd_Lobby::s_uLastMatchmakingOutput;
//   0x01E668F0  wchar_t *Sniper2_FrontEnd_Lobby::s_awcMatchmakingOutput;
//   0x01E668F4  wchar_t Sniper2_FrontEnd_Lobby::m_awcScoreLimit[10];
//   0x01E66908  int Sniper2_FrontEnd_Lobby::s_aiLobbySearchFilters[5];
//   0x01E6691C  Sniper2_LobbySettings Sniper2_FrontEnd_Lobby::s_xLobbySettings;
//   0x01E6694C  bool Sniper2_FrontEnd_Lobby::s_bIsInitialised;
//   0x01E6694D  bool Sniper2_FrontEnd_Lobby::s_bQuitRequested;
//   0x01E6694E  bool Sniper2_FrontEnd_Lobby::s_bSetupComplete;
//   0x01E6694F  bool Sniper2_FrontEnd_Lobby::s_bReturningFromGame;
//   0x01E66950  bool Sniper2_FrontEnd_Lobby::s_bConfirmMatch;
//   0x01E66951  bool Sniper2_FrontEnd_Lobby::s_bRequestLobbyEntry;
//   0x01E66952  bool Sniper2_FrontEnd_Lobby::s_bMapIndexForFilterChanged;
//   0x01E66953  bool Sniper2_FrontEnd_Lobby::s_bGameTypeIndexForFilterChanged;
//   0x01E66954  int Sniper2_FrontEnd_Lobby::s_iWidenSearch;
//   0x01E66958  int Sniper2_FrontEnd_Lobby::s_iMapIndexForFilter;
//   0x01E6695C  int Sniper2_FrontEnd_Lobby::s_iGameTypeIndexForFilter;
//   0x01E66960  bool Sniper2_FrontEnd_Lobby::s_bMapIndexForLobbyChanged;
//   0x01E66961  bool Sniper2_FrontEnd_Lobby::s_bGameTypeIndexForLobbyChanged;
//   0x01E66962  bool Sniper2_FrontEnd_Lobby::s_bGameTypeSettingsChanged;
//   0x01E66963  bool Sniper2_FrontEnd_Lobby::s_bAllowJoinInProgress;
//   0x01E66964  int Sniper2_FrontEnd_Lobby::s_iMapIndexForLobby;
//   0x01E66968  int Sniper2_FrontEnd_Lobby::s_iGameTypeIndexForLobby;
//   0x01E6696C  bool Sniper2_FrontEnd_Lobby::s_bInBrowseFilterMenu;
//   0x01E6696D  bool Sniper2_FrontEnd_Lobby::s_bRequestLobbyAttributesUpdate;
//   0x01E6696E  bool Sniper2_FrontEnd_Lobby::s_bPreviewImagesLoaded;
//   0x01E66970  int Sniper2_FrontEnd_Lobby::s_iServerTypeForSearch;
//   0x01E66974  int Sniper2_FrontEnd_Lobby::s_iBrowseSelectedGame;
//   0x01E66978  unsigned int *Sniper2_FrontEnd_Lobby::s_puGotPingTime;
//   0x01E6697C  float Sniper2_FrontEnd_Lobby::m_fMatchStartTime;
//   0x01E66980  unsigned int Sniper2_FrontEnd_Lobby::s_uDedicatedMapHash;
//   0x01E66984  float Sniper2_FrontEnd_Lobby::s_fLastLobbyAttributesUpdateTime;
//   0x01E66988  unsigned int Sniper2_Lobby_BinaryData::s_uDefaultTimeLimitSecs;
//   0x01E6698C  unsigned int Sniper2_Lobby_BinaryData::s_uDefaultScoreLimit;
//   0x01E66990  unsigned char Sniper2_LobbySettings::s_ucDefaultGametype;
//   0x01E669B4  const float Deg90;
//   0x01E669B8  const float fASURA_PFX_PHYSICS_TIMESLICE;

// pdbx: functions the PDB places in Sniper2_FrontEnd_Lobby.obj whose lines are in other files (or that have none):
//   0x01669980  Asura_FixedArray<int,5>::operator[]  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_fixedarray.h:59
//   0x018EEC20  Asura_Maths::`dynamic initializer for 'Deg90''  c:\sourcecode\asura_root\asura\independent\core\asura_maths.h:162
//   0x01660C70  Asura_CommandConsole::VarBase::SetPointerToModifiedFlag  c:\sourcecode\asura_root\asura\independent\interface\asura_commandconsole.h:331
//   0x016662E0  Asura_Lobby_Attributes::SetIntAttribute  c:\sourcecode\asura_root\asura\independent\network\online\asura_lobby.h:96
//   0x016620F0  Asura_Lobby_Attributes::GetBinaryData  c:\sourcecode\asura_root\asura\independent\network\online\asura_lobby.h:99
//   0x01665E60  Asura_Lobby_System::IsInvitationPending  c:\sourcecode\asura_root\asura\independent\network\online\asura_lobby.h:573
//   0x01660E80  Asura_Lobby_System::GetStateTime  c:\sourcecode\asura_root\asura\independent\network\online\asura_lobby.h:605
//   0x01669750  Asura_Lobby_System::SetForceTeamBalancingPreGame  c:\sourcecode\asura_root\asura\independent\network\online\asura_lobby.h:725
//   0x016600A0  Asura_Lobby_System::SetAllowReturnToLobbyAfterGame  c:\sourcecode\asura_root\asura\independent\network\online\asura_lobby.h:747
//   0x01666080  Asura_Lobby_System::GetGameAddress  c:\sourcecode\asura_root\asura\independent\network\online\asura_lobby.h:760
//   0x01668710  Asura_Lobby_ListEntry::GetAttributes  c:\sourcecode\asura_root\asura\independent\network\online\asura_lobby.h:1850
//   0x01665D80  Asura_Lobby_SearchCriterion::Set  c:\sourcecode\asura_root\asura\independent\network\online\asura_lobby.h:1883
//   0x01661E50  Asura_Matchmaking_System::IsInitialised  c:\sourcecode\asura_root\asura\independent\network\online\asura_matchmaking_system.h:95
//   0x016600E0  Asura_Matchmaking_System::SetProjectCallback  c:\sourcecode\asura_root\asura\independent\network\online\asura_matchmaking_system.h:169
//   0x018EEC70  `dynamic initializer for 'fASURA_PFX_PHYSICS_TIMESLICE''  c:\sourcecode\asura_root\asura\independent\specialfx\pfx\asura_pfx_enums.h:74
//   0x01664160  Asura_Maths::Max<float>  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:57
//   0x01669AA0  Asura_Maths::Max<int>  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:57
//   0x01669A30  Asura_Maths::Min<unsigned int>  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:63
//   0x01669B10  Asura_Maths::Min<int>  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:63
//   0x016640E0  Asura_Maths::FloatToInt  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:274
//   0x01664080  Asura_Maths::FloatToInt_Ceil  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:297
//   0x01660270  Sniper2_Core::HasQuitBeenRequested  c:\sourcecode\asura_root\project\sniperv2\game\independent\core\sniper2_core.h:123
//   0x016660D0  Sniper2_Settings::SetMaxNetPlayers  c:\sourcecode\asura_root\project\sniperv2\game\independent\core\sniper2_settings.h:129
//   0x01663290  Sniper2_Settings::GetGameTypeMinimumPlayers  c:\sourcecode\asura_root\project\sniperv2\game\independent\core\sniper2_settings.h:133
//   0x016615B0  Sniper2_Settings::GetGameTypeMaxScoreLimit  c:\sourcecode\asura_root\project\sniperv2\game\independent\core\sniper2_settings.h:134
//   0x01666690  Sniper2_Settings::SetRequestedMultiplayerTeam  c:\sourcecode\asura_root\project\sniperv2\game\independent\core\sniper2_settings.h:135
//   0x01666110  Sniper2_Settings::GetRequestedMultiplayerTeam  c:\sourcecode\asura_root\project\sniperv2\game\independent\core\sniper2_settings.h:136
//   0x01669550  Sniper2_Settings::IsDedicatedServer  c:\sourcecode\asura_root\project\sniperv2\game\independent\core\sniper2_settings.h:143
//   0x01662D70  Sniper2_Settings::GetIsDevelopment  c:\sourcecode\asura_root\project\sniperv2\game\independent\core\sniper2_settings.h:152
//   0x01662DD0  Sniper2_Settings::SetFriendlyFire  c:\sourcecode\asura_root\project\sniperv2\game\independent\core\sniper2_settings.h:189
//   0x01662E10  Sniper2_Settings::GetIsChallengeMode  c:\sourcecode\asura_root\project\sniperv2\game\independent\core\sniper2_settings.h:194
//   0x01662E50  Sniper2_Settings::SetWindEnabled  c:\sourcecode\asura_root\project\sniperv2\game\independent\core\sniper2_settings.h:198
//   0x01662E90  Sniper2_Settings::GetWindStrength  c:\sourcecode\asura_root\project\sniperv2\game\independent\core\sniper2_settings.h:202
//   0x01662ED0  Sniper2_Settings::GetNumOfTeams  c:\sourcecode\asura_root\project\sniperv2\game\independent\core\sniper2_settings.h:205
//   0x01662F10  Sniper2_Settings::SetBulletDropEnabled  c:\sourcecode\asura_root\project\sniperv2\game\independent\core\sniper2_settings.h:209
//   0x01663D00  Sniper2_FrontEnd::GetCheatUnlockLevels  c:\sourcecode\asura_root\project\sniperv2\game\independent\frontend\sniper2_frontend.h:56
//   0x01662D30  Sniper2_LobbySettings::GetDefaultGametype  c:\sourcecode\asura_root\project\sniperv2\game\independent\frontend\sniper2_frontend_lobby.h:105
//   0x01666910  Sniper2_FrontEnd_Lobby::RequestLobbyAttributesUpdate  c:\sourcecode\asura_root\project\sniperv2\game\independent\frontend\sniper2_frontend_lobby.h:208
//   0x016684E0  Sniper2_GUIMenu_MessageBox_Quickmatch::GetInstance  c:\sourcecode\asura_root\project\sniperv2\game\independent\guimenu\sniper2_guimenu_messagebox_quickmatch.h:26
//   0x016666D0  Sniper2_Multiplayer_GameRules::SetTimeLimitSecs  c:\sourcecode\asura_root\project\sniperv2\game\independent\multiplayer\sniper2_multiplayer_gamerules.h:40
//   0x01666710  Sniper2_Multiplayer_GameRules::SetScoreLimit  c:\sourcecode\asura_root\project\sniperv2\game\independent\multiplayer\sniper2_multiplayer_gamerules.h:43
//   0x01666750  Sniper2_Multiplayer_GameRules::SetRespawnTimeSecs  c:\sourcecode\asura_root\project\sniperv2\game\independent\multiplayer\sniper2_multiplayer_gamerules.h:46
