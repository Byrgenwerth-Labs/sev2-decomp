#include "FrontEnd/Options/Sniper2_FrontEnd_Options_Controls.h"
#include "Core/Sniper2_Settings.h"
#include "Core/Profile/Sniper2_PlayerProfile.h"
#include "Interface/Asura_CommandConsole.h"

















// data: 0x01E66A04
Sniper2_ControlsSettings Sniper2_FrontEnd_Options_Controls::s_xControlsSettings;

// match: 0x0166DD60
// Sniper2_FrontEnd_Options_Controls::AddCommands
void Sniper2_FrontEnd_Options_Controls::AddCommands()
{
    Asura_CommandConsole::AddCmd(L"Frontend.Options.Controls.OnInit", Sniper2_FrontEnd_Options_Controls::Cmd_OnInit);
    Asura_CommandConsole::AddCmd(L"Frontend.Options.Controls.OnUpdate", Sniper2_FrontEnd_Options_Controls::Cmd_OnUpdate);
    Asura_CommandConsole::AddCmd(L"Frontend.Options.Controls.OnDeInit", Sniper2_FrontEnd_Options_Controls::Cmd_OnDeInit);
    Asura_CommandConsole::AddCmd(L"Frontend.Options.Controls.SetToDefaults", Sniper2_FrontEnd_Options_Controls::Cmd_SetToDefaults);
}

// match: 0x0166DE00
// Sniper2_FrontEnd_Options_Controls::AddVariables
void Sniper2_FrontEnd_Options_Controls::AddVariables()
{
    if (Asura_CommandConsole::VarExists(L"Frontend.Options.Controls.Layout")) {
        Asura_CommandConsole::RemoveVar(L"Frontend.Options.Controls.Layout", false);
    }
    if (Asura_CommandConsole::VarExists(L"Frontend.Options.Controls.InvertYAxis")) {
        Asura_CommandConsole::RemoveVar(L"Frontend.Options.Controls.InvertYAxis", false);
    }
    if (Asura_CommandConsole::VarExists(L"Frontend.Options.Controls.XSensitivity")) {
        Asura_CommandConsole::RemoveVar(L"Frontend.Options.Controls.XSensitivity", false);
    }
    if (Asura_CommandConsole::VarExists(L"Frontend.Options.Controls.YSensitivity")) {
        Asura_CommandConsole::RemoveVar(L"Frontend.Options.Controls.YSensitivity", false);
    }
    // RULE-EXCEPTION: R4, CommandConsole::AddVar takes int* for enum control layout
    Asura_CommandConsole::AddVar(L"Frontend.Options.Controls.Layout", reinterpret_cast<int *>(&s_xControlsSettings.m_eControlLayout), 0, 3);
    Asura_CommandConsole::AddVar(L"Frontend.Options.Controls.InvertYAxis", &s_xControlsSettings.m_bInvertYAxis);
    Asura_CommandConsole::AddVar(L"Frontend.Options.Controls.XSensitivity", &s_xControlsSettings.m_fXAxisSensitivity, s_xControlsSettings.GetMinXSensitivity(), s_xControlsSettings.GetMaxXSensitivity());
    Asura_CommandConsole::AddVar(L"Frontend.Options.Controls.YSensitivity", &s_xControlsSettings.m_fYAxisSensitivity, s_xControlsSettings.GetMinYSensitivity(), s_xControlsSettings.GetMaxYSensitivity());
}

// match: 0x0166DFA0
// Sniper2_FrontEnd_Options_Controls::Cmd_OnInit
bool Sniper2_FrontEnd_Options_Controls::Cmd_OnInit(bool bHelp)
{
    // RULE-EXCEPTION: R17, empty if (bHelp) branch required by target's 2-byte jmp
    if (bHelp) {
    } else {
        s_xControlsSettings = Sniper2_Settings::GetPlayerProfile().GetControlsSettings();
        Asura_CommandConsole::PrintRaw(L"Controls menu init");
    }
    return true;
}

// match: 0x0166E040
// Sniper2_FrontEnd_Options_Controls::Cmd_OnUpdate
bool Sniper2_FrontEnd_Options_Controls::Cmd_OnUpdate(bool bHelp)
{
    // RULE-EXCEPTION: R17, empty if (bHelp) branch required by target's 2-byte jmp
    if (bHelp) {
    } else {
        Asura_CommandConsole::PrintRaw(L"Controls menu update");
    }
    return true;
}

// match: 0x0166E0A0
// Sniper2_FrontEnd_Options_Controls::Cmd_OnDeInit
bool Sniper2_FrontEnd_Options_Controls::Cmd_OnDeInit(bool bHelp)
{
    // RULE-EXCEPTION: R17, empty if (bHelp) branch required by target's 2-byte jmp
    if (bHelp) {
    } else {
        const Sniper2_ControlsSettings &xControlsSettings = Sniper2_Settings::GetPlayerProfile().GetControlsSettings();
        if (xControlsSettings != s_xControlsSettings) {
            Sniper2_Settings::GetPlayerProfile().SetControlsSettings(s_xControlsSettings);
        }
        Asura_CommandConsole::PrintRaw(L"Controls menu shutdown");
    }
    return true;
}

// match: 0x0166E140
// Sniper2_FrontEnd_Options_Controls::Cmd_SetToDefaults
bool Sniper2_FrontEnd_Options_Controls::Cmd_SetToDefaults(bool bHelp)
{
    // RULE-EXCEPTION: R17, empty if (bHelp) branch required by target's 2-byte jmp
    if (bHelp) {
    } else {
        s_xControlsSettings.SetLocalToDefaults();
        Sniper2_Settings::GetPlayerProfile().SetControlsSettings(s_xControlsSettings);
        Asura_CommandConsole::PrintRaw(L"Controls menu shutdown");
    }
    return true;
}
