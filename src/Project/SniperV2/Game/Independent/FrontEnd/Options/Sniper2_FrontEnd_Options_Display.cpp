#include "FrontEnd/Options/Sniper2_FrontEnd_Options_Display.h"
#include "Interface/Asura_CommandConsole.h"
#include "Core/Sniper2_Settings.h"
#include "Core/Profile/Sniper2_PlayerProfile.h"



















// data: 0x01E66A18
Sniper2_Platform_DisplaySettings Sniper2_FrontEnd_Options_Display::s_xDisplaySettings;

// match: 0x0166E1C0
void Sniper2_FrontEnd_Options_Display::AddCommands()
{
    Asura_CommandConsole::AddCmd(L"Frontend.Options.Display.OnInit", Cmd_OnInit);
    Asura_CommandConsole::AddCmd(L"Frontend.Options.Display.OnUpdate", Cmd_OnUpdate);
    Asura_CommandConsole::AddCmd(L"Frontend.Options.Display.OnDeInit", Cmd_OnDeInit);
    Asura_CommandConsole::AddCmd(L"Frontend.Options.Display.SetToDefaults", Cmd_SetToDefaults);

    Platform_AddCommands();
}

// match: 0x0166E260
void Sniper2_FrontEnd_Options_Display::AddVariables()
{
    Asura_CommandConsole::AddVar(L"Frontend.Options.Display.Brightness", &s_xDisplaySettings.m_fBrightness, 0.0f, 1.0f).SetPointerToModifiedFlag(&Sniper2_DisplaySettings::s_bBrightnessChanged);

    Platform_AddVariables();
}

// match: 0x0166E2E0
bool Sniper2_FrontEnd_Options_Display::Cmd_OnInit(bool bHelp)
{
    if (bHelp) { // RULE-EXCEPTION: R17, target emits je +2 / jmp over else for empty if (bHelp)

    } else {

        s_xDisplaySettings = Sniper2_Settings::GetPlayerProfile().GetDisplaySettings();
        Asura_CommandConsole::PrintRaw(L"Display menu init");
    }

    return true;
}

// match: 0x0166E3A0
bool Sniper2_FrontEnd_Options_Display::Cmd_OnUpdate(bool bHelp)
{
    if (bHelp) { // RULE-EXCEPTION: R17, target emits je +2 / jmp over else for empty if (bHelp)

    } else {

        const Sniper2_Platform_DisplaySettings &xDisplaySettings = Sniper2_Settings::GetPlayerProfile().GetDisplaySettings();
        if (xDisplaySettings != s_xDisplaySettings) {

            Sniper2_Settings::GetPlayerProfile().SetDisplaySettings(s_xDisplaySettings);
        }

        Asura_CommandConsole::PrintRaw(L"Controls menu update");
    }

    return true;
}

// match: 0x0166E440
bool Sniper2_FrontEnd_Options_Display::Cmd_OnDeInit(bool bHelp)
{
    if (bHelp) { // RULE-EXCEPTION: R17, target emits je +2 / jmp over else for empty if (bHelp)

    } else {

        Asura_CommandConsole::PrintRaw(L"Controls menu shutdown");
    }

    return true;
}

// match: 0x0166E4A0
bool Sniper2_FrontEnd_Options_Display::Cmd_SetToDefaults(bool bHelp)
{
    if (bHelp) { // RULE-EXCEPTION: R17, target emits je +2 / jmp over else for empty if (bHelp)

    } else {

        s_xDisplaySettings.SetLocalToDefaults();
        Sniper2_Settings::GetPlayerProfile().SetDisplaySettings(s_xDisplaySettings);

        Asura_CommandConsole::PrintRaw(L"Display menu set to defaults");
    }

    return true;
}
