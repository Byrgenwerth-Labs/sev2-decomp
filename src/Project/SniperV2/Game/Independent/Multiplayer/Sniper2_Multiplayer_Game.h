#pragma once

#include "Core/Sniper2_Settings.h"
#include "Network/Sniper2_Stats.h"
template <typename T1, int N1> class Asura_Collection_ArrayWrapper;
class Sniper2_Multiplayer_Team;
class Sniper2_PlayerInfo_Stats;

class Sniper2_Team_Player_Mapping_Data {
public:
    /* 0x0000 */ unsigned int m_uPlayerGuid;
    /* 0x0004 */ unsigned int m_uComparatorValue;
    /* 0x0008 */ bool m_bIsPlayerMarkerInScreen;
    /* 0x0009 */ bool m_bIsLocalPlayerLookingAtPlayer;
};

// guess: this header: the publics give the class and s_eTEAM, the PDB has no type record
class Sniper2_Multiplayer_Team1 {
public:
    static const Sniper2_Settings::Team s_eTEAM = Sniper2_Settings::SNIPER2_TEAM_ONE;
};
// guess: this header, as Sniper2_Multiplayer_Team1
class Sniper2_Multiplayer_Team2 {
public:
    static const Sniper2_Settings::Team s_eTEAM = Sniper2_Settings::SNIPER2_TEAM_TWO;
};

// guess: SNIPER2_ENDGAME_STATE in this header: the values of s_uEndGameState
enum SNIPER2_ENDGAME_STATE {
    SNIPER2_ENDGAME_DESIGNREQUEST = 0,
    SNIPER2_ENDGAME_TIMELIMIT = 1,
    SNIPER2_ENDGAME_SCORELIMIT = 2,
    SNIPER2_ENDGAME_LACKOFPLAYERS = 3,
    SNIPER2_ENDGAME_FORCEENDMATCH = 4,
    SNIPER2_ENDGAME_PLAYER_DIED = 5,
    SNIPER2_ENDGAME_ALL_PLAYERS_INCAPACITATED = 6,
    SNIPER2_ENDGAME_PLAYERALONE = 7,
    SNIPER2_NUM_ENDGAME_STATES = 8,
};

// guess: SNIPER2_SCORETYPE in this header: the values GetGameModeScoreType returns
enum SNIPER2_SCORETYPE {
    SNIPER2_SCORETYPE_KILLS = 0,
    SNIPER2_NUM_SCORETYPES = 1,
};




class Sniper2_Multiplayer_Game {
public:
    static void Initialise();
    static void Update();
    static void Shutdown();
    static void Reset();
    static void AddConsoleCmdsAndVars();
    static void BeginMultiplayerMatch();
    static bool CheckMultiplayerMatchStatus();
    static void EndMultiplayerMatch();




    // match: 0x017DA030
    static bool IsMultiplayerMatchInProgress() { return s_bMultiplayerMatchInProgress; }
    static float GetMatchTimeRemaining();
    static float GetMatchEndTimeElapsed();
    // match: 0x017AB0C0
    static unsigned int GetEndGameState() { return s_uEndGameState; }
    // match: 0x01678D40
    static void SetEndGameState(unsigned int uEndGameState) { s_uEndGameState = uEndGameState; }
    // match: 0x01687DE0
    static void SetEndGameMessageSent() { s_bEndGameMessageSent = true; }
    static bool CheckOtherPlayerBackInLobby();
    static bool CheckOtherPlayerLeftLobby();
    static bool CheckOtherPlayerLobbyState(unsigned int uLobbyState);
    static unsigned int GetGameModeScoreType();
    static unsigned int GetGameModeScore(const Sniper2_PlayerInfo_Stats *pxPlayerStats);
    static void CalculateEndGameStats();
    static void AddPlayerToTeam(Sniper2_Settings::Team eTeam, unsigned int uPlayerGuid);
    static void RemovePlayerFromTeam(Sniper2_Settings::Team eTeam, unsigned int uPlayerGuid);
    static void DataUpdatedForTeam(Sniper2_Settings::Team eTeam);
    static void IncreaseTeamPoints(Sniper2_Settings::Team eTeam, unsigned int uPoints);
    static unsigned int GetTeamPoints(Sniper2_Settings::Team eTeam);
    static unsigned int GetTeamColour(Sniper2_Settings::Team eTeam);
    static unsigned int GetTeamPlayerIndex(Sniper2_Settings::Team eTeam, unsigned int uIndexInTeam);
    static unsigned int GetNumPlayersForTeam(Sniper2_Settings::Team eTeam);
    static Sniper2_Team_Player_Mapping_Data *GetTeamPlayerMappingData(Sniper2_Settings::Team eTeam, unsigned int uIndexInTeam);



    // match: 0x0166B760
    static Sniper2_Settings::Team GetWinningTeam() { return m_eWinningTeam; }
    // match: 0x01700500
    static void ResetRemainingEnemies() { s_iRemainingEnemies = -1; }
    // match: 0x01563B60
    static void SetRemainingEnemies(int iRemainingEnemies) { s_iRemainingEnemies = iRemainingEnemies; }
    // match: 0x015361C0
    static int GetRemainingHostileAI() { return s_iRemainingEnemies; }
    // match: 0x01536200
    static int GetKillTallyAutoTagThreshold() { return s_iKillTallyAutoTagThreshold; }
protected:
    static bool ShouldEndMultiplayerMatch();
    static bool CheckTimeLimit();
    static bool CheckScoreLimit();
    static bool CheckEmptyGame();
    static bool CheckAnyPlayerDied();
    static bool CheckAllPlayersIncapacitated();
    static bool Cmd_GetMVPName(unsigned int uIndex, bool bInterrogate, bool bHelp);
    static bool Cmd_GetMVPScore(unsigned int uIndex, bool bInterrogate, bool bHelp);
    static void CalculateRemainingEnemies();
    static bool s_bInitialised;
    static bool s_bMultiplayerMatchInProgress;
    static bool s_bAllPlayersLoadedIntoGame;
    static unsigned int s_uInitialPlayerCount;
    static bool s_bEndGameMessageSent;
    static bool s_bEndGameStatsCalculated;
    static unsigned int s_uEndGameState;
    static int s_iRemainingEnemies;
    static int s_iKillTallyAutoTagThreshold;
public:
    typedef Asura_Collection_ArrayWrapper<wchar_t,32> Sniper2_PlayerName_ArrayWrapper_Collection;
protected:
    static Asura_Collection_ArrayWrapper<wchar_t,32> m_aswzPlayerNameMVP;
    static float m_fMVPRatio;
    static Sniper2_Settings::Team m_eWinningTeam;
public:
    typedef Asura_Collection_ArrayWrapper<Sniper2_Multiplayer_Team *,2> Sniper2_Team_ArrayWrapper_Collection;
protected:
    static Asura_Collection_ArrayWrapper<Sniper2_Multiplayer_Team *,2> m_apxTeams;
};

























// guess: this header: the 22 modules with a copy are exactly those that read it
static unsigned int g_auFixedStats[4][3] = {
    { SNIPER2_STATID_TOTAL_MISSION_SCORE, SNIPER2_STATID_HIGHEST_SCORE_SNIPER_SHOT, SNIPER2_STATID_LONGEST_DISTANCE_SNIPER_SHOT },
    { SNIPER2_STATID_KILLS, SNIPER2_STATID_WAVES_COMPLETED, SNIPER2_STATID_PLAYER_REVIVALS },
    { SNIPER2_STATID_TOTAL_MISSION_SCORE, SNIPER2_STATID_PARTS_COLLECTED, SNIPER2_STATID_INVALID },
    { SNIPER2_STATID_TOTAL_MISSION_SCORE, SNIPER2_STATID_TAGGED_KILLS, SNIPER2_STATID_INVALID },
};

class Sniper2_Multiplayer_Team {
public:
    Sniper2_Multiplayer_Team(Sniper2_Settings::Team eTeam, unsigned int uMaxPlayers);
    ~Sniper2_Multiplayer_Team();
    void AddPlayer(unsigned int uPlayerGuid);
    void RemovePlayer(unsigned int uPlayerGuid);
    unsigned int GetPlayerMapping(unsigned int uTeamPlayerIndex) const;
    Sniper2_Team_Player_Mapping_Data *GetPlayerMappingData(unsigned int uTeamPlayerIndex) const;
    void Update();







    // match: 0x017AC110
    void DataUpdated() { m_bRequestUpdate = true; }
    // match: 0x017AC4D0
    unsigned int GetNumPlayers() const { return m_uNumPlayersInTeam; }
    // match: 0x017AC0A0
    void IncreaseTeamPoints(unsigned int uPoints) { m_uTeamPoints += uPoints; DataUpdated(); }
    // match: 0x017ABE10
    unsigned int GetTeamPoints() { return m_uTeamPoints; }
    // match: 0x017ABF60
    unsigned int GetTeamColour() { return m_uTeamColour; }
private:
    void SortPlayerMapping();
    static int LocalSortComparator(const void *pData1, const void *pData2);
    template <class T> static void AddTeamConsoleCmdsAndVars();
    template <class T> static void RemoveTeamConsoleCmdsAndVars();
    template <class T> static bool Cmd_GetTeamSize(unsigned int uIndex, bool bInterrogate, bool bHelp);
    template <class T> static bool Cmd_GetTeamPoints(unsigned int uIndex, bool bInterrogate, bool bHelp);
    template <class T> static bool Cmd_GetPlayerName(unsigned int uIndex, bool bInterrogate, bool bHelp);
    template <class T> static bool Cmd_GetPlayerKills(unsigned int uIndex, bool bInterrogate, bool bHelp);
    template <class T> static bool Cmd_PopulatePlayerIcon(unsigned int uIndex, bool bInterrogate, bool bHelp);
    template <class T> static bool Cmd_IsPlayerMarkerInScreen(unsigned int uIndex, bool bInterrogate, bool bHelp);
    template <class T> static bool Cmd_IsLocalPlayerLookingAtPlayer(unsigned int uIndex, bool bInterrogate, bool bHelp);
    /* 0x0000 */ bool m_bRequestUpdate;
    /* 0x0004 */ Sniper2_Settings::Team m_eTeam;
    /* 0x0008 */ unsigned int m_uMaxPlayers;
    /* 0x000C */ unsigned int m_uNumPlayersInTeam;
    /* 0x0010 */ unsigned int m_uTeamPoints;
    /* 0x0014 */ unsigned int m_uTeamColour;
    /* 0x0018 */ Sniper2_Team_Player_Mapping_Data *m_pxSortedPlayerMapping;
};
