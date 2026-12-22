#pragma once

#include "Core/Asura_LocalisedText.h"

class Asura_Blueprint;
class Asura_FSFX_Handler;
class Asura_Shake;

enum SNIPER2_GAMESTATE_ID {
    SNIPER2_GAMESTATE_STARTUP = 0,
    SNIPER2_GAMESTATE_IN_GAME = 1,
    SNIPER2_GAMESTATE_ROTATING = 2,
    SNIPER2_GAMESTATE_SHUTTING_DOWN = 3,
    SNIPER2_GAMESTATE_FRONT_END_DEVELOPMENT = 4,
    SNIPER2_GAMESTATE_FRONT_END = 5,
    SNIPER2_GAMESTATE_DEDICATEDLOBBY = 6
};

enum DEDICATED_LOBBY_STATE {
    DEDICATED_LOBBY_IDLE = 0,
    DEDICATED_LOBBY_INIT_NETLINK = 1,
    DEDICATED_LOBBY_GAMELOBBY = 2,
    DEDICATED_LOBBY_RECREATE_GAMELOBBY = 3,
    DEDICATED_LOBBY_QUITTING = 4
};

enum SNIPER2_SKU {
    SNIPER2_SKU_UNDEFINED = 0,
    SNIPER2_SKU_EU = 1,
    SNIPER2_SKU_US = 2,
    SNIPER2_NUM_SKUS = 3
};



















































class Sniper2_Core {
public:
    static void EarlyInitialise();
    static void LateInitialise();
    static void Reset();
    static void Shutdown();
    static bool MainLoop();
    // match: 0x014E6F10
    static void RequestState(SNIPER2_GAMESTATE_ID eNewState) { s_ePendingGameState = eNewState; }
    static SNIPER2_GAMESTATE_ID GetGamestate() { return s_eGameState; } // match: 0x014E8DF0
    static SNIPER2_GAMESTATE_ID GetPendingGamestate() { return s_ePendingGameState; } // match: 0x017AB100

    // match: 0x014E9270
    static void ForbidLeavingVoidState(bool bForbid) { s_bForbidLeavingVoid = bForbid; }

    static void InitialiseNetwork();
    static void ShutdownNetwork();
    static void GetHDRSettingsFromBP();
    static void SetHDR(bool);
    static bool SetFSFXValue(const unsigned int, const float, const float);
    static bool SetFSFXValue(const Asura_Blueprint &, const unsigned int, const float, const float);
    static bool ResetFSFXValue(const Asura_Blueprint &, const unsigned int);
    static void SetDoFFSFXFocusDistances(const unsigned int, const float *);
    static void SetPausedFSFX(bool);
    static void RestartLevel();












    // match: 0x014E6EC0
    static void RequestQuit() { RequestState(SNIPER2_GAMESTATE_SHUTTING_DOWN); }
    static bool HasQuitBeenRequested() { return s_bReadyToQuit; } // match: 0x01660270
    // match: 0x014E72F0
    static const char *GetLevelDir() { return Platform_GetLevelDir(); }
    static const char *GetLevelExt() { return Platform_GetLevelExt(); } // match: 0x014E7340
    // match: 0x01673940
    static Asura_FSFX_Handler *GetFSFXHandler() { return s_pxFSFXHandler; }
    static unsigned int GetFreeMem();
    static void BeginFileLoadCallback(const char *);
    static void EndFileLoadCallback(bool);
    static void QuitToFrontEnd();


    // match: 0x01655330
    static bool GetIsToFrontEndFromInGame() { return s_bIsToFrontEndFromInGame; }
    static void SetToFrontEndFromInGame(bool);
    static float GetPadRemovalTimer() { return s_fPadRemovalTimer; } // match: 0x014F0730
    static float GetMaxPadRemovalTime() { return s_fMaxPadRemovalTime; } // match: 0x014F0770
private:
    static void InitialiseLanguage();
    static void EnterState_DevelopmentFrontEnd();
    static void ExitState_DevelopmentFrontEnd();
    static void ExecuteState_DevelopmentFrontEnd();
    static void EnterState_FrontEnd();
    static void ExecuteState_FrontEnd();
    static void ExitState_FrontEnd();
    static void ExecuteState_Startup();
    static void ExitState_Startup();
    static void EnterState_DedicatedLobby();
    static void ExecuteState_DedicatedLobby();
    static void ExitState_DedicatedLobby();
    static void EnterState_InGame();
    static void ExecuteState_InGame();
    static void ExitState_InGame();
    static void EnterState_Rotating();
    static void ExecuteState_Rotating();
    static void ExitState_Rotating();
    static void EnterState_ShuttingDown();
    static void ExecuteState_ShuttingDown();
    static void ExitState_ShuttingDown();
    static void Platform_EarlyInitialise();
    static void Platform_LateInitialise();
    static void Platform_Update();
    static const char *Platform_GetLevelDir();
    static const char *Platform_GetLevelExt();
    static Asura_LocalisedText_Language Platform_GetLanguage();
    static SNIPER2_SKU Platform_GetSKU(bool &);
    static int GetCameraIndex(unsigned int);
    static bool CullCameraShakeCallback(const Asura_Shake &, int);
    static bool GetCanLookAtTriggerTrigger(int);
    static void CheckForStateChange();
    static bool ConsoleCmd_OnQuitToFrontEndPressed(bool);
    static bool ConsoleCmd_OnQuitApplicationPressed(bool);
    static bool ConsoleCmd_Restart(bool);
    static bool ConsoleCmd_OnRestartPressed(bool);
    static bool ConsoleCmd_QuitToFrontend(bool);
    static bool ConsoleCmd_StartGame(const char *, bool, bool);
    static void MemoryCheckpoint(unsigned int);
    static void AddConsoleCmdsAndVars();
    static bool Startup_Update();
    static void Startup_StartFMVsOrLegalScreenAsNecessary();
    static bool Startup_Has505FMVBeenPreloaded();
    static void Startup_ThreadFunc_PrebufferRebFMV(const void *);
    static void Startup_ThreadFunc_LoadLegalScreen(const void *);
    static void Startup_CommonFileDependentInitialise();
    static void Platform_Startup_AddFilesToLoad();
    static void CustomiseMainLoop();
    static unsigned int Platform_GetFreeMem();
    static void CheckAndUpdateControllerConnection();
    static bool Platform_IsControllerActive();
    static bool Platform_IsRewardSystemReady();
    static SNIPER2_GAMESTATE_ID s_eGameState;
    static SNIPER2_GAMESTATE_ID s_ePendingGameState;
    static bool s_bReadyToQuit;
    static bool s_bDisplayESRBNotices;
    static float s_fNetLinkRetryTimer;
    static DEDICATED_LOBBY_STATE s_eDedicatedLobbyState;
    static bool s_bInitialiseLobby;
    static bool s_bForbidLeavingVoid;
    static Asura_FSFX_Handler *s_pxFSFXHandler;
    static bool s_bIsToFrontEndFromInGame;
    static float s_fPadRemovalTimer;
    static const float s_fMaxPadRemovalTime;
    static unsigned int s_uFrameNumCheck;
};

// addr: 0x01A3AD28
extern const char *szLEVELDIR;
// addr: 0x01A3AD2C
extern const char *szLEVELEXT;
