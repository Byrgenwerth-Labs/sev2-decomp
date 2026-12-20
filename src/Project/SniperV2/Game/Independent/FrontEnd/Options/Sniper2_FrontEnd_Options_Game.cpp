#include "FrontEnd/Options/Sniper2_FrontEnd_Options_Game.h"
#include "Core/Sniper2_Settings.h"
#include "Core/Profile/Sniper2_PlayerProfile.h"
#include "Interface/Asura_CommandConsole.h"

















// data: 0x01E66A28
Sniper2_GeneralGameSettings Sniper2_FrontEnd_Options_Game::s_xGeneralGameSettings;

// match: 0x0166E520
// Sniper2_FrontEnd_Options_Game::AddCommands
void Sniper2_FrontEnd_Options_Game::AddCommands()
{
    Asura_CommandConsole::AddCmd(L"Frontend.Options.Game.OnInit", Sniper2_FrontEnd_Options_Game::Cmd_OnInit);
    Asura_CommandConsole::AddCmd(L"Frontend.Options.Game.OnUpdate", Sniper2_FrontEnd_Options_Game::Cmd_OnUpdate);
    Asura_CommandConsole::AddCmd(L"Frontend.Options.Game.OnDeInit", Sniper2_FrontEnd_Options_Game::Cmd_OnDeInit);
}

// match: 0x0166E5B0
// Sniper2_FrontEnd_Options_Game::AddVariables
void Sniper2_FrontEnd_Options_Game::AddVariables()
{
    Asura_CommandConsole::AddVar(L"Frontend.Options.Game.Subtitles", &s_xGeneralGameSettings.m_bSubtitles);
    Asura_CommandConsole::AddVar(L"Frontend.Options.Game.TutorialsEnabled", &s_xGeneralGameSettings.m_bTutorialsEnabled);
    Asura_CommandConsole::AddVar(L"Frontend.Options.Game.Vibration", &s_xGeneralGameSettings.m_bRumbles);
}

// match: 0x0166E640
// Sniper2_FrontEnd_Options_Game::Cmd_OnInit
bool Sniper2_FrontEnd_Options_Game::Cmd_OnInit(bool bHelp)
{
    if (bHelp) { // RULE-EXCEPTION: R17, empty true branch required for je+2/jmp stub pattern
    } else {
        s_xGeneralGameSettings = Sniper2_Settings::GetPlayerProfile().GetGeneralGameSettings();
        Asura_CommandConsole::PrintRaw(L"Controls menu init");
    }
    return true;
}

// match: 0x0166E6C0
// Sniper2_FrontEnd_Options_Game::Cmd_OnUpdate
bool Sniper2_FrontEnd_Options_Game::Cmd_OnUpdate(bool bHelp)
{
    if (bHelp) { // RULE-EXCEPTION: R17, empty true branch required for je+2/jmp stub pattern
    } else {
        Asura_CommandConsole::PrintRaw(L"Controls menu update");
    }
    return true;
}

// match: 0x0166E720
// Sniper2_FrontEnd_Options_Game::Cmd_OnDeInit
bool Sniper2_FrontEnd_Options_Game::Cmd_OnDeInit(bool bHelp)
{
    if (bHelp) { // RULE-EXCEPTION: R17, empty true branch required for je+2/jmp stub pattern
    } else {
        const Sniper2_GeneralGameSettings &xGeneralGameSettings = Sniper2_Settings::GetPlayerProfile().GetGeneralGameSettings();
        if (xGeneralGameSettings != s_xGeneralGameSettings) {
            Sniper2_Settings::GetPlayerProfile().SetGeneralGameSettings(s_xGeneralGameSettings);
        }
        Asura_CommandConsole::PrintRaw(L"Controls menu shutdown");
    }

    return true;
}
