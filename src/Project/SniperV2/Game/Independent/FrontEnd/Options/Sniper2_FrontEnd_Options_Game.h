#pragma once

#include "Core/Profile/Sniper2_PlayerProfile_Game.h"

// 0x14475: 1 bytes, unique name VSniper2_FrontEnd_Options_Game@@, property 0x0200
class Sniper2_FrontEnd_Options_Game {
public:
    static void AddCommands();
    static void AddVariables();
private:
    static bool Cmd_OnInit(bool);
    static bool Cmd_OnUpdate(bool);
    static bool Cmd_OnDeInit(bool);
    static Sniper2_GeneralGameSettings s_xGeneralGameSettings;
};
