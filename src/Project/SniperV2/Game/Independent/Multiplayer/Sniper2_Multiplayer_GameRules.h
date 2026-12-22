#pragma once

#include "Core/Sniper2_Settings.h"

// pdbx: 0x23587, 1 bytes
class Sniper2_Multiplayer_GameRules {
public:
    static void Initialise();
    static void Shutdown();
    static void AddCommandConsoleVars();
    static void SetAutoRespawn(bool);

    static void SetTimeLimitSecs(unsigned int uTimeLimitSecs);
    // match: 0x01500EE0
    // stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
    static unsigned int GetTimeLimitSecs() { return s_uTimeLimitSecs; }
    static void SetScoreLimit(unsigned int uScoreLimit);
    // match: 0x01500F20
    // stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
    static unsigned int GetScoreLimit() { return s_uScoreLimit; }
    static void SetRespawnTimeSecs(unsigned int uRespawnTimeSecs);
    static unsigned int GetRespawnTimeSecs() { return s_uRespawnTimeSecs; } // match: 0x015793D0














    // match: 0x01682D50
    static bool GetAutoRespawn() { return s_bAutoRespawn; }









    // match: 0x017AB4A0
    static void SetForceEndMatch(bool bForceGameOver) { s_bForceGameOver = bForceGameOver; }
    static bool GetForceEndMatch() { return s_bForceGameOver; } // match: 0x017AC940
    static const wchar_t *GetGametypeName(GameType eGameType);
private:
    static bool s_bAutoRespawn;
    static unsigned int s_uTimeLimitSecs;
    static unsigned int s_uScoreLimit;
    static unsigned int s_uRespawnTimeSecs;
    static bool s_bForceGameOver;
    static wchar_t *s_awszGameTypeName[];
};
// guess: Sniper2_Msg_StartGame: read by 2 modules; narrowest common header (15 readers)
// pdbx: 0x141E3, 12 bytes
class Sniper2_Msg_StartGame {
public:
    /* 0x0000 */ float m_fGameStartTime;
    /* 0x0004 */ unsigned int m_uTeamOnePoints;
    /* 0x0008 */ unsigned int m_uTeamTwoPoints;
};
