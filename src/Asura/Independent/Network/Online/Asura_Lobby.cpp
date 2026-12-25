#include "Network/Online/Asura_Lobby.h"
#include "Network/Online/Asura_Lobby_Types.h"
#include "Network/Online/Asura_Merit.h"
#include "Network/Online/API/Asura_NetAPIManager.h"
#include "Network/Online/Asura_Chat.h"
#include "Network/Online/Asura_FriendsList.h"
#include "Network/Online/Asura_Matchmaking_System.h"
#include "Network/Asura_NetLinkManager.h"
#include "Core/Asura_Encrypt.h"
#include "Core/Asura_SortAndSearch.h"
#include "Core/Asura_StringBuffer.h"
#include "Core/Asura_Time_System.h"
#include "Core/Asura_Timers.h"
#include "Core/Asura_Multithread.h"
#include "Debugging/Asura_CPUProfile_Renderer.h"
#include "Debugging/Asura_DebugText.h"
#include "Debugging/Asura_Logfile.h"
#include "Interface/Asura_CommandConsole.h"
#include "Network/Steamworks/Asura_PC_SteamworksServer.h"
#include <float.h>

#define ASURA_LOBBY_MAX_PLAYERS 12
#define ASURA_LOBBY_MAX_TEAMS 4
#define ASURA_LOBBY_MAX_SEARCH_RESULTS 100
#define ASURA_LOBBY_MAX_SEARCH_CRITERIA 7



// guess: INDEX; the PDB has only the names
class Asura_Lobby_Team0 { public: enum { INDEX = 0 }; };
class Asura_Lobby_Team1 { public: enum { INDEX = 1 }; };
class Asura_Lobby_Team2 { public: enum { INDEX = 2 }; };
class Asura_Lobby_Team3 { public: enum { INDEX = 3 }; };

// data: 0x01989E50
static const float fASURA_LOBBY_MIN_TIME_BETWEEN_FULL_UPDATES = 1.0f;
// data: 0x01989E54
static const float fASURA_LOBBY_CONNECTION_TIMEOUT = 30.0f;
// data: 0x01989E58
static const float fASURA_LOBBY_REGISTERING_TIMEOUT = 10.0f;
// data: 0x01989E5C
static const float fASURA_LOBBY_CREATE_TIMEOUT = 10.0f;
// data: 0x01989E60
static const float fASURA_LOBBY_INITIALISING_GAME_TIMEOUT = 30.0f;
// data: 0x01989E64
static const float fASURA_LOBBY_STARTING_GAME_TIMEOUT = 30.0f;
// data: 0x01989E68
static const float fASURA_LOBBY_ENDING_GAME_TIMEOUT = 60.0f;
// data: 0x01989E6C
static const float fASURA_LOBBY_TERMINATING_TIMEOUT = 10.0f;
// data: 0x01989E70
static const float fASURA_LOBBY_WAITFORPLAYERS_TIMEOUT = 10.0f;
// data: 0x01989E74
static const float fASURA_LOBBY_JOINING_GAME_IN_PROGRESS_TIMEOUT = 90.0f;
// data: 0x01989E78
static const float fASURA_LOBBY_MIGRATION_TIMEOUT = 30.0f;
// data: 0x01989E7C
static const float fASURA_LOBBY_PASSWORD_TIMEOUT = 30.0f;
// data: 0x01989E80
static const float fASURA_LOBBY_MIGRATION_HOST_STARTING_TIMEOUT = 20.0f;
// data: 0x01989E84
static const float fASURA_LOBBY_MIGRATION_HOST_STOPPING_TIMEOUT = 5.0f;
// data: 0x01989E88
static const float fASURA_LOBBY_RETURNING_TO_LOBBY_TIMEOUT = 10.0f;
// data: 0x01989E8C
static const float fASURA_LOBBY_POST_GAME_MARSHALLING = 15.0f;
// data: 0x01989E90
static const float fASURA_LOBBY_ATTRIB_UPDATE_INTERVAL = 2.0f;
// data: 0x01989E94
static const float fASURA_LOBBY_HOSTSCORE_NAT_SHOULDNOTHOST = 0.0f;
// data: 0x01989E98
static const float fASURA_LOBBY_HOSTSCORE_NAT_CANHOST = 0.8f;
// data: 0x01989E9C
static const float fASURA_LOBBY_HOSTSCORE_NAT_SHOULDHOST = 1.0f;
// data: 0x01BCF1C0
static Asura_Lobby_System *g_pxInstance = NULL;
// data: 0x01BCF244
static void (__cdecl *g_pfnProjectCallback)(ASURA_LOBBY_EVENT, const void *) = NULL;
// data: 0x01BCF1BA
static bool dbg_bTestMigrationDisconnectFailure = false;
// data: 0x01BCF1BB
static bool dbg_bTestMigrationConnectFailure = false;
// data: 0x01BCF1BC
static bool dbg_bTestGameConnectFailure = false;
// data: 0x01BCF1BD
static bool dbg_bDisableMigrationTimeouts = false;
// data: 0x01A2F618
unsigned char Asura_Lobby_System::s_ucLargestPartySize = 1;
// data: 0x01A2F619
bool Asura_Lobby_System::s_bNeedUDPConnection = true;
// data: 0x01A2F61A
unsigned char Asura_Lobby_System::s_ucLocalPlayerRequestedTeam = 4;
// data: 0x01A2F61B
bool Asura_Lobby_System::s_bFinishedPostGameState = true;
// data: 0x01A2F61C
unsigned int Asura_Lobby_System::s_uMaxBlacklistEntries = 32;
// data: 0x01A2F620
ASURA_LOBBY_GAME_COMPLETION_STATUS Asura_Lobby_System::s_eGameCompletionStatus = ASURA_LOBBY_GAME_COMPLETION_UNSET;
// data: 0x01A2F624
float Asura_Lobby_System::s_fGameCompletionRatioDVS = 0.5f;
// data: 0x01A2F628
unsigned short Asura_Lobby_System::s_uListenTCPPort = 27010;
// data: 0x01BCF099
unsigned char Asura_Lobby_System::s_ucMOTDChannel = 0;
// data: 0x01BCF09A
bool Asura_Lobby_System::s_bRegistered = false;
// data: 0x01BCF09B
bool Asura_Lobby_System::s_bLocalClientReceivedFirstUpdate = false;
// data: 0x01BCF0BC
unsigned int Asura_Lobby::s_uNumTeams = 0;
// data: 0x01BCF0C0
Asura_GameCompletionHistory *Asura_Lobby_System::s_pxGameCompletionHistory = NULL;
// data: 0x01BCF0C4
unsigned int Asura_Lobby_System::s_uNumHostScoreItems = 0;
// data: 0x01BCF0C8
Asura_Lobby_HostScoreCalculator_Item *Asura_Lobby_System::s_apxHostCalculatorItems[4] = { 0 };
// data: 0x01BCF0D8
Asura_Lobby_ServerBlacklist *Asura_Lobby_System::s_pxServerBlacklist = NULL;
// data: 0x01BCF0DC
unsigned int Asura_Lobby_System::s_uIndexOfLobbyToJoin = 0;
// data: 0x01BCF0E0
int (__cdecl *Asura_Lobby_System::s_pfnProjectLocalSortComparator)(const Asura_Lobby_ListEntry &, const Asura_Lobby_ListEntry &) = NULL;
// data: 0x01BCF0E4
unsigned short *Asura_Lobby_System::s_pusLocallySortedSearchResults = NULL;
// data: 0x01BCF0E8
Asura_Lobby_ListEntry *Asura_Lobby_System::s_pxSearchResults = NULL;
// data: 0x01BCF0EC
unsigned int Asura_Lobby_System::s_uNumSearchCriteria = 0;
// data: 0x01BCF0F0
Asura_Lobby_SearchCriterion *Asura_Lobby_System::s_pxSearchCriteria = NULL;
// data: 0x01BCF0F4
bool (__cdecl *Asura_Lobby_System::s_pfnProjectClientMessageHandler)(unsigned short, unsigned short, const char *) = NULL;
// data: 0x01BCF0F8
bool (__cdecl *Asura_Lobby_System::s_pfnProjectServerMessageHandler)(const Asura_ReliableConnectionID &, unsigned short, unsigned short, const char *) = NULL;
// data: 0x01BCF0FC
float Asura_Lobby_System::s_fUpdateTimestamp = 0.0f;
// data: 0x01BCF100
float Asura_Lobby_System::s_fTimeSyncTimer = 0.0f;
// data: 0x01BCF104
float Asura_Lobby_System::s_fUpdateMessageTimer = 0.0f;
// data: 0x01BCF108
float Asura_Lobby_System::s_fStateTimer = 0.0f;
// data: 0x01BCF10C
ASURA_LOBBY_STATE Asura_Lobby_System::s_ePreMigrationState = ASURA_LOBBY_STATE_INVALID;
// data: 0x01BCF110
ASURA_LOBBY_STATE Asura_Lobby_System::s_ePendingState = ASURA_LOBBY_STATE_INVALID;
// data: 0x01BCF114
int Asura_Lobby_System::s_iEarlyInitNDRReason = 0;
// data: 0x01BCF118
bool Asura_Lobby_System::s_bAllowJoinInProgress = false;
// data: 0x01BCF119
bool Asura_Lobby_System::s_bLocalPlayerDataChanged = false;
// data: 0x01BCF11A
bool Asura_Lobby_System::s_bJoiningGameInProgress = false;
// data: 0x01BCF11B
bool Asura_Lobby_System::s_bUseRankedLobbies = false;
// data: 0x01BCF11C
wchar_t *Asura_Lobby_System::s_wszMOTD = NULL;
// data: 0x01BCF120
char Asura_Lobby_System::s_acGameAddress[40] = { 0 };
// data: 0x01BCF148
bool Asura_Lobby_System::s_bForceTeamBalancingInGame = false;
// data: 0x01BCF149
bool Asura_Lobby_System::s_bForceTeamBalancingPreGame = false;
// data: 0x01BCF14A
bool Asura_Lobby_System::s_bLocalPlayerReady = false;
// data: 0x01BCF14B
bool Asura_Lobby_System::s_bInvitedToGame = false;
// data: 0x01BCF14C
Asura_Lobby *Asura_Lobby_System::s_pxLobby = NULL;
// data: 0x01BCF150
unsigned char Asura_Lobby_System::s_aucProjectClientData[16] = { 0 };
// data: 0x01BCF160
int Asura_Lobby_System::s_iLocalPlayerSkill = 0;
// data: 0x01BCF164
int Asura_Lobby_System::s_iNetworkDisconnectReason = 0;
// data: 0x01BCF168
wchar_t Asura_Lobby_System::s_awcLocalPlayerName[32] = { 0 };
// data: 0x01BCF1A8
ASURA_LOBBY_SEARCHSTATE Asura_Lobby_System::s_eSearchState = ASURA_LOBBY_SEARCHSTATE_NOT_SEARCHING;
// data: 0x01BCF1AC
ASURA_LOBBY_STATE Asura_Lobby_System::s_eLobbyState = ASURA_LOBBY_STATE_INVALID;
// data: 0x01BCF1B0
unsigned int Asura_Lobby_System::s_uNumSearchResults = 0;
// data: 0x01BCF1B4
float Asura_Lobby_System::s_fStateTime = 0.0f;
// data: 0x01BCF1B8
bool Asura_Lobby_System::s_bInvitationPending = false;
// data: 0x01BCF1B9
bool Asura_Lobby_System::s_bInitialised = false;
// data: 0x01BCF1BE
bool Asura_Lobby_System::s_bAllowReturnToLobbyAfterGame = false;
// data: 0x01BCF1BF
bool Asura_Lobby_System::s_bDontReturnToLobbyOnce = false;
// data: 0x01BCF1C4
bool Asura_Lobby_System::s_bShowDebugOutput = false;
// data: 0x01BCF1C5
bool Asura_Lobby_System::s_bPlatformCreateDone = false;
// data: 0x01BCF1C6
bool Asura_Lobby_System::s_bLocalPlayerInGame = false;
// data: 0x01BCF1C7
bool Asura_Lobby_Player::s_bShowDebugOutputProjectData = false;
// data: 0x01BCF1C8
unsigned char Asura_Lobby_System::s_ucLocalRound = 0;
// data: 0x01BCF1C9
bool Asura_Lobby_System::s_bIsHostingDedicatedServer = false;
// data: 0x01BCF1CA
bool Asura_Lobby_System::s_bConnectedToDedicatedServer = false;
// data: 0x01BCF1CB
bool Asura_Lobby_System::s_bMigrateOnDeadHostInGame = false;
// data: 0x01BCF1CC
ASURA_LOBBY_SEARCH Asura_Lobby_System::s_eLobbySearchType = ASURA_LOBBY_SEARCH_P2PLOBBY;
// data: 0x01BCF1D0
__int64 Asura_Lobby_System::s_xAttribUpdateInterval = 0;
// data: 0x01BCF1D8
wchar_t Asura_Lobby_System::s_wszPassword[32] = { 0 };
// data: 0x01BCF218
Asura_Lobby_HostScoreCalculator_Item **Asura_Lobby_System::s_ppxHostCalculatorItems = NULL;
// data: 0x01BCF21C
ASURA_LOBBY_HOST_MIGRATIONSTATE Asura_Lobby_System::s_eHostMigrationState = ASURA_LOBBY_HOST_MIGRATIONSTATE_NONE;
// data: 0x01BCF220
ASURA_LOBBY_CLIENT_MIGRATIONSTATE Asura_Lobby_System::s_eClientMigrationState = ASURA_LOBBY_CLIENT_MIGRATIONSTATE_NONE;
// data: 0x01BCF224
bool Asura_Lobby_System::s_bMigrateOnDeadHost = false;
// data: 0x01BCF225
bool Asura_Lobby_System::s_bMigrateOnGameStart = false;
// data: 0x01BCF226
bool Asura_Lobby_System::s_bMigratingGame = false;
// data: 0x01BCF227
bool Asura_Lobby_System::s_bMigrateGame = false;
// data: 0x01BCF228
float Asura_Lobby_System::s_fHostMigrationTimeout = 0.0f;
// data: 0x01BCF22C
unsigned int Asura_Lobby_System::s_uGameCompletionHostedDVS = 0;
// data: 0x01BCF230
unsigned int Asura_Lobby_System::s_uGameCompletionStartedDVS = 0;
// data: 0x01BCF234
unsigned int Asura_Lobby_System::s_uGameCompletionCompletedDVS = 0;
// data: 0x01BCF238
bool Asura_Lobby_System::s_bPlatformInitialisingGameConnectionDone = false;
// data: 0x01BCF239
bool Asura_Lobby_System::s_bStartNextGameImmediately = false;
// data: 0x01BCF23C
Asura_ReliableSocket_Listener *Asura_Lobby_System::s_pxHostSocket = NULL;
// data: 0x01BCF240
Asura_ReliableSocket_Client *Asura_Lobby_System::s_pxClientSocket = NULL;
// data: 0x01BCF2A2
static bool g_bShouldWriteMarshalingWaitDebug = false;
// data: 0x01BCF2A3
static bool g_bShouldWritePostGameWaitDebug = false;











// match: 0x0109C3C0
static const char *LobbyStateToString(ASURA_LOBBY_STATE eState)
{
    switch (eState) {

        case ASURA_LOBBY_STATE_INVALID: { return "Invalid"; }
        case ASURA_LOBBY_STATE_CREATING: { return "Creating"; }
        case ASURA_LOBBY_STATE_PRE_GAME: { return "Pre Game"; }
        case ASURA_LOBBY_STATE_JOINING_WAIT_FOR_PASSWORD: { return "Wait For Password"; }
        case ASURA_LOBBY_STATE_JOINING_PLATFORM_EARLY_INIT: { return "Platform Early Init"; }
        case ASURA_LOBBY_STATE_JOINING_WAIT_FOR_CONNECTION: { return "Wait For Connection"; }
        case ASURA_LOBBY_STATE_JOINING_PLATFORM_LATE_INIT: { return "Platform Late Init"; }
        case ASURA_LOBBY_STATE_MIGRATING_DEADHOST: { return "Migrating Deadhost"; }
        case ASURA_LOBBY_STATE_MIGRATING_PREGAME: { return "Migrating Pregame"; }
        case ASURA_LOBBY_STATE_MIGRATING_TEST: { return "Migration Test"; }
        case ASURA_LOBBY_STATE_MIGRATING_GAME: { return "Migrating Game"; }
        case ASURA_LOBBY_STATE_WAITING_FOR_PLAYERS: { return "Waiting For Players"; }
        case ASURA_LOBBY_STATE_REGISTERING: { return "Registering"; }
        case ASURA_LOBBY_STATE_INITIALISING_GAME_CONNECTION: { return "Initialising Game"; }
        case ASURA_LOBBY_STATE_STARTING_GAME: { return "Starting Game"; }
        case ASURA_LOBBY_STATE_PLAYING_GAME: { return "Playing Game"; }
        case ASURA_LOBBY_STATE_ENDING_GAME: { return "Ending Game"; }
        case ASURA_LOBBY_STATE_POST_GAME: { return "Post Game"; }
        case ASURA_LOBBY_STATE_RETURNING_TO_LOBBY: { return "Returning To Lobby"; }
        case ASURA_LOBBY_STATE_TERMINATING: { return "Terminating"; }
    }


    return "Unknown";
}
// match: 0x0109C540
static const char *LobbyGameStateToString(ASURA_LOBBY_GAMESTATE eGameState) {
    switch (eGameState) {

        case ASURA_LOBBY_GAMESTATE_INVALID: { return "Invalid"; }
        case ASURA_LOBBY_GAMESTATE_MIGRATION: { return "Migration"; }
        case ASURA_LOBBY_GAMESTATE_MIGRATION_TEST: { return "MigrationTest"; }
        case ASURA_LOBBY_GAMESTATE_REGISTERING: { return "Registering"; }
        case ASURA_LOBBY_GAMESTATE_INITIALISING: { return "Initialising"; }
        case ASURA_LOBBY_GAMESTATE_STARTING: { return "Starting"; }
        case ASURA_LOBBY_GAMESTATE_PLAYING: { return "Playing"; }
        case ASURA_LOBBY_GAMESTATE_ENDING: { return "Ending"; }
        case ASURA_LOBBY_GAMESTATE_MIGRATING_GAME: { return "MigratingGame"; }
    }


    return "Unknown";
}
// match: 0x0109C620
static const char *HostMigratingStateToString(ASURA_LOBBY_HOST_MIGRATIONSTATE eState) {
    switch (eState) {

        case ASURA_LOBBY_HOST_MIGRATIONSTATE_NONE: { return "None"; }
        case ASURA_LOBBY_HOST_MIGRATIONSTATE_STARTING: { return "Starting"; }
        case ASURA_LOBBY_HOST_MIGRATIONSTATE_STOPPING: { return "Stopping"; }
    }


    return "Unknown";
}
// match: 0x0109C6A0
static const char *ClientMigratingStateToString(ASURA_LOBBY_CLIENT_MIGRATIONSTATE eState) {
    switch (eState) {

        case ASURA_LOBBY_CLIENT_MIGRATIONSTATE_NONE: { return "None"; }
        case ASURA_LOBBY_CLIENT_MIGRATIONSTATE_DISCONNECTING: { return "Disconnecting"; }
        case ASURA_LOBBY_CLIENT_MIGRATIONSTATE_FINDHOST: { return "FindHost"; }
        case ASURA_LOBBY_CLIENT_MIGRATIONSTATE_CONNECTING: { return "Connecting"; }
    }


    return "Unknown";
}




// match: 0x010A1C60
static ASURA_RELIABLE_SOCKET_DISCONNECT_REASON ConvertDisconnectReason(int iNDR)
{
    ASURA_RELIABLE_SOCKET_DISCONNECT_REASON eReason;
    switch (iNDR) {

        case ASURA_NDR_NOTDISCONNECTED: { eReason = ASURA_RS_DISCONNECT_SHUTDOWN; break; }
        case ASURA_NDR_SERVERQUIT: { eReason = ASURA_RS_DISCONNECT_SHUTDOWN; break; }
        case ASURA_NDR_SERVERKICK: { eReason = ASURA_RS_DISCONNECT_REJECTED; break; }
        case ASURA_NDR_TIMEOUT: { eReason = ASURA_RS_DISCONNECT_TIMEOUT; break; }
        case ASURA_NDR_SERVERFULL: { eReason = ASURA_RS_DISCONNECT_SERVER_FULL; break; }
        case ASURA_NDR_VERSION: { eReason = ASURA_RS_DISCONNECT_WRONG_VERSION; break; }
        case ASURA_NDR_RELIABLESOCKET_ERROR: { eReason = ASURA_RS_DISCONNECT_SOCKET_ERROR; break; }
        case ASURA_NDR_MATCHMAKING_SERVERQUIT: { eReason = ASURA_RS_DISCONNECT_MATCHMAKING_SERVERQUIT; break; }
        case ASURA_NDR_MISSING_CONTENT: { eReason = ASURA_RS_DISCONNECT_MISSING_CONTENT; break; }
        default: { eReason = ASURA_RS_DISCONNECT_UNKNOWN; break; }
    }
    return eReason;
}

















// match: 0x010981E0
Asura_Lobby_HostScoreCalculator::Asura_Lobby_HostScoreCalculator(Asura_Lobby_HostScoreCalculator_Item **ppxItems)
: m_cScore(0), m_ucNumItems(0), m_bItemsChanged(false), m_fDebugScore(0.0f), m_fZ0(1.0f), m_fZ1(2.0f), m_fBands(10.0f)
{
    AddItems(ppxItems);




}








// match: 0x01098360
Asura_Lobby_HostScoreCalculator::Asura_Lobby_HostScoreCalculator(Asura_Lobby_HostScoreCalculator_Item **ppxItems, float fZ0, float fZ1, float fBands)
: m_cScore(0), m_ucNumItems(0), m_bItemsChanged(false), m_fDebugScore(0.0f), m_fZ0(fZ0), m_fZ1(fZ1), m_fBands(fBands)
{
    AddItems(ppxItems);




}
// match: 0x01098430
bool Asura_Lobby_HostScoreCalculator::AddItems(Asura_Lobby_HostScoreCalculator_Item **ppxItems) {
    bool bResult = true;

    if (ppxItems != NULL) {

        unsigned int uItem = 0;
        while (ppxItems != NULL && ppxItems[uItem] != NULL && m_ucNumItems < 3) {

            Asura_Lobby_HostScoreCalculator_Item *pxItem = ppxItems[uItem++];
            if (pxItem != NULL) {

                m_apxItems[m_ucNumItems++] = pxItem;
                m_bItemsChanged = true;
            }
        }

        if (ppxItems[uItem] != NULL) {

            ASURA_ASSERTF(false, "Host score calculator full (%d entries)", m_ucNumItems);
            bResult = false;
        }

        Update();

    } else {

        bResult = false;
    }

    return bResult;
}
// match: 0x010985C0
bool Asura_Lobby_HostScoreCalculator::Update()
{
    bool bChanged = m_bItemsChanged ? true : false;
    for (unsigned char c = 0; c < m_ucNumItems; c++) {

        if (m_apxItems[c]->HasScoreChanged()) {

            bChanged = true;
            break;
        }
    }

    if (bChanged) {

        if (m_bItemsChanged) { m_bItemsChanged = false; }

        char cOldScore = m_cScore;
        CalculateScore();

        return cOldScore != m_cScore;
    }

    return false;
}


// match: 0x010986E0
void Asura_Lobby_HostScoreCalculator::CalculateScore()
{

    float fMean = 0.0f;
    float fMin = LargeFloat;
    for (unsigned char c = 0; c < m_ucNumItems; c++) {

        float fScore = m_apxItems[c]->CalculateScore();

        ASURA_ASSERTF((fScore <= 1.0f) && (fScore >= 0.0f), "Calc ignoring invalid Host Score (%f)", fScore);
        if (fScore > 1.0f || fScore < 0.0f) { continue; }

        fMean += fScore;
        if (fScore < fMin) { fMin = fScore; }
    }

    fMean /= m_ucNumItems;

    float fScore = (m_fZ0 * fMean + m_fZ1 * fMin) / (m_fZ0 + m_fZ1);
    m_cScore = static_cast<char>(Asura_Maths::FloatToInt_Ceil(fScore * m_fBands));


    m_fDebugScore = fScore;


}
// match: 0x01098A20
void Asura_Lobby_HostScoreCalculator::UpdateDebugOutput(unsigned int &uX, unsigned int &uY) const
{

    Asura_DebugText::AddTextBlock(uX, uY++, 0xFFFFFFFF, 0, "Overall Host Score Band: %d", m_cScore);
    Asura_DebugText::AddTextBlock(uX, uY++, 0xFFFFFFFF, 0, "Overall Host Score: %f", m_fDebugScore);


    for (unsigned char c = 0; c < m_ucNumItems; c++) { m_apxItems[c]->UpdateDebugOutput(uX, uY); }
}






// match: 0x01098B70
Asura_Lobby_HostScoreCalculator_Item_Completion::Asura_Lobby_HostScoreCalculator_Item_Completion()
: m_fNoDataValue(0.5f), m_fMinInput(0.2f), m_fMaxInput(1.0f)
{
}
// match: 0x01098E50
Asura_Lobby_HostScoreCalculator_Item_Completion::Asura_Lobby_HostScoreCalculator_Item_Completion(float fMinInput, float fMaxInput, float fNoDataValue)
{
    if (fMinInput >= 0.0f && fMaxInput <= 1.0f && fMinInput < fMaxInput && fNoDataValue >= fMaxInput && fNoDataValue <= fMaxInput) {

        m_fMinInput = fMinInput;
        m_fMaxInput = fMaxInput;
        m_fNoDataValue = fNoDataValue;

    } else {

        ASURA_ASSERT(false, "Invalid combination");
    }
}
// match: 0x01098F90
float Asura_Lobby_HostScoreCalculator_Item_Completion::CalculateScore()
{
    Asura_GameCompletionHistory &xHistory = Asura_GameCompletionHistory::GetInstance();
    return xHistory.IsDataInitialised() ? Asura_Maths::ClampToRange(xHistory.GetAdjustedCompletionRatio() - m_fMinInput, 0.0f, m_fMaxInput - m_fMinInput) / (m_fMaxInput - m_fMinInput) : m_fNoDataValue;
}
// match: 0x010990E0
void Asura_Lobby_HostScoreCalculator_Item_Completion::UpdateDebugOutput(unsigned int &uX, unsigned int &uY)
{

    Asura_GameCompletionHistory &xHistory = Asura_GameCompletionHistory::GetInstance();
    if (xHistory.IsDataInitialised()) {

        float fRaw = xHistory.GetAdjustedCompletionRatio();
        Asura_DebugText::AddTextBlock(uX, uY++, 0xFFFFFFFF, 0, "Completion - Raw: %.4f Score: %.4f", fRaw, CalculateScore());

    } else {

        Asura_DebugText::AddTextBlock(uX, uY++, 0xFFFFFFFF, 0, "Completion - Raw: [Unavailable] Score: %.4f", CalculateScore());
    }

}








// data: 0x01989EA0
static const unsigned int g_auBuckets[10] = { 0, 32, 64, 96, 160, 256, 512, 1024, 5000, 10000 };



// match: 0x01099240
Asura_Lobby_HostScoreCalculator_Item_QoS::Asura_Lobby_HostScoreCalculator_Item_QoS()
: m_uUploadBandwidth(0), m_uNoDataInput(0x20000)
{
    InitBuckets(g_auBuckets, 10);
}

// match: 0x01099340
Asura_Lobby_HostScoreCalculator_Item_QoS::Asura_Lobby_HostScoreCalculator_Item_QoS(unsigned int uNoDataInput, const unsigned int *puBuckets, unsigned int uNumBuckets)
: m_uUploadBandwidth(0), m_uNoDataInput(uNoDataInput)
{
    InitBuckets(puBuckets, uNumBuckets);
}
// match: 0x010993D0
Asura_Lobby_HostScoreCalculator_Item_QoS::~Asura_Lobby_HostScoreCalculator_Item_QoS()
{
    if (m_puBuckets != NULL) {

        delete[] m_puBuckets;
        m_puBuckets = NULL;
    }
}
// match: 0x01099470
void Asura_Lobby_HostScoreCalculator_Item_QoS::InitBuckets(const unsigned int *puBuckets, unsigned int uNumBuckets)
{
    m_uNumBuckets = uNumBuckets;
    m_puBuckets = new unsigned int[m_uNumBuckets];
    unsigned int uBucket = 0;
    while (uBucket < m_uNumBuckets) {

        m_puBuckets[uBucket] = puBuckets[uBucket];
        uBucket++;
    }
}
// match: 0x01099560
float Asura_Lobby_HostScoreCalculator_Item_QoS::CalculateScore()
{
    m_uUploadBandwidth = Asura_NetLinkManager::GetApproxUploadBandwidth();
    unsigned int uUploadBandwidth = m_uUploadBandwidth == 0 ? m_uNoDataInput : m_uUploadBandwidth;

    unsigned int uBucket;
    for (uBucket = 1; uBucket < m_uNumBuckets && uUploadBandwidth > GetBucketAsKBits(uBucket); uBucket++) { }
    bool bOutsideRange = uBucket > m_uNumBuckets - 2;
    float fPara = bOutsideRange ? 0.0f : static_cast<float>(uUploadBandwidth - GetBucketAsKBits(uBucket - 1)) / static_cast<float>(GetBucketAsKBits(uBucket) - GetBucketAsKBits(uBucket - 1));
    const float fBucketValue = 1.0f / static_cast<float>(m_uNumBuckets - 2);
    return fPara * fBucketValue + static_cast<float>(Asura_Maths::Min<unsigned int>(uBucket - 1, 8)) * fBucketValue;
}
// match: 0x010997A0
bool Asura_Lobby_HostScoreCalculator_Item_QoS::HasScoreChanged()
{
    return Asura_NetLinkManager::GetApproxUploadBandwidth() != m_uUploadBandwidth;
}
// match: 0x01099800
void Asura_Lobby_HostScoreCalculator_Item_QoS::UpdateDebugOutput(unsigned int &uX, unsigned int &uY)
{

    unsigned int uRaw = Asura_NetLinkManager::GetApproxUploadBandwidth();
    if (uRaw == 0) {

        Asura_DebugText::AddTextBlock(uX, uY++, 0xFFFFFFFF, 0, "QoS - Raw: [Unavailable] Score: %.4f", CalculateScore());

    } else {

        Asura_DebugText::AddTextBlock(uX, uY++, 0xFFFFFFFF, 0, "QoS - Raw: %dbps Score: %.4f", uRaw, CalculateScore());
    }

}
// match: 0x01099930
unsigned int Asura_Lobby_HostScoreCalculator_Item_QoS::GetBucketAsKBits(unsigned int uBucket)
{
    if (uBucket < m_uNumBuckets) {

        return m_puBuckets[uBucket] << 10;

    } else {

        ASURA_ASSERTF(false, "Invalid Bucket %d", uBucket);
        return 0;
    }

}
// match: 0x01099A20
Asura_Lobby_HostScoreCalculator_Item_NAT::Asura_Lobby_HostScoreCalculator_Item_NAT()
: m_fLastScore(0.0f)
{

}
// match: 0x01099B60
float Asura_Lobby_HostScoreCalculator_Item_NAT::CalculateScore()
{
    const Asura_Lobby *pxLobby = Asura_Lobby_System::GetLobby();
    if (pxLobby != NULL) {

        Asura_Lobby_Player *pxMe = pxLobby->FindLocalPlayer();
        unsigned int uMyNAT = pxMe != NULL ? pxMe->GetNATType() : ASURA_LOBBY_NATTYPE_UNKNOWN;
        if (uMyNAT == ASURA_LOBBY_NATTYPE_STRICT || uMyNAT == ASURA_LOBBY_NATTYPE_UNKNOWN) {


            return fASURA_LOBBY_HOSTSCORE_NAT_SHOULDNOTHOST;
        }

        if (uMyNAT == ASURA_LOBBY_NATTYPE_OPEN) {


            return fASURA_LOBBY_HOSTSCORE_NAT_SHOULDHOST;
        }


        Asura_Lobby_Player *pxHost = pxLobby->FindPlayer(pxLobby->GetHostID());
        unsigned int uOldHostNAT = pxHost != NULL ? pxHost->GetNATType() : ASURA_LOBBY_NATTYPE_UNKNOWN;

        bool bAnyPlayerHasStrictNAT = false;
        for (unsigned int i = 0; i < pxLobby->GetNumPlayers(); i++) {

            if (pxLobby->GetPlayerByIndex(i).GetNATType() == ASURA_LOBBY_NATTYPE_STRICT) { bAnyPlayerHasStrictNAT = true; }
        }

        if (!bAnyPlayerHasStrictNAT || uOldHostNAT >= ASURA_LOBBY_NATTYPE_MODERATE) {

            return fASURA_LOBBY_HOSTSCORE_NAT_CANHOST;

        } else {

            return fASURA_LOBBY_HOSTSCORE_NAT_SHOULDNOTHOST;
        }

    } else {

        return fASURA_LOBBY_HOSTSCORE_NAT_SHOULDNOTHOST;
    }
}
// match: 0x01099D10
bool Asura_Lobby_HostScoreCalculator_Item_NAT::HasScoreChanged()
{
    float fNewScore = CalculateScore();
    if (fNewScore != m_fLastScore) {

        m_fLastScore = fNewScore;
        return true;
    }
    return false;
}
// match: 0x01099DB0
void Asura_Lobby_HostScoreCalculator_Item_NAT::UpdateDebugOutput(unsigned int &uX, unsigned int &uY)
{

    unsigned int uMyNAT = 0;

    const Asura_Lobby *pxLobby = Asura_Lobby_System::GetLobby();
    if (pxLobby != NULL) {

        Asura_Lobby_Player *pxMe = pxLobby->FindLocalPlayer();
        uMyNAT = pxMe != NULL ? pxMe->GetNATType() : ASURA_LOBBY_NATTYPE_UNKNOWN;
    }

    if (uMyNAT == ASURA_LOBBY_NATTYPE_OPEN) { Asura_DebugText::AddTextBlock(uX, uY++, 0xFFFFFFFF, 0, "NAT - My NAT: [Open] Score: %.4f", CalculateScore()); }
    else if (uMyNAT == ASURA_LOBBY_NATTYPE_MODERATE) { Asura_DebugText::AddTextBlock(uX, uY++, 0xFFFFFFFF, 0, "NAT - My NAT: [Moderate] Score: %.4f", CalculateScore()); }
    else if (uMyNAT == ASURA_LOBBY_NATTYPE_STRICT) { Asura_DebugText::AddTextBlock(uX, uY++, 0xFFFFFFFF, 0, "NAT - My NAT: [Strict] Score: %.4f", CalculateScore()); }
    else { Asura_DebugText::AddTextBlock(uX, uY++, 0xFFFFFFFF, 0, "NAT - My NAT: [Unknown] Score: %.4f", CalculateScore()); }

}



// match: 0x0109A020
Asura_Lobby_ServerBlacklist::Asura_Lobby_ServerBlacklist(unsigned int uMaxEntries)
    : m_uCurrentEntry(8), m_uNumEntries(0), m_uMaxEntries(uMaxEntries)


{
    ASURA_ASSERT(uMaxEntries, "invalid value");
    m_puEntries = new unsigned __int64[uMaxEntries];
    if (m_puEntries != NULL) {

        Asura_Mem::Set(m_puEntries, 0, uMaxEntries * sizeof(unsigned __int64));

    } else {

        m_uMaxEntries = 1;
        m_puEntries = new unsigned __int64[1];
    }
}
// match: 0x0109A1B0
Asura_Lobby_ServerBlacklist::~Asura_Lobby_ServerBlacklist()
{
    delete[] m_puEntries;
}
// match: 0x0109A220
void Asura_Lobby_ServerBlacklist::AddEntry(const Asura_Lobby_ListEntry &xEntry)
{
    if (FindEntry(xEntry)) {

        ASURA_ASSERT(false, "Blacklisted server is already on this list, this shouldn't happen");
        return;
    }

    if (++m_uCurrentEntry >= m_uMaxEntries) {

        m_uCurrentEntry = 0;
    }

    if (m_uNumEntries >= m_uMaxEntries) {

        ASURA_OUTPUT_TO_DEBUGGER("Overwriting server 0x%016llx on blacklist\n", m_puEntries[m_uCurrentEntry]);

    } else {

        m_uNumEntries++;
    }

    ASURA_OUTPUT_TO_DEBUGGER("Adding server 0x%016llx to blacklist\n", xEntry.GetLobbyId());

    m_puEntries[m_uCurrentEntry] = xEntry.GetLobbyId();
}
// match: 0x0109A3A0
bool Asura_Lobby_ServerBlacklist::FindEntry(const Asura_Lobby_ListEntry &xEntry) const
{
    return FindEntry(xEntry.GetLobbyId());
}
// match: 0x0109A420
bool Asura_Lobby_ServerBlacklist::FindEntry(const unsigned __int64 &uEntry) const
{
    unsigned int uNumEntries = m_uNumEntries;
    unsigned int uCurrentEntry = m_uCurrentEntry;
    while (uNumEntries--) {

        if (m_puEntries[uCurrentEntry] == uEntry) {

            return true;
        }

        if (uCurrentEntry == 0) {

            uCurrentEntry = m_uMaxEntries;
        }
        uCurrentEntry--;
    }

    return false;
}

// match: 0x0109A520
void Asura_Lobby_ServerBlacklist::DebugListEntries()
{
    ASURA_OUTPUT_TO_DEBUGGER("Blacklist contains %d server(s)\n", m_uNumEntries);

    unsigned int uNumEntries = m_uNumEntries;
    unsigned int uCurrentEntry = m_uCurrentEntry;
    while (uNumEntries--) {

        ASURA_OUTPUT_TO_DEBUGGER("Server %d: 0x%016llx\n", uNumEntries, m_puEntries[uCurrentEntry]);

        if (uCurrentEntry == 0) {

            uCurrentEntry = m_uMaxEntries;
        }
        uCurrentEntry--;
    }
}




// match: 0x0109A610
Asura_Lobby_System::Asura_Lobby_System()
{
    Asura_NetAPIManager::InstanceHelper::Set<Asura_Lobby_System>(g_pxInstance, this);
}
// match: 0x0109A880
Asura_Lobby_System::~Asura_Lobby_System()
{
    Asura_NetAPIManager::InstanceHelper::Clear<Asura_Lobby_System>(g_pxInstance);
}
// match: 0x0109A8E0
void Asura_Lobby_System::Initialise()
{
    if (!Asura_NetLinkManager::IsConnected() && !Asura_NetLinkManager::IsConnecting()) {

        ASURA_ASSERT(false, "Asura_Lobby_System::Initialise() called while NetLink is inactive");
        return;
    }

    ASURA_ASSERT(!s_bInitialised, "already initialised");

    ASURA_ASSERT(g_pxInstance, "No API for lobby, should be impossible");

    s_pxGameCompletionHistory = Asura_NetAPIManager::GetAPI<Asura_GameCompletionHistory>();
    ASURA_ASSERT(s_pxGameCompletionHistory, "No API for GameCompletionHistory, should be impossible");


    Asura_ReliableSocket_UnitTest();


    s_eLobbyState = ASURA_LOBBY_STATE_INVALID;
    s_ePreMigrationState = ASURA_LOBBY_STATE_INVALID;
    s_iNetworkDisconnectReason = 0;
    s_eSearchState = ASURA_LOBBY_SEARCHSTATE_NOT_SEARCHING;
    s_eHostMigrationState = ASURA_LOBBY_HOST_MIGRATIONSTATE_NONE;
    s_eClientMigrationState = ASURA_LOBBY_CLIENT_MIGRATIONSTATE_NONE;

    s_pxSearchCriteria = new Asura_Lobby_SearchCriterion[ASURA_LOBBY_MAX_SEARCH_CRITERIA];
    s_pxSearchResults = new Asura_Lobby_ListEntry[ASURA_LOBBY_MAX_SEARCH_RESULTS];
    ASURA_ASSERT(!s_pxServerBlacklist, "already allocated");
    s_pxServerBlacklist = new Asura_Lobby_ServerBlacklist(s_uMaxBlacklistEntries);

    s_pxServerBlacklist->DebugListEntries();

    s_pusLocallySortedSearchResults = new unsigned short[ASURA_LOBBY_MAX_SEARCH_RESULTS];

    s_wszPassword[0] = 0;

    ResetSortedSearchResults();


    ASURA_ASSERT(!s_uNumHostScoreItems, "already setup default host migration settings");
    s_apxHostCalculatorItems[s_uNumHostScoreItems++] = new Asura_Lobby_HostScoreCalculator_Item_Completion;
    s_apxHostCalculatorItems[s_uNumHostScoreItems++] = new Asura_Lobby_HostScoreCalculator_Item_QoS;
    s_apxHostCalculatorItems[s_uNumHostScoreItems++] = new Asura_Lobby_HostScoreCalculator_Item_NAT;
    InitialiseHostMigration(s_apxHostCalculatorItems[0]);
    SetupHostMigration(true, false, false, false);

    g_pxInstance->API_Initialise();

    s_awcLocalPlayerName[0] = 0;
    g_pxInstance->API_GetDefaultLocalPlayerName(s_awcLocalPlayerName, 32);











    s_acGameAddress[0] = 0;

    Asura_Mem::Set(s_aucProjectClientData, 0, sizeof(s_aucProjectClientData));

    s_bInitialised = true;
    s_bLocalClientReceivedFirstUpdate = false;

    s_fStateTimer = 0.0f;
    s_fStateTime = 0.0f;




    s_xAttribUpdateInterval = Asura_Timers::SecondsToTicks(fASURA_LOBBY_ATTRIB_UPDATE_INTERVAL);

    Asura_Chat_System::Initialise();
}
// match: 0x0109B290
void Asura_Lobby::AddConsoleCmdsAndVars()
{
    if (!Asura_CommandConsole::VarExists(L"Network.Lobby.NumTeams")) {

        Asura_CommandConsole::AddVar(L"Network.Lobby.NumTeams", &s_uNumTeams, 0, 0x7FFFFFFF).MakeReadOnly();
    }

}
// match: 0x0109B310
void Asura_Lobby_System::AddConsoleCmdsAndVars()
{
    if (!Asura_CommandConsole::CmdExists(L"Network.Lobby.IsEndingGame")) {

        Asura_Lobby::AddConsoleCmdsAndVars();
        Asura_Chat_System::AddConsoleCmdsAndVars();
        Asura_Matchmaking_System::AddConsoleCmdsAndVars();

        Asura_CommandConsole::AddCmd(L"Network.Lobby.IsStartingGame", ConsoleCmd_IsStartingGame);
        Asura_CommandConsole::AddCmd(L"Network.Lobby.IsEndingGame", ConsoleCmd_IsEndingGame);
        Asura_CommandConsole::AddCmd(L"Network.Lobby.IsReturningToLobby", ConsoleCmd_CanReturnToLobby);
        Asura_CommandConsole::AddCmd(L"Network.Lobby.IsCreating", ConsoleCmd_IsCreating);
        Asura_CommandConsole::AddCmd(L"Network.Lobby.IsJoining", ConsoleCmd_IsJoining);
        Asura_CommandConsole::AddCmd(L"Network.Lobby.IsPreGame", ConsoleCmd_IsPreGame);
        Asura_CommandConsole::AddCmd(L"Network.Lobby.IsSearchComplete", ConsoleCmd_IsSearchComplete);
        Asura_CommandConsole::AddCmd(L"Network.Lobby.IsMigrating", ConsoleCmd_IsMigrating);
        Asura_CommandConsole::AddCmd(L"Network.Lobby.IsError", ConsoleCmd_IsError);
        Asura_CommandConsole::AddCmd(L"Network.Lobby.IsTerminating", ConsoleCmd_IsTerminating);
        Asura_CommandConsole::AddCmd(L"Network.Lobby.IsNull", ConsoleCmd_IsLobbyNull);
        Asura_CommandConsole::AddCmd(L"Network.Lobby.IsHost", ConsoleCmd_IsHost);
        Asura_CommandConsole::AddCmd(L"Network.Lobby.IsJoiningGameInProgress", ConsoleCmd_IsJoiningGameInProgress);

        Asura_CommandConsole::AddCmd(L"Network.Lobby.RequestStartGame", ConsoleCmd_RequestStartGame);
        Asura_CommandConsole::AddCmd(L"Network.Lobby.CanStartGame", ConsoleCmd_CanStartGame);


        Asura_CommandConsole::AddCmd(L"Network.TestMigration", ConsoleCmd_TestMigration);



        Asura_CommandConsole::AddCmd(L"Network.Lobby.GetPlayerName", GetPlayerName);
        Asura_CommandConsole::AddCmd(L"Network.Lobby.IsPlayerReady", GetPlayerReadyStatus);
        Asura_CommandConsole::AddCmd(L"Network.Lobby.IsPlayerInGame", GetPlayerInGameStatus);
        Asura_CommandConsole::AddCmd(L"Network.Lobby.IsPlayerNotReady", GetPlayerNotReadyStatus);
        Asura_CommandConsole::AddCmd(L"Network.Lobby.IsPlayerAFriend", GetPlayerIsFriend);
        Asura_CommandConsole::AddCmd(L"Network.Lobby.IsPlayerBlocked", GetPlayerIsBlocked);
        Asura_CommandConsole::AddCmd(L"Network.Lobby.IsPlayerMuted", GetPlayerIsMuted);
        Asura_CommandConsole::AddCmd(L"Network.Lobby.IsPlayerTalking", GetPlayerIsTalking);
        Asura_CommandConsole::AddCmd(L"Network.Lobby.IsPlayerHost", GetPlayerIsHost);
        Asura_CommandConsole::AddCmd(L"Network.Lobby.DoPlayerListAction", DoPlayerListAction);
        Asura_CommandConsole::AddCmd(L"Network.Lobby.IsPlayerMicAttached", GetPlayerMicrophoneAttached);


        AddTeamConsoleCmdsAndVars<Asura_Lobby_Team0>();

        AddTeamConsoleCmdsAndVars<Asura_Lobby_Team1>();

        AddTeamConsoleCmdsAndVars<Asura_Lobby_Team2>();

        AddTeamConsoleCmdsAndVars<Asura_Lobby_Team3>();





        Asura_CommandConsole::AddCmd(L"Network.Lobby.ToggleReady", ConsoleCmd_ToggleReadyStatus);
        Asura_CommandConsole::AddCmd(L"Network.Lobby.LeaveLobby", ConsoleCmd_LeaveLobby);


        Asura_CommandConsole::AddCmd(L"Network.Lobby.InviteFriends", ConsoleCmd_InviteFriends);
        Asura_CommandConsole::AddCmd(L"Network.Lobby.CanInviteFriends", ConsoleCmd_CanInviteFriends);

        Asura_CommandConsole::AddCmd(L"Network.Lobby.OpenFriendsList", ConsoleCmd_OpenFriendsList);
        Asura_CommandConsole::AddCmd(L"Network.Lobby.UseRankedMatch", ConsoleCmd_UseRankedMatch);
        Asura_CommandConsole::AddCmd(L"Network.Lobby.AllowJoinInProgress", ConsoleCmd_AllowJoinInProgress);
        Asura_CommandConsole::AddCmd(L"Network.Lobby.TogglePlayerMuted", ConsoleCmd_TogglePlayerMuted);




        Asura_CommandConsole::AddVar(L"Network.Lobby.NumSearchResults", &s_uNumSearchResults, 0, 100).MakeReadOnly();
        Asura_CommandConsole::AddVar(L"Network.Lobby.ErrorCode", &s_iNetworkDisconnectReason, -1, 28).MakeReadOnly();



        Asura_CommandConsole::AddVar(L"Network.Lobby.InvitePending", &s_bInvitationPending).MakeReadOnly();
        Asura_CommandConsole::AddVar(L"Network.Lobby.InvitedToGame", &s_bInvitedToGame).MakeReadOnly();


        Asura_CommandConsole::AddVar(L"Network.Lobby.JoiningGameInProgress", &s_bJoiningGameInProgress).MakeReadOnly();
        Asura_CommandConsole::AddVar(L"Network.Lobby.IsConnectedToDedServer", &s_bConnectedToDedicatedServer).MakeReadOnly();


        Asura_CommandConsole::AddVar(L"Network.Lobby.ShowDebug", &s_bShowDebugOutput);







        const int iMaxSkill = 16;
        Asura_CommandConsole::VarBase &xVar = Asura_CommandConsole::AddVar(L"Network.Lobby.Merit.Skill", &s_iLocalPlayerSkill, 0, iMaxSkill);
        xVar.SetHelpText("Used to filter matchmaking search results. Derived from TrueSkill value, but does not affect it.");


        Asura_CommandConsole::AddVar(L"Network.Lobby.Completion.Hosted", &s_uGameCompletionHostedDVS, 0, 0x7FFFFFFF).MakeReadOnly();
        Asura_CommandConsole::AddVar(L"Network.Lobby.Completion.Started", &s_uGameCompletionStartedDVS, 0, 0x7FFFFFFF).MakeReadOnly();
        Asura_CommandConsole::AddVar(L"Network.Lobby.Completion.Completed", &s_uGameCompletionCompletedDVS, 0, 0x7FFFFFFF).MakeReadOnly();
        Asura_CommandConsole::AddVar(L"Network.Lobby.Completion.Ratio", &s_fGameCompletionRatioDVS, 0.0f, FLT_MAX).MakeReadOnly();
        Asura_CommandConsole::AddCmd(L"Network.Lobby.Completion.Reset", ConsoleCmd_ResetGameCompletion);



        Asura_CommandConsole::AddCmd(L"Network.Lobby.JoinLobby", ConsoleCmd_JoinLobby);










        Asura_CommandConsole::AddCmd(L"Network.Lobby.SetLocalNATType", ConsoleCmd_SetLocalNATType);
        {



        Asura_CommandConsole_Restrictions xRestrictions(1);

        Asura_CommandConsole::AddCmd(L"ClearPassword", ConsoleCmd_ClearPassword);
        Asura_CommandConsole::AddCmd(L"Password", ConsoleCmd_SetPassword);
        }
    }
}


// match: 0x010B41D0
template <class TEAM> void Asura_Lobby_System::AddTeamConsoleCmdsAndVars()
{
    wchar_t awcBuffer[256];

    Asura_PrintfToBfr(awcBuffer, L"%s%d", 256, true, L"Network.Lobby.GetPlayerNameTeam", TEAM::INDEX);

    if (!Asura_CommandConsole::CmdExists(awcBuffer)) {

        Asura_CommandConsole::AddCmd(awcBuffer, GetPlayerNameByTeam<TEAM>);

        Asura_PrintfToBfr(awcBuffer, L"%s%d", 256, true, L"Network.Lobby.IsPlayerReadyTeam", TEAM::INDEX);
        Asura_CommandConsole::AddCmd(awcBuffer, GetPlayerReadyStatusByTeam<TEAM>);

        Asura_PrintfToBfr(awcBuffer, L"%s%d", 256, true, L"Network.Lobby.IsPlayerInGameTeam", TEAM::INDEX);
        Asura_CommandConsole::AddCmd(awcBuffer, GetPlayerInGameStatusByTeam<TEAM>);

        Asura_PrintfToBfr(awcBuffer, L"%s%d", 256, true, L"Network.Lobby.IsPlayerNotReadyTeam", TEAM::INDEX);
        Asura_CommandConsole::AddCmd(awcBuffer, GetPlayerNotReadyStatusByTeam<TEAM>);

        Asura_PrintfToBfr(awcBuffer, L"%s%d", 256, true, L"Network.Lobby.IsPlayerAFriendTeam", TEAM::INDEX);
        Asura_CommandConsole::AddCmd(awcBuffer, GetPlayerIsFriendByTeam<TEAM>);

        Asura_PrintfToBfr(awcBuffer, L"%s%d", 256, true, L"Network.Lobby.IsPlayerTalkingTeam", TEAM::INDEX);
        Asura_CommandConsole::AddCmd(awcBuffer, GetPlayerIsTalkingByTeam<TEAM>);

        Asura_PrintfToBfr(awcBuffer, L"%s%d", 256, true, L"Network.Lobby.IsPlayerMutedTeam", TEAM::INDEX);
        Asura_CommandConsole::AddCmd(awcBuffer, GetPlayerIsMutedByTeam<TEAM>);

        Asura_PrintfToBfr(awcBuffer, L"%s%d", 256, true, L"Network.Lobby.IsMicAttachedTeam", TEAM::INDEX);
        Asura_CommandConsole::AddCmd(awcBuffer, GetPlayerHasMicByTeam<TEAM>);

        Asura_PrintfToBfr(awcBuffer, L"%s%d", 256, true, L"Network.Lobby.DoPlayerListActionTeam", TEAM::INDEX);
        Asura_CommandConsole::AddCmd(awcBuffer, DoPlayerListActionByTeam<TEAM>);

        Asura_PrintfToBfr(awcBuffer, L"%s%d", 256, true, L"Network.Lobby.GetTeamName", TEAM::INDEX);
        Asura_CommandConsole::AddCmd(awcBuffer, GetTeamName<TEAM>);
    }

}
// match: 0x0109B940
bool Asura_Lobby_System::SetPassword(const wchar_t *wszPassword)
{
    if (s_pxLobby == NULL) {

        Asura_PrintfToBfr(s_wszPassword, L"%s", 32, true, wszPassword);
        return true;
    }

    return false;
}
// match: 0x0109B9C0
void Asura_Lobby_System::UpdateDebugOutput()
{

    if (s_bInitialised && s_bShowDebugOutput) {

        unsigned int uX = 5;
        unsigned int uY = 18;


        Asura_DebugText::AddTextBlock(uX, uY++, 0xFFFFFFFF, 0, "State: %s (%.2fs)", LobbyStateToString(s_eLobbyState), s_fStateTime);





        if (s_pxLobby != NULL) {

            Asura_DebugText::AddTextBlock(uX, uY++, 0xFFFFFFFF, 0, "Game State: %s", LobbyGameStateToString(s_pxLobby->GetGameState()));
            Asura_DebugText::AddTextBlock(uX, uY++, 0xFFFFFFFF, 0, "Round: Server %d, Local %d", s_pxLobby->GetRound(), s_ucLocalRound);
            Asura_DebugText::AddTextBlock(uX, uY++, 0xFFFFFFFF, 0, "Total Slots (All/Private): %d/%d", s_pxLobby->GetMaxPlayers(), s_pxLobby->GetNumPrivateSlots());
            Asura_DebugText::AddTextBlock(uX, uY++, 0xFFFFFFFF, 0, "Private slot password: 0x%08x", GetPrivateSlotPassword());
            Asura_DebugText::AddTextBlock(uX, uY++, 0xFFFFFFFF, 0, "LocalPlayer: InGame-%s", s_bLocalPlayerInGame ? "Yes" : "No");

            for (unsigned int u = 0; u < s_pxLobby->GetNumPlayers(); u++) {

                const Asura_Lobby_Player &xPlayer = s_pxLobby->GetPlayerByIndex(u);
                xPlayer.UpdateDebugOutput(uX, uY);
            }

            if (IsMigrating()) {

                uY++;

                Asura_DebugText::AddTextBlock(uX, uY++, 0xFFFFFFFF, 0, "Host Migration State: %s", HostMigratingStateToString(s_eHostMigrationState));
                Asura_DebugText::AddTextBlock(uX, uY++, 0xFFFFFFFF, 0, "Client Migration State: %s", ClientMigratingStateToString(s_eClientMigrationState));
            }





            uY++;
            if (s_pxHostSocket != NULL && s_pxHostSocket->IsActive()) {


                Asura_DebugText::AddTextBlock(uX, uY++, 0xFFFFFFFF, 0, "Host socket (listen port %d) active : %d connections", s_pxHostSocket->GetListenPort(), s_pxHostSocket->GetNumConnections());
            }

            if (s_pxClientSocket != NULL && s_pxClientSocket->IsActive()) {

                Asura_DebugText::AddTextBlock(uX, uY++, 0xFFFFFFFF, 0, "Client socket %s", s_pxClientSocket->IsConnected() ? "connected" : "active");
            }

            uY++;
            g_pxInstance->API_UpdateDebugOutput(uX, uY);

            if (s_bMigrateOnDeadHost || s_bMigrateOnGameStart) {

                uY++;
                s_pxLobby->GetHostScoreCalc().UpdateDebugOutput(uX, uY);
            }
        }




        Asura_DebugText::AddTextBlock(uX, uY++, 0xFFFFFFFF, 0, "CanMigrateGame: %s, IsMigratingGame: %s", GetMigrateGame() ? "Yes" : "No", IsMigratingGame() ? "Yes" : "No");





        Asura_DebugText::AddTextBlock(uX, uY++, 0xFFFFFFFF, 0, "Password: %S, Join-In-Progress: %s %s", HasPassword() ? GetPassword() : L"[None]", GetAllowJoinInProgress() ? "Allowed" : "Not Allowed", IsJoiningGameInProgress() ? "Active" : "Inactive");


        if (s_eSearchState != ASURA_LOBBY_SEARCHSTATE_NOT_SEARCHING) {

            Asura_DebugText::AddTextBlock(uX, uY++, 0xFFFFFFFF, 0, "Search State: %d", s_eSearchState);
            Asura_DebugText::AddTextBlock(uX, uY++, 0xFFFFFFFF, 0, "Num Search Results: %d", s_uNumSearchResults);
        }
    }

}
// match: 0x0109C740
// stop: relocation CRC: ucIgnore scopes 40/75/92, ours 39/74/91 (+1 between asserts at 1227 and 1263); 59/59 lines exact (rules out SetName/StartProfile at 1200 and nested else { if } at 1257), and remastered/avp0820 show no code in gaps 1230..1235 or 1243..1252
void Asura_Lobby_System::Update() {





    if (!s_bInitialised || !Asura_NetLinkManager::IsConnected()) {

        ASURA_ASSERT(false, "Update called when not initialised or netlink not active. Note: Only caller should be Asura_NetLinkManager");
        return;
    }

    Asura_CPUProfile_Renderer::SetName(81, "Lobby System"); Asura_CPUProfile_Renderer::StartProfile(81);






    Asura_Chat_System::Update();

















    if (g_pxInstance != NULL) {

        ASURA_ASSERT(g_pxInstance, "No API to update");
        g_pxInstance->API_Update();
    }






    if (s_bInitialised && s_bInvitationPending && s_iNetworkDisconnectReason == 0 && Asura_NetLinkManager::CanConsumeInvites()) {


        s_uGameCompletionHostedDVS = GetGameCompletionHistory().GetNumGamesHosted();
        s_uGameCompletionStartedDVS = GetGameCompletionHistory().GetNumGamesStarted();
        s_uGameCompletionCompletedDVS = GetGameCompletionHistory().GetNumGamesCompleted();
        s_fGameCompletionRatioDVS = GetGameCompletionHistory().GetAdjustedCompletionRatio();










        if (Asura_Matchmaking_System::IsActive()) {

            Asura_Matchmaking_System::Cancel();

        } else if (s_eLobbyState == ASURA_LOBBY_STATE_INVALID) {

            s_bInvitationPending = false;
            s_bInvitedToGame = true;
            s_bUseRankedLobbies = s_pxSearchResults[0].m_bIsRanked;
            s_bJoiningGameInProgress = false;
            ASURA_ASSERT(s_uNumSearchResults == 1, "invitation pending should cause us to have exactly one search result");
            JoinLobby(0, false);

        } else if (s_pxLobby != NULL) {









            Terminate(ASURA_NDR_CLIENTQUIT);
        }
    }


    UpdateNetworkConnection();
    UpdateLobby();

    s_fStateTime += Asura_Timers::GetFrameTime();

    switch (s_eLobbyState) {

        case ASURA_LOBBY_STATE_INVALID: { break; }
        case ASURA_LOBBY_STATE_CREATING: { ExecuteState_Creating(); break; }
        case ASURA_LOBBY_STATE_PRE_GAME: { ExecuteState_PreGame(); break; }
        case ASURA_LOBBY_STATE_JOINING_WAIT_FOR_PASSWORD: { ExecuteState_Joining_WaitForPassword(); break; }
        case ASURA_LOBBY_STATE_JOINING_PLATFORM_EARLY_INIT: { ExecuteState_Joining_PlatformEarlyInit(); break; }
        case ASURA_LOBBY_STATE_JOINING_WAIT_FOR_CONNECTION: { ExecuteState_Joining_WaitForConnection(); break; }
        case ASURA_LOBBY_STATE_JOINING_PLATFORM_LATE_INIT: { ExecuteState_Joining_PlatformLateInit(); break; }
        case ASURA_LOBBY_STATE_MIGRATING_DEADHOST:
        case ASURA_LOBBY_STATE_MIGRATING_PREGAME:
        case ASURA_LOBBY_STATE_MIGRATING_TEST: { ExecuteState_Migrating(); break; }
        case ASURA_LOBBY_STATE_MIGRATING_GAME: { ExecuteState_MigratingGame(); break; }
        case ASURA_LOBBY_STATE_WAITING_FOR_PLAYERS: { ExecuteState_WaitingForPlayers(); break; }
        case ASURA_LOBBY_STATE_REGISTERING: { ExecuteState_Registering(); break; }
        case ASURA_LOBBY_STATE_STARTING_GAME: { ExecuteState_StartingGame(); break; }
        case ASURA_LOBBY_STATE_INITIALISING_GAME_CONNECTION: { ExecuteState_InitialisingGameConnection(); break; }
        case ASURA_LOBBY_STATE_PLAYING_GAME: { ExecuteState_PlayingGame(); break; }
        case ASURA_LOBBY_STATE_ENDING_GAME: { ExecuteState_EndingGame(); break; }
        case ASURA_LOBBY_STATE_POST_GAME: { ExecuteState_PostGame(); break; }
        case ASURA_LOBBY_STATE_RETURNING_TO_LOBBY: { ExecuteState_ReturningToLobby(); break; }
        case ASURA_LOBBY_STATE_TERMINATING: { ExecuteState_Terminating(); break; }

        default: {

            ASURA_ASSERT(false, "invalid lobby state"); }
    }



    switch (s_eSearchState) {

        case ASURA_LOBBY_SEARCHSTATE_NOT_SEARCHING: { break; }
        case ASURA_LOBBY_SEARCHSTATE_SEARCHING: { ExecuteSearchState_Searching(); break; }
        case ASURA_LOBBY_SEARCHSTATE_GETTING_PINGS: { ExecuteSearchState_GettingPings(); break; }
        case ASURA_LOBBY_SEARCHSTATE_SEARCH_COMPLETE: { break; }

        default: {
            ASURA_ASSERT(false, "invalid lobby state"); }
    }



    if (s_pxLobby != NULL && ShouldUpdateAttribs()) {

        s_pxLobby->UpdateAttributes(); }


    UpdateDebugOutput();
    Asura_CPUProfile_Renderer::StopProfile(81);
}
// match: 0x0109D070
void Asura_Lobby_System::Shutdown()
{
    if (!s_bInitialised) {

        return;
    }

    if (s_pxLobby != NULL) {

        s_pxLobby->PreDestruction();
        delete s_pxLobby;
        s_pxLobby = NULL;
    }


    if (s_eLobbyState != ASURA_LOBBY_STATE_INVALID) {

        g_pxInstance->API_Terminate();
    }





    Asura_Chat_System::Shutdown();

    delete s_pxServerBlacklist;
    s_pxServerBlacklist = NULL;
    delete[] s_pxSearchCriteria;
    s_pxSearchCriteria = NULL;
    s_uNumSearchCriteria = 0;
    delete[] s_pxSearchResults;
    s_pxSearchResults = NULL;
    delete[] s_pusLocallySortedSearchResults;
    s_pusLocallySortedSearchResults = NULL;
    s_uNumSearchResults = 0;

    s_bMigrateOnDeadHost = false;
    s_bMigrateOnDeadHostInGame = false;
    s_bMigrateOnGameStart = false;
    s_bMigrateGame = false;

    s_bInvitationPending = false;
    s_bInvitedToGame = false;
    s_ucLargestPartySize = 1;
    s_eLobbyState = ASURA_LOBBY_STATE_INVALID;
    s_eSearchState = ASURA_LOBBY_SEARCHSTATE_NOT_SEARCHING;
    s_bUseRankedLobbies = false;
    s_bInitialised = false;


    if (s_pxClientSocket != NULL) {

        if (s_pxClientSocket->IsConnected()) {

            s_pxClientSocket->Disconnect(true, ASURA_RS_DISCONNECT_SHUTDOWN); }

        delete s_pxClientSocket;
        s_pxClientSocket = NULL; }

    if (s_pxHostSocket != NULL) {

        if (s_pxHostSocket->IsActive()) {

            s_pxHostSocket->Close(); }

        delete s_pxHostSocket;
        s_pxHostSocket = NULL;
    }

    g_pxInstance->API_Shutdown();







    delete[] s_wszMOTD;
    s_wszMOTD = NULL;


    while (s_uNumHostScoreItems != 0) {

        const unsigned int uIndex = --s_uNumHostScoreItems;
        delete s_apxHostCalculatorItems[uIndex];
        s_apxHostCalculatorItems[uIndex] = NULL;
    }

    s_pxGameCompletionHistory = NULL;
}
// match: 0x0109D600
void Asura_Lobby_System::SetInstance(Asura_Lobby_System *pxInstance)
{
    g_pxInstance = pxInstance;
}
// match: 0x0109D640
Asura_Lobby_System *Asura_Lobby_System::GetInstance()
{
    return g_pxInstance;
}
// match: 0x0109D680
bool Asura_Lobby_System::IsHost()
{
    return s_pxHostSocket != NULL && s_pxHostSocket->IsActive();
}
// match: 0x0109D710
bool Asura_Lobby_System::IsMigrating()
{



    switch (s_eLobbyState) {
        case ASURA_LOBBY_STATE_MIGRATING_DEADHOST:
        case ASURA_LOBBY_STATE_MIGRATING_PREGAME:
        case ASURA_LOBBY_STATE_MIGRATING_TEST: {

            return true; }
    }


    return false;
}
// match: 0x0109D770
bool Asura_Lobby_System::IsMigratingGame()
{
    return s_bMigratingGame;
}
// match: 0x0109D7B0
bool Asura_Lobby_System::ConsoleCmd_IsHost(bool bHelp)
{
    if (!bHelp) {

        Asura_CommandConsole::PrintRaw(IsHost() ? L"1" : L"0");
    }
    return true;
}
// match: 0x0109D840
bool Asura_Lobby_System::ConsoleCmd_IsJoiningGameInProgress(bool bHelp)
{
    if (!bHelp) {

        Asura_CommandConsole::PrintRaw(s_bJoiningGameInProgress ? L"1" : L"0");
    }
    return true;
}
// match: 0x0109D8D0
bool Asura_Lobby_System::ConsoleCmd_RequestStartGame(bool bHelp)
{
    if (!bHelp) {

        StartGame();
    }
    return true;
}
// match: 0x0109D930
bool Asura_Lobby_System::ConsoleCmd_CanStartGame(bool bHelp)
{
    if (!bHelp) {

        Asura_CommandConsole::PrintRaw(CanStartGame() ? L"1" : L"0");
    }
    return true;
}
// match: 0x0109D9C0
bool Asura_Lobby_System::ConsoleCmd_IsMigrating(bool bHelp)
{
    if (!bHelp) {

        Asura_CommandConsole::PrintRaw(IsMigrating() ? L"1" : L"0");
    }
    return true;
}
// match: 0x0109DA50
bool Asura_Lobby_System::IsStartingGame()
{
    switch (s_eLobbyState) {
        case ASURA_LOBBY_STATE_MIGRATING_PREGAME:
        case ASURA_LOBBY_STATE_WAITING_FOR_PLAYERS:
        case ASURA_LOBBY_STATE_REGISTERING:
        case ASURA_LOBBY_STATE_INITIALISING_GAME_CONNECTION:
        case ASURA_LOBBY_STATE_STARTING_GAME:
        case ASURA_LOBBY_STATE_PLAYING_GAME: {

            return true; }
    }




    return false;
}
// match: 0x0109DAC0
bool Asura_Lobby_System::IsPlayingOnline()
{
    return s_bInitialised && g_pxInstance->API_IsPlayingOnline();
}
// match: 0x0109DB60
bool Asura_Lobby_System::ConsoleCmd_IsStartingGame(bool bHelp)
{
    if (!bHelp) {

        Asura_CommandConsole::Printf(IsStartingGame() ? "1" : "0");
    }
    return true;
}
// match: 0x0109DBF0
bool Asura_Lobby_System::IsEndingGame()
{
    switch (s_eLobbyState) {
        case ASURA_LOBBY_STATE_ENDING_GAME:
        case ASURA_LOBBY_STATE_POST_GAME:
        case ASURA_LOBBY_STATE_RETURNING_TO_LOBBY: {

            return true; }
    }




    return false;
}
// match: 0x0109DC50
bool Asura_Lobby_System::ConsoleCmd_IsEndingGame(bool bHelp)
{
    if (!bHelp) {

        Asura_CommandConsole::Printf(IsEndingGame() ? "1" : "0");
    }
    return true;
}
// match: 0x0109DCE0
bool Asura_Lobby_System::ConsoleCmd_CanReturnToLobby(bool bHelp)
{
    if (!bHelp) {

        if (s_bAllowReturnToLobbyAfterGame && !s_bUseRankedLobbies && !s_bDontReturnToLobbyOnce) {

            Asura_CommandConsole::Printf("1");

        } else {

            Asura_CommandConsole::Printf("0");
        }
    }

    return true;
}
// match: 0x0109DD80
bool Asura_Lobby_System::IsCreating()
{
    return s_eLobbyState == ASURA_LOBBY_STATE_CREATING;
}
// match: 0x0109DDC0
bool Asura_Lobby_System::ConsoleCmd_IsCreating(bool bHelp)
{
    if (!bHelp) {

        Asura_CommandConsole::Printf(IsCreating() ? "1" : "0");
    }
    return true;
}
// match: 0x0109DE50
bool Asura_Lobby_System::IsJoining()
{

    return s_eLobbyState >= ASURA_LOBBY_STATE_JOINING_WAIT_FOR_PASSWORD && s_eLobbyState <= ASURA_LOBBY_STATE_JOINING_PLATFORM_LATE_INIT;
}
// match: 0x0109DEC0
bool Asura_Lobby_System::IsConnected()
{
    switch (s_eLobbyState) {

        case ASURA_LOBBY_STATE_INVALID:
        case ASURA_LOBBY_STATE_CREATING:
        case ASURA_LOBBY_STATE_JOINING_WAIT_FOR_PASSWORD:
        case ASURA_LOBBY_STATE_JOINING_PLATFORM_EARLY_INIT:
        case ASURA_LOBBY_STATE_JOINING_WAIT_FOR_CONNECTION:
        case ASURA_LOBBY_STATE_JOINING_PLATFORM_LATE_INIT:
        case ASURA_LOBBY_STATE_TERMINATING:
            return false;

        case ASURA_LOBBY_STATE_PRE_GAME:
        case ASURA_LOBBY_STATE_MIGRATING_DEADHOST:
        case ASURA_LOBBY_STATE_MIGRATING_PREGAME:
        case ASURA_LOBBY_STATE_MIGRATING_TEST:
        case ASURA_LOBBY_STATE_MIGRATING_GAME:
        case ASURA_LOBBY_STATE_WAITING_FOR_PLAYERS:
        case ASURA_LOBBY_STATE_REGISTERING:
        case ASURA_LOBBY_STATE_INITIALISING_GAME_CONNECTION:
        case ASURA_LOBBY_STATE_STARTING_GAME:
        case ASURA_LOBBY_STATE_PLAYING_GAME:
        case ASURA_LOBBY_STATE_ENDING_GAME:
        case ASURA_LOBBY_STATE_POST_GAME:
        case ASURA_LOBBY_STATE_RETURNING_TO_LOBBY:
            return true;
    }




    ASURA_ASSERTF(false, "Missing state %d", s_eLobbyState);
    return false;
}
// match: 0x0109DFF0
bool Asura_Lobby_System::IsWaitingForPassword()
{
    return s_eLobbyState == ASURA_LOBBY_STATE_JOINING_WAIT_FOR_PASSWORD;
}
// match: 0x0109E030
bool Asura_Lobby_System::ConsoleCmd_IsJoining(bool bHelp)
{
    if (!bHelp) {

        Asura_CommandConsole::Printf(IsJoining() ? "1" : "0");
    }
    return true;
}
// match: 0x0109E0C0
bool Asura_Lobby_System::ConsoleCmd_IsPreGame(bool bHelp)
{
    if (!bHelp) {

        Asura_CommandConsole::Printf(s_eLobbyState == ASURA_LOBBY_STATE_PRE_GAME ? "1" : "0");
    }
    return true;
}
// match: 0x0109E150
bool Asura_Lobby_System::ConsoleCmd_IsSearchComplete(bool bHelp)
{
    if (!bHelp) {

        Asura_CommandConsole::Printf(s_eSearchState == ASURA_LOBBY_SEARCHSTATE_SEARCH_COMPLETE ? "1" : "0");
    }
    return true;
}
// match: 0x0109E1E0
bool Asura_Lobby_System::ConsoleCmd_IsError(bool bHelp)
{
    if (!bHelp) {

        Asura_CommandConsole::Printf(GetErrorCode() ? "1" : "0");
    }
    return true;
}
// match: 0x0109E2B0
bool Asura_Lobby_System::ConsoleCmd_IsTerminating(bool bHelp)
{
    if (!bHelp) {

        Asura_CommandConsole::Printf(GetState() == ASURA_LOBBY_STATE_TERMINATING ? "1" : "0");
    }
    return true;
}
// match: 0x0109E340
bool Asura_Lobby_System::ConsoleCmd_IsLobbyNull(bool bHelp)
{
    if (!bHelp) {

        Asura_CommandConsole::Printf(s_pxLobby != NULL ? "0" : "1");
    }
    return true;
}

// match: 0x0109E3D0
bool Asura_Lobby_System::ConsoleCmd_TestMigration(bool bHelp)
{
    if (!bHelp) {

        if (IsHost() && GetNumPlayers() > 1 && CanMigrateOnDeadHost()) {



            s_pxLobby->GetPlayerByIndex(0).SetHostScore(1);
            s_pxLobby->GetPlayerByIndex(1).SetHostScore(1);
            s_pxLobby->FindLocalPlayer()->SetHostScore(0);
            ChangeState(ASURA_LOBBY_STATE_MIGRATING_TEST);

            return true; }
    }

    return false;
}




// match: 0x0109E510
bool Asura_Lobby_System::ConsoleCmd_JoinLobby(const wchar_t *wszPartyDetails, bool bInterrogate, bool bHelp)
{
    if (bHelp || bInterrogate) {

        Asura_CommandConsole::PrintRaw(L"joins the lobby specified as the argument to this command.");
        return false; }


    if (!s_bInitialised) {

        Asura_CommandConsole::PrintRaw(L"Lobby system not initialised.");
        return false; }


    return g_pxInstance->API_JoinLobbyFromCommandLine(wszPartyDetails);
}

// match: 0x0109E5D0
bool Asura_Lobby_System::ConsoleCmd_ResetGameCompletion(bool bHelp)
{
    if (bHelp) {

        Asura_CommandConsole::Printf("DVS-build-only command to clear your completion stats. Blocking write to server.");
    }
    else if (s_pxGameCompletionHistory != NULL) {

        s_pxGameCompletionHistory->Reset();
        s_pxGameCompletionHistory->WriteData_Start();
        while (!s_pxGameCompletionHistory->WriteData_Update()) {

            Asura_Thread_System::DelayCurrentThread(0.1f, true);
        }

    } else {

        ASURA_ASSERT(s_pxGameCompletionHistory, "GameCompletionHistory API not created yet"); }


    return true;
}


// match: 0x0109E7B0
bool Asura_Lobby_System::ConsoleCmd_SetLocalNATType(unsigned int uNewNATType, bool bInterrogate, bool bHelp)
{
    if (bHelp || bInterrogate) {

        return false;

    } else {

        if (s_pxLobby != NULL) {

            Asura_Lobby_Player *pxPlayer = s_pxLobby->FindLocalPlayer();
            if (pxPlayer != NULL) {

                if (uNewNATType < 4) {

                    pxPlayer->SetNATType(static_cast<ASURA_LOBBY_NATTYPE>(uNewNATType));
                    return true; }
            }
        }
    }

    return false;
}

// match: 0x0109E850
bool Asura_Lobby_System::ConsoleCmd_ClearPassword(bool bHelp)
{
    if (bHelp) {

        Asura_CommandConsole::Printf("Clear the password required for clients to connect");
        return false;
    }

    if (!HasPassword()) {

        Asura_CommandConsole::Printf(L"no password to clear");

    } else {

        if (SetPassword(L"")) {

            Asura_CommandConsole::Printf(L"password cleared");


            if (IsHostingDedicatedServer()) {


                Asura_PC_SteamworksServer::UpdateIsPassworded(HasPassword());
            }


        } else {

            Asura_CommandConsole::Printf(L"You cannot clear the password while connected to a game");
        }
    }

    return true;
}

// match: 0x0109E940
bool Asura_Lobby_System::ConsoleCmd_SetPassword(const wchar_t *wszPass, bool bInterrogate, bool bHelp)
{
    if (bHelp) {

        if (IsHostingDedicatedServer()) {

            Asura_CommandConsole::PrintRaw(L"Set the password to use when connecting to servers");

        } else {

            Asura_CommandConsole::PrintRaw(L"Set the password required to join this server"); }
    } else {

        if (bInterrogate) {

            if (HasPassword()) {

                Asura_CommandConsole::Printf(L"Password currently set to: %s", s_wszPassword);

            } else {

                Asura_CommandConsole::PrintRaw(L"No password is set");
            }

        } else {

            if (!SetPassword(wszPass)) {

                if (IsHostingDedicatedServer()) {

                    Asura_CommandConsole::PrintRaw(L"You cannot set a password after hosting");

                } else {

                    Asura_CommandConsole::PrintRaw(L"You cannot set a password while connected to a game");
                }

            } else {

                Asura_CommandConsole::PrintRaw(L"Password set");
            }
        }
    }
    return true;
}

// match: 0x0109EA70
bool Asura_Lobby_System::SetupHostPort()
{
    if (s_pxHostSocket == NULL) {






        const bool bEnableAuthentication = true;
        s_pxHostSocket = Asura_ReliableSocket_Listener::Create(bEnableAuthentication);
        if (s_pxHostSocket != NULL) {

            s_pxHostSocket->SetCallback_Message(ServerMessageHandler);
            s_pxHostSocket->SetCallback_InitialData(SendInitialMessage);
            s_pxHostSocket->SetCallback_Connection(PlayerJoined);
            s_pxHostSocket->SetCallback_Disconnection(PlayerLeft); }
    }


    Asura_NetPort xPort(s_uListenTCPPort);
    if (s_pxHostSocket != NULL && s_pxHostSocket->Listen(xPort)) {

        return true; }


    return false;
}
// match: 0x0109EC10
void Asura_Lobby_System::CreateLobby(unsigned int uMaxPlayers, unsigned int uPrivateSlots, unsigned char ucNumTeams, const Asura_Lobby_Attributes &xAttributes)
{









    ASURA_ASSERT(Asura_NetLinkManager::IsConnected(), "Asura_Lobby_System::CreateLobby() called before NetLink was established");

    ASURA_ASSERT(s_eLobbyState == ASURA_LOBBY_STATE_INVALID, "invalid state");
    if (s_eLobbyState == ASURA_LOBBY_STATE_INVALID) {

        ASURA_ASSERT(!s_bConnectedToDedicatedServer, "Why was this not reset?");
        s_bConnectedToDedicatedServer = false;

        s_iNetworkDisconnectReason = ASURA_NDR_NOTDISCONNECTED;
        s_bLocalPlayerReady = false;
        s_bRegistered = false;
        s_ucLocalRound = 0;

        Asura_Chat_System::ClearLocalMuteFlags();




        s_ucLocalPlayerRequestedTeam = 4;

        ASURA_ASSERT(uMaxPlayers <= ASURA_LOBBY_MAX_PLAYERS, "too many players");

        delete s_pxClientSocket;
        s_pxClientSocket = NULL;
        if (!IsHostingDedicatedServer()) {

            s_pxClientSocket = Asura_ReliableSocket_Client::Create(false);
            ASURA_ASSERT(s_pxClientSocket, "Platform did not create a socket for the lobby system");
            if (s_pxClientSocket != NULL) {

                s_pxClientSocket->SetCallback_Message(ClientMessageHandler);
                s_pxClientSocket->SetCallback_Disconnection(ClientDisconnected); } }


        bool bSocketError = !SetupHostPort();



        if (bSocketError) {

            ASURA_ASSERT(false, "Error creating lobby sockets");

            s_iNetworkDisconnectReason = ASURA_NDR_RELIABLESOCKET_ERROR;
            ChangeState(ASURA_LOBBY_STATE_INVALID);

        } else {


            Asura_Chat_System::ClearHistory();

            ASURA_ASSERT(!s_pxLobby, "lobby data wasn't freed - memory leak");
            s_pxLobby = g_pxInstance->API_AllocateLobby(uMaxPlayers, uPrivateSlots, xAttributes, s_ppxHostCalculatorItems, s_bAllowJoinInProgress);
            if (s_pxLobby != NULL) {

                s_pxLobby->PostCreate();

                s_pxLobby->SetNumTeams(ucNumTeams);
                s_pxLobby->ClearDataChangedFlag();
                s_pxLobby->ClearAttribsChangedFlag();

                g_pxInstance->API_CreateLobby(true);


                s_bDontReturnToLobbyOnce = false;

                ChangeState(ASURA_LOBBY_STATE_CREATING);




            } else {

                ASURA_ASSERT(s_pxLobby, "API didn't create a lobby");
                s_iNetworkDisconnectReason = ASURA_NDR_UNKNOWN;
                ChangeState(ASURA_LOBBY_STATE_INVALID);
            }
        }
    }
}

// match: 0x0109F290
void Asura_Lobby_System::SetLobbySearchType(ASURA_LOBBY_SEARCH eType)
{
    ASURA_ASSERT(s_eSearchState == ASURA_LOBBY_SEARCHSTATE_NOT_SEARCHING, "Lobby system is doing a search, should not be setting type");
    s_eLobbySearchType = eType;
}

// match: 0x0109F340
void Asura_Lobby_System::SearchForLobby(Asura_Lobby_SearchCriterion *pxSearchCriteria, unsigned int uNumSearchCriteria)
{
    ASURA_ASSERT(Asura_NetLinkManager::IsConnected(), "Asura_Lobby_System::SearchForLobby() called before NetLink was established");


    ASURA_ASSERT(s_eSearchState == ASURA_LOBBY_SEARCHSTATE_NOT_SEARCHING || s_eSearchState == ASURA_LOBBY_SEARCHSTATE_SEARCH_COMPLETE, "invalid state");

    if (s_eSearchState == ASURA_LOBBY_SEARCHSTATE_NOT_SEARCHING || s_eSearchState == ASURA_LOBBY_SEARCHSTATE_SEARCH_COMPLETE) {


        if (s_eLobbyState == ASURA_LOBBY_STATE_INVALID && s_iNetworkDisconnectReason != ASURA_NDR_NOTDISCONNECTED) {

            s_iNetworkDisconnectReason = ASURA_NDR_NOTDISCONNECTED; }



        ASURA_ASSERT(uNumSearchCriteria <= ASURA_LOBBY_MAX_SEARCH_CRITERIA, "too many search criteria");
        uNumSearchCriteria = Asura_Maths::Min<unsigned int>(uNumSearchCriteria, ASURA_LOBBY_MAX_SEARCH_CRITERIA);
        for (unsigned int u = 0; u < uNumSearchCriteria; u++) {

            s_pxSearchCriteria[u] = pxSearchCriteria[u];
        }
        s_uNumSearchCriteria = uNumSearchCriteria;


        ChangeSearchState(ASURA_LOBBY_SEARCHSTATE_SEARCHING); }

}

// match: 0x0109F580
void Asura_Lobby_System::CancelSearch()
{
    if (s_eSearchState == ASURA_LOBBY_SEARCHSTATE_SEARCHING || s_eSearchState == ASURA_LOBBY_SEARCHSTATE_GETTING_PINGS) {

        g_pxInstance->API_CancelSearch(); }


    s_eSearchState = ASURA_LOBBY_SEARCHSTATE_NOT_SEARCHING;
}
// match: 0x0109F610
void Asura_Lobby_System::JoinLobby(unsigned int uIndexOfSearchResult, bool bIndexIsSorted)
{
    if (bIndexIsSorted) {

        if (!GetUnsortedSearchResultIndex(uIndexOfSearchResult)) {

            return;
        }
    }










    ASURA_ASSERT(Asura_NetLinkManager::IsConnected(), "Asura_Lobby_System::JoinLobby() called before NetLink was established");

    s_eSearchState = ASURA_LOBBY_SEARCHSTATE_NOT_SEARCHING;
    s_iNetworkDisconnectReason = ASURA_NDR_NOTDISCONNECTED;
    s_ucLocalRound = 0;

    if (uIndexOfSearchResult < s_uNumSearchResults) {

        s_uIndexOfLobbyToJoin = uIndexOfSearchResult;
        const Asura_Lobby_ListEntry &xLobbyInfo = s_pxSearchResults[s_uIndexOfLobbyToJoin];


        if (xLobbyInfo.m_bPasswordProtected && s_eLobbyState != ASURA_LOBBY_STATE_JOINING_WAIT_FOR_PASSWORD) {

            ChangeState(ASURA_LOBBY_STATE_JOINING_WAIT_FOR_PASSWORD);
            return; }


        ASURA_ASSERT(s_bUseRankedLobbies == s_pxSearchResults[uIndexOfSearchResult].m_bIsRanked, "mismatched ranked/unranked");

        s_bLocalPlayerReady = false;

        s_bRegistered = false;

        Asura_Chat_System::ClearLocalMuteFlags();




        s_ucLocalPlayerRequestedTeam = 4;


        s_bDontReturnToLobbyOnce = false;


        Asura_Chat_System::ClearHistory();


        const char bAllowJoinInProgress = false;
        s_pxLobby = g_pxInstance->API_AllocateLobby(xLobbyInfo.m_uMaxPlayers, xLobbyInfo.m_uPrivateSlots, xLobbyInfo.m_xAttributes, s_ppxHostCalculatorItems, bAllowJoinInProgress);

        if (s_pxLobby == NULL) {

            ASURA_ASSERT(false, "API didn't allocate lobby, joinlobby failed");
            Terminate(ASURA_NDR_UNKNOWN);

        } else {

            s_pxLobby->PostCreate();

            delete s_pxClientSocket;
            s_pxClientSocket = NULL;
            { // PDB block +0x29E..+0x2DD, bConnectingToServer
                bool bConnectingToServer = false;



                bConnectingToServer = xLobbyInfo.m_xSteamData.m_bIsDedicatedServer;

                s_pxClientSocket = Asura_ReliableSocket_Client::Create(bConnectingToServer);
                s_pxClientSocket->SetCallback_Message(ClientMessageHandler);
                s_pxClientSocket->SetCallback_Disconnection(ClientDisconnected); }
        }



        ChangeState(ASURA_LOBBY_STATE_JOINING_PLATFORM_EARLY_INIT);

    } else {

        ASURA_ASSERT(false, "join lobby failed");
        Terminate(ASURA_NDR_UNKNOWN); }

}
// match: 0x0109FA40
bool Asura_Lobby_System::ConsoleCmd_LeaveLobby(bool bHelp)
{
    if (!bHelp) {

        LeaveLobby(27);
    }
    return true;
}

// match: 0x0109FAA0
bool Asura_Lobby_System::ConsoleCmd_CanInviteFriends(bool bHelp)
{
    if (!bHelp) {

        Asura_CommandConsole::PrintRaw(CanInviteFriends() ? L"1" : L"0");
    }

    return true;
}
// match: 0x0109FB30
bool Asura_Lobby_System::ConsoleCmd_InviteFriends(bool bHelp)
{
    bool bResult = true;
    if (!bHelp) {

        bResult = InviteFriends();
    }

    return bResult;
}

// match: 0x0109FB90
bool Asura_Lobby_System::CanInviteFriends()
{

    return (s_pxLobby == NULL || !s_bUseRankedLobbies) && (s_pxLobby == NULL || GetAllowJoinInProgress() || s_eLobbyState == ASURA_LOBBY_STATE_PRE_GAME);
}
// match: 0x0109FC30
bool Asura_Lobby_System::InviteFriends()
{

    if (CanInviteFriends()) {

        return g_pxInstance->API_InviteFriends();
    }

    ASURA_ASSERT(false, "Not allowed to invite players in this state");
    return false;
}



// match: 0x0109FD10
bool Asura_Lobby_System::LeaveLobby(int iNetworkDisconnectionReason)
{
    bool bResult = false;



    ASURA_ASSERT(iNetworkDisconnectionReason != ASURA_NDR_NOTDISCONNECTED, "Don't use ASURA_NDR_NOTDISCONNECTED, use ASURA_NDR_CLIENTQUIT");

    ASURA_OUTPUT_TO_DEBUGGER("%S LOBBYSYSTEM: ", Asura_Time_System::GetCurrentTimeString(true)); ASURA_OUTPUT_TO_DEBUGGER("LeaveLobby Called (NDR %d)\n", iNetworkDisconnectionReason);


    if (IsInitialised() && GetState() != ASURA_LOBBY_STATE_TERMINATING && GetState() != ASURA_LOBBY_STATE_INVALID) {













        Terminate(iNetworkDisconnectionReason);

        bResult = true; }


    return bResult;
}
// match: 0x0109FE30
void Asura_Lobby_System::ServerMessageHandler(const Asura_ReliableConnectionID &xID, unsigned short usMsgID, unsigned short usMsgBodySize, const char *pcMsgBody)
{
    if (s_eLobbyState == ASURA_LOBBY_STATE_INVALID) {

        return;
    }


    if (IsMigrating()) {

        return; }


    if (!IsHost() || s_pxLobby == NULL) {

        ASURA_ASSERT(false, "Server message handler receiving message in inappropriate state");

    } else {

        switch (usMsgID) {
            case 1: {


                const Asura_Lobby_ClientStatusMsg *pxClientStatus = Asura_ReliableSocket_CheckAndExtractData<Asura_Lobby_ClientStatusMsg>(pcMsgBody, usMsgBodySize);
                ProcessClientStatus(xID, pxClientStatus);
                break;
            }

            default: {









                bool bHandled = g_pxInstance->API_ServerMessageHandler(xID, usMsgID, usMsgBodySize, pcMsgBody);
                if (!bHandled) {

                    if (s_pfnProjectServerMessageHandler != NULL) {

                        bHandled = s_pfnProjectServerMessageHandler(xID, usMsgID, usMsgBodySize, pcMsgBody); }
                }

                ASURA_ASSERT(bHandled, "unexpected message recived by lobby host");
            }
        }
    }

}
// match: 0x010A0050
void Asura_Lobby_System::ClientMessageHandler(unsigned short usMsgID, unsigned short usMsgBodySize, const char *pcMsgBody)
{
    if (s_eLobbyState == ASURA_LOBBY_STATE_INVALID) {

        return; }


    if (s_pxLobby == NULL) {


        ASURA_ASSERT(s_eLobbyState != ASURA_LOBBY_STATE_INVALID, "Client message handler receiving message in inappropriate state");

    } else if (!IsHost()) {

    switch (usMsgID) {
        case 0: {



            const Asura_Lobby_LobbyData *pxLobbyData = Asura_ReliableSocket_CheckAndExtractData<Asura_Lobby_LobbyData>(pcMsgBody, usMsgBodySize);
            if (pxLobbyData != NULL) {

                ProcessStatusUpdate(pxLobbyData);
                if (!s_bLocalClientReceivedFirstUpdate) {

                    s_bLocalClientReceivedFirstUpdate = true;


                    if (s_pxLobby != NULL && !IsMigratingGame()) {



                        if (s_pxLobby->GetGameState() == ASURA_LOBBY_GAMESTATE_INITIALISING || s_pxLobby->GetGameState() == ASURA_LOBBY_GAMESTATE_STARTING || s_pxLobby->GetGameState() == ASURA_LOBBY_GAMESTATE_PLAYING) {


                            s_ucLocalRound = s_pxLobby->GetRound(); }
                    }
                }
            }


            break;
        }
        case 4: {


            if (IsMigrating()) break;
            const Asura_ReliableConnectionID *pxID = Asura_ReliableSocket_CheckAndExtractData<Asura_ReliableConnectionID>(pcMsgBody, usMsgBodySize);

            if (pxID != NULL) s_pxLobby->RemovePlayer(*pxID, 0);
            break;
        }
        case 2: {


            const Asura_Lobby_PlayerData *pxPlayerData = Asura_ReliableSocket_CheckAndExtractData<Asura_Lobby_PlayerData>(pcMsgBody, usMsgBodySize);
            if (pxPlayerData != NULL) {

                if (IsMigrating()) {

                    Asura_Lobby_Player *pxPlayer = s_pxLobby->FindPlayer(*pxPlayerData);
                    if (pxPlayer != NULL) {


                        pxPlayer->Initialise(pxPlayerData);
                        break; }
                }



                ASURA_ASSERT(!Asura_Lobby_System::IsHost(), "Should only be called on client");



                Asura_Lobby_Player *pxPlayer = s_pxLobby->AddPlayer(*pxPlayerData);
                ASURA_ASSERT(pxPlayer, "Could not add player to lobby - should be impossible");
            }
            break;
        }
        case 3: {


            if (IsMigrating()) break;
            const Asura_Lobby_PlayerStatusMsg *pxPlayerStatus = Asura_ReliableSocket_CheckAndExtractData<Asura_Lobby_PlayerStatusMsg>(pcMsgBody, usMsgBodySize);
            if (pxPlayerStatus != NULL) {

                s_pxLobby->UpdatePlayer(pxPlayerStatus); }

            break;
        }
        case 5: {


            const Asura_Lobby_TeamsChangedMsg *pxTeamsData = Asura_ReliableSocket_CheckAndExtractData<Asura_Lobby_TeamsChangedMsg>(pcMsgBody, usMsgBodySize);
            if (pxTeamsData != NULL) {

                pxTeamsData->Apply(s_pxLobby);

                const Asura_Lobby_Player *pxPlayer = s_pxLobby->FindLocalPlayer();
                ASURA_ASSERT(pxPlayer, "Can't find local player to reset requested team with");
                if (pxPlayer != NULL) {


                    s_ucLocalPlayerRequestedTeam = 4; }
            }

            break;
        }
        case 6: {


            const float *pfServerTime = Asura_ReliableSocket_CheckAndExtractData<float>(pcMsgBody, usMsgBodySize);
            if (pfServerTime != NULL) {

                if (s_pxLobby != NULL) {



                    const bool bFirstTime = s_pxLobby->GetNumPlayers() == 0;
                    Asura_Timers::UpdateServerAbsoluteTime(*pfServerTime, 0.0f, bFirstTime); }
            }

            break;
        }
        case 7: {


            const Asura_Lobby_LobbyPasswordMsg *pxPasswordMsg = Asura_ReliableSocket_CheckAndExtractData<Asura_Lobby_LobbyPasswordMsg>(pcMsgBody, usMsgBodySize);
            if (pxPasswordMsg != NULL) {
                wchar_t wszPassword[32];

                Asura_Mem::Copy(wszPassword, pxPasswordMsg, sizeof(wszPassword));
                Asura_Encrypt::TEA_Decrypt(wszPassword, sizeof(wszPassword));

                ASURA_ASSERT(!Asura_Lobby_System::HasPassword() || wcscmp(Asura_Lobby_System::GetPassword(), wszPassword) == 0, "Already have a password, and this doesn't match");

                SetPassword(wszPassword); }

            break;
        }

        default: {










            bool bHandled = g_pxInstance->API_ClientMessageHandler(usMsgID, usMsgBodySize, pcMsgBody);
            if (!bHandled) {

                if (s_pfnProjectClientMessageHandler != NULL) {

                    bHandled = s_pfnProjectClientMessageHandler(usMsgID, usMsgBodySize, pcMsgBody); }
            }

            ASURA_ASSERT(bHandled, "unexpected message recived by lobby client");
        }
    }
    }

}
// match: 0x010A0790
void Asura_Lobby_System::SendInitialMessage(const Asura_ReliableConnectionID &xID)
{
    ASURA_ASSERT(IsHost(), "only expected on host");
    if (IsHost()) {




        const float fTime = Asura_Timers::GetServerAbsoluteTime();
        s_pxHostSocket->SendMessage(xID, 6, sizeof(fTime), &fTime);






        if (!IsHostingDedicatedServer() && HasPassword()) {
            Asura_Lobby_LobbyPasswordMsg xPasswordMsg;

            Asura_PrintfToBfr(xPasswordMsg.m_wszPassword, L"%s", 32, true, GetPassword());
            Asura_Encrypt::TEA_Encrypt(xPasswordMsg.m_wszPassword, sizeof(xPasswordMsg.m_wszPassword), false);
            s_pxHostSocket->SendMessage(xID, 7, sizeof(xPasswordMsg), &xPasswordMsg); }
    }

}
// match: 0x010A0980
int Asura_Lobby_System::PlayerJoined(const Asura_ReliableConnectionID &xID, unsigned short usMsgSize, const char *pcMsgBody)
{
    if (s_eLobbyState == ASURA_LOBBY_STATE_INVALID || s_pxLobby == NULL) {

        ASURA_ASSERT(false, "Can't act on playerjoined event");
        return ASURA_RS_DISCONNECT_REJECTED; }


    ASURA_ASSERT(IsHost(), "only expected on host");
    if (!IsHost()) {

        return ASURA_RS_DISCONNECT_REJECTED; }


    if (!s_bLocalClientReceivedFirstUpdate) s_bLocalClientReceivedFirstUpdate = true;

    Asura_Lobby_Player *pxPlayer = NULL;
    switch (usMsgSize) {
        case sizeof(Asura_Lobby_MigrationConnectData): {


            ASURA_ASSERT(IsMigrating(), "Somone attempting to migrate outside of host's migration state (took too long?) - refusing connection");
            if (!IsMigrating()) {

                ASURA_OUTPUT_TO_DEBUGGER("%S LOBBYSYSTEM: ", Asura_Time_System::GetCurrentTimeString(true)); ASURA_OUTPUT_TO_DEBUGGER("%S LOBBYSYSTEM: Player attempting to reconnect to a migrated game after migration has ended, lobby is in %s state\n", Asura_Time_System::GetCurrentTimeString(true), LobbyStateToString(s_eLobbyState)); }

            if (s_eHostMigrationState == ASURA_LOBBY_HOST_MIGRATIONSTATE_STARTING) {

                const Asura_Lobby_MigrationConnectData *pxConnectData = Asura_ReliableSocket_CheckAndExtractData<Asura_Lobby_MigrationConnectData>(pcMsgBody, usMsgSize);
                if (pxConnectData != NULL) {

                    pxPlayer = s_pxLobby->FindPlayer(pxConnectData->m_xPlayerID);
                    ASURA_ASSERT(pxPlayer, "Could not find re-connecting player. Refusing connection");
                    if (pxPlayer != NULL) {

                        pxPlayer->SetInGameStatus(pxConnectData->m_bInGame);
                        pxPlayer->ClearDataChanged();
                        pxPlayer->SetConnectionID(xID); }
                }
            }

            break;
        }
        case sizeof(Asura_Lobby_ConnectData): {

            bool bAllowJoinInProgress = s_bAllowJoinInProgress && !s_bUseRankedLobbies;
            if (!bAllowJoinInProgress && IsGameInProgress()) {


                return ASURA_RS_DISCONNECT_GAME_IN_PROGRESS; }



            const Asura_Lobby_ConnectData *pxConnectData = Asura_ReliableSocket_CheckAndExtractData<Asura_Lobby_ConnectData>(pcMsgBody, usMsgSize);
            if (pxConnectData != NULL) {

                bool bHasReservation = false;
                unsigned char ucPartySize = pxConnectData->m_ucPartyReservedSlots + 1;





                const unsigned int uNumRequiredSlots = pxConnectData->m_ucPartyReservedSlots + 1;
                if (uNumRequiredSlots > s_pxLobby->GetNumFreeSlots()) {


                    if (!bHasReservation) {


                        return ASURA_RS_DISCONNECT_SERVER_FULL; }
                }


                const Asura_NetPlayerID *pxPartyHostID = NULL;



                bool bJoinedParty = false;
                const unsigned char ucTeam = AllocateTeam(pxPartyHostID, uNumRequiredSlots, bHasReservation, bJoinedParty);
                if (ucTeam == 4) {



                    return ASURA_RS_DISCONNECT_SERVER_FULL;
                }


                Asura_Lobby_PlayerData xData(xID, *pxConnectData, ucTeam, ucPartySize);




                if (!bHasReservation && xData.m_eAllowedSlotType != ASURA_LOBBY_SLOT_PRIVATE && HasPassword()) {
                    wchar_t wszPassword[32];


                    Asura_Mem::Copy(wszPassword, pxConnectData->m_wszPassword, sizeof(wszPassword));
                    Asura_Encrypt::TEA_Decrypt(wszPassword, sizeof(wszPassword));
                    if (wcsncmp(wszPassword, GetPassword(), 32) != 0) {

                        return ASURA_RS_DISCONNECT_PASSWORD; }
                }



                pxPlayer = s_pxLobby->AddPlayer(xData);
                if (pxPlayer == NULL) {


                    return ASURA_RS_DISCONNECT_SERVER_FULL;
                }

                RefreshPartySizes();
            }
            break;
        }
        default: {

            ASURA_ASSERTF(false, "Unknown lobby connect data (size %d) - refusing connection", usMsgSize);
            return ASURA_RS_DISCONNECT_WRONG_VERSION; }
    }


    if (pxPlayer != NULL && pxPlayer->IsLocalPlayer()) {

        s_pxLobby->SetHostID(pxPlayer->GetID());
    }


    return pxPlayer != NULL ? ASURA_RS_DISCONNECT_NOT_DISCONNECTED : ASURA_RS_DISCONNECT_REJECTED;
}
// match: 0x010A1380
void Asura_Lobby_System::ChangeState(ASURA_LOBBY_STATE eNewState)
{
    ASURA_OUTPUT_TO_DEBUGGER("%S LOBBYSYSTEM: ", Asura_Time_System::GetCurrentTimeString(true)); ASURA_OUTPUT_TO_DEBUGGER("Changed state to '%s'\n", LobbyStateToString(eNewState));

    if (eNewState != s_eLobbyState) {

        s_ePendingState = eNewState;


        switch (s_eLobbyState) {

            case ASURA_LOBBY_STATE_TERMINATING: { ExitState_Terminating(); break; }
            case ASURA_LOBBY_STATE_PRE_GAME: { ExitState_PreGame(); break; }
            case ASURA_LOBBY_STATE_MIGRATING_DEADHOST: case ASURA_LOBBY_STATE_MIGRATING_PREGAME:
            case ASURA_LOBBY_STATE_MIGRATING_TEST:
                { ExitState_Migrating(); break; }
                default: { break; } }



        switch (eNewState) {

            case ASURA_LOBBY_STATE_INVALID: { break; }
            case ASURA_LOBBY_STATE_CREATING: { EnterState_Creating(); break; }
            case ASURA_LOBBY_STATE_PRE_GAME: { EnterState_PreGame(); break; }
            case ASURA_LOBBY_STATE_JOINING_WAIT_FOR_PASSWORD: { EnterState_Joining_WaitForPassword(); break; }
            case ASURA_LOBBY_STATE_JOINING_PLATFORM_EARLY_INIT: { EnterState_Joining_PlatformEarlyInit(); break; }
            case ASURA_LOBBY_STATE_JOINING_WAIT_FOR_CONNECTION: { EnterState_Joining_WaitForConnection(); break; }
            case ASURA_LOBBY_STATE_JOINING_PLATFORM_LATE_INIT: { EnterState_Joining_PlatformLateInit(); break; }
            case ASURA_LOBBY_STATE_MIGRATING_DEADHOST:
            case ASURA_LOBBY_STATE_MIGRATING_PREGAME:
            case ASURA_LOBBY_STATE_MIGRATING_TEST: { EnterState_Migrating(); break; }
            case ASURA_LOBBY_STATE_MIGRATING_GAME: { EnterState_MigratingGame(); break; }
            case ASURA_LOBBY_STATE_WAITING_FOR_PLAYERS: { EnterState_WaitingForPlayers(); break; }
            case ASURA_LOBBY_STATE_REGISTERING: { EnterState_Registering(); break; }
            case ASURA_LOBBY_STATE_INITIALISING_GAME_CONNECTION: { EnterState_InitialisingGameConnection(); break; }
            case ASURA_LOBBY_STATE_STARTING_GAME: { EnterState_StartingGame(); break; }
            case ASURA_LOBBY_STATE_PLAYING_GAME: { EnterState_PlayingGame(); break; }
            case ASURA_LOBBY_STATE_ENDING_GAME: { EnterState_EndingGame(); break; }
            case ASURA_LOBBY_STATE_POST_GAME: { EnterState_PostGame(); break; }
            case ASURA_LOBBY_STATE_RETURNING_TO_LOBBY: { EnterState_ReturningToLobby(); break; }
            case ASURA_LOBBY_STATE_TERMINATING: { EnterState_Terminating(); break; }

            default: {
                ASURA_ASSERT(false, "invalid lobby state"); }
        }



        s_fStateTime = 0.0f;

        ASURA_LOBBY_STATE ePreviousState = s_eLobbyState;
        s_eLobbyState = eNewState;

        if (g_pfnProjectCallback != NULL) {

            g_pfnProjectCallback(ASURA_LOBBY_EVENT_CHANGE_STATE, &ePreviousState); }
    }

}
// match: 0x010A16F0
void Asura_Lobby_System::BlacklistServerIfRequired(int iNetworkDisconnectionReason)
{
    if (!IsHost() && IsJoining()) {

        switch (iNetworkDisconnectionReason) {
            case ASURA_NDR_UNKNOWN:
            case ASURA_NDR_TIMEOUT:
            case ASURA_NDR_UNABLE_TO_FIND_SERVER:
            case ASURA_NDR_USER_BLOCKED: {





                ASURA_ASSERT(s_pxServerBlacklist, "no blacklist");
                if (s_uNumSearchResults != 0 && s_pxServerBlacklist != NULL) {

                    s_pxServerBlacklist->AddEntry(s_pxSearchResults[s_uIndexOfLobbyToJoin]);
                }
            }
        default: { break; } }
    }






}
// match: 0x010A1870
void Asura_Lobby_System::Terminate(int iNetworkDisconnectionReason)
{
    if (s_eLobbyState == ASURA_LOBBY_STATE_TERMINATING && iNetworkDisconnectionReason == s_iNetworkDisconnectReason) {


        ASURA_OUTPUT_TO_DEBUGGER("%S LOBBYSYSTEM: ", Asura_Time_System::GetCurrentTimeString(true)); ASURA_OUTPUT_TO_DEBUGGER("Ignoring duplicate call to Terminate()\n");
        return; }


    ASURA_OUTPUT_TO_DEBUGGER("%S LOBBYSYSTEM: ", Asura_Time_System::GetCurrentTimeString(true)); ASURA_OUTPUT_TO_DEBUGGER("Terminating, reason: %s\n", Asura_Network::GetStringFromNDR(static_cast<ASURA_NETWORK_DISCONNECT_REASON>(iNetworkDisconnectionReason)));






    bool bIgnoreError = iNetworkDisconnectionReason == ASURA_NDR_NOTDISCONNECTED || iNetworkDisconnectionReason == ASURA_NDR_CLIENTQUIT || iNetworkDisconnectionReason == ASURA_NDR_SERVERQUIT;
    const char *szErrorText = Asura_Network::GetStringFromNDR(static_cast<ASURA_NETWORK_DISCONNECT_REASON>(iNetworkDisconnectionReason));
    ASURA_ASSERTF(bIgnoreError, "Asura_Lobby_System terminated with %s", szErrorText);


    s_iNetworkDisconnectReason = iNetworkDisconnectionReason;





    Asura_Chat_System::ClearHistory();



    if (!Asura_Network::IsDedicatedServer()) {

        s_wszPassword[0] = 0;
    }



    if (s_eLobbyState != ASURA_LOBBY_STATE_PLAYING_GAME || !Asura_NetLinkManager::IsConnected()) {

        if (s_pxLobby != NULL) {

            BlacklistServerIfRequired(iNetworkDisconnectionReason);

            ChangeState(ASURA_LOBBY_STATE_TERMINATING);

            ASURA_RELIABLE_SOCKET_DISCONNECT_REASON eReason = ConvertDisconnectReason(iNetworkDisconnectionReason);

            if (s_pxHostSocket != NULL && s_pxHostSocket->IsActive()) {

                for (unsigned int u = 0; u < s_pxLobby->GetNumPlayers(); u++) {

                    s_pxHostSocket->Disconnect(s_pxLobby->GetPlayerByIndex(u).GetID(), eReason);
                }
            }
            else if (s_pxClientSocket->IsActive()) {

                s_pxClientSocket->Disconnect(false, eReason);
            }

            s_pxLobby->PreDestruction();
            delete s_pxLobby;
            s_pxLobby = NULL;

        } else {

            g_pxInstance->API_Terminate();

            if (s_eLobbyState != ASURA_LOBBY_STATE_INVALID) {

                ChangeState(ASURA_LOBBY_STATE_INVALID);
            }
        }


        s_bJoiningGameInProgress = false;
        s_bConnectedToDedicatedServer = false;
        s_bInvitedToGame = false;
        s_bMigratingGame = false;
        s_bStartNextGameImmediately = false;
        s_bLocalPlayerInGame = false;
    }



























}
// match: 0x010A1D90
void Asura_Lobby_System::EnterState_Creating()
{
    s_bPlatformCreateDone = false;
    s_fStateTimer = fASURA_LOBBY_CREATE_TIMEOUT;
}
// match: 0x010A1DE0
void Asura_Lobby_System::ExecuteState_Creating()
{
    s_fStateTimer -= Asura_Timers::GetFrameTime();
    if (s_fStateTimer < 0.0f) {

        Terminate(11);
        return;
    }

    if (!s_bPlatformCreateDone) {

        if (g_pxInstance->API_UpdateLobbyCreation()) {


            s_bPlatformCreateDone = true;
            if (IsHostingDedicatedServer()) {

                ChangeState(ASURA_LOBBY_STATE_PRE_GAME);

            } else {

                AddLocalPlayerToLobby();
            }
        }
        return; }
    if (s_bLocalClientReceivedFirstUpdate) {

        ChangeState(ASURA_LOBBY_STATE_PRE_GAME);
    }
}
// match: 0x010A1EE0
void Asura_Lobby_System::EnterState_PreGame()
{
    s_fUpdateMessageTimer = 0.0f;
    s_fTimeSyncTimer = 0.0f;

    if (IsHost() && s_pxLobby != NULL) {


        s_pxLobby->SetGameState(ASURA_LOBBY_GAMESTATE_INVALID);
    }









    s_bJoiningGameInProgress = s_pxLobby->GetRound() == s_ucLocalRound;

    ASURA_ASSERT(!s_bMigratingGame, "Shouldn't be set");
    s_bMigratingGame = false;


    Asura_NetLinkManager::RequestNewBandwidthTest();
}
// match: 0x010A2050
void Asura_Lobby_System::ExecuteState_PreGame()
{
    const bool bHost = IsHost();

    ASURA_ASSERT(s_pxLobby, "");
    if (s_pxLobby != NULL && s_pxLobby->GetHostScoreCalc().Update()) {

        ASURA_OUTPUT_TO_DEBUGGER("Local host score has changed (now %d)\n", s_pxLobby->GetHostScoreCalc().GetScore());
        SetLocalPlayerDataChanged(); }


    if (bHost) {

        if (s_bStartNextGameImmediately && CanStartGame()) {

            ASURA_ASSERT(s_pxLobby && (s_pxLobby->GetRound() > 0), "Flag not reset from previous lobby instance?");
            StartGame();
            s_bStartNextGameImmediately = false;
        }


    } else {

        ASURA_ASSERT(!s_bStartNextGameImmediately, "Client should never have this flag set");

        if (s_pxLobby != NULL) {

            switch (s_pxLobby->GetGameState()) {
                case ASURA_LOBBY_GAMESTATE_REGISTERING: {


                    ASURA_ASSERT(s_bUseRankedLobbies, "client not expecting need to register");
                    ChangeState(ASURA_LOBBY_STATE_REGISTERING);
                    break;
                }
                case ASURA_LOBBY_GAMESTATE_MIGRATION: {


                    ASURA_ASSERT(s_bMigrateOnGameStart, "Host is causing a pre-game migration when client disallows it");
                    if (s_bMigrateOnGameStart) {

                        ChangeState(ASURA_LOBBY_STATE_MIGRATING_PREGAME);

                    } else {

                        Terminate(ASURA_NDR_SERVERKICK); }

                    break;
                }
                case ASURA_LOBBY_GAMESTATE_MIGRATION_TEST: {


                    ChangeState(ASURA_LOBBY_STATE_MIGRATING_TEST);
                    break;
                }
                case ASURA_LOBBY_GAMESTATE_INITIALISING:
                case ASURA_LOBBY_GAMESTATE_STARTING:
                case ASURA_LOBBY_GAMESTATE_PLAYING: {


                    ASURA_ASSERT(!s_bUseRankedLobbies, "game started but client did not register, treating as if kicked");
                    if (s_bUseRankedLobbies) {

                        Terminate(ASURA_NDR_SERVERKICK); }

                    else {


                        if (!s_bJoiningGameInProgress) {

                            ChangeState(ASURA_LOBBY_STATE_INITIALISING_GAME_CONNECTION); }
                    }

                    break;
                }
                case ASURA_LOBBY_GAMESTATE_INVALID:
                case ASURA_LOBBY_GAMESTATE_ENDING: {




                    if (s_bJoiningGameInProgress) {



                        s_bJoiningGameInProgress = false;
                    }
                }
                default: { break; } }
        }
    }





}
// match: 0x010A2530
void Asura_Lobby_System::ExitState_PreGame()
{


    if (GetGameState() != ASURA_LOBBY_GAMESTATE_INVALID || s_ePendingState == ASURA_LOBBY_STATE_WAITING_FOR_PLAYERS) {

        s_ucLocalRound = s_pxLobby->GetRound(); }

}
// match: 0x010A25A0
void Asura_Lobby_System::EnterState_Joining_WaitForPassword()
{
    s_fStateTimer = fASURA_LOBBY_PASSWORD_TIMEOUT;
}

// match: 0x010A25F0
void Asura_Lobby_System::ExecuteState_Joining_WaitForPassword()
{
    if (HasPassword()) {

        JoinLobby(s_uIndexOfLobbyToJoin, false);

        return;
    }
    s_fStateTimer -= Asura_Timers::GetFrameTime();
    if (s_fStateTimer <= 0.0f) {


        Terminate(9);
    }

}
// match: 0x010A2690
void Asura_Lobby_System::EnterState_Joining_PlatformEarlyInit()
{
    s_fUpdateTimestamp = 0.0f;
    s_fStateTimer = fASURA_LOBBY_CONNECTION_TIMEOUT;
    s_iEarlyInitNDRReason = 11;
}
// match: 0x010A2700
void Asura_Lobby_System::ExecuteState_Joining_PlatformEarlyInit()
{
    Asura_NetAddress xAddress;
    Asura_NetPort xPort;


    if (s_pxClientSocket != NULL && g_pxInstance->API_PrepareToJoinLobby(s_uIndexOfLobbyToJoin, xAddress, xPort, s_iEarlyInitNDRReason)) {

        Asura_Lobby_ConnectData xConnectData;
        xConnectData.Fill();
        xConnectData.m_uPassword = s_pxSearchResults[s_uIndexOfLobbyToJoin].m_uPassword;
        s_pxClientSocket->Connect(xAddress, xPort, &xConnectData, sizeof(xConnectData));
        s_bLocalPlayerDataChanged = false;
        ChangeState(ASURA_LOBBY_STATE_JOINING_WAIT_FOR_CONNECTION);
    }




    else if (s_pxClientSocket == NULL) {


        ASURA_ASSERT(false, "Should have a client socket by this point");
        Terminate(ASURA_NDR_RELIABLESOCKET_ERROR);

    } else {

        s_fStateTimer -= Asura_Timers::GetFrameTime();
        if (s_fStateTimer <= 0.0f) {


            Terminate(s_iEarlyInitNDRReason); }
    }

}
// match: 0x010A2A40
void Asura_Lobby_System::EnterState_Joining_WaitForConnection()
{
    s_fUpdateTimestamp = 0.0f;
    s_fStateTimer = fASURA_LOBBY_CONNECTION_TIMEOUT;
}
// match: 0x010A2AA0
void Asura_Lobby_System::ExecuteState_Joining_WaitForConnection()
{


    if (s_pxClientSocket != NULL && s_pxClientSocket->IsConnected() && s_bLocalClientReceivedFirstUpdate) {

        ChangeState(ASURA_LOBBY_STATE_JOINING_PLATFORM_LATE_INIT);

    } else {

        s_fStateTimer -= Asura_Timers::GetFrameTime();
        if (s_fStateTimer <= 0.0f) {


            Terminate(ASURA_NDR_TIMEOUT); }
    }

}
// match: 0x010A2B60
void Asura_Lobby_System::EnterState_Joining_PlatformLateInit()
{
    s_fUpdateTimestamp = 0.0f;
    s_fStateTimer = fASURA_LOBBY_CONNECTION_TIMEOUT;

    g_pxInstance->API_CreateLobby(false);




}
// match: 0x010A2BF0
void Asura_Lobby_System::ExecuteState_Joining_PlatformLateInit()
{
    if (g_pxInstance->API_UpdateLobbyCreation()) {

        ChangeState(ASURA_LOBBY_STATE_PRE_GAME);

        return;
    }
    s_fStateTimer -= Asura_Timers::GetFrameTime();
    if (s_fStateTimer <= 0.0f) {


        Terminate(11);
    }

}
// match: 0x010A2CA0
void Asura_Lobby_System::EnterState_Migrating()
{
    s_fStateTimer = fASURA_LOBBY_MIGRATION_TIMEOUT;


    s_ePreMigrationState = s_eLobbyState;

    ASURA_LOBBY_CLIENT_MIGRATIONSTATE eClientMigrationState = ASURA_LOBBY_CLIENT_MIGRATIONSTATE_NONE;
    ASURA_LOBBY_HOST_MIGRATIONSTATE eHostMigrationState = ASURA_LOBBY_HOST_MIGRATIONSTATE_NONE;






    ASURA_ASSERT(!s_bMigratingGame, "");
    s_bMigratingGame = s_bMigrateGame && GetGameState() == ASURA_LOBBY_GAMESTATE_PLAYING;

    ASURA_ASSERT(s_pxLobby, "");
    if (s_pxLobby != NULL) {

        eClientMigrationState = ASURA_LOBBY_CLIENT_MIGRATIONSTATE_DISCONNECTING;

        if (IsHost()) {


            ASURA_ASSERT(s_pxLobby->GetHostID().IsValid(), "Dead migration started for a host?");

            Asura_Lobby_Player *pxLocalPlayer = s_pxLobby->FindLocalPlayer();
            ASURA_ASSERT(pxLocalPlayer, "");
            if (pxLocalPlayer != NULL && pxLocalPlayer->IsABestHost()) {


                return; }


            if (s_ePendingState == ASURA_LOBBY_STATE_MIGRATING_TEST) {

                s_pxLobby->SetGameState(ASURA_LOBBY_GAMESTATE_MIGRATION_TEST);

            } else {

                s_pxLobby->SetGameState(ASURA_LOBBY_GAMESTATE_MIGRATION); }

            eHostMigrationState = ASURA_LOBBY_HOST_MIGRATIONSTATE_STOPPING;


            GenerateDataUpdates();

        } else {

            const Asura_Lobby_Player &xBestHost = s_pxLobby->FindUniqueBestHost();
            if (xBestHost.IsLocalPlayer()) {

                eHostMigrationState = ASURA_LOBBY_HOST_MIGRATIONSTATE_STARTING; }

            else {

                eHostMigrationState = ASURA_LOBBY_HOST_MIGRATIONSTATE_NONE; }
        }


        ChangeHostMigrationState(eHostMigrationState);
        ChangeClientMigrationState(eClientMigrationState);
    }
}
// match: 0x010A2FF0
void Asura_Lobby_System::ExecuteState_Migrating()
{
    switch (s_eHostMigrationState) {

        case ASURA_LOBBY_HOST_MIGRATIONSTATE_STARTING: ExecuteHostMigrationState_Starting(); break;
        case ASURA_LOBBY_HOST_MIGRATIONSTATE_STOPPING: ExecuteHostMigrationState_Stopping(); break;
    }




    switch (s_eClientMigrationState) {

        case ASURA_LOBBY_CLIENT_MIGRATIONSTATE_DISCONNECTING: ExecuteClientMigrationState_Disconnecting(); break;
        case ASURA_LOBBY_CLIENT_MIGRATIONSTATE_FINDHOST: ExecuteClientMigrationState_FindHost(); break;
        case ASURA_LOBBY_CLIENT_MIGRATIONSTATE_CONNECTING: ExecuteClientMigrationState_Connecting(); break;
    }



    if (s_eClientMigrationState == ASURA_LOBBY_CLIENT_MIGRATIONSTATE_NONE && s_eHostMigrationState == ASURA_LOBBY_HOST_MIGRATIONSTATE_NONE) {


        ASURA_LOBBY_GAMESTATE eGamestate = GetGameState();

        ASURA_OUTPUT_TO_DEBUGGER("%S LOBBYSYSTEM: ", Asura_Time_System::GetCurrentTimeString(true));


        ASURA_OUTPUT_TO_DEBUGGER("End-of-migration: Gamestate is %s, Pre-Migration-State is %s\n", LobbyGameStateToString(eGamestate), LobbyStateToString(s_ePreMigrationState));

        if (IsHost()) {

            if (s_eLobbyState == ASURA_LOBBY_STATE_MIGRATING_PREGAME) {

                if (s_bUseRankedLobbies) {

                    ChangeState(ASURA_LOBBY_STATE_REGISTERING);

                } else {

                    ChangeState(ASURA_LOBBY_STATE_INITIALISING_GAME_CONNECTION);
                }

            } else {

                switch (s_ePreMigrationState) {
                    case ASURA_LOBBY_STATE_PRE_GAME: {


                        ASURA_ASSERT(!s_bLocalPlayerInGame, "");
                        ChangeState(ASURA_LOBBY_STATE_PRE_GAME);
                        break;
                    }
                    case ASURA_LOBBY_STATE_PLAYING_GAME: {


                        ASURA_ASSERT(s_bLocalPlayerInGame, "");
                        if (eGamestate == ASURA_LOBBY_GAMESTATE_MIGRATING_GAME) {



                            ASURA_ASSERT(s_bMigrateGame || s_bMigratingGame, "");
                            ChangeState(ASURA_LOBBY_STATE_MIGRATING_GAME);

                        } else {


                            ChangeState(ASURA_LOBBY_STATE_ENDING_GAME); }

                        break;
                    }
                    case ASURA_LOBBY_STATE_POST_GAME: {


                        ASURA_ASSERT(!s_bLocalPlayerInGame, "");

                        ChangeState(ASURA_LOBBY_STATE_POST_GAME);
                        break;
                    }
                    default: {


                        ASURA_ASSERTF(false, "Unhandled premigrationstate (%s) during lobby migration on the new host", LobbyStateToString(s_ePreMigrationState));
                        Terminate(ASURA_NDR_UNKNOWN); }
                }
            }


        } else {

            ASURA_ASSERT(s_pxLobby, "");

            switch (s_ePreMigrationState) {
                case ASURA_LOBBY_STATE_PRE_GAME: {


                    ASURA_ASSERT(!s_bLocalPlayerInGame, "");
                    if (s_eLobbyState == ASURA_LOBBY_STATE_MIGRATING_PREGAME) {

                        switch (eGamestate) {

                            case ASURA_LOBBY_GAMESTATE_REGISTERING: ChangeState(ASURA_LOBBY_STATE_REGISTERING); break;
                            case ASURA_LOBBY_GAMESTATE_INITIALISING: ChangeState(ASURA_LOBBY_STATE_INITIALISING_GAME_CONNECTION); break;
                            default: {

                                ASURA_ASSERTF(false, "Unhandled gamestate (%d) during lobby migration on a client", s_pxLobby->GetGameState());
                            }
                        }



                    } else {

                        ChangeState(ASURA_LOBBY_STATE_PRE_GAME); }

                    break;
                }
                case ASURA_LOBBY_STATE_PLAYING_GAME: {

                    ASURA_ASSERT(s_bLocalPlayerInGame, "");
                    if (eGamestate == ASURA_LOBBY_GAMESTATE_MIGRATING_GAME) {

                        ASURA_ASSERT(s_bMigrateGame || s_bMigratingGame, "");
                        ChangeState(ASURA_LOBBY_STATE_MIGRATING_GAME);

                    } else {

                        ChangeState(ASURA_LOBBY_STATE_ENDING_GAME); }

                    break;
                }
                case ASURA_LOBBY_STATE_POST_GAME: {

                    ASURA_ASSERT(!s_bLocalPlayerInGame, "");

                    ChangeState(ASURA_LOBBY_STATE_POST_GAME);
                    break;
                }
                default: {


                    ASURA_ASSERTF(false, "Unhandled premigrationstate (%s) during lobby migration on a client", LobbyStateToString(s_ePreMigrationState));
                }
            }
        }


    } else {

        s_fStateTimer -= Asura_Timers::GetFrameTime();
        if (s_fStateTimer <= 0.0f && !dbg_bDisableMigrationTimeouts) {


            if (s_eLobbyState == ASURA_LOBBY_STATE_MIGRATING_DEADHOST) {

                DeadMigrationFailed();

            } else {



                ASURA_ASSERTF(s_eLobbyState == ASURA_LOBBY_STATE_MIGRATING_PREGAME || s_eLobbyState == ASURA_LOBBY_STATE_MIGRATING_TEST, "Unexpected state for migration timeout (%d)", s_eLobbyState);
                Terminate(ASURA_NDR_TIMEOUT); }
        }
    }

}
// match: 0x010A3920
void Asura_Lobby_System::ExitState_Migrating()
{
    s_ePreMigrationState = ASURA_LOBBY_STATE_INVALID;
}
// match: 0x010A3960
void Asura_Lobby_System::EnterState_MigratingGame()
{
    ASURA_ASSERT(GetGameState() == ASURA_LOBBY_GAMESTATE_MIGRATING_GAME, "ExecuteHostMigrationState_Starting should have set this for everyone");
    ASURA_ASSERT(s_bMigratingGame, "");
}
// match: 0x010A3A70
void Asura_Lobby_System::ExecuteState_MigratingGame()
{

    ChangeState(ASURA_LOBBY_STATE_INITIALISING_GAME_CONNECTION);
}
// match: 0x010A3AC0
void Asura_Lobby_System::EnterState_WaitingForPlayers()
{
    ASURA_ASSERT(IsHost() || s_bJoiningGameInProgress, "Only host should be in this state");
    s_fStateTimer = fASURA_LOBBY_WAITFORPLAYERS_TIMEOUT;
}
// match: 0x010A3B90
void Asura_Lobby_System::ExecuteState_WaitingForPlayers()
{
    ASURA_ASSERT(IsHost() || s_bJoiningGameInProgress, "Only host should be in this state");

    s_fStateTimer -= Asura_Timers::GetFrameTime();

    bool bTimeout = s_fStateTimer <= 0.0f;
    bool bWaitingForPlayers = false;
    if (IsHost()) {

        for (unsigned int u = 0; u < GetNumPlayers(); u++) {

            const Asura_Lobby_Player *pxPlayer = GetPlayerByIndex(u);
            if (pxPlayer != NULL && pxPlayer->GetPartyReservedSlots() > 0) {

                bWaitingForPlayers = true;
                break; }

        }
    }

    if (!bWaitingForPlayers || bTimeout) {

        if (IsHost()) {

            if (s_bMigrateOnGameStart)

                ChangeState(ASURA_LOBBY_STATE_MIGRATING_PREGAME);

            else {

                if (s_bUseRankedLobbies) {

                    ChangeState(ASURA_LOBBY_STATE_REGISTERING); }

                else {

                    ChangeState(ASURA_LOBBY_STATE_INITIALISING_GAME_CONNECTION); } } }

        else {

            if (s_bJoiningGameInProgress) {

                if (s_bUseRankedLobbies) {

                    Terminate(ASURA_NDR_SERVERKICK); }

                else {

                    ChangeState(ASURA_LOBBY_STATE_INITIALISING_GAME_CONNECTION); } }


            else {

                ASURA_ASSERT(false, "Unhandled logic for starting game"); } }
    }

}
// match: 0x010A3E50
void Asura_Lobby_System::EnterState_Registering()
{
    s_fStateTimer = fASURA_LOBBY_REGISTERING_TIMEOUT * 2.0f;

    if (IsHost() && s_pxLobby != NULL) {

        s_pxLobby->SetGameState(ASURA_LOBBY_GAMESTATE_REGISTERING);
    }



}
// match: 0x010A3EE0
void Asura_Lobby_System::ExecuteState_Registering()
{
    ASURA_ASSERT(s_pxLobby, "no lobby");
    if (s_pxLobby == NULL) {

        return;
    }

    if (IsHost()) {

        unsigned int uNumUnregistered = 0;
        Asura_Lobby_Player *apxUnregisteredPlayers[ASURA_LOBBY_MAX_PLAYERS];

        for (unsigned int u = 0; u < s_pxLobby->GetNumPlayers(); u++) {

            Asura_Lobby_Player &xPlayer = s_pxLobby->GetPlayerByIndex(u);
            if (!xPlayer.IsLocalPlayer() && !xPlayer.HasRegistered()) {

                ASURA_ASSERT(uNumUnregistered < ASURA_LOBBY_MAX_PLAYERS, "lobby has more players than max");
                apxUnregisteredPlayers[uNumUnregistered++] = &xPlayer;
            }
        }

        if (uNumUnregistered == 0) {


            g_pxInstance->API_UpdateSessionRegistration();
            if (s_bRegistered) {


                ChangeState(ASURA_LOBBY_STATE_INITIALISING_GAME_CONNECTION);

            } else {

                s_fStateTimer -= Asura_Timers::GetFrameTime();
                if (s_fStateTimer <= 0.0f) {

                    Terminate(ASURA_NDR_TIMEOUT);
                    return;
                }
            }

        } else {

            s_fStateTimer -= Asura_Timers::GetFrameTime();
            if (s_fStateTimer <= fASURA_LOBBY_REGISTERING_TIMEOUT) {


                for (unsigned int u = 0; u < uNumUnregistered; u++) {

                    const ASURA_RELIABLE_SOCKET_DISCONNECT_REASON eDisconnectReason = ASURA_RS_DISCONNECT_REJECTED;

                    Asura_ReliableConnectionID xID = apxUnregisteredPlayers[u]->GetID();
                    if (s_pxLobby->RemovePlayer(xID, eDisconnectReason)) {


                        s_pxHostSocket->SendMessageToAllExcept(4, sizeof(xID), &xID, xID);


                        s_pxHostSocket->Disconnect(xID, eDisconnectReason);
                    }
                }
            }
        }


    } else {


        if (g_pxInstance->API_UpdateSessionRegistration()) {

            if (!s_bRegistered) {

                Terminate(ASURA_NDR_TIMEOUT);
                return;

            } else {


                SetLocalPlayerDataChanged();
            }
        }




        if (s_pxLobby->GetGameState() == ASURA_LOBBY_GAMESTATE_INITIALISING) {

            ChangeState(ASURA_LOBBY_STATE_INITIALISING_GAME_CONNECTION);
        }

        s_fStateTimer -= Asura_Timers::GetFrameTime();
        if (s_fStateTimer <= 0.0f) {

            Terminate(ASURA_NDR_TIMEOUT);
        }
    }
}
// match: 0x010A4360
void Asura_Lobby_System::EnterState_InitialisingGameConnection()
{


    s_bPlatformInitialisingGameConnectionDone = !s_bNeedUDPConnection;

    s_fStateTimer = fASURA_LOBBY_INITIALISING_GAME_TIMEOUT;

    s_acGameAddress[0] = 0;

    ASURA_ASSERT(s_pxLobby, "");
    if (s_pxLobby != NULL) {


        if (IsHost() || !s_bJoiningGameInProgress) {

            s_pxLobby->ResetAllClientGuids(); }


        if (IsHost()) {

            s_pxLobby->SetGameState(ASURA_LOBBY_GAMESTATE_INITIALISING); }
    }

}
// match: 0x010A4490
void Asura_Lobby_System::ExecuteState_InitialisingGameConnection()
{
    bool bTimeout = false;

    s_fStateTimer -= Asura_Timers::GetFrameTime();
    if (s_fStateTimer <= 0.0f) {

        bTimeout = true; }


    if (!s_bPlatformInitialisingGameConnectionDone && !dbg_bTestGameConnectFailure) {



        s_bPlatformInitialisingGameConnectionDone = g_pxInstance->API_UpdateInitialisingGameConnection(); }

    static ASURA_LOBBY_STATE eNextState = ASURA_LOBBY_STATE_STARTING_GAME;

    if (s_bMigratingGame) {


        eNextState = ASURA_LOBBY_STATE_PLAYING_GAME; }


    if (IsHost()) {

        ASURA_ASSERT(s_acGameAddress[0] == 0, "Platform code has set the game address on host");

        unsigned int uPlayersStillJoining = 0;


        if (s_bNeedUDPConnection) {

            for (unsigned int u = 0; u < s_pxLobby->GetNumPlayers(); u++) {

                const Asura_Lobby_Player &xPlayer = s_pxLobby->GetPlayerByIndex(u);
                if (!xPlayer.GetHasClientGuid()) uPlayersStillJoining++;
            }
        }

        if (bTimeout || uPlayersStillJoining == 0) {

            if (s_bPlatformInitialisingGameConnectionDone) {

                if (uPlayersStillJoining > 0) {

                    for (unsigned int u = 0; u < s_pxLobby->GetNumPlayers(); u++) {

                        const Asura_Lobby_Player &xPlayer = s_pxLobby->GetPlayerByIndex(u);
                        if (!xPlayer.GetHasClientGuid()) {

                            const ASURA_RELIABLE_SOCKET_DISCONNECT_REASON eDisconnectReason = ASURA_RS_DISCONNECT_TIMEOUT;

                            Asura_ReliableConnectionID xID = xPlayer.GetID();
                            if (s_pxLobby->RemovePlayer(xID, eDisconnectReason)) {


                                s_pxHostSocket->SendMessageToAllExcept(4, sizeof(xID), &xID, xID);


                                s_pxHostSocket->Disconnect(xID, ASURA_RS_DISCONNECT_TIMEOUT);
                                ASURA_OUTPUT_TO_DEBUGGER("%S LOBBYSYSTEM: ", Asura_Time_System::GetCurrentTimeString(true)); ASURA_OUTPUT_TO_DEBUGGER("Disconnecting player with ID %i due to not connecting during the initialization state\n", xID.AsInt()); }
                        }

                    }
                }

                ChangeState(eNextState); }

            else if (bTimeout) {


                Terminate(ASURA_NDR_TIMEOUT); }
        }


    } else {

        if (s_pxLobby != NULL && s_bPlatformInitialisingGameConnectionDone && (s_pxLobby->GetGameState() == ASURA_LOBBY_GAMESTATE_STARTING || s_pxLobby->GetGameState() == ASURA_LOBBY_GAMESTATE_PLAYING)) {

            ASURA_ASSERT(!(s_pxLobby->GetGameState() == ASURA_LOBBY_GAMESTATE_STARTING && eNextState == ASURA_LOBBY_STATE_PLAYING_GAME), "Host requesting start but client attempting to skip (expecting in-game migration?)");
            ChangeState(eNextState); }

        else if (s_bJoiningGameInProgress && bTimeout) {


            Terminate(ASURA_NDR_TIMEOUT); }
    }

}
// match: 0x010A4960
void Asura_Lobby_System::EnterState_StartingGame()
{




    s_fStateTimer = fASURA_LOBBY_STARTING_GAME_TIMEOUT;

    if (IsHost() && s_pxLobby != NULL) {

        s_pxLobby->SetGameState(ASURA_LOBBY_GAMESTATE_STARTING);
    }

    s_eGameCompletionStatus = ASURA_LOBBY_GAME_COMPLETION_UNSET;

    if (IsHost() && s_pxLobby != NULL) {

        s_pxGameCompletionHistory->IncrementNumGamesHosted();
    }

    s_pxGameCompletionHistory->IncrementNumGamesStarted();


    s_pxGameCompletionHistory->WriteData_Start();
}
// match: 0x010A4B90
void Asura_Lobby_System::ExecuteState_StartingGame()
{
    const bool bFinishedWritingCompletion = s_pxGameCompletionHistory->WriteData_Update();
    if (!bFinishedWritingCompletion || !g_pxInstance->API_UpdateStartingSession()) {

        s_fStateTimer -= Asura_Timers::GetFrameTime();
        if (s_fStateTimer <= 0.0f) {


            Terminate(ASURA_NDR_TIMEOUT); }

        return; }

























    ChangeState(ASURA_LOBBY_STATE_PLAYING_GAME);
}
// match: 0x010A4C60
// stop: relocation CRC: ucIgnore scope 8, ours 6 (+2 before line 3724); 11/11 lines exact (rules out multi-line nested if), sibling EnterState_PreGame matches at scope 6 with single if (IsHost() && s_pxLobby != NULL), empty else { } fits gap 3719..3723 but all 4 other builds (remastered, avp0820, avp0802, rw126) have no code there
void Asura_Lobby_System::EnterState_PlayingGame() {
    s_fUpdateMessageTimer = 0.0f;

    if (IsHost() && s_pxLobby != NULL) {

        s_pxLobby->SetGameState(ASURA_LOBBY_GAMESTATE_PLAYING);
    }





    ASURA_ASSERT(s_bFinishedPostGameState || IsMigratingGame(), "LeavePostGameState() was not called");
    s_bFinishedPostGameState = false;


    s_bMigratingGame = false;

    s_bLocalPlayerReady = false;
    s_bLocalPlayerInGame = true;
    SetLocalPlayerDataChanged();
}
// match: 0x010A4D80
void Asura_Lobby_System::ExecuteState_PlayingGame()
{


    if (IsHost() && s_bNeedUDPConnection) {

        for (unsigned int u = 0; s_pxLobby != NULL && u < s_pxLobby->GetNumPlayers(); u++) {

            Asura_Lobby_Player &xPlayer = s_pxLobby->GetPlayerByIndex(u);
            if (!xPlayer.GetHasClientGuid()) {

                xPlayer.UpdateTimer();
                if (xPlayer.GetTimer() < 0.0f) {

                    if (IsHost()) {

                        const ASURA_RELIABLE_SOCKET_DISCONNECT_REASON eDisconnectReason = ASURA_RS_DISCONNECT_REJECTED;

                        Asura_ReliableConnectionID xID = xPlayer.GetID();
                        if (s_pxLobby->RemovePlayer(xID, eDisconnectReason)) {


                            s_pxHostSocket->SendMessageToAllExcept(4, sizeof(xID), &xID, xID);


                            s_pxHostSocket->Disconnect(xID, ASURA_RS_DISCONNECT_REJECTED); }
                    }
                }
            }

        }
    }
}
// match: 0x010A4FA0
void Asura_Lobby_System::EnterState_Terminating()
{
    s_fStateTimer = fASURA_LOBBY_TERMINATING_TIMEOUT;
}
// match: 0x010A4FF0
void Asura_Lobby_System::ExecuteState_Terminating()
{
    s_fStateTimer -= Asura_Timers::GetFrameTime();

    if (s_fStateTimer > 0.0f) {

        if (s_pxHostSocket != NULL && s_pxHostSocket->GetNumConnections() > 0) {

            return; }




        if (s_pxClientSocket != NULL && s_pxClientSocket->IsActive()) {

            return; }


        if (!g_pxInstance->API_UpdateTerminating()) {

            return; }
    }


    ChangeState(ASURA_LOBBY_STATE_INVALID);
}
// match: 0x010A50F0
void Asura_Lobby_System::ExitState_Terminating()
{
    if (s_pxHostSocket != NULL && s_pxHostSocket->IsActive()) {

        ASURA_ASSERT(s_pxHostSocket->GetNumConnections() == 0, "Host socket failed to disconnect all clients during Terminating state. Forcing the socket closed.");
        s_pxHostSocket->Close(); }


    g_pxInstance->API_Terminate();


    if (s_iNetworkDisconnectReason == ASURA_NDR_CLIENTQUIT) {

        s_iNetworkDisconnectReason = ASURA_NDR_NOTDISCONNECTED; }

}
// match: 0x010A5230
void Asura_Lobby_System::EnterState_EndingGame()
{

    s_bMigratingGame = false;

    if (s_eLobbyState == ASURA_LOBBY_STATE_MIGRATING_DEADHOST) {



        s_eGameCompletionStatus = ASURA_LOBBY_GAME_COMPLETED;
    }



    ASURA_ASSERT(s_eGameCompletionStatus != ASURA_LOBBY_GAME_COMPLETION_UNSET, "Project code needs to call Asura_Lobby_System::CompletedGame() before calling Asura_Lobby_System::EndGame()");


    if (IsHost() && s_pxLobby != NULL) {




        s_pxLobby->SetNextRound();
        s_pxLobby->SetGameState(ASURA_LOBBY_GAMESTATE_ENDING);
    }










































    s_fStateTimer = fASURA_LOBBY_ENDING_GAME_TIMEOUT;

    g_pxInstance->API_EndGame();


    s_pxGameCompletionHistory->WriteData_Start();

    s_bPlatformInitialisingGameConnectionDone = false;
}
// match: 0x010A5380
void Asura_Lobby_System::ExecuteState_EndingGame()
{
    const bool bFinishedWritingCompletion = s_pxGameCompletionHistory->WriteData_Update();
    if (!bFinishedWritingCompletion || !g_pxInstance->API_UpdateEndingSession()) {

        s_fStateTimer -= Asura_Timers::GetFrameTime();
        if (s_fStateTimer <= 0.0f) {


            s_iNetworkDisconnectReason = ASURA_NDR_TIMEOUT;

        } else {

            return; }
    }






    s_eGameCompletionStatus = ASURA_LOBBY_GAME_COMPLETION_UNSET;

    ChangeState(ASURA_LOBBY_STATE_POST_GAME);
}




// match: 0x010A5460
void Asura_Lobby_System::EnterState_PostGame()
{
    s_fStateTimer = fASURA_LOBBY_POST_GAME_MARSHALLING;


    g_bShouldWriteMarshalingWaitDebug = true;
    g_bShouldWritePostGameWaitDebug = true;

}
// match: 0x010A54C0
void Asura_Lobby_System::ExecuteState_PostGame()
{
    if (s_bLocalPlayerInGame) {

        s_bLocalPlayerInGame = false;
        SetLocalPlayerDataChanged(); }



    s_fStateTimer -= Asura_Timers::GetFrameTime();
    const bool bTimeout = s_bFinishedPostGameState && s_fStateTimer <= 0.0f;

    if (IsHost()) {









        bool bAnyClientsStillEndingGame = false;
        for (unsigned int uPlayer = 0; uPlayer < s_pxLobby->GetNumPlayers(); uPlayer++) {

            Asura_Lobby_Player &xPlayer = s_pxLobby->GetPlayerByIndex(uPlayer);
            if (xPlayer.GetInGameStatus()) {

                bAnyClientsStillEndingGame = true;
                break; }

        }

        if (bAnyClientsStillEndingGame) {

            if (bTimeout) {

                ASURA_OUTPUT_TO_DEBUGGER("%S LOBBYSYSTEM: ", Asura_Time_System::GetCurrentTimeString(true)); ASURA_OUTPUT_TO_DEBUGGER("Post Game: Host timed out waiting for Client(s)\n");
                ASURA_ASSERT(false, "Post Game: Host timed out waiting for Client(s)"); }



            else {


                if (g_bShouldWriteMarshalingWaitDebug) {

                    ASURA_OUTPUT_TO_DEBUGGER("%S LOBBYSYSTEM: ", Asura_Time_System::GetCurrentTimeString(true)); ASURA_OUTPUT_TO_DEBUGGER("Post Game: Host Waiting for Clients...\n");
                    g_bShouldWriteMarshalingWaitDebug = false; }


                return; }
        }


    } else {



        if (!ReadyToReturnToLobby()) {

            if (bTimeout) {

                ASURA_OUTPUT_TO_DEBUGGER("%S LOBBYSYSTEM: ", Asura_Time_System::GetCurrentTimeString(true)); ASURA_OUTPUT_TO_DEBUGGER("Post Game: Client timed out waiting for Host\n");
                ASURA_ASSERT(false, "Post Game: Client timed out waiting for Host"); }




            else {


                if (g_bShouldWriteMarshalingWaitDebug) {

                    ASURA_OUTPUT_TO_DEBUGGER("%S LOBBYSYSTEM: ", Asura_Time_System::GetCurrentTimeString(true)); ASURA_OUTPUT_TO_DEBUGGER("Post Game: Client Waiting for Host...\n");
                    g_bShouldWriteMarshalingWaitDebug = false; }


                return; }
        }
    }



    const bool bReturnToLobby = s_pxLobby != NULL && !s_bDontReturnToLobbyOnce && s_bAllowReturnToLobbyAfterGame && !s_bUseRankedLobbies && s_iNetworkDisconnectReason == 0 && (Asura_Network::GetReasonForDisconnection() == ASURA_NDR_NOTDISCONNECTED || Asura_Network::GetReasonForDisconnection() == ASURA_NDR_SERVERQUIT);


    if (g_bShouldWritePostGameWaitDebug) {

        ASURA_OUTPUT_TO_DEBUGGER("%S LOBBYSYSTEM: ", Asura_Time_System::GetCurrentTimeString(true)); ASURA_OUTPUT_TO_DEBUGGER("Post Game: waiting for project flag\n");
        g_bShouldWritePostGameWaitDebug = false; }




    if (IsHost() && GetGameState() != ASURA_LOBBY_GAMESTATE_INVALID) {

        s_pxLobby->SetGameState(ASURA_LOBBY_GAMESTATE_INVALID); }



    if (!s_bFinishedPostGameState && !bTimeout) {

        return; }






    ASURA_OUTPUT_TO_DEBUGGER("%S LOBBYSYSTEM: ", Asura_Time_System::GetCurrentTimeString(true)); ASURA_OUTPUT_TO_DEBUGGER("Postgame finished (As %s)\n", IsHost() ? "Host" : "Client");



    if (bReturnToLobby) {

        ChangeState(ASURA_LOBBY_STATE_RETURNING_TO_LOBBY);

    } else {


        Terminate(s_iNetworkDisconnectReason); }


}
// match: 0x010A59B0
void Asura_Lobby_System::EnterState_ReturningToLobby()
{
    s_fStateTimer = fASURA_LOBBY_RETURNING_TO_LOBBY_TIMEOUT;


    s_bLocalPlayerReady = false;



    s_bJoiningGameInProgress = false;

    SetLocalPlayerDataChanged();
}
// match: 0x010A5A20
void Asura_Lobby_System::ClearLocalPlayerReady()
{
    if (s_bLocalPlayerReady) {


        s_bLocalPlayerReady = false;
        SetLocalPlayerDataChanged();
    }
}

// match: 0x010A5A80
bool Asura_Lobby_System::ReadyToReturnToLobby()
{
    ASURA_LOBBY_GAMESTATE eGameState = GetGameState();
    const bool bGameStillInProgress = s_pxLobby->GetRound() == s_ucLocalRound;



    return !(eGameState != ASURA_LOBBY_GAMESTATE_INVALID && !bGameStillInProgress && (eGameState == ASURA_LOBBY_GAMESTATE_ENDING || bGameStillInProgress));
}
// match: 0x010A5B40
void Asura_Lobby_System::ExecuteState_ReturningToLobby()
{
    s_fStateTimer -= Asura_Timers::GetFrameTime();



    if (ReadyToReturnToLobby()) {

        if (g_pxInstance->API_ReturnToLobby()) {

            if (IsHost()) {

                s_pxLobby->SetGameState(ASURA_LOBBY_GAMESTATE_INVALID);
            }

            ChangeState(ASURA_LOBBY_STATE_PRE_GAME);
        }
    }

    if (s_fStateTimer <= 0.0f) {


        Terminate(11);
    }
}

// match: 0x010A5C20
void Asura_Lobby_System::ChangeSearchState(ASURA_LOBBY_SEARCHSTATE eNewState)
{
    if (s_pxSearchResults == NULL || !s_bInitialised) {


        ASURA_ASSERTF(s_eSearchState == ASURA_LOBBY_SEARCHSTATE_NOT_SEARCHING, "Trying to change search state to %d while uninitialised", eNewState);
        eNewState = ASURA_LOBBY_SEARCHSTATE_NOT_SEARCHING; }


    switch (eNewState) {

        case ASURA_LOBBY_SEARCHSTATE_NOT_SEARCHING: { break; }
        case ASURA_LOBBY_SEARCHSTATE_SEARCHING: { EnterSearchState_Searching(); break; }
        case ASURA_LOBBY_SEARCHSTATE_GETTING_PINGS: { EnterSearchState_GettingPings(); break; }
        case ASURA_LOBBY_SEARCHSTATE_SEARCH_COMPLETE: { break; }
        default: {

            ASURA_ASSERT(false, "invalid lobby state"); }
    }



    ASURA_LOBBY_SEARCHSTATE ePreviousState = s_eSearchState;
    s_eSearchState = eNewState;

    if (g_pfnProjectCallback != NULL) {

        g_pfnProjectCallback(ASURA_LOBBY_EVENT_CHANGE_SEARCHSTATE, &ePreviousState); }

}
// match: 0x010A5E40
void Asura_Lobby_System::EnterSearchState_Searching()
{
    ASURA_ASSERT(s_bInitialised && s_pxSearchResults, "Should be impossible");

    s_uNumSearchResults = 0;


    Asura_Mem::Set(s_pxSearchResults, 0, ASURA_LOBBY_MAX_SEARCH_RESULTS * sizeof(Asura_Lobby_ListEntry));
    for (unsigned int u = 0; u < ASURA_LOBBY_MAX_SEARCH_RESULTS; u++) {

        s_pxSearchResults[u].m_sPing = -1;
    }

    g_pxInstance->API_BeginSearch(s_eLobbySearchType);
}
// match: 0x010A5F80
void Asura_Lobby_System::ExecuteSearchState_Searching()
{
    if (!g_pxInstance->API_SearchHasFinished()) {

        return;
    }

    for (unsigned int u = 0; u < s_uNumSearchResults; u++) {


        s_pxSearchResults[u].m_bIsRanked = s_bUseRankedLobbies;


        ASURA_ASSERT(s_pxServerBlacklist, "no blacklist");

        s_pxSearchResults[u].m_bIsBlacklisted = s_pxServerBlacklist != NULL ? s_pxServerBlacklist->FindEntry(s_pxSearchResults[u]) : false;
    }

    if (s_pfnProjectLocalSortComparator != NULL) {

        ResortSearchResults();
    }

    ChangeSearchState(ASURA_LOBBY_SEARCHSTATE_GETTING_PINGS);
}
// match: 0x010A6130
void Asura_Lobby_System::EnterSearchState_GettingPings()
{
}
// match: 0x010A6160
void Asura_Lobby_System::ExecuteSearchState_GettingPings()
{
    if (g_pxInstance->API_UpdateGetPings()) {

        ChangeSearchState(ASURA_LOBBY_SEARCHSTATE_SEARCH_COMPLETE);
    }
}

// match: 0x010A61E0
void Asura_Lobby_System::ChangeHostMigrationState(ASURA_LOBBY_HOST_MIGRATIONSTATE eNewState)
{
    ASURA_OUTPUT_TO_DEBUGGER("%S LOBBYSYSTEM: ", Asura_Time_System::GetCurrentTimeString(true)); ASURA_OUTPUT_TO_DEBUGGER("Changing to host migration state %s\n", HostMigratingStateToString(eNewState));

    if (eNewState == s_eHostMigrationState) return;

    switch (eNewState) {

        case ASURA_LOBBY_HOST_MIGRATIONSTATE_STARTING: { EnterHostMigrationState_Starting(); break; }
        case ASURA_LOBBY_HOST_MIGRATIONSTATE_STOPPING: { EnterHostMigrationState_Stopping(); break; }
        case ASURA_LOBBY_HOST_MIGRATIONSTATE_NONE: { break; }

        default: {
            ASURA_ASSERT(false, "invalid lobby host migration state");
        }
    }


    s_eHostMigrationState = eNewState;
}
// match: 0x010A6320
void Asura_Lobby_System::EnterHostMigrationState_Stopping()
{
    s_fHostMigrationTimeout = fASURA_LOBBY_MIGRATION_HOST_STOPPING_TIMEOUT;

    g_pxInstance->API_ServerStartMigration(false);
}
// match: 0x010A63A0
void Asura_Lobby_System::ExecuteHostMigrationState_Stopping()
{
    s_fHostMigrationTimeout -= Asura_Timers::GetFrameTime();
    if ((s_fHostMigrationTimeout <= 0.0f && !dbg_bDisableMigrationTimeouts) || s_pxHostSocket->GetNumConnections() == 0) {

        s_pxHostSocket->Close();
        ChangeHostMigrationState(ASURA_LOBBY_HOST_MIGRATIONSTATE_NONE);
    }
}
// match: 0x010A6470
void Asura_Lobby_System::EnterHostMigrationState_Starting()
{
    s_fHostMigrationTimeout = fASURA_LOBBY_MIGRATION_HOST_STARTING_TIMEOUT;

    g_pxInstance->API_ServerStartMigration(true);

    if (!SetupHostPort()) {

        ASURA_ASSERT(false, "Error creating lobby sockets");

        s_iNetworkDisconnectReason = 20;
        ChangeState(ASURA_LOBBY_STATE_INVALID);

        return;
    }
    s_pxLobby->InvalidateAllPlayers();





}
// match: 0x010A6580
void Asura_Lobby_System::ExecuteHostMigrationState_Starting()
{
    s_fHostMigrationTimeout -= Asura_Timers::GetFrameTime();

    bool bInvalidPlayers = false;
    for (unsigned int u = 0; u < s_pxLobby->GetNumPlayers(); u++) {

        if (!s_pxLobby->GetPlayerByIndex(u).GetID().IsValid()) {

            bInvalidPlayers = true;
            break;
        }
    }

    bool bTimeout = s_fHostMigrationTimeout <= 0.0f && !dbg_bDisableMigrationTimeouts;
    if (bTimeout || !bInvalidPlayers) {

        if (bInvalidPlayers) {


            s_pxLobby->RemoveInvalidPlayers();
        }

        if (g_pxInstance->API_ServerEndMigration()) {

            if (GetMigrateGame() && s_bMigratingGame) {


                s_pxLobby->SetGameState(ASURA_LOBBY_GAMESTATE_MIGRATING_GAME);
            }



            GenerateDataUpdates();

            ChangeHostMigrationState(ASURA_LOBBY_HOST_MIGRATIONSTATE_NONE);

        } else if (bTimeout) {


            Terminate(ASURA_NDR_TIMEOUT);
        }
    }
}
// match: 0x010A6740
void Asura_Lobby_System::ChangeClientMigrationState(ASURA_LOBBY_CLIENT_MIGRATIONSTATE eNewState)
{
    ASURA_OUTPUT_TO_DEBUGGER("%S LOBBYSYSTEM: ", Asura_Time_System::GetCurrentTimeString(true)); ASURA_OUTPUT_TO_DEBUGGER("Changing to client migration state %s\n", ClientMigratingStateToString(eNewState));

    if (eNewState == s_eClientMigrationState) return;

    switch (eNewState) {

        case ASURA_LOBBY_CLIENT_MIGRATIONSTATE_CONNECTING: { EnterClientMigrationState_Connecting(); break; }
        case ASURA_LOBBY_CLIENT_MIGRATIONSTATE_DISCONNECTING: { EnterClientMigrationState_Disconnecting(); break; }
        case ASURA_LOBBY_CLIENT_MIGRATIONSTATE_FINDHOST:
        case ASURA_LOBBY_CLIENT_MIGRATIONSTATE_NONE: { break; }

        default: {
            ASURA_ASSERT(false, "invalid lobby host migration state");
        }
    }


    s_eClientMigrationState = eNewState;
}
// match: 0x010A6970
void Asura_Lobby_System::EnterClientMigrationState_Disconnecting()
{
    if (s_pxClientSocket->GetState() == ASURA_RS_CLIENT_STATE_CONNECTED) {

        if (!dbg_bTestMigrationDisconnectFailure) {

            s_pxClientSocket->Disconnect(false, ASURA_RS_DISCONNECT_SHUTDOWN);
        }
    }
}
// match: 0x010A6A10
void Asura_Lobby_System::ExecuteClientMigrationState_Disconnecting()
{
    if (!s_pxClientSocket->GetState()) {

        ChangeClientMigrationState(ASURA_LOBBY_CLIENT_MIGRATIONSTATE_FINDHOST);
    }
}
// match: 0x010A6A90
void Asura_Lobby_System::ExecuteClientMigrationState_FindHost()
{

    if ((IsHost() && s_eHostMigrationState != ASURA_LOBBY_HOST_MIGRATIONSTATE_STOPPING) || s_eHostMigrationState == ASURA_LOBBY_HOST_MIGRATIONSTATE_STARTING) {

        AddLocalPlayerToLobby();

        ChangeClientMigrationState(ASURA_LOBBY_CLIENT_MIGRATIONSTATE_CONNECTING);

    } else {

        if (s_eHostMigrationState == ASURA_LOBBY_HOST_MIGRATIONSTATE_STOPPING) {




            return;
        }


        Asura_NetAddress xAddress;
        Asura_NetPort xPort;
        if (g_pxInstance->API_GetMigrationAddress(xAddress, xPort)) {


            s_pxLobby->InvalidateAllPlayers();




            Asura_Lobby_MigrationConnectData xConnectData;
            xConnectData.Fill(s_bMigratingGame);

            if (!dbg_bTestMigrationConnectFailure) {

                s_pxClientSocket->Connect(xAddress, xPort, &xConnectData, sizeof(xConnectData));
            }





            ChangeClientMigrationState(ASURA_LOBBY_CLIENT_MIGRATIONSTATE_CONNECTING);
        }
    }
}
// match: 0x010A6CA0
void Asura_Lobby_System::EnterClientMigrationState_Connecting()
{






}
// match: 0x010A6CD0
void Asura_Lobby_System::ExecuteClientMigrationState_Connecting()
{
    if (s_pxClientSocket->GetState() == ASURA_RS_CLIENT_STATE_CONNECTED) {

        if (g_pxInstance->API_ClientEndMigration() && s_bLocalClientReceivedFirstUpdate) {

            ASURA_ASSERT(s_pxLobby, "");
            if (s_pxLobby != NULL && s_eHostMigrationState != ASURA_LOBBY_HOST_MIGRATIONSTATE_STARTING) {


                s_pxLobby->RemoveInvalidPlayers();
            }

            ChangeClientMigrationState(ASURA_LOBBY_CLIENT_MIGRATIONSTATE_NONE);
        }
    }
    else if (s_pxClientSocket->GetState() == ASURA_RS_CLIENT_STATE_INACTIVE) {


        if (s_eLobbyState == ASURA_LOBBY_STATE_MIGRATING_DEADHOST) {

            DeadMigrationFailed();

        } else {

            int iNDR = s_eLobbyState == ASURA_LOBBY_STATE_MIGRATING_DEADHOST ? ASURA_NDR_SERVERQUIT : ASURA_NDR_TIMEOUT;
            Terminate(iNDR);
        }
    }
}
// match: 0x010A6E70
void Asura_Lobby_System::UpdateNetworkConnection()
{
    if (s_eLobbyState == ASURA_LOBBY_STATE_INVALID) {

        return;
    }

    if (Asura_NetLinkManager::HasConnectionDropped() && s_eLobbyState != ASURA_LOBBY_STATE_TERMINATING) {

        ASURA_ASSERT(false, "Netlink should have called Shutdown()");
        Terminate(ASURA_NDR_CONNECTION_DROPPED);
        return;
    }




    if (s_eLobbyState != ASURA_LOBBY_STATE_TERMINATING && s_eLobbyState != ASURA_LOBBY_STATE_MIGRATING_DEADHOST && s_eLobbyState != ASURA_LOBBY_STATE_MIGRATING_PREGAME && s_eLobbyState != ASURA_LOBBY_STATE_MIGRATING_TEST) {

        GenerateDataUpdates();
    }

    if (s_pxHostSocket != NULL && s_pxHostSocket->IsActive()) {

        s_pxHostSocket->Update();
    }

    if (s_pxClientSocket != NULL && s_pxClientSocket->IsActive()) {

        s_pxClientSocket->Update();
    }
}
// match: 0x010A7010
void Asura_Lobby_System::UpdateLobby()
{











































}
// match: 0x010A7040
void Asura_Lobby_System::ProcessStatusUpdate(const Asura_Lobby_LobbyData *pxLobbyData)
{
    ASURA_ASSERT(!IsHost(), "shouldn't happen on server");
    ASURA_ASSERT(s_pxLobby, "should have created lobby already");
    ASURA_ASSERT(pxLobbyData, "no lobby data to process");
    if (IsHost() || s_pxLobby == NULL || pxLobbyData == NULL) {

        return;
    }

    if (pxLobbyData->m_ucMaxPlayers > ASURA_LOBBY_MAX_PLAYERS) {

        ASURA_ASSERT(false, "invalid max players, ignoring bad data");
        return;
    }


    s_pxLobby->SetData(*pxLobbyData);
    s_pxLobby->ClearDataChangedFlag();
}
// match: 0x010A7260
void Asura_Lobby_System::GenerateDataUpdates()
{
    s_fUpdateMessageTimer += Asura_Timers::GetFrameTime();
    if (s_bLocalPlayerDataChanged && s_fUpdateMessageTimer >= fASURA_LOBBY_MIN_TIME_BETWEEN_FULL_UPDATES && s_bLocalClientReceivedFirstUpdate) {

        SendClientUpdateToServer();
        s_fUpdateMessageTimer = 0.0f;
        s_bLocalPlayerDataChanged = false;
    }

    if (IsHost() && s_pxLobby != NULL) {

        bool bNewPlayerDataExists = false;
        for (unsigned int uPlayer = 0; uPlayer < s_pxLobby->GetNumPlayers(); uPlayer++) {

            Asura_Lobby_Player &xPlayer = s_pxLobby->GetPlayerByIndex(uPlayer);
            if (xPlayer.HasDataChanged()) {

                Asura_Lobby_PlayerStatusMsg xPlayerStatus(xPlayer);
                for (unsigned int uReceivingPlayer = 0; uReceivingPlayer < s_pxLobby->GetNumPlayers(); uReceivingPlayer++) {


                    Asura_Lobby_Player &xReceivingPlayer = s_pxLobby->GetPlayerByIndex(uReceivingPlayer);
                    if (!xReceivingPlayer.IsNewData()) {

                        s_pxHostSocket->SendMessageA(xReceivingPlayer.GetID(), 3, sizeof(xPlayerStatus), &xPlayerStatus);
                    }
                }
                xPlayer.ClearDataChanged();
            }

            if (xPlayer.IsNewData()) {

                bNewPlayerDataExists = true;

                Asura_ReliableConnectionID xID = xPlayer.GetID();


                s_pxHostSocket->SendMessageToAllExcept(2, sizeof(Asura_Lobby_PlayerData), xPlayer.GetDataPtr(), xID);


                if (!xPlayer.IsLocalPlayer()) {

                    for (unsigned int u = 0; u < s_pxLobby->GetNumPlayers(); u++) {

                        const Asura_Lobby_Player &xOtherPlayer = s_pxLobby->GetPlayerByIndex(u);

                        if (!xOtherPlayer.IsNewData() || xOtherPlayer.GetID() == xPlayer.GetID()) {

                            s_pxHostSocket->SendMessageA(xID, 2, sizeof(Asura_Lobby_PlayerData), xOtherPlayer.GetDataPtr());
                        }
                    }



                    s_pxHostSocket->SendMessageA(xID, 0, sizeof(Asura_Lobby_LobbyData), s_pxLobby->GetDataPtr());



                    if (s_wszMOTD != NULL) {

                        Asura_Chat_Text_Data xMOTD;
                        xMOTD.Set(s_wszMOTD, s_ucMOTDChannel);
                        s_pxHostSocket->SendMessageA(xID, 8, static_cast<unsigned short>(xMOTD.GetSize()), &xMOTD);
                    }

                }
            }

        }



        if (bNewPlayerDataExists) {

            for (unsigned int u = 0; u < s_pxLobby->GetNumPlayers(); u++) {

                Asura_Lobby_Player &xPlayer = s_pxLobby->GetPlayerByIndex(u);
                if (xPlayer.IsNewData()) { xPlayer.ClearNewData(); }
            }
        }

        if (s_pxLobby->HasDataChanged()) {

            s_pxHostSocket->SendMessageToAll(0, sizeof(Asura_Lobby_LobbyData), s_pxLobby->GetDataPtr());
            s_pxLobby->ClearDataChangedFlag();
        }


        if (GetState() == ASURA_LOBBY_STATE_PRE_GAME) {

            s_fTimeSyncTimer -= Asura_Timers::GetFrameTime();
            if (s_fTimeSyncTimer <= 0.0f) {

                s_fTimeSyncTimer = 5.0f;
                const float fTime = Asura_Timers::GetServerAbsoluteTime();
                s_pxHostSocket->SendMessageToAll(6, sizeof(fTime), &fTime);
            }
        }
    }
}
// match: 0x010A7C70
void Asura_Lobby_System::SendClientUpdateToServer()
{

    ASURA_ASSERT(s_pxLobby, "no lobby, cannot sent status update to server");
    if (s_pxLobby == NULL) {

        return;
    }

    char cLocalHostScore = s_pxLobby->GetHostScoreCalc().GetScore();



    Asura_Lobby_ClientStatusMsg xStatus(s_bLocalPlayerReady, s_bLocalPlayerInGame, s_ucLocalPlayerRequestedTeam, s_bRegistered, s_aucProjectClientData, cLocalHostScore, Asura_Chat_System::GetLocalPlayersChatData());

    if (s_pxClientSocket != NULL && s_pxClientSocket->IsConnected()) {

        s_pxClientSocket->SendMessageA(1, sizeof(xStatus), &xStatus);
        s_ucLocalPlayerRequestedTeam = 4;
    }
}

// match: 0x010A7F40
void Asura_Lobby_System::ProcessClientStatus(Asura_ReliableConnectionID xID, const Asura_Lobby_ClientStatusMsg *pxData)
{
    ASURA_ASSERT(IsHost(), "only valid on host");
    ASURA_ASSERT(s_pxLobby, "lobby not allocated");

    if (IsHost() && s_pxLobby != NULL) {

        Asura_Lobby_Player *pxPlayer = s_pxLobby->FindPlayer(xID);
        ASURA_ASSERT(pxPlayer, "Could not find player to update lobby data");
        if (pxPlayer == NULL || pxData == NULL) { return; }


        pxPlayer->UpdateData(pxData);
    }
}
// match: 0x010A80F0
void Asura_Lobby_System::AddLocalPlayerToLobby()
{
    ASURA_ASSERT(s_pxLobby, "lobby not allocated");
    ASURA_ASSERT(IsHost(), "should only be called on host");
    ASURA_ASSERT(s_pxClientSocket, "should have client socket by now");

    if (IsHost() && s_pxLobby != NULL && s_pxClientSocket != NULL) {

        Asura_NetAddress xLoopback = Asura_NetworkUtilities::GetLoopbackAddress();
        Asura_NetPort xPort(GetBoundTCPPort());

        if (IsMigrating()) {

            Asura_Lobby_MigrationConnectData xConnectData;
            xConnectData.Fill(s_bLocalPlayerInGame);
            s_pxClientSocket->Connect(xLoopback, xPort, &xConnectData, sizeof(xConnectData));

        } else {

            Asura_Lobby_ConnectData xConnectData;
            xConnectData.Fill();
            s_pxClientSocket->Connect(xLoopback, xPort, &xConnectData, sizeof(xConnectData));
        }
    }
}

// match: 0x010A8420
unsigned char Asura_Lobby_System::AllocateTeam(const Asura_NetPlayerID *pxPartyHostID, unsigned int uSlotsRequired, bool bHasReservation, bool &bJoinedParty)
{
    ASURA_ASSERT(IsHost() && s_pxLobby, "must be host with active lobby to assign team");
    if (!IsHost() || s_pxLobby == NULL) {

        return 4;
    }


    const unsigned int uNumTeams = s_pxLobby->GetNumTeams();
    if (uNumTeams < 2) {

        if (s_bUseRankedLobbies && (uSlotsRequired > 1 || bHasReservation)) {

            ASURA_ASSERT(false, "Project should not allow you to join free-for-all ranked matches with a party");
            return 4;
        }
        return 0;
    }
    const unsigned int uMaxTeamSize = s_pxLobby->GetTeamMaxSize();





































    unsigned int auTeamSize[4]; unsigned char aucSmallestTeam[4];
    unsigned int uNumSmallestTeams = 0;
    unsigned int uSmallestTeamSize = uMaxTeamSize;

    Asura_Mem::Set(auTeamSize, 0, sizeof(auTeamSize));

    for (unsigned char ucTeam = 0; ucTeam < uNumTeams; ucTeam++) {

        unsigned int uTeamSize = s_pxLobby->GetNumPlayersForTeam(ucTeam);











        auTeamSize[ucTeam] = uTeamSize;
        ASURA_ASSERT(uTeamSize <= uMaxTeamSize, "team size larger than computed max size");

        if (uTeamSize < uSmallestTeamSize) {

            uSmallestTeamSize = uTeamSize;
            aucSmallestTeam[0] = ucTeam;
            uNumSmallestTeams = 1;

        } else if (uTeamSize == uSmallestTeamSize) {

            aucSmallestTeam[uNumSmallestTeams++] = ucTeam;
        }
    }

    ASURA_ASSERT(uNumSmallestTeams > 0, "no room on any team");
    if (uNumSmallestTeams == 0) {

        return 4;
    }


    const unsigned char ucSmallestTeam = aucSmallestTeam[Asura_Random::GetIntU(0, uNumSmallestTeams - 1)];















































    return ucSmallestTeam;
}
// match: 0x010A8800
void Asura_Lobby_System::RefreshPartySizes()
{
    unsigned char ucLargestPartySize = 1;























    s_ucLargestPartySize = ucLargestPartySize;
}
// match: 0x010A8840
bool Asura_Lobby_System::GetPlayerName(unsigned int uPlayerIndex, bool bInterrogate, bool bHelp)
{
    if (bHelp || bInterrogate) {

        return false;

    } else {

        if (s_pxLobby != NULL && uPlayerIndex < s_pxLobby->GetNumPlayers()) {

            Asura_CommandConsole::Printf(L"%s", s_pxLobby->GetPlayerNameByIndex(uPlayerIndex));
            return true; }
    }

    return false;
}
// match: 0x010A88F0
bool Asura_Lobby_System::GetPlayerReadyStatus(unsigned int uPlayerIndex, bool bInterrogate, bool bHelp)
{
    if (bHelp || bInterrogate) {

        return false;

    } else {

        if (s_pxLobby != NULL && uPlayerIndex < s_pxLobby->GetNumPlayers()) {

            const Asura_Lobby_Player &xPlayer = s_pxLobby->GetPlayerByIndex(uPlayerIndex);
            Asura_CommandConsole::Printf(xPlayer.GetReadyStatus() ? "1" : "0");
            return true; }
    }

    return false;
}
// match: 0x010A89D0
bool Asura_Lobby_System::GetPlayerInGameStatus(unsigned int uPlayerIndex, bool bInterrogate, bool bHelp)
{
    if (bHelp || bInterrogate) {

        return false;

    } else {

        if (s_pxLobby != NULL && uPlayerIndex < s_pxLobby->GetNumPlayers()) {

            Asura_CommandConsole::Printf(s_pxLobby->GetPlayerByIndex(uPlayerIndex).GetInGameStatus() ? "1" : "0");
            return true; }
    }

    return false;
}
// match: 0x010A8AB0
bool Asura_Lobby_System::GetPlayerNotReadyStatus(unsigned int uPlayerIndex, bool bInterrogate, bool bHelp)
{
    if (bHelp || bInterrogate) {

        return false;

    } else {

        if (s_pxLobby != NULL && uPlayerIndex < s_pxLobby->GetNumPlayers()) {

            Asura_CommandConsole::Printf(s_pxLobby->GetPlayerByIndex(uPlayerIndex).GetReadyStatus() ? "0" : "1");
            return true; }
    }

    return false;
}
// match: 0x010A8B90
bool Asura_Lobby_System::GetPlayerIsFriend(unsigned int uPlayerIndex, bool bInterrogate, bool bHelp)
{
    if (bHelp || bInterrogate) {

        return false;

    } else {

        if (s_pxLobby != NULL && uPlayerIndex < s_pxLobby->GetNumPlayers()) {

            const bool bIsFriend = Asura_FriendsList::IsPlayerAFriend(s_pxLobby->GetPlayerByIndex(uPlayerIndex));
            Asura_CommandConsole::Printf(bIsFriend ? "1" : "0");
            return true; }
    }

    return false;
}
// match: 0x010A8CE0
bool Asura_Lobby_System::GetPlayerIsBlocked(unsigned int uPlayerIndex, bool bInterrogate, bool bHelp)
{
    if (bHelp || bInterrogate) {

        return false;

    } else {

        if (s_pxLobby != NULL && uPlayerIndex < s_pxLobby->GetNumPlayers()) {

            const bool bIsBlocked = Asura_FriendsList::IsPlayerBlocked(s_pxLobby->GetPlayerByIndex(uPlayerIndex));
            Asura_CommandConsole::Printf(bIsBlocked ? "1" : "0");
            return true; }
    }

    return false;
}
// match: 0x010A8DC0
bool Asura_Lobby_System::GetPlayerIsMuted(unsigned int uPlayerIndex, bool bInterrogate, bool bHelp)
{
    if (bHelp || bInterrogate) {

        return false;

    } else {

        if (s_pxLobby != NULL && uPlayerIndex < s_pxLobby->GetNumPlayers()) {

            const Asura_Lobby_Player &xPlayer = s_pxLobby->GetPlayerByIndex(uPlayerIndex);
            const bool bIsMuted = xPlayer.IsMuted();
            Asura_CommandConsole::Printf(bIsMuted ? "1" : "0");
            return true; }
    }

    return false;
}
// match: 0x010A8EA0
bool Asura_Lobby_System::ConsoleCmd_TogglePlayerMuted(unsigned int uPlayerIndex, bool bInterrogate, bool bHelp)
{
    if (bHelp || bInterrogate) {

        return false;

    } else {

        if (s_pxLobby != NULL && uPlayerIndex < s_pxLobby->GetNumPlayers()) {

            Asura_Lobby_Player &xPlayer = s_pxLobby->GetPlayerByIndex(uPlayerIndex);
            const bool bIsMuted = xPlayer.IsMuted();
            xPlayer.SetMuteStatus(!bIsMuted);
            return true; }
    }

    return false;
}
// match: 0x010A8FC0
bool Asura_Lobby_System::GetPlayerIsTalking(unsigned int uPlayerIndex, bool bInterrogate, bool bHelp)
{
    if (bHelp || bInterrogate) { return false; }

    if (s_pxLobby != NULL && uPlayerIndex < s_pxLobby->GetNumPlayers()) {

        Asura_CommandConsole::Printf(Asura_Chat_System::IsPlayerTalking(s_pxLobby->GetPlayerByIndex(uPlayerIndex).GetPlayerID()) ? "1" : "0");
        return true; }

    return false;
}
// match: 0x010A90A0
bool Asura_Lobby_System::GetPlayerIsHost(unsigned int uPlayerIndex, bool bInterrogate, bool bHelp)
{
    if (bHelp || bInterrogate) { return false; }

    if (s_pxLobby != NULL && uPlayerIndex < s_pxLobby->GetNumPlayers()) {

        bool bPlayerIsHost = s_pxLobby->GetPlayerByIndex(uPlayerIndex).GetID() == s_pxLobby->GetHostID();
        Asura_CommandConsole::Printf(bPlayerIsHost ? "1" : "0");
        return true; }

    return false;
}
// match: 0x010A91A0
bool Asura_Lobby_System::GetPlayerMicrophoneAttached(unsigned int uPlayerIndex, bool bInterrogate, bool bHelp)
{
    if (bHelp || bInterrogate) {

        return false;

    } else {

        if (s_pxLobby != NULL && uPlayerIndex < s_pxLobby->GetNumPlayers()) {

            Asura_CommandConsole::Printf(s_pxLobby->GetPlayerByIndex(uPlayerIndex).GetChatData().IsMicrophoneAttached() ? "1" : "0");
            return true; }
    }

    return false;
}
// match: 0x010A9280
bool Asura_Lobby_System::DoPlayerListAction(unsigned int uPlayerIndex, bool bInterrogate, bool bHelp)
{
    if (bHelp || bInterrogate)
    {
        return false;
    }
    else if (s_pxLobby != NULL && uPlayerIndex < s_pxLobby->GetNumPlayers())
    {
        g_pxInstance->API_DoPlayerListAction(uPlayerIndex);
    }
    return true;
}
// match: 0x010B6010
template <class TEAM> bool Asura_Lobby_System::GetPlayerNameByTeam(unsigned int uPlayerIndex, bool bInterrogate, bool bHelp)
{
    if (bHelp || bInterrogate) { return false; }
    unsigned char ucTeam = TEAM::INDEX;
    if (s_pxLobby != NULL && ucTeam < s_pxLobby->GetNumTeams() && uPlayerIndex < s_pxLobby->GetNumPlayersForTeam(ucTeam)) {

        Asura_CommandConsole::Printf(L"%s", s_pxLobby->GetTeamPlayerByIndex(ucTeam, uPlayerIndex).GetName());
        return true; }

    return false;
}
// match: 0x010B60F0
template <class TEAM> bool Asura_Lobby_System::GetPlayerReadyStatusByTeam(unsigned int uPlayerIndex, bool bInterrogate, bool bHelp)
{
    if (bHelp || bInterrogate) { return false; }
    unsigned char ucTeam = TEAM::INDEX;
    if (s_pxLobby != NULL && ucTeam < s_pxLobby->GetNumTeams() && uPlayerIndex < s_pxLobby->GetNumPlayersForTeam(ucTeam)) {

        const Asura_Lobby_Player &xPlayer = s_pxLobby->GetTeamPlayerByIndex(ucTeam, uPlayerIndex);
        Asura_CommandConsole::Printf(xPlayer.GetReadyStatus() ? "1" : "0");
        return true; }

    return false;
}
// match: 0x010B6200
template <class TEAM> bool Asura_Lobby_System::GetPlayerInGameStatusByTeam(unsigned int uPlayerIndex, bool bInterrogate, bool bHelp)
{
    if (bHelp || bInterrogate) { return false; }
    unsigned char ucTeam = TEAM::INDEX;
    if (s_pxLobby != NULL && ucTeam < s_pxLobby->GetNumTeams() && uPlayerIndex < s_pxLobby->GetNumPlayersForTeam(ucTeam)) {


        Asura_CommandConsole::Printf(s_pxLobby->GetTeamPlayerByIndex(ucTeam, uPlayerIndex).GetInGameStatus() ? "1" : "0");
        return true; }

    return false;
}
// match: 0x010B6310
template <class TEAM> bool Asura_Lobby_System::GetPlayerNotReadyStatusByTeam(unsigned int uPlayerIndex, bool bInterrogate, bool bHelp)
{
    if (bHelp || bInterrogate) { return false; }
    unsigned char ucTeam = TEAM::INDEX;
    if (s_pxLobby != NULL && ucTeam < s_pxLobby->GetNumTeams() && uPlayerIndex < s_pxLobby->GetNumPlayersForTeam(ucTeam)) {

        Asura_CommandConsole::Printf(s_pxLobby->GetTeamPlayerByIndex(ucTeam, uPlayerIndex).GetReadyStatus() ? "0" : "1");
        return true; }

    return false;
}
// match: 0x010B6420
template <class TEAM> bool Asura_Lobby_System::GetPlayerIsFriendByTeam(unsigned int uPlayerIndex, bool bInterrogate, bool bHelp)
{
    if (bHelp || bInterrogate) { return false; }
    unsigned char ucTeam = TEAM::INDEX;
    if (s_pxLobby != NULL && ucTeam < s_pxLobby->GetNumTeams() && uPlayerIndex < s_pxLobby->GetNumPlayersForTeam(ucTeam)) {

        const bool bIsFriend = Asura_FriendsList::IsPlayerAFriend(s_pxLobby->GetTeamPlayerByIndex(ucTeam, uPlayerIndex));
        Asura_CommandConsole::Printf(bIsFriend ? "1" : "0");
        return true; }

    return false;
}
// match: 0x010B6530
template <class TEAM> bool Asura_Lobby_System::GetPlayerIsTalkingByTeam(unsigned int uPlayerIndex, bool bInterrogate, bool bHelp)
{
    if (bHelp || bInterrogate) { return false; }
    unsigned char ucTeam = TEAM::INDEX;
    if (s_pxLobby != NULL && ucTeam < s_pxLobby->GetNumTeams() && uPlayerIndex < s_pxLobby->GetNumPlayersForTeam(ucTeam)) {

        const bool bIsTalking = Asura_Chat_System::IsPlayerTalking(s_pxLobby->GetTeamPlayerByIndex(ucTeam, uPlayerIndex).GetPlayerID());
        Asura_CommandConsole::Printf(bIsTalking ? "1" : "0");
        return true; }

    return false;
}
// match: 0x010B6650
template <class TEAM> bool Asura_Lobby_System::GetPlayerIsMutedByTeam(unsigned int uPlayerIndex, bool bInterrogate, bool bHelp)
{
    if (bHelp || bInterrogate) { return false; }
    unsigned char ucTeam = TEAM::INDEX;
    if (s_pxLobby != NULL && ucTeam < s_pxLobby->GetNumTeams() && uPlayerIndex < s_pxLobby->GetNumPlayersForTeam(ucTeam)) {

        const bool bIsMuted = Asura_Chat_System::IsPlayerMuted(s_pxLobby->GetTeamPlayerByIndex(ucTeam, uPlayerIndex).GetPlayerID());
        Asura_CommandConsole::Printf(bIsMuted ? "1" : "0");
        return true; }

    return false;
}
// match: 0x010B6770
template <class TEAM> bool Asura_Lobby_System::GetPlayerHasMicByTeam(unsigned int uPlayerIndex, bool bInterrogate, bool bHelp)
{
    if (bHelp || bInterrogate) { return false; }
    unsigned char ucTeam = TEAM::INDEX;
    if (s_pxLobby != NULL && ucTeam < s_pxLobby->GetNumTeams() && uPlayerIndex < s_pxLobby->GetNumPlayersForTeam(ucTeam)) {

        const bool bHasMic = s_pxLobby->GetTeamPlayerByIndex(ucTeam, uPlayerIndex).GetChatData().IsMicrophoneAttached();
        Asura_CommandConsole::Printf(bHasMic ? "1" : "0");
        return true; }

    return false;
}
// match: 0x010B6890
template <class TEAM> bool Asura_Lobby_System::DoPlayerListActionByTeam(unsigned int uIndexInTeam, bool bInterrogate, bool bHelp)
{
    if (bHelp || bInterrogate) { return false; }
    unsigned char ucTeam = TEAM::INDEX;
    if (s_pxLobby != NULL && ucTeam < s_pxLobby->GetNumTeams() && uIndexInTeam < s_pxLobby->GetNumPlayersForTeam(ucTeam)) {

        unsigned int uPlayerIndex = s_pxLobby->GetTeamPlayerIndex(ucTeam, uIndexInTeam);
        g_pxInstance->API_DoPlayerListAction(uPlayerIndex);
        return true; }

    return false;
}
// match: 0x010B6980
template <class TEAM> bool Asura_Lobby_System::GetTeamName(unsigned int uListboxEntry, bool bInterrogate, bool bHelp)
{
    if (bHelp || bInterrogate) { return false; }
    if (s_pxLobby != NULL && uListboxEntry == 0) {

        Asura_CommandConsole::Printf(L"%s", s_pxLobby->GetTeamName(TEAM::INDEX));
        return true; }

    return false;
}
// match: 0x010A9330
bool Asura_Lobby_System::ConsoleCmd_ToggleReadyStatus(bool bHelp)
{
    if (!bHelp) {

        ASURA_ASSERT(s_eLobbyState == ASURA_LOBBY_STATE_PRE_GAME, "unexpected lobby state");
        if (s_eLobbyState == ASURA_LOBBY_STATE_PRE_GAME) {

            s_bLocalPlayerReady = s_bLocalPlayerReady == 0;

            SetLocalPlayerDataChanged();
        }
    }
    return true;
}
// match: 0x010A9410
bool Asura_Lobby_System::ConsoleCmd_OpenFriendsList(bool bHelp)
{
    if (!bHelp) {

        Asura_FriendsList::ShowFriendsGUI();
    }
    return true;
}
// match: 0x010A9470
bool Asura_Lobby_System::ConsoleCmd_UseRankedMatch(bool bUseRankedMatch, bool bInterrogate, bool bHelp)
{
    // RULE-EXCEPTION: R17: the help branch is empty in the target (a jump over it, no code)
    if (bHelp) { }

    else if (bInterrogate) {

        Asura_CommandConsole::Printf("%d", s_bUseRankedLobbies);

    } else {

        SetUseRankedLobbies(bUseRankedMatch);
    }
    return true;
}
// match: 0x010A9500
bool Asura_Lobby_System::ConsoleCmd_AllowJoinInProgress(bool bAllowJoinInProgress, bool bInterrogate, bool bHelp)
{
    // RULE-EXCEPTION: R17: the help branch is empty in the target (a jump over it, no code)
    if (bHelp) { }

    else if (bInterrogate) {

        Asura_CommandConsole::Printf("%d", GetAllowJoinInProgress());

    } else {

        SetAllowJoinInProgress(bAllowJoinInProgress);
    }
    return true;
}
// match: 0x010A9590
bool Asura_Lobby_System::IsReadyToJoinGame()
{
    switch (s_eLobbyState) {

        case ASURA_LOBBY_STATE_INITIALISING_GAME_CONNECTION: {
            return s_bPlatformInitialisingGameConnectionDone;
        }
        case ASURA_LOBBY_STATE_STARTING_GAME:
        case ASURA_LOBBY_STATE_PLAYING_GAME: {
            return true;
        }
        default: {
            break;
        }
    }
    return false;
}
// match: 0x010A9600
bool Asura_Lobby_System::IsReadyToLoadGame()
{
    switch (s_eLobbyState) {

        case ASURA_LOBBY_STATE_STARTING_GAME:
        case ASURA_LOBBY_STATE_PLAYING_GAME: {
            return true;
        }
        default: {
            break;
        }
    }
    return false;
}
// match: 0x010A9660
bool Asura_Lobby_System::CanStartGame()
{
    const unsigned int uNumTeams = GetNumTeams();





    if (uNumTeams == 0 || s_pxLobby == NULL || s_eLobbyState != ASURA_LOBBY_STATE_PRE_GAME) {

        return false;
    }

    if (!IsHost()) {



        return IsJoiningGameInProgress();
    }

    bool bNoEmptyTeams = true;


    for (unsigned char ucTeam = 0; ucTeam < uNumTeams; ucTeam++) {

        if (s_pxLobby->GetNumPlayersForTeam(ucTeam) == 0) {

            bNoEmptyTeams = false;
            break;
        }
    }



    if (IsHostingDedicatedServer()) {

        return true;
    }


    return bNoEmptyTeams;
}
// match: 0x010A9740
void Asura_Lobby_System::StartGame()
{

    ASURA_ASSERT((IsHost() || s_bJoiningGameInProgress) && s_eLobbyState == ASURA_LOBBY_STATE_PRE_GAME, "only valid on host or client joining game in progress from pre-game state");

    if (CanStartGame()) {

        ChangeState(ASURA_LOBBY_STATE_WAITING_FOR_PLAYERS);

    } else {


        ASURA_ASSERT(false, "starting team game with an empty team. This should be prevented by project code. Non-debug builds will fail to start.");




        ChangeState(ASURA_LOBBY_STATE_WAITING_FOR_PLAYERS);
    }

}
// match: 0x010A9890
void Asura_Lobby_System::EndGame()
{
    ASURA_OUTPUT_TO_DEBUGGER("%S LOBBYSYSTEM: ", Asura_Time_System::GetCurrentTimeString(true)); ASURA_OUTPUT_TO_DEBUGGER("EndGame Called\n");

    if (s_pxLobby != NULL) {

        ASURA_OUTPUT_TO_DEBUGGER("%S LOBBYSYSTEM: ", Asura_Time_System::GetCurrentTimeString(true)); ASURA_OUTPUT_TO_DEBUGGER("EndGame Called\n");

        if (s_eLobbyState == ASURA_LOBBY_STATE_MIGRATING_DEADHOST) {

            ASURA_OUTPUT_TO_DEBUGGER("%S LOBBYSYSTEM: ", Asura_Time_System::GetCurrentTimeString(true)); ASURA_OUTPUT_TO_DEBUGGER("Already migrating so ignoring EndGame call (OK).\n");


            ASURA_OUTPUT_TO_DEBUGGER("%S LOBBYSYSTEM: ", Asura_Time_System::GetCurrentTimeString(true)); ASURA_OUTPUT_TO_DEBUGGER("Already Migrating - Ignoring EndGame call (EndGame state should occur after migration)\n");
            return;
        }

        ASURA_ASSERTF(s_eLobbyState == ASURA_LOBBY_STATE_PLAYING_GAME, "unexpected state %d", s_eLobbyState);
        if (s_eLobbyState == ASURA_LOBBY_STATE_PLAYING_GAME) {

            ChangeState(ASURA_LOBBY_STATE_ENDING_GAME);
        }

    } else {

        ASURA_ASSERT(s_eLobbyState == ASURA_LOBBY_STATE_INVALID, "unexpected state");
    }
}
// match: 0x010A9AB0
void Asura_Lobby_System::LeavePostGameState(bool bStartNextGameImmediately)
{
    s_bFinishedPostGameState = true;
    s_bStartNextGameImmediately = bStartNextGameImmediately && IsHost();
}
// match: 0x010A9B40
void Asura_Lobby_System::RemovePlayer(unsigned int uPlayerIndex, int iNetworkDisconnectionReason)
{
    if (!IsHost() || s_pxLobby == NULL) {

        ASURA_ASSERT(false, "only valid on host");
        return;
    }

    const Asura_Lobby_Player *pxPlayer = GetPlayerByIndex(uPlayerIndex);
    ASURA_ASSERT(pxPlayer, "failed to find player to remove");
    if (pxPlayer != NULL) {

        Asura_ReliableConnectionID xID = pxPlayer->GetID();
        if (s_pxLobby->RemovePlayer(xID, ConvertDisconnectReason(iNetworkDisconnectionReason))) {


            s_pxHostSocket->SendMessageToAllExcept(4, sizeof(xID), &xID, xID);


            s_pxHostSocket->Disconnect(xID, ConvertDisconnectReason(iNetworkDisconnectionReason)); }
    }

}
// match: 0x010A9D60
void Asura_Lobby_System::RemoveLocalPlayer()
{
    if (s_pxLobby == NULL || IsHost()) {

        ASURA_ASSERT(false, "only valid on clients when there is a lobby");
        return;
    }

    Asura_Lobby_Player *pxPlayer = s_pxLobby->FindLocalPlayer();
    if (pxPlayer != NULL) {

        s_pxLobby->RemovePlayer(pxPlayer->GetID(), 1);
    }
}


// match: 0x010A9E50
bool Asura_Lobby_System::ChangeMaxPlayers(unsigned int uMaxPlayers)
{

    if (!IsHost() || s_pxLobby == NULL) {

        ASURA_ASSERT(false, "only valid on host");
        return false;
    }

    bool bAllowed = s_pxLobby->ChangeMaxPlayers(uMaxPlayers);

    ASURA_ASSERTF(bAllowed, "not allowed to change max players from %d to %d", s_pxLobby->GetMaxPlayers(), uMaxPlayers);
    return bAllowed;
}
// match: 0x010A9FC0
const char *Asura_Lobby_System::GetMessageDebugText(unsigned int uMsgID)
{
    static char acBuffer[32]; // guess: 0x01BCF09C
    Asura_PrintfToBfr(acBuffer, "[misc (%d)]", 32, true, uMsgID);
    const char *pszDesc = NULL;






    switch (uMsgID) {

        case ASURA_MSG_LOBBY_UPDATE: { pszDesc = "ASURA_MSG_LOBBY_UPDATE"; break; }
        case ASURA_MSG_LOBBY_CLIENTSTATUS: { pszDesc = "ASURA_MSG_LOBBY_CLIENTSTATUS"; break; }
        case ASURA_MSG_LOBBY_PLAYER_DATA: { pszDesc = "ASURA_MSG_LOBBY_PLAYER_DATA"; break; }
        case ASURA_MSG_LOBBY_PLAYER_STATUS: { pszDesc = "ASURA_MSG_LOBBY_PLAYER_STATUS"; break; }
        case ASURA_MSG_LOBBY_REMOVE_PLAYER: { pszDesc = "ASURA_MSG_LOBBY_REMOVE_PLAYER"; break; }
        case ASURA_MSG_LOBBY_TEAMS_CHANGED: { pszDesc = "ASURA_MSG_LOBBY_TEAMS_CHANGED"; break; }
        case ASURA_MSG_LOBBY_TIMER_UPDATE: { pszDesc = "ASURA_MSG_LOBBY_TIMER_UPDATE"; break; }
        case ASURA_MSG_LOBBY_PASSWORD: { pszDesc = "ASURA_MSG_LOBBY_PASSWORD"; break; }







        case ASURA_MSG_LOBBY_CHAT_TEXT: { pszDesc = "ASURA_MSG_LOBBY_CHAT_TEXT"; break; }


        default: {

            const char *pszOtherDesc = Project_GetMessageDebugText(uMsgID);
            if (pszOtherDesc != NULL) {

                pszDesc = pszOtherDesc;
                break;
            }

            pszOtherDesc = g_pxInstance->API_GetMessageDebugText(uMsgID);
            if (pszOtherDesc != NULL) {

                pszDesc = pszOtherDesc;
            }
        }
    }



















    return pszDesc;
}
// match: 0x010AA160
const char *Asura_Lobby_System::GetStateDebugText(ASURA_LOBBY_STATE *peState)
{

    return LobbyStateToString(peState != NULL ? *peState : s_eLobbyState);



}
// match: 0x010AA1E0
bool Asura_Lobby_System::IsStableState(const ASURA_LOBBY_STATE *peState)
{
    ASURA_LOBBY_STATE eState = peState != NULL ? *peState : s_eLobbyState;
    switch (eState) {

        case ASURA_LOBBY_STATE_INVALID:
        case ASURA_LOBBY_STATE_PRE_GAME:
        case ASURA_LOBBY_STATE_PLAYING_GAME: {

            return true;
        }
        default: {
            break;
        }
    }

    return false;
}
// match: 0x010AA280
void Asura_Lobby_System::CompletedGame(bool bCompleted)
{
    if (!IsInitialised()) {

        return;
    }

    if (bCompleted) {


        s_pxGameCompletionHistory->IncrementNumGamesCompleted();


        ASURA_ASSERT(s_pxGameCompletionHistory->GetNumGamesCompleted() <= s_pxGameCompletionHistory->GetNumGamesStarted(), "Invalid number of games completed/started");
        ASURA_ASSERT(s_pxGameCompletionHistory->GetNumGamesHosted() <= s_pxGameCompletionHistory->GetNumGamesStarted(), "Invalid number of games hosted/started");
    }

    s_eGameCompletionStatus = bCompleted ? ASURA_LOBBY_GAME_COMPLETED : ASURA_LOBBY_GAME_NOT_COMPLETED;
}
// match: 0x010AA480
bool Asura_Lobby_System::IsAutomatching()
{
    if (s_pxLobby != NULL) {

        return s_pxLobby->IsAutomatching();
    }
    return false;
}
// match: 0x010AA4E0
void Asura_Lobby_System::SetAutomatching(bool bAutomatching)
{
    ASURA_ASSERT(s_pxLobby, "must have a lobby object");
    if (s_pxLobby != NULL) {

        s_pxLobby->SetAutomatching(bAutomatching);
    }
}
// match: 0x010AA5A0
void Asura_Lobby_System::SetNumPlayersBeingWaitedFor(unsigned int uNumPlayers)
{
    ASURA_ASSERT(IsHost(), "only valid on host");
    if (s_pxLobby != NULL) {

        s_pxLobby->SetAutomatchNumPlayersAwaited(uNumPlayers);
    }
}
// match: 0x010AA660
unsigned int Asura_Lobby_System::GetNumPlayersBeingWaitedFor()
{
    if (s_pxLobby != NULL) {

        return s_pxLobby->GetAutomatchPlayersAwaited();
    }
    return 0;
}
// match: 0x010AA6C0
const Asura_Lobby_ListEntry &Asura_Lobby_System::GetSearchResultByIndex(unsigned int uIndex, bool bIndexIsSorted)
{
    if (bIndexIsSorted) {

        if (!GetUnsortedSearchResultIndex(uIndex)) {

            uIndex = 0;
        }
    }

    ASURA_ASSERT(uIndex < s_uNumSearchResults, "invalid index");
    if (uIndex >= s_uNumSearchResults) {

        uIndex = 0;
    }
    return s_pxSearchResults[uIndex];
}
// match: 0x010AA7C0
unsigned int Asura_Lobby_System::GetPlayerGuid(const Asura_Lobby_GameConnectData &xConnectData)
{
    unsigned int uGuid = 999;

    ASURA_ASSERT(IsHost() && s_pxLobby, "Shouldn't be getting player guids");
    if (IsHost() && s_pxLobby != NULL) {

        Asura_Lobby_Player *pxPlayer = s_pxLobby->FindPlayer(xConnectData.m_xPlayerID);
        ASURA_ASSERT(pxPlayer, "Couldn't find player from GameConnectData");
        if (pxPlayer != NULL) {

            uGuid = pxPlayer->GetClientGuid();
        }
    }

    return uGuid;
}
// match: 0x010AA920
void Asura_Lobby_System::SetPlayerGuid(const Asura_Lobby_GameConnectData &xConnectData, unsigned int uGuid)
{
    ASURA_ASSERT(IsHost() && s_pxLobby, "Shouldn't be setting player guids");
    if (IsHost() && s_pxLobby != NULL) {

        Asura_Lobby_Player *pxPlayer = s_pxLobby->FindPlayer(xConnectData.m_xPlayerID);
        ASURA_ASSERT(pxPlayer, "Couldn't find player from GameConnectData");
        if (pxPlayer != NULL) {

            pxPlayer->SetClientGuid(uGuid);
            pxPlayer->SetHasClientGuid(true);
            pxPlayer->SetTimer(0.0f);
        }
    }
}
// match: 0x010AABB0
bool Asura_Lobby_System::PlayerIsInLobby(const Asura_Lobby_GameConnectData &xConnectData)
{
    return s_pxLobby != NULL && s_pxLobby->FindPlayer(xConnectData.m_xPlayerID) != NULL;
}
// match: 0x010AAC40
unsigned int Asura_Lobby_System::FindHighestPlayerGuid()
{
    unsigned int uHighestGuid = 999;

    for (unsigned int uPlayer = 0; uPlayer < GetNumPlayers(); uPlayer++) {

        const Asura_Lobby_Player *pxPlayer = GetPlayerByIndex(uPlayer);
        ASURA_ASSERT(pxPlayer, "");
        if (pxPlayer != NULL) {

            uHighestGuid = Asura_Maths::Max<unsigned int>(uHighestGuid, pxPlayer->GetClientGuid());
        }
    }

    return uHighestGuid;
}
// match: 0x010AADA0
unsigned int Asura_Lobby_System::FindLocalPlayerGuid()
{
    unsigned int uLocalPlayerGuid = 999;

    const Asura_Lobby_Player *pxLocalPlayer = FindLocalPlayer();
    if (pxLocalPlayer != NULL) {

        uLocalPlayerGuid = pxLocalPlayer->GetClientGuid();
    }

    return uLocalPlayerGuid;
}
// match: 0x010AAE10
const Asura_Lobby_Player *Asura_Lobby_System::FindLocalPlayer()
{
    const Asura_Lobby_Player *pxLocalPlayer = NULL;

    if (s_pxLobby != NULL) {

        for (unsigned int uPlayer = 0; uPlayer < s_pxLobby->GetNumPlayers(); uPlayer++) {

            const Asura_Lobby_Player &xPlayer = s_pxLobby->GetPlayerByIndex(uPlayer);
            if (xPlayer.IsLocalPlayer()) {

                pxLocalPlayer = &xPlayer;
                break;
            }
        }
    }

    return pxLocalPlayer;
}
// match: 0x010AAED0
int Asura_Lobby_System::GetPlayerSkillForMatchmaking()
{



    return GetLocalPlayerSkill();

}
// match: 0x010AAF60
void Asura_Lobby_System::SetLocalPlayerGuid(unsigned int uGuid)
{
    ASURA_ASSERT(IsHost() && s_pxLobby, "Should be host with a lobby");
    if (s_pxLobby != NULL) {

        Asura_Lobby_Player *pxPlayer = s_pxLobby->FindLocalPlayer();
        ASURA_ASSERT(pxPlayer, "Could not find local player to set guid");
        if (pxPlayer != NULL) {

            pxPlayer->SetClientGuid(uGuid);
            pxPlayer->SetHasClientGuid(true);
        }
    }
}
// match: 0x010AB0B0
void Asura_Lobby_System::RebalanceTeams()
{
    const unsigned int uNumTeams = GetNumTeams();
    if (uNumTeams < 2) {


        return;
    }
    ASURA_ASSERT(s_pxLobby, "no lobby - should be caught by GetNumTeams()");

    if (GetState() == ASURA_LOBBY_STATE_PRE_GAME) {

        if (!IsForcingTeamBalancingPreGame()) {

            return;
        }
    } else {
        if (!IsForcingTeamBalancingInGame()) {

            return;
        }
    }







    bool bOK = true;

    do {


        unsigned char ucTeamToMoveFrom = 4;
        unsigned char ucTeamToMoveTo = 4;
        for (unsigned char ucTeam = 0; ucTeam < uNumTeams; ucTeam++) {

            for (unsigned char ucOtherTeam = 0; ucOtherTeam < uNumTeams; ucOtherTeam++) {

                if (ucTeam == ucOtherTeam) {

                    continue;
                }
                if (s_pxLobby->GetNumPlayersForTeam(ucTeam) > s_pxLobby->GetNumPlayersForTeam(ucOtherTeam) + 1) {

                    ucTeamToMoveFrom = ucTeam;
                    ucTeamToMoveTo = ucOtherTeam;
                    break;
                }
            }
        }

        if (ucTeamToMoveFrom == 4) {


            return;
        }


        bOK = false;
        for (unsigned int uTeamPlayer = 0; uTeamPlayer < s_pxLobby->GetNumPlayersForTeam(ucTeamToMoveFrom); uTeamPlayer++) {

            Asura_Lobby_Player &xPlayer = s_pxLobby->GetTeamPlayerByIndex(ucTeamToMoveFrom, uTeamPlayer);
            if (xPlayer.GetPartySize() == 1 || !s_bUseRankedLobbies) {

                xPlayer.SetTeam(ucTeamToMoveTo);
                bOK = true;
                break;
            }
        }

    } while (bOK);




































































}
// match: 0x010AB3B0
void Asura_Lobby_System::SetPlayerLatencyByGuid(unsigned int uClientGuid, short sLatency)
{
    if (s_pxLobby != NULL) {

        Asura_Lobby_Player *pxPlayer = s_pxLobby->FindPlayer(uClientGuid);
        if (pxPlayer != NULL) {

            pxPlayer->SetLatency(sLatency);
        }
    }
}
// match: 0x010AB480
void Asura_Lobby_System::SetPlayerTeamByGuid(unsigned int uClientGuid, unsigned char ucTeam)
{
    ASURA_ASSERT(IsHost() && s_pxLobby, "only valid on host when lobby exists");
    if (IsHost() && s_pxLobby != NULL) {

        Asura_Lobby_Player *pxPlayer = s_pxLobby->FindPlayer(uClientGuid);
        ASURA_ASSERTF(pxPlayer, "Could not find player %d in lobby", uClientGuid);
        if (pxPlayer != NULL) {

            pxPlayer->SetTeam(ucTeam);
        }
    }
}
// match: 0x010AB600
void Asura_Lobby_System::SetLocalPlayersRequestedTeam(unsigned char ucTeam)
{
    if (s_eLobbyState == ASURA_LOBBY_STATE_PRE_GAME) {

        if (s_ucLocalPlayerRequestedTeam != ucTeam) {

            s_ucLocalPlayerRequestedTeam = ucTeam;

            SetLocalPlayerDataChanged();
        }
    }
}
// match: 0x010AB670
unsigned char Asura_Lobby_System::GetLocalPlayersRequestedTeam()
{
    return s_ucLocalPlayerRequestedTeam;
}
// match: 0x010AB6B0
void Asura_Lobby_System::SetLocalPlayersProjectData(const void *pData)
{

    if (Asura_Mem::Compare(&s_aucProjectClientData, pData, 16)) {

        Asura_Mem::Copy(&s_aucProjectClientData, pData, 16);

        SetLocalPlayerDataChanged();
    }
}

// match: 0x010AB730
void Asura_Lobby_System::SetPlayersProjectServerData(const void *pData, unsigned int uPlayerIndex)
{
    if (s_pxLobby == NULL) return;

    ASURA_ASSERT(IsHost(), "Only the host can set project server-authoritative player data");
    if (!IsHost()) return;

    if (uPlayerIndex >= s_pxLobby->GetNumPlayers()) {

        ASURA_ASSERT(0, "Invalid player index");
        return;
    }

    Asura_Lobby_Player &xPlayer = s_pxLobby->GetPlayerByIndex(uPlayerIndex);
    xPlayer.SetProjectServerData(pData);
}
// match: 0x010AB8A0
bool Asura_Lobby_System::ChangeNumberOfTeams(unsigned char ucNumTeams)
{
    bool bResult = false;

    if (IsHost() && s_pxLobby != NULL && (s_eLobbyState == ASURA_LOBBY_STATE_PRE_GAME || s_eLobbyState == ASURA_LOBBY_STATE_CREATING)) {

        if (s_pxLobby->GetNumTeams() != ucNumTeams) {


            GenerateDataUpdates();


            bool bDecreaingNumberOfTeams = s_pxLobby->GetNumTeams() > ucNumTeams;


            s_pxLobby->SetNumTeams(ucNumTeams);


            if (bDecreaingNumberOfTeams) {

                unsigned char ucNextTeam = 0;
                for (unsigned int uPlayer = 0; uPlayer < s_pxLobby->GetNumPlayers(); uPlayer++) {

                    Asura_Lobby_Player &xPlayer = s_pxLobby->GetPlayerByIndex(uPlayer);
                    if (xPlayer.GetTeamIndex() >= ucNumTeams) {

                        xPlayer.SetTeam(ucNextTeam);

                        if (xPlayer.IsLocalPlayer()) {

                            s_ucLocalPlayerRequestedTeam = static_cast<unsigned char>(xPlayer.GetTeamIndex());
                        }

                        if (++ucNextTeam >= ucNumTeams) { ucNextTeam = 0; }
                    }
                }
            }


            RebalanceTeams();


            s_pxLobby->ClearDataChangedFlag();
            for (unsigned int uPlayer = 0; uPlayer < s_pxLobby->GetNumPlayers(); uPlayer++) {

                s_pxLobby->GetPlayerByIndex(uPlayer).ClearDataChanged();
            }


            Asura_Lobby_TeamsChangedMsg xMessage;
            xMessage.Fill(s_pxLobby);

            bResult = s_pxHostSocket->SendMessageToAll(5, sizeof(xMessage), &xMessage);
        }
    }

    return bResult;
}
// match: 0x010ABC10
void Asura_Lobby_System::SetTeamName(unsigned char ucTeam, const wchar_t *wszName)
{
    if (s_pxLobby != NULL) {

        s_pxLobby->SetTeamName(ucTeam, wszName);
    }

}

// match: 0x010ABC80
void Asura_Lobby_System::SetUseRankedLobbies(bool bUseRankedLobbies)
{
    // guess: the PDB puts the whole assert on its last line



    ASURA_ASSERT((s_eLobbyState == ASURA_LOBBY_STATE_INVALID || s_eLobbyState == ASURA_LOBBY_STATE_TERMINATING) && (s_eSearchState == ASURA_LOBBY_SEARCHSTATE_NOT_SEARCHING || s_eSearchState == ASURA_LOBBY_SEARCHSTATE_SEARCH_COMPLETE), "must choose ranked/unranked before doing anything else");



    if ((s_eLobbyState == ASURA_LOBBY_STATE_INVALID || s_eLobbyState == ASURA_LOBBY_STATE_TERMINATING) && (s_eSearchState == ASURA_LOBBY_SEARCHSTATE_NOT_SEARCHING || s_eSearchState == ASURA_LOBBY_SEARCHSTATE_SEARCH_COMPLETE)) {

        s_bUseRankedLobbies = bUseRankedLobbies;
    }
}
// match: 0x010ABD80
void Asura_Lobby_System::SetAllowJoinInProgress(bool bAllowJoinInProgress)
{
    if (s_bAllowJoinInProgress != bAllowJoinInProgress) {

        s_bAllowJoinInProgress = bAllowJoinInProgress;

        g_pxInstance->API_SetAllowJoinInProgress(bAllowJoinInProgress);
    }
}
// match: 0x010ABE10
bool Asura_Lobby_System::GetAllowJoinInProgress()
{
    if (s_pxLobby != NULL) {

        ASURA_ASSERT(!IsHost() || (s_bAllowJoinInProgress == s_pxLobby->GetAllowJoinInProgress()), "Probably should match on host");
        return s_pxLobby->GetAllowJoinInProgress();
    }

    return s_bAllowJoinInProgress;
}
// match: 0x010ABF40
bool Asura_Lobby_System::IsGameInProgress()
{
    return s_pxLobby != NULL && s_pxLobby->GetGameState() != ASURA_LOBBY_GAMESTATE_INVALID;
}
// match: 0x010ABFC0
void Asura_Lobby_System::SetLobbyAttributes(const Asura_Lobby_Attributes &xAttributes)
{
    ASURA_ASSERT(IsHost() && s_pxLobby, "Should be host with a lobby");
    if (s_pxLobby != NULL) {

        s_pxLobby->SetAttributes(xAttributes);
    }
}
// match: 0x010AC090
unsigned short Asura_Lobby_System::GetBoundTCPPort()
{
    if (s_pxHostSocket != NULL) {

        return s_pxHostSocket->GetListenPort();
    }
    return 0;
}
// match: 0x010AC100
unsigned int Asura_Lobby_System::GetNumPlayers()
{
    return s_pxLobby != NULL ? s_pxLobby->GetNumPlayers() : 0;
}
// match: 0x010AC180
const Asura_Lobby_Player *Asura_Lobby_System::GetPlayerByIndex(unsigned int uIndex)
{
    if (s_pxLobby != NULL && uIndex < s_pxLobby->GetNumPlayers()) {

        return &s_pxLobby->GetPlayerByIndex(uIndex);
    }
    return NULL;
}
// match: 0x010AC200
unsigned int Asura_Lobby_System::GetNumTeams()
{
    return s_pxLobby != NULL ? s_pxLobby->GetNumTeams() : 0;
}
// match: 0x010AC280
unsigned __int64 Asura_Lobby_System::GetCurrentLobbyId()
{
    return g_pxInstance->API_GetCurrentLobbyId();
}
// match: 0x010AC2F0
void Asura_Lobby_System::SetInvitation(const Asura_Lobby_ListEntry &xInvitationDetails)
{

    CancelSearch();

    ASURA_ASSERT(s_bInitialised, "calling code must hang on to the data until lobby system is ready");
    if (s_bInitialised) {

        s_bInvitationPending = true;
        ASURA_ASSERT(s_pxSearchResults, "lobby system initialised but search results not allocated");

        s_uNumSearchResults = 1;

        s_pxSearchResults[0] = xInvitationDetails;
    }
}
// match: 0x010AC430
unsigned int Asura_Lobby_System::GetPrivateSlotPassword()
{
    unsigned int uPassword = 0;















    return uPassword;
}
// match: 0x010AC470
void Asura_Lobby_System::ChatLocalPlayerDataChangedCallback(unsigned int uDataFlags)
{

    SetLocalPlayerDataChanged();
}

// match: 0x010AC4C0
bool Asura_Lobby_System::SendTextChatData(void *pData, unsigned short uDataSize)
{

    bool bSent = true;

    if (GetLobby() && GetNumPlayers()) {

        if (IsHost() && s_pxHostSocket != NULL) {

            bSent = s_pxHostSocket->SendMessageToAll(8, uDataSize, pData); }

        else if (s_pxClientSocket != NULL) {

            bSent = s_pxClientSocket->SendMessageA(8, uDataSize, pData);
        }
    }

    return bSent;
}

// match: 0x010AC5B0
void Asura_Lobby_System::SetMOTD(const wchar_t *wszMessage, unsigned char ucChannel)
{
    if (s_wszMOTD == NULL) {

        s_wszMOTD = new wchar_t[100];
    }
    Asura_PrintfToBfr(s_wszMOTD, L"%s", 100, true, wszMessage);
    s_ucMOTDChannel = ucChannel;
}

// match: 0x010AC670
void Asura_Lobby_System::SetServerBlacklistSize(unsigned int uSize)
{
    ASURA_ASSERT(uSize && uSize < 5000, "crazy size for server blacklist");
    if (uSize != 0 && uSize < 5000) {

        s_uMaxBlacklistEntries = uSize;
    }
}
// match: 0x010AC740
void Asura_Lobby_System::InitialiseHostMigration(Asura_Lobby_HostScoreCalculator_Item *&pxItems)
{
    ASURA_ASSERT(pxItems, "Host migration initialised with no host calculator items, shutting down host migration");
    if (pxItems != NULL) {

        s_ppxHostCalculatorItems = &pxItems;

        s_bMigrateOnDeadHost = true;
        s_bMigrateOnGameStart = true;
    }
}
// match: 0x010AC810
void Asura_Lobby_System::SetupHostMigration(bool bMigrateOnDeadHost, bool bMigrateOnDeadHostInGame, bool bMigrateOnGameStart, bool bMigrateGame)
{
    ASURA_ASSERT(s_ppxHostCalculatorItems, "Trying to setup host migration when host migration hasnt been initialised.");
    if (s_ppxHostCalculatorItems != NULL) {

        s_bMigrateOnDeadHost = bMigrateOnDeadHost;
        s_bMigrateOnDeadHostInGame = bMigrateOnDeadHostInGame;
        s_bMigrateOnGameStart = bMigrateOnGameStart;
        s_bMigrateGame = bMigrateGame;

        ASURA_ASSERT(!s_bMigrateOnGameStart, "Not currently supported");
        ASURA_ASSERT(!s_bMigrateOnDeadHostInGame || s_bMigrateOnDeadHost, "Must define s_bMigrateOnDeadHost with s_bMigrateOnDeadHostInGame");
        ASURA_ASSERT(!s_bMigrateGame || s_bMigrateOnDeadHostInGame, "Must define s_bMigrateOnDeadHostInGame with s_bMigrateGame");
    }
}
// match: 0x010ACA30
void Asura_Lobby_System::ShutdownHostMigration()
{
    s_ppxHostCalculatorItems = NULL;

    s_bMigrateOnDeadHost = false;
    s_bMigrateOnDeadHostInGame = false;
    s_bMigrateOnGameStart = false;
    s_bMigrateGame = false;
}
// match: 0x010ACA90
bool Asura_Lobby_System::CanMigrateOnDeadHost()
{

    return (GetMigrateOnDeadHost() && GetState() == ASURA_LOBBY_STATE_PRE_GAME && !s_bJoiningGameInProgress) || ((GetState() == ASURA_LOBBY_STATE_PLAYING_GAME || GetState() == ASURA_LOBBY_STATE_POST_GAME) && GetMigrateOnDeadHostInGame());


















}
// match: 0x010ACC50
bool Asura_Lobby_System::ShouldUpdateAttribs()
{




    if (s_pxLobby != NULL && s_pxLobby->HaveAttribsChanged() && Asura_Timers::GetCurTicks() - s_pxLobby->GetLastAttribUpdateTime() > s_xAttribUpdateInterval) {

        return true;
    }

    return false;
}
// match: 0x010ACDA0
bool Asura_Lobby_System::GetUnsortedSearchResultIndex(unsigned int &uIndex)
{
    ASURA_ASSERT(s_pfnProjectLocalSortComparator, "No sort comparitor, index will be unsorted");
    ASURA_ASSERT(uIndex < s_uNumSearchResults, "Sorted search results index out of range");
    if (s_pfnProjectLocalSortComparator != NULL && uIndex < s_uNumSearchResults) {

        uIndex = s_pusLocallySortedSearchResults[uIndex];
        return true;
    }

    return false;
}
// match: 0x010ACEE0
void Asura_Lobby_System::SetProjectSearchResultComparator(int (__cdecl *pfnComparator)(const Asura_Lobby_ListEntry &, const Asura_Lobby_ListEntry &))
{
    s_pfnProjectLocalSortComparator = pfnComparator;
}
// match: 0x010ACF20
void Asura_Lobby_System::ResetSortedSearchResults()
{
    unsigned int u = 0;
    for (; u < ASURA_LOBBY_MAX_SEARCH_RESULTS && u < USHRT_MAX; u++) {

        s_pusLocallySortedSearchResults[u] = static_cast<unsigned short>(u);
    }
    ASURA_ASSERT(u < USHRT_MAX, "Too many search results");
}
// match: 0x010AD000
void Asura_Lobby_System::ResortSearchResults()
{
    ASURA_ASSERT(s_pfnProjectLocalSortComparator, "No sort comparitor, can't resort");
    if (s_pfnProjectLocalSortComparator != NULL) {


        ResetSortedSearchResults();

        Asura_SortAndSearch::Quicksort<unsigned short>(s_pusLocallySortedSearchResults, s_uNumSearchResults, LocalSortComparator);
    }
}
// match: 0x010AD0D0
int Asura_Lobby_System::LocalSortComparator(const void *pData1, const void *pData2)
{
    if (s_pfnProjectLocalSortComparator != NULL) {

        ASURA_ASSERT(pData1 && pData2, "Null pointer from sort, should be impossible");
        if (pData1 != NULL && pData2 != NULL) {

            unsigned short usIndex1 = *static_cast<const unsigned short *>(pData1);
            unsigned short usIndex2 = *static_cast<const unsigned short *>(pData2);
            ASURA_ASSERT((usIndex1 < s_uNumSearchResults) && (usIndex2 < s_uNumSearchResults), "Listentry out of range for sort");
            if (usIndex1 < s_uNumSearchResults && usIndex2 < s_uNumSearchResults) {

                return s_pfnProjectLocalSortComparator(s_pxSearchResults[usIndex1], s_pxSearchResults[usIndex2]);
            }
        }
    }

    return 0;
}
// match: 0x010AD290
void Asura_Lobby_System::DeadMigrationFailed()
{
    ASURA_OUTPUT_TO_DEBUGGER("%S LOBBYSYSTEM: ", Asura_Time_System::GetCurrentTimeString(true)); ASURA_OUTPUT_TO_DEBUGGER("Pre-Migration-State at DeadMigrationFail - %s", LobbyStateToString(s_ePreMigrationState));

    switch (s_ePreMigrationState) {

        case ASURA_LOBBY_STATE_PLAYING_GAME: {


            ASURA_ASSERT(s_bLocalPlayerInGame, "");

            s_iNetworkDisconnectReason = ASURA_NDR_SERVERQUIT;
            ChangeState(ASURA_LOBBY_STATE_ENDING_GAME);
            return;
        }


        case ASURA_LOBBY_STATE_PRE_GAME:
        case ASURA_LOBBY_STATE_POST_GAME: {

            break;
        }

        default: {

            ASURA_ASSERTF(false, "Unexpected state %s when failing dead migration", LobbyStateToString(s_ePreMigrationState));
        }
    }


    Terminate(ASURA_NDR_SERVERQUIT);
}
// match: 0x010AD460
Asura_GameCompletionHistory &Asura_Lobby_System::GetGameCompletionHistory()
{
    ASURA_ASSERT(s_pxGameCompletionHistory, "No GameCompletionHistory, should be impossible");
    return *s_pxGameCompletionHistory;
}



// match: 0x010AD510
Asura_Lobby_Attributes::Asura_Lobby_Attributes()
{
    Asura_Mem::Set(this, 0, 52);
}
// match: 0x010AD580
void Asura_Lobby_Attributes::SetBinaryData(const void *pData)
{
    Asura_Mem::Copy(&m_aucAttributeData, pData, 32);
}




// match: 0x010AD5F0
Asura_Lobby::Asura_Lobby(unsigned int uMaxPlayers, unsigned int uPrivateSlots, const Asura_Lobby_Attributes &xAttributes, Asura_Lobby_HostScoreCalculator_Item **s_ppxHostCalculatorItems, bool bAllowJoinInProgress)
    : m_xLocalHostScore(s_ppxHostCalculatorItems), m_bDataChanged(false), m_bAttributesChanged(false), m_xLastAttribUpdate(0)




{
    if (uMaxPlayers == 0) {

        uMaxPlayers = ASURA_LOBBY_MAX_PLAYERS;
    }

    ASURA_ASSERT(uMaxPlayers <= ASURA_LOBBY_MAX_PLAYERS, "too many players");
    ASURA_ASSERT(uPrivateSlots <= uMaxPlayers, "Invalid number of private slots");
    m_xData.m_ucGameState = 0;
    m_xData.m_ucMaxPlayers = static_cast<unsigned char>(uMaxPlayers);
    m_xData.m_ucPrivateSlots = Asura_Maths::Min<unsigned char>(static_cast<unsigned char>(uPrivateSlots), m_xData.m_ucMaxPlayers);
    m_xData.m_bAllowJoinInProgress = bAllowJoinInProgress;
    m_xData.m_ucRound = 1;


    m_xData.m_usGamePort = Asura_NetTransport_System::GetPort();
    if (m_xData.m_usGamePort == 0) {

        Asura_NetTransport_System::SetPort(Asura_NetworkUtilities::GetNetSocketDefaultPort());
        m_xData.m_usGamePort = Asura_NetworkUtilities::GetNetSocketDefaultPort();
    }

    m_uNumPlayers = 0;
    Asura_Mem::Copy(&m_xData.m_xAttributes, &xAttributes, sizeof(m_xData.m_xAttributes));
    for (unsigned int u = 0; u < ASURA_LOBBY_MAX_PLAYERS; u++) {

        m_apxPlayers[u] = NULL;
    }

    for (unsigned int u = 0; u < 4; u++) {

        m_apxTeams[u] = new Asura_Lobby_Team(ASURA_LOBBY_MAX_PLAYERS);
    }

    Asura_Chat_System::SetLobby(this);
}

// match: 0x010ADB40
Asura_Lobby::~Asura_Lobby() {
    ASURA_ASSERT(m_uNumPlayers == 0, "Should have called PreDestruction()");

    for (unsigned int u = 0; u < ASURA_LOBBY_MAX_PLAYERS; u++) {

        delete m_apxPlayers[u];
        m_apxPlayers[u] = NULL;
    }
    m_uNumPlayers = 0;

    for (unsigned int u = 0; u < 4; u++) {

        delete m_apxTeams[u];
        m_apxTeams[u] = NULL;
    }
    s_uNumTeams = 0;
}
// match: 0x010ADE90
void Asura_Lobby::PostCreate()
{
    ASURA_ASSERT(m_uNumPlayers == 0, "Shouldn't have any players");
    for (unsigned int u = 0; u < ASURA_LOBBY_MAX_PLAYERS; u++) {

        ASURA_ASSERT(m_apxPlayers[u] == NULL, "Player already initialised");
        m_apxPlayers[u] = API_AllocatePlayer(); }

}
// match: 0x010ADFF0
void Asura_Lobby::PreDestruction()
{
    Asura_Chat_System::SetLobby(NULL);


    for (unsigned int u = 0; u < ASURA_LOBBY_MAX_PLAYERS; u++) {

        if (u < m_uNumPlayers) {

            if (m_apxPlayers[u] != NULL) {

                const Asura_Lobby_Player &xPlayerToRemove = *m_apxPlayers[u];
                Asura_Chat_System::RemovePlayer(xPlayerToRemove.GetPlayerID());
                API_RemovePlayer(xPlayerToRemove, 2);
            }
        }
    }

    m_uNumPlayers = 0;
}
// match: 0x010AE0E0
Asura_Lobby_Player *Asura_Lobby::AddPlayer(const Asura_Lobby_PlayerData &xPlayerData)
{
    ASURA_ASSERT(m_uNumPlayers < m_xData.m_ucMaxPlayers, "not enough room");
    bool bPlayerExists = FindPlayer(xPlayerData.m_xID) != NULL;
    ASURA_ASSERT(!bPlayerExists, "player already added");

    if (!bPlayerExists && m_uNumPlayers < m_xData.m_ucMaxPlayers) {

        const unsigned int uPlayerIndex = m_uNumPlayers++;
        Asura_Lobby_Player &xPlayer = *m_apxPlayers[uPlayerIndex];
        xPlayer.Initialise(&xPlayerData);

        if (!API_AddPlayer(xPlayer)) {

            if (Asura_Lobby_System::IsHost()) {


                m_uNumPlayers--;
                return NULL;
            }
        }

        Asura_Chat_System::AddPlayer(xPlayer.GetPlayerID());

        if (Asura_Lobby_System::IsReadyToLoadGame()) {

            xPlayer.SetTimer(fASURA_LOBBY_JOINING_GAME_IN_PROGRESS_TIMEOUT);

        } else {

            xPlayer.SetTimer(0.0f);
        }


        unsigned char ucTeam = xPlayerData.m_ucTeam;
        ASURA_ASSERT(ucTeam < ASURA_LOBBY_MAX_TEAMS, "invalid team");
        AddPlayerToTeam(uPlayerIndex, ucTeam);


        Asura_Chat_System::RefreshLocalMuteFlags();

        if (g_pfnProjectCallback != NULL) {

            g_pfnProjectCallback(ASURA_LOBBY_EVENT_PLAYER_JOINED, &xPlayer);
        }

        return &xPlayer;
    }

    return NULL;
}
// match: 0x010AE3D0
void Asura_Lobby::UpdatePlayer(const Asura_Lobby_PlayerStatusMsg *pxPlayerStatus)
{
    ASURA_ASSERT(pxPlayerStatus, "No player status to update with");
    Asura_Lobby_Player *pxPlayer = FindPlayer(pxPlayerStatus->GetID());
    ASURA_ASSERT(pxPlayer, "Could not find player to update");
    if (pxPlayer != NULL) {

        pxPlayer->UpdateData(pxPlayerStatus);
    }
}
// match: 0x010AE560
bool Asura_Lobby::RemovePlayer(const Asura_ReliableConnectionID &xID, int iRSDisconnectionReason)
{
    unsigned int uPlayer = 0;
    if (FindPlayerIndex(xID, uPlayer)) {

        return RemovePlayer(uPlayer, iRSDisconnectionReason);
    }

    ASURA_ASSERT(Asura_Lobby_System::IsHost(), "Client couldn't find lobby player to remove");
    return false;
}
// match: 0x010AE690
bool Asura_Lobby::RemovePlayer(unsigned int uPlayerIndex, int iRSDisconnectionReason)
{
    const Asura_Lobby_Player &xLobbyPlayer = GetPlayerByIndex(uPlayerIndex);











    API_RemovePlayer(xLobbyPlayer, iRSDisconnectionReason);

    Asura_Chat_System::RemovePlayer(xLobbyPlayer.GetPlayerID());


    RemovePlayerFromTeam(uPlayerIndex, xLobbyPlayer.GetTeamIndex());

    UpdateTeamMappingsForPlayerRemoval(uPlayerIndex);



    if (g_pfnProjectCallback != NULL) {

        g_pfnProjectCallback(ASURA_LOBBY_EVENT_PLAYER_LEFT, &xLobbyPlayer);
    }


    Asura_Lobby_Player *pxEmptySlot = m_apxPlayers[uPlayerIndex];
    unsigned int uLastSlot = GetNumPlayers() - 1;
    for (unsigned int uTemp = uPlayerIndex; uTemp < uLastSlot; uTemp++) {


        m_apxPlayers[uTemp] = m_apxPlayers[uTemp + 1];
    }


    if (uPlayerIndex < uLastSlot) {

        m_apxPlayers[uLastSlot] = pxEmptySlot;
    }


    m_uNumPlayers--;


    Asura_Chat_System::RefreshLocalMuteFlags();

    Asura_Lobby_System::RebalanceTeams();

    return true;
}
// match: 0x010AE820
void Asura_Lobby_System::ClearErrorCode()
{
    ASURA_ASSERT(s_eLobbyState == ASURA_LOBBY_STATE_INVALID, "Should only call this to clear error after the lobby has terminated");
    if (s_eLobbyState == ASURA_LOBBY_STATE_INVALID) {

        s_iNetworkDisconnectReason = 0;
    }
}
// match: 0x010AE8E0
void Asura_Lobby_System::GetDefaultLocalPlayerName(wchar_t *wszBuffer, unsigned int uBufferLen)
{
    g_pxInstance->API_GetDefaultLocalPlayerName(wszBuffer, uBufferLen);
}
// match: 0x010AE950
ASURA_LOBBY_GAMESTATE Asura_Lobby_System::GetGameState()
{
    ASURA_LOBBY_GAMESTATE eResult = ASURA_LOBBY_GAMESTATE_INVALID;
    if (s_pxLobby != NULL) {

        eResult = s_pxLobby->GetGameState();
    }

    return eResult;
}
// match: 0x010AE9C0
void Asura_Lobby_System::ClientDisconnected(ASURA_RELIABLE_SOCKET_DISCONNECT_REASON eReason)
{
    ASURA_OUTPUT_TO_DEBUGGER("%S LOBBYSYSTEM: ", Asura_Time_System::GetCurrentTimeString(true)); ASURA_OUTPUT_TO_DEBUGGER("Client Disconnected, reason: %i\n", eReason);


    if (s_bInitialised && s_eLobbyState != ASURA_LOBBY_STATE_TERMINATING && (!IsMigrating() || s_eClientMigrationState != ASURA_LOBBY_CLIENT_MIGRATIONSTATE_DISCONNECTING)) {

        ASURA_NETWORK_DISCONNECT_REASON eNDR = ASURA_NDR_UNKNOWN;
        bool bMigrateAllowed = false;
        switch (eReason) {

            case ASURA_RS_DISCONNECT_SHUTDOWN: { eNDR = ASURA_NDR_SERVERQUIT; bMigrateAllowed = true; break; }
            case ASURA_RS_DISCONNECT_REJECTED: { eNDR = ASURA_NDR_SERVERKICK; break; }
            case ASURA_RS_DISCONNECT_TIMEOUT: { eNDR = ASURA_NDR_TIMEOUT; bMigrateAllowed = true; break; }
            case ASURA_RS_DISCONNECT_SERVER_FULL: { eNDR = ASURA_NDR_SERVERFULL; break; }
            case ASURA_RS_DISCONNECT_WRONG_VERSION: { eNDR = ASURA_NDR_VERSION; break; }
            case ASURA_RS_DISCONNECT_MATCHMAKING_SERVERQUIT: { eNDR = ASURA_NDR_MATCHMAKING_SERVERQUIT; break; }
            case ASURA_RS_DISCONNECT_GAME_IN_PROGRESS: { eNDR = ASURA_NDR_GAME_IN_PROGRESS; break; }
            case ASURA_RS_DISCONNECT_MISSING_CONTENT: { eNDR = ASURA_NDR_MISSING_CONTENT; break; }
            case ASURA_RS_DISCONNECT_PASSWORD: { eNDR = ASURA_NDR_PASSWORD; break; }
            case ASURA_RS_DISCONNECT_USER_BLOCKED: { eNDR = ASURA_NDR_USER_BLOCKED; break; }
            default: { eNDR = ASURA_NDR_RELIABLESOCKET_ERROR; bMigrateAllowed = true; break; }
        }

        if (!IsHost() && bMigrateAllowed && CanMigrateOnDeadHost() && !s_bJoiningGameInProgress) {


            s_pxLobby->RemovePlayer(s_pxLobby->GetHostID(), eReason);
            Asura_ReliableConnectionID xInvalid;
            xInvalid.Invalidate();
            s_pxLobby->SetHostID(xInvalid);

            ChangeState(ASURA_LOBBY_STATE_MIGRATING_DEADHOST); }


        else if (s_iNetworkDisconnectReason == 0 || eNDR != ASURA_NDR_RELIABLESOCKET_ERROR) {

            if (IsHost()) {

                Terminate(ASURA_NDR_CONNECTION_DROPPED);

            } else {



                if (s_eLobbyState == ASURA_LOBBY_STATE_ENDING_GAME) {

                    s_iNetworkDisconnectReason = eNDR;

                } else {

                    Terminate(eNDR);
                }
            }
        }
    }

    s_bLocalClientReceivedFirstUpdate = false;
}
// match: 0x010AECB0
void Asura_Lobby_System::PlayerLeft(const Asura_ReliableConnectionID &xID, ASURA_RELIABLE_SOCKET_DISCONNECT_REASON eReason)
{
    ASURA_ASSERT(IsHost(), "should only be called by host");

    if (IsHost() && s_pxLobby != NULL && !IsMigrating()) {


        Asura_Lobby_Player *pxPlayer = s_pxLobby->FindPlayer(xID);
        if (pxPlayer != NULL) {

            if (s_pxLobby->RemovePlayer(xID, eReason)) {


                s_pxHostSocket->SendMessageToAllExcept(4, sizeof(xID), &xID, xID);
            }
        }

        RefreshPartySizes();
    }
}
// match: 0x010AEE00
void Asura_Lobby_System::SetProjectCallback(void (__cdecl *pfnCallback)(ASURA_LOBBY_EVENT, const void *))
{
    g_pfnProjectCallback = pfnCallback;
}
// match: 0x010AEE40
void (__cdecl *__cdecl Asura_Lobby_System::GetProjectCallback())(ASURA_LOBBY_EVENT, const void *)
{
    return g_pfnProjectCallback;
}
// match: 0x010AEE80
void Asura_Lobby_System::SetProjectServerMessageHandler(bool (__cdecl *pfnHandler)(const Asura_ReliableConnectionID &, unsigned short, unsigned short, const char *))
{
    s_pfnProjectServerMessageHandler = pfnHandler;
}
// match: 0x010AEEC0
void Asura_Lobby_System::SetProjectClientMessageHandler(bool (__cdecl *pfnHandler)(unsigned short, unsigned short, const char *))
{
    s_pfnProjectClientMessageHandler = pfnHandler;
}




// match: 0x010AEF00
bool Asura_Lobby_System::SendProjectMessage(int iMessageID, const void *pData, unsigned int uDataSize)
{
    bool bResult = false;

    ASURA_ASSERT(s_pxLobby, "no lobby, can't send message");
    if (s_pxLobby != NULL) {


        ASURA_ASSERT(iMessageID >= ASURA_MSG_LOBBY_FIRST_PROJECT_SPECIFIC && iMessageID < ASURA_MSG_LOBBY_FIRST_PLATFORM_SPECIFIC, "not a project message");
        if (iMessageID >= ASURA_MSG_LOBBY_FIRST_PROJECT_SPECIFIC && iMessageID < ASURA_MSG_LOBBY_FIRST_PLATFORM_SPECIFIC) {

            const unsigned short usMsgId = static_cast<unsigned short>(iMessageID);
            ASURA_ASSERT(uDataSize < USHRT_MAX, "message too big");
            const unsigned short usDataSize = static_cast<unsigned short>(uDataSize);
            if (IsHost()) {

                bResult = s_pxHostSocket->SendMessageToAllExcept(usMsgId, usDataSize, pData, s_pxLobby->GetHostID());

            } else {

                ASURA_ASSERT(s_pxClientSocket && s_pxClientSocket->IsActive(), "no client socket, can't send message");
                if (s_pxClientSocket != NULL && s_pxClientSocket->IsActive()) {

                    bResult = s_pxClientSocket->SendMessageA(usMsgId, usDataSize, pData);
                }
            }
        }
    }

    return bResult;
}
// match: 0x010AF1F0
void Asura_Lobby::AddPlayerToTeam(unsigned int uPlayerIndex, unsigned char ucTeam)
{
    if (ucTeam == 4) {

        return;
    }
    ASURA_ASSERT(ucTeam < ASURA_LOBBY_MAX_TEAMS, "invalid team");
    if (ucTeam >= 4) {

        return;
    }
    m_apxTeams[ucTeam]->AddPlayer(uPlayerIndex);
}
// match: 0x010AF2D0
void Asura_Lobby_Team::AddPlayer(unsigned int uPlayerIndex)
{
    ASURA_ASSERT(m_uNumPlayersInTeam < m_uMaxPlayers, "too many players on team");
    if (m_uNumPlayersInTeam < m_uMaxPlayers) {

        const unsigned int uTeamMappingIndex = m_uNumPlayersInTeam++;
        m_puPlayerMapping[uTeamMappingIndex] = uPlayerIndex;
    }
}
// match: 0x010AF3C0
void Asura_Lobby::RemovePlayerFromTeam(unsigned int uPlayerIndex, unsigned char ucTeam)
{
    if (ucTeam == 4) {

        return;
    }
    ASURA_ASSERT(ucTeam < ASURA_LOBBY_MAX_TEAMS, "invalid team");
    if (ucTeam >= 4) {

        return;
    }
    m_apxTeams[ucTeam]->RemovePlayer(uPlayerIndex);
}


// match: 0x010AF4A0
bool Asura_Lobby::ChangeMaxPlayers(unsigned int uMaxPlayers)
{
    if (uMaxPlayers > ASURA_LOBBY_MAX_PLAYERS) {

        return false;
    }
    if (GetNumPlayers() + GetNumPartySlotsReserved() > uMaxPlayers) {


        return false;
    }
    if (m_xData.m_ucPrivateSlots > uMaxPlayers) {


        return false;
    }


    if (Asura_Lobby_System::IsUsingRankedLobbies()) {

        const unsigned int uNumTeams = GetNumTeams();
        if (Asura_Lobby_System::GetSizeOfLargestParty() * uNumTeams > uMaxPlayers) {

            return false;
        }
    }

    if (m_xData.m_ucMaxPlayers != static_cast<unsigned char>(uMaxPlayers)) {

        ASURA_OUTPUT_TO_DEBUGGER("%S LOBBYSYSTEM: ", Asura_Time_System::GetCurrentTimeString(true)); ASURA_OUTPUT_TO_DEBUGGER("Changing Max Players from %u to %u\n", m_xData.m_ucMaxPlayers, uMaxPlayers);
        m_xData.m_ucMaxPlayers = static_cast<unsigned char>(uMaxPlayers);
        m_bDataChanged = true;
    }
    return true;
}
// match: 0x010AF620
void Asura_Lobby_Team::RemovePlayer(unsigned int uPlayerIndex)
{
    ASURA_ASSERT(m_uNumPlayersInTeam > 0, "invalid team count");
    unsigned int uTeamMappingIndex;
    for (uTeamMappingIndex = 0;
         uTeamMappingIndex < m_uNumPlayersInTeam; uTeamMappingIndex++) {

        if (m_puPlayerMapping[uTeamMappingIndex] == uPlayerIndex) {

            break;
        }
    }
    ASURA_ASSERT(uTeamMappingIndex < m_uNumPlayersInTeam, "didn't find team mapping for player");

    for (unsigned int uTemp = uTeamMappingIndex; uTemp < m_uNumPlayersInTeam - 1; uTemp++) {

        m_puPlayerMapping[uTemp] = m_puPlayerMapping[uTemp + 1];
    }

    m_uNumPlayersInTeam--;
}
// match: 0x010AF7D0
void Asura_Lobby::UpdateTeamMappingsForPlayerRemoval(unsigned int uIndexOfPlayerBeingRemoved)
{
    const unsigned int uNumTeams = GetNumTeams();
    for (unsigned int uTeam = 0; uTeam < uNumTeams; uTeam++) {

        m_apxTeams[uTeam]->UpdateMappingsForPlayerRemoval(uIndexOfPlayerBeingRemoved); }

}

// match: 0x010AF870
void Asura_Lobby_Team::UpdateMappingsForPlayerRemoval(unsigned int uIndexOfPlayerBeingRemoved)
{
    const unsigned int uNumPlayersInTeam = m_uNumPlayersInTeam;
    for (unsigned int uTeamPlayer = 0; uTeamPlayer < uNumPlayersInTeam; uTeamPlayer++)
    {
        if (m_puPlayerMapping[uTeamPlayer] > uIndexOfPlayerBeingRemoved)
        {

            m_puPlayerMapping[uTeamPlayer]--;
        }
    }
}
// match: 0x010AF910
unsigned int Asura_Lobby_Team::GetPlayerMapping(unsigned int uTeamPlayerIndex) const
{
    ASURA_ASSERT(uTeamPlayerIndex < m_uNumPlayersInTeam, "invalid player");
    return m_puPlayerMapping[uTeamPlayerIndex];
}
// match: 0x010AF9D0
void Asura_Lobby::SetNumTeams(unsigned char ucNumTeams)
{
    if (GetNumTeams() == ucNumTeams) {

        return;
    }

    ASURA_ASSERT(ucNumTeams <= ASURA_LOBBY_MAX_TEAMS, "invalid num teams");
    if (m_xData.m_ucNumTeams != ucNumTeams) {

        m_xData.m_ucNumTeams = ucNumTeams;
        m_bDataChanged = true;
    }

    s_uNumTeams = ucNumTeams;
}
// match: 0x010AFAD0
void Asura_Lobby::SetGameState(ASURA_LOBBY_GAMESTATE eState)
{
    ASURA_OUTPUT_TO_DEBUGGER("%S LOBBYSYSTEM: ", Asura_Time_System::GetCurrentTimeString(true)); ASURA_OUTPUT_TO_DEBUGGER("Changed Gamestate to %s\n", LobbyGameStateToString(eState));

    if (m_xData.m_ucGameState != static_cast<unsigned char>(eState)) {

        ASURA_LOBBY_GAMESTATE ePreviousState = static_cast<ASURA_LOBBY_GAMESTATE>(m_xData.m_ucGameState);
        m_xData.m_ucGameState = static_cast<unsigned char>(eState);
        m_bDataChanged = true;

        if (g_pfnProjectCallback != NULL) {

            g_pfnProjectCallback(ASURA_LOBBY_EVENT_CHANGE_GAMESTATE, &ePreviousState);
        }
    }
}
// match: 0x010AFC00
void Asura_Lobby::SetHostID(Asura_ReliableConnectionID xID)
{
    if (m_xData.m_xHostID != xID) {

        m_xData.m_xHostID = xID;
        m_bDataChanged = true;
    }
}
// match: 0x010AFC90
void Asura_Lobby::SetAttributes(const Asura_Lobby_Attributes &xAttributes)
{
    if (m_xData.m_xAttributes != xAttributes) {

        m_xData.m_xAttributes = xAttributes;
        m_bDataChanged = true;
        m_bAttributesChanged = true;
    }
}
// match: 0x010AFE50
void Asura_Lobby::ResetAllClientGuids()
{
    for (unsigned int u = 0; u < m_uNumPlayers; u++)
    {


        Asura_Lobby_Player *pxPlayer = m_apxPlayers[u];
        bool bChangedData = pxPlayer->HasDataChanged();
        pxPlayer->SetHasClientGuid(false);
        if (!bChangedData) pxPlayer->ClearDataChanged();
    }
}
// match: 0x010AFF00
void Asura_Lobby::SetTeamName(unsigned char ucTeam, const wchar_t *wszName)
{
    if (ucTeam < GetNumTeams()) {

        m_apxTeams[ucTeam]->SetTeamName(wszName);
    }
}


// match: 0x010AFFD0
bool Asura_Lobby::IsAutomatching() const
{
    return (m_xData.m_ucAutomatchingData & 128) != 0;
}
// match: 0x010B0020
unsigned int Asura_Lobby::GetAutomatchPlayersAwaited() const
{
    return m_xData.m_ucAutomatchingData & 127;
}
// match: 0x010B0070
void Asura_Lobby::SetAutomatching(bool bAutomatching)
{
    if (IsAutomatching() == bAutomatching) {

        return;
    }

    if (bAutomatching) {

        m_xData.m_ucAutomatchingData = static_cast<unsigned char>(m_xData.m_ucAutomatchingData | 128);

    } else {

        m_xData.m_ucAutomatchingData = static_cast<unsigned char>(m_xData.m_ucAutomatchingData & 0xFFFFFF7F);
    }

    m_bDataChanged = true;
}
// match: 0x010B0120
void Asura_Lobby::SetAutomatchNumPlayersAwaited(unsigned int uPlayers)
{
    if (GetAutomatchPlayersAwaited() == uPlayers) {

        return;
    }

    m_xData.m_ucAutomatchingData &= ~0x7F;
    m_xData.m_ucAutomatchingData |= uPlayers & 0x7F;

    if (g_pfnProjectCallback != NULL) {

        g_pfnProjectCallback(ASURA_LOBBY_EVENT_CHANGE_NUMPLAYERSAWAITED, &uPlayers);
    }

    m_bDataChanged = true;
}
// match: 0x010B01E0
void Asura_Lobby::SetNextRound()
{
    m_xData.m_ucRound++;
    m_bDataChanged = true;
}
// match: 0x010B0240
bool Asura_Lobby::FindPlayerIndex(Asura_ReliableConnectionID xID, unsigned int &uIndex) const
{
    for (unsigned int u = 0; u < m_uNumPlayers; u++) {

        if (m_apxPlayers[u]->GetID() == xID) {

            uIndex = u;
            return true;
        }
    }

    return false;
}
// match: 0x010B02F0
Asura_Lobby_Player *Asura_Lobby::FindPlayer(Asura_ReliableConnectionID xID) const
{
    for (unsigned int u = 0; u < m_uNumPlayers; u++) {

        if (m_apxPlayers[u]->GetID() == xID) { return m_apxPlayers[u]; }
    }

    return NULL;
}
// match: 0x010B03A0
Asura_Lobby_Player *Asura_Lobby::FindPlayer(unsigned int uClientGuid) const
{
    for (unsigned int u = 0; u < m_uNumPlayers; u++) {

        if (m_apxPlayers[u]->GetClientGuid() == uClientGuid) {

            return m_apxPlayers[u];
        }
    }
    return NULL;
}
// match: 0x010B0440
Asura_Lobby_Player *Asura_Lobby::FindPlayer(const Asura_NetPlayerID &xPlayerID) const
{
    for (unsigned int u = 0; u < m_uNumPlayers; u++) {

        Asura_Lobby_Player &xPlayer = GetPlayerByIndex(u);
        if (xPlayer.GetPlayerID() == xPlayerID) {

            return &xPlayer;
        }
    }

    return NULL;
}
// match: 0x010B04F0
Asura_Lobby_Player *Asura_Lobby::FindLocalPlayer() const
{
    for (unsigned int u = 0; u < GetNumPlayers(); u++) {

        if (m_apxPlayers[u]->IsLocalPlayer()) {

            return m_apxPlayers[u];
        }
    }
    return NULL;
}



// match: 0x010B0590
bool Asura_Lobby::TakeReservation(const Asura_NetPlayerID &xPartyHostID, unsigned char &ucPartySize) const
{




















    return false;
}
// match: 0x010B05D0
const Asura_Lobby_Player &Asura_Lobby::FindUniqueBestHost() const
{
    Asura_Lobby_Player *pxCurrentBestHost = m_apxPlayers[0];
    for (unsigned int u = 1; u < GetNumPlayers(); u++) {

        if (pxCurrentBestHost == NULL || m_apxPlayers[u]->IsBetterHost(pxCurrentBestHost)) {

            pxCurrentBestHost = m_apxPlayers[u];
        }
    }
    return *pxCurrentBestHost;
}
// match: 0x010B0690
const Asura_Lobby_Player *Asura_Lobby::FindBestHost() const
{

    ASURA_ASSERT(!Asura_Lobby_System::IsMigrating(), "Should not be called during a migraiton. Use FindUniqueBestHost instead");

    Asura_Lobby_Player *pxCurrentBestHost = NULL;
    for (unsigned int u = 0; u < GetNumPlayers(); u++) {


        if (GetHostID() != m_apxPlayers[u]->GetID() && (pxCurrentBestHost == NULL || m_apxPlayers[u]->IsBetterHost(pxCurrentBestHost))) {

            pxCurrentBestHost = m_apxPlayers[u];
        }
    }
    return pxCurrentBestHost;
}
// match: 0x010B07E0
const Asura_Lobby_Player *Asura_Lobby::FindCurrentHost() const
{
    return FindPlayer(GetHostID());
}
// match: 0x010B0850
void Asura_Lobby::InvalidateAllPlayers()
{
    Asura_ReliableConnectionID xInvalidID;
    xInvalidID.Invalidate();

    for (unsigned int u = 0; u < m_uNumPlayers; u++)
    {
        Asura_Lobby_Player &xPlayer = GetPlayerByIndex(u);
        xPlayer.SetConnectionID(xInvalidID);
    }
}
// match: 0x010B0930
void Asura_Lobby::RemoveInvalidPlayers()
{
    for (unsigned int u = 0; u < m_uNumPlayers; u++)
    {
        const Asura_Lobby_Player &xPlayer = GetPlayerByIndex(u);
        if (!xPlayer.GetID().IsValid())
        {
            RemovePlayer(u, 4);
        }
    }
}
// match: 0x010B09E0
Asura_Lobby_Player &Asura_Lobby::GetPlayerByIndex(unsigned int uIndex) const
{
    ASURA_ASSERT(uIndex < GetNumPlayers(), "invalid player index");
    ASURA_ASSERT(uIndex < GetMaxPlayers(), "invalid player index");
    return *m_apxPlayers[uIndex];
}
// match: 0x010B0B00
const wchar_t *Asura_Lobby::GetPlayerNameByIndex(unsigned int uIndex) const
{
    ASURA_ASSERT(uIndex < GetNumPlayers(), "invalid player index");
    ASURA_ASSERT(uIndex < GetMaxPlayers(), "invalid player index");
    return m_apxPlayers[uIndex]->GetName();
}
// match: 0x010B0C30
bool Asura_Lobby::AreAllPlayersReady() const
{
    for (unsigned int u = 0; u < m_uNumPlayers; u++) {

        if (m_apxPlayers[u]->GetID() != GetHostID() && !m_apxPlayers[u]->GetReadyStatus()) {

            return false;
        }
    }

    return true;
}
// match: 0x010B0D00
void Asura_Lobby::SetData(const Asura_Lobby_LobbyData &xLobbyData)
{

    SetNumTeams(xLobbyData.m_ucNumTeams);
    SetAutomatchNumPlayersAwaited(xLobbyData.m_ucAutomatchingData & 127);
    SetGameState(static_cast<ASURA_LOBBY_GAMESTATE>(xLobbyData.m_ucGameState));


    Asura_Mem::Copy(&m_xData, &xLobbyData, 72);
}
// match: 0x010B0DB0
unsigned int Asura_Lobby::GetNumPlayersForTeam(unsigned char ucTeam) const
{
    ASURA_ASSERT(ucTeam < GetNumTeams(), "invalid team index");
    return m_apxTeams[ucTeam]->GetNumPlayers();
}
// match: 0x010B0EC0
unsigned int Asura_Lobby::GetTeamPlayerIndex(unsigned char ucTeam, unsigned int uIndexInTeam) const
{
    ASURA_ASSERT(ucTeam < GetNumTeams(), "invalid team index");
    ASURA_ASSERT(uIndexInTeam < GetNumPlayersForTeam(ucTeam), "invalid team player index");
    return m_apxTeams[ucTeam]->GetPlayerMapping(uIndexInTeam);
}
// match: 0x010B1000
Asura_Lobby_Player &Asura_Lobby::GetTeamPlayerByIndex(unsigned char ucTeam, unsigned int uIndexInTeam) const
{
    return GetPlayerByIndex(GetTeamPlayerIndex(ucTeam, uIndexInTeam));
}
// match: 0x010B1070
const wchar_t *Asura_Lobby::GetTeamName(unsigned char ucTeam) const
{
    ASURA_ASSERT(ucTeam < GetNumTeams(), "invalid team");
    if (ucTeam < GetNumTeams()) {

        return m_apxTeams[ucTeam]->GetTeamName();
    }
    return NULL;
}
// match: 0x010B11A0
unsigned int Asura_Lobby::GetTeamMaxSize() const
{

    const unsigned int uNumTeams = GetNumTeams();
    if (uNumTeams > 1) {

        return (GetMaxPlayers() + uNumTeams - 1) / uNumTeams;

    } else {

        ASURA_ASSERT(false, "only valid for team games");
        return GetMaxPlayers() + uNumTeams - 1;
    }
}






















































// match: 0x010B1290
unsigned int Asura_Lobby::GetNumPartySlotsReserved() const
{
    unsigned int uSlotsTaken = 0;
    for (unsigned int uPlayer = 0; uPlayer < m_uNumPlayers; uPlayer++) {

        uSlotsTaken = GetPlayerByIndex(uPlayer).GetPartyReservedSlots() + uSlotsTaken;
    }
    return uSlotsTaken;
}
// match: 0x010B1330
unsigned int Asura_Lobby::GetNumFreeSlots() const
{

    unsigned int uSlotsTaken = GetNumPartySlotsReserved() + m_uNumPlayers;

    const unsigned int uMaxPlayers = GetMaxPlayers();
    ASURA_ASSERT(uMaxPlayers >= uSlotsTaken, "invalid num players/reserved slots");
    return uMaxPlayers > uSlotsTaken ? uMaxPlayers - uSlotsTaken : 0;
}
// match: 0x010B1430
void Asura_Lobby_Player::SetConnectionID(Asura_ReliableConnectionID xID)
{


    m_xData.m_xID = xID;
    m_bDataNew = xID.IsValid() && Asura_Lobby_System::IsHost();
}
// match: 0x010B1500
void Asura_Lobby_Player::Initialise(const Asura_Lobby_PlayerData *pxData)
{
    ASURA_ASSERT(pxData, "");

    Asura_Mem::Copy(&m_xData, pxData, sizeof(m_xData));
    m_xData.m_xID = pxData->m_xID;

    m_uConnectionTimeStamp = Asura_Timers::GetMSecsSinceStart();


    m_bLocalPlayer = !Asura_Lobby_System::IsHostingDedicatedServer() && Asura_NetworkUtilities::IsLocalPlayerID(GetPlayerID());

    if (Asura_Lobby_System::IsHost() && m_bLocalPlayer) {


        m_xData.m_eAllowedSlotType = ASURA_LOBBY_SLOT_PRIVATE;
    }

    API_Initialise();

    m_bDataChanged = false;
    m_bDataNew = Asura_Lobby_System::IsHost();
}
// match: 0x010B1710
void Asura_Lobby_Player::UpdateData(const Asura_Lobby_ClientStatusMsg *pxData)
{
    ASURA_ASSERT(pxData, "");

    ASURA_ASSERT(Asura_Lobby_System::IsHost(), "Should only be called on host");
    SetReadyStatus(pxData->IsReady());
    SetInGameStatus(pxData->IsInGame());
    SetRegistered(pxData->HasRegistered());
    SetChatData(pxData->GetChatData());
    SetProjectClientData(pxData->GetProjectClientData());
    SetHostScore(pxData->GetHostScore());


    if (pxData->GetRequestedTeam() != 4) {


        ASURA_ASSERT(!Asura_Lobby_System::IsUsingRankedLobbies(), "shouldn't allow players to choose their team in ranked games - ignoring request");
        if (!Asura_Lobby_System::IsUsingRankedLobbies() && Asura_Lobby_System::IsTeamChangeAllowed(pxData->GetRequestedTeam())) {

            SetTeam(pxData->GetRequestedTeam());
        }
    }
}
// match: 0x010B1CB0
void Asura_Lobby_Player::UpdateData(const Asura_Lobby_PlayerStatusMsg *pxData)
{
    ASURA_ASSERT(pxData, "");

    ASURA_ASSERT(!Asura_Lobby_System::IsHost(), "Should not be called on host");
    SetClientGuid(pxData->GetClientGuid());
    SetHasClientGuid(pxData->GetHasClientGuid());
    SetInGameStatus(pxData->GetInGameStatus());
    SetReadyStatus(pxData->GetReadyStatus());
    SetRegistered(pxData->HasRegistered());
    SetTeam(pxData->GetTeam());
    SetChatData(pxData->GetChatData());
    SetProjectClientData(pxData->GetProjectClientData());
    SetProjectServerData(pxData->GetProjectServerData());
    SetHostScore(pxData->GetHostScore());
    SetPartyReservedSlots(pxData->GetPartyReservedSlots());


    m_bDataChanged = false;
}
// match: 0x010B2200
void Asura_Lobby_Player::UpdateTimer()
{
    m_fTimer = m_fTimer - Asura_Timers::GetFrameTime();
}
// match: 0x010B2270
bool Asura_Lobby_Player::GetReadyStatus() const
{

    if (IsLocalPlayer()) {

        return Asura_Lobby_System::GetLocalPlayerReady();
    }

    return m_xData.m_bReady;
}
// match: 0x010B2320
bool Asura_Lobby_Player::IsBetterHost(const Asura_Lobby_Player *pxOther) const
{
    ASURA_ASSERT(pxOther, "No player to compare host score with");
    if (pxOther == NULL) { return false; }

    if (m_xData.m_cHostScore > pxOther->GetHostScore()) {

        return true;

    } else if (m_xData.m_cHostScore < pxOther->GetHostScore()) {

        return false;

    } else {

        return m_xData.m_xID < pxOther->GetID();
    }
}
// match: 0x010B2490
bool Asura_Lobby_Player::IsABestHost() const
{
    char cBestScore = SCHAR_MIN;
    for (unsigned int u = 0; u < m_xLobbyParent.GetNumPlayers(); u++) {

        if (m_xLobbyParent.GetPlayerByIndex(u).GetHostScore() >= cBestScore) {

            cBestScore = static_cast<char>(m_xLobbyParent.GetPlayerByIndex(u).GetHostScore());
        }
    }

    return GetHostScore() >= cBestScore;
}
// match: 0x010B2580
void Asura_Lobby_Player::SetTeam(unsigned char ucTeam)
{

    ASURA_ASSERT(ucTeam <= ASURA_LOBBY_MAX_TEAMS, "invalid team");
    const unsigned char ucOldTeam = m_xData.m_ucTeam;
    m_xData.m_ucTeam = ucTeam;

    if (ucOldTeam != ucTeam) {

        unsigned int uIndex = 0;
        if (m_xLobbyParent.FindPlayerIndex(GetID(), uIndex)) {

            m_xLobbyParent.RemovePlayerFromTeam(uIndex, ucOldTeam);
            m_xLobbyParent.AddPlayerToTeam(uIndex, ucTeam);

        } else {

            ASURA_ASSERT(false, "Couldn't change lobby players teams");
        }

        m_bDataChanged = true;
    }
}
// match: 0x010B2780
void Asura_Lobby_Player::SetProjectClientData(const void *pData)
{
    if (pData != NULL) {

        if (Asura_Mem::Compare(&m_xData.m_aucProjectClientData, pData, 16)) {

            Asura_Mem::Copy(&m_xData.m_aucProjectClientData, pData, 16);
            m_bDataChanged = true;
        }
    }
}
// match: 0x010B2830
void Asura_Lobby_Player::SetProjectServerData(const void *pData)
{
    if (pData != NULL) {

        if (Asura_Mem::Compare(&m_xData.m_aucProjectServerData, pData, 1)) {

            Asura_Mem::Copy(&m_xData.m_aucProjectServerData, pData, 1);
            m_bDataChanged = true;
        }
    }
}
// match: 0x010B28E0
void Asura_Lobby_Player::UpdateDebugOutput(unsigned int &uX, unsigned int &uY) const
{

    const Asura_Lobby *pxLobby = Asura_Lobby_System::GetLobby();

    Asura_StringBuffer<4> xSlotString;
    switch (GetAllowedSlotType()) {

        case ASURA_LOBBY_SLOT_PUBLIC: { xSlotString = "PUB"; break; }
        case ASURA_LOBBY_SLOT_PRIVATE: { xSlotString = "PRI"; break; }
        default: { xSlotString = "INV"; break; }
    }

    Asura_StringBuffer<256> xBuffer("%d-%s: %S, Team %d, GUID %s%d, %dms, HostScore %d%s%s%s%s%s", ASURA_FORMATSTRING,
                                    GetID().AsInt(),
                                    xSlotString.GetString(),
                                    GetName(),
                                    GetTeamIndex(),
                                    GetHasClientGuid() ? "+" : "-",
                                    GetClientGuid(),
                                    GetLatency(),
                                    GetHostScore(),
                                    IsLocalPlayer() ? ", Local" : "",
                                    pxLobby != NULL && GetID() == pxLobby->GetHostID() ? ", Host" : "",
                                    GetChatData().IsMicrophoneAttached() ? ", (mic)" : "",
                                    HasRegistered() ? ", (reg'd)" : "",

                                    GetInGameStatus() ? ", (InGame)" : "");


    if (GetTimer() != 0.0f) {

        Asura_StringBuffer<64> xTimerBuffer(" - %.2fs", ASURA_FORMATSTRING, GetTimer());
        xBuffer += xTimerBuffer.GetString();
    }

    if (GetChatData().GetMuteFlags().AsUInt() != 0) {

        Asura_StringBuffer<64> xMuteBuffer(" - Mute 0x%x", ASURA_FORMATSTRING, GetChatData().GetMuteFlags().AsUInt());
        xBuffer += xMuteBuffer.GetString();
    }

    if (s_bShowDebugOutputProjectData) {

        xBuffer += " - Client 0x";

        const unsigned char *pucData = static_cast<const unsigned char *>(GetProjectClientData());
        for (unsigned int u = 0; u < 16; u++) {

            Asura_StringBuffer<64> xTempBuffer("%02x", ASURA_FORMATSTRING, pucData[u]);
            xBuffer += xTempBuffer.GetString();
        }

        xBuffer += " - Server 0x";

        pucData = static_cast<const unsigned char *>(GetProjectServerData());
        for (unsigned int u = 0; u < 1; u++) {

            Asura_StringBuffer<64> xTempBuffer("%02x", ASURA_FORMATSTRING, pucData[u]);
            xBuffer += xTempBuffer.GetString();
        }
    }












    xBuffer.ReplaceAllChars('%', '_');
    Asura_DebugText::AddTextBlock(uX, uY++, 0xFFFFFFFF, 0, xBuffer.GetString());


}

// match: 0x010B2FA0
void Asura_Lobby_TeamsChangedMsg::Fill(Asura_Lobby *pxLobby)
{
    m_ucNumTeams = static_cast<unsigned char>(pxLobby->GetNumTeams());
    for (unsigned int u = 0; u < pxLobby->GetNumPlayers(); u++) {

        Asura_Lobby_Player &xPlayer = pxLobby->GetPlayerByIndex(u);
        m_axPlayerTeams[u].m_xPlayerID = xPlayer.GetID();
        m_axPlayerTeams[u].m_ucTeam = xPlayer.GetTeamIndex(); }

}
// match: 0x010B3070
void Asura_Lobby_TeamsChangedMsg::Apply(Asura_Lobby *pxLobby) const
{

    unsigned int uNumPlayersToChange = pxLobby->GetNumPlayers();


    pxLobby->SetNumTeams(m_ucNumTeams);
    for (unsigned int u = 0; u < pxLobby->GetNumPlayers(); u++) {

        if (m_axPlayerTeams[u].m_xPlayerID.IsValid()) {

            unsigned int uPlayerIndex = 0;
            if (pxLobby->FindPlayerIndex(m_axPlayerTeams[u].m_xPlayerID, uPlayerIndex)) {

                Asura_Lobby_Player &xPlayer = pxLobby->GetPlayerByIndex(uPlayerIndex);
                xPlayer.SetTeam(m_axPlayerTeams[u].m_ucTeam);


                uNumPlayersToChange--;
            }


        } else {

            break;
        }
    }

    ASURA_ASSERTF(uNumPlayersToChange == 0, "Could not change teams for all players (%d unchanged)", uNumPlayersToChange);
}
// match: 0x010B3250
unsigned __int64 Asura_Lobby_ListEntry::GetLobbyId() const
{
    return g_pxInstance->API_GetLobbyID(*this);
}
// match: 0x010B32C0
void Asura_Lobby_ListEntry::DoPlayerListAction() const
{
    g_pxInstance->API_DoPlayerListAction(*this);
}
// match: 0x010B3330
ASURA_LOBBY_NATTYPE Asura_Lobby_Player::GetNATType()
{
    if (m_eNATType == ASURA_LOBBY_NATTYPE_UNKNOWN) {

        m_eNATType = API_GetNATType();
    }

    return m_eNATType;
}
// match: 0x010B33C0
void Asura_Lobby_Player::SetNATType(ASURA_LOBBY_NATTYPE uNewNATType)
{
    m_eNATType = uNewNATType;
}
// match: 0x010B3410
void Asura_Lobby_ConnectData::Fill()
{

    Asura_PrintfToBfr(m_awcName, L"%s", 32, true, Asura_Lobby_System::GetLocalPlayerName());

    const Asura_Lobby *pxLobby = Asura_Lobby_System::GetLobby();
    ASURA_ASSERT(pxLobby, "");
    if (pxLobby != NULL) {

        m_cHostScore = pxLobby->GetHostScoreCalc().GetScore();
    }

    Asura_Mem::Copy(m_aucProjectClientData, Asura_Lobby_System::GetLocalPlayersProjectData(), 16);





























    m_ucPartyReservedSlots = 0;


    m_xChatData = Asura_Chat_System::GetLocalPlayersChatData();








    Asura_Mem::Copy(m_wszPassword, Asura_Lobby_System::GetPassword(), 32);
    Asura_Encrypt::TEA_Encrypt(m_wszPassword, 64, false);


    FillWithLocalPlayer();


    g_pxInstance->API_FillConnectData(*this);
}






// data: 0x01BCF31C
Asura_GameCompletionHistory *Asura_GameCompletionHistory::s_pxInstance = NULL;
// match: 0x010B3680
Asura_GameCompletionHistory::Asura_GameCompletionHistory()
    : m_bGetting(false), m_bWriting(false), m_bDataInitialised(false), m_bDataChanged(false)
{
    Asura_NetAPIManager::InstanceHelper::Set<Asura_GameCompletionHistory>(s_pxInstance, this);
}
// match: 0x010B39F0
Asura_GameCompletionHistory::~Asura_GameCompletionHistory()
{
    Asura_NetAPIManager::InstanceHelper::Clear<Asura_GameCompletionHistory>(s_pxInstance);
}
// match: 0x010B3A50
Asura_GameCompletionHistory &Asura_GameCompletionHistory::GetInstance()
{
    ASURA_ASSERT(s_pxInstance, "No instance to return, should be impossible");
    return *s_pxInstance;
}

// match: 0x010B3B00
ASURA_GAME_COMPLETION_RECORD Asura_GameCompletionHistory::GetIndex() const
{
    return Asura_Lobby_System::IsUsingRankedLobbies() ? ASURA_GAME_COMPLETION_RECORD_RANKED : ASURA_GAME_COMPLETION_RECORD_FRIENDLY;
}


// match: 0x010B3B60
float Asura_GameCompletionHistory::GetAdjustedCompletionRatio() const
{
    if (GetNumGamesCompleted() > GetNumGamesStarted()) {

        ASURA_ASSERT(0, "Invalid game completion data");
        return 0.5f;
    }

    const float fRatio = (GetNumGamesCompleted() + 0.5f) / (GetNumGamesStarted() + 1.0f);
    return fRatio;
}

// match: 0x010B3CA0
void Asura_GameCompletionHistory::Reset()
{
    for (unsigned int u = 0; u < 2; u++) {

        m_axRecord[u].m_uNumGamesCompleted = 0;
        m_axRecord[u].m_uNumGamesHosted = 0;
        m_axRecord[u].m_uNumGamesStarted = 0;
    }
    m_bDataChanged = true;
}
