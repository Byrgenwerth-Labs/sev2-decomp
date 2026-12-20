#pragma once

// guess: Sniper2_FrontEnd_MapAndObjectives: out-of-line functions in Sniper2_Frontend_MapAndObjectives.cpp (10)
// pdbx: 0x144CD, 1 bytes
class Sniper2_FrontEnd_MapAndObjectives {
public:
    static void AddConsoleCmds();
    static void AddConsoleVars();
private:
    static bool Cmd_OnInit(bool bHelp);
    static bool Cmd_OnUpdate(bool bHelp);
    static bool Cmd_OnDeInit(bool bHelp);
    static bool Cmd_CanRenderReadyObjective(int iValue, bool bHelp, bool bInterrogate);
    static bool Cmd_CanRenderPendingObjective(int iValue, bool bHelp, bool bInterrogate);
    static bool Cmd_CanRenderCompleteObjective(int iValue, bool bHelp, bool bInterrogate);
    static bool Cmd_RenderObjectiveText(unsigned int uIndex, bool bInterrogate, bool bHelp);
    static bool Cmd_RenderMap(bool bHelp);
};
