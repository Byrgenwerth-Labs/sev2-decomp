#pragma once

// guess: Sniper2_HUD_Binoculars: out-of-line functions in Sniper2_HUD_Binoculars.cpp (5)
// pdbx: 0x1441D, 1 bytes
class Sniper2_HUD_Binoculars {
public:
    static void AddCommands();
    static void AddVariables();
private:
    static bool Cmd_OnInit(bool bHelp);
    static bool Cmd_OnUpdate(bool bHelp);
    static bool Cmd_OnDeInit(bool bHelp);
    static unsigned int s_uBinocularsCamFSFX;
    static float s_fBlurTimer;
    static float s_afBinocularsCamFSFXFocusOffsets[4];
};
