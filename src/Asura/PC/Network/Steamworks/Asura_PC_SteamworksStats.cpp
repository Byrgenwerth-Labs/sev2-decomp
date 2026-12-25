#include "Asura_PC_SteamworksStats.h"
#include "Interface/Asura_CommandConsole.h"
#include "Debugging/Asura_Logfile.h"

// data: 0x01E61C20
bool Asura_PC_SteamworksStats::s_bStatsRequested = false;
// data: 0x01E61C21
bool Asura_PC_SteamworksStats::s_bStatsReceived = false;
// data: 0x01E61C22
bool Asura_PC_SteamworksStats::s_bStoreStats = false;












// data: 0x01E61C28
Asura_PC_Steam_Callback<UserStatsReceived_t> Asura_PC_SteamworksStats::s_xCallback_StatsReceived(
    Callback_StatsReceived);
// data: 0x01E61C48
Asura_PC_Steam_Callback<UserStatsStored_t> Asura_PC_SteamworksStats::s_xCallback_StatsStored(Callback_StatsStored);



// match: 0x01422110
void Asura_PC_SteamworksStats::Initialise()
{
    s_xCallback_StatsReceived.Register(false);
    s_xCallback_StatsStored.Register(false);



    Asura_CommandConsole::AddCmd(L"Network.Steam.ResetStatsAchievements", ConsoleCmd_ResetStatsAchievements);

}
// match: 0x01422190
void Asura_PC_SteamworksStats::Update()
{
    if (Asura_PC_Steamworks::IsInitialised()) {


        if (!s_bStatsRequested) {

            if (SteamUserStats()) {

                if (SteamUserStats()->RequestCurrentStats()) {

                    s_bStatsRequested = true;
                }
            }
        } else {

            if (s_bStatsReceived && s_bStoreStats) {

                SteamUserStats()->StoreStats();
                s_bStoreStats = false;
            }
        }
    }
}
// match: 0x014222C0
void Asura_PC_SteamworksStats::Shutdown()
{
    s_xCallback_StatsReceived.Unregister();
    s_xCallback_StatsStored.Unregister();
}
// match: 0x01422320
bool Asura_PC_SteamworksStats::IsInitComplete()
{
    return s_bStatsReceived;
}
// match: 0x01422360
void Asura_PC_SteamworksStats::StoreStats()
{
    s_bStoreStats = true;
}
// match: 0x014223A0
void Asura_PC_SteamworksStats::ResetStats(const bool bAndAchievements)
{
    if (s_bStatsReceived) {

        SteamUserStats()->ResetAllStats(bAndAchievements);
    }
    StoreStats();
}
// match: 0x01422440
bool Asura_PC_SteamworksStats::ConsoleCmd_ResetStatsAchievements(bool bHelp)
{
    if (bHelp) {

        Asura_CommandConsole::Printf(L"Resets steamworks stats and achievements for current game and user.");

    } else {

        ResetStats(true);
    }
    return true;
}

// match: 0x014224B0
void Asura_PC_SteamworksStats::UpdateAverageStat(const char *szStat, float fIncrement, float fTimeIncrement)
{
    if (s_bStatsReceived) {

        SteamUserStats()->UpdateAvgRateStat(szStat, fIncrement, Asura_Maths::FtoD(fTimeIncrement));
    }
}
// match: 0x01422570
void Asura_PC_SteamworksStats::Callback_StatsReceived(const UserStatsReceived_t *const pxParam)
{

    CGameID xGameID(SteamUtils()->GetAppID());
    if (xGameID.ToUint64() == pxParam->m_nGameID) {

        if (pxParam->m_eResult == k_EResultOK) {

            s_bStatsReceived = true;
            ASURA_OUTPUT_TO_DEBUGGER("Steamworks callback : Stats received ok\n");
        }
    }
}
// match: 0x01422760
void Asura_PC_SteamworksStats::Callback_StatsStored(const UserStatsStored_t *const pxParam)
{

    CGameID xGameID(SteamUtils()->GetAppID());
    if (xGameID.ToUint64() == pxParam->m_nGameID) {

        if (pxParam->m_eResult == k_EResultOK) {

            ASURA_OUTPUT_TO_DEBUGGER("Steamworks callback : Stats stored ok\n");

        } else if (pxParam->m_eResult == k_EResultInvalidParam) {



            ASURA_OUTPUT_TO_DEBUGGER("Steamworks callback : Stats bad param\n");

            UserStatsReceived_t callback;
            callback.m_eResult = k_EResultOK;
            callback.m_nGameID = xGameID.ToUint64();
            Callback_StatsReceived(&callback);

        } else {

            ASURA_OUTPUT_TO_DEBUGGER("Steamworks callback : Stats store failed\n");
        }
    }
}
