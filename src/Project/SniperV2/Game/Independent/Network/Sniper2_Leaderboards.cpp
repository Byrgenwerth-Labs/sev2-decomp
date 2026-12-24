#include "Network/Sniper2_Leaderboards.h"
#include "Core/Asura_HashedLocalisedText.h"
#include "Core/Sniper2_PlayerStats.h"
#include "Core/Profile/Sniper2_PlayerProfile.h"
#include "Core/Sniper2_Settings.h"
#include "DLC/DLC_Assets/Sniper2_Asset_MetaData_Level.h"
#include "Network/Online/Asura_Leaderboards.h"
#include "Network/Sniper2_Stats.h"
#include "Blueprint/Asura_Blueprint.h"
#include "Camera/Asura_Camera.h"
#include "Collections/Asura_Collection_SortedVector.h"
#include "Collections/Asura_Collection_Map.h"
#include "Collections/Asura_Collection_HashTable.h"
#include "Core/Asura_Graph_Store.h"
#include "Core/Asura_Graph.h"
#include "Blueprint/Asura_Blueprint_System.h"
#include "Blueprint/Sniper2_Blueprint_HashIDs.h"
#include "steam/ISteamMatchmaking.h"

// data: 0x019FD0A0
static const unsigned int g_auLeaderboardNumStats[SNIPER2_NUM_LEADERBOARDS] = {
    14,
    12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12,
    12, 12, 12, 12, 12, 12, 12, 12, 12, 12,
    10, 10, 10,
    11, 11, 11,
    13, 13, 13
};
// data: 0x019FD148
static const unsigned int g_auLeaderboardTitleLocalisedTextHashID[SNIPER2_NUM_LEADERBOARDS] = {
    0x550CB7DB,
    0x61E04E22, 0x61E04E23, 0x61E04E24, 0x61E04E25, 0x61E04E26,
    0x61E04E27, 0x61E04E28, 0x61E04E29, 0x61E04E2A, 0xDA29764E, 0xDA29764F,
    0x61E04E23, 0x61E04E24, 0x61E04E25, 0x61E04E26, 0x61E04E27,
    0x61E04E28, 0x61E04E29, 0x61E04E2A, 0xDA29764E, 0xDA29764F,
    0x41EE22A1, 0x41EE22A1, 0x41EE22A1,
    0x23AE6118, 0x23AE6118, 0x23AE6118,
    0xE973BFEE, 0xE973BFEE, 0xE973BFEE
};
// data: 0x019FD1C4
static const unsigned int g_axLB1StatIDs[SNIPER2_NUM_LBCOLS_GENERAL] = {
    SNIPER2_STATID_TOTAL_MISSION_SCORE,
    SNIPER2_STATID_HIGHEST_MISSION_SCORE,
    SNIPER2_STATID_HIGHEST_SCORE_SNIPER_SHOT,
    SNIPER2_STATID_LONGEST_DISTANCE_SNIPER_SHOT,
    SNIPER2_STATID_TOTAL_DISTANCE_SNIPER_SHOT,
    SNIPER2_STATID_KILLS,
    SNIPER2_STATID_COVERT_KILLS,
    SNIPER2_STATID_KILL_TO_DEATH_RATIO,
    SNIPER2_STATID_HEADSHOTS,
    SNIPER2_STATID_EXPLOSIVE_KILLS,
    SNIPER2_STATID_TAGGED_KILLS,
    SNIPER2_STATID_TAG_ASSISTED_KILLS,
    SNIPER2_STATID_TIME_PLAYED,
    SNIPER2_STATID_BOTTLES_SHOT
};
// data: 0x019FD1FC
static const unsigned int g_axLB2StatIDs[SNIPER2_NUM_LBCOLS_CAMPAIGN_SOLO] = {
    SNIPER2_STATID_TOTAL_MISSION_SCORE,
    SNIPER2_STATID_HIGHEST_MISSION_SCORE,
    SNIPER2_STATID_HIGHEST_SCORE_SNIPER_SHOT,
    SNIPER2_STATID_TOTAL_SCORE_SNIPER_SHOT,
    SNIPER2_STATID_KILLS,
    SNIPER2_STATID_COVERT_KILLS,
    SNIPER2_STATID_KILL_TO_DEATH_RATIO,
    SNIPER2_STATID_LONGEST_DISTANCE_SNIPER_SHOT,
    SNIPER2_STATID_TOTAL_DISTANCE_SNIPER_SHOT,
    SNIPER2_STATID_TAGGED_KILLS,
    SNIPER2_STATID_TIME_PLAYED,
    SNIPER2_STATID_BOTTLES_SHOT
};
// data: 0x019FD22C
static const unsigned int g_axLB3StatIDs[SNIPER2_NUM_LBCOLS_CAMPAIGN_COOP] = {
    SNIPER2_STATID_TOTAL_MISSION_SCORE,
    SNIPER2_STATID_HIGHEST_MISSION_SCORE,
    SNIPER2_STATID_HIGHEST_SCORE_SNIPER_SHOT,
    SNIPER2_STATID_TOTAL_SCORE_SNIPER_SHOT,
    SNIPER2_STATID_KILLS,
    SNIPER2_STATID_COVERT_KILLS,
    SNIPER2_STATID_KILL_TO_DEATH_RATIO,
    SNIPER2_STATID_LONGEST_DISTANCE_SNIPER_SHOT,
    SNIPER2_STATID_TOTAL_DISTANCE_SNIPER_SHOT,
    SNIPER2_STATID_TAGGED_KILLS,
    SNIPER2_STATID_TIME_PLAYED,
    SNIPER2_STATID_BOTTLES_SHOT
};
// data: 0x019FD25C
static const unsigned int g_axLB4StatIDs[SNIPER2_NUM_LBCOLS_KILL_TALLY] = {
    SNIPER2_STATID_TOTAL_MISSION_SCORE,
    SNIPER2_STATID_HIGHEST_MISSION_SCORE,
    SNIPER2_STATID_HIGHEST_SCORE_SNIPER_SHOT,
    SNIPER2_STATID_TOTAL_SCORE_SNIPER_SHOT,
    SNIPER2_STATID_KILLS,
    SNIPER2_STATID_WAVES_COMPLETED,
    SNIPER2_STATID_TIME_BONUS,
    SNIPER2_STATID_TAGGED_KILLS,
    SNIPER2_STATID_LONGEST_DISTANCE_SNIPER_SHOT,
    SNIPER2_STATID_TOTAL_DISTANCE_SNIPER_SHOT
};
// data: 0x019FD11C
static const unsigned int g_axLB5StatIDs[SNIPER2_NUM_LBCOLS_BOMBINGRUN] = {
    SNIPER2_STATID_TOTAL_MISSION_SCORE,
    SNIPER2_STATID_HIGHEST_MISSION_SCORE,
    SNIPER2_STATID_HIGHEST_SCORE_SNIPER_SHOT,
    SNIPER2_STATID_TOTAL_SCORE_SNIPER_SHOT,
    SNIPER2_STATID_KILLS,
    SNIPER2_STATID_WAVES_COMPLETED,
    SNIPER2_STATID_TIME_SURVIVED,
    SNIPER2_STATID_TAGGED_KILLS,
    SNIPER2_STATID_LONGEST_DISTANCE_SNIPER_SHOT,
    SNIPER2_STATID_TOTAL_DISTANCE_SNIPER_SHOT,
    SNIPER2_STATID_PLAYER_REVIVALS
};
// data: 0x019FD284
static const unsigned int g_axLB6StatIDs[SNIPER2_NUM_LBCOLS_OVERWATCH] = {
    SNIPER2_STATID_TOTAL_MISSION_SCORE,
    SNIPER2_STATID_HIGHEST_MISSION_SCORE,
    SNIPER2_STATID_HIGHEST_SCORE_SNIPER_SHOT,
    SNIPER2_STATID_TOTAL_SCORE_SNIPER_SHOT,
    SNIPER2_STATID_KILLS,
    SNIPER2_STATID_COVERT_KILLS,
    SNIPER2_STATID_TIME_PLAYED,
    SNIPER2_STATID_TAGGED_KILLS,
    SNIPER2_STATID_TAG_ASSISTED_KILLS,
    SNIPER2_STATID_LONGEST_DISTANCE_SNIPER_SHOT,
    SNIPER2_STATID_TOTAL_DISTANCE_SNIPER_SHOT,
    SNIPER2_STATID_EXPLOSIVES_SHOT,
    SNIPER2_STATID_EXPLOSIVES_PLACED
};





































































// match: 0x01679270
unsigned int Sniper2_Leaderboards::GetAssociatedStatID(unsigned int uLeaderboard, unsigned int uColumn)
{

    if (uLeaderboard >= SNIPER2_NUM_LEADERBOARDS || uColumn >= g_auLeaderboardNumStats[uLeaderboard]) {

        ASURA_ASSERT(false, "invalid leaderboard or column");
        return 0;
    }

    switch (uLeaderboard) {


    case SNIPER2_LEADERBOARD_GENERAL: {
        return g_axLB1StatIDs[uColumn];
    }

    case SNIPER2_LEADERBOARD_CAMPAIGNSOLO_00:
    case SNIPER2_LEADERBOARD_CAMPAIGNSOLO_01:
    case SNIPER2_LEADERBOARD_CAMPAIGNSOLO_02:
    case SNIPER2_LEADERBOARD_CAMPAIGNSOLO_03:
    case SNIPER2_LEADERBOARD_CAMPAIGNSOLO_04:
    case SNIPER2_LEADERBOARD_CAMPAIGNSOLO_05:
    case SNIPER2_LEADERBOARD_CAMPAIGNSOLO_06:
    case SNIPER2_LEADERBOARD_CAMPAIGNSOLO_07:
    case SNIPER2_LEADERBOARD_CAMPAIGNSOLO_08:
    case SNIPER2_LEADERBOARD_CAMPAIGNSOLO_09:
    case SNIPER2_LEADERBOARD_CAMPAIGNSOLO_10: {
        return g_axLB2StatIDs[uColumn];
    }

    case SNIPER2_LEADERBOARD_CAMPAIGNCOOP_00:
    case SNIPER2_LEADERBOARD_CAMPAIGNCOOP_01:
    case SNIPER2_LEADERBOARD_CAMPAIGNCOOP_02:
    case SNIPER2_LEADERBOARD_CAMPAIGNCOOP_03:
    case SNIPER2_LEADERBOARD_CAMPAIGNCOOP_04:
    case SNIPER2_LEADERBOARD_CAMPAIGNCOOP_05:
    case SNIPER2_LEADERBOARD_CAMPAIGNCOOP_06:
    case SNIPER2_LEADERBOARD_CAMPAIGNCOOP_07:
    case SNIPER2_LEADERBOARD_CAMPAIGNCOOP_08:
    case SNIPER2_LEADERBOARD_CAMPAIGNCOOP_09: {
        return g_axLB3StatIDs[uColumn];
    }

    case SNIPER2_LEADERBOARD_KILLTALLY_00:
    case SNIPER2_LEADERBOARD_KILLTALLY_01:
    case SNIPER2_LEADERBOARD_KILLTALLY_02: {
        return g_axLB4StatIDs[uColumn];
    }

    case SNIPER2_LEADERBOARD_BOMBINGRUN_00:
    case SNIPER2_LEADERBOARD_BOMBINGRUN_01:
    case SNIPER2_LEADERBOARD_BOMBINGRUN_02: {
        return g_axLB5StatIDs[uColumn];
    }

    case SNIPER2_LEADERBOARD_OVERWATCH_00:
    case SNIPER2_LEADERBOARD_OVERWATCH_01:
    case SNIPER2_LEADERBOARD_OVERWATCH_02: {
        return g_axLB6StatIDs[uColumn];
    }

    default: {
        ASURA_ASSERT(false, "unexpected leaderboard");
        return 0;
    }
    }
}



// match: 0x01679470
unsigned int Sniper2_Leaderboards::GetStatResultById(unsigned int uStatID, unsigned int uPlayerID)
{
    switch (uStatID) {

    case SNIPER2_STATID_NUM_OF_MATCHES:
        return 1;
    case SNIPER2_STATID_KILLS:
        return Sniper2_PlayerStats_System::GetSessionStats().GetStat(SNIPER2_SD_KILLS);
    case SNIPER2_STATID_DEATHS:
        return Sniper2_PlayerStats_System::GetSessionStats().GetStat(SNIPER2_SD_DEATHS);
    case SNIPER2_STATID_HIGHEST_MISSION_SCORE:
        return Sniper2_PlayerStats_System::GetSessionStats().GetStat(SNIPER2_SD_TOTALPOINTS);
    case SNIPER2_STATID_TOTAL_MISSION_SCORE:
        return Sniper2_PlayerStats_System::GetSessionStats().GetStat(SNIPER2_SD_TOTALPOINTS);
    case SNIPER2_STATID_HIGHEST_SCORE_SNIPER_SHOT:
        return Sniper2_PlayerStats_System::GetSessionStats().GetStat(SNIPER2_SD_SNIPEBESTPOINTS);
    case SNIPER2_STATID_TOTAL_SCORE_SNIPER_SHOT:
        return Sniper2_PlayerStats_System::GetSessionStats().GetStat(SNIPER2_SD_SNIPETOTALPOINTS);
    case SNIPER2_STATID_LONGEST_DISTANCE_SNIPER_SHOT:
        return Asura_Maths::FloatToInt_Ceil(Sniper2_PlayerStats_System::GetSessionStats().GetStat(SNIPER2_SC_SNIPEBESTRANGE));
    case SNIPER2_STATID_TOTAL_DISTANCE_SNIPER_SHOT:
        return Asura_Maths::FloatToInt_Ceil(Sniper2_PlayerStats_System::GetSessionStats().GetStat(SNIPER2_SC_SNIPETOTALRANGE));
    case SNIPER2_STATID_COVERT_KILLS:
        return Sniper2_PlayerStats_System::GetSessionStats().GetStat(SNIPER2_SD_COVERTKILLS);
    case SNIPER2_STATID_HEADSHOTS:
        return Sniper2_PlayerStats_System::GetSessionStats().GetStat(SNIPER2_SD_SNIPEKILLS_HEAD);
    case SNIPER2_STATID_EXPLOSIVE_KILLS:
        return Sniper2_PlayerStats_System::GetSessionStats().GetStat(SNIPER2_SD_EXPLOSIVEKILLS);
    case SNIPER2_STATID_TAGGED_KILLS:
        return Sniper2_PlayerStats_System::GetSessionStats().GetStat(SNIPER2_SD_SNIPEKILLS_SOLOTAGGED);
    case SNIPER2_STATID_TAG_ASSISTED_KILLS:
        return Sniper2_PlayerStats_System::GetSessionStats().GetStat(SNIPER2_SD_SNIPEKILLS_COOPTAGGED);
    case SNIPER2_STATID_TIME_PLAYED:
        return Sniper2_PlayerStats_System::GetSessionStats().GetStat(SNIPER2_SD_TIME_PLAYED);
    case SNIPER2_STATID_BOTTLES_SHOT:
        return Sniper2_PlayerStats_System::GetSessionStats().GetStat(SNIPER2_SD_BOTTLES_SHOT);
    case SNIPER2_STATID_WAVES_COMPLETED:
        return Sniper2_PlayerStats_System::GetSessionStats().GetStat(SNIPER2_SD_WAVES_COMPLETED);
    case SNIPER2_STATID_TIME_SURVIVED:
        return Sniper2_PlayerStats_System::GetSessionStats().GetStat(SNIPER2_SD_TIME_PLAYED);
    case SNIPER2_STATID_PLAYER_REVIVALS:
        return Sniper2_PlayerStats_System::GetSessionStats().GetStat(SNIPER2_SD_RESUS_COOP);
    case SNIPER2_STATID_TIME_BONUS:
        return Sniper2_PlayerStats_System::GetSessionStats().GetStat(SNIPER2_SD_TIME_BONUS);
    case SNIPER2_STATID_PERFECT_ROUNDS:
        return Sniper2_PlayerStats_System::GetSessionStats().GetStat(SNIPER2_SD_PERFECT_ROUNDS);
    case SNIPER2_STATID_EXPLOSIVES_PLACED:
        return Sniper2_PlayerStats_System::GetSessionStats().GetStat(SNIPER2_SD_TNTPLACED);
    case SNIPER2_STATID_EXPLOSIVES_SHOT:
        return Sniper2_PlayerStats_System::GetSessionStats().GetStat(SNIPER2_SD_REMOTEDETONATIONS);
    case SNIPER2_STATID_NUM_ENEMIES_TAGGED:
        return Sniper2_PlayerStats_System::GetSessionStats().GetStat(SNIPER2_SD_TAGS);
    case SNIPER2_STATID_PARTS_COLLECTED:
        return Sniper2_PlayerStats_System::GetSessionStats().GetStat(SNIPER2_SD_PARTSCOLLECTED);


    case SNIPER2_STATID_CAREER_KILLS:
        return Sniper2_PlayerStats_System::GetLocalStats().GetStat(SNIPER2_SD_KILLS);
    case SNIPER2_STATID_CAREER_TAGS:
        return Sniper2_PlayerStats_System::GetLocalStats().GetStat(SNIPER2_SD_TAGS);
    case SNIPER2_STATID_CAREER_VEHICLESDESTROYED:
        return Sniper2_PlayerStats_System::GetLocalStats().GetStat(SNIPER2_SD_VEHICLESDESTROYED);
    case SNIPER2_STATID_CAREER_SNIPESHOTSFIRED:
        return Sniper2_PlayerStats_System::GetLocalStats().GetStat(SNIPER2_SD_SNIPESHOTSFIRED);
    case SNIPER2_STATID_CAREER_SNIPEKILLS:
        return Sniper2_PlayerStats_System::GetLocalStats().GetStat(SNIPER2_SD_SNIPEKILLS);
    case SNIPER2_STATID_CAREER_SNIPETOTALPOINTS:
        return Sniper2_PlayerStats_System::GetLocalStats().GetStat(SNIPER2_SD_SNIPETOTALPOINTS);
    case SNIPER2_STATID_CAREER_SNIPEBESTPOINTS:
        return Sniper2_PlayerStats_System::GetLocalStats().GetStat(SNIPER2_SD_SNIPEBESTPOINTS);
    case SNIPER2_STATID_CAREER_SNIPEKILLS_HEAD:
        return Sniper2_PlayerStats_System::GetLocalStats().GetStat(SNIPER2_SD_SNIPEKILLS_HEAD);
    case SNIPER2_STATID_CAREER_PISTOLKILLS:
        return Sniper2_PlayerStats_System::GetLocalStats().GetStat(SNIPER2_SD_PISTOLKILLS);
    case SNIPER2_STATID_CAREER_SMGKILLS:
        return Sniper2_PlayerStats_System::GetLocalStats().GetStat(SNIPER2_SD_SMGKILLS);
    case SNIPER2_STATID_CAREER_TURRETKILLS:
        return Sniper2_PlayerStats_System::GetLocalStats().GetStat(SNIPER2_SD_TURRETKILLS);
    case SNIPER2_STATID_CAREER_RPGKILLS:
        return Sniper2_PlayerStats_System::GetLocalStats().GetStat(SNIPER2_SD_RPGKILLS);
    case SNIPER2_STATID_CAREER_GRENADESTHROWN:
        return Sniper2_PlayerStats_System::GetLocalStats().GetStat(SNIPER2_SD_GRENADESTHROWN);
    case SNIPER2_STATID_CAREER_GRENADEKILLS:
        return Sniper2_PlayerStats_System::GetLocalStats().GetStat(SNIPER2_SD_GRENADEKILLS);
    case SNIPER2_STATID_CAREER_TRIPMINESSET:
        return Sniper2_PlayerStats_System::GetLocalStats().GetStat(SNIPER2_SD_TRIPMINESSET);
    case SNIPER2_STATID_CAREER_TRIPMINEKILLS:
        return Sniper2_PlayerStats_System::GetLocalStats().GetStat(SNIPER2_SD_TRIPMINEKILLS);
    case SNIPER2_STATID_CAREER_LANDMINESSET:
        return Sniper2_PlayerStats_System::GetLocalStats().GetStat(SNIPER2_SD_LANDMINESSET);
    case SNIPER2_STATID_CAREER_LANDMINEKILLS:
        return Sniper2_PlayerStats_System::GetLocalStats().GetStat(SNIPER2_SD_LANDMINEKILLS);
    case SNIPER2_STATID_CAREER_TNTPLACED:
        return Sniper2_PlayerStats_System::GetLocalStats().GetStat(SNIPER2_SD_TNTPLACED);
    case SNIPER2_STATID_CAREER_TNTKILLS:
        return Sniper2_PlayerStats_System::GetLocalStats().GetStat(SNIPER2_SD_TNTKILLS);
    case SNIPER2_STATID_CAREER_REMOTEDETONATIONS:
        return Sniper2_PlayerStats_System::GetLocalStats().GetStat(SNIPER2_SD_REMOTEDETONATIONS);
    case SNIPER2_STATID_CAREER_STEALTHMELEEKILLS:
        return Sniper2_PlayerStats_System::GetLocalStats().GetStat(SNIPER2_SD_STEALTHMELEEKILLS);
    case SNIPER2_STATID_CAREER_SILENTPISTOLKILLS:
        return Sniper2_PlayerStats_System::GetLocalStats().GetStat(SNIPER2_SD_SILENTPISTOLKILLS);
    case SNIPER2_STATID_CAREER_RIFLEKILLS:
        return Sniper2_PlayerStats_System::GetLocalStats().GetStat(SNIPER2_SD_RIFLEKILLS);
    case SNIPER2_STATID_CAREER_SNIPEKILLS_MOVING:
        return Sniper2_PlayerStats_System::GetLocalStats().GetStat(SNIPER2_SD_SNIPEKILLS_MOVING);
    case SNIPER2_STATID_CAREER_SNIPEKILLS_COOPTAGGED:
        return Sniper2_PlayerStats_System::GetLocalStats().GetStat(SNIPER2_SD_SNIPEKILLS_COOPTAGGED);
    case SNIPER2_STATID_CAREER_TAGS_COOP:
        return Sniper2_PlayerStats_System::GetLocalStats().GetStat(SNIPER2_SD_TAGS_COOP);
    case SNIPER2_STATID_CAREER_RESUS_COOP:
        return Sniper2_PlayerStats_System::GetLocalStats().GetStat(SNIPER2_SD_RESUS_COOP);
    case SNIPER2_STATID_CAREER_COVERTKILLS:
        return Sniper2_PlayerStats_System::GetLocalStats().GetStat(SNIPER2_SD_COVERTKILLS);
    case SNIPER2_STATID_CAREER_SNIPEMASKEDKILLS:
        return Sniper2_PlayerStats_System::GetLocalStats().GetStat(SNIPER2_SD_SNIPEMASKEDKILLS);
    case SNIPER2_STATID_CAREER_DEATHS:
        return Sniper2_PlayerStats_System::GetLocalStats().GetStat(SNIPER2_SD_DEATHS);
    case SNIPER2_STATID_CAREER_MISSION_SCORE:
        return Sniper2_PlayerStats_System::GetLocalStats().GetStat(SNIPER2_SD_MISSION_SCORE);
    case SNIPER2_STATID_CAREER_EXPLOSIVEKILLS:
        return Sniper2_PlayerStats_System::GetLocalStats().GetStat(SNIPER2_SD_EXPLOSIVEKILLS);
    case SNIPER2_STATID_CAREER_SNIPEKILLS_SOLOTAGGED:
        return Sniper2_PlayerStats_System::GetLocalStats().GetStat(SNIPER2_SD_SNIPEKILLS_SOLOTAGGED);
    case SNIPER2_STATID_CAREER_TIME_PLAYED:
        return Sniper2_PlayerStats_System::GetLocalStats().GetStat(SNIPER2_SD_TIME_PLAYED);
    case SNIPER2_STATID_CAREER_BOTTLES_SHOT:
        return Sniper2_Settings::GetPlayerProfile().GetGeneralGameSettings().GetNumBottlesFound();
    case SNIPER2_STATID_CAREER_GOLD_FOUND:
        return Sniper2_Settings::GetPlayerProfile().GetGeneralGameSettings().GetNumGoldFound();
    case SNIPER2_STATID_CAREER_WAVES_COMPLETED:
        return Sniper2_PlayerStats_System::GetLocalStats().GetStat(SNIPER2_SD_WAVES_COMPLETED);
    case SNIPER2_STATID_CAREER_TIME_BONUS:
        return Sniper2_PlayerStats_System::GetLocalStats().GetStat(SNIPER2_SD_TIME_BONUS);
    case SNIPER2_STATID_CAREER_PERFECT_ROUNDS:
        return Sniper2_PlayerStats_System::GetLocalStats().GetStat(SNIPER2_SD_PERFECT_ROUNDS);
    case SNIPER2_STATID_CAREER_BOMBRUN_ROUNDS:
        return Sniper2_PlayerStats_System::GetLocalStats().GetStat(SNIPER2_SD_BOMBRUN_ROUNDS);
    case SNIPER2_STATID_CAREER_DEMO_TNT_SHOTS:
        return Sniper2_PlayerStats_System::GetLocalStats().GetStat(SNIPER2_SD_DEMO_TNT_SHOTS);
    case SNIPER2_STATID_CAREER_TOTALPOINTS:
        return Sniper2_PlayerStats_System::GetLocalStats().GetStat(SNIPER2_SD_TOTALPOINTS);
    case SNIPER2_STATID_CAREER_BESTPOINTS:
        return Sniper2_PlayerStats_System::GetLocalStats().GetStat(SNIPER2_SD_BESTPOINTS);
    case SNIPER2_STATID_CAREER_PARTSCOLLECTED:
        return Sniper2_PlayerStats_System::GetLocalStats().GetStat(SNIPER2_SD_PARTSCOLLECTED);


    default: {
        break;
    }
    }
    ASURA_ASSERT(false, "stat ID not found");
    return 0;
}

// match: 0x01679E40
bool Sniper2_Leaderboards::IsAdditiveStat(unsigned int uStatID) {
    switch (uStatID) {


    case SNIPER2_STATID_KILLS:
    case SNIPER2_STATID_TOTAL_MISSION_SCORE:
    case SNIPER2_STATID_TOTAL_SCORE_SNIPER_SHOT:
    case SNIPER2_STATID_TOTAL_DISTANCE_SNIPER_SHOT:
    case SNIPER2_STATID_COVERT_KILLS:
    case SNIPER2_STATID_HEADSHOTS:
    case SNIPER2_STATID_EXPLOSIVE_KILLS:
    case SNIPER2_STATID_TAGGED_KILLS:
    case SNIPER2_STATID_TAG_ASSISTED_KILLS:
    case SNIPER2_STATID_TIME_PLAYED:
    case SNIPER2_STATID_WAVES_COMPLETED:
    case SNIPER2_STATID_TIME_SURVIVED:
    case SNIPER2_STATID_PLAYER_REVIVALS:
    case SNIPER2_STATID_TIME_BONUS:
    case SNIPER2_STATID_EXPLOSIVES_PLACED:
    case SNIPER2_STATID_EXPLOSIVES_SHOT: {
        return true;
    }


    case SNIPER2_STATID_HIGHEST_MISSION_SCORE:
    case SNIPER2_STATID_HIGHEST_SCORE_SNIPER_SHOT:
    case SNIPER2_STATID_LONGEST_DISTANCE_SNIPER_SHOT:
    case SNIPER2_STATID_KILL_TO_DEATH_RATIO:
    case SNIPER2_STATID_BOTTLES_SHOT: {
        return false;
    }
    }

    ASURA_ASSERT(false, "Unexpected stat being checked, defaulting to additive stat");
    return true;
}

// match: 0x01679F70
bool Sniper2_Leaderboards::ShouldWriteLeaderboardForPlayer(unsigned int uLeaderboard, unsigned int uPlayerID)
{
    return true;
}
// match: 0x01679FA0
const wchar_t *Sniper2_Leaderboards::GetLeaderboardTitleLocalisedText(unsigned int uLeaderboard)
{
    if (uLeaderboard >= SNIPER2_NUM_LEADERBOARDS) {

        ASURA_ASSERT(false, "invalid leaderboard");
        return NULL;
    }

    unsigned int uLocNameHashID = g_auLeaderboardTitleLocalisedTextHashID[uLeaderboard];
    if (Asura_HashedLocalisedText::IsValidString(0x33155F, uLocNameHashID)) {

        return Asura_HashedLocalisedText::GetString(0x33155F, uLocNameHashID);
    }
    return NULL;

}

// match: 0x0167A0A0
unsigned int Asura_Leaderboard_System::Project_GetNumLeaderboards()
{
    return SNIPER2_NUM_LEADERBOARDS;
}
// match: 0x0167A0E0
unsigned int Asura_Leaderboard_System::Project_GetNumLeaderboardColumns(unsigned int uLeaderboard)
{
    ASURA_ASSERT(uLeaderboard < SNIPER2_NUM_LEADERBOARDS, "invalid leaderboard");
    return g_auLeaderboardNumStats[uLeaderboard];

}
// match: 0x0167A190
unsigned int Asura_Leaderboard_System::Project_GetRowsPerPage()
{

    return 10;
}
// match: 0x0167A1D0
bool Asura_Leaderboard_System::Project_ShouldWriteLeaderboard(unsigned int uLeaderboard)
{
    ASURA_ASSERT(uLeaderboard < SNIPER2_NUM_LEADERBOARDS, "invalid leaderboard");
    switch (uLeaderboard) {

    case SNIPER2_LEADERBOARD_GENERAL:
        return true;

    case SNIPER2_LEADERBOARD_CAMPAIGNSOLO_00:
    case SNIPER2_LEADERBOARD_CAMPAIGNSOLO_01:
    case SNIPER2_LEADERBOARD_CAMPAIGNSOLO_02:
    case SNIPER2_LEADERBOARD_CAMPAIGNSOLO_03:
    case SNIPER2_LEADERBOARD_CAMPAIGNSOLO_04:
    case SNIPER2_LEADERBOARD_CAMPAIGNSOLO_05:
    case SNIPER2_LEADERBOARD_CAMPAIGNSOLO_06:
    case SNIPER2_LEADERBOARD_CAMPAIGNSOLO_07:
    case SNIPER2_LEADERBOARD_CAMPAIGNSOLO_08:
    case SNIPER2_LEADERBOARD_CAMPAIGNSOLO_09:
    case SNIPER2_LEADERBOARD_CAMPAIGNSOLO_10:
    {
        bool bIsCampaignSolo = Sniper2_Settings::IsSinglePlayer();
        if (!bIsCampaignSolo) {

            return false;
        }


        unsigned int uLeaderboardIndex = uLeaderboard - 1;
        unsigned int uCurrentMissionHashID = Sniper2_Settings::GetBaseMissionHashID();
        unsigned int uLevelIndex = Sniper2_Asset_MetaData_Level::FindCampaignMissionIndex(uCurrentMissionHashID, false);

        return uLevelIndex == uLeaderboardIndex;
    }

    case SNIPER2_LEADERBOARD_CAMPAIGNCOOP_00:
    case SNIPER2_LEADERBOARD_CAMPAIGNCOOP_01:
    case SNIPER2_LEADERBOARD_CAMPAIGNCOOP_02:
    case SNIPER2_LEADERBOARD_CAMPAIGNCOOP_03:
    case SNIPER2_LEADERBOARD_CAMPAIGNCOOP_04:
    case SNIPER2_LEADERBOARD_CAMPAIGNCOOP_05:
    case SNIPER2_LEADERBOARD_CAMPAIGNCOOP_06:
    case SNIPER2_LEADERBOARD_CAMPAIGNCOOP_07:
    case SNIPER2_LEADERBOARD_CAMPAIGNCOOP_08:
    case SNIPER2_LEADERBOARD_CAMPAIGNCOOP_09:
    {
        bool bIsCoop = Sniper2_Settings::IsCoop();

        bool bIsCampaign = (Sniper2_Settings::GetGameType() == SNIPER2_GAMETYPE_SOLO || Sniper2_Settings::GetGameType() == SNIPER2_GAMETYPE_COOP);
        if (!bIsCoop || !bIsCampaign) {

            return false;
        }


        unsigned int uLeaderboardIndex = uLeaderboard - 12;
        unsigned int uCurrentMissionHashID = Sniper2_Settings::GetBaseMissionHashID();
        unsigned int uLevelIndex = Sniper2_Asset_MetaData_Level::FindCampaignMissionIndex(uCurrentMissionHashID, true);

        return uLevelIndex == uLeaderboardIndex;
    }
    case SNIPER2_LEADERBOARD_KILLTALLY_00:
    case SNIPER2_LEADERBOARD_KILLTALLY_01:
    case SNIPER2_LEADERBOARD_KILLTALLY_02:
    {
        bool bIsKillTally = Sniper2_Settings::IsCoop() && Sniper2_Settings::GetGameType() == SNIPER2_GAMETYPE_KILL_TALLY;
        if (!bIsKillTally) {

            return false;
        }

        unsigned int uLeaderboardIndex = uLeaderboard - 22;
        unsigned int uCurrentMissionHashID = Sniper2_Settings::GetBaseMissionHashID();
        unsigned int uLevelIndex = Sniper2_Asset_MetaData_Level::FindCoopMissionIndex(uCurrentMissionHashID, 1);

        return uLevelIndex == uLeaderboardIndex;
    }
    case SNIPER2_LEADERBOARD_BOMBINGRUN_00:
    case SNIPER2_LEADERBOARD_BOMBINGRUN_01:
    case SNIPER2_LEADERBOARD_BOMBINGRUN_02:
    {
        bool bIsBombingRun = Sniper2_Settings::IsCoop() && Sniper2_Settings::GetGameType() == SNIPER2_GAMETYPE_BOMBINGRUN;
        if (!bIsBombingRun) {

            return false;
        }

        unsigned int uLeaderboardIndex = uLeaderboard - 25;
        unsigned int uCurrentMissionHashID = Sniper2_Settings::GetBaseMissionHashID();
        unsigned int uLevelIndex = Sniper2_Asset_MetaData_Level::FindCoopMissionIndex(uCurrentMissionHashID, 2);

        return uLevelIndex == uLeaderboardIndex;
    }
    case SNIPER2_LEADERBOARD_OVERWATCH_00:
    case SNIPER2_LEADERBOARD_OVERWATCH_01:
    case SNIPER2_LEADERBOARD_OVERWATCH_02:
    {
        bool bIsOverWatch = Sniper2_Settings::IsCoop() && Sniper2_Settings::GetGameType() == SNIPER2_GAMETYPE_OVERWATCH;
        if (!bIsOverWatch) {

            return false;
        }

        unsigned int uLeaderboardIndex = uLeaderboard - 28;
        unsigned int uCurrentMissionHashID = Sniper2_Settings::GetBaseMissionHashID();
        unsigned int uLevelIndex = Sniper2_Asset_MetaData_Level::FindCoopMissionIndex(uCurrentMissionHashID, 3);

        return uLevelIndex == uLeaderboardIndex;
    }
    }
    return false;
}
// match: 0x0167A600
ASURA_LB_DATAFORMAT Asura_Leaderboard_System::Project_GetDataFormat(unsigned int uLeaderboard, unsigned int uColumn)
{
    return ASURA_LB_DATAFORMAT_UINT;
}

// match: 0x0167A630
const char *Asura_Leaderboard_System::Project_GetDataFormatString(unsigned int uLeaderboard, unsigned int uColumn)
{
    if (Project_GetDataFormat(uLeaderboard, uColumn) == ASURA_LB_DATAFORMAT_FLOAT) {

        return "%.02f";
    }
    return "%.f";
}
// match: 0x0167A6A0
bool Asura_Leaderboard_System::Project_PrintColumnToConsole(unsigned int uLeaderboard, unsigned int uColumn, float fData)
{

    return false;
}
