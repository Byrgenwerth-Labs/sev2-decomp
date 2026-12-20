#pragma once

// guess: Sniper2_FrontEnd_NetworkError: out-of-line functions in Sniper2_FrontEnd_NetworkError.cpp (5)
// pdbx: 0x144C6, 1 bytes
class Sniper2_FrontEnd_NetworkError {
public:
    static void AddCommands();
    static bool Cmd_OnInit(bool bHelp);
    static bool Cmd_OnUpdate(bool bHelp);
    static bool Cmd_OnDeInit(bool bHelp);
    static bool Cmd_OnContinuePressed(bool bHelp);
};
