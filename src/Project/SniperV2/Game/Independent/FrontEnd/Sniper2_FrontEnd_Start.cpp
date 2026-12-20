#include "FrontEnd/Sniper2_FrontEnd_Start.h"
#include "Core/Sniper2_Core.h"
#include "FrontEnd/Sniper2_FrontEnd.h"
#include "Interface/Asura_CommandConsole.h"
#include "Camera/Asura_Camera.h"
#include "Blueprint/Asura_Blueprint.h"
#include "Core/Asura_FunctionSequencer.h"
#include "Core/Asura_StringBuffer.h"
#include "Core/Asura_Timers.h"
#include "Core/Sniper2_Settings.h"
#include "Entity/Asura_Entity_System.h"
#include "FrontEnd/Sniper2_FrontEnd_3DMenuHandler.h"
#include "LoadAndSave/PlayerProfile/Sniper2_PlayerProfileLoadAndSave.h"
#include "Network/Asura_Network.h"










// match: 0x0166C9A0
void Sniper2_FrontEnd_Start::AddCommands()
{
    Asura_CommandConsole::AddCmd(L"FrontEnd.Start.OnInit", Sniper2_FrontEnd_Start::Cmd_OnInit);
    Asura_CommandConsole::AddCmd(L"FrontEnd.Start.OnUpdate", Sniper2_FrontEnd_Start::Cmd_OnUpdate);
    Asura_CommandConsole::AddCmd(L"FrontEnd.Start.OnDeInit", Sniper2_FrontEnd_Start::Cmd_OnDeInit);
}
// match: 0x0166CA30
bool Sniper2_FrontEnd_Start::Cmd_OnInit(const char *szArg, bool bInterrogate, bool bHelp)
{
    if (bHelp || bInterrogate) {

        Asura_CommandConsole::Printf(L"Start menu init");
    }
    return true;
}
// match: 0x0166CAA0
bool Sniper2_FrontEnd_Start::Cmd_OnUpdate(bool bHelp)
{
    if (!bHelp) {


        Sniper2_FrontEnd_Start::Platform_Update();

    } else {

        Asura_CommandConsole::PrintRaw(L"Start menu update");

    }
    return true;
}
// match: 0x0166CB10
bool Sniper2_FrontEnd_Start::Cmd_OnDeInit(const char *szArg, bool bInterrogate, bool bHelp)
{
    if (!bHelp) { // RULE-EXCEPTION: R17, target emits jmp over empty if(!bHelp) branch (75 bytes vs 73 for if(bHelp))


    } else {

        Asura_CommandConsole::PrintRaw(L"Start menu shutdown");

    }
    return true;
}
