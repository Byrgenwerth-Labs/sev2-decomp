#pragma once

// guess: Sniper2_FrontEnd_Options_ControlLayout: out-of-line functions in Sniper2_FrontEnd_Options_ControlLayout.cpp (6)
// pdbx: 0x14480, 1 bytes
class Sniper2_FrontEnd_Options_ControlLayout {
public:
    static void AddCommands();
    static void AddVariables();
private:
    static bool Cmd_OnInit(bool bHelp);
    static bool Cmd_OnUpdate(bool bHelp);
    static bool Cmd_OnDeInit(bool bHelp);
    static bool Cmd_ListLayout(unsigned int uElementIndex, bool bInterrogate, bool bHelp);
    static bool s_bFirstUpdate;
};
