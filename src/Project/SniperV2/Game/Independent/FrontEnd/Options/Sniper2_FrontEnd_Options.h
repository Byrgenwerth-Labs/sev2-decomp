#pragma once

// guess: Sniper2_FrontEnd_Options: out-of-line functions in Sniper2_FrontEnd_Options.cpp (7)
// pdbx: 0x144B2, 1 bytes
class Sniper2_FrontEnd_Options {
public:
    static void AddCommands();
    static void AddVariables();
private:
    static bool Cmd_OnInit(const char *szArg, bool bInterrogate, bool bHelp);
    static bool Cmd_OnUpdate(bool bHelp);
    static bool Cmd_OnDeInit(bool bHelp);
    static bool Cmd_OnBack(const char *szArg, bool bInterrogate, bool bHelp);
    static bool Cmd_GetVersionString(unsigned int uIndex, bool bInterrogate, bool bHelp);
};
