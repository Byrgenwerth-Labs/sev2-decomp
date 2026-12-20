#pragma once

#include "steam/SteamClientpublic.h"
struct LeaderboardEntry_t;
struct UserStatsReceived_t {
    enum { k_iCallback = 1101 };
    unsigned __int64 m_nGameID;
    EResult m_eResult;
    CSteamID m_steamIDUser;
};

struct UserStatsStored_t {
    enum { k_iCallback = 1102 };
    unsigned __int64 m_nGameID;
    EResult m_eResult;
};

enum ELeaderboardSortMethod {
    k_ELeaderboardSortMethodNone = 0,
    k_ELeaderboardSortMethodAscending = 1,
    k_ELeaderboardSortMethodDescending = 2
};

enum ELeaderboardDisplayType {
    k_ELeaderboardDisplayTypeNone = 0,
    k_ELeaderboardDisplayTypeNumeric = 1,
    k_ELeaderboardDisplayTypeTimeSeconds = 2,
    k_ELeaderboardDisplayTypeTimeMilliSeconds = 3
};

enum ELeaderboardUploadScoreMethod {
    k_ELeaderboardUploadScoreMethodNone = 0,
    k_ELeaderboardUploadScoreMethodKeepBest = 1,
    k_ELeaderboardUploadScoreMethodForceUpdate = 2
};

enum ELeaderboardDataRequest {
    k_ELeaderboardDataRequestGlobal = 0,
    k_ELeaderboardDataRequestGlobalAroundUser = 1,
    k_ELeaderboardDataRequestFriends = 2,
    k_ELeaderboardDataRequestUsers = 3
};

class ISteamUserStats {
public:
    virtual bool RequestCurrentStats() = 0;
    virtual bool GetStat(const char *, int *) = 0;
    virtual bool GetStat(const char *, float *) = 0;
    virtual bool SetStat(const char *, int) = 0;
    virtual bool SetStat(const char *, float) = 0;
    virtual bool UpdateAvgRateStat(const char *, float, double) = 0;
    virtual bool GetAchievement(const char *, bool *) = 0;
    virtual bool SetAchievement(const char *) = 0;
    virtual bool ClearAchievement(const char *) = 0;
    virtual bool GetAchievementAndUnlockTime(const char *, bool *, unsigned int *) = 0;
    virtual bool StoreStats() = 0;
    virtual int GetAchievementIcon(const char *) = 0;
    virtual const char *GetAchievementDisplayAttribute(const char *, const char *) = 0;
    virtual bool IndicateAchievementProgress(const char *, unsigned int, unsigned int) = 0;
    virtual unsigned __int64 RequestUserStats(CSteamID) = 0;
    virtual bool GetUserStat(CSteamID, const char *, int *) = 0;
    virtual bool GetUserStat(CSteamID, const char *, float *) = 0;
    virtual bool GetUserAchievement(CSteamID, const char *, bool *) = 0;
    virtual bool GetUserAchievementAndUnlockTime(CSteamID, const char *, bool *, unsigned int *) = 0;
    virtual bool ResetAllStats(bool) = 0;
    virtual unsigned __int64 FindOrCreateLeaderboard(const char *, ELeaderboardSortMethod, ELeaderboardDisplayType) = 0;
    virtual unsigned __int64 FindLeaderboard(const char *) = 0;
    virtual const char *GetLeaderboardName(unsigned __int64) = 0;
    virtual int GetLeaderboardEntryCount(unsigned __int64) = 0;
    virtual ELeaderboardSortMethod GetLeaderboardSortMethod(unsigned __int64) = 0;
    virtual ELeaderboardDisplayType GetLeaderboardDisplayType(unsigned __int64) = 0;
    virtual unsigned __int64 DownloadLeaderboardEntries(unsigned __int64, ELeaderboardDataRequest, int, int) = 0;
    virtual unsigned __int64 DownloadLeaderboardEntriesForUsers(unsigned __int64, CSteamID *, int) = 0;
    virtual bool GetDownloadedLeaderboardEntry(unsigned __int64, int, LeaderboardEntry_t *, int *, int) = 0;
    virtual unsigned __int64 UploadLeaderboardScore(unsigned __int64, ELeaderboardUploadScoreMethod, int, const int *, int) = 0;
    virtual unsigned __int64 AttachLeaderboardUGC(unsigned __int64, unsigned __int64) = 0;
    virtual unsigned __int64 GetNumberOfCurrentPlayers() = 0;
    virtual unsigned __int64 RequestGlobalAchievementPercentages() = 0;
    virtual int GetMostAchievedAchievementInfo(char *, unsigned int, float *, bool *) = 0;
    virtual int GetNextMostAchievedAchievementInfo(int, char *, unsigned int, float *, bool *) = 0;
    virtual bool GetAchievementAchievedPercent(const char *, float *) = 0;
    virtual unsigned __int64 RequestGlobalStats(int) = 0;
    virtual bool GetGlobalStat(const char *, __int64 *) = 0;
    virtual bool GetGlobalStat(const char *, double *) = 0;
    virtual int GetGlobalStatHistory(const char *, __int64 *, unsigned int) = 0;
    virtual int GetGlobalStatHistory(const char *, double *, unsigned int) = 0;
};
