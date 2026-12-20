#pragma once

// guess: Sniper2_FrontEnd_Coop: out-of-line functions in Sniper2_FrontEnd_Coop.cpp (4)
// pdbx: 0x145CE, 1 bytes
class Sniper2_FrontEnd_Coop {
public:
    static void AddCommands();
    static bool Cmd_OnInit(bool bHelp);
    static bool Cmd_OnUpdate(bool bHelp);
    static bool Cmd_OnDeInit(bool bHelp);
};
