#pragma once

#include "Core/Sniper2_Settings.h"

template <typename T1, int N1> class Asura_Collection_ArrayWrapper;
class Sniper2_Multiplayer_Team;
class Sniper2_PlayerInfo_Stats;
class Sniper2_Team_Player_Mapping_Data;

// pdbx: 0x24765, 1 bytes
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
    static unsigned int GetEndGameState();
    // match: 0x01678D40
    static void SetEndGameState(unsigned int uEndGameState) { s_uEndGameState = uEndGameState; }
    static void SetEndGameMessageSent();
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
    static void ResetRemainingEnemies() { s_iRemainingEnemies = -1; }
    static void SetRemainingEnemies(int iRemainingEnemies);
    static int GetRemainingHostileAI();
    static int GetKillTallyAutoTagThreshold();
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
// pdbx: 0xA752, 28 bytes
class Sniper2_Multiplayer_Team {
public:
    Sniper2_Multiplayer_Team(Sniper2_Settings::Team eTeam, unsigned int uMaxPlayers);
    ~Sniper2_Multiplayer_Team();
    void AddPlayer(unsigned int uPlayerGuid);
    void RemovePlayer(unsigned int uPlayerGuid);
    unsigned int GetPlayerMapping(unsigned int uTeamPlayerIndex) const;
    Sniper2_Team_Player_Mapping_Data *GetPlayerMappingData(unsigned int uTeamPlayerIndex) const;
    void Update();
    void DataUpdated();
    unsigned int GetNumPlayers() const;
    void IncreaseTeamPoints(unsigned int uPoints);
    unsigned int GetTeamPoints();
    unsigned int GetTeamColour();
private:
    void SortPlayerMapping();
    static int LocalSortComparator(const void *pData1, const void *pData2);
    /* 0x0000 */ bool m_bRequestUpdate;
    /* 0x0004 */ Sniper2_Settings::Team m_eTeam;
    /* 0x0008 */ unsigned int m_uMaxPlayers;
    /* 0x000C */ unsigned int m_uNumPlayersInTeam;
    /* 0x0010 */ unsigned int m_uTeamPoints;
    /* 0x0014 */ unsigned int m_uTeamColour;
    /* 0x0018 */ Sniper2_Team_Player_Mapping_Data *m_pxSortedPlayerMapping;
};
