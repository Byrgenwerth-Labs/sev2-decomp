#pragma once

class Asura_Lobby_Attributes;
class Asura_Lobby_HostScoreCalculator;
class Asura_Lobby_HostScoreCalculator_Item;
class Asura_Lobby_SearchCriterion;

// guess: ASURA_MATCHMAKING_EVENT: read by 24 modules; narrowest common header (24 readers)
// pdbx: 0xA725, 4 bytes
enum ASURA_MATCHMAKING_EVENT {
    ASURA_MATCHMAKING_EVENT_CHANGE_STATE = 0,
    ASURA_MATCHMAKING_EVENT_REDUCE_QUALITY = 1,
    ASURA_MATCHMAKING_EVENT_SEARCH_COMPLETE = 2,
    ASURA_MATCHMAKING_EVENT_START = 3,
};

// guess: ASURA_MATCHMAKING_STATE: read by 24 modules; narrowest common header (24 readers)
// pdbx: 0xF1AA, 4 bytes
enum ASURA_MATCHMAKING_STATE {
    ASURA_MATCHMAKING_STATE_NONE = 0,
    ASURA_MATCHMAKING_STATE_SEARCHING = 1,
    ASURA_MATCHMAKING_STATE_CONNECTING = 2,
    ASURA_MATCHMAKING_STATE_HOSTING = 3,
    ASURA_MATCHMAKING_STATE_CHOOSING = 4,
    ASURA_MATCHMAKING_STATE_PROMPTING_TO_CREATE = 5,
    ASURA_MATCHMAKING_STATE_WAITING_TO_SEARCH = 6,
    ASURA_MATCHMAKING_STATE_CREATING = 7,
    ASURA_MATCHMAKING_STATE_WAITING = 8,
    ASURA_MATCHMAKING_STATE_FINISHED = 9,
    ASURA_MATCHMAKING_STATE_ERROR = 10,
};

// pdbx: 0xF1C7, 4 bytes
struct Asura_Matchmaking_States {
    // match: 0x010B9B90
    Asura_Matchmaking_States(ASURA_MATCHMAKING_STATE eState, ASURA_MATCHMAKING_STATE ePreviousState)
        : m_eState(eState), m_ePreviousState(ePreviousState)
    {}
    union {
        /* 0x0000 */ unsigned int uStates;
        struct {
            /* 0x0000:0 */ ASURA_MATCHMAKING_STATE m_eState : 16;
            /* 0x0000:16 */ ASURA_MATCHMAKING_STATE m_ePreviousState : 16;
        };
    };
};

// pdbx: 0xF1EB, 1 bytes
class Asura_Matchmaking_System {
public:
    static void Initialise(Asura_Lobby_HostScoreCalculator_Item **ppxHostCalculatorItems);
    static void AddConsoleCmdsAndVars();
    static void Update();
    static void UpdateDebugOutput();
    static void Shutdown();
    // match: 0x0109CFF0
    static bool IsIdle() { return s_eMatchmakingState == ASURA_MATCHMAKING_STATE_NONE; }
    // match: 0x01661E50
    static bool IsInitialised() { return s_bInitialised; }
    // match: 0x0109D030
    static bool IsFinished() { return s_eMatchmakingState == ASURA_MATCHMAKING_STATE_FINISHED; }
    // match: 0x0109CF70
    static bool IsActive() { return !IsIdle() && !IsFinished(); }
    // match: 0x010BB7B0
    static bool HasErrorOccurred() { return s_eMatchmakingState == ASURA_MATCHMAKING_STATE_ERROR; }
    // match: 0x010BC810
    static bool ShouldPromptToCreateGame() { return s_eMatchmakingState == ASURA_MATCHMAKING_STATE_PROMPTING_TO_CREATE; }
    static bool IsWaitingForPlayers();
    static unsigned int GetNumPlayersBeingWaitedFor();
    static float GetCurrentMatchQualityThreshold();
    static void Start();
    static void Cancel();
    static void ForceGameStart();
    static bool AcceptCreateGamePrompt();
    static bool DeclineCreateGamePrompt();
    static float GetMatchQuality(const Asura_Lobby_Attributes &);
    static int GetLobbyAverageSkill(const Asura_Lobby_Attributes &);
    static void SetForceHost(bool);
    // match: 0x010BA1D0
    static bool GetForceHost() { return s_bForceHost; }
    static void SetMinAndMaxPlayers(unsigned int uMinPlayers, unsigned int uMaxPlayers);
    static void SetInitialMatchQualityThreshold(float fInitialMatchThreshold);
    static void SetMatchQualityThresholdIncrement(float fMatchThresholdIncrement);
    static void SetMinAllowedMatchQuality(float fMinMQ);
    static void SetMQForWorstSkillMatch(float fMQForWorstSkillMatch);
    static void SetSkillThreshold(unsigned int uIndex, unsigned int uNewThreshold);
    static void SetSearchResultsStaleTime(unsigned int uStaleTimeInMSecs);
    static void SetTimeBetweenSearches(float fTimeBetweenSearches);
    static void SetTimeBetweenSearchesWhenHostingAlone(float fTimeBetweenSearches);
    static void SetTimeBetweenSearchesWhenHostingWithOthers(float fTimeBetweenSearches);
    static void SetTimeBetweenHostingPrompts(float fTimeBetweenHostingPrompts);
    static void SetMaxPlayersWaitTime(float fMaxPlayersTime);
    static void SetLerpToMinPlayersTime(float fLerpToMinPlayersTime);
    static void SetPlayerJoinedPauseTime(float fPlayerJoinedPauseTime);
    static void SetPingScaleUnknown(float fPingScaleUnknown);
    static void SetPingScaleFailed(float fPingScaleFailed);
    static void SetPingScaleError(float fPingScaleError);
    static void SetPingCutoffs(float fBest, float fWorst);
    static void SetHostScoreInitialThreshold(int iHostScoreInitialThreshold);
    static void SetHostScoreThresholdIncrement(int iHostScoreThresholdIncrement);
    static void SetMinSearchResults(unsigned int uMinSearchResults);
    static unsigned int GetMinPlayers();
    static unsigned int GetMaxPlayers();
    static float GetInitialMatchQualityThreshold();
    static float GetMatchQualityThresholdIncrement();
    static unsigned int GetSkillThreshold(unsigned int uIndex);
    static unsigned int GetSearchResultsStaleTime();
    static float GetTimeBetweenSearches();
    static float GetTimeBetweenSearchesWhenHostingAlone();
    static float GetTimeBetweenSearchesWhenHostingWithOthers();
    static float GetMaxPlayersWaitTime();
    static float GetLerpToMinPlayersTime();
    static float GetPlayerJoinedPauseTime();
    static float GetPingScaleUnknown();
    static float GetPingScaleFailed();
    static float GetPingCutoffBest();
    static float GetPingCutoffWorst();
    static int GetHostScoreInitialThreshold();
    static int GetHostScoreThresholdIncrement();
    // match: 0x016600E0
    static void SetProjectCallback(void (__cdecl *pfnCallback)(ASURA_MATCHMAKING_EVENT, const void *)) { s_pfnProjectCallback = pfnCallback; }
    static void SetAsuraCallback(void (__cdecl *)(ASURA_MATCHMAKING_EVENT, const void *));
    static void NotifyEvents(ASURA_MATCHMAKING_EVENT eEvent, const void *pParam);
private:
    static bool ConsoleCmd_BeginAutomatch(bool bHelp);
    static bool ConsoleCmd_CancelAutomatch(bool bHelp);
    static bool ConsoleCmd_ForceAutomatchStart(bool bHelp);
    static bool ConsoleCmd_IsAutomatchActive(bool bHelp);
    static bool ConsoleCmd_IsAutomatchComplete(bool bHelp);
    static bool ConsoleCmd_HasAutomatchErrorOccured(bool bHelp);
    static bool ConsoleCmd_ShouldPromptToCreateGame(bool bHelp);
    static bool ConsoleCmd_AcceptCreateGamePrompt(bool bHelp);
    static bool ConsoleCmd_DeclineCreateGamePrompt(bool bHelp);
    static bool ConsoleCmd_PrintAutomatchStatus(unsigned int uIndex, bool bInterrogate, bool bHelp);
    static bool Project_PrintAutomatchStatusToConsole(unsigned int uIndex);
    static void ChangeState(ASURA_MATCHMAKING_STATE eState);
    static void EnterState_Searching();
    static void ExecuteState_Searching();
    static void EnterState_Connecting();
    static void ExecuteState_Connecting();
    static void EnterState_Hosting();
    static void ExecuteState_Hosting();
    static void EnterState_Choosing();
    static void ExecuteState_Choosing();
    static void EnterState_PromptingToCreate();
    static void ExecuteState_PromptingToCreate();
    static void EnterState_WaitingToSearch();
    static void ExecuteState_WaitingToSearch();
    static void EnterState_Creating();
    static void ExecuteState_Creating();
    static void EnterState_Waiting();
    static void ExecuteState_Waiting();
    static void EnterState_Finished();
    static void UpdatePlayerCounts();
    static void PerformSearch();
    static unsigned int PickBestLobby();
    static float ComputeMatchQuality(unsigned int uLobbyIndex);
    static float ComputeMatchQuality(const Asura_Lobby_Attributes &xAttributes);
    static float GetMatchQualityScale(short sPing);
    static bool TimeLimitExpired(unsigned int uStartTime, unsigned int uTimeLimit);
    static void ReduceMatchQualityThreshold();
    static unsigned int GetSufficientPlayers();
    static bool LobbyHasSufficientPlayers();
    static void ResetThresholds();
    static void NotifyEvents_Internal(ASURA_MATCHMAKING_EVENT eEvent, const void *pParam, bool bInternal);
    static void Project_SetSearchFilters(unsigned int uSkillThreshold, Asura_Lobby_SearchCriterion *axFilters, unsigned int &uNumFilters);
    static int Project_GetLobbySkill(const Asura_Lobby_Attributes &xAttributes);
    static void Project_CreateLobby();
    static float Project_GetMatchQualityScale(const Asura_Lobby_Attributes &xAttributes);
    static bool s_bInitialised;
    static bool s_bShowDebugOutput;
    static ASURA_MATCHMAKING_STATE s_eMatchmakingState;
    static ASURA_MATCHMAKING_STATE s_ePreviousMatchmakingState;
    static Asura_Lobby_HostScoreCalculator *s_pxHostCalculator;
    static unsigned int s_uSkillThreshold;
    static unsigned int s_uCurrentSkillthresholdIndex;
    static unsigned int s_uBestLobby;
    static float s_fHostingAttemptTime;
    static float s_fStateTimer;
    static float s_fConsiderHostingTimer;
    static unsigned int s_uPrevNumPlayers;
    static float s_fTimeSinceAnyoneJoined;
    static unsigned int s_uSearchResultsTimestamp;
    static float s_fMatchQualityThreshold;
    static int s_iHostScoreThreshold;
    static bool *s_pbLobbyAttempted;
    static bool s_bConnectingStateHasJoinedLobby;
    static bool s_bPromptToCreateAccepted;
    static bool s_bPromptToCreateDeclined;
    static Asura_Lobby_HostScoreCalculator_Item *s_apxHostCalculatorItems[2];
    static unsigned int s_uNumHostScoreItems;
    static bool s_bForceHost;
    static unsigned int s_uMinPlayers;
    static unsigned int s_uMaxPlayers;
    static float s_fInitialMatchQualityThreshold;
    static float s_fMatchQualityThresholdIncrement;
    static float s_fMinMQ;
    static float s_fMQForWorstSkillMatch;
    static unsigned int s_auSkillThresholds[1];
    static unsigned int s_uSearchResultsStaleTime;
    static float s_fTimeBetweenSearches;
    static float s_fTimeBetweenSearchesWhenHostingAlone;
    static float s_fTimeBetweenSearchesWhenHostingWithOthers;
    static float s_fTimeBetweenHostingPrompts;
    static float s_fMaxPlayersTime;
    static float s_fLerpToMinPlayersTime;
    static float s_fPlayerJoinedPauseTime;
    static float s_fPingScaleUnknown;
    static float s_fPingScaleFailed;
    static float s_fPingScaleError;
    static float s_fPingCutoffBest;
    static float s_fPingCutoffWorst;
    static int s_iHostScoreInitialThreshold;
    static int s_iHostScoreThresholdIncrement;
    static unsigned int s_uMinSearchResults;
    static void (__cdecl *s_pfnProjectCallback)(ASURA_MATCHMAKING_EVENT, const void *);
    static void (__cdecl *s_pfnAsuraCallback)(ASURA_MATCHMAKING_EVENT, const void *);
};
