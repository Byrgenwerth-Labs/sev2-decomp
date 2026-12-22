#include "FrontEnd/SinglePlayer/Sniper2_FrontEnd_SinglePlayer_Challenge.h"
#include "FrontEnd/SinglePlayer/Sniper2_FrontEnd_SinglePlayer_Mission_Select.h"
#include "Interface/Asura_CommandConsole.h"
#include "Core/Sniper2_Settings.h"
#include "DLC/DLC_Assets/Sniper2_Asset_MetaData_Level.h"
#include "Multiplayer/Sniper2_Multiplayer_GameRules.h"
#include "Blueprint/Asura_Blueprint.h"
#include "Camera/Asura_Camera.h"
#include "Blueprint/Sniper2_Blueprint_HashIDs.h"
#include "Actor/Sniper2_Actor_HUDHandler.h"


// data: 0x01E66C18
int Sniper2_FrontEnd_SinglePlayer_Challenge::s_iMapIndexForFilter;
// data: 0x01E66C1C
bool Sniper2_FrontEnd_SinglePlayer_Challenge::s_bMapIndexForFilterChanged;
// data: 0x01E66C1D
bool Sniper2_FrontEnd_SinglePlayer_Challenge::s_bGameTypeIndexForFilterChanged;
// data: 0x01E66C20
int Sniper2_FrontEnd_SinglePlayer_Challenge::s_iGameTypeIndexForFilter;
// data: 0x01E66C24
unsigned int Sniper2_FrontEnd_SinglePlayer_Challenge::s_uSelectedChallengeMissionHash;




// data: 0x01A376A8
static int s_aiChallengeGameTypes[] = {
    SNIPER2_GAMETYPE_KILL_TALLY,
    SNIPER2_GAMETYPE_BOMBINGRUN
};







// match: 0x0166F170
void Sniper2_FrontEnd_SinglePlayer_Challenge::AddCommands()
{
    Asura_CommandConsole::AddCmd(L"Frontend.SinglePlayer.Challenge.OnInit", Cmd_OnInit);
    Asura_CommandConsole::AddCmd(L"Frontend.SinglePlayer.Challenge.OnUpdate", Cmd_OnUpdate);
    Asura_CommandConsole::AddCmd(L"Frontend.SinglePlayer.Challenge.OnDeInit", Cmd_OnDeInit);

    Asura_CommandConsole::AddCmd(L"Frontend.SinglePlayer.Challenge.PopulateMapList", Challenge_PopulateMapList);
    Asura_CommandConsole::AddCmd(L"Frontend.SinglePlayer.Challenge.PopulateGameTypeList", Challenge_PopulateGameTypeList);
}
// match: 0x0166F220
void Sniper2_FrontEnd_SinglePlayer_Challenge::AddVariables()
{

    Asura_CommandConsole::AddVar(L"Frontend.SinglePlayer.Challenge.MapIndex", &s_iMapIndexForFilter, 0, 100).SetPointerToModifiedFlag(&s_bMapIndexForFilterChanged);

    Asura_CommandConsole::AddVar(L"Frontend.SinglePlayer.Challenge.GameTypeIndex", &s_iGameTypeIndexForFilter, 0, 100).SetPointerToModifiedFlag(&s_bGameTypeIndexForFilterChanged);

}
// match: 0x0166F2C0
bool Sniper2_FrontEnd_SinglePlayer_Challenge::Cmd_OnInit(bool bHelp)
{
    if (!bHelp) {


        Sniper2_FrontEnd_SinglePlayer_Mission_Select::SetMissionIndex(-1);

    } else {

        Asura_CommandConsole::PrintRaw(L"Challenge menu initialisation");
    }

    return true;
}
// match: 0x0166F330
bool Sniper2_FrontEnd_SinglePlayer_Challenge::Cmd_OnUpdate(bool bHelp)
{
    if (!bHelp) { // RULE-EXCEPTION: R17, target jumps over help on the empty non-help path.


    } else {

        Asura_CommandConsole::PrintRaw(L"Challenge menu update");
    }

    return true;
}
// match: 0x0166F390
bool Sniper2_FrontEnd_SinglePlayer_Challenge::Cmd_OnDeInit(bool bHelp)
{
    if (!bHelp) {


        int iGameType = s_aiChallengeGameTypes[s_iGameTypeIndexForFilter];
        unsigned int uMapIndex = s_iMapIndexForFilter;
        if (uMapIndex < Sniper2_Asset_MetaData_Level::GetNumberOfCoopMissions(iGameType)) {

            s_uSelectedChallengeMissionHash = Sniper2_Asset_MetaData_Level::GetCoopMissionByIndex(uMapIndex, iGameType);

        } else {

            ASURA_ASSERT(false, "Invalid challenge map index");
        }


    } else {

        Asura_CommandConsole::PrintRaw(L"Challenge menu shutdown");
    }

    return true;
}
// match: 0x0166F4B0
bool Sniper2_FrontEnd_SinglePlayer_Challenge::Challenge_PopulateMapList(unsigned int uIndex, bool bInterrogate, bool bHelp)
{
    if (bHelp || bInterrogate) {

        Asura_CommandConsole::PrintRaw(L"Populates a list box with a list of available maps to play");

    } else {

        if (s_iGameTypeIndexForFilter >= static_cast<int>(_countof(s_aiChallengeGameTypes))) {

            ASURA_ASSERT(false, "Invalid game type index");
            return false;
        }

        int iGameType = s_aiChallengeGameTypes[s_iGameTypeIndexForFilter];
        if (uIndex < Sniper2_Asset_MetaData_Level::GetNumberOfCoopMissions(iGameType)) {

            unsigned int uMissionHash = Sniper2_Asset_MetaData_Level::GetCoopMissionByIndex(uIndex, iGameType);
            const Sniper2_Asset_MetaData_Level *const pxMapHeader = Sniper2_Asset_MetaData_Level::GetEntryByBPHash(uMissionHash);
            if (pxMapHeader) {

                Asura_CommandConsole::Printf(L"%s", pxMapHeader->GetLocalisedName());

            } else {





                Asura_CommandConsole::Printf(L"%s", L"NAME MISSING");
            }

            return true;
        }
    }
    return false;
}
// match: 0x0166F620
bool Sniper2_FrontEnd_SinglePlayer_Challenge::Challenge_PopulateGameTypeList(unsigned int uIndex, bool bInterrogate, bool bHelp)
{
    if (bHelp) {

        Asura_CommandConsole::PrintRaw(L"Prints the name of the currently selected game type lobby index");

    } else {


        if (uIndex < _countof(s_aiChallengeGameTypes)) {

            GameType eGameType = static_cast<GameType>(s_aiChallengeGameTypes[uIndex]);
            Asura_CommandConsole::Printf(L"%s", Sniper2_Multiplayer_GameRules::GetGametypeName(eGameType));
            return true;

        } else {





            Asura_CommandConsole::Printf(L"%s", L"NAME MISSING");
        }
    }


    return false;
}
