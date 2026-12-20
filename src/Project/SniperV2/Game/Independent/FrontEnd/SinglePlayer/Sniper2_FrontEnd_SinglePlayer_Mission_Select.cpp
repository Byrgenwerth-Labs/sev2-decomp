#include "FrontEnd/SinglePlayer/Sniper2_FrontEnd_SinglePlayer_Mission_Select.h"
#include "FrontEnd/Sniper2_FrontEnd.h"
#include "Interface/Asura_CommandConsole.h"
#include "Core/Sniper2_Settings.h"
#include "Core/Profile/Sniper2_PlayerProfile.h"
#include "Core/Profile/Sniper2_PlayerProfile_Game.h"





// data: 0x01E66C2C
bool Sniper2_FrontEnd_SinglePlayer_Mission_Select::s_bCompletedOnHard;
// data: 0x01E66C30
int Sniper2_FrontEnd_SinglePlayer_Mission_Select::s_iHighestScoreLevel;
// data: 0x01E66C34
unsigned int Sniper2_FrontEnd_SinglePlayer_Mission_Select::s_uCollectedGoldInLevel;
// data: 0x01E66C38
unsigned int Sniper2_FrontEnd_SinglePlayer_Mission_Select::s_uNumGoldInLevel;
// data: 0x01E66C3C
unsigned int Sniper2_FrontEnd_SinglePlayer_Mission_Select::s_uCollectedBottlesInLevel;
// data: 0x01E66C40
unsigned int Sniper2_FrontEnd_SinglePlayer_Mission_Select::s_uNumBottlesInLevel;
// data: 0x01E66C44
int Sniper2_FrontEnd_SinglePlayer_Mission_Select::s_iMissionIndex;
// data: 0x01E66C48
int Sniper2_FrontEnd_SinglePlayer_Mission_Select::s_iLatestMissionIndex;





// data: 0x019F9710
static const BottleIndices g_axBottlesIndices[] = {
    { 1, 0 },
    { 2, 1 },
    { 5, 3 },
    { 4, 8 },
    { 3, 12 },
    { 4, 15 },
    { 3, 19 },
    { 5, 22 },
    { 4, 27 },
    { 3, 31 },
    { 3, 34 }
};

// data: 0x019F9768
static const GoldIndices g_axGoldIndices[] = {
    { 0, 0 },
    { 10, 0 },
    { 10, 10 },
    { 10, 20 },
    { 10, 30 },
    { 10, 40 },
    { 10, 50 },
    { 10, 60 },
    { 10, 70 },
    { 10, 80 },
    { 10, 90 }
};















// match: 0x01670E70
void Sniper2_FrontEnd_SinglePlayer_Mission_Select::AddCommands()
{
    Asura_CommandConsole::AddCmd(L"Frontend.SinglePlayer.MissionSelect.OnInit", Cmd_OnInit);
    Asura_CommandConsole::AddCmd(L"Frontend.SinglePlayer.MissionSelect.OnUpdate", Cmd_OnUpdate);
    Asura_CommandConsole::AddCmd(L"Frontend.SinglePlayer.MissionSelect.OnDeInit", Cmd_OnDeInit);
    Asura_CommandConsole::AddCmd(L"Frontend.SinglePlayer.MissionSelect.SetMissionIndex", Cmd_SetMissionIndex);
}
// match: 0x01670F10
void Sniper2_FrontEnd_SinglePlayer_Mission_Select::AddVariables()
{
    Asura_CommandConsole::AddVar(L"Frontend.SinglePlayer.MissionSelect.LatestMissionIndex", &s_iLatestMissionIndex, 11, 100).MakeReadOnly();
    Asura_CommandConsole::AddVar(L"Frontend.SinglePlayer.MissionSelect.NumBottlesInLevel", &s_uNumBottlesInLevel, 0u, 37u).MakeReadOnly();
    Asura_CommandConsole::AddVar(L"Frontend.SinglePlayer.MissionSelect.CollectedBottlesInLevel", &s_uCollectedBottlesInLevel, 0u, 37u).MakeReadOnly();
    Asura_CommandConsole::AddVar(L"Frontend.SinglePlayer.MissionSelect.NumGoldInLevel", &s_uNumGoldInLevel, 0u, 100u).MakeReadOnly();
    Asura_CommandConsole::AddVar(L"Frontend.SinglePlayer.MissionSelect.CollectedGoldInLevel", &s_uCollectedGoldInLevel, 0u, 100u).MakeReadOnly();
    Asura_CommandConsole::AddVar(L"Frontend.SinglePlayer.MissionSelect.HighestScoreLevel", &s_iHighestScoreLevel, 0, 0x7FFFFFFF).MakeReadOnly();
    Asura_CommandConsole::AddVar(L"Frontend.SinglePlayer.MissionSelect.CompletedOnHard", &s_bCompletedOnHard).MakeReadOnly();
}
// match: 0x01671050
bool Sniper2_FrontEnd_SinglePlayer_Mission_Select::Cmd_OnInit(bool bHelp)
{
    if (!bHelp) {

        if (Sniper2_FrontEnd::GetCheatUnlockLevels()) {

            s_iLatestMissionIndex = 100;

        } else {

            s_iLatestMissionIndex = Sniper2_Settings::GetPlayerProfile().GetGeneralGameSettings().GetLatestMissionIndex();
        }

    } else {

        Asura_CommandConsole::PrintRaw(L"Controls menu init");
    }

    return true;
}
// match: 0x016710F0
bool Sniper2_FrontEnd_SinglePlayer_Mission_Select::Cmd_OnUpdate(bool bHelp)
{
    if (!bHelp) { // RULE-EXCEPTION: R17, target jumps over help on the empty non-help path.


    } else {

        Asura_CommandConsole::PrintRaw(L"Controls menu update");
    }

    return true;
}
// match: 0x01671150
bool Sniper2_FrontEnd_SinglePlayer_Mission_Select::Cmd_OnDeInit(bool bHelp)
{
    if (!bHelp) { // RULE-EXCEPTION: R17, target jumps over help on the empty non-help path.


    } else {

        Asura_CommandConsole::PrintRaw(L"Controls menu shutdown");
    }

    return true;
}
// match: 0x016711B0
void Sniper2_FrontEnd_SinglePlayer_Mission_Select::CalculateBottlesCollected()
{
    s_uNumBottlesInLevel = g_axBottlesIndices[s_iMissionIndex].m_uBottles;
    s_uCollectedBottlesInLevel = 0;
    for (unsigned int uIndex = 0; uIndex < s_uNumBottlesInLevel; ++uIndex) {

        unsigned int uBottleIndex = uIndex + g_axBottlesIndices[s_iMissionIndex].m_uFirstIndex;
        if (Sniper2_Settings::GetPlayerProfile().GetGeneralGameSettings().GetBottleFound(uBottleIndex)) {

            ++s_uCollectedBottlesInLevel;
        }
    }
}
// match: 0x01671290
void Sniper2_FrontEnd_SinglePlayer_Mission_Select::CalculateGoldCollected()
{
    s_uNumGoldInLevel = g_axGoldIndices[s_iMissionIndex].m_uNumGold;
    s_uCollectedGoldInLevel = 0;
    for (unsigned int uIndex = 0; uIndex < s_uNumGoldInLevel; ++uIndex) {

        unsigned int uGoldIndex = uIndex + g_axGoldIndices[s_iMissionIndex].m_uFirstIndex;
        if (Sniper2_Settings::GetPlayerProfile().GetGeneralGameSettings().GetGoldFound(uGoldIndex)) {

            ++s_uCollectedGoldInLevel;
        }
    }
}
// match: 0x01671370
bool Sniper2_FrontEnd_SinglePlayer_Mission_Select::Cmd_SetMissionIndex(int iIndex, bool bInterrogate, bool bHelp)
{
    if (bHelp || bInterrogate) {

        Asura_CommandConsole::Printf(L"Sets Mission index");
        return false;

    } else {

        s_iMissionIndex = iIndex;


        if (static_cast<unsigned int>(s_iMissionIndex) < _countof(g_axBottlesIndices)) {

            CalculateBottlesCollected();

            CalculateGoldCollected();


            s_iHighestScoreLevel = Sniper2_Settings::GetPlayerProfile().GetGeneralGameSettings().GetLevelHighestScore(iIndex);


            s_bCompletedOnHard = Sniper2_Settings::GetPlayerProfile().GetGeneralGameSettings().GetLevelCompletedOnHard(s_iMissionIndex);

        } else {

            ASURA_ASSERTF(false, "Invalid mission index, there are only %d missions", _countof(g_axBottlesIndices));
        }
        return true;
    }
}
