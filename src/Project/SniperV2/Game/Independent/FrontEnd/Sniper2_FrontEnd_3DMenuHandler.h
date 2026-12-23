#pragma once
#include "Entity/Cutscene/Asura_ServerEntity_CutsceneController.h"
class Asura_ServerEntity_CutsceneController;
class Asura_String;

// pdbx: 0x24916, 1 bytes
class Sniper2_FrontEnd_3DMenuHandler {
public:
    static void AddCommands();
    static bool Cmd_ActivateCutscene(const char *szArg, bool bInterrogate, bool bHelp);
    static void Update();
    static void Reset();
    // match: 0x01656510
    static bool GetIsTransitionCutscene() { return s_bIsTransitionCutscene; }
private:
    static void ActivateCutscene(const Asura_String &xCutscene);
    static const Asura_ServerEntity_CutsceneController *GetCutsceneController(const Asura_String &xCutsceneName);
    static float GetOffsetDistance();
    static void UpdateCutsceneCameraPosition();
    static float GetOffsetValueFromBP(const Asura_String &xMenu);
    static void CheckIfCorrectMenuIsOpen();
    static Asura_String s_xCurrentCutscene;
    static Asura_String s_xRequestedCutscene;
    static Asura_String s_xTargetCutscene;
    static float s_f3DMenuOffset;
    static float s_fPreviousOffsetDistance;
    static bool s_bIsTransitionCutscene;
};
