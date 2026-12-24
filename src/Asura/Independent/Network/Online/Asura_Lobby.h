#pragma once

#include "Collections/Deprecated/Asura_FixedArray.h"
#include "Core/Asura_ClassFactory.h"
#include "Core/Asura_Timers.h"
#include "Network/Asura_Network.h"
#include "Network/Asura_NetworkUtilities.h"
#include "Network/Asura_Platform_NetSocket.h"
#include "Network/Asura_ReliableSocket.h"
#include "Network/Online/Asura_Chat.h"

template <typename T> class Asura_AbstractClassFactory;
class Asura_Lobby;
class Asura_Lobby_ClientStatusMsg;
class Asura_Lobby_ConnectData;
class Asura_Lobby_GameConnectData;
class Asura_Lobby_ListEntry;
class Asura_Lobby_LobbyData;
class Asura_Lobby_Player;
class Asura_Lobby_PlayerData;
class Asura_Lobby_SearchCriterion;
class Asura_Lobby_ServerBlacklist;
class Asura_Lobby_Team;
// guess: ASURA_GAME_COMPLETION_RECORD: read by 70 modules; narrowest common header (70 readers)
// pdbx: 0x9CE6, 4 bytes
enum ASURA_GAME_COMPLETION_RECORD {
    ASURA_GAME_COMPLETION_RECORD_RANKED = 0,
    ASURA_GAME_COMPLETION_RECORD_FRIENDLY = 1,
    ASURA_NUM_GAME_COMPLETION_RECORDS = 2,
};

// guess: ASURA_LOBBY_CLIENT_MIGRATIONSTATE: read by 70 modules; narrowest common header (70 readers)
// pdbx: 0xA118, 4 bytes
enum ASURA_LOBBY_CLIENT_MIGRATIONSTATE {
    ASURA_LOBBY_CLIENT_MIGRATIONSTATE_NONE = 0,
    ASURA_LOBBY_CLIENT_MIGRATIONSTATE_DISCONNECTING = 1,
    ASURA_LOBBY_CLIENT_MIGRATIONSTATE_FINDHOST = 2,
    ASURA_LOBBY_CLIENT_MIGRATIONSTATE_CONNECTING = 3,
};

// guess: ASURA_LOBBY_EVENT: read by 70 modules; narrowest common header (70 readers)
// pdbx: 0xA014, 4 bytes
enum ASURA_LOBBY_EVENT {
    ASURA_LOBBY_EVENT_CHANGE_STATE = 0,
    ASURA_LOBBY_EVENT_CHANGE_GAMESTATE = 1,
    ASURA_LOBBY_EVENT_CHANGE_SEARCHSTATE = 2,
    ASURA_LOBBY_EVENT_PLAYER_JOINED = 3,
    ASURA_LOBBY_EVENT_PLAYER_LEFT = 4,
    ASURA_LOBBY_EVENT_CHANGE_NUMPLAYERSAWAITED = 5,
};

// guess: ASURA_LOBBY_GAMESTATE: read by 70 modules; narrowest common header (70 readers)
// pdbx: 0x9CE4, 4 bytes
enum ASURA_LOBBY_GAMESTATE {
    ASURA_LOBBY_GAMESTATE_INVALID = 0,
    ASURA_LOBBY_GAMESTATE_MIGRATION = 1,
    ASURA_LOBBY_GAMESTATE_MIGRATION_TEST = 2,
    ASURA_LOBBY_GAMESTATE_REGISTERING = 3,
    ASURA_LOBBY_GAMESTATE_INITIALISING = 4,
    ASURA_LOBBY_GAMESTATE_STARTING = 5,
    ASURA_LOBBY_GAMESTATE_PLAYING = 6,
    ASURA_LOBBY_GAMESTATE_ENDING = 7,
    ASURA_LOBBY_GAMESTATE_MIGRATING_GAME = 8,
};

// guess: ASURA_LOBBY_GAME_COMPLETION_STATUS: read by 70 modules; narrowest common header (70 readers)
// pdbx: 0x9CE8, 4 bytes
enum ASURA_LOBBY_GAME_COMPLETION_STATUS {
    ASURA_LOBBY_GAME_COMPLETION_UNSET = -1,
    ASURA_LOBBY_GAME_COMPLETED = 0,
    ASURA_LOBBY_GAME_NOT_COMPLETED = 1,
};

// guess: ASURA_LOBBY_HOST_MIGRATIONSTATE: read by 70 modules; narrowest common header (70 readers)
// pdbx: 0xA114, 4 bytes
enum ASURA_LOBBY_HOST_MIGRATIONSTATE {
    ASURA_LOBBY_HOST_MIGRATIONSTATE_NONE = 0,
    ASURA_LOBBY_HOST_MIGRATIONSTATE_STARTING = 1,
    ASURA_LOBBY_HOST_MIGRATIONSTATE_STOPPING = 2,
};

// guess: ASURA_LOBBY_NATTYPE: read by 70 modules; narrowest common header (70 readers)
// pdbx: 0x9CEE, 4 bytes
enum ASURA_LOBBY_NATTYPE {
    ASURA_LOBBY_NATTYPE_UNKNOWN = 0,
    ASURA_LOBBY_NATTYPE_OPEN = 1,
    ASURA_LOBBY_NATTYPE_MODERATE = 2,
    ASURA_LOBBY_NATTYPE_STRICT = 3,
    ASURA_LOBBY_NATTYPE_NUM_TYPES = 4,
};

// guess: ASURA_LOBBY_SEARCH: read by 70 modules; narrowest common header (70 readers)
// pdbx: 0xA096, 4 bytes
enum ASURA_LOBBY_SEARCH {
    ASURA_LOBBY_SEARCH_P2PLOBBY = 0,
    ASURA_LOBBY_SEARCH_DEDICATED_SERVER_LAN = 1,
    ASURA_LOBBY_SEARCH_DEDICATED_SERVER_INTERNET = 2,
};

// guess: ASURA_LOBBY_SEARCHSTATE: read by 70 modules; narrowest common header (70 readers)
// pdbx: 0xA0C0, 4 bytes
enum ASURA_LOBBY_SEARCHSTATE {
    ASURA_LOBBY_SEARCHSTATE_NOT_SEARCHING = 0,
    ASURA_LOBBY_SEARCHSTATE_SEARCHING = 1,
    ASURA_LOBBY_SEARCHSTATE_GETTING_PINGS = 2,
    ASURA_LOBBY_SEARCHSTATE_SEARCH_COMPLETE = 3,
};

// guess: ASURA_LOBBY_SEARCH_OPERATOR: read by 70 modules; narrowest common header (70 readers)
// pdbx: 0x9CEA, 4 bytes
enum ASURA_LOBBY_SEARCH_OPERATOR {
    ASURA_LOBBY_SEARCH_OPERATOR_EQ = 0,
    ASURA_LOBBY_SEARCH_OPERATOR_GE = 1,
    ASURA_LOBBY_SEARCH_OPERATOR_LE = 2,
    ASURA_LOBBY_SEARCH_OPERATOR_NE = 3,
};

// guess: ASURA_LOBBY_SLOT_TYPE: read by 70 modules; narrowest common header (70 readers)
// pdbx: 0x9CEC, 4 bytes
enum ASURA_LOBBY_SLOT_TYPE {
    ASURA_LOBBY_SLOT_INVALID = -1,
    ASURA_LOBBY_SLOT_PRIVATE = 0,
    ASURA_LOBBY_SLOT_PUBLIC = 1,
};
// guess: ASURA_LOBBY_STATE: read by 70 modules; narrowest common header (70 readers)
// pdbx: 0x9CDC, 4 bytes
enum ASURA_LOBBY_STATE {
    ASURA_LOBBY_STATE_INVALID = 0,
    ASURA_LOBBY_STATE_CREATING = 1,
    ASURA_LOBBY_STATE_PRE_GAME = 2,
    ASURA_LOBBY_STATE_JOINING_WAIT_FOR_PASSWORD = 3,
    ASURA_LOBBY_STATE_JOINING_PLATFORM_EARLY_INIT = 4,
    ASURA_LOBBY_STATE_JOINING_WAIT_FOR_CONNECTION = 5,
    ASURA_LOBBY_STATE_JOINING_PLATFORM_LATE_INIT = 6,
    ASURA_LOBBY_STATE_MIGRATING_DEADHOST = 7,
    ASURA_LOBBY_STATE_MIGRATING_PREGAME = 8,
    ASURA_LOBBY_STATE_MIGRATING_TEST = 9,
    ASURA_LOBBY_STATE_MIGRATING_GAME = 10,
    ASURA_LOBBY_STATE_WAITING_FOR_PLAYERS = 11,
    ASURA_LOBBY_STATE_REGISTERING = 12,
    ASURA_LOBBY_STATE_INITIALISING_GAME_CONNECTION = 13,
    ASURA_LOBBY_STATE_STARTING_GAME = 14,
    ASURA_LOBBY_STATE_PLAYING_GAME = 15,
    ASURA_LOBBY_STATE_ENDING_GAME = 16,
    ASURA_LOBBY_STATE_POST_GAME = 17,
    ASURA_LOBBY_STATE_RETURNING_TO_LOBBY = 18,
    ASURA_LOBBY_STATE_TERMINATING = 19,
};
// pdbx: 0xA001, 52 bytes
class Asura_Lobby_Attributes {
public:
    Asura_Lobby_Attributes();
    // match: 0x016662E0
    void SetIntAttribute(unsigned int uAttributeIndex, int iData) { m_aiAttributes[uAttributeIndex] = iData; }
    // match: 0x010C6B70
    int GetIntAttribute(unsigned int uAttributeIndex) const { return m_aiAttributes[uAttributeIndex]; }
    void SetBinaryData(const void *pData);
    // match: 0x016620F0
    const void *GetBinaryData() const { return m_aucAttributeData; }
    void Project_ChangeByteOrder();
    // match: 0x010AFD90
    bool operator==(const Asura_Lobby_Attributes &xAttributes) const { return Asura_Mem::Compare(m_aiAttributes, xAttributes.m_aiAttributes, 20) == 0 && Asura_Mem::Compare(m_aucAttributeData, xAttributes.m_aucAttributeData, 32) == 0; }
    // match: 0x010AFD20
    bool operator!=(const Asura_Lobby_Attributes &xAttributes) const { return !(*this == xAttributes); }
private:
    /* 0x0000 */ Asura_FixedArray<int,5> m_aiAttributes;
    /* 0x0014 */ unsigned char m_aucAttributeData[32];
};

// vtable: 0x0198F45C
class Asura_GameCompletionHistory {
public:
    class GameCompletionRecord {
    public:
        // match: 0x010B3870
        GameCompletionRecord() { Reset(); }
        // match: 0x010B38D0
        void Reset() { m_uNumGamesHosted = m_uNumGamesStarted = m_uNumGamesCompleted = 0; }
        /* 0x0000 */ unsigned int m_uNumGamesHosted;
        /* 0x0004 */ unsigned int m_uNumGamesStarted;
        /* 0x0008 */ unsigned int m_uNumGamesCompleted;
    };
    typedef Asura_AbstractClassFactory<Asura_GameCompletionHistory> ClassFactory;
    virtual unsigned int GetClassHash() const = 0; // vtable +0x00
    // match: 0x010B3730
    virtual Asura_GameCompletionHistory *Duplicate() const { Asura_GameCompletionHistory *pxNewClass; if (Asura_GameCompletionHistory::GetClassFactory().Create(*this, pxNewClass, true)) { return pxNewClass; } else { return NULL; } } // vtable +0x04
    // match: 0x010B37F0
    static Asura_AbstractClassFactory<Asura_GameCompletionHistory> &GetClassFactory() { static Asura_AbstractClassFactory<Asura_GameCompletionHistory> xClassFactory; return xClassFactory; }
    virtual ~Asura_GameCompletionHistory(); // vtable +0x08
    static Asura_GameCompletionHistory &GetInstance();
    void Reset();
    float GetAdjustedCompletionRatio() const;
    // match: 0x0109CD10
    unsigned int GetNumGamesHosted() const { return GetRecord().m_uNumGamesHosted; }
    // match: 0x0109CD70
    unsigned int GetNumGamesStarted() const { return GetRecord().m_uNumGamesStarted; }
    // match: 0x0109CDD0
    unsigned int GetNumGamesCompleted() const { return GetRecord().m_uNumGamesCompleted; }
    // match: 0x010A4A30
    void IncrementNumGamesHosted() { GetRecord().m_uNumGamesHosted++; m_bDataChanged = true; }
    // match: 0x010A4AB0
    void IncrementNumGamesStarted() { GetRecord().m_uNumGamesStarted++; m_bDataChanged = true; }
    // match: 0x010AA400
    void IncrementNumGamesCompleted() { GetRecord().m_uNumGamesCompleted++; m_bDataChanged = true; }
    // match: 0x010990A0
    bool IsDataInitialised() const { return m_bDataInitialised; }
    bool HasDataChanged() const;
    bool IsGettingData() const;
    bool IsWritingData() const;
    // match: 0x0104D510
    void GetData_Start() { API_GetData_Start(); }
    // match: 0x0104D5F0
    bool GetData_Update() { return API_GetData_Update(); }
    // match: 0x0109E6F0
    void WriteData_Start() { API_WriteData_Start(); }
    // match: 0x0109E750
    bool WriteData_Update() { return API_WriteData_Update(); }
protected:
    Asura_GameCompletionHistory();
    virtual void API_GetData_Start() = 0; // vtable +0x0C
    virtual bool API_GetData_Update() = 0; // vtable +0x10
    virtual void API_WriteData_Start() = 0; // vtable +0x14
    virtual bool API_WriteData_Update() = 0; // vtable +0x18
public:
protected:
    // match: 0x0109CE30
    const Asura_GameCompletionHistory::GameCompletionRecord &GetRecord() const { return m_axRecord[GetIndex()]; }
    // match: 0x010A4B30
    Asura_GameCompletionHistory::GameCompletionRecord &GetRecord() { return m_axRecord[GetIndex()]; }
    ASURA_GAME_COMPLETION_RECORD GetIndex() const;
    /* 0x0004 */ Asura_GameCompletionHistory::GameCompletionRecord m_axRecord[2];
    /* 0x001C */ bool m_bGetting;
    /* 0x001D */ bool m_bWriting;
    /* 0x001E */ bool m_bDataInitialised;
    /* 0x001F */ bool m_bDataChanged;
    static Asura_GameCompletionHistory *s_pxInstance;
};

// vtable: 0x0198A020
class Asura_Lobby_HostScoreCalculator_Item {
public:
    // match: 0x01098D50
    virtual ~Asura_Lobby_HostScoreCalculator_Item() {} // vtable +0x00
    virtual float CalculateScore() = 0; // vtable +0x04
    // match: 0x01098C10
    virtual bool HasScoreChanged() { return false; } // vtable +0x08
    // match: 0x01098CA0
    virtual void UpdateDebugOutput(unsigned int &uX, unsigned int &uY) {} // vtable +0x0C
protected:
    // match: 0x01098C50
    Asura_Lobby_HostScoreCalculator_Item() {}
};

// vtable: 0x01989EE4
class Asura_Lobby_HostScoreCalculator {
public:
    Asura_Lobby_HostScoreCalculator(Asura_Lobby_HostScoreCalculator_Item **ppxItems);
    Asura_Lobby_HostScoreCalculator(Asura_Lobby_HostScoreCalculator_Item **ppxItems, float fZ0, float fZ1, float fBands);
    // match: 0x01098320
    virtual ~Asura_Lobby_HostScoreCalculator() {} // vtable +0x00
    bool Update();
    // match: 0x010A24B0
    char GetScore() const { return m_cScore; }
    void UpdateDebugOutput(unsigned int &uX, unsigned int &uY) const;
private:
    bool AddItems(Asura_Lobby_HostScoreCalculator_Item **ppxItems);
    void CalculateScore();
    /* 0x0004 */ Asura_Lobby_HostScoreCalculator_Item *m_apxItems[3];
    /* 0x0010 */ char m_cScore;
    /* 0x0011 */ unsigned char m_ucNumItems;
    /* 0x0012 */ bool m_bItemsChanged;
    /* 0x0014 */ float m_fDebugScore;
    /* 0x0018 */ const float m_fZ0;
    /* 0x001C */ const float m_fZ1;
    /* 0x0020 */ const float m_fBands;
};

// vtable: 0x0198A308
class Asura_Lobby_System {
public:
    typedef Asura_AbstractClassFactory<Asura_Lobby_System> ClassFactory;
    virtual unsigned int GetClassHash() const = 0; // vtable +0x00
    // match: 0x0109A680
    virtual Asura_Lobby_System *Duplicate() const { Asura_Lobby_System *pxNewClass; if (Asura_Lobby_System::GetClassFactory().Create(*this, pxNewClass, true)) { return pxNewClass; } else { return NULL; } } // vtable +0x04
    // match: 0x0109A740
    static Asura_AbstractClassFactory<Asura_Lobby_System> &GetClassFactory() { static Asura_AbstractClassFactory<Asura_Lobby_System> xClassFactory; return xClassFactory; }
    typedef int (__cdecl *SearchResultComparator)(const Asura_Lobby_ListEntry &, const Asura_Lobby_ListEntry &);
    typedef bool (__cdecl *ServerMessageCallback)(const Asura_ReliableConnectionID &, unsigned short, unsigned short, const char *);
    typedef bool (__cdecl *ClientMessageCallback)(unsigned short, unsigned short, const char *);
    virtual ~Asura_Lobby_System(); // vtable +0x08
    static void Initialise();
    static void AddConsoleCmdsAndVars();
    static void Update();
    static void Shutdown();
    static bool IsHost();
    static bool IsMigrating();
    static bool IsMigratingGame();
    static bool IsCreating();
    static bool IsJoining();
    static bool IsConnected();
    static bool IsWaitingForPassword();
    static bool IsEndingGame();
    static bool IsStartingGame();
    // match: 0x01036D00
    static bool IsInitialised() { return s_bInitialised; }
    // match: 0x01665E60
    static bool IsInvitationPending() { return s_bInvitationPending; }
    // match: 0x0166A210
    static bool WasInvitedToGame() { return s_bInvitedToGame; }
    static bool IsPlayingOnline();
    static void CreateLobby(unsigned int uMaxPlayers, unsigned int uPrivateSlots, unsigned char ucNumTeams, const Asura_Lobby_Attributes &xAttributes);
    static void SetLobbySearchType(ASURA_LOBBY_SEARCH eType);
    static void SearchForLobby(Asura_Lobby_SearchCriterion *pxSearchCriteria, unsigned int uNumSearchCriteria);
    static void CancelSearch();
    static void JoinLobby(unsigned int uIndexOfSearchResult, bool bIndexIsSorted);
    static bool LeaveLobby(int iNetworkDisconnectionReason);
    static bool CanStartGame();
    static void StartGame();
    static void EndGame();
    static void LeavePostGameState(bool bStartNextGameImmediately);
    static void RemovePlayer(unsigned int uPlayerIndex, int iNetworkDisconnectionReason);
    static void RemoveLocalPlayer();
    static bool ChangeMaxPlayers(unsigned int uMaxPlayers);
    static bool IsReadyToJoinGame();
    static bool IsReadyToLoadGame();
    // match: 0x01660E80
    static float GetStateTime() { return s_fStateTime; }
    static const char *GetStateDebugText(ASURA_LOBBY_STATE *peState);
    static bool IsStableState(const ASURA_LOBBY_STATE *peState);
    static const char *GetMessageDebugText(unsigned int uMsgID);
    static void CompletedGame(bool bCompleted);
    static bool IsGameCompleted();
    static void SetAutomatching(bool bAutomatching);
    static bool IsAutomatching();
    static void SetNumPlayersBeingWaitedFor(unsigned int uNumPlayers);
    static unsigned int GetNumPlayersBeingWaitedFor();
    static unsigned int GetNumSearchResults() { return s_uNumSearchResults; } // match: 0x010B9E90
    static const Asura_Lobby_ListEntry &GetSearchResultByIndex(unsigned int uIndex, bool bIndexIsSorted);
    static void SetProjectSearchResultComparator(int (__cdecl *pfnComparator)(const Asura_Lobby_ListEntry &, const Asura_Lobby_ListEntry &));
    static bool GetUnsortedSearchResultIndex(unsigned int &uIndex);
    static void ResetSortedSearchResults();
    static void ResortSearchResults();
    static bool IsMigrationEnabled();
    static void InitialiseHostMigration(Asura_Lobby_HostScoreCalculator_Item *&pxItems);
    static void SetupHostMigration(bool bMigrateOnDeadHost, bool bMigrateOnDeadHostInGame, bool bMigrateOnGameStart, bool bMigrateGame);
    static void ShutdownHostMigration();
    static bool CanMigrateOnDeadHost();
    // match: 0x010ACB50
    static bool GetMigrateOnDeadHostInGame() { return s_bMigrateOnDeadHostInGame && !IsConnectedToDedicatedServer(); }
    // match: 0x010ACBD0
    static bool GetMigrateOnDeadHost() { return s_bMigrateOnDeadHost && !IsConnectedToDedicatedServer(); }
    static bool GetMigrateOnGameStart();
    // match: 0x0109C180
    static bool GetMigrateGame() { return s_bMigrateGame && !IsConnectedToDedicatedServer(); }
    static void ServerMessageHandler(const Asura_ReliableConnectionID &xID, unsigned short usMsgID, unsigned short usMsgBodySize, const char *pcMsgBody);
    static void ClientMessageHandler(unsigned short usMsgID, unsigned short usMsgBodySize, const char *pcMsgBody);
    static void SendInitialMessage(const Asura_ReliableConnectionID &xID);
    static void PlayerLeft(const Asura_ReliableConnectionID &xID, ASURA_RELIABLE_SOCKET_DISCONNECT_REASON eReason);
    static int PlayerJoined(const Asura_ReliableConnectionID &xID, unsigned short usMsgSize, const char *pcMsgBody);
    static void ClientDisconnected(ASURA_RELIABLE_SOCKET_DISCONNECT_REASON eReason);
    static ASURA_LOBBY_GAMESTATE GetGameState();
    // match: 0x010370E0
    static ASURA_LOBBY_STATE GetState() { return s_eLobbyState; }
    static ASURA_LOBBY_SEARCHSTATE GetSearchState() { return s_eSearchState; } // match: 0x010B9ED0
    // match: 0x0109E270
    static int GetErrorCode() { return s_iNetworkDisconnectReason; }
    static void ClearErrorCode();
    // match: 0x010B35C0
    static const wchar_t *GetLocalPlayerName() { return s_awcLocalPlayerName; }
    static void GetDefaultLocalPlayerName(wchar_t *wszBuffer, unsigned int uBufferLen);
    // match: 0x010B22E0
    static bool GetLocalPlayerReady() { return s_bLocalPlayerReady; }
    static void ClearLocalPlayerReady();
    static bool HasGameFinished();
    static void SetLocalPlayerSkill(int);
    // match: 0x010AAF20
    static int GetLocalPlayerSkill() { return s_iLocalPlayerSkill; }
    static int GetPlayerSkillForMatchmaking();
    // match: 0x010B3600
    static const unsigned char *GetLocalPlayersProjectData() { return s_aucProjectClientData; }
    static void SetLocalPlayerGuid(unsigned int uGuid);
    static unsigned int GetPlayerGuid(const Asura_Lobby_GameConnectData &xConnectData);
    static void SetPlayerGuid(const Asura_Lobby_GameConnectData &xConnectData, unsigned int uGuid);
    static bool PlayerIsInLobby(const Asura_Lobby_GameConnectData &xConnectData);
    static unsigned int FindHighestPlayerGuid();
    static unsigned int FindLocalPlayerGuid();
    // match: 0x01037120
    static const Asura_Lobby *GetLobby() { return s_pxLobby; }
    static void SetPlayerLatencyByGuid(unsigned int uClientGuid, short sLatency);
    static void RebalanceTeams();
    static void SetPlayerTeamByGuid(unsigned int uClientGuid, unsigned char ucTeam);
    static void SetLocalPlayersRequestedTeam(unsigned char ucTeam);
    static unsigned char GetLocalPlayersRequestedTeam();
    // match: 0x010B1970
    static bool IsTeamChangeAllowed(unsigned char ucNewTeam) { return Project_IsTeamChangeAllowed(ucNewTeam); }
    static void SetTeamName(unsigned char ucTeam, const wchar_t *wszName);
    static void SetLocalPlayersProjectData(const void *pData);
    static void SetPlayersProjectServerData(const void *pData, unsigned int uPlayerIndex);
    // match: 0x010AB2F0
    static bool IsForcingTeamBalancingPreGame() { return s_bForceTeamBalancingPreGame; }
    // match: 0x010AB330
    static bool IsForcingTeamBalancingInGame() { return s_bForceTeamBalancingInGame; }
    // match: 0x01669750
    static void SetForceTeamBalancingPreGame(bool bForce) { s_bForceTeamBalancingPreGame = bForce; }
    static void SetForceTeamBalancingInGame(bool);
    static bool ChangeNumberOfTeams(unsigned char ucNumTeams);
    static void SetUseRankedLobbies(bool bUseRankedLobbies);
    // match: 0x01037160
    static bool IsUsingRankedLobbies() { return s_bUseRankedLobbies; }
    static void SetAllowJoinInProgress(bool bAllowJoinInProgress);
    static bool GetAllowJoinInProgress();
    // match: 0x0109C200
    static bool IsJoiningGameInProgress() { return s_bJoiningGameInProgress; }
    static bool IsGameInProgress();
    // match: 0x016600A0
    static void SetAllowReturnToLobbyAfterGame(bool bAllowReturnToLobbyAfterGame) { s_bAllowReturnToLobbyAfterGame = bAllowReturnToLobbyAfterGame; }
    // match: 0x016566C0
    static bool GetAllowReturnToLobbyAfterGame() { return s_bAllowReturnToLobbyAfterGame; }
    // match: 0x014F1F10
    static void SetDontReturnToLobbyOnce(bool bDontReturnToLobbyOnce) { s_bDontReturnToLobbyOnce = bDontReturnToLobbyOnce; }
    static bool GetDontReturnToLobbyOnce();
    static void SetNeedUDPConnection(bool);
    static void SetLobbyAttributes(const Asura_Lobby_Attributes &xAttributes);
    // match: 0x01666080
    static const char *GetGameAddress() { return s_bPlatformInitialisingGameConnectionDone ? s_acGameAddress : NULL; }
    static Asura_ReliableSocket_Listener *GetHostSocket();
    static Asura_ReliableSocket_Client *GetClientSocket();
    // match: 0x010C5C90
    static void SetTCPListenPort(unsigned short uListenTCPPort) { s_uListenTCPPort = uListenTCPPort; }
    static unsigned short GetTCPListenPort();
    static unsigned short GetBoundTCPPort();
    static unsigned int GetNumPlayers();
    static const Asura_Lobby_Player *GetPlayerByIndex(unsigned int uIndex);
    static const Asura_Lobby_Player *FindLocalPlayer();
    static unsigned int GetNumTeams();
    // match: 0x010AF5E0
    static unsigned int GetSizeOfLargestParty() { return s_ucLargestPartySize; }
    static unsigned __int64 GetCurrentLobbyId();
    static void SetInvitation(const Asura_Lobby_ListEntry &xInvitationDetails);
    static unsigned int GetPrivateSlotPassword();
    static void ChatLocalPlayerDataChangedCallback(unsigned int uDataFlags);
    static bool SendTextChatData(void *pData, unsigned short uDataSize);
    static void SetMOTD(const wchar_t *wszMessage, unsigned char ucChannel);
    static const wchar_t *GetMOTD();
    static void SetServerBlacklistSize(unsigned int uSize);


















































































































































































    // match: 0x014E9140
    static void SetIsHostingDedicatedServer(bool bIsDedicated) { s_bIsHostingDedicatedServer = bIsDedicated; }
    // match: 0x0108E020
    static bool IsHostingDedicatedServer() { return s_bIsHostingDedicatedServer; }
    // match: 0x0109C240
    static bool IsConnectedToDedicatedServer() { return s_bConnectedToDedicatedServer; }
    static bool SetPassword(const wchar_t *wszPassword);
    // match: 0x0109C280
    static const wchar_t *GetPassword() { return s_wszPassword; }
    // match: 0x0109C2C0
    static bool HasPassword() { return s_wszPassword[0] != 0; }
    static void SetProjectCallback(void (__cdecl *pfnCallback)(ASURA_LOBBY_EVENT, const void *));
    static void (__cdecl *GetProjectCallback())(ASURA_LOBBY_EVENT, const void *);
    static void SetProjectServerMessageHandler(bool (__cdecl *pfnHandler)(const Asura_ReliableConnectionID &, unsigned short, unsigned short, const char *));
    static void SetProjectClientMessageHandler(bool (__cdecl *pfnHandler)(unsigned short, unsigned short, const char *));
    static bool SendProjectMessage(int iMessageID, const void *pData, unsigned int uDataSize);
    static bool InviteFriends();
    static bool CanInviteFriends();
protected:
    Asura_Lobby_System();
    virtual void API_Initialise() = 0; // vtable +0x0C
    virtual void API_Shutdown() = 0; // vtable +0x10
    virtual void API_Terminate() = 0; // vtable +0x14
    virtual void API_Update() = 0; // vtable +0x18
    virtual Asura_Lobby *API_AllocateLobby(unsigned int, unsigned int, const Asura_Lobby_Attributes &, Asura_Lobby_HostScoreCalculator_Item **, bool) = 0; // vtable +0x1C
    virtual void API_CreateLobby(bool) = 0; // vtable +0x20
    virtual bool API_UpdateLobbyCreation() = 0; // vtable +0x24
    virtual bool API_UpdateSessionRegistration() = 0; // vtable +0x28
    virtual bool API_UpdateStartingSession() = 0; // vtable +0x2C
    virtual bool API_UpdateEndingSession() = 0; // vtable +0x30
    virtual bool API_UpdateTerminating() = 0; // vtable +0x34
    virtual void API_EndGame() = 0; // vtable +0x38
    virtual void API_BeginSearch(const ASURA_LOBBY_SEARCH) = 0; // vtable +0x3C
    virtual void API_CancelSearch() = 0; // vtable +0x40
    virtual bool API_SearchHasFinished() = 0; // vtable +0x44
    virtual bool API_UpdateGetPings() = 0; // vtable +0x48
    virtual void API_GetDefaultLocalPlayerName(wchar_t *, unsigned int) = 0; // vtable +0x4C
    virtual bool API_IsPlayingOnline() = 0; // vtable +0x50
    virtual bool API_PrepareToJoinLobby(unsigned int, Asura_NetAddress &, Asura_NetPort &, int &) = 0; // vtable +0x54
    virtual void API_DoPlayerListAction(unsigned int) = 0; // vtable +0x5C
public:
    virtual void API_DoPlayerListAction(const Asura_Lobby_ListEntry &) const = 0; // vtable +0x58
protected:
    virtual bool API_InviteFriends() = 0; // vtable +0x60
    virtual bool API_UpdateInitialisingGameConnection() = 0; // vtable +0x64
    virtual bool API_GetMigrationAddress(Asura_NetAddress &, Asura_NetPort &) = 0; // vtable +0x68
    virtual void API_ServerStartMigration(bool) = 0; // vtable +0x6C
    virtual bool API_ServerEndMigration() = 0; // vtable +0x70
    virtual bool API_ClientEndMigration() = 0; // vtable +0x74
    virtual void API_UpdateDebugOutput(unsigned int &, unsigned int &) = 0; // vtable +0x78
    virtual bool API_ClientMessageHandler(unsigned short, unsigned short, const char *) = 0; // vtable +0x7C
    virtual bool API_ServerMessageHandler(const Asura_ReliableConnectionID &, unsigned short, unsigned short, const char *) = 0; // vtable +0x80
    virtual bool API_GetPrivateSlotPassword(unsigned int &) = 0; // vtable +0x84
    virtual void API_SetAllowJoinInProgress(const bool) = 0; // vtable +0x88
    virtual unsigned __int64 API_GetCurrentLobbyId() = 0; // vtable +0x8C
    virtual bool API_ReturnToLobby() = 0; // vtable +0x90
    virtual bool API_JoinLobbyFromCommandLine(const wchar_t *) = 0; // vtable +0x94
    virtual const char *API_GetMessageDebugText(unsigned int) = 0; // vtable +0x98
public:
    virtual void API_FillConnectData(Asura_Lobby_ConnectData &) = 0; // vtable +0x9C
    virtual unsigned __int64 API_GetLobbyID(const Asura_Lobby_ListEntry &) const = 0; // vtable +0xA0
protected:
    static void SetInstance(Asura_Lobby_System *pxInstance);
    static Asura_Lobby_System *GetInstance();
    static void UpdateDebugOutput();
    static void ChangeState(ASURA_LOBBY_STATE eNewState);
    static void Terminate(int iNetworkDisconnectionReason);
    static void EnterState_Creating();
    static void EnterState_PreGame();
    static void EnterState_Joining_WaitForPassword();
    static void EnterState_Joining_PlatformEarlyInit();
    static void EnterState_Joining_WaitForConnection();
    static void EnterState_Joining_PlatformLateInit();
    static void EnterState_Migrating();
    static void EnterState_MigratingGame();
    static void EnterState_WaitingForPlayers();
    static void EnterState_Registering();
    static void EnterState_InitialisingGameConnection();
    static void EnterState_StartingGame();
    static void EnterState_PlayingGame();
    static void EnterState_EndingGame();
    static void EnterState_PostGame();
    static void EnterState_ReturningToLobby();
    static void EnterState_Terminating();
    static void ExecuteState_Creating();
    static void ExecuteState_PreGame();
    static void ExecuteState_Joining_WaitForPassword();
    static void ExecuteState_Joining_PlatformEarlyInit();
    static void ExecuteState_Joining_WaitForConnection();
    static void ExecuteState_Joining_PlatformLateInit();
    static void ExecuteState_Migrating();
    static void ExecuteState_MigratingGame();
    static void ExecuteState_WaitingForPlayers();
    static void ExecuteState_Registering();
    static void ExecuteState_InitialisingGameConnection();
    static void ExecuteState_StartingGame();
    static void ExecuteState_PlayingGame();
    static void ExecuteState_EndingGame();
    static void ExecuteState_PostGame();
    static void ExecuteState_ReturningToLobby();
    static void ExecuteState_Terminating();
    static void ExitState_Terminating();
    static void ExitState_PreGame();
    static void ExitState_Migrating();
    static void ChangeSearchState(ASURA_LOBBY_SEARCHSTATE eNewState);
    static void EnterSearchState_Searching();
    static void ExecuteSearchState_Searching();
    static void EnterSearchState_GettingPings();
    static void ExecuteSearchState_GettingPings();
    static void ChangeHostMigrationState(ASURA_LOBBY_HOST_MIGRATIONSTATE eNewState);
    static void EnterHostMigrationState_Stopping();
    static void EnterHostMigrationState_Starting();
    static void ExecuteHostMigrationState_Stopping();
    static void ExecuteHostMigrationState_Starting();
    static void ChangeClientMigrationState(ASURA_LOBBY_CLIENT_MIGRATIONSTATE eNewState);
    static void EnterClientMigrationState_Connecting();
    static void EnterClientMigrationState_Disconnecting();
    static void ExecuteClientMigrationState_Disconnecting();
    static void ExecuteClientMigrationState_FindHost();
    static void ExecuteClientMigrationState_Connecting();
    // match: 0x010A24F0
    static void SetLocalPlayerDataChanged() { s_bLocalPlayerDataChanged = true; }
    static bool SetupHostPort();
    static void UpdateNetworkConnection();
    static void UpdateLobby();
    static void ProcessStatusUpdate(const Asura_Lobby_LobbyData *pxLobbyData);
    static void GenerateDataUpdates();
    static void SendClientUpdateToServer();
    static void ProcessClientStatus(Asura_ReliableConnectionID xID, const Asura_Lobby_ClientStatusMsg *pxData);
    static void AddLocalPlayerToLobby();
    static unsigned char AllocateTeam(const Asura_NetPlayerID *pxPartyHostID, unsigned int uSlotsRequired, bool bHasReservation, bool &bJoinedParty);
    static void RefreshPartySizes();
    static bool ShouldUpdateAttribs();
    static void BlacklistServerIfRequired(int iNetworkDisconnectionReason);
    static int LocalSortComparator(const void *pData1, const void *pData2);
    static void DeadMigrationFailed();
    static Asura_GameCompletionHistory &GetGameCompletionHistory();
    static bool ReadyToReturnToLobby();
    static bool GetPlayerName(unsigned int uPlayerIndex, bool bInterrogate, bool bHelp);
    static bool GetPlayerReadyStatus(unsigned int uPlayerIndex, bool bInterrogate, bool bHelp);
    static bool GetPlayerInGameStatus(unsigned int uPlayerIndex, bool bInterrogate, bool bHelp);
    static bool GetPlayerNotReadyStatus(unsigned int uPlayerIndex, bool bInterrogate, bool bHelp);
    static bool GetPlayerIsFriend(unsigned int uPlayerIndex, bool bInterrogate, bool bHelp);
    static bool GetPlayerIsBlocked(unsigned int uPlayerIndex, bool bInterrogate, bool bHelp);
    static bool GetPlayerIsMuted(unsigned int uPlayerIndex, bool bInterrogate, bool bHelp);
    static bool GetPlayerIsTalking(unsigned int uPlayerIndex, bool bInterrogate, bool bHelp);
    static bool GetPlayerIsHost(unsigned int uPlayerIndex, bool bInterrogate, bool bHelp);
    static bool GetPlayerMicrophoneAttached(unsigned int uPlayerIndex, bool bInterrogate, bool bHelp);
    template <class TEAM> static void AddTeamConsoleCmdsAndVars();
    template <class TEAM> static bool GetPlayerNameByTeam(unsigned int uPlayerIndex, bool bInterrogate, bool bHelp);
    template <class TEAM> static bool GetPlayerReadyStatusByTeam(unsigned int uPlayerIndex, bool bInterrogate, bool bHelp);
    template <class TEAM> static bool GetPlayerInGameStatusByTeam(unsigned int uPlayerIndex, bool bInterrogate, bool bHelp);
    template <class TEAM> static bool GetPlayerNotReadyStatusByTeam(unsigned int uPlayerIndex, bool bInterrogate, bool bHelp);
    template <class TEAM> static bool GetPlayerIsFriendByTeam(unsigned int uPlayerIndex, bool bInterrogate, bool bHelp);
    template <class TEAM> static bool GetPlayerIsTalkingByTeam(unsigned int uPlayerIndex, bool bInterrogate, bool bHelp);
    template <class TEAM> static bool GetPlayerIsMutedByTeam(unsigned int uPlayerIndex, bool bInterrogate, bool bHelp);
    template <class TEAM> static bool GetPlayerHasMicByTeam(unsigned int uPlayerIndex, bool bInterrogate, bool bHelp);
    template <class TEAM> static bool DoPlayerListActionByTeam(unsigned int uPlayerIndex, bool bInterrogate, bool bHelp);
    template <class TEAM> static bool GetTeamName(unsigned int uPlayerIndex, bool bInterrogate, bool bHelp);
    static bool DoPlayerListAction(unsigned int uPlayerIndex, bool bInterrogate, bool bHelp);
    static bool ConsoleCmd_ToggleReadyStatus(bool bHelp);
    static bool ConsoleCmd_OpenFriendsList(bool bHelp);
    static bool ConsoleCmd_UseRankedMatch(bool bUseRankedMatch, bool bInterrogate, bool bHelp);
    static bool ConsoleCmd_AllowJoinInProgress(bool bAllowJoinInProgress, bool bInterrogate, bool bHelp);
    static bool ConsoleCmd_TogglePlayerMuted(unsigned int uPlayerIndex, bool bInterrogate, bool bHelp);
    static bool ConsoleCmd_RequestStartGame(bool bHelp);
    static bool ConsoleCmd_CanStartGame(bool bHelp);
    static bool ConsoleCmd_IsHost(bool bHelp);
    static bool ConsoleCmd_IsJoiningGameInProgress(bool bHelp);
    static bool ConsoleCmd_IsMigrating(bool bHelp);
    static bool ConsoleCmd_IsStartingGame(bool bHelp);
    static bool ConsoleCmd_IsEndingGame(bool bHelp);
    static bool ConsoleCmd_CanReturnToLobby(bool bHelp);
    static bool ConsoleCmd_IsCreating(bool bHelp);
    static bool ConsoleCmd_IsJoining(bool bHelp);
    static bool ConsoleCmd_IsPreGame(bool bHelp);
    static bool ConsoleCmd_IsSearchComplete(bool bHelp);
    static bool ConsoleCmd_IsError(bool bHelp);
    static bool ConsoleCmd_IsTerminating(bool bHelp);
    static bool ConsoleCmd_IsLobbyNull(bool bHelp);
    static bool ConsoleCmd_LeaveLobby(bool bHelp);
    static bool ConsoleCmd_CanInviteFriends(bool bHelp);
    static bool ConsoleCmd_InviteFriends(bool bHelp);
    static bool ConsoleCmd_TestMigration(bool bHelp);
    static bool ConsoleCmd_JoinLobby(const wchar_t *wszPartyDetails, bool bInterrogate, bool bHelp);
    static bool ConsoleCmd_ResetGameCompletion(bool bHelp);
    static bool ConsoleCmd_SetLocalNATType(unsigned int uNewNATType, bool bInterrogate, bool bHelp);
    static bool ConsoleCmd_SetPassword(const wchar_t *wszPass, bool bInterrogate, bool bHelp);
    static bool ConsoleCmd_ClearPassword(bool bHelp);
    static void Project_GetInviteText(const wchar_t *&wszSubject, const wchar_t *&wszBody);
    static bool Project_IsTeamChangeAllowed(unsigned char ucNewTeam);
    static const char *Project_GetMessageDebugText(unsigned int uMsgID);
    static Asura_Lobby *s_pxLobby;
    static bool s_bInitialised;
    static bool s_bInvitationPending;
    static bool s_bInvitedToGame;
    static unsigned char s_ucLargestPartySize;
    static bool s_bForceTeamBalancingPreGame;
    static bool s_bForceTeamBalancingInGame;
    static bool s_bUseRankedLobbies;
    static bool s_bAllowJoinInProgress;
    static bool s_bAllowReturnToLobbyAfterGame;
    static bool s_bJoiningGameInProgress;
    static bool s_bDontReturnToLobbyOnce;
    static bool s_bLocalPlayerReady;
    static bool s_bLocalClientReceivedFirstUpdate;
    static bool s_bRegistered;
    static bool s_bShowDebugOutput;
    static bool s_bPlatformCreateDone;
    static bool s_bLocalPlayerInGame;
    static bool s_bNeedUDPConnection;
    static unsigned char s_ucLocalRound;
    static unsigned char s_ucLocalPlayerRequestedTeam;
    static unsigned char s_aucProjectClientData[16];
    static __int64 s_xAttribUpdateInterval;
    static wchar_t s_awcLocalPlayerName[32];
    static int s_iLocalPlayerSkill;
    static int s_iEarlyInitNDRReason;
    static ASURA_LOBBY_STATE s_eLobbyState;
    static ASURA_LOBBY_STATE s_ePendingState;
    static ASURA_LOBBY_STATE s_ePreMigrationState;
    static float s_fStateTimer;
    static float s_fStateTime;
    static float s_fUpdateMessageTimer;
    static float s_fTimeSyncTimer;
    static int s_iNetworkDisconnectReason;
    static float s_fUpdateTimestamp;
    static bool s_bLocalPlayerDataChanged;
    static ASURA_LOBBY_SEARCHSTATE s_eSearchState;
    static Asura_Lobby_SearchCriterion *s_pxSearchCriteria;
    static unsigned int s_uNumSearchCriteria;
    static Asura_Lobby_ListEntry *s_pxSearchResults;
    static unsigned short *s_pusLocallySortedSearchResults;
    static int (__cdecl *s_pfnProjectLocalSortComparator)(const Asura_Lobby_ListEntry &, const Asura_Lobby_ListEntry &);
    static unsigned int s_uNumSearchResults;
    static unsigned int s_uIndexOfLobbyToJoin;
    static unsigned int s_uNumTeams;
    static Asura_Lobby_ServerBlacklist *s_pxServerBlacklist;
    static unsigned int s_uMaxBlacklistEntries;
    static ASURA_LOBBY_SEARCH s_eLobbySearchType;
    static Asura_Lobby_HostScoreCalculator_Item **s_ppxHostCalculatorItems;
    static ASURA_LOBBY_CLIENT_MIGRATIONSTATE s_eClientMigrationState;
    static ASURA_LOBBY_HOST_MIGRATIONSTATE s_eHostMigrationState;
    static float s_fHostMigrationTimeout;
    static bool s_bMigrateOnDeadHost;
    static bool s_bMigrateOnDeadHostInGame;
    static bool s_bMigratingGame;
    static bool s_bMigrateGame;
    static bool s_bMigrateOnGameStart;
    static Asura_Lobby_HostScoreCalculator_Item *s_apxHostCalculatorItems[4];
    static unsigned int s_uNumHostScoreItems;
    static Asura_GameCompletionHistory *s_pxGameCompletionHistory;
    static ASURA_LOBBY_GAME_COMPLETION_STATUS s_eGameCompletionStatus;
    static unsigned int s_uGameCompletionHostedDVS;
    static unsigned int s_uGameCompletionStartedDVS;
    static unsigned int s_uGameCompletionCompletedDVS;
    static float s_fGameCompletionRatioDVS;
    static char s_acGameAddress[40];
    static bool s_bPlatformInitialisingGameConnectionDone;
    static bool s_bFinishedPostGameState;
    static bool s_bStartNextGameImmediately;
    static Asura_ReliableSocket_Listener *s_pxHostSocket;
    static Asura_ReliableSocket_Client *s_pxClientSocket;
    static unsigned short s_uListenTCPPort;
    static bool s_bIsHostingDedicatedServer;
    static bool s_bConnectedToDedicatedServer;
    static wchar_t s_wszHostPassword[32];
    static wchar_t s_wszPassword[32];
    static wchar_t *s_wszMOTD;
    static unsigned char s_ucMOTDChannel;
    static bool (__cdecl *s_pfnProjectServerMessageHandler)(const Asura_ReliableConnectionID &, unsigned short, unsigned short, const char *);
    static bool (__cdecl *s_pfnProjectClientMessageHandler)(unsigned short, unsigned short, const char *);
};
// pdbx: 0x24754, 56 bytes
class Asura_Lobby_PlayerStatusMsg {
public:
    Asura_Lobby_PlayerStatusMsg(const Asura_Lobby_Player &xPlayer);
    unsigned int GetClientGuid() const;
    // match: 0x010B1F80
    bool GetHasClientGuid() const { return m_bHasClientGuid; }
    bool GetReadyStatus() const;
    // match: 0x010B2000
    bool GetInGameStatus() const { return m_bInGame; }
    bool HasRegistered() const;
    // match: 0x010B2080
    unsigned char GetTeam() const { return m_ucTeam; }
    const unsigned char *GetProjectClientData() const;
    // match: 0x010B2100
    const unsigned char *GetProjectServerData() const { return m_aucProjectServerData; }
    const Asura_Chat_Data &GetChatData() const;
    // match: 0x010AE510
    Asura_ReliableConnectionID GetID() const { return m_xID; }
    char GetHostScore() const;
    // match: 0x010B21C0
    unsigned char GetPartyReservedSlots() const { return m_ucPartyReservedSlots; }
    unsigned char GetPartySize() const;
private:
    /* 0x0000 */ unsigned int m_uGuid;
    /* 0x0004 */ bool m_bHasClientGuid;
    /* 0x0005 */ bool m_bReady;
    /* 0x0006 */ bool m_bInGame;
    /* 0x0007 */ bool m_bRegistered;
    /* 0x0008 */ unsigned char m_ucTeam;
    /* 0x0009 */ unsigned char m_aucProjectClientData[16];
    /* 0x0019 */ unsigned char m_aucProjectServerData[1];
    /* 0x001C */ Asura_Chat_Data m_xChatData;
    /* 0x0028 */ Asura_ReliableConnectionID m_xID;
    /* 0x002C */ char m_cHostScore;
    /* 0x002D */ unsigned char m_ucPartyReservedSlots;
    /* 0x002E */ unsigned char m_ucPartySize;
    /* 0x0030 */ Asura_NetPlayerID m_xPartyHostID;
};
// pdbx: 0x24750, 36 bytes
class Asura_Lobby_ClientStatusMsg {
public:
    Asura_Lobby_ClientStatusMsg(bool bReady, bool bInGame, unsigned char ucRequestedTeam, bool bRegistered, const unsigned char *pucData, char cHostScore, const Asura_Chat_Data &xChatData);
    // match: 0x010B1AF0
    bool IsReady() const { return m_bReady; }
    // match: 0x010B1B30
    bool IsInGame() const { return m_bInGame; }
    unsigned char GetRequestedTeam() const;
    // match: 0x010B1BB0
    bool HasRegistered() const { return m_bRegistered; }
    const unsigned char *GetProjectClientData() const;
    // match: 0x010B1C30
    const Asura_Chat_Data &GetChatData() const { return m_xChatData; }
    char GetHostScore() const;
private:
    /* 0x0000 */ bool m_bReady;
    /* 0x0001 */ bool m_bInGame;
    /* 0x0002 */ unsigned char m_ucRequestedTeam;
    /* 0x0003 */ bool m_bRegistered;
    /* 0x0004 */ unsigned char m_aucProjectClientData[16];
    /* 0x0014 */ Asura_Chat_Data m_xChatData;
    /* 0x0020 */ char m_cHostScore;
};
// pdbx: 0xA16A, 12 bytes
class Asura_Lobby_SearchCriterion {
public:
    Asura_Lobby_SearchCriterion();
    void Set(unsigned int uAttributeID, ASURA_LOBBY_SEARCH_OPERATOR eOperator, int iValue);
    unsigned int GetAttributeID() const;
    ASURA_LOBBY_SEARCH_OPERATOR GetSearchOperator() const;
    int GetValue() const;
private:
    /* 0x0000 */ unsigned int m_uAttributeID;
    /* 0x0004 */ ASURA_LOBBY_SEARCH_OPERATOR m_eOperator;
    /* 0x0008 */ int m_iValue;
};
// guess: Asura_LAN_Lobby_ListEntry: out-of-line functions in Asura_LAN_Lobby.cpp (2); moved here to break include cycle with Asura_LAN_Lobby.h
// pdbx: 0xA218, 24 bytes
class Asura_LAN_Lobby_ListEntry {
public:
    /* 0x0000 */ Asura_NetAddress m_xAddress;
    /* 0x0010 */ unsigned short m_usPort;
    /* 0x0012 */ unsigned short m_usQosPort;
    /* 0x0014 */ bool m_bInProgress;
    unsigned __int64 GetLobbyId() const;
    void DoPlayerListAction() const;
};
// guess: Asura_LAN_Lobby_LobbyData: read by 70 modules; narrowest common header (70 readers)
// pdbx: 0xA1D3, 4 bytes
class Asura_LAN_Lobby_LobbyData {
public:
    /* 0x0000 */ unsigned int m_uSessionID;
};
// guess: Asura_LAN_Lobby_PlayerData: out-of-line functions in Asura_LAN_Lobby.cpp (1); moved here to break include cycle with Asura_LAN_Lobby.h
// pdbx: 0xA1DF, 12 bytes
class Asura_LAN_Lobby_PlayerData {
public:
    void FillWithLocalPlayer();
    /* 0x0000 */ int m_eUsedSlotType;
    /* 0x0004 */ unsigned int m_uAddress;
    /* 0x0008 */ unsigned short m_usPort;
};
// guess: Asura_Lobby_HostScoreCalculator_Item_Completion: out-of-line functions in Asura_Lobby.cpp (4)
// vtable: 0x0198A00C
class Asura_Lobby_HostScoreCalculator_Item_Completion : public Asura_Lobby_HostScoreCalculator_Item {
public:
    Asura_Lobby_HostScoreCalculator_Item_Completion(float fMinInput, float fMaxInput, float fNoDataValue);
    Asura_Lobby_HostScoreCalculator_Item_Completion();
    virtual float CalculateScore();
    virtual void UpdateDebugOutput(unsigned int &uX, unsigned int &uY);
private:
    /* 0x0004 */ float m_fNoDataValue;
    /* 0x0008 */ float m_fMinInput;
    /* 0x000C */ float m_fMaxInput;
};
// guess: Asura_Lobby_HostScoreCalculator_Item_NAT: out-of-line functions in Asura_Lobby.cpp (4)
// vtable: 0x0198A128
class Asura_Lobby_HostScoreCalculator_Item_NAT : public Asura_Lobby_HostScoreCalculator_Item {
public:
    Asura_Lobby_HostScoreCalculator_Item_NAT();
    virtual float CalculateScore();
    virtual bool HasScoreChanged();
    virtual void UpdateDebugOutput(unsigned int &uX, unsigned int &uY);
private:
    /* 0x0004 */ float m_fLastScore;
};
// guess: Asura_Lobby_HostScoreCalculator_Item_QoS: out-of-line functions in Asura_Lobby.cpp (8)
// vtable: 0x0198A0AC
class Asura_Lobby_HostScoreCalculator_Item_QoS : public Asura_Lobby_HostScoreCalculator_Item {
public:
    Asura_Lobby_HostScoreCalculator_Item_QoS(unsigned int uNoDataInput, const unsigned int *puBuckets, unsigned int uNumBuckets);
    Asura_Lobby_HostScoreCalculator_Item_QoS();
    virtual ~Asura_Lobby_HostScoreCalculator_Item_QoS();
    virtual float CalculateScore();
    virtual bool HasScoreChanged();
    virtual void UpdateDebugOutput(unsigned int &uX, unsigned int &uY);
private:
    void InitBuckets(const unsigned int *puBuckets, unsigned int uNumBuckets);
    unsigned int GetBucketAsKBits(unsigned int uBucket);
    /* 0x0004 */ unsigned int m_uUploadBandwidth;
    /* 0x0008 */ unsigned int m_uNoDataInput;
    /* 0x000C */ unsigned int m_uNumBuckets;
    /* 0x0010 */ unsigned int *m_puBuckets;
};
// guess: Asura_Lobby_ServerBlacklist: out-of-line functions in Asura_Lobby.cpp (6)
// pdbx: 0xA1CC, 16 bytes
class Asura_Lobby_ServerBlacklist {
public:
    Asura_Lobby_ServerBlacklist(unsigned int uMaxEntries);
    ~Asura_Lobby_ServerBlacklist();
    void AddEntry(const Asura_Lobby_ListEntry &xEntry);
    bool FindEntry(const Asura_Lobby_ListEntry &xEntry) const;
private:
    bool FindEntry(const unsigned __int64 &uEntry) const;
public:
    void DebugListEntries();
private:
    /* 0x0000 */ unsigned int m_uCurrentEntry;
    /* 0x0004 */ unsigned int m_uNumEntries;
    /* 0x0008 */ unsigned int m_uMaxEntries;
    /* 0x000C */ unsigned __int64 *m_puEntries;
};
// guess: Asura_Lobby_TeamsChangedMsg: out-of-line functions in Asura_Lobby.cpp (2)
// pdbx: 0x1D3D1, 100 bytes
class Asura_Lobby_TeamsChangedMsg {
public:
    struct PlayerTeam {
        /* 0x0000 */ unsigned char m_ucTeam;
        /* 0x0004 */ Asura_ReliableConnectionID m_xPlayerID;
    };
    void Fill(Asura_Lobby *pxLobby);
    void Apply(Asura_Lobby *pxLobby) const;
private:
    /* 0x0000 */ unsigned char m_ucNumTeams;
    /* 0x0004 */ Asura_Lobby_TeamsChangedMsg::PlayerTeam m_axPlayerTeams[12];
};
// guess: Asura_MsgData_PlayerDisconnected: read by 3 modules; narrowest common header (70 readers)
// pdbx: 0x141E5, 8 bytes
class Asura_MsgData_PlayerDisconnected {
public:
    /* 0x0000 */ unsigned int PlayerGuid;
    /* 0x0004 */ ASURA_NETWORK_DISCONNECT_REASON m_eReason;
};
// guess: Asura_Steam_Lobby_ListEntry: read by 70 modules; narrowest common header (70 readers)
// pdbx: 0xA212, 48 bytes
class Asura_Steam_Lobby_ListEntry {
public:
    /* 0x0000 */ unsigned __int64 m_uLobbySteamID;
    /* 0x0008 */ unsigned __int64 m_uLobbyOwnerSteamID;
    /* 0x0010 */ bool m_bIsDedicatedServer;
    /* 0x0018 */ Asura_NetAddress m_xAddress;
    /* 0x0028 */ unsigned short m_usPort;
    /* 0x002A */ unsigned short m_usQosPort;
    /* 0x002C */ bool m_bInProgress;
    unsigned __int64 GetLobbyId() const;
    void DoPlayerListAction() const;
};
// guess: Asura_Platform_Lobby_ListEntry: read by 70 modules; narrowest common header (70 readers)
// pdbx: 0xA20C, 48 bytes
class Asura_Platform_Lobby_ListEntry {
public:
    union {
        /* 0x0000 */ Asura_Steam_Lobby_ListEntry m_xSteamData;
        /* 0x0000 */ Asura_LAN_Lobby_ListEntry m_xLANData;
    };
};
// pdbx: 0xA15F, 208 bytes
class Asura_Lobby_ListEntry : public Asura_Platform_Lobby_ListEntry {
public:
    Asura_Lobby_ListEntry();
    unsigned __int64 GetLobbyId() const;
    void DoPlayerListAction() const;

    // match: 0x01655140
    unsigned int GetNumPlayers() const { return m_uNumPlayers; }

    // match: 0x01655180
    unsigned int GetMaxPlayers() const { return m_uMaxPlayers; }
    unsigned int GetPrivateSlots() const;
    unsigned int GetPassword() const;
    bool IsRanked() const;
    bool IsBlacklisted() const;
    short GetPing() const;
    const wchar_t *GetDescription() const { return m_awcDescription; } // match: 0x010BAFC0
    const Asura_Lobby_Attributes &GetAttributes() const;
    /* 0x0030 */ wchar_t m_awcDescription[40];
    /* 0x0080 */ unsigned int m_uNumPlayers;
    /* 0x0084 */ unsigned int m_uMaxPlayers;
    /* 0x0088 */ unsigned int m_uPrivateSlots;
    /* 0x008C */ unsigned int m_uPassword;
    /* 0x0090 */ bool m_bIsRanked;
    /* 0x0091 */ bool m_bIsBlacklisted;
    /* 0x0092 */ short m_sPing;
    /* 0x0094 */ bool m_bPasswordProtected;
    /* 0x0098 */ Asura_Lobby_Attributes m_xAttributes;
};
// guess: Asura_Steam_Lobby_LobbyData: read by 70 modules; narrowest common header (70 readers)
// pdbx: 0xA1D2, 4 bytes
class Asura_Steam_Lobby_LobbyData {
public:
    /* 0x0000 */ unsigned int m_uSessionID;
};
// guess: Asura_Platform_Lobby_LobbyData: read by 70 modules; narrowest common header (70 readers)
// pdbx: 0xA1D0, 4 bytes
class Asura_Platform_Lobby_LobbyData {
public:
    union {
        /* 0x0000 */ Asura_Steam_Lobby_LobbyData m_xSteamData;
        /* 0x0000 */ Asura_LAN_Lobby_LobbyData m_xLANData;
    };
};
// pdbx: 0xA1B3, 72 bytes
class Asura_Lobby_LobbyData : public Asura_Platform_Lobby_LobbyData {
public:
    Asura_Lobby_LobbyData();
    /* 0x0004 */ Asura_ReliableConnectionID m_xHostID;
    /* 0x0008 */ unsigned char m_ucGameState;
    /* 0x0009 */ unsigned char m_ucMaxPlayers;
    /* 0x000A */ unsigned char m_ucPrivateSlots;
    /* 0x000B */ unsigned char m_ucNumTeams;
    /* 0x000C */ unsigned char m_ucAutomatchingData;
    /* 0x000D */ unsigned char m_ucRound;
    /* 0x000E */ unsigned short m_usGamePort;
    /* 0x0010 */ bool m_bAllowJoinInProgress;
    /* 0x0014 */ Asura_Lobby_Attributes m_xAttributes;
};
// vtable: 0x0198EA08
class Asura_Lobby {
public:
    Asura_Lobby(unsigned int uMaxPlayers, unsigned int uPrivateSlots, const Asura_Lobby_Attributes &xAttributes, Asura_Lobby_HostScoreCalculator_Item **s_ppxHostCalculatorItems, bool bAllowJoinInProgress);
    virtual ~Asura_Lobby(); // vtable +0x00
    void PostCreate();
    void PreDestruction();
    Asura_Lobby_Player *AddPlayer(const Asura_Lobby_PlayerData &xPlayerData);
    void UpdatePlayer(const Asura_Lobby_PlayerStatusMsg *pxPlayerStatus);
    bool RemovePlayer(const Asura_ReliableConnectionID &xID, int iRSDisconnectionReason);
    bool RemovePlayer(unsigned int uPlayerIndex, int iRSDisconnectionReason);
    void AddPlayerToTeam(unsigned int uPlayerIndex, unsigned char ucTeam);
    void RemovePlayerFromTeam(unsigned int uPlayerIndex, unsigned char ucTeam);
    bool ChangeMaxPlayers(unsigned int uMaxPlayers);
    // match: 0x010371A0
    ASURA_LOBBY_GAMESTATE GetGameState() const { return static_cast<ASURA_LOBBY_GAMESTATE>(m_xData.m_ucGameState); }
    bool IsAutomatching() const;
    unsigned int GetAutomatchPlayersAwaited() const;
    unsigned int GetNumPrivateSlots() const;
    // match: 0x010375F0
    unsigned int GetMaxPlayers() const { return m_xData.m_ucMaxPlayers; }
    // match: 0x01037630
    unsigned int GetNumPlayers() const { return m_uNumPlayers; }
    unsigned int GetNumPartySlotsReserved() const;
    unsigned int GetNumFreeSlots() const;
    unsigned char GetRound() const;
    // match: 0x01090C80
    Asura_ReliableConnectionID GetHostID() const { return m_xData.m_xHostID; }
    bool GetAllowJoinInProgress() const;
    const wchar_t *GetPlayerNameByIndex(unsigned int uIndex) const;
    // match: 0x01037670
    const Asura_Lobby_Attributes &GetAttributes() const { return m_xData.m_xAttributes; }
    bool AreAllPlayersReady() const;
    bool FindPlayerIndex(Asura_ReliableConnectionID xID, unsigned int &uIndex) const;
    Asura_Lobby_Player &GetPlayerByIndex(unsigned int uIndex) const;
    Asura_Lobby_Player *FindPlayer(const Asura_NetPlayerID &xPlayerID) const;
    Asura_Lobby_Player *FindPlayer(unsigned int uClientGuid) const;
    Asura_Lobby_Player *FindPlayer(Asura_ReliableConnectionID xID) const;
    Asura_Lobby_Player *FindLocalPlayer() const;
    bool TakeReservation(const Asura_NetPlayerID &xPartyHostID, unsigned char &ucPartySize) const;
    Asura_Lobby_HostScoreCalculator &GetHostScoreCalc();
    // match: 0x010B3640
    const Asura_Lobby_HostScoreCalculator &GetHostScoreCalc() const { return m_xLocalHostScore; }
    const Asura_Lobby_Player &FindUniqueBestHost() const;
    const Asura_Lobby_Player *FindBestHost() const;
    const Asura_Lobby_Player *FindCurrentHost() const;
    unsigned char GetNumTeams() const;
    unsigned int GetNumPlayersForTeam(unsigned char ucTeam) const;
    unsigned int GetTeamPlayerIndex(unsigned char ucTeam, unsigned int uIndexInTeam) const;
    Asura_Lobby_Player &GetTeamPlayerByIndex(unsigned char ucTeam, unsigned int uIndexInTeam) const;
    const wchar_t *GetTeamName(unsigned char ucTeam) const;
    unsigned int GetTeamMaxSize() const;
    void InvalidateAllPlayers();
    void RemoveInvalidPlayers();
    const Asura_Lobby_LobbyData *GetDataPtr() const;
    void SetData(const Asura_Lobby_LobbyData &xLobbyData);
    void SetGameState(ASURA_LOBBY_GAMESTATE eState);
    void SetNumTeams(unsigned char ucNumTeams);
    void SetHostID(Asura_ReliableConnectionID xID);
    void SetAttributes(const Asura_Lobby_Attributes &xAttributes);
    void SetTeamName(unsigned char ucTeam, const wchar_t *wszName);
    void SetAutomatching(bool bAutomatching);
    void SetAutomatchNumPlayersAwaited(unsigned int uPlayers);
    void SetNextRound();
    void ClearDataChangedFlag();
    // match: 0x010A79E0
    bool HasDataChanged() { return m_bDataChanged; }
    void ClearAttribsChangedFlag();
    // match: 0x0109CE90
    void UpdateAttributes() { API_UpdateAttributes(); ClearAttribsChangedFlag(); }
    bool HaveAttribsChanged();
    // match: 0x010ACD50
    __int64 GetLastAttribUpdateTime() { return m_xLastAttribUpdate; }
    void ResetAllClientGuids();
    void BuildLocalMuteFlags(Asura_Lobby_MuteFlags &);
    virtual Asura_Lobby_Player *API_AllocatePlayer() = 0; // vtable +0x04
    virtual bool API_AddPlayer(const Asura_Lobby_Player &) = 0; // vtable +0x08
    virtual void API_RemovePlayer(const Asura_Lobby_Player &, int) = 0; // vtable +0x0C
    virtual void API_FillLobbyData() = 0; // vtable +0x10
    virtual void API_UpdateAttributes() = 0; // vtable +0x14
    static void AddConsoleCmdsAndVars();
protected:
    void UpdateTeamMappingsForPlayerRemoval(unsigned int uIndexOfPlayerBeingRemoved);
    /* 0x0008 */ Asura_Lobby_HostScoreCalculator m_xLocalHostScore;
    /* 0x002C */ Asura_Lobby_LobbyData m_xData;
    /* 0x0074 */ unsigned int m_uNumPlayers;
    /* 0x0078 */ Asura_Lobby_Player *m_apxPlayers[12];
    /* 0x00A8 */ Asura_Lobby_Team *m_apxTeams[4];
    /* 0x00B8 */ bool m_bDataChanged;
    /* 0x00B9 */ bool m_bAttributesChanged;
    /* 0x00C0 */ __int64 m_xLastAttribUpdate;
    static unsigned int s_uNumTeams;
};
// guess: Asura_Steam_Lobby_PlayerData: read by 70 modules; narrowest common header (70 readers)
// pdbx: 0xA1DB, 12 bytes
class Asura_Steam_Lobby_PlayerData {
public:
    void FillWithLocalPlayer();
    /* 0x0000 */ int m_eUsedSlotType;
    /* 0x0004 */ unsigned int m_uAddress;
    /* 0x0008 */ unsigned short m_usPort;
};
// guess: Asura_Platform_Lobby_PlayerData: read by 70 modules; narrowest common header (70 readers)
// pdbx: 0xA1D7, 24 bytes
class Asura_Platform_Lobby_PlayerData : public Asura_NetPlayerID {
public:
    union {
        /* 0x0008 */ Asura_Steam_Lobby_PlayerData m_xSteamData;
        /* 0x0008 */ Asura_LAN_Lobby_PlayerData m_xLANData;
    };
};
// pdbx: 0x2474E, 200 bytes
class Asura_Lobby_ConnectData : public Asura_Platform_Lobby_PlayerData {
public:
    Asura_Lobby_ConnectData();
    void Fill();
    /* 0x0018 */ wchar_t m_awcName[32];
    /* 0x0058 */ char m_cHostScore;
    /* 0x005C */ unsigned int m_uPassword;
    /* 0x0060 */ unsigned char m_ucPartyReservedSlots;
    /* 0x0064 */ Asura_Chat_Data m_xChatData;
    /* 0x0070 */ unsigned char m_aucProjectClientData[16];
    /* 0x0080 */ Asura_NetPlayerID m_xPartyHostID;
    /* 0x0088 */ wchar_t m_wszPassword[32];
};
// match: 0x010AD900
inline Asura_Lobby_LobbyData::Asura_Lobby_LobbyData()
    : m_ucGameState(0), m_ucMaxPlayers(0), m_ucPrivateSlots(0), m_ucNumTeams(0), m_ucAutomatchingData(0), m_ucRound(0), m_usGamePort(0), m_bAllowJoinInProgress(false)
{
    m_xHostID.Invalidate();
}
// match: 0x010A2980
inline Asura_Lobby_ConnectData::Asura_Lobby_ConnectData()
    : m_cHostScore('\0'), m_uPassword(0u), m_ucPartyReservedSlots(0)
{
    m_awcName[0] = 0;
    m_wszPassword[0] = 0;
    Asura_Mem::Set(&m_xPartyHostID, 0, 8u);
    Asura_Mem::Set(&m_aucProjectClientData, 0, 16u);
}
// pdbx: 0x24752, 152 bytes
class Asura_Lobby_PlayerData : public Asura_Platform_Lobby_PlayerData {
public:
    // match: 0x010C8970
    Asura_Lobby_PlayerData()
        : m_uClientGuid(999u), m_bReady(false), m_bInGame(false), m_bRegistered(false), m_bHasGuid(false), m_ucTeam(0), m_cHostScore('\0'), m_ucPartyReservedSlots(0), m_ucPartySize(0), m_eAllowedSlotType(ASURA_LOBBY_SLOT_INVALID)
    {
        m_awcName[0] = 0;
        Asura_Mem::Set(&m_aucProjectClientData, 0, 16u);
        Asura_Mem::Set(&m_aucProjectServerData, 0, 1u);
        Asura_Mem::Set(&m_xPartyHostID, 0, 8u);
    }
    // match: 0x010A1040
    Asura_Lobby_PlayerData(Asura_ReliableConnectionID xID, const Asura_Lobby_ConnectData &xConnectData, unsigned char ucTeam, unsigned char ucPartySize) : Asura_Platform_Lobby_PlayerData(xConnectData), m_uClientGuid(999), m_bReady(false), m_bInGame(false), m_bRegistered(false), m_bHasGuid(false), m_ucTeam(ucTeam), m_xChatData(xConnectData.m_xChatData), m_cHostScore(xConnectData.m_cHostScore), m_ucPartyReservedSlots(xConnectData.m_ucPartyReservedSlots), m_ucPartySize(ucPartySize), m_xID(xID), m_xPartyHostID(xConnectData.m_xPartyHostID)
    {
        Asura_Mem::Copy(m_aucProjectClientData, xConnectData.m_aucProjectClientData, 16);
        Asura_Mem::Set(m_aucProjectServerData, 0, 1);
        Asura_PrintfToBfr(m_awcName, L"%s", 32, true, xConnectData.m_awcName);





        if (Asura_Lobby_System::IsHostingDedicatedServer()) {


            m_eAllowedSlotType = ASURA_LOBBY_SLOT_PUBLIC;

        } else {








            bool bPasswordOK = xConnectData.m_uPassword == Asura_Lobby_System::GetPrivateSlotPassword() || Asura_Lobby_System::GetPrivateSlotPassword() == ASURA_HASH_ID_UNSET;
            ASURA_ASSERT(bPasswordOK || (xConnectData.m_uPassword == ASURA_HASH_ID_UNSET), "Invalid private slot password supplied");
            m_eAllowedSlotType = bPasswordOK ? ASURA_LOBBY_SLOT_PRIVATE : ASURA_LOBBY_SLOT_PUBLIC;
        }
    }
    /* 0x0018 */ unsigned int m_uClientGuid;
    /* 0x001C */ wchar_t m_awcName[32];
    /* 0x005C */ bool m_bReady;
    /* 0x005D */ bool m_bInGame;
    /* 0x005E */ bool m_bRegistered;
    /* 0x005F */ bool m_bHasGuid;
    /* 0x0060 */ unsigned char m_ucTeam;
    /* 0x0061 */ unsigned char m_aucProjectClientData[16];
    /* 0x0071 */ unsigned char m_aucProjectServerData[1];
    /* 0x0074 */ Asura_Chat_Data m_xChatData;
    /* 0x0080 */ char m_cHostScore;
    /* 0x0081 */ unsigned char m_ucPartyReservedSlots;
    /* 0x0082 */ unsigned char m_ucPartySize;
    /* 0x0084 */ Asura_ReliableConnectionID m_xID;
    /* 0x0088 */ Asura_NetPlayerID m_xPartyHostID;
    /* 0x0090 */ ASURA_LOBBY_SLOT_TYPE m_eAllowedSlotType;
};

// vtable: 0x019918CC
class Asura_Lobby_Player {
public:
    Asura_Lobby_Player(Asura_Lobby &xLobbyParent);
    // match: 0x010C8B10
    virtual ~Asura_Lobby_Player() {} // vtable +0x00
    void Initialise(const Asura_Lobby_PlayerData *pxData);
    void UpdateData(const Asura_Lobby_ClientStatusMsg *pxData);
    void UpdateData(const Asura_Lobby_PlayerStatusMsg *pxData);
    // match: 0x010C3A00
    const Asura_Platform_Lobby_PlayerData &GetPlatformData() const { return m_xData; }
    // match: 0x0108FD50
    const Asura_ReliableConnectionID &GetID() const { return m_xData.m_xID; }
    // match: 0x010A7870
    const Asura_Lobby_PlayerData *GetDataPtr() const { return &m_xData; }
    // match: 0x01090B40
    const Asura_NetPlayerID &GetPlayerID() const { return m_xData; }
    // match: 0x010A4920
    bool GetHasClientGuid() const { return m_xData.m_bHasGuid; }
    // match: 0x01090B80
    unsigned int GetClientGuid() const { return m_xData.m_uClientGuid; }
    // match: 0x01090BC0
    const wchar_t *GetName() const { return m_xData.m_awcName; }
    bool GetReadyStatus() const;
    // match: 0x010A5970
    bool GetInGameStatus() const { return m_xData.m_bInGame; }
    // match: 0x010A4320
    bool HasRegistered() const { return m_xData.m_bRegistered; }
    // match: 0x01090C00
    unsigned char GetTeamIndex() const { return m_xData.m_ucTeam; }
    // match: 0x010A7BB0
    const unsigned char *GetProjectClientData() const { return m_xData.m_aucProjectClientData; }
    // match: 0x010A7BF0
    const unsigned char *GetProjectServerData() const { return m_xData.m_aucProjectServerData; }
    // match: 0x01090C40
    const Asura_Chat_Data &GetChatData() const { return m_xData.m_xChatData; }
    // match: 0x010B2F10
    ASURA_LOBBY_SLOT_TYPE GetAllowedSlotType() const { return m_xData.m_eAllowedSlotType; }
    // match: 0x010A7C30
    char GetHostScore() const { return m_xData.m_cHostScore; }
    // match: 0x010A3E10
    unsigned char GetPartyReservedSlots() const { return m_xData.m_ucPartyReservedSlots; }
    // match: 0x010AB370
    unsigned char GetPartySize() const { return m_xData.m_ucPartySize; }
    // match: 0x010A78B0
    bool HasDataChanged() const { return m_bDataChanged; }
    // match: 0x010A12D0
    void ClearDataChanged() { m_bDataChanged = false; }
    // match: 0x010A7900
    bool IsNewData() const { return m_bDataNew; }
    // match: 0x010A7950
    void ClearNewData() { m_bDataNew = false; }
    // match: 0x010A4F60
    float GetTimer() const { return m_fTimer; }
    // match: 0x010AAAA0
    void SetTimer(float fTime) { m_fTimer = fTime; }
    void UpdateTimer();
    // match: 0x010AB430
    void SetLatency(short sLatency) { m_sLatency = sLatency; }
    // match: 0x010B2F50
    short GetLatency() const { return m_sLatency; }
    unsigned int GetConnectionTimeStamp() const;
    // match: 0x0108FD90
    bool IsLocalPlayer() const { return m_bLocalPlayer; }
    bool IsBetterHost(const Asura_Lobby_Player *pxOther) const;
    bool IsABestHost() const;
    // match: 0x0108FAF0
    bool IsMuted() const { return m_bMutedLocally; }
    // match: 0x010AAAF0
    void SetClientGuid(unsigned int uGuid) { m_xData.m_uClientGuid = uGuid; m_bDataChanged = true; }
    // match: 0x010AAB50
    void SetHasClientGuid(bool bHasGuid) { m_xData.m_bHasGuid = bHasGuid; m_bDataChanged = true; }
    // match: 0x010B19C0
    void SetReadyStatus(bool bReady) { m_xData.m_bReady = bReady; m_bDataChanged = true; }
    // match: 0x010A1320
    void SetInGameStatus(bool bInGame) { m_xData.m_bInGame = bInGame; m_bDataChanged = true; }
    // match: 0x010B1A20
    void SetRegistered(bool bRegistered) { m_xData.m_bRegistered = bRegistered; m_bDataChanged = true; }
    // match: 0x010B1A80
    void SetChatData(const Asura_Chat_Data &xData) { m_xData.m_xChatData = xData; m_bDataChanged = true; }
    // match: 0x0109E4B0
    void SetHostScore(const char cHostScore) { m_xData.m_cHostScore = cHostScore; m_bDataChanged = true; }
    // match: 0x010B1EE0
    void SetPartyReservedSlots(unsigned char ucNum) { m_xData.m_ucPartyReservedSlots = ucNum; m_bDataChanged = true; }
    void SetPartySize(unsigned char);
    // match: 0x01091750
    void SetChatChannel(ASURA_CHAT_TYPE eType, unsigned char uChannels) { m_xData.m_xChatData.m_aucDataChannels[eType] = uChannels; m_bDataChanged = 1; }
    void SetTeam(unsigned char ucTeam);
    void SetProjectClientData(const void *pData);
    void SetProjectServerData(const void *pData);
    // match: 0x010A8F60
    void SetMuteStatus(bool bMuted) { m_bMutedLocally = bMuted; }
    void SetConnectionID(Asura_ReliableConnectionID xID);
    void UpdateDebugOutput(unsigned int &uX, unsigned int &uY) const;
    ASURA_LOBBY_NATTYPE GetNATType();
    void SetNATType(ASURA_LOBBY_NATTYPE uNewNATType);
    bool operator==(const Asura_Lobby_GameConnectData &) const;
    bool operator==(const Asura_Platform_Lobby_PlayerData &) const;
    void DoPlayerListAction() const;
    virtual void API_Initialise() = 0; // vtable +0x04
    virtual void API_DoPlayerListAction(const Asura_Platform_Lobby_PlayerData &) const = 0; // vtable +0x08
    virtual ASURA_LOBBY_NATTYPE API_GetNATType() const = 0; // vtable +0x0C
protected:
    /* 0x0008 */ Asura_Lobby_PlayerData m_xData;
    /* 0x00A0 */ Asura_Lobby &m_xLobbyParent;
    /* 0x00A4 */ float m_fTimer;
    /* 0x00A8 */ unsigned int m_uConnectionTimeStamp;
    union {
        /* 0x00AC */ unsigned char m_ucPlayerFlags;
        struct {
            /* 0x00AC:0 */ unsigned int m_bLocalPlayer : 1;
            /* 0x00AC:1 */ unsigned int m_bDataChanged : 1;
            /* 0x00AC:2 */ unsigned int m_bDataNew : 1;
            /* 0x00AC:3 */ unsigned int m_bMutedLocally : 1;
            /* 0x00AC:4 */ unsigned int PLAYER_UNUSED : 4;
        };
    };
    /* 0x00B0 */ short m_sLatency;
    /* 0x00B4 */ ASURA_LOBBY_NATTYPE m_eNATType;
    static bool s_bShowDebugOutputProjectData;
};
// match: 0x010C88A0
inline Asura_Lobby_Player::Asura_Lobby_Player(Asura_Lobby &xLobbyParent)
    : m_xLobbyParent(xLobbyParent)
{
    m_fTimer = 0.0f;
    m_uConnectionTimeStamp = 0u;
    m_ucPlayerFlags = 0;
    m_sLatency = -1;
    m_eNATType = ASURA_LOBBY_NATTYPE_UNKNOWN;
}


// guess: ASURA_LOBBY_MESSAGE_ID: named like the lobby enums and message classes of this header
// pdbx: 0x1D221, 4 bytes
enum ASURA_LOBBY_MESSAGE_ID {
    ASURA_MSG_LOBBY_UPDATE = 0,
    ASURA_MSG_LOBBY_CLIENTSTATUS = 1,
    ASURA_MSG_LOBBY_PLAYER_DATA = 2,
    ASURA_MSG_LOBBY_PLAYER_STATUS = 3,
    ASURA_MSG_LOBBY_REMOVE_PLAYER = 4,
    ASURA_MSG_LOBBY_TEAMS_CHANGED = 5,
    ASURA_MSG_LOBBY_TIMER_UPDATE = 6,
    ASURA_MSG_LOBBY_PASSWORD = 7,
    ASURA_MSG_LOBBY_CHAT_TEXT = 8,
    ASURA_MSG_LOBBY_FIRST_PROJECT_SPECIFIC = 9,
    ASURA_MSG_LOBBY_FIRST_PLATFORM_SPECIFIC = 3840,
};


























// match: 0x0109C300
inline unsigned int Asura_Lobby::GetNumPrivateSlots() const { return m_xData.m_ucPrivateSlots; }



// match: 0x0109C340
inline unsigned char Asura_Lobby::GetRound() const { return m_xData.m_ucRound; }
// match: 0x010ABF00
inline bool Asura_Lobby::GetAllowJoinInProgress() const { return m_xData.m_bAllowJoinInProgress; }

















// match: 0x0109C380
inline Asura_Lobby_HostScoreCalculator &Asura_Lobby::GetHostScoreCalc() { return m_xLocalHostScore; }











// match: 0x010A87C0
inline unsigned char Asura_Lobby::GetNumTeams() const { return m_xData.m_ucNumTeams; }

















// match: 0x010A79A0
inline const Asura_Lobby_LobbyData *Asura_Lobby::GetDataPtr() const { return &m_xData; }











// match: 0x0109F240
inline void Asura_Lobby::ClearDataChangedFlag() { m_bDataChanged = false; }

// match: 0x0109CF00
inline void Asura_Lobby::ClearAttribsChangedFlag()
{

    m_bAttributesChanged = false;
    m_xLastAttribUpdate = Asura_Timers::GetCurTicks();

}


// match: 0x010ACD10
inline bool Asura_Lobby::HaveAttribsChanged() { return m_bAttributesChanged; }










































// pdbx: 0xA208, 16 bytes
class Asura_Lobby_Team {
public:
    // match: 0x010AD9C0
    Asura_Lobby_Team(unsigned int uMaxPlayers)
    {

        m_wszTeamName = L"";
        m_uMaxPlayers = uMaxPlayers;
        m_puPlayerMapping = new unsigned int[uMaxPlayers];
        m_uNumPlayersInTeam = 0u;
    }
    // match: 0x010ADE20
    ~Asura_Lobby_Team() { delete[] m_puPlayerMapping; }
    void AddPlayer(unsigned int uPlayerIndex);
    void RemovePlayer(unsigned int uPlayerIndex);
    void UpdateMappingsForPlayerRemoval(unsigned int uIndexOfPlayerBeingRemoved);
    void SetTeamName(const wchar_t *wszName);
    const wchar_t *GetTeamName() const;
    // match: 0x010B0E80
    unsigned int GetNumPlayers() const { return m_uNumPlayersInTeam; }
    unsigned int GetPlayerMapping(unsigned int uTeamPlayerIndex) const;
private:
    /* 0x0000 */ const wchar_t *m_wszTeamName;
    /* 0x0004 */ unsigned int m_uMaxPlayers;
    /* 0x0008 */ unsigned int *m_puPlayerMapping;
    /* 0x000C */ unsigned int m_uNumPlayersInTeam;
};
// match: 0x010AFF80
inline void Asura_Lobby_Team::SetTeamName(const wchar_t *wszName) { m_wszTeamName = wszName; }
// match: 0x010B1160
inline const wchar_t *Asura_Lobby_Team::GetTeamName() const { return m_wszTeamName; }












// match: 0x010A7A20
inline Asura_Lobby_PlayerStatusMsg::Asura_Lobby_PlayerStatusMsg(const Asura_Lobby_Player &xPlayer)
{

    m_uGuid = xPlayer.GetClientGuid();
    m_bHasClientGuid = xPlayer.GetHasClientGuid();
    m_bReady = xPlayer.GetReadyStatus();
    m_bInGame = xPlayer.GetInGameStatus();
    m_bRegistered = xPlayer.HasRegistered();
    m_ucTeam = static_cast<unsigned char>(xPlayer.GetTeamIndex());
    Asura_Mem::Copy(&m_aucProjectClientData, xPlayer.GetProjectClientData(), 16u);
    Asura_Mem::Copy(&m_aucProjectServerData, xPlayer.GetProjectServerData(), 1u);
    m_xChatData = xPlayer.GetChatData();
    m_xID = xPlayer.GetID();
    m_cHostScore = static_cast<char>(xPlayer.GetHostScore());
    m_ucPartyReservedSlots = static_cast<unsigned char>(xPlayer.GetPartyReservedSlots());
    m_ucPartySize = static_cast<unsigned char>(xPlayer.GetPartyReservedSlots() + 1);



}
// match: 0x010B1F40
inline unsigned int Asura_Lobby_PlayerStatusMsg::GetClientGuid() const { return m_uGuid; }
// match: 0x010B1FC0
inline bool Asura_Lobby_PlayerStatusMsg::GetReadyStatus() const { return m_bReady; }
// match: 0x010B2040
inline bool Asura_Lobby_PlayerStatusMsg::HasRegistered() const { return m_bRegistered; }
// match: 0x010B20C0
inline const unsigned char *Asura_Lobby_PlayerStatusMsg::GetProjectClientData() const { return m_aucProjectClientData; }
// match: 0x010B2140
inline const Asura_Chat_Data &Asura_Lobby_PlayerStatusMsg::GetChatData() const { return m_xChatData; }
// match: 0x010B2180
inline char Asura_Lobby_PlayerStatusMsg::GetHostScore() const { return m_cHostScore; }



































// match: 0x010A7E70
inline Asura_Lobby_ClientStatusMsg::Asura_Lobby_ClientStatusMsg(bool bReady, bool bInGame, unsigned char ucRequestedTeam, bool bRegistered, const unsigned char *pucData, char cHostScore, const Asura_Chat_Data &xChatData)
    : m_bReady(bReady), m_bInGame(bInGame), m_ucRequestedTeam(ucRequestedTeam), m_bRegistered(bRegistered), m_xChatData(xChatData), m_cHostScore(cHostScore)
{
    if (pucData != NULL) {
        Asura_Mem::Copy(&m_aucProjectClientData, pucData, 16u);
    }
} // pdbx: the closing brace's line entry is line 1774
// match: 0x010B1B70
inline unsigned char Asura_Lobby_ClientStatusMsg::GetRequestedTeam() const { return m_ucRequestedTeam; }
// match: 0x010B1BF0
inline const unsigned char *Asura_Lobby_ClientStatusMsg::GetProjectClientData() const { return m_aucProjectClientData; }
// match: 0x010B1C70
inline char Asura_Lobby_ClientStatusMsg::GetHostScore() const { return m_cHostScore; }













































// match: 0x0109B040
inline Asura_Lobby_ListEntry::Asura_Lobby_ListEntry()
    : m_uNumPlayers(0u), m_uMaxPlayers(0u), m_uPrivateSlots(0u), m_uPassword(0u), m_bIsRanked(false), m_bIsBlacklisted(false), m_sPing(-1), m_bPasswordProtected(false)
{ }















// match: 0x010BAF70
inline short Asura_Lobby_ListEntry::GetPing() const { return m_sPing; }
// match: 0x01668710
inline const Asura_Lobby_Attributes &Asura_Lobby_ListEntry::GetAttributes() const { return m_xAttributes; }













// match: 0x0109B110
inline Asura_Lobby_SearchCriterion::Asura_Lobby_SearchCriterion()
{

    m_uAttributeID = 0u;
    m_eOperator = ASURA_LOBBY_SEARCH_OPERATOR_EQ;
    m_iValue = 0;
}
// match: 0x01665D80
inline void Asura_Lobby_SearchCriterion::Set(unsigned int uAttributeID, ASURA_LOBBY_SEARCH_OPERATOR eOperator, int iValue)
{
    m_uAttributeID = uAttributeID;
    m_eOperator = eOperator;
    m_iValue = iValue;
}
// match: 0x010C6BD0
inline unsigned int Asura_Lobby_SearchCriterion::GetAttributeID() const { return m_uAttributeID; }
// match: 0x010C6C10
inline ASURA_LOBBY_SEARCH_OPERATOR Asura_Lobby_SearchCriterion::GetSearchOperator() const { return m_eOperator; }
// match: 0x010C6C50
inline int Asura_Lobby_SearchCriterion::GetValue() const { return m_iValue; }
