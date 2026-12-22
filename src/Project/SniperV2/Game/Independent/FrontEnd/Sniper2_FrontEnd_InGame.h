#pragma once
#include "Collections/Asura_Collection_Vector.h" // guess: the inline ClearPageRequests needs the complete type
#include "Core/Sniper2_Enums.h"

template <typename T> class Asura_Collection_Vector;
class Asura_GUIMenu_Root;

// pdbx: 0x249B2, 1 bytes
class Sniper2_FrontEnd_InGame {
public:
    struct MenuPageRequest {
        /* 0x0000 */ GUIMENU_ID m_uPageID;
        /* 0x0004 */ bool m_bShouldHaveFocus;
    };
    static void AddCommands();
    static void AddVariables();
    static bool Cmd_GameWindSpeed(unsigned int uIndex, bool bInterrogate, bool bHelp);
    static bool Cmd_LocalPlayerAmmoCount(unsigned int uIndex, bool bInterrogate, bool bHelp);
    static bool Cmd_LocalPlayerGrenadeCount(unsigned int uIndex, bool bInterrogate, bool bHelp);
    static bool Cmd_LocalPlayerWeaponType(unsigned int uIndex, bool bInterrogate, bool bHelp);
    static bool Cmd_LocalPlayerHeartRate(unsigned int uIndex, bool bInterrogate, bool bHelp);
    static bool Cmd_IsTutorial(bool bHelp);
    static void RequestGameOverMenu(bool bIsSuccess, unsigned int uTextHashID, unsigned int uEndGameState);
    static void RequestPauseMenu();
    static void RequestMapAndObjectivesScreen(bool bShouldHaveFocus);
    static void RequestHUDScreen(bool bShouldHaveFocus);
    static void RequestScopeScreen(bool bShouldHaveFocus);
    static void RequestBinocularsScreen(bool bShouldHaveFocus);
    static void RequestInGameScreen(GUIMENU_ID uScreenToOpen, bool bShouldHaveFocus);
    static void ProcessMenuPageRequests();
    static void ReleasePauseMenu(bool bCloseImediate);
    static void ReleaseMapAndObjectivesScreen(bool bCloseImmediate);
    static void ReleaseHUDScreen(bool bCloseImmediate, bool bForceCompleteDestructionOfPage);
    static void ReleaseScopeScreen(bool bCloseImmediate, bool bOpenHUDPage);
    static void ReleaseBinocularsScreen(bool bCloseImmediate, bool bOpenHUDPage);
    static void ReleaseLoadoutScreen(bool bCloseImmediate);
    static void ReleaseBriefingScreen(bool bCloseImmediate);
    static void ReleaseMapLoadingScreen(bool bCloseImmediate);
    static void ReleaseAllLoadingScreens(bool bCloseImmediate);
    static unsigned int GetPauseMenuID();
    static bool IsHUDOpen(bool bIgnoreClosing);
    static bool IsPauseMenuOpen(bool bIgnoreClosing);
    static bool IsMapAndObjectivesScreenOpen(bool bIgnoreClosing);
    static bool IsScopeMenuOpen(bool bIgnoreClosing);
    static bool IsBinocularsMenuOpen(bool bIgnoreClosing);
    static bool IsLoadoutMenuOpen(bool bIgnoreClosing);
    static bool IsBriefingMenuOpen(bool bIgnoreClosing);
    static bool IsMapLoadingMenuOpen(bool bIgnoreClosing);
    static unsigned int GetMenuPageHash(GUIMENU_ID eMenuPage);
    static Asura_GUIMenu_Root *GetGUIMenuElement(STORED_WIDGETS eWidget, unsigned int uMenuPageHashIndex, bool bCheckMenuPageIsActive, bool bForceLookUp);
    static void ClearStoredHUDWidgets();
    // match: 0x014F1140
    static void ClearPageRequests() { s_xPageRequests.Clear(); }




























    // match: 0x014F7AB0
    static void SetIsLastMission(bool bSet) { s_bIsLastMission = bSet; }
private:
    static void UpdateUIObjects();
    static unsigned int s_auHashed_GUIMenuNames[11];
    static bool s_abWidgetLookedUp[75];
    static Asura_GUIMenu_Root *s_apxStoredWidgets[75];
    static unsigned int s_auStoredWidgetHashes[75];
    static bool s_bIsLastMission;
    static Asura_Collection_Vector<Sniper2_FrontEnd_InGame::MenuPageRequest> s_xPageRequests;
    static bool IsMenuPageOpen(GUIMENU_ID eMenuID, const bool bIgnoreClosing);
};
