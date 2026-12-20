#pragma once

#include "steam/isteamuserstats.h"

class Asura_PC_SteamworksLeaderboard_Writer;

class Asura_PC_SteamworksLeaderboards {
public:
    static void StartWrite(bool, unsigned int);
    static bool UpdateWrite();
    static void CancelWrite();
    static const char *Project_GetBoardName(unsigned int);
    static ELeaderboardSortMethod Project_GetBoardSortType(unsigned int);
    static ELeaderboardDisplayType Project_GetBoardDisplayType(unsigned int);
    static ELeaderboardUploadScoreMethod Project_GetBoardUpdateType(unsigned int);
    static unsigned int Project_GetUserUintStat(unsigned int, unsigned int);
    static float Project_GetUserFloatStat(unsigned int, unsigned int);
    static unsigned int Project_GetRankedColumn(unsigned int);
    static float GetFixedpointFactor();
private:
    static int Project_GetScore(bool, unsigned int, unsigned int, unsigned int);
    static void Project_PreWrite();
    static void Project_PostWrite();
    static Asura_PC_SteamworksLeaderboard_Writer **s_ppxLeaderboardWriters;
    static int **s_ppiScores;
    static unsigned int *s_puLeaderboardsToWrite;
    static unsigned int s_uNumLeaderboardsToWrite;
};
