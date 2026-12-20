#pragma once

#include "Core/Profile/Sniper2_Platform_PlayerProfile_Display.h"

class Sniper2_FrontEnd_Options_Display {
public:
    static void AddCommands();
    static void AddVariables();

private:
    static void Platform_AddCommands();
    static void Platform_AddVariables();
    static bool Cmd_OnInit(bool);
    static bool Cmd_OnUpdate(bool);
    static bool Cmd_OnDeInit(bool);
    static bool Cmd_SetToDefaults(bool);
    static bool Platform_ConsoleCmd_ChangeResolution(unsigned int, bool, bool);
    static bool Platform_ConsoleCmd_ResolutionsList(unsigned int, bool, bool);
    static bool Platform_ConsoleCmd_CurrentResolution(unsigned int, bool, bool);
    static bool Platform_ConsoleCmd_AcceptNewRes(bool);
    static void Platform_RevertResolution();
    static Sniper2_Platform_DisplaySettings s_xDisplaySettings;
};
