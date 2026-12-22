#pragma once

#include "Core/Sniper2_Settings.h"


class Sniper2_Multiplayer_GameRules {
public:
    static void Initialise();
    static void Shutdown();
    static void AddCommandConsoleVars();
    static void SetAutoRespawn(bool);
    // match: 0x016666D0
    static void SetTimeLimitSecs(unsigned int uTimeLimitSecs) { s_uTimeLimitSecs = uTimeLimitSecs; }

    // match: 0x01500EE0
    static unsigned int GetTimeLimitSecs() { return s_uTimeLimitSecs; }
    // match: 0x01666710
    static void SetScoreLimit(unsigned int uScoreLimit) { s_uScoreLimit = uScoreLimit; }
    // match: 0x01500F20
    static unsigned int GetScoreLimit() { return s_uScoreLimit; }
    // match: 0x01666750
    static void SetRespawnTimeSecs(unsigned int uRespawnTimeSecs) { s_uRespawnTimeSecs = uRespawnTimeSecs; }
    // match: 0x015793D0
    static unsigned int GetRespawnTimeSecs() { return s_uRespawnTimeSecs; }












    // match: 0x01682D50
    static bool GetAutoRespawn() { return s_bAutoRespawn; }








    // match: 0x017AB4A0
    static void SetForceEndMatch(bool bForceGameOver) { s_bForceGameOver = bForceGameOver; }
    // match: 0x017AC940
    static bool GetForceEndMatch() { return s_bForceGameOver; }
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

class Sniper2_Msg_StartGame {
public:
    /* 0x0000 */ float m_fGameStartTime;
    /* 0x0004 */ unsigned int m_uTeamOnePoints;
    /* 0x0008 */ unsigned int m_uTeamTwoPoints;
};
