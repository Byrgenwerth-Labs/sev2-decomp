#pragma once

class Sniper2_ControlsSettings;

// guess: Sniper2_FrontEnd_Options_Controls: out-of-line functions in Sniper2_FrontEnd_Options_Controls.cpp (6)
// pdbx: 0x1447A, 1 bytes
class Sniper2_FrontEnd_Options_Controls {
    friend class Sniper2_FrontEnd_Options_ControlLayout;
public:
    static void AddCommands();
    static void AddVariables();
private:
    static bool Cmd_OnInit(bool bHelp);
    static bool Cmd_OnUpdate(bool bHelp);
    static bool Cmd_OnDeInit(bool bHelp);
    static bool Cmd_SetToDefaults(bool bHelp);
    static Sniper2_ControlsSettings s_xControlsSettings;
};
