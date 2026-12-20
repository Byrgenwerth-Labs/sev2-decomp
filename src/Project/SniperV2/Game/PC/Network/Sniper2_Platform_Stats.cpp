#include "Network/Sniper2_Stats.h"
#include "Network/Steamworks/Asura_PC_SteamworksStats.h"













// match: 0x017D8940
bool Sniper2_Stats::Platform_IsInitComplete()
{

    if (Asura_PC_Steamworks::IsSteamworksEnabled()) {

        return Asura_PC_SteamworksStats::IsInitComplete();
    }


    return true;
}
// match: 0x017D89A0
void Sniper2_Stats::Platform_StoreStats()
{
    if (Asura_PC_Steamworks::IsSteamworksEnabled()) {

        Asura_PC_SteamworksStats::StoreStats();
    }




}
// match: 0x017D8A00
void Sniper2_Stats::Platform_ResetStats(const bool bAndAchievements)
{

    if (Asura_PC_Steamworks::IsSteamworksEnabled()) {

        Asura_PC_SteamworksStats::ResetStats(bAndAchievements);
    }

}
// match: 0x017D8A60
void Sniper2_Stats::Platform_SetStat(unsigned int uStatID, int iValue)
{
    if (Asura_PC_Steamworks::IsSteamworksEnabled()) {

        Asura_PC_SteamworksStats::SetStat(GetStatNameFromStatID(uStatID), iValue);
    }

}
// match: 0x017D8AD0
void Sniper2_Stats::Platform_IncrementStat(unsigned int uStatID, int iIncrement)
{
    if (Asura_PC_Steamworks::IsSteamworksEnabled()) {

        Asura_PC_SteamworksStats::IncrementStat(GetStatNameFromStatID(uStatID), iIncrement);
    }

}
// match: 0x017D8B40
void Sniper2_Stats::Platform_SetStat(unsigned int uStatID, float fValue)
{
    if (Asura_PC_Steamworks::IsSteamworksEnabled()) {

        Asura_PC_SteamworksStats::SetStat(GetStatNameFromStatID(uStatID), fValue);
    }

}
// match: 0x017D8BB0
void Sniper2_Stats::Platform_IncrementStat(unsigned int uStatID, float fIncrement)
{
    if (Asura_PC_Steamworks::IsSteamworksEnabled()) {

        Asura_PC_SteamworksStats::IncrementStat(GetStatNameFromStatID(uStatID), fIncrement);
    }

}
// match: 0x017D8C20
int Sniper2_Stats::Platform_GetIntStat(unsigned int uStatID)
{
    if (Asura_PC_Steamworks::IsSteamworksEnabled()) {

        int iResult = 0;
        Asura_PC_SteamworksStats::GetStat(GetStatNameFromStatID(uStatID), iResult);
        return iResult;
    }

    return GetCachedIntStat(uStatID);
}
// match: 0x017D8CF0
float Sniper2_Stats::Platform_GetFloatStat(unsigned int uStatID)
{
    if (Asura_PC_Steamworks::IsSteamworksEnabled()) {

        float fResult = 0.0f;
        Asura_PC_SteamworksStats::GetStat(GetStatNameFromStatID(uStatID), fResult);
        return fResult;
    }

    return GetCachedFloatStat(uStatID);
}

// match: 0x017D8DC0
unsigned int Sniper2_Stats::Platform_GetStatTypeFromStatID(unsigned int uStatID)
{
    ASURA_ASSERT((uStatID >= SNIPER2_STATID_MIN) && (uStatID < SNIPER2_MAX_STATID), "Unexpected Stat ID");
    if ((uStatID >= SNIPER2_STATID_MIN) && (uStatID < SNIPER2_MAX_STATID)) {

        return s_axStats[uStatID - SNIPER2_STATID_MIN].m_uStatType;
    }

    return SNIPER2_NUM_STAT_VAR_TYPES;
}
// match: 0x017D8EA0
const char *Sniper2_Stats::Platform_GetStatNameFromStatID(unsigned int uStatID)
{
    ASURA_ASSERT((uStatID >= SNIPER2_STATID_MIN) && (uStatID < SNIPER2_MAX_STATID), "Unexpected Stat ID");
    if ((uStatID >= SNIPER2_STATID_MIN) && (uStatID < SNIPER2_MAX_STATID)) {

        return s_axStats[uStatID - SNIPER2_STATID_MIN].m_pacStatName;
    }

    return NULL;
}
