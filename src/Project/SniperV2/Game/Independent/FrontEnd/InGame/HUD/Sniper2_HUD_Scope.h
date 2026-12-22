#pragma once

template <typename T> class Asura_Graph;
// pdbx: 0x12264, 1 bytes
class Sniper2_HUD_Scope {
public:
    static void AddCommands();
    static void AddVariables();
    // match: 0x01700630
    static void BeginZoomClickFSFX() { s_fZoomClickTimer = 0.0f; }
    static void DisplayAmmo(bool bLowAmmo);
    static void DisplayStanceIcons();
    static void ResetDisplayConditions();
private:
    static bool Cmd_OnInit(bool bHelp);
    static bool Cmd_OnUpdate(bool bHelp);
    static bool Cmd_OnDeInit(bool bHelp);
    static bool Cmd_RenderAwarenessMeter2D(bool bHelp);
    static unsigned int s_uScopeCamFSFX;
    static unsigned int s_uZoomClickFSFX;
    static Asura_Graph<float> *s_pxZoomClickCurve;
    static float s_fZoomClickTime;
    static float s_fZoomClickTimer;
    static float s_fBlurTimer;
    static float s_afScopeCamFSFXFocusOffsets[4];
    static float s_fAmmoDisplayTimer;
    static float s_fStanceDisplayTimer;
    static float s_fHUDDisplayTime;
    static bool s_bDisplayAmmo;
    static bool s_bDisplayStanceIcons;
    static bool s_bDisplayHeartBeat;
};
