#include "Multiplayer/Sniper2_Multiplayer_GameRules.h"
#include "Interface/Asura_CommandConsole.h"

// data: 0x01E6A948
bool Sniper2_Multiplayer_GameRules::s_bAutoRespawn = false;

// data: 0x01E6A94C
unsigned int Sniper2_Multiplayer_GameRules::s_uTimeLimitSecs = 0;

// data: 0x01E6A950
unsigned int Sniper2_Multiplayer_GameRules::s_uScoreLimit = 0;

// data: 0x01E6A954
unsigned int Sniper2_Multiplayer_GameRules::s_uRespawnTimeSecs = 0;

// data: 0x01E6A949
bool Sniper2_Multiplayer_GameRules::s_bForceGameOver = false;

// data: 0x01A3A744
wchar_t *Sniper2_Multiplayer_GameRules::s_awszGameTypeName[] = {
    L"CAMPAIGN COOP",
    L"KILL TALLY",
    L"BOMBING RUN",
    L"OVERWATCH"
};












// match: 0x017B50F0
void Sniper2_Multiplayer_GameRules::Initialise()
{

}

// match: 0x017B5120
void Sniper2_Multiplayer_GameRules::Shutdown()
{

}

// match: 0x017B5150
void Sniper2_Multiplayer_GameRules::AddCommandConsoleVars()
{
    Asura_CommandConsole::AddVar(L"Sniper2.GameRules.AutoRespawn", &s_bAutoRespawn).MakeReadOnly();
    Asura_CommandConsole::AddVar(L"Sniper2.GameRules.TimeLimitSecs", &s_uTimeLimitSecs, 0, 3600);
    Asura_CommandConsole::AddVar(L"Sniper2.GameRules.ScoreLimit", &s_uScoreLimit, 0, 0x7FFFFFFF).MakeReadOnly();
    Asura_CommandConsole::AddVar(L"Sniper2.GameRules.RespawnTimeSecs", &s_uRespawnTimeSecs, 1, 30).MakeReadOnly();
}

// match: 0x017B5220
const wchar_t *Sniper2_Multiplayer_GameRules::GetGametypeName(GameType eGameType)
{
    if (eGameType >= SNIPER2_GAMETYPE_COOP && eGameType < SNIPER2_NUM_GAMETYPES) {


        return s_awszGameTypeName[eGameType];
    } else {


        ASURA_ASSERT(false, "Invalid game type index");
        return NULL;
    }
}
