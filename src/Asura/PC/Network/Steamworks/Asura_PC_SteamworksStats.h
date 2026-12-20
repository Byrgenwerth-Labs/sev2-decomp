#pragma once

#include "steam/steam_api.h"

template<class T> class Asura_PC_Steam_Callback;
class Asura_PC_SteamworksStats {
public:
    static void Initialise();
    static void Update();
    static void Shutdown();
    static bool IsInitComplete();
    static void StoreStats();
    static void UpdateAverageStat(const char *, float, float);
    static void ResetStats(const bool);
    template<class T> static bool SetStat(const char *, T);
    template<class T> static bool IncrementStat(const char *, T &);
    template<class T> static bool GetStat(const char *, T &);
private:
    static bool ConsoleCmd_ResetStatsAchievements(bool);
    static Asura_PC_Steam_Callback<UserStatsReceived_t> s_xCallback_StatsReceived;
    static void Callback_StatsReceived(const UserStatsReceived_t *const);
    static Asura_PC_Steam_Callback<UserStatsStored_t> s_xCallback_StatsStored;
    static void Callback_StatsStored(const UserStatsStored_t *const);
    static bool s_bStatsRequested;
    static bool s_bStatsReceived;
    static bool s_bStoreStats;
};

#include "Network/Steamworks/Asura_PC_Steamworks.h"
































// match: 0x017D8F80
template<class T>
bool Asura_PC_SteamworksStats::SetStat(const char *szStat, T xValue)
{
    bool bResult = false;

    if (s_bStatsReceived) {

        bResult = SteamUserStats()->SetStat(szStat, xValue);
        ASURA_ASSERT(bResult, "SetStat() failed - see output stream for more information");
    }

    return bResult;
}
// match: 0x017D9080
template<class T>
bool Asura_PC_SteamworksStats::IncrementStat(const char *szStat, T &xIncrement)
{
    bool bResult = false;

    if (s_bStatsReceived) {

        T xOld;
        if (GetStat(szStat, xOld)) {

            xIncrement += xOld;
            bResult = SteamUserStats()->SetStat(szStat, xIncrement);
            ASURA_ASSERT(bResult, "SetStat() failed - see output stream for more information");
        }
    }

    return bResult;
}
// match: 0x017D9470
template<class T>
bool Asura_PC_SteamworksStats::GetStat(const char *szStat, T &xStat)
{
    bool bResult = false;

    if (s_bStatsReceived) {

        bResult = SteamUserStats()->GetStat(szStat, &xStat);
        ASURA_ASSERT(bResult, "GetStat() failed - see output stream for more information");
    }

    return bResult;
}
