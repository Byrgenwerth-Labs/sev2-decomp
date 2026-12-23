#pragma once
#include "Input/Asura_ControlMapping.h"
#include "Core/Profile/Sniper2_Platform_PlayerProfile_Display.h"
#include "Core/Profile/Sniper2_PlayerProfile_Controls.h"
class Asura_Chunk_Stream;
// guess: SNIPER2_STATS_CONTINUOUS: read by 157 modules; narrowest common header (157 readers); moved here to break include cycle with Sniper2_PlayerProfile.h
// pdbx: 0x996E, 4 bytes
enum SNIPER2_STATS_CONTINUOUS {
    SNIPER2_SC_SNIPETOTALRANGE = 0,
    SNIPER2_SC_SNIPEBESTRANGE = 1,
    SNIPER2_SC_BREATHHOLD = 2,
    SNIPER2_STATS_NUM_CONTINUOUS = 3,
};
// guess: SNIPER2_STATS_DISCRETE: read by 157 modules; narrowest common header (157 readers); moved here to break include cycle with Sniper2_PlayerProfile.h
// pdbx: 0x24724, 4 bytes
enum SNIPER2_STATS_DISCRETE {
    SNIPER2_SD_KILLS = 0,
    SNIPER2_SD_TAGS = 1,
    SNIPER2_SD_VEHICLESDESTROYED = 2,
    SNIPER2_SD_SNIPESHOTSFIRED = 3,
    SNIPER2_SD_SNIPEKILLS = 4,
    SNIPER2_SD_SNIPETOTALPOINTS = 5,
    SNIPER2_SD_SNIPEBESTPOINTS = 6,
    SNIPER2_SD_SNIPEKILLS_HEAD = 7,
    SNIPER2_SD_PISTOLKILLS = 8,
    SNIPER2_SD_SMGKILLS = 9,
    SNIPER2_SD_TURRETKILLS = 10,
    SNIPER2_SD_RPGKILLS = 11,
    SNIPER2_SD_GRENADESTHROWN = 12,
    SNIPER2_SD_GRENADEKILLS = 13,
    SNIPER2_SD_TRIPMINESSET = 14,
    SNIPER2_SD_TRIPMINEKILLS = 15,
    SNIPER2_SD_LANDMINESSET = 16,
    SNIPER2_SD_LANDMINEKILLS = 17,
    SNIPER2_SD_TNTPLACED = 18,
    SNIPER2_SD_TNTKILLS = 19,
    SNIPER2_SD_REMOTEDETONATIONS = 20,
    SNIPER2_SD_STEALTHMELEEKILLS = 21,
    SNIPER2_SD_SILENTPISTOLKILLS = 22,
    SNIPER2_SD_RIFLEKILLS = 23,
    SNIPER2_SD_SNIPEKILLS_MOVING = 24,
    SNIPER2_SD_SNIPEKILLS_COOPTAGGED = 25,
    SNIPER2_SD_TAGS_COOP = 26,
    SNIPER2_SD_RESUS_COOP = 27,
    SNIPER2_SD_COVERTKILLS = 28,
    SNIPER2_SD_SNIPEMASKEDKILLS = 29,
    SNIPER2_SD_DEATHS = 30,
    SNIPER2_SD_MISSION_SCORE = 31,
    SNIPER2_SD_EXPLOSIVEKILLS = 32,
    SNIPER2_SD_SNIPEKILLS_SOLOTAGGED = 33,
    SNIPER2_SD_TIME_PLAYED = 34,
    SNIPER2_SD_BOTTLES_SHOT = 35,
    SNIPER2_SD_WAVES_COMPLETED = 36,
    SNIPER2_SD_TIME_BONUS = 37,
    SNIPER2_SD_PERFECT_ROUNDS = 38,
    SNIPER2_SD_BOMBRUN_ROUNDS = 39,
    SNIPER2_SD_DEMO_TNT_SHOTS = 40,
    SNIPER2_SD_TOTALPOINTS = 41,
    SNIPER2_SD_BESTPOINTS = 42,
    SNIPER2_SD_PARTSCOLLECTED = 43,
    SNIPER2_SD_GOLDCOLLECTED = 44,
    SNIPER2_STATS_NUM_DISCRETE = 45,
};

// guess: Sniper2_PlayerStats: out-of-line functions in Sniper2_PlayerStats.cpp (10)
// pdbx: 0x2473F, 192 bytes
class Sniper2_PlayerStats {
public:
    Sniper2_PlayerStats();
    void Reset();
    void SetStat(SNIPER2_STATS_DISCRETE eStat, unsigned int uValue);
    void SetStat(SNIPER2_STATS_CONTINUOUS eStat, float fValue);
    void IncrementStat(SNIPER2_STATS_DISCRETE eStat, unsigned int uDelta);
    void IncrementStat(SNIPER2_STATS_CONTINUOUS eStat, float fDelta);
    unsigned int GetStat(SNIPER2_STATS_DISCRETE eStat);
    float GetStat(SNIPER2_STATS_CONTINUOUS eStat);
    void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
private:
    static const unsigned int uCURRENT_CHUNK_VERSION = 1;
    /* 0x0000 */ unsigned int m_auDiscreteStats[45];
    /* 0x00B4 */ float m_afContinuousStats[3];
};

// guess: Sniper2_PlayerStats_System: out-of-line functions in Sniper2_PlayerStats.cpp (7)
// pdbx: 0x249B8, 1 bytes
class Sniper2_PlayerStats_System {
public:
    static void IncrementStat(SNIPER2_STATS_DISCRETE eStat, unsigned int uDelta);
    static void IncrementStat(SNIPER2_STATS_CONTINUOUS eStat, float fDelta);
    static void UpdateStatIfGreater(SNIPER2_STATS_DISCRETE eStat, unsigned int uValue);
    static void UpdateStatIfGreater(SNIPER2_STATS_CONTINUOUS eStat, float fValue);
    static Sniper2_PlayerStats &GetLocalStats();
    static Sniper2_PlayerStats &GetPreviousLocalStats();
    static Sniper2_PlayerStats &GetSessionStats();
private:
    static Sniper2_PlayerStats s_xSessionStats;
    static Sniper2_PlayerStats s_xPreviousLocalStats;
};
