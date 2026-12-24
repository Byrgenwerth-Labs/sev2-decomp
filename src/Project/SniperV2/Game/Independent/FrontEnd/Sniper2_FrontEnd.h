#pragma once
#include "Core/Sniper2_Core.h"





















// pdbx: 0x24921, 1 bytes
class Sniper2_FrontEnd {
public:
    enum SNIPER2_FRONTEND_STATE {
        SNIPER2_FRONTEND_VOID = 0,
        SNIPER2_FRONTEND_LOADING_FRONTEND = 1,
        SNIPER2_FRONTEND_LOADING_GAME_DATA = 2,
        SNIPER2_FRONTEND_IIS = 3,
        SNIPER2_FRONTEND_IN_MENUS = 4,
        SNIPER2_FRONTEND_STARTGAME = 5,
        SNIPER2_FRONTEND_EXIT = 6,
        SNIPER2_FRONTEND_ACTIVE_ONLINE_MENU = 7,
    };
    static void Initialise();
    static void Shutdown();
    static void Update();
    // match: 0x01677600
    static Sniper2_FrontEnd::SNIPER2_FRONTEND_STATE GetState() { return s_eState; }
    static void AddVariables();
    static void AddCommands();
    static void CustomiseMainLoop(bool bAdd);
    static void StartAsyncLoad(bool bInitialiseAsyncLoader, bool bSetLoadingScreen);
    // match: 0x014E7A20
    static bool IsLoading() { return s_eState == SNIPER2_FRONTEND_LOADING_FRONTEND; }
    static void RequestIIS();

    // match: 0x014E7B20
    static bool GetHasPassedThroughMainMenu() { return s_bPassedThroughMainMenu; }
    static void SetRequestedIIS(bool);
    // match: 0x014F5A50
    static bool GetHasRequestedIIS() { return s_bRequestedIIS; }
    // match: 0x01663D00
    static bool GetCheatUnlockLevels() { return s_bCheatUnlockLevels; }

private:
    // match: 0x016552F0
    static void RequestState(Sniper2_FrontEnd::SNIPER2_FRONTEND_STATE eState) { s_ePendingState = eState; }
    static void Enter_Void();
    static void Update_Void();
    static void Exit_Void();
    static void Enter_LoadingFrontEnd();
    static void Update_LoadingFrontEnd();
    static void Exit_LoadingFrontEnd();
    static void Enter_IIS();
    static void Update_IIS();
    static void Exit_IIS();
    static void Enter_InMenus();
    static void Update_InMenus();
    static void Exit_InMenus();
    static void Enter_ActiveOnlineMenu();
    static void Update_ActiveOnlineMenu();
    static void Exit_ActiveOnlineMenu();
    static void Render(bool bFakeRender);
    static void UpdateProjectedCursor();
    static const char *Get3DEnvLevelPath();
    static bool Cmd_SetBackToMenu(int iMenu, bool bInterrogate, bool bHelp);
    static bool Cmd_GetMenuHeader(unsigned int uElementIndex, bool bInterrogate, bool bHelp);
    static char s_acLevelName[96];
    static Sniper2_FrontEnd::SNIPER2_FRONTEND_STATE s_eState;
    static Sniper2_FrontEnd::SNIPER2_FRONTEND_STATE s_ePendingState;
    static bool s_bRequestedIIS;
    static bool s_bWaitingForPlayers;
    static bool s_bRequestLobbyEntry;
    static float s_fTimeWaitingForPlayers;
    static int s_iBackToMenu;
    static bool s_bPassedThroughMainMenu;
    static bool s_bCheatUnlockLevels;
    static bool s_bSniperDemo;
};
