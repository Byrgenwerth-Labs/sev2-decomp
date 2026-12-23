#pragma once

#include "Network/Online/Asura_Lobby.h"
#include "Network/Online/Asura_Matchmaking_System.h"

class Sniper2_LobbySettings;


// guess: SNIPER2_LOBBY_ATTRIBUTE: it indexes s_aiLobbySearchFilters below (5 values; 1 and 4 are set from the game type and the map hash)
// pdbx: 0x9CB7, 4 bytes
enum SNIPER2_LOBBY_ATTRIBUTE {
    SNIPER2_LOBBY_ATTRIBUTE_SEARCH_SPACE = 0,
    SNIPER2_LOBBY_ATTRIBUTE_GAMETYPE = 1,
    SNIPER2_LOBBY_ATTRIBUTE_SKILL = 2,
    SNIPER2_LOBBY_ATTRIBUTE_MAX_NUM_PLAYERS = 3,
    SNIPER2_LOBBY_ATTRIBUTE_MAP_HASH = 4,
    SNIPER2_LOBBY_NUM_ATTRIBUTES = 5,
};

class Sniper2_FrontEnd_Lobby {
public:
    static bool Initialise();
    static void Shutdown(const bool bForced);
    static void AddConsoleCmdsAndVars();
    static bool Update();
    // match: 0x014E6C60
    static bool IsInitialised() { return s_bIsInitialised; }
    static void CreateLobby();
private:
    static bool CreateLobby(bool bHelp);
public:
    static void CreateLobbyForAutomatch();
    static void SetSearchFilters(unsigned int uSkillThreshold, Asura_Lobby_SearchCriterion *axFilters, unsigned int &uNumFilters);
    static bool IsRequested();

    static const wchar_t *GetLastMatchmakingOutput();
    static bool PopulateMatchmakingOutput(unsigned int uIndex);
    static void AddMatchmakingRejectMessage();
    static unsigned int GetNDRText(int iError, const wchar_t **pwszText);
    static void Filter_Init();
private:
    static bool Filter_Init(bool bHelp);
public:
    static void Filter_Update();
private:
    static bool Filter_Update(bool bHelp);
public:
    static void Filter_DeInit();
private:
    static bool Filter_DeInit(bool bHelp);
public:
    // match: 0x01656550
    static void RequestLobbyEntry() { s_bRequestLobbyEntry = true; }
    // match: 0x01656590
    static void ClearLobbyRequest() { s_bRequestLobbyEntry = false; }
    // match: 0x016565D0
    static bool IsLobbyEntryRequested() { return s_bRequestLobbyEntry; }
    static void SetupTeamNames();
    static bool RequestMap(const unsigned int uMapHash);
    static void RequestGametype(const unsigned char ucGametype);
    static void RequestTimeLimit(unsigned int uTimeLimit);
    static void RequestScoreLimit(unsigned int uScoreLimit);
    static void RequestNumOfTeams(unsigned char uNumOfTeams);
    static void RequestDifficulty(unsigned int uDifficultyHash);
    static void ResetCountdownTimer();
    static void ValidateCurrentSetup();
    static void Dedicated_ResetLobbySettings();
    static unsigned int Dedicated_GetMaxPlayers();
    static void Dedicated_SetMaxPlayers(unsigned int uPlayers);
    static unsigned int Dedicated_GetTimeLimitSecs();
    static unsigned int Dedicated_GetScoreLimit();
    // match: 0x017DA490
    static bool Dedicated_CanStartGame() { return CanStartGame(); }
    // match: 0x017DA4E0
    static void Dedicated_RequestStartGame() { RequestStartGame(); }


    // match: 0x01654C30
    static unsigned int GetDedicatedMapHash() { return s_uDedicatedMapHash; }
    static const Asura_Lobby_ListEntry *Browse_GetListGame(unsigned int uGameIndex);
    static void Browse_ListGameJoin(unsigned int uGameIndex);
private:
    static bool Browse_ListGameJoin(unsigned int uGameIndex, bool bInterrogate, bool bHelp);
public:
    static bool Browse_Refresh(bool bHelp);
    // match: 0x01677130
    static const int *GetSearchFilters() { return s_aiLobbySearchFilters; }
    // match: 0x014E9180
    static bool IsQuitRequested() { return s_bQuitRequested; }
    // match: 0x014E8E30
    static void SetupForReturnToLobby() { s_bSetupComplete = false; }
    // match: 0x014E91C0
    static void Dedicated_CreateLobby() { CreateLobby(false); }
private:
    static void Platform_Initialise();
    static void Platform_Shutdown();
    static bool UpdateMatchmaking();
    static void UpdateLobbySettings();
    static void UpdateLobbyAttributes();
    // match: 0x01666910
    static void RequestLobbyAttributesUpdate() { s_bRequestLobbyAttributesUpdate = true; }
    static void InitialiseGameSettings();
    static void CopyGameSettingsToAttributes(Asura_Lobby_Attributes &xAttributes);
    static bool SetupGameFromLobbyAttributes(const Asura_Lobby_Attributes &xAttributes);
    static void UpdateMatchStartCountdown();
    static float GetMatchStartCountdownTime();
    static void LoadPreviewImages();
    static void LoadPreviewImage_Callback(const char *szFilename);
    static bool IsMismatchedGame();
    static const wchar_t *GetTeamPlayerNameByIndex(unsigned char ucTeam, unsigned int uIndexInTeam);
    static short GetTeamPlayerLatencyByIndex(unsigned char ucTeam, unsigned int uIndexInTeam);
    static bool GetTeamsIsPlayerHostByIndex(unsigned char ucTeam, unsigned int uIndexInTeam);
    static bool GetTeamIsPlayerReadyByIndex(unsigned char ucTeam, unsigned int uIndexInTeam);
    static unsigned int GetLobbyPlayerlistMenuID();
    static bool Browse_ListPing(unsigned int uGameIndex, unsigned int uIcon);
    static bool Browse_CanRefresh();
    static bool Browse_CanRefresh(bool bHelp);
    static void RequestStartGame();
    static bool AllPlayersReady();
    static bool CanStartGame();
    static bool IsLocalPlayerReady();
    static bool ValidatePlayerSetup();
    static bool ValidateRoleSelection();
    static bool CanSelectRole();
    static bool StartLobbyMenus(bool bHelp);
    static bool ShutdownLobbyMenus(bool bHelp);
    static bool ShutdownLobbyMenusAndOnBackCutscene(const char *szArg, bool bInterrogate, bool bHelp);
    static bool Lobby_EnterLobby(bool bHelp);
    static bool Lobby_UpdateLobby(bool bHelp);
    static bool Lobby_LeaveLobby(bool bHelp);
    static bool LeaveGameLobby(bool bHelp);
    static bool Lobby_IsLocalPlayerReady(bool bHelp);
    static bool Lobby_CanStartGame(bool bHelp);
    static bool Lobby_ListScoreLimit(unsigned int uIndex, bool bInterrogate, bool bHelp);
    static bool Lobby_ListTimeLimitMinutes(unsigned int uIndex, bool bInterrogate, bool bHelp);
    static bool Lobby_ListRespawnTimeSeconds(unsigned int uIndex, bool bInterrogate, bool bHelp);
    static bool Lobby_OnBackKeypress(bool bHelp);
    static bool Lobby_PopulateMapName(unsigned int uIndex, bool bInterrogate, bool bHelp);
    static bool Lobby_PopulateMapGametype(unsigned int uIndex, bool bInterrogate, bool bHelp);
    static bool Lobby_PopulateMapPreviewImage(unsigned int uIndex, bool bInterrogate, bool bHelp);
    static bool Lobby_PopulateMapList(unsigned int uIndex, bool bInterrogate, bool bHelp);
    static bool Lobby_PopulateGameTypeList(unsigned int uIndex, bool bInterrogate, bool bHelp);
    static bool Lobby_IsMatchLaunching(bool bHelp);
    static bool Lobby_PopulateCountdownTime(unsigned int uIndex, bool bInterrogate, bool bHelp);
    static bool Lobby_ToggleBulletDrop(bool bHelp);
    static bool Lobby_ToggleFriendlyFire(bool bHelp);
    static bool Lobby_GetPlayerSlot(unsigned int uIndex, bool bInterrogate, bool bHelp);
    static bool Lobby_GetPlayerRole(unsigned int uIndex, bool bInterrogate, bool bHelp);
    static bool Lobby_SelectLocalPlayerSlot(unsigned int uIndex, bool bInterrogate, bool bHelp);
    static bool Lobby_ToggleLocalPlayerSlot(bool bHelp);
    static bool Lobby_Team1TeamName(unsigned int uIndex, bool bInterrogate, bool bHelp);
    static bool Lobby_Team1GetPlayerName(unsigned int uIndex, bool bInterrogate, bool bHelp);
    static bool Lobby_Team1GetPlayerLatency(unsigned int uIndex, bool bInterrogate, bool bHelp);
    static bool Lobby_Team1IsPlayerHost(unsigned int uIndex, bool bInterrogate, bool bHelp);
    static bool Lobby_Team1IsPlayerReady(unsigned int uIndex, bool bInterrogate, bool bHelp);
    static bool Lobby_Team2TeamName(unsigned int uIndex, bool bInterrogate, bool bHelp);
    static bool Lobby_Team2GetPlayerName(unsigned int uIndex, bool bInterrogate, bool bHelp);
    static bool Lobby_Team2GetPlayerLatency(unsigned int uIndex, bool bInterrogate, bool bHelp);
    static bool Lobby_Team2IsPlayerHost(unsigned int uIndex, bool bInterrogate, bool bHelp);
    static bool Lobby_Team2IsPlayerReady(unsigned int uIndex, bool bInterrogate, bool bHelp);
    static bool Lobby_Team3TeamName(unsigned int uIndex, bool bInterrogate, bool bHelp);
    static bool Lobby_Team3GetPlayerName(unsigned int uIndex, bool bInterrogate, bool bHelp);
    static bool Lobby_Team3GetPlayerLatency(unsigned int uIndex, bool bInterrogate, bool bHelp);
    static bool Lobby_Team3IsPlayerHost(unsigned int uIndex, bool bInterrogate, bool bHelp);
    static bool Lobby_Team3IsPlayerReady(unsigned int uIndex, bool bInterrogate, bool bHelp);
    static bool Lobby_Team4TeamName(unsigned int uIndex, bool bInterrogate, bool bHelp);
    static bool Lobby_Team4GetPlayerName(unsigned int uIndex, bool bInterrogate, bool bHelp);
    static bool Lobby_Team4GetPlayerLatency(unsigned int uIndex, bool bInterrogate, bool bHelp);
    static bool Lobby_Team4IsPlayerHost(unsigned int uIndex, bool bInterrogate, bool bHelp);
    static bool Lobby_Team4IsPlayerReady(unsigned int uIndex, bool bInterrogate, bool bHelp);
    static bool Lobby_CanSelectRole(bool bHelp);
    static bool Lobby_InvalidRoleSelection(bool bHelp);
    static bool Lobby_GetPlayerName(unsigned int uIndex, bool bInterrogate, bool bHelp);
    static bool Lobby_GetLocalPlayerIndex(bool bHelp);
    static bool PopulateMapDisplayName(unsigned int uElementIndex, bool bInterrogate, bool bHelp);
    static bool PopulateMapPreviewImage(unsigned int uElementIndex, bool bInterrogate, bool bHelp);
    static bool Filter_AddMapToRotation(bool bHelp);
    static bool Filter_RemoveMapFromRotation(unsigned int uElementIndex, bool bInterrogate, bool bHelp);
    static bool Filter_ClearMapRotation(bool bHelp);
    static bool Filter_IsEditingScoreLimitText(bool bHelp);
    static bool Filter_ConsumeScoreLimitText(bool bHelp);
    static bool Filter_PopulateScoreLimitText(unsigned int uIndex, bool bInterrogate, bool bHelp);
    static bool Filter_PopulateMapFilterName(unsigned int uIndex, bool bInterrogate, bool bHelp);
    static bool Filter_PopulateGameTypeFilterName(unsigned int uIndex, bool bInterrogate, bool bHelp);
    static bool Browse_Init(bool bHelp);
    static bool Browse_DeInit(bool bHelp);
    static bool Browse_EnterBrowse(bool bHelp);
    static bool Browse_NoResults(bool bHelp);
    static bool Browse_ExitBrowse(bool bHelp);
    static bool Browse_FindQuickMatch(bool bHelp);
    static bool Browse_DoListAction(bool bHelp);
    static bool Browse_IsRefreshing(bool bHelp);
    static bool Browse_ListDescription(unsigned int uGameIndex, bool bInterrogate, bool bHelp);
    static bool Browse_ListMapName(unsigned int uGameIndex, bool bInterrogate, bool bHelp);
    static bool Browse_ListGameType(unsigned int uGameIndex, bool bInterrogate, bool bHelp);
    static bool Browse_ListNumPlayers(unsigned int uGameIndex, bool bInterrogate, bool bHelp);
    static bool Browse_ListInLobby(unsigned int uGameIndex, bool bInterrogate, bool bHelp);
    static bool Browse_ListInProgress(unsigned int uGameIndex, bool bInterrogate, bool bHelp);
    static bool Browse_ListPing_A(unsigned int uGameIndex, bool bInterrogate, bool bHelp);
    static bool Browse_ListPing_B(unsigned int uGameIndex, bool bInterrogate, bool bHelp);
    static bool Browse_ListPing_C(unsigned int uGameIndex, bool bInterrogate, bool bHelp);
    static bool Browse_ListPing_D(unsigned int uGameIndex, bool bInterrogate, bool bHelp);
    static bool Browse_ListPing_E(unsigned int uGameIndex, bool bInterrogate, bool bHelp);
    static void LobbyEventCallback(ASURA_LOBBY_EVENT eCallback, const void *pParam);
    static void MatchmakingEventCallback(ASURA_MATCHMAKING_EVENT eCallback, const void *pParam);
    static bool AddMatchmakingOutput(unsigned int uOutput, ...);
    static int GetLatestLevelIndex();
    static bool s_bIsInitialised;
    static bool s_bQuitRequested;
    static bool s_bSetupComplete;
    static bool s_bReturningFromGame;
    static bool s_bConfirmMatch;
    static int s_aiLobbySearchFilters[5];
    static Sniper2_LobbySettings s_xLobbySettings;
    static int s_iWidenSearch;
    static bool s_bRequestLobbyEntry;
    static bool s_bPreviewImagesLoaded;
    static bool s_bMapIndexForFilterChanged;
    static int s_iMapIndexForFilter;
    static bool s_bGameTypeIndexForFilterChanged;
    static int s_iGameTypeIndexForFilter;
    static bool s_bGameTypeSettingsChanged;
    static bool s_bAllowJoinInProgress;
    static wchar_t m_awcScoreLimit[10];
    static bool s_bMapIndexForLobbyChanged;
    static int s_iMapIndexForLobby;
    static bool s_bGameTypeIndexForLobbyChanged;
    static int s_iGameTypeIndexForLobby;
    static bool s_bInBrowseFilterMenu;
    static int s_iServerTypeForSearch;
    static int s_iBrowseSelectedGame;
    static unsigned int *s_puGotPingTime;
    static short s_asPingThresholds[4];
    static wchar_t *s_awcMatchmakingOutput;
    static unsigned int s_uLastMatchmakingOutput;
    static unsigned int s_uNumMatchmakingOutput;
    static ASURA_MATCHMAKING_STATE s_eMatchmakingState;
    static ASURA_MATCHMAKING_STATE s_ePreviousMatchmakingState;
    static float s_fMatchmakingStateOutputDelay;
    static bool m_bFirstMatch;
    static float m_fMatchStartTime;
    static unsigned int s_uDedicatedMapHash;
    static bool s_bRequestLobbyAttributesUpdate;
    static float s_fLastLobbyAttributesUpdateTime;
};
// guess: Sniper2_Lobby_BinaryData: out-of-line functions in Sniper2_FrontEnd_Lobby.cpp (1)
class Sniper2_Lobby_BinaryData {
public:
    void Reset();
    static void SetDefaultTimeLimitSecs(unsigned int);
    static void SetDefaultScoreLimit(unsigned int);
    union {
        /* 0x0000 */ unsigned char m_aucBinaryData[32];
        struct {
            /* 0x0000 */ bool m_bDedicatedServer;
            /* 0x0001 */ bool m_bChallengeMode;
            /* 0x0002 */ bool m_bBulletDrop;
            /* 0x0003 */ bool m_bFriendlyFire;
            /* 0x0004 */ unsigned int m_uTimeLimitSecs;
            /* 0x0008 */ unsigned int m_uScoreLimit;
            /* 0x000C */ unsigned int m_uRespawnTimeSecs;
            /* 0x0010 */ float m_fMatchStartTime;
            /* 0x0014 */ unsigned int m_uWindStrength;
            /* 0x0018 */ unsigned int m_uDifficultyHash;
        };
    };
protected:
    static unsigned int s_uDefaultTimeLimitSecs;
    static unsigned int s_uDefaultScoreLimit;
};

class Sniper2_LobbySettings {
public:
    void Reset();
    // match: 0x01652020
    static void SetDefaultMaxPlayers(unsigned int uPlayers) { s_uDefaultMaxPlayers = uPlayers; }
    // match: 0x01652060
    static void SetDefaultGametype(unsigned char ucGameType) { s_ucDefaultGametype = ucGameType; }
    // match: 0x01662D30
    static unsigned char GetDefaultGametype() { return s_ucDefaultGametype; }
    /* 0x0000 */ unsigned int m_uMaxPlayers;
    /* 0x0004 */ unsigned int m_uPrivateSlots;
    /* 0x0008 */ unsigned char m_ucQuickmatch;
    /* 0x0009 */ unsigned char m_ucGametype;
    /* 0x000C */ unsigned int m_uMapHash;
    /* 0x0010 */ Sniper2_Lobby_BinaryData m_xBinaryData;
protected:
    static unsigned int s_uDefaultMaxPlayers;
    static unsigned char s_ucDefaultGametype;
};
// match: 0x017D9BD0
inline void Sniper2_FrontEnd_Lobby::Dedicated_ResetLobbySettings() { s_xLobbySettings.Reset(); }
// match: 0x017DA780
inline unsigned int Sniper2_FrontEnd_Lobby::Dedicated_GetMaxPlayers() { return s_xLobbySettings.m_uMaxPlayers; }
// match: 0x017DA7C0
inline unsigned int Sniper2_FrontEnd_Lobby::Dedicated_GetTimeLimitSecs() { return s_xLobbySettings.m_xBinaryData.m_uTimeLimitSecs; }
// match: 0x017DA800
inline unsigned int Sniper2_FrontEnd_Lobby::Dedicated_GetScoreLimit() { return s_xLobbySettings.m_xBinaryData.m_uScoreLimit; }
// guess: Sniper2_Lobby_Player_Data: read by 6 modules; narrowest common header (21 readers)

struct Sniper2_Lobby_Player_Data {
    /* 0x0000 */ char m_cReqPlayerSlot;
    /* 0x0001 */ char m_cPlayerLobbyStatus;
    /* 0x0002 */ char m_cLatestLevelIndex;
    /* 0x0003 */ char m_cKillCount;
    /* 0x0004 */ unsigned int m_uStat0;
    /* 0x0008 */ unsigned int m_uStat1;
    /* 0x000C */ unsigned int m_uStat2;
};
