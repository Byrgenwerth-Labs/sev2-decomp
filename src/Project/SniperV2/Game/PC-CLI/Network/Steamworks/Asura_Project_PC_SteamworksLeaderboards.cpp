#include "Network/Steamworks/Asura_PC_SteamworksLeaderboards.h"
#include "Network/Steamworks/Asura_PC_SteamworksStats.h"

















// match: 0x017D96A0
const char *Asura_PC_SteamworksLeaderboards::Project_GetBoardName(unsigned int uLeaderboardIndex)
{
    return NULL;
}
// match: 0x017D96D0
ELeaderboardSortMethod Asura_PC_SteamworksLeaderboards::Project_GetBoardSortType(unsigned int uLeaderboardIndex)
{
    return k_ELeaderboardSortMethodNone;
}
// match: 0x017D9700
ELeaderboardDisplayType Asura_PC_SteamworksLeaderboards::Project_GetBoardDisplayType(unsigned int uLeaderboardIndex)
{
    return k_ELeaderboardDisplayTypeNone;
}
// match: 0x017D9730
ELeaderboardUploadScoreMethod Asura_PC_SteamworksLeaderboards::Project_GetBoardUpdateType(unsigned int uLeaderboardIndex)
{
    return k_ELeaderboardUploadScoreMethodNone;
}
// match: 0x017D9760
unsigned int Asura_PC_SteamworksLeaderboards::Project_GetUserUintStat(unsigned int uLeaderboard, unsigned int uColumn)
{
    return 0;
}
// match: 0x017D9790
float Asura_PC_SteamworksLeaderboards::Project_GetUserFloatStat(unsigned int uLeaderboard, unsigned int uColumn)
{
    return 0.0f;
}
// match: 0x017D97C0
int Asura_PC_SteamworksLeaderboards::Project_GetScore(bool bDisconnectedEarly, unsigned int uMyGuid, unsigned int uLeaderboardIndex, unsigned int uColumn)
{
    return 0;
}
// match: 0x017D97F0
void Asura_PC_SteamworksLeaderboards::Project_PreWrite()
{

}
// match: 0x017D9820
void Asura_PC_SteamworksLeaderboards::Project_PostWrite()
{
    Asura_PC_SteamworksStats::StoreStats();
}
