#include "FrontEnd/Sniper2_FrontEnd_Preferences.h"
#include "Interface/Asura_CommandConsole.h"












// match: 0x0166C410
// Sniper2_FrontEnd_Preferences::AddCommands
void Sniper2_FrontEnd_Preferences::AddCommands()
{
    Asura_CommandConsole::AddCmd(L"FrontEnd.Preferences.OnInit", Cmd_OnInit);
    Asura_CommandConsole::AddCmd(L"FrontEnd.Preferences.OnUpdate", Cmd_OnUpdate);
    Asura_CommandConsole::AddCmd(L"FrontEnd.Preferences.OnDeInit", Cmd_OnDeInit);
}

// match: 0x0166C4A0
// Sniper2_FrontEnd_Preferences::Cmd_OnInit
bool Sniper2_FrontEnd_Preferences::Cmd_OnInit(bool bHelp)
{
    if (!bHelp)
    { // RULE-EXCEPTION: R17, empty true branch required for jne+2/jmp+D stub pattern
    }
    else
    {
        Asura_CommandConsole::PrintRaw(L"Preferences menu initialisation");
    }

    return true;
}

// match: 0x0166C500
// Sniper2_FrontEnd_Preferences::Cmd_OnUpdate
bool Sniper2_FrontEnd_Preferences::Cmd_OnUpdate(bool bHelp)
{
    if (!bHelp)
    { // RULE-EXCEPTION: R17, empty true branch required for jne+2/jmp+D stub pattern
    }
    else
    {
        Asura_CommandConsole::PrintRaw(L"Preferences menu update");
    }

    return true;
}

// match: 0x0166C560
// Sniper2_FrontEnd_Preferences::Cmd_OnDeInit
bool Sniper2_FrontEnd_Preferences::Cmd_OnDeInit(bool bHelp)
{
    if (!bHelp)
    { // RULE-EXCEPTION: R17, empty true branch required for jne+2/jmp+D stub pattern
    }
    else
    {
        Asura_CommandConsole::PrintRaw(L"Preferences menu shutdown");
    }

    return true;
}
