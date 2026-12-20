#include "Network/Sniper2_Stats.h"
#include "Core/Asura_HashedLocalisedText.h"
#include "Interface/Asura_CommandConsole.h"

// data: 0x01A37DD0
Sniper2_Stat_Data Sniper2_Stats::s_axStats[SNIPER2_MAX_NUM_STATID] = {
    { 1000, 1, 0xB4DF2195, "SNIPER2_STAT_PLAYED_TIME", { 0 } },
    { 1001, 0, 0x00000000, "SNIPER2_STAT_CURRENT_EXP", { 0 } },
    { 1002, 0, 0x00000000, "SNIPER2_STAT_TOTAL_EXP", { 0 } },
    { 1003, 0, 0x00000000, "SNIPER2_STAT_RANK", { 0 } },
    { 1004, 0, 0x15D2E572, "SNIPER2_STAT_KILLS", { 0 } },
    { 1005, 0, 0x00000000, "SNIPER2_STAT_DEATHS", { 0 } },
    { 1006, 0, 0x00000000, "SNIPER2_STAT_NON_AI_KILLS", { 0 } },
    { 1007, 0, 0x00000000, "SNIPER2_STAT_NON_AI_DEATHS", { 0 } },
    { 1008, 0, 0x00000000, "SNIPER2_STAT_DOGTAGS", { 0 } },
    { 1009, 0, 0x7F5E37C0, "SNIPER2_STAT_NUM_OF_MATCHES", { 0 } },
    { 1010, 0, 0xC08F5508, "PLACEHOLDER", { 0 } },
    { 1011, 0, 0x1640F32F, "PLACEHOLDER", { 0 } },
    { 1012, 0, 0x32BCC454, "PLACEHOLDER", { 0 } },
    { 1013, 0, 0xF0772ED0, "PLACEHOLDER", { 0 } },
    { 1014, 0, 0x5F280D7F, "PLACEHOLDER", { 0 } },
    { 1015, 0, 0xC4E05EEF, "PLACEHOLDER", { 0 } },
    { 1016, 0, 0xEA0B7081, "PLACEHOLDER", { 0 } },
    { 1017, 0, 0x6038A343, "PLACEHOLDER", { 0 } },
    { 1018, 0, 0x0189CBE8, "PLACEHOLDER", { 0 } },
    { 1019, 0, 0x70F30A08, "PLACEHOLDER", { 0 } },
    { 1020, 0, 0x068480F9, "PLACEHOLDER", { 0 } },
    { 1021, 0, 0x31953969, "PLACEHOLDER", { 0 } },
    { 1022, 0, 0xAD0D891A, "PLACEHOLDER", { 0 } },
    { 1023, 0, 0x27D8D8C8, "PLACEHOLDER", { 0 } },
    { 1024, 0, 0xE15A69F6, "PLACEHOLDER", { 0 } },
    { 1025, 0, 0x2A32E9F4, "PLACEHOLDER", { 0 } },
    { 1026, 0, 0x992DFCA8, "PLACEHOLDER", { 0 } },
    { 1027, 0, 0xAA771A6D, "PLACEHOLDER", { 0 } },
    { 1028, 0, 0x00000000, "PLACEHOLDER", { 0 } },
    { 1029, 0, 0x5CF3FD43, "PLACEHOLDER", { 0 } },
    { 1030, 0, 0xCDC11980, "PLACEHOLDER", { 0 } },
    { 1031, 0, 0x23D1A0C4, "PLACEHOLDER", { 0 } },
    { 1032, 0, 0xA06E4B7F, "PLACEHOLDER", { 0 } },
    { 1033, 0, 0x3987DE3B, "PLACEHOLDER", { 0 } },
    { 1034, 0, 0xA06E4B7F, "PLACEHOLDER", { 0 } },
    { 1035, 0, 0x48CE5B91, "PLACEHOLDER", { 0 } },
    { 1036, 0, 0x86F96B18, "PLACEHOLDER", { 0 } },
    { 1037, 0, 0x499D3DBE, "PLACEHOLDER", { 0 } },
    { 1038, 0, 0xF0772ED0, "PLACEHOLDER", { 0 } },
    { 1039, 0, 0x5BB29272, "PLACEHOLDER", { 0 } },
    { 1040, 0, 0x0189CBE8, "PLACEHOLDER", { 0 } },
    { 1041, 0, 0xD468CE18, "PLACEHOLDER", { 0 } },
    { 1042, 0, 0x39EC1938, "PLACEHOLDER", { 0 } },
    { 1043, 0, 0x697B8ED1, "PLACEHOLDER", { 0 } },
    { 1044, 0, 0x93289C3C, "PLACEHOLDER", { 0 } },
    { 1045, 0, 0xE46409D5, "PLACEHOLDER", { 0 } },
    { 1046, 0, 0xE52617B4, "PLACEHOLDER", { 0 } },
    { 1047, 0, 0xC9ABBED6, "PLACEHOLDER", { 0 } },
    { 1048, 0, 0x131C5B53, "PLACEHOLDER", { 0 } },
    { 1049, 0, 0xDB6FF01C, "PLACEHOLDER", { 0 } },
    { 1050, 0, 0x90C205CD, "PLACEHOLDER", { 0 } },
    { 1051, 0, 0xFB1DDF80, "PLACEHOLDER", { 0 } },
    { 1052, 0, 0x908632A0, "PLACEHOLDER", { 0 } },
    { 1053, 0, 0xD92EF722, "PLACEHOLDER", { 0 } },
    { 1054, 0, 0xDCDBD0EE, "PLACEHOLDER", { 0 } },
    { 1055, 0, 0x22E117CD, "PLACEHOLDER", { 0 } },
    { 1056, 0, 0x74B749AE, "PLACEHOLDER", { 0 } },
    { 1057, 0, 0x12CD2E03, "PLACEHOLDER", { 0 } },
    { 1058, 0, 0x31953969, "PLACEHOLDER", { 0 } },
    { 1059, 0, 0xD9E636C9, "PLACEHOLDER", { 0 } },
    { 1060, 0, 0x8092B223, "PLACEHOLDER", { 0 } },
    { 1061, 0, 0xF96ECBBE, "PLACEHOLDER", { 0 } },
    { 1062, 0, 0xF45AAC80, "PLACEHOLDER", { 0 } },
    { 1063, 0, 0x3F6629FB, "PLACEHOLDER", { 0 } },
    { 1064, 0, 0x00000000, "PLACEHOLDER", { 0 } },
    { 1065, 0, 0x70F30A08, "PLACEHOLDER", { 0 } },
    { 1066, 0, 0x4B9C67D6, "PLACEHOLDER", { 0 } },
    { 1067, 0, 0xB4DF2195, "PLACEHOLDER", { 0 } },
    { 1068, 0, 0x110DC682, "PLACEHOLDER", { 0 } },
    { 1069, 0, 0x37E9CA89, "PLACEHOLDER", { 0 } },
    { 1070, 0, 0xAA771A6D, "PLACEHOLDER", { 0 } },
    { 1071, 0, 0x00000000, "PLACEHOLDER", { 0 } },
    { 1072, 0, 0x00000000, "PLACEHOLDER", { 0 } },
    { 1073, 0, 0x00000000, "PLACEHOLDER", { 0 } },
    { 1074, 0, 0x8C087F2E, "PLACEHOLDER", { 0 } },
    { 1075, 0, 0x2C22291B, "PLACEHOLDER", { 0 } },
    { 1076, 0, 0x23D1A0C4, "PLACEHOLDER", { 0 } },
    { 1077, 0, 0x619CA3D3, "PLACEHOLDER", { 0 } },
};

// match: 0x0168E930
void Sniper2_Stats::AddConsoleCmdsAndVars()
{
    Asura_CommandConsole::AddCmd(L"Sniper2.Stats.IsInitComplete", Cmd_IsInitComplete);
    Asura_CommandConsole::AddCmd(L"Sniper2.Stats.ResetAllStats", Cmd_ResetAllStats);
}
// match: 0x0168E9A0
bool Sniper2_Stats::IsInitComplete() { return Platform_IsInitComplete(); }
// match: 0x0168E9F0
void Sniper2_Stats::StoreStats() { Platform_StoreStats(); }
// match: 0x0168EA40
void Sniper2_Stats::ResetStats(const bool bAndAchievements)
{
    ResetCachedStats();
    Platform_ResetStats(bAndAchievements);
}
// match: 0x0168EAA0
void Sniper2_Stats::SetStat(unsigned int uStatID, int iValue)
{
    SetCachedStat(uStatID, iValue);
    Platform_SetStat(uStatID, iValue);
}
// match: 0x0168EB10
void Sniper2_Stats::IncrementStat(unsigned int uStatID, int iIncrement)
{
    SetCachedStat(uStatID, GetCachedIntStat(uStatID) + iIncrement);
    Platform_IncrementStat(uStatID, iIncrement);
}
// match: 0x0168EB90
void Sniper2_Stats::SetStat(unsigned int uStatID, float fValue)
{
    SetCachedStat(uStatID, fValue);
    Platform_SetStat(uStatID, fValue);
}
// match: 0x0168EC00
void Sniper2_Stats::IncrementStat(unsigned int uStatID, float fIncrement)
{
    SetCachedStat(uStatID, GetCachedFloatStat(uStatID) + fIncrement);
    Platform_IncrementStat(uStatID, fIncrement);
}
// match: 0x0168EC80
int Sniper2_Stats::GetIntStat(unsigned int uStatID) { return Platform_GetIntStat(uStatID); }
// match: 0x0168ECD0
float Sniper2_Stats::GetFloatStat(unsigned int uStatID) { return Platform_GetFloatStat(uStatID); }
// match: 0x0168ED20
unsigned int Sniper2_Stats::GetStatTypeFromStatID(unsigned int uStatID) { return Platform_GetStatTypeFromStatID(uStatID); }
// match: 0x0168ED70
const char *Sniper2_Stats::GetStatNameFromStatID(unsigned int uStatID) { return Platform_GetStatNameFromStatID(uStatID); }

































// match: 0x0168EDC0
// Sniper2_Stats::GetLocalisedNameFromStatID
const wchar_t *Sniper2_Stats::GetLocalisedNameFromStatID(unsigned int uStatID)
{
    ASURA_ASSERT((uStatID >= SNIPER2_STATID_MIN) && (uStatID < SNIPER2_MAX_STATID), "Unexpected Stat ID");
    if (uStatID >= SNIPER2_STATID_MIN && uStatID < SNIPER2_MAX_STATID) {
        unsigned int uLocNameHashID = s_axStats[uStatID - SNIPER2_STATID_MIN].m_uVisibleNameHashID;
        if (Asura_HashedLocalisedText::IsValidString(0x33155F, uLocNameHashID)) {
            return Asura_HashedLocalisedText::GetString(0x33155F, uLocNameHashID);
        }
    }
    return NULL;
}

// match: 0x0168EEE0
// Sniper2_Stats::Cmd_IsInitComplete
bool Sniper2_Stats::Cmd_IsInitComplete(bool bHelp)
{
    if (bHelp) {
        Asura_CommandConsole::PrintRaw(L"Return true if stats have been successfully downloaded from steam.");
    }
    else {
        Asura_CommandConsole::PrintRaw(IsInitComplete() ? L"1" : L"0");
    }
    return true;
}

// match: 0x0168EF80
// Sniper2_Stats::Cmd_ResetAllStats
bool Sniper2_Stats::Cmd_ResetAllStats(bool bHelp)
{
    if (bHelp) {
        Asura_CommandConsole::PrintRaw(L"Resets players stats stored remotely.");
    }
    else {
        ResetStats(false);
    }
    return true;
}

// match: 0x0168EFF0
// Sniper2_Stats::ResetCachedStats
void Sniper2_Stats::ResetCachedStats()
{
    for (unsigned int u = 0; u < SNIPER2_MAX_NUM_STATID; ++u) {
        s_axStats[u].m_xDataStorage.m_iIntValue = 0;
    }
}









// match: 0x0168F060
void Sniper2_Stats::SetCachedStat(unsigned int uStatID, int iValue)
{
    ASURA_ASSERT((uStatID >= SNIPER2_STATID_MIN) && (uStatID < SNIPER2_MAX_STATID), "Invalid stat ID, ignored");
    if (uStatID >= SNIPER2_STATID_MIN && uStatID < SNIPER2_MAX_STATID) {
        unsigned int uIndex = uStatID - SNIPER2_STATID_MIN;

        ASURA_ASSERT(s_axStats[uIndex].m_uStatType == SNIPER2_STAT_INT, "Invalid stat type, incorrect description or data");
        s_axStats[uIndex].m_xDataStorage.m_iIntValue = iValue;
    }
}
// match: 0x0168F1B0
void Sniper2_Stats::SetCachedStat(unsigned int uStatID, float fValue)
{
    ASURA_ASSERT((uStatID >= SNIPER2_STATID_MIN) && (uStatID < SNIPER2_MAX_STATID), "Invalid stat ID, ignored");
    if (uStatID >= SNIPER2_STATID_MIN && uStatID < SNIPER2_MAX_STATID) {
        unsigned int uIndex = uStatID - SNIPER2_STATID_MIN;

        ASURA_ASSERT(s_axStats[uIndex].m_uStatType == SNIPER2_STAT_FLOAT, "Invalid stat type, incorrect description or data");
        s_axStats[uIndex].m_xDataStorage.m_fFloatValue = fValue;
    }
}
// match: 0x0168F300
int Sniper2_Stats::GetCachedIntStat(unsigned int uStatID)
{
    ASURA_ASSERT((uStatID >= SNIPER2_STATID_MIN) && (uStatID < SNIPER2_MAX_STATID), "Invalid stat ID, ignored");
    if (uStatID >= SNIPER2_STATID_MIN && uStatID < SNIPER2_MAX_STATID) {
        unsigned int uIndex = uStatID - SNIPER2_STATID_MIN;

        ASURA_ASSERT(s_axStats[uIndex].m_uStatType == SNIPER2_STAT_INT, "Invalid stat type, incorrect description or data");
        return s_axStats[uIndex].m_xDataStorage.m_iIntValue;
    }
    return 0;
}

// match: 0x0168F450
float Sniper2_Stats::GetCachedFloatStat(unsigned int uStatID)
{
    ASURA_ASSERT((uStatID >= SNIPER2_STATID_MIN) && (uStatID < SNIPER2_MAX_STATID), "Invalid stat ID, ignored");
    if (uStatID >= SNIPER2_STATID_MIN && uStatID < SNIPER2_MAX_STATID) {
        unsigned int uIndex = uStatID - SNIPER2_STATID_MIN;

        ASURA_ASSERT(s_axStats[uIndex].m_uStatType == SNIPER2_STAT_FLOAT, "Invalid stat type, incorrect description or data");
        return s_axStats[uIndex].m_xDataStorage.m_fFloatValue;
    }
    return 0.0f;
}
