#pragma once

class Sniper2_FrontEnd_Preferences {
public:
    static void AddCommands();
    static bool Cmd_OnInit(bool);
    static bool Cmd_OnUpdate(bool);
    static bool Cmd_OnDeInit(bool);
};
