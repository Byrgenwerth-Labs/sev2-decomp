#include "Network/Online/Asura_Matchmaking_System.h"
#include "Network/Online/Asura_Lobby.h"
#include "Core/Asura_Time_System.h"
#include "Core/Asura_Timers.h"
#include "Core/Asura_PrimeSearch.h"
#include "Debugging/Asura_DebugText.h"
#include "Debugging/Asura_Logfile.h"
#include "Interface/Asura_CommandConsole.h"
static const unsigned int uASURA_MATCHMAKING_NUM_DEFAULT_HOSTSCORE_ITEMS = 1u;
static const unsigned int uASURA_MATCHMAKING_NUM_SKILLTHRESHOLDS = 1u;
#define ASURA_LOBBY_MAX_SEARCH_RESULTS 100
#define ASURA_LOBBY_MAX_SEARCH_CRITERIA 7
// data: 0x01BCF458
bool Asura_Matchmaking_System::s_bInitialised = false;
// data: 0x01BCF460
bool Asura_Matchmaking_System::s_bShowDebugOutput = false;
// data: 0x01BCF45C
ASURA_MATCHMAKING_STATE Asura_Matchmaking_System::s_eMatchmakingState = ASURA_MATCHMAKING_STATE_NONE;
// data: 0x01BCF450
ASURA_MATCHMAKING_STATE Asura_Matchmaking_System::s_ePreviousMatchmakingState = ASURA_MATCHMAKING_STATE_NONE;
// data: 0x01BCF44C
Asura_Lobby_HostScoreCalculator *Asura_Matchmaking_System::s_pxHostCalculator = NULL;
// data: 0x01BCF448
unsigned int Asura_Matchmaking_System::s_uSkillThreshold = 0u;
// data: 0x01BCF444
unsigned int Asura_Matchmaking_System::s_uCurrentSkillthresholdIndex = 0u;
// data: 0x01BCF440
unsigned int Asura_Matchmaking_System::s_uBestLobby = 0u;
// data: 0x01BCF43C
float Asura_Matchmaking_System::s_fHostingAttemptTime = 0.0f;
// data: 0x01BCF438
float Asura_Matchmaking_System::s_fStateTimer = 0.0f;
// data: 0x01BCF434
float Asura_Matchmaking_System::s_fConsiderHostingTimer = 0.0f;
// data: 0x01BCF430
unsigned int Asura_Matchmaking_System::s_uPrevNumPlayers = 0u;
// data: 0x01BCF42C
float Asura_Matchmaking_System::s_fTimeSinceAnyoneJoined = 0.0f;
// data: 0x01BCF428
unsigned int Asura_Matchmaking_System::s_uSearchResultsTimestamp = 0u;
// data: 0x01BCF454
float Asura_Matchmaking_System::s_fMatchQualityThreshold = 0.0f;
// data: 0x01BCF424
int Asura_Matchmaking_System::s_iHostScoreThreshold = 0;
// data: 0x01BCF420
bool *Asura_Matchmaking_System::s_pbLobbyAttempted = NULL;
// data: 0x01BCF41E
bool Asura_Matchmaking_System::s_bConnectingStateHasJoinedLobby = false;
// data: 0x01BCF41D
bool Asura_Matchmaking_System::s_bPromptToCreateAccepted = false;
// data: 0x01BCF41C
bool Asura_Matchmaking_System::s_bPromptToCreateDeclined = false;
// data: 0x01BCF414
Asura_Lobby_HostScoreCalculator_Item *Asura_Matchmaking_System::s_apxHostCalculatorItems[2] = { NULL, NULL };
// data: 0x01BCF410
unsigned int Asura_Matchmaking_System::s_uNumHostScoreItems = 0u;
// data: 0x01BCF41F
bool Asura_Matchmaking_System::s_bForceHost = false;
// data: 0x01A2F800
unsigned int Asura_Matchmaking_System::s_uMinPlayers = 6u;
// data: 0x01A2F804
unsigned int Asura_Matchmaking_System::s_uMaxPlayers = 12u;
// data: 0x01A2F808
float Asura_Matchmaking_System::s_fInitialMatchQualityThreshold = 0.9f;
// data: 0x01A2F80C
float Asura_Matchmaking_System::s_fMatchQualityThresholdIncrement = 0.15f;
// data: 0x01BCF464
float Asura_Matchmaking_System::s_fMinMQ = 0.0f;
// data: 0x01A2F810
float Asura_Matchmaking_System::s_fMQForWorstSkillMatch = 0.4f;
// data: 0x01A2F820
unsigned int Asura_Matchmaking_System::s_auSkillThresholds[1] = { 9999u };
// data: 0x01A2F824
unsigned int Asura_Matchmaking_System::s_uSearchResultsStaleTime = 10000u;
// data: 0x01A2F828
float Asura_Matchmaking_System::s_fTimeBetweenSearches = 30.0f;
// data: 0x01A2F82C
float Asura_Matchmaking_System::s_fTimeBetweenSearchesWhenHostingAlone = 60.0f;
// data: 0x01A2F830
float Asura_Matchmaking_System::s_fTimeBetweenSearchesWhenHostingWithOthers = 300.0f;
// data: 0x01A2F834
float Asura_Matchmaking_System::s_fTimeBetweenHostingPrompts = 30.0f;
// data: 0x01A2F838
float Asura_Matchmaking_System::s_fMaxPlayersTime = 60.0f;
// data: 0x01A2F83C
float Asura_Matchmaking_System::s_fLerpToMinPlayersTime = 30.0f;
// data: 0x01A2F840
float Asura_Matchmaking_System::s_fPlayerJoinedPauseTime = 5.0f;
// data: 0x01A2F844
float Asura_Matchmaking_System::s_fPingScaleUnknown = 0.8f;
// data: 0x01A2F848
float Asura_Matchmaking_System::s_fPingScaleFailed = 0.8f;
// data: 0x01BCF468
float Asura_Matchmaking_System::s_fPingScaleError = 0.0f;
// data: 0x01A2F84C
float Asura_Matchmaking_System::s_fPingCutoffBest = 50.0f;
// data: 0x01A2F850
float Asura_Matchmaking_System::s_fPingCutoffWorst = 250.0f;
// data: 0x01A2F814
int Asura_Matchmaking_System::s_iHostScoreInitialThreshold = 8;
// data: 0x01A2F818
int Asura_Matchmaking_System::s_iHostScoreThresholdIncrement = 3;
// data: 0x01A2F81C
unsigned int Asura_Matchmaking_System::s_uMinSearchResults = 20u;
// data: 0x01BCF46C
void (__cdecl *Asura_Matchmaking_System::s_pfnProjectCallback)(ASURA_MATCHMAKING_EVENT, const void *) = NULL;
// data: 0x01BCF470
void (__cdecl *Asura_Matchmaking_System::s_pfnAsuraCallback)(ASURA_MATCHMAKING_EVENT, const void *) = NULL;
// match: 0x010B96B0
static const char *MatchmakingStateToString(ASURA_MATCHMAKING_STATE eState)
{
    switch (eState) {
    case ASURA_MATCHMAKING_STATE_NONE: return "None";
    case ASURA_MATCHMAKING_STATE_SEARCHING: return "Searching";
    case ASURA_MATCHMAKING_STATE_CONNECTING: return "Connecting";
    case ASURA_MATCHMAKING_STATE_HOSTING: return "Hosting";
    case ASURA_MATCHMAKING_STATE_CHOOSING: return "Choosing";
    case ASURA_MATCHMAKING_STATE_PROMPTING_TO_CREATE: return "Prompting to Create";
    case ASURA_MATCHMAKING_STATE_WAITING_TO_SEARCH: return "Waiting to Search";
    case ASURA_MATCHMAKING_STATE_CREATING: return "Creating";
    case ASURA_MATCHMAKING_STATE_WAITING: return "Waiting";
    case ASURA_MATCHMAKING_STATE_FINISHED: return "Finished";
    case ASURA_MATCHMAKING_STATE_ERROR: return "Error";
    default: return "Unknown";
    }
}

// match: 0x010B88C0
void Asura_Matchmaking_System::Initialise(Asura_Lobby_HostScoreCalculator_Item **ppxHostCalculatorItems)
{
    ASURA_ASSERT(!s_bInitialised, "already initialised?");
    Asura_Matchmaking_System::s_bInitialised = true;
    Asura_Matchmaking_System::s_eMatchmakingState = ASURA_MATCHMAKING_STATE_NONE;
    if (ppxHostCalculatorItems == NULL) {




        ASURA_ASSERT(!s_uNumHostScoreItems, "already setup default host migration settings");
        Asura_Matchmaking_System::s_apxHostCalculatorItems[Asura_Matchmaking_System::s_uNumHostScoreItems++] = new Asura_Lobby_HostScoreCalculator_Item_Completion;
        ASURA_ASSERT(uASURA_MATCHMAKING_NUM_DEFAULT_HOSTSCORE_ITEMS == s_uNumHostScoreItems, "constant needs updating");
        ppxHostCalculatorItems = Asura_Matchmaking_System::s_apxHostCalculatorItems;
    }
    Asura_Matchmaking_System::s_pxHostCalculator = new Asura_Lobby_HostScoreCalculator(ppxHostCalculatorItems);
    Asura_Matchmaking_System::s_uBestLobby = 100u;
    Asura_Matchmaking_System::s_fHostingAttemptTime = 0.0f;
    Asura_Matchmaking_System::s_uPrevNumPlayers = 0u;
    Asura_Matchmaking_System::s_fTimeSinceAnyoneJoined = 0.0f;
    Asura_Matchmaking_System::s_fStateTimer = 0.0f;
    Asura_Matchmaking_System::s_uSearchResultsTimestamp = 0u;
    Asura_Matchmaking_System::s_fMatchQualityThreshold = Asura_Matchmaking_System::s_fInitialMatchQualityThreshold;
    Asura_Matchmaking_System::s_iHostScoreThreshold = Asura_Matchmaking_System::s_iHostScoreInitialThreshold;

    ASURA_ASSERT(!s_pbLobbyAttempted, "memory leak?");
    Asura_Matchmaking_System::s_pbLobbyAttempted = new bool[100u];
    Asura_Matchmaking_System::s_bConnectingStateHasJoinedLobby = false;

    Asura_Matchmaking_System::AddConsoleCmdsAndVars();
}
// match: 0x010B8C60
void Asura_Matchmaking_System::AddConsoleCmdsAndVars()
{
    if (!Asura_CommandConsole::CmdExists(L"Network.Matchmaking.BeginAutomatch")) {
        Asura_CommandConsole::AddCmd(L"Network.Matchmaking.BeginAutomatch", Asura_Matchmaking_System::ConsoleCmd_BeginAutomatch);
        Asura_CommandConsole::AddCmd(L"Network.Matchmaking.CancelAutomatch", Asura_Matchmaking_System::ConsoleCmd_CancelAutomatch);
        Asura_CommandConsole::AddCmd(L"Network.Matchmaking.ForceAutomatchStart", Asura_Matchmaking_System::ConsoleCmd_ForceAutomatchStart);
        Asura_CommandConsole::AddCmd(L"Network.Matchmaking.PrintAutomatchStatus", Asura_Matchmaking_System::ConsoleCmd_PrintAutomatchStatus);
        Asura_CommandConsole::AddCmd(L"Network.Matchmaking.AutomatchActive", Asura_Matchmaking_System::ConsoleCmd_IsAutomatchActive);
        Asura_CommandConsole::AddCmd(L"Network.Matchmaking.AutomatchComplete", Asura_Matchmaking_System::ConsoleCmd_IsAutomatchComplete);
        Asura_CommandConsole::AddCmd(L"Network.Matchmaking.ErrorOccured", Asura_Matchmaking_System::ConsoleCmd_HasAutomatchErrorOccured);
        Asura_CommandConsole::AddCmd(L"Network.Matchmaking.ShouldPromptToCreate", Asura_Matchmaking_System::ConsoleCmd_ShouldPromptToCreateGame);
        Asura_CommandConsole::AddCmd(L"Network.Matchmaking.AcceptCreateGame", Asura_Matchmaking_System::ConsoleCmd_AcceptCreateGamePrompt);
        Asura_CommandConsole::AddCmd(L"Network.Matchmaking.DeclineCreateGame", Asura_Matchmaking_System::ConsoleCmd_DeclineCreateGamePrompt);

        Asura_CommandConsole::AddVar(L"Network.Matchmaking.ShowDebug", &Asura_Matchmaking_System::s_bShowDebugOutput);

    }
}


// match: 0x010B8DC0
void Asura_Matchmaking_System::Shutdown()
{
    Asura_Matchmaking_System::s_eMatchmakingState = ASURA_MATCHMAKING_STATE_NONE;
    delete[] Asura_Matchmaking_System::s_pbLobbyAttempted;
    Asura_Matchmaking_System::s_pbLobbyAttempted = NULL;
    delete Asura_Matchmaking_System::s_pxHostCalculator;
    Asura_Matchmaking_System::s_pxHostCalculator = NULL;
    Asura_Matchmaking_System::s_bInitialised = false;
    while (Asura_Matchmaking_System::s_uNumHostScoreItems != 0u) {
        const unsigned int uIndex = --Asura_Matchmaking_System::s_uNumHostScoreItems;
        delete Asura_Matchmaking_System::s_apxHostCalculatorItems[uIndex];
        Asura_Matchmaking_System::s_apxHostCalculatorItems[uIndex] = NULL;
    }
}



// match: 0x010B8F60
void Asura_Matchmaking_System::Start()
{











    ASURA_ASSERT(Asura_Lobby_System::GetState() != ASURA_LOBBY_STATE_TERMINATING, "Must wait for lobby to terminate before starting matchmaking - crash likely.");

    ASURA_ASSERT(s_bInitialised && (IsIdle() || IsFinished()), "can't start");
    if (Asura_Matchmaking_System::s_bInitialised && (Asura_Matchmaking_System::IsIdle() || Asura_Matchmaking_System::IsFinished())) {
        Asura_Matchmaking_System::NotifyEvents_Internal(ASURA_MATCHMAKING_EVENT_START, NULL, true);
        Asura_Matchmaking_System::ChangeState(ASURA_MATCHMAKING_STATE_SEARCHING);
        Asura_Matchmaking_System::s_fConsiderHostingTimer = 0.0f;
    }
}


// match: 0x010B90E0
void Asura_Matchmaking_System::Cancel()
{
    if (Asura_Matchmaking_System::s_bInitialised) {
        Asura_Lobby_System::LeaveLobby(27);
        Asura_Lobby_System::CancelSearch();
        if (Asura_Matchmaking_System::s_eMatchmakingState != ASURA_MATCHMAKING_STATE_NONE) {
            Asura_Matchmaking_System::ChangeState(ASURA_MATCHMAKING_STATE_NONE);
        }











        Asura_Matchmaking_System::ResetThresholds();
    }
}





// match: 0x010B9160
void Asura_Matchmaking_System::Update()
{
    ASURA_ASSERT(s_bInitialised, "not intialised");
    Asura_Matchmaking_System::s_fStateTimer += Asura_Timers::GetFrameTime();
    Asura_Matchmaking_System::s_fHostingAttemptTime += Asura_Timers::GetFrameTime();
    Asura_Matchmaking_System::s_fTimeSinceAnyoneJoined += Asura_Timers::GetFrameTime();
    Asura_Matchmaking_System::s_fConsiderHostingTimer += Asura_Timers::GetFrameTime();
    Asura_Matchmaking_System::UpdatePlayerCounts();
    switch (Asura_Matchmaking_System::s_eMatchmakingState) {
    case ASURA_MATCHMAKING_STATE_NONE:
    {
        break;
    }
    case ASURA_MATCHMAKING_STATE_SEARCHING:
    {
        Asura_Matchmaking_System::ExecuteState_Searching();
        break;
    }
    case ASURA_MATCHMAKING_STATE_CONNECTING:
    {
        Asura_Matchmaking_System::ExecuteState_Connecting();
        break;
    }
    case ASURA_MATCHMAKING_STATE_HOSTING:
    {
        Asura_Matchmaking_System::ExecuteState_Hosting();
        break;
    }
    case ASURA_MATCHMAKING_STATE_CHOOSING:
    {
        Asura_Matchmaking_System::ExecuteState_Choosing();
        break;
    }
    case ASURA_MATCHMAKING_STATE_PROMPTING_TO_CREATE:
    {
        Asura_Matchmaking_System::ExecuteState_PromptingToCreate();
        break;
    }
    case ASURA_MATCHMAKING_STATE_WAITING_TO_SEARCH:
    {
        Asura_Matchmaking_System::ExecuteState_WaitingToSearch();
        break;
    }
    case ASURA_MATCHMAKING_STATE_CREATING:
    {
        Asura_Matchmaking_System::ExecuteState_Creating();
        break;
    }
    case ASURA_MATCHMAKING_STATE_WAITING:
    {
        Asura_Matchmaking_System::ExecuteState_Waiting();
        break;
    }
    case ASURA_MATCHMAKING_STATE_FINISHED:
    case ASURA_MATCHMAKING_STATE_ERROR:
    {
        break;
    }
    default:
    {





        ASURA_ASSERT(false, "unhandled state");
        break;
    }
    }
    Asura_Matchmaking_System::UpdateDebugOutput();
}

// match: 0x010B9380
void Asura_Matchmaking_System::UpdateDebugOutput()
{
    if (Asura_Matchmaking_System::s_bInitialised && Asura_Matchmaking_System::s_bShowDebugOutput) {
        unsigned int uX = 5u;
        unsigned int uY = 9u;
        Asura_DebugText::AddTextBlock(uX, uY++, 0xFFFFFFFFu, 0, "Matchmaking State: %s (%.2fs)", MatchmakingStateToString(Asura_Matchmaking_System::s_eMatchmakingState), Asura_Matchmaking_System::s_fStateTimer);
        uY++;
        Asura_DebugText::AddTextBlock(uX, uY++, 0xFFFFFFFFu, 0, "Skill Threshold: %d", Asura_Matchmaking_System::s_uSkillThreshold);
        Asura_DebugText::AddTextBlock(uX, uY++, 0xFFFFFFFFu, 0, "Match Quality Threshold: %.2f", Asura_Matchmaking_System::s_fMatchQualityThreshold);
        Asura_DebugText::AddTextBlock(uX, uY++, 0xFFFFFFFFu, 0, "Host Score Threshold: %d", Asura_Matchmaking_System::s_iHostScoreThreshold);
        uY++;
        if (Asura_Matchmaking_System::s_pxHostCalculator != NULL) {
            Asura_Matchmaking_System::s_pxHostCalculator->UpdateDebugOutput(uX, uY);
        }
        uY++;
        Asura_DebugText::AddTextBlock(uX, uY++, 0xFFFFFFFFu, 0, "Time since anyone joined: %.2fs", Asura_Matchmaking_System::s_fTimeSinceAnyoneJoined);
        Asura_DebugText::AddTextBlock(uX, uY++, 0xFFFFFFFFu, 0, "Hosting Attempt Time: %.2fs", Asura_Matchmaking_System::s_fHostingAttemptTime);
        uY++;
        Asura_DebugText::AddTextBlock(uX, uY++, 0xFFFFFFFFu, 0, "Search Results Timestamp age: %dms", Asura_Timers::GetMSecsSinceStart() - Asura_Matchmaking_System::s_uSearchResultsTimestamp);
    }
}









// match: 0x010B97B0
void Asura_Matchmaking_System::UpdatePlayerCounts()
{
    if (Asura_Lobby_System::IsHost()) {
        unsigned int uWaitingForPlayers = 0u;
        const Asura_Lobby *pxLobby = Asura_Lobby_System::GetLobby();
        if (pxLobby != NULL) {
            const unsigned int uNumPlayers = pxLobby->GetNumPlayers();
            const unsigned int uSufficientPlayers = Asura_Matchmaking_System::GetSufficientPlayers();
            if (uNumPlayers < uSufficientPlayers) {
                uWaitingForPlayers = uSufficientPlayers - uNumPlayers;
            }
            if (uNumPlayers > Asura_Matchmaking_System::s_uPrevNumPlayers) {
                Asura_Matchmaking_System::s_fTimeSinceAnyoneJoined = 0.0f;
            }
            Asura_Matchmaking_System::s_uPrevNumPlayers = uNumPlayers;
        }
        Asura_Lobby_System::SetNumPlayersBeingWaitedFor(uWaitingForPlayers);
    }
}







// match: 0x010B9880
void Asura_Matchmaking_System::ChangeState(ASURA_MATCHMAKING_STATE eState)
{
    ASURA_ASSERT(s_bInitialised, "not intialised");
    if (eState == Asura_Matchmaking_System::s_eMatchmakingState) {


        ASURA_ASSERT(false, "can't change to same state");
        return;
    }
    ASURA_OUTPUT_TO_DEBUGGER("%S MATCHMAKING: ", Asura_Time_System::GetCurrentTimeString(true));
    ASURA_OUTPUT_TO_DEBUGGER("state = %s\n", MatchmakingStateToString(eState));
    Asura_Matchmaking_System::s_ePreviousMatchmakingState = Asura_Matchmaking_System::s_eMatchmakingState;
    Asura_Matchmaking_System::s_eMatchmakingState = eState;
    switch (Asura_Matchmaking_System::s_eMatchmakingState) {
    case ASURA_MATCHMAKING_STATE_NONE:
    case ASURA_MATCHMAKING_STATE_ERROR:
    {
        break;
    }
    case ASURA_MATCHMAKING_STATE_SEARCHING:
    {
        Asura_Matchmaking_System::EnterState_Searching();
        break;
    }
    case ASURA_MATCHMAKING_STATE_CONNECTING:
    {
        Asura_Matchmaking_System::EnterState_Connecting();
        break;
    }
    case ASURA_MATCHMAKING_STATE_HOSTING:
    {
        Asura_Matchmaking_System::EnterState_Hosting();
        break;
    }
    case ASURA_MATCHMAKING_STATE_CHOOSING:
    {
        Asura_Matchmaking_System::EnterState_Choosing();
        break;
    }
    case ASURA_MATCHMAKING_STATE_PROMPTING_TO_CREATE:
    {
        Asura_Matchmaking_System::EnterState_PromptingToCreate();
        break;
    }
    case ASURA_MATCHMAKING_STATE_WAITING_TO_SEARCH:
    {
        Asura_Matchmaking_System::EnterState_WaitingToSearch();
        break;
    }
    case ASURA_MATCHMAKING_STATE_CREATING:
    {
        Asura_Matchmaking_System::EnterState_Creating();
        break;
    }
    case ASURA_MATCHMAKING_STATE_WAITING:
    {
        Asura_Matchmaking_System::EnterState_Waiting();
        break;
    }
    case ASURA_MATCHMAKING_STATE_FINISHED:
    {
        Asura_Matchmaking_System::EnterState_Finished();
        break;
    }
    default:
    {



        ASURA_ASSERT(false, "unhandled state");
        break;
    }
    }
    Asura_Matchmaking_States xStates(Asura_Matchmaking_System::s_eMatchmakingState, Asura_Matchmaking_System::s_ePreviousMatchmakingState);
    Asura_Matchmaking_System::NotifyEvents_Internal(ASURA_MATCHMAKING_EVENT_CHANGE_STATE, &xStates, true);
    Asura_Matchmaking_System::s_fStateTimer = 0.0f;
}



// match: 0x010B9C10
void Asura_Matchmaking_System::EnterState_Searching()
{
    ASURA_ASSERT(s_bInitialised, "not intialised");
    for (unsigned int u = 0u; u < 100u; u++) {
        Asura_Matchmaking_System::s_pbLobbyAttempted[u] = false;
    }
    Asura_Matchmaking_System::s_uCurrentSkillthresholdIndex = Asura_Lobby_System::IsUsingRankedLobbies() ? 0u : (uASURA_MATCHMAKING_NUM_SKILLTHRESHOLDS - 1u);
    Asura_Matchmaking_System::s_uSkillThreshold = Asura_Matchmaking_System::s_auSkillThresholds[Asura_Matchmaking_System::s_uCurrentSkillthresholdIndex];
    Asura_Matchmaking_System::PerformSearch();
}





// match: 0x010B9D20
// stop: byte-exact; relocation CRC differs on internal $LN label numbering
void Asura_Matchmaking_System::ExecuteState_Searching()
{
    if (Asura_Lobby_System::GetSearchState() == ASURA_LOBBY_SEARCHSTATE_SEARCH_COMPLETE) {
        Asura_Matchmaking_System::s_uSearchResultsTimestamp = Asura_Timers::GetMSecsSinceStart();
        ASURA_OUTPUT_TO_DEBUGGER("%S MATCHMAKING: ", Asura_Time_System::GetCurrentTimeString(true));
        ASURA_OUTPUT_TO_DEBUGGER("Got %u search results\n", Asura_Lobby_System::GetNumSearchResults());
        if (Asura_Matchmaking_System::s_uCurrentSkillthresholdIndex + 1 < 1u) {
            if (Asura_Lobby_System::GetNumSearchResults() < Asura_Matchmaking_System::s_uMinSearchResults) {
                if (Asura_Matchmaking_System::s_auSkillThresholds[Asura_Matchmaking_System::s_uCurrentSkillthresholdIndex] < Asura_Matchmaking_System::s_auSkillThresholds[Asura_Matchmaking_System::s_uCurrentSkillthresholdIndex + 1]) {
                    Asura_Matchmaking_System::s_uSkillThreshold = Asura_Matchmaking_System::s_auSkillThresholds[++Asura_Matchmaking_System::s_uCurrentSkillthresholdIndex];
                    Asura_Matchmaking_System::PerformSearch();
                    return;
                }
            }
        }
        const unsigned int uNumResults = Asura_Lobby_System::GetNumSearchResults();
        Asura_Matchmaking_System::NotifyEvents_Internal(ASURA_MATCHMAKING_EVENT_SEARCH_COMPLETE, &uNumResults, true);
        Asura_Matchmaking_System::ChangeState(ASURA_MATCHMAKING_STATE_CHOOSING);
    }
}










// match: 0x010B9F10
void Asura_Matchmaking_System::EnterState_Choosing()
{
    Asura_Matchmaking_System::s_uBestLobby = 100u;
}

// match: 0x010B9F50
void Asura_Matchmaking_System::ExecuteState_Choosing()
{
    if (Asura_Matchmaking_System::TimeLimitExpired(Asura_Matchmaking_System::s_uSearchResultsTimestamp, Asura_Matchmaking_System::s_uSearchResultsStaleTime)) {
        if (Asura_Matchmaking_System::s_fConsiderHostingTimer > Asura_Matchmaking_System::s_fTimeBetweenHostingPrompts) {
            Asura_Matchmaking_System::ChangeState(ASURA_MATCHMAKING_STATE_PROMPTING_TO_CREATE);
        } else {

            Asura_Matchmaking_System::ChangeState(ASURA_MATCHMAKING_STATE_SEARCHING);
        }

        return;
    }
    Asura_Matchmaking_System::s_uBestLobby = Asura_Matchmaking_System::PickBestLobby();
    if (Asura_Matchmaking_System::s_uBestLobby < 100u) {




        if (Asura_Lobby_System::IsHost()) {

            Asura_Lobby_System::LeaveLobby(23);
        }
        Asura_Matchmaking_System::ChangeState(ASURA_MATCHMAKING_STATE_CONNECTING);

        return;
    }

    if (!Asura_Lobby_System::IsHost()) {

        Asura_Matchmaking_System::ChangeState(ASURA_MATCHMAKING_STATE_PROMPTING_TO_CREATE);

        return;
    }
    Asura_Matchmaking_System::ChangeState(ASURA_MATCHMAKING_STATE_HOSTING);



}




// match: 0x010BA060
void Asura_Matchmaking_System::EnterState_PromptingToCreate()
{
    Asura_Matchmaking_System::s_bPromptToCreateAccepted = false;
    Asura_Matchmaking_System::s_bPromptToCreateDeclined = false;
    Asura_Matchmaking_System::s_fConsiderHostingTimer = 0.0f;
}
// match: 0x010BA0C0
void Asura_Matchmaking_System::ExecuteState_PromptingToCreate()
{
    if (Asura_Matchmaking_System::s_pxHostCalculator != NULL) {
        Asura_Matchmaking_System::s_pxHostCalculator->Update();
        const int iHostScore = Asura_Matchmaking_System::s_pxHostCalculator->GetScore();
        if (iHostScore < Asura_Matchmaking_System::s_iHostScoreThreshold) {
            if (!Asura_Matchmaking_System::GetForceHost()) {
                __Asura_OutputToDebugger("%S MATCHMAKING: ", Asura_Time_System::GetCurrentTimeString(true));
                __Asura_OutputToDebugger("Host Score too low (%d < %d)\n", iHostScore, Asura_Matchmaking_System::s_iHostScoreThreshold);
                Asura_Matchmaking_System::ChangeState(ASURA_MATCHMAKING_STATE_WAITING_TO_SEARCH);
                return;
            }
        }
    }
    if (Asura_Matchmaking_System::s_bPromptToCreateAccepted) {
        Asura_Matchmaking_System::ChangeState(ASURA_MATCHMAKING_STATE_HOSTING);
        return;
    }
    if (Asura_Matchmaking_System::s_bPromptToCreateDeclined) {
        Asura_Matchmaking_System::ChangeState(ASURA_MATCHMAKING_STATE_WAITING_TO_SEARCH);
    }
}


// match: 0x010BA210
void Asura_Matchmaking_System::EnterState_WaitingToSearch()
{
}
// match: 0x010BA240
void Asura_Matchmaking_System::ExecuteState_WaitingToSearch()
{
    if (Asura_Matchmaking_System::s_fStateTimer > Asura_Matchmaking_System::s_fTimeBetweenSearches) {
        Asura_Matchmaking_System::s_fConsiderHostingTimer = 0.0f;
        Asura_Matchmaking_System::ReduceMatchQualityThreshold();
        Asura_Matchmaking_System::ChangeState(ASURA_MATCHMAKING_STATE_SEARCHING);
    }
}

// match: 0x010BA2C0
void Asura_Matchmaking_System::EnterState_Connecting()
{
    ASURA_ASSERT(s_uBestLobby < ASURA_LOBBY_MAX_SEARCH_RESULTS, "invalid lobby");
    Asura_Matchmaking_System::s_bConnectingStateHasJoinedLobby = false;
}

// match: 0x010BA370
// stop: byte-exact; relocation CRC differs on internal $LN label numbering
void Asura_Matchmaking_System::ExecuteState_Connecting()
{
    // pdbx: partial lift (3 of 40 instructions unrecognised)
    ASURA_LOBBY_STATE eLobbyState;
    eLobbyState = Asura_Lobby_System::GetState();
    if (!Asura_Matchmaking_System::s_bConnectingStateHasJoinedLobby) {
        if (eLobbyState != ASURA_LOBBY_STATE_TERMINATING && Asura_Matchmaking_System::s_uBestLobby < 100u) {
            Asura_Matchmaking_System::s_pbLobbyAttempted[Asura_Matchmaking_System::s_uBestLobby] = true;
            Asura_Lobby_System::JoinLobby(Asura_Matchmaking_System::s_uBestLobby, false);
            Asura_Lobby_System::SetAutomatching(true);
            Asura_Matchmaking_System::s_bConnectingStateHasJoinedLobby = true;
        }
        return;
    }
    switch (eLobbyState) {
    case ASURA_LOBBY_STATE_INVALID:
        Asura_Matchmaking_System::ChangeState(ASURA_MATCHMAKING_STATE_CHOOSING);
        break;
    case ASURA_LOBBY_STATE_PRE_GAME:
        Asura_Matchmaking_System::ChangeState(ASURA_MATCHMAKING_STATE_WAITING);
        break;
    case ASURA_LOBBY_STATE_STARTING_GAME:
    case ASURA_LOBBY_STATE_PLAYING_GAME:
        Asura_Matchmaking_System::ChangeState(ASURA_MATCHMAKING_STATE_FINISHED);
        break;
    }
}


























// match: 0x010BA4A0
void Asura_Matchmaking_System::EnterState_Hosting()
{
}
// match: 0x010BA4D0
void Asura_Matchmaking_System::ExecuteState_Hosting()
{
    bool bShouldSearch;
    if (!Asura_Lobby_System::IsHost()) {
        Asura_Matchmaking_System::ChangeState(ASURA_MATCHMAKING_STATE_CREATING);
        return;
    }
    if (!Asura_Lobby_System::GetState()) {
        Asura_Matchmaking_System::ChangeState(ASURA_MATCHMAKING_STATE_ERROR);
        return;
    }
    if (Asura_Matchmaking_System::LobbyHasSufficientPlayers() || !Asura_Lobby_System::IsAutomatching()) {
        Asura_Matchmaking_System::ChangeState(ASURA_MATCHMAKING_STATE_FINISHED);
        return;
    }
    bShouldSearch = false;
    if (Asura_Lobby_System::GetNumPlayers() <= 1u) {
        if (Asura_Matchmaking_System::s_fStateTimer > Asura_Matchmaking_System::s_fTimeBetweenSearchesWhenHostingAlone) {
            bShouldSearch = true;
        }
    } else {
        if (Asura_Matchmaking_System::s_fStateTimer > Asura_Matchmaking_System::s_fTimeBetweenSearchesWhenHostingWithOthers) {
            bShouldSearch = true;
        }
    }
    if (bShouldSearch) {
        Asura_Matchmaking_System::ReduceMatchQualityThreshold();
        Asura_Matchmaking_System::ChangeState(ASURA_MATCHMAKING_STATE_SEARCHING);
    }
}


















// match: 0x010BA5E0
void Asura_Matchmaking_System::EnterState_Creating()
{
    Asura_Matchmaking_System::Project_CreateLobby();
    Asura_Lobby_System::SetAutomatching(true);

    Asura_Matchmaking_System::s_fHostingAttemptTime = 0.0f;
    Asura_Matchmaking_System::s_uPrevNumPlayers = 0u;
    Asura_Matchmaking_System::s_fTimeSinceAnyoneJoined = 0.0f;
}



// match: 0x010BA670
void Asura_Matchmaking_System::ExecuteState_Creating()
{
    if (!Asura_Lobby_System::GetState()) {
        Asura_Matchmaking_System::ChangeState(ASURA_MATCHMAKING_STATE_ERROR);
        return;
    }
    if (Asura_Lobby_System::GetState() != ASURA_LOBBY_STATE_CREATING) {
        Asura_Matchmaking_System::ChangeState(ASURA_MATCHMAKING_STATE_HOSTING);
    }
}

// match: 0x010BA6F0
void Asura_Matchmaking_System::EnterState_Waiting()
{
}

// match: 0x010BA720
void Asura_Matchmaking_System::ExecuteState_Waiting()
{
    ASURA_LOBBY_STATE eLobbyState;
    if (Asura_Lobby_System::GetLobby()) {
        if (!Asura_Lobby_System::IsAutomatching()) {
            Asura_Matchmaking_System::ChangeState(ASURA_MATCHMAKING_STATE_FINISHED);
            return;
        }
    }
    if (Asura_Lobby_System::IsHost()) {
        __Asura_OutputToDebugger("%S MATCHMAKING: ", Asura_Time_System::GetCurrentTimeString(true));
        __Asura_OutputToDebugger("taking over matchmaking due to host migration\n");
        Asura_Matchmaking_System::s_fHostingAttemptTime = 0.0f;
        Asura_Matchmaking_System::s_uPrevNumPlayers = 0u;
        Asura_Matchmaking_System::s_fTimeSinceAnyoneJoined = 0.0f;
        Asura_Matchmaking_System::ChangeState(ASURA_MATCHMAKING_STATE_HOSTING);
        return;
    }
    eLobbyState = Asura_Lobby_System::GetState();
    switch (eLobbyState) {
    case ASURA_LOBBY_STATE_INVALID:
        Asura_Matchmaking_System::s_fConsiderHostingTimer = 0.0f;
        Asura_Matchmaking_System::ReduceMatchQualityThreshold();
        Asura_Matchmaking_System::ChangeState(ASURA_MATCHMAKING_STATE_SEARCHING);
        break;
    case ASURA_LOBBY_STATE_STARTING_GAME:
    case ASURA_LOBBY_STATE_PLAYING_GAME:
        Asura_Matchmaking_System::ChangeState(ASURA_MATCHMAKING_STATE_FINISHED);
        break;
    default:
        break;
    }
}















// match: 0x010BA880
void Asura_Matchmaking_System::EnterState_Finished()
{
    Asura_Matchmaking_System::ResetThresholds();
    Asura_Lobby_System::SetAutomatching(false);
}

// match: 0x010BA8E0
void Asura_Matchmaking_System::PerformSearch()
{
    ASURA_OUTPUT_TO_DEBUGGER("%S MATCHMAKING: ", Asura_Time_System::GetCurrentTimeString(true));
    ASURA_OUTPUT_TO_DEBUGGER("Perform Search with Skill threshold = %u\n", Asura_Matchmaking_System::s_uSkillThreshold);
    Asura_Lobby_SearchCriterion axSearchFilters[ASURA_LOBBY_MAX_SEARCH_CRITERIA];
    unsigned int uNumSearchFilters = 0u;
    Asura_Matchmaking_System::Project_SetSearchFilters(Asura_Matchmaking_System::s_uSkillThreshold, axSearchFilters, uNumSearchFilters);

    ASURA_ASSERT(uNumSearchFilters > 0, "didn't specify all search filters");
    ASURA_ASSERT(uNumSearchFilters <= ASURA_LOBBY_MAX_SEARCH_CRITERIA, "memory overrun");
    Asura_Lobby_System::SearchForLobby(axSearchFilters, uNumSearchFilters);
}

// match: 0x010BAAD0
unsigned int Asura_Matchmaking_System::PickBestLobby()
{
    const unsigned int uCurrentNumberOfPlayers = Asura_Lobby_System::GetNumPlayers();
    const unsigned int uNumSearchResults = Asura_Lobby_System::GetNumSearchResults();
    const int iMySkill = Asura_Lobby_System::GetPlayerSkillForMatchmaking();
    ASURA_OUTPUT_TO_DEBUGGER("%S MATCHMAKING: ", Asura_Time_System::GetCurrentTimeString(true));
    ASURA_OUTPUT_TO_DEBUGGER("PickBestLobby() from %u (my skill = %d)...\n", uNumSearchResults, iMySkill);
    unsigned int uIndexToJoin = 100u;
    float fBestMatchQuality = -1.0f;
    if (uNumSearchResults != 0u) {
        Asura_PrimeSearch xRandomOrder(uNumSearchResults);
        while (!xRandomOrder.Done()) {
            unsigned int u = xRandomOrder.GetNext();
            if (u > uNumSearchResults) {
                break;
            }
            if (Asura_Matchmaking_System::s_pbLobbyAttempted[u]) {
                continue;
            }
            const Asura_Lobby_ListEntry &xResult = Asura_Lobby_System::GetSearchResultByIndex(u, false);
            if (xResult.m_bIsBlacklisted) {
                continue;
            }
            const unsigned int uNumPlayers = xResult.m_uNumPlayers;
            const unsigned int uMaxPlayers = xResult.m_uMaxPlayers;
















            ASURA_ASSERT(uNumPlayers < uMaxPlayers, "why are search results returning full lobbies?");
            if (Asura_Lobby_System::IsHost()) {
                if (uNumPlayers < uCurrentNumberOfPlayers) {
                    continue;
                } else if (uNumPlayers == uCurrentNumberOfPlayers) {
                    if (Asura_Lobby_System::GetCurrentLobbyId() < xResult.GetLobbyId()) {
                        continue;
                    }
                }
            }
            const float fMatchQuality = Asura_Matchmaking_System::ComputeMatchQuality(u);
            if (uNumPlayers < uMaxPlayers && fMatchQuality >= Asura_Matchmaking_System::s_fMatchQualityThreshold && fMatchQuality > fBestMatchQuality) {
                uIndexToJoin = u;
                fBestMatchQuality = fMatchQuality;
            }
            const int iLobbySkill = Asura_Matchmaking_System::Project_GetLobbySkill(Asura_Lobby_System::GetSearchResultByIndex(u, false).m_xAttributes);
            __Asura_OutputToDebugger("%S MATCHMAKING: ", Asura_Time_System::GetCurrentTimeString(true));
            __Asura_OutputToDebugger(" Lobby %u: Skill: %d, MQ: %f, MinMQ: %f, NumPlayers: %u, MaxPlayers: %u, Ping = %u, Name = %S\n", u, iLobbySkill, fMatchQuality, Asura_Matchmaking_System::s_fMatchQualityThreshold, uNumPlayers, uMaxPlayers, xResult.GetPing(), xResult.GetDescription());
        }
    }
    if (Asura_Matchmaking_System::s_bForceHost) {
        __Asura_OutputToDebugger("%S MATCHMAKING: ", Asura_Time_System::GetCurrentTimeString(true));
        __Asura_OutputToDebugger("Forced host only\n");
        uIndexToJoin = 100u;
    } else if (uIndexToJoin == 100u) {
        __Asura_OutputToDebugger("%S MATCHMAKING: ", Asura_Time_System::GetCurrentTimeString(true));
        __Asura_OutputToDebugger("No suitable lobby found (cur MQT = %.02f)\n", Asura_Matchmaking_System::s_fMatchQualityThreshold);
    } else {
        __Asura_OutputToDebugger("%S MATCHMAKING: ", Asura_Time_System::GetCurrentTimeString(true));
        __Asura_OutputToDebugger("Lobby [%u] found with MQ = %.02f (cur MQT = %.02f)\n", uIndexToJoin, fBestMatchQuality, Asura_Matchmaking_System::s_fMatchQualityThreshold);
    }
    return uIndexToJoin;
}

























// match: 0x010BB000
float Asura_Matchmaking_System::ComputeMatchQuality(unsigned int uLobbyIndex)
{
    float fMatchQuality;
    if (Asura_Lobby_System::IsUsingRankedLobbies()) {
        fMatchQuality = Asura_Matchmaking_System::ComputeMatchQuality(Asura_Lobby_System::GetSearchResultByIndex(uLobbyIndex, false).m_xAttributes);
    } else {
        fMatchQuality = 1.0f;
    }
    const float fProjectScale = Asura_Matchmaking_System::Project_GetMatchQualityScale(Asura_Lobby_System::GetSearchResultByIndex(uLobbyIndex, false).m_xAttributes);
    const float fPingScale = Asura_Matchmaking_System::GetMatchQualityScale(Asura_Lobby_System::GetSearchResultByIndex(uLobbyIndex, false).GetPing());

    return fMatchQuality * fPingScale * fProjectScale;
}






// match: 0x010BB0F0
float Asura_Matchmaking_System::ComputeMatchQuality(const Asura_Lobby_Attributes &xAttributes)
{
    const int iMySkill = Asura_Lobby_System::GetPlayerSkillForMatchmaking();
    const int iLobbySkill = Asura_Matchmaking_System::Project_GetLobbySkill(xAttributes);
    const int iMaxSkill = 20;



    ASURA_ASSERT(iMySkill >= 0 && iMySkill <= iMaxSkill, "invalid player skill");
    ASURA_ASSERT(iLobbySkill >= 0 && iLobbySkill <= iMaxSkill, "invalid lobby skill");
    const float fSkillDiff = Asura_Maths::Abs((float)iLobbySkill - (float)iMySkill);
    const float fScaledSkillDiff = (1.0f - Asura_Matchmaking_System::s_fMQForWorstSkillMatch) * (fSkillDiff / 20.0f);
    const float fMQ = 1.0f - fScaledSkillDiff;
    return Asura_Maths::ClampToRange<float>(fMQ, Asura_Matchmaking_System::s_fMQForWorstSkillMatch, 1.0f);
}
// match: 0x010BB350
float Asura_Matchmaking_System::GetMatchQualityScale(short sPing)
{
    float fPing;
    if (sPing == -1) {
        return Asura_Matchmaking_System::s_fPingScaleUnknown;
    } else if (sPing == -2) {
        return Asura_Matchmaking_System::s_fPingScaleFailed;
    } else if (sPing == -3) {
        return Asura_Matchmaking_System::s_fPingScaleError;
    }





    ASURA_ASSERT(sPing >= 0, "Invalid ping");
    fPing = (float)sPing;


    ASURA_ASSERT(s_fPingCutoffBest < s_fPingCutoffWorst, "invalid values set for matchmaking ping thresholds");
    if (Asura_Matchmaking_System::s_fPingCutoffBest >= fPing) {
        return 1.0f;
    } else if (fPing >= Asura_Matchmaking_System::s_fPingCutoffWorst) {
        return 0.0f;
    } else {
        return 1.0f - (fPing - Asura_Matchmaking_System::s_fPingCutoffBest) / (Asura_Matchmaking_System::s_fPingCutoffWorst - Asura_Matchmaking_System::s_fPingCutoffBest);
    }
}





// match: 0x010BB510
bool Asura_Matchmaking_System::TimeLimitExpired(unsigned int uStartTime, unsigned int uTimeLimit)
{
    const unsigned int uCurrentTime = Asura_Timers::GetMSecsSinceStart();
    return uStartTime + uTimeLimit < uCurrentTime;
}
// match: 0x010BB570
void Asura_Matchmaking_System::ReduceMatchQualityThreshold()
{
    if (Asura_Matchmaking_System::s_fMatchQualityThreshold > 0.0f) {
        Asura_Matchmaking_System::s_fMatchQualityThreshold = Asura_Matchmaking_System::s_fMatchQualityThreshold - Asura_Matchmaking_System::s_fMatchQualityThresholdIncrement;
        Asura_Matchmaking_System::s_fMatchQualityThreshold = Asura_Maths::ClampToRange<float>(Asura_Matchmaking_System::s_fMatchQualityThreshold, Asura_Matchmaking_System::s_fMinMQ, 1.0f);
        __Asura_OutputToDebugger("%S MATCHMAKING: ", Asura_Time_System::GetCurrentTimeString(true));
        __Asura_OutputToDebugger("New MQT = %.02f\n", Asura_Matchmaking_System::s_fMatchQualityThreshold);
    }
    if (Asura_Matchmaking_System::s_iHostScoreThreshold > 0) {
        Asura_Matchmaking_System::s_iHostScoreThreshold = Asura_Matchmaking_System::s_iHostScoreThreshold - Asura_Matchmaking_System::s_iHostScoreThresholdIncrement;
        Asura_Matchmaking_System::s_iHostScoreThreshold = Asura_Maths::ClampToRange<int>(Asura_Matchmaking_System::s_iHostScoreThreshold, 0, Asura_Matchmaking_System::s_iHostScoreInitialThreshold);
        __Asura_OutputToDebugger("%S MATCHMAKING: ", Asura_Time_System::GetCurrentTimeString(true));
        __Asura_OutputToDebugger("New host score threshold = %d\n", Asura_Matchmaking_System::s_iHostScoreThreshold);
    }
    Asura_Matchmaking_System::NotifyEvents_Internal(ASURA_MATCHMAKING_EVENT_REDUCE_QUALITY, &Asura_Matchmaking_System::s_fMatchQualityThreshold, true);
}

// match: 0x010BB700
bool Asura_Matchmaking_System::IsWaitingForPlayers()
{
    if (Asura_Matchmaking_System::s_bInitialised && Asura_Lobby_System::IsHost() && !Asura_Matchmaking_System::HasErrorOccurred()) {
        return true;
    } else {
        return Asura_Matchmaking_System::s_eMatchmakingState == ASURA_MATCHMAKING_STATE_HOSTING || Asura_Matchmaking_System::s_eMatchmakingState == ASURA_MATCHMAKING_STATE_WAITING;
    }
}



// match: 0x010BB7F0
unsigned int Asura_Matchmaking_System::GetNumPlayersBeingWaitedFor()
{
    return Asura_Lobby_System::GetNumPlayersBeingWaitedFor();
}
// match: 0x010BB840
bool Asura_Matchmaking_System::LobbyHasSufficientPlayers()
{
    const Asura_Lobby *pxLobby = Asura_Lobby_System::GetLobby();
    ASURA_ASSERT(pxLobby, "no lobby");
    if (pxLobby != NULL) {
        const unsigned int uNumPlayers = pxLobby->GetNumPlayers();
        const unsigned int uSufficientPlayers = Asura_Matchmaking_System::GetSufficientPlayers();
        if (uNumPlayers >= uSufficientPlayers) {
            if (uNumPlayers == pxLobby->GetMaxPlayers()) {
                return true;
            } else {
                return Asura_Matchmaking_System::s_fTimeSinceAnyoneJoined > Asura_Matchmaking_System::s_fPlayerJoinedPauseTime;
            }
        }
    }
    return false;
}










// match: 0x010BB970
void Asura_Matchmaking_System::ResetThresholds()
{
    Asura_Matchmaking_System::s_fMatchQualityThreshold = Asura_Matchmaking_System::s_fInitialMatchQualityThreshold;
    Asura_Matchmaking_System::s_iHostScoreThreshold = Asura_Matchmaking_System::s_iHostScoreInitialThreshold;
}
// match: 0x010BB9C0
unsigned int Asura_Matchmaking_System::GetSufficientPlayers()
{
    const Asura_Lobby *pxLobby = Asura_Lobby_System::GetLobby();
    ASURA_ASSERT(pxLobby, "no lobby, can't compute sufficient players!");
    if (pxLobby == NULL) {
        return Asura_Matchmaking_System::s_uMaxPlayers;
    }
    const unsigned int uMaxPlayers = Asura_Maths::Min<unsigned int>(pxLobby->GetMaxPlayers(), Asura_Matchmaking_System::s_uMaxPlayers);



    ASURA_ASSERT(s_uMinPlayers <= uMaxPlayers, "invalid min/max players");
    const unsigned int uRequestedMinPlayers = Asura_Maths::Min<unsigned int>(Asura_Matchmaking_System::s_uMinPlayers, uMaxPlayers);
    const unsigned int uSizeOfLargestParty = Asura_Lobby_System::IsUsingRankedLobbies() ? Asura_Lobby_System::GetSizeOfLargestParty() : 1u;
    unsigned int uMinPlayers = Asura_Maths::Max<unsigned int>(Asura_Lobby_System::GetNumTeams() * uSizeOfLargestParty, uRequestedMinPlayers);




    ASURA_ASSERT(uMinPlayers <= uMaxPlayers, "invalid min/max players");
    uMinPlayers = Asura_Maths::ClampToRange<unsigned int>(uMinPlayers, 1, uMaxPlayers);
    ASURA_ASSERT(s_fLerpToMinPlayersTime > 0.0f, "invalid lerp time");
    const float fElapsedTime = Asura_Matchmaking_System::s_fHostingAttemptTime;
    const float fMaxMinusMinPlayers = (float)(int)(uMaxPlayers - uMinPlayers);
    const float fTemp = (Asura_Matchmaking_System::s_fMaxPlayersTime + Asura_Matchmaking_System::s_fLerpToMinPlayersTime - fElapsedTime) * fMaxMinusMinPlayers / Asura_Matchmaking_System::s_fLerpToMinPlayersTime;
    int iSufficientPlayers = Asura_Maths::FloatToInt_Near(fTemp) + uMinPlayers;
    iSufficientPlayers = Asura_Maths::ClampToRange<int>(iSufficientPlayers, uMinPlayers, uMaxPlayers);
    return iSufficientPlayers;
}





// match: 0x010BBE60
void Asura_Matchmaking_System::ForceGameStart()
{
    ASURA_ASSERT(Asura_Lobby_System::IsHost() && s_bInitialised, "only expected when host");
    if (Asura_Lobby_System::IsHost() && Asura_Matchmaking_System::s_bInitialised) {
        Asura_Matchmaking_System::ChangeState(ASURA_MATCHMAKING_STATE_FINISHED);
    }
}



// match: 0x010BBF40
bool Asura_Matchmaking_System::AcceptCreateGamePrompt()
{
    ASURA_ASSERT(s_eMatchmakingState == ASURA_MATCHMAKING_STATE_PROMPTING_TO_CREATE, "unexpected state");
    if (Asura_Matchmaking_System::s_eMatchmakingState == ASURA_MATCHMAKING_STATE_PROMPTING_TO_CREATE) {

        ASURA_ASSERT(!s_bPromptToCreateAccepted, "already accepted");
        ASURA_ASSERT(!s_bPromptToCreateDeclined, "already declined");
        Asura_Matchmaking_System::s_bPromptToCreateAccepted = true;
        return true;
    }
    return false;
}
// match: 0x010BC0D0
bool Asura_Matchmaking_System::DeclineCreateGamePrompt()
{
    ASURA_ASSERT(s_eMatchmakingState == ASURA_MATCHMAKING_STATE_PROMPTING_TO_CREATE, "unexpected state");
    if (Asura_Matchmaking_System::s_eMatchmakingState == ASURA_MATCHMAKING_STATE_PROMPTING_TO_CREATE) {

        ASURA_ASSERT(!s_bPromptToCreateAccepted, "already accepted");
        ASURA_ASSERT(!s_bPromptToCreateDeclined, "already declined");
        Asura_Matchmaking_System::s_bPromptToCreateDeclined = true;
        return true;
    }
    return false;
}
// match: 0x010BC260
bool Asura_Matchmaking_System::ConsoleCmd_BeginAutomatch(bool bHelp)
{
    if (!bHelp) {
        Asura_Matchmaking_System::Start();
    }
    return true;
}

// match: 0x010BC2C0
bool Asura_Matchmaking_System::ConsoleCmd_CancelAutomatch(bool bHelp)
{
    if (!bHelp) {
        Asura_Matchmaking_System::Cancel();
    }
    return true;
}

// match: 0x010BC320
bool Asura_Matchmaking_System::ConsoleCmd_ForceAutomatchStart(bool bHelp)
{
    if (!bHelp) {
        Asura_Matchmaking_System::ForceGameStart();
    }
    return true;
}

// match: 0x010BC380
bool Asura_Matchmaking_System::ConsoleCmd_IsAutomatchActive(bool bHelp)
{
    if (!bHelp) {

        ASURA_ASSERT(s_bInitialised, "not intialised");
        Asura_CommandConsole::Printf(Asura_Matchmaking_System::IsActive() ? "1" : "0");
    }
    return true;
}
// match: 0x010BC470
bool Asura_Matchmaking_System::ConsoleCmd_IsAutomatchComplete(bool bHelp)
{
    if (!bHelp) {

        ASURA_ASSERT(s_bInitialised, "not intialised");
        Asura_CommandConsole::Printf(Asura_Matchmaking_System::IsFinished() ? "1" : "0");
    }
    return true;
}
// match: 0x010BC560
bool Asura_Matchmaking_System::ConsoleCmd_HasAutomatchErrorOccured(bool bHelp)
{
    if (!bHelp) {

        ASURA_ASSERT(s_bInitialised, "not intialised");
        Asura_CommandConsole::Printf(Asura_Matchmaking_System::HasErrorOccurred() ? "1" : "0");
    }
    return true;
}
// match: 0x010BC650
bool Asura_Matchmaking_System::ConsoleCmd_PrintAutomatchStatus(unsigned int uIndex, bool bInterrogate, bool bHelp)
{
    bool bResult;
    bResult = true;
    if (!bHelp && !bInterrogate) {
        ASURA_ASSERT(s_bInitialised, "not intialised");
        bResult = Asura_Matchmaking_System::Project_PrintAutomatchStatusToConsole(uIndex);
    }
    return bResult;
}
// match: 0x010BC720
bool Asura_Matchmaking_System::ConsoleCmd_ShouldPromptToCreateGame(bool bHelp)
{
    if (!bHelp) {

        ASURA_ASSERT(s_bInitialised, "not intialised");
        Asura_CommandConsole::Printf(Asura_Matchmaking_System::ShouldPromptToCreateGame() ? "1" : "0");
    }
    return true;
}
// match: 0x010BC850
bool Asura_Matchmaking_System::ConsoleCmd_AcceptCreateGamePrompt(bool bHelp)
{
    if (!bHelp) {

        ASURA_ASSERT(s_bInitialised, "not intialised");
        return Asura_Matchmaking_System::AcceptCreateGamePrompt();
    }
    return false;
}
// match: 0x010BC910
bool Asura_Matchmaking_System::ConsoleCmd_DeclineCreateGamePrompt(bool bHelp)
{
    if (!bHelp) {

        ASURA_ASSERT(s_bInitialised, "not intialised");
        return Asura_Matchmaking_System::DeclineCreateGamePrompt();
    }
    return false;
}


// match: 0x010BC9D0
unsigned int Asura_Matchmaking_System::GetSkillThreshold(unsigned int uIndex)
{
    unsigned int uSkillThreshold;
    uSkillThreshold = 0u;
    ASURA_ASSERT(uIndex < uASURA_MATCHMAKING_NUM_SKILLTHRESHOLDS, "Passed index is bigger than the threshold array.");
    if (uIndex < 1u) {
        uSkillThreshold = Asura_Matchmaking_System::s_auSkillThresholds[uIndex];
    }
    return uSkillThreshold;
}


// match: 0x010BCA90
void Asura_Matchmaking_System::SetMinAndMaxPlayers(unsigned int uMinPlayers, unsigned int uMaxPlayers)
{
    ASURA_ASSERT(uMinPlayers <= uMaxPlayers, "Requested Minimum Player value is higher than the maximum.  New settings have been ignored for stability reasons.");
    if (uMinPlayers <= uMaxPlayers) {
        Asura_Matchmaking_System::s_uMinPlayers = uMinPlayers;
        Asura_Matchmaking_System::s_uMaxPlayers = uMaxPlayers;
    }
}


// match: 0x010BCB50
void Asura_Matchmaking_System::SetInitialMatchQualityThreshold(float fInitialMatchThreshold)
{


    ASURA_ASSERT(fInitialMatchThreshold > s_fMatchQualityThresholdIncrement, "New Initial Match Threshold is smaller than current Threshold Increment.");
    if (fInitialMatchThreshold > Asura_Matchmaking_System::s_fMatchQualityThresholdIncrement) {
        Asura_Matchmaking_System::s_fInitialMatchQualityThreshold = fInitialMatchThreshold;
    }
}

// match: 0x010BCC20
void Asura_Matchmaking_System::SetMatchQualityThresholdIncrement(float fMatchThresholdIncrement)
{


    ASURA_ASSERT(fMatchThresholdIncrement <= s_fInitialMatchQualityThreshold, "New Initial Match Threshold increment is larger than current initial threshold.");
    if (Asura_Matchmaking_System::s_fInitialMatchQualityThreshold >= fMatchThresholdIncrement) {
        Asura_Matchmaking_System::s_fMatchQualityThresholdIncrement = fMatchThresholdIncrement;
    }
}

// match: 0x010BCCF0
void Asura_Matchmaking_System::SetMinAllowedMatchQuality(float fMinMQ)
{
    ASURA_ASSERT(fMinMQ >= 0.0f && fMinMQ <= 1.0f, "invalid value");
    if (fMinMQ >= 0.0f && 1.0f >= fMinMQ) {
        Asura_Matchmaking_System::s_fMinMQ = fMinMQ;
    }
}

// match: 0x010BCDE0
void Asura_Matchmaking_System::SetMQForWorstSkillMatch(float fMQForWorstSkillMatch)
{
    ASURA_ASSERT(fMQForWorstSkillMatch >= 0.0f && fMQForWorstSkillMatch <= 1.0f, "invalid value");
    if (fMQForWorstSkillMatch >= 0.0f && 1.0f >= fMQForWorstSkillMatch) {
        Asura_Matchmaking_System::s_fMQForWorstSkillMatch = fMQForWorstSkillMatch;
    }
}

// match: 0x010BCED0
void Asura_Matchmaking_System::SetSkillThreshold(unsigned int uIndex, unsigned int uNewThreshold)
{
    ASURA_ASSERT(uIndex < uASURA_MATCHMAKING_NUM_SKILLTHRESHOLDS, "Passed index is bigger than the threshold array.");
    if (uIndex < 1u) {
        Asura_Matchmaking_System::s_auSkillThresholds[uIndex] = uNewThreshold;
    }
}

// match: 0x010BCF90
void Asura_Matchmaking_System::SetSearchResultsStaleTime(unsigned int uStaleTimeInMSecs)
{
    ASURA_ASSERT(uStaleTimeInMSecs > 0.0f, "This value should probably not be set to zero.");
    Asura_Matchmaking_System::s_uSearchResultsStaleTime = uStaleTimeInMSecs;
}
// match: 0x010BD060
void Asura_Matchmaking_System::SetTimeBetweenSearches(float fTimeBetweenSearches)
{

    ASURA_ASSERT(fTimeBetweenSearches >= 15.0f, "time interval too small");
    if (fTimeBetweenSearches >= 15.0f) {
        Asura_Matchmaking_System::s_fTimeBetweenSearches = fTimeBetweenSearches;
    }
}

// match: 0x010BD130
void Asura_Matchmaking_System::SetTimeBetweenSearchesWhenHostingAlone(float fTimeBetweenSearches)
{

    ASURA_ASSERT(fTimeBetweenSearches >= 15.0f, "time interval too small");
    if (fTimeBetweenSearches >= 15.0f) {
        Asura_Matchmaking_System::s_fTimeBetweenSearchesWhenHostingAlone = fTimeBetweenSearches;
    }
}

// match: 0x010BD200
void Asura_Matchmaking_System::SetTimeBetweenSearchesWhenHostingWithOthers(float fTimeBetweenSearches)
{

    ASURA_ASSERT(fTimeBetweenSearches >= 15.0f, "time interval too small");
    if (fTimeBetweenSearches >= 15.0f) {
        Asura_Matchmaking_System::s_fTimeBetweenSearchesWhenHostingWithOthers = fTimeBetweenSearches;
    }
}

// match: 0x010BD2D0
void Asura_Matchmaking_System::SetTimeBetweenHostingPrompts(float fTimeBetweenHostingPrompts)
{
    ASURA_ASSERT(fTimeBetweenHostingPrompts > 0.0f, "time interval too small");
    if (fTimeBetweenHostingPrompts > 0.0f) {
        Asura_Matchmaking_System::s_fTimeBetweenHostingPrompts = fTimeBetweenHostingPrompts;
    }
}

// match: 0x010BD3A0
void Asura_Matchmaking_System::SetMaxPlayersWaitTime(float fMaxPlayersTime)
{
    ASURA_ASSERT(fMaxPlayersTime >= 5.0f && fMaxPlayersTime < 99.9f, "unexpected wait time");
    Asura_Matchmaking_System::s_fMaxPlayersTime = fMaxPlayersTime;
}
// match: 0x010BD470
void Asura_Matchmaking_System::SetLerpToMinPlayersTime(float fLerpToMinPlayersTime)
{
    ASURA_ASSERT(fLerpToMinPlayersTime > 0.0f, "unexpected wait time");
    if (fLerpToMinPlayersTime > 0.0f) {
        Asura_Matchmaking_System::s_fLerpToMinPlayersTime = fLerpToMinPlayersTime;
    }
}

// match: 0x010BD540
void Asura_Matchmaking_System::SetPlayerJoinedPauseTime(float fPlayerJoinedPauseTime)
{
    ASURA_ASSERT(fPlayerJoinedPauseTime > 0.0f, "unexpected wait time");
    if (fPlayerJoinedPauseTime > 0.0f) {
        Asura_Matchmaking_System::s_fPlayerJoinedPauseTime = fPlayerJoinedPauseTime;
    }
}

// match: 0x010BD610
void Asura_Matchmaking_System::SetPingScaleUnknown(float fPingScaleUnknown)
{
    ASURA_ASSERT(fPingScaleUnknown >= 0.0f && fPingScaleUnknown <= 1.0f, "invalid scale");
    if (fPingScaleUnknown >= 0.0f && 1.0f >= fPingScaleUnknown) {
        Asura_Matchmaking_System::s_fPingScaleUnknown = fPingScaleUnknown;
    }
}

// match: 0x010BD700
void Asura_Matchmaking_System::SetPingScaleFailed(float fPingScaleFailed)
{
    ASURA_ASSERT(fPingScaleFailed >= 0.0f && fPingScaleFailed <= 1.0f, "invalid scale");
    if (fPingScaleFailed >= 0.0f && 1.0f >= fPingScaleFailed) {
        Asura_Matchmaking_System::s_fPingScaleFailed = fPingScaleFailed;
    }
}

// match: 0x010BD7F0
void Asura_Matchmaking_System::SetPingScaleError(float fPingScaleError)
{
    ASURA_ASSERT(fPingScaleError >= 0.0f && fPingScaleError <= 1.0f, "invalid scale");
    if (fPingScaleError >= 0.0f && 1.0f >= fPingScaleError) {
        Asura_Matchmaking_System::s_fPingScaleError = fPingScaleError;
    }
}

// match: 0x010BD8E0
void Asura_Matchmaking_System::SetPingCutoffs(float fBest, float fWorst)
{
    ASURA_ASSERT(fBest < fWorst && fBest >= 0.0f, "invalid ping cutoffs");
    if (fWorst > fBest && fBest >= 0.0f) {
        Asura_Matchmaking_System::s_fPingCutoffBest = fBest;
        Asura_Matchmaking_System::s_fPingCutoffWorst = fWorst;
    }
}

// match: 0x010BD9E0
void Asura_Matchmaking_System::SetHostScoreInitialThreshold(int iHostScoreInitialThreshold)
{
    ASURA_ASSERT(iHostScoreInitialThreshold >= 0 && iHostScoreInitialThreshold < CHAR_MAX, "invalid intial threshold");
    if (iHostScoreInitialThreshold >= 0 && iHostScoreInitialThreshold < 127) {
        Asura_Matchmaking_System::s_iHostScoreInitialThreshold = iHostScoreInitialThreshold;
    }
}

// match: 0x010BDAA0
void Asura_Matchmaking_System::SetHostScoreThresholdIncrement(int iHostScoreThresholdIncrement)
{
    ASURA_ASSERT(iHostScoreThresholdIncrement > 0, "invalid increment");
    if (iHostScoreThresholdIncrement > 0) {
        Asura_Matchmaking_System::s_iHostScoreThresholdIncrement = iHostScoreThresholdIncrement;
    }
}

// match: 0x010BDB50
void Asura_Matchmaking_System::SetMinSearchResults(unsigned int uMinSearchResults)
{
    ASURA_ASSERT(uMinSearchResults <= ASURA_LOBBY_MAX_SEARCH_RESULTS, "invalid max search results");
    if (uMinSearchResults <= 100u) {
        Asura_Matchmaking_System::s_uMinSearchResults = uMinSearchResults;
    }
}

// match: 0x010BDC00
void Asura_Matchmaking_System::NotifyEvents(ASURA_MATCHMAKING_EVENT eEvent, const void *pParam)
{
    ASURA_ASSERT(!IsActive(), "Shouldn't getting this when active");
    if (!Asura_Matchmaking_System::IsActive()) {
        Asura_Matchmaking_System::NotifyEvents_Internal(eEvent, pParam, false);
    }
}

// match: 0x010BDCD0
void Asura_Matchmaking_System::NotifyEvents_Internal(ASURA_MATCHMAKING_EVENT eEvent, const void *pParam, bool bInternal)
{
    if (bInternal && Asura_Matchmaking_System::s_pfnAsuraCallback != NULL) {
        Asura_Matchmaking_System::s_pfnAsuraCallback(eEvent, pParam);
    }
    if (Asura_Matchmaking_System::s_pfnProjectCallback != NULL) {
        Asura_Matchmaking_System::s_pfnProjectCallback(eEvent, pParam);
    }
}

// pdbx: globals the PDB places in Asura_Matchmaking_System.obj (their lines are not recorded):
//   0x01A2F800  unsigned int Asura_Matchmaking_System::s_uMinPlayers;
//   0x01A2F804  unsigned int Asura_Matchmaking_System::s_uMaxPlayers;
//   0x01A2F808  float Asura_Matchmaking_System::s_fInitialMatchQualityThreshold;
//   0x01A2F80C  float Asura_Matchmaking_System::s_fMatchQualityThresholdIncrement;
//   0x01A2F810  float Asura_Matchmaking_System::s_fMQForWorstSkillMatch;
//   0x01A2F814  int Asura_Matchmaking_System::s_iHostScoreInitialThreshold;
//   0x01A2F818  int Asura_Matchmaking_System::s_iHostScoreThresholdIncrement;
//   0x01A2F81C  unsigned int Asura_Matchmaking_System::s_uMinSearchResults;
//   0x01A2F820  unsigned int Asura_Matchmaking_System::s_auSkillThresholds[1];
//   0x01A2F824  unsigned int Asura_Matchmaking_System::s_uSearchResultsStaleTime;
//   0x01A2F828  float Asura_Matchmaking_System::s_fTimeBetweenSearches;
//   0x01A2F82C  float Asura_Matchmaking_System::s_fTimeBetweenSearchesWhenHostingAlone;
//   0x01A2F830  float Asura_Matchmaking_System::s_fTimeBetweenSearchesWhenHostingWithOthers;
//   0x01A2F834  float Asura_Matchmaking_System::s_fTimeBetweenHostingPrompts;
//   0x01A2F838  float Asura_Matchmaking_System::s_fMaxPlayersTime;
//   0x01A2F83C  float Asura_Matchmaking_System::s_fLerpToMinPlayersTime;
//   0x01A2F840  float Asura_Matchmaking_System::s_fPlayerJoinedPauseTime;
//   0x01A2F844  float Asura_Matchmaking_System::s_fPingScaleUnknown;
//   0x01A2F848  float Asura_Matchmaking_System::s_fPingScaleFailed;
//   0x01A2F84C  float Asura_Matchmaking_System::s_fPingCutoffBest;
//   0x01A2F850  float Asura_Matchmaking_System::s_fPingCutoffWorst;
//   0x01BCF410  unsigned int Asura_Matchmaking_System::s_uNumHostScoreItems;
//   0x01BCF414  Asura_Lobby_HostScoreCalculator_Item *Asura_Matchmaking_System::s_apxHostCalculatorItems[2];
//   0x01BCF41C  bool Asura_Matchmaking_System::s_bPromptToCreateDeclined;
//   0x01BCF41D  bool Asura_Matchmaking_System::s_bPromptToCreateAccepted;
//   0x01BCF41E  bool Asura_Matchmaking_System::s_bConnectingStateHasJoinedLobby;
//   0x01BCF41F  bool Asura_Matchmaking_System::s_bForceHost;
//   0x01BCF420  bool *Asura_Matchmaking_System::s_pbLobbyAttempted;
//   0x01BCF424  int Asura_Matchmaking_System::s_iHostScoreThreshold;
//   0x01BCF428  unsigned int Asura_Matchmaking_System::s_uSearchResultsTimestamp;
//   0x01BCF42C  float Asura_Matchmaking_System::s_fTimeSinceAnyoneJoined;
//   0x01BCF430  unsigned int Asura_Matchmaking_System::s_uPrevNumPlayers;
//   0x01BCF434  float Asura_Matchmaking_System::s_fConsiderHostingTimer;
//   0x01BCF438  float Asura_Matchmaking_System::s_fStateTimer;
//   0x01BCF43C  float Asura_Matchmaking_System::s_fHostingAttemptTime;
//   0x01BCF440  unsigned int Asura_Matchmaking_System::s_uBestLobby;
//   0x01BCF444  unsigned int Asura_Matchmaking_System::s_uCurrentSkillthresholdIndex;
//   0x01BCF448  unsigned int Asura_Matchmaking_System::s_uSkillThreshold;
//   0x01BCF44C  Asura_Lobby_HostScoreCalculator *Asura_Matchmaking_System::s_pxHostCalculator;
//   0x01BCF450  ASURA_MATCHMAKING_STATE Asura_Matchmaking_System::s_ePreviousMatchmakingState;
//   0x01BCF454  float Asura_Matchmaking_System::s_fMatchQualityThreshold;
//   0x01BCF458  bool Asura_Matchmaking_System::s_bInitialised;
//   0x01BCF45C  ASURA_MATCHMAKING_STATE Asura_Matchmaking_System::s_eMatchmakingState;
//   0x01BCF460  bool Asura_Matchmaking_System::s_bShowDebugOutput;
//   0x01BCF464  float Asura_Matchmaking_System::s_fMinMQ;
//   0x01BCF468  float Asura_Matchmaking_System::s_fPingScaleError;
//   0x01BCF46C  void (__cdecl *Asura_Matchmaking_System::s_pfnProjectCallback)(ASURA_MATCHMAKING_EVENT, const void *);
//   0x01BCF470  void (__cdecl *Asura_Matchmaking_System::s_pfnAsuraCallback)(ASURA_MATCHMAKING_EVENT, const void *);

// pdbx: functions the PDB places in Asura_Matchmaking_System.obj whose lines are in other files (or that have none):
//   0x010B9E90  Asura_Lobby_System::GetNumSearchResults  c:\sourcecode\asura_root\asura\independent\network\online\asura_lobby.h:627
//   0x010B9ED0  Asura_Lobby_System::GetSearchState  c:\sourcecode\asura_root\asura\independent\network\online\asura_lobby.h:662
//   0x010BAF70  Asura_Lobby_ListEntry::GetPing  c:\sourcecode\asura_root\asura\independent\network\online\asura_lobby.h:1848
//   0x010BAFC0  Asura_Lobby_ListEntry::GetDescription  c:\sourcecode\asura_root\asura\independent\network\online\asura_lobby.h:1849
//   0x010B9B90  Asura_Matchmaking_States::Asura_Matchmaking_States  c:\sourcecode\asura_root\asura\independent\network\online\asura_matchmaking_system.h:67
//   0x010BB7B0  Asura_Matchmaking_System::HasErrorOccurred  c:\sourcecode\asura_root\asura\independent\network\online\asura_matchmaking_system.h:98
//   0x010BC810  Asura_Matchmaking_System::ShouldPromptToCreateGame  c:\sourcecode\asura_root\asura\independent\network\online\asura_matchmaking_system.h:99
//   0x010BA1D0  Asura_Matchmaking_System::GetForceHost  c:\sourcecode\asura_root\asura\independent\network\online\asura_matchmaking_system.h:124
//   0x010BDD70  Asura_Maths::Max<unsigned int>  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:57
//   0x010BDE50  Asura_Maths::Max<int>  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:57
//   0x010BDF30  Asura_Maths::Max<float>  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:57
//   0x010BDDE0  Asura_Maths::Min<unsigned int>  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:63
//   0x010BDEC0  Asura_Maths::Min<int>  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:63
//   0x010BDFA0  Asura_Maths::Min<float>  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:63
//   0x010BB2F0  Asura_Maths::Abs  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:68
//   0x010BBDE0  Asura_Maths::FloatToInt_Near  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:285
