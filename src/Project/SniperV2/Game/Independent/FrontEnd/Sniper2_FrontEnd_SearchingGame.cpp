#include "FrontEnd/Sniper2_FrontEnd_SearchingGame.h"
#include "FrontEnd/Sniper2_FrontEnd_HashIDs.h"
#include "GUIMenu/Sniper2_GUIMenu_MessageBox_Quickmatch.h"
#include "Interface/Asura_CommandConsole.h"




















// match: 0x0166C770
void Sniper2_FrontEnd_SearchingGame::AddCommands()
{
    Asura_CommandConsole::AddCmd(L"FrontEnd.SearchingGame.OnInit", Cmd_OnInit);
    Asura_CommandConsole::AddCmd(L"FrontEnd.SearchingGame.OnUpdate", Cmd_OnUpdate);
    Asura_CommandConsole::AddCmd(L"FrontEnd.SearchingGame.OnDeInit", Cmd_OnDeInit);
    Asura_CommandConsole::AddCmd(L"FrontEnd.SearchingGame.OnBack", Cmd_OnBack);
}

// match: 0x0166C810
bool Sniper2_FrontEnd_SearchingGame::Cmd_OnInit(bool bHelp)
{
    if (!bHelp) {

        Sniper2_GUIMenu_MessageBox_Quickmatch::GetInstance().Open(false);
    } else {

        Asura_CommandConsole::PrintRaw(L"SearchingGame menu initialisation");
    }

    return true;
}

// match: 0x0166C880
bool Sniper2_FrontEnd_SearchingGame::Cmd_OnUpdate(bool bHelp)
{
    if (!bHelp) { // RULE-EXCEPTION: R17, target emits jne +2 / jmp over else for empty if (!bHelp)

    } else {

        Asura_CommandConsole::PrintRaw(L"SearchingGame menu update");
    }

    return true;
}

// match: 0x0166C8E0
bool Sniper2_FrontEnd_SearchingGame::Cmd_OnDeInit(bool bHelp)
{
    if (!bHelp) { // RULE-EXCEPTION: R17, target emits jne +2 / jmp over else for empty if (!bHelp)

    } else {

        Asura_CommandConsole::PrintRaw(L"SearchingGame menu shutdown");
    }

    return true;
}

// match: 0x0166C940
bool Sniper2_FrontEnd_SearchingGame::Cmd_OnBack(bool bHelp)
{
    if (!bHelp) { // RULE-EXCEPTION: R17, target emits jne +2 / jmp over else for empty if (!bHelp)

    } else {

        Asura_CommandConsole::PrintRaw(L"SearchingGame menu transition back");
    }

    return true;
}
