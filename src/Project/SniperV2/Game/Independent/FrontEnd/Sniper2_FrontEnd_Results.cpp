#include "FrontEnd/Sniper2_FrontEnd_Results.h"
#include "Interface/Asura_CommandConsole.h"












// match: 0x0166C5C0
// Sniper2_FrontEnd_Results::AddCommands
void Sniper2_FrontEnd_Results::AddCommands()
{
    Asura_CommandConsole::AddCmd(L"FrontEnd.Results.OnInit", Cmd_OnInit);
    Asura_CommandConsole::AddCmd(L"FrontEnd.Results.OnUpdate", Cmd_OnUpdate);
    Asura_CommandConsole::AddCmd(L"FrontEnd.Results.OnDeInit", Cmd_OnDeInit);
}

// match: 0x0166C650
// Sniper2_FrontEnd_Results::Cmd_OnInit
bool Sniper2_FrontEnd_Results::Cmd_OnInit(bool bHelp)
{
    if (!bHelp)
    { // RULE-EXCEPTION: R17, empty true branch required for jne+2/jmp+D stub pattern
    }
    else
    {
        Asura_CommandConsole::PrintRaw(L"Results menu initialisation");
    }

    return true;
}

// match: 0x0166C6B0
// Sniper2_FrontEnd_Results::Cmd_OnUpdate
bool Sniper2_FrontEnd_Results::Cmd_OnUpdate(bool bHelp)
{
    if (!bHelp)
    { // RULE-EXCEPTION: R17, empty true branch required for jne+2/jmp+D stub pattern
    }
    else
    {
        Asura_CommandConsole::PrintRaw(L"Results menu update");
    }

    return true;
}

// match: 0x0166C710
// Sniper2_FrontEnd_Results::Cmd_OnDeInit
bool Sniper2_FrontEnd_Results::Cmd_OnDeInit(bool bHelp)
{
    if (!bHelp)
    { // RULE-EXCEPTION: R17, empty true branch required for jne+2/jmp+D stub pattern
    }
    else
    {
        Asura_CommandConsole::PrintRaw(L"Results menu shutdown");
    }

    return true;
}
