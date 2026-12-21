#include "Sniper2_FrontEnd_InGame.h"
#include "Actor/Sniper2_Actor_HUDHandler.h"
#include "Actor/Sniper2_Actor_HeartRateHandler.h"
#include "Actor/Sniper2_Actor_InputHandler.h"
#include "Actor/Sniper2_Actor_MoveTestsHandler.h"
#include "Actor/Sniper2_Actor_TaggingSystem.h"
#include "Blueprint/Asura_Blueprint.h"
#include "Blueprint/Asura_Blueprint_System.h"
#include "Collections/Asura_Collection_Vector.h"
#include "Core/Asura_Maths.h"
#include "Core/Sniper2_Game.h"
#include "Core/Sniper2_Game_Core.h"
#include "Core/Sniper2_Settings.h"
#include "FrontEnd/Sniper2_FrontEnd_HashIDs.h"
#include "Network/Asura_DLC_System.h"
#include "GUIMenu/Asura_GUIMenu_Menu_Page.h"
#include "FrontEnd/InGame/HUD/Sniper2_HUD_Binoculars.h"
#include "FrontEnd/InGame/HUD/Sniper2_HUD_Scope.h"
#include "FrontEnd/InGame/Sniper2_FrontEnd_InGame_GameOver.h"
#include "FrontEnd/InGame/Sniper2_FrontEnd_InGame_MissionComplete.h"
#include "FrontEnd/InGame/Sniper2_FrontEnd_InGame_Pause.h"
#include "FrontEnd/Sniper2_FrontEnd_LoadingScreen.h"
#include "FrontEnd/Sniper2_FrontEnd_MapAndObjectives.h"
#include "FrontEnd/Sniper2_FrontEnd_Multiplayer.h"
#include "GUIMenu/Asura_GUIMenu_System.h"
#include "Interface/Asura_CommandConsole.h"
#include "LoadAndSave/PlayerProfile/Sniper2_PlayerProfileLoadAndSave.h"
#include "Sound/Asura_Dynamic_Music_System.h"
#include "SpecialFX/Asura_FullScreenSFX_System.h"

// data: 0x01A37054
unsigned int Sniper2_FrontEnd_InGame::s_auHashed_GUIMenuNames[11] = {
    0x000194F7u, 0xA558DA22u, 0xC4C126C5u, 0xFA612831u, 0x694B6D1Du, 0x9BC258A5u,
    0x9656E430u, 0xE844C9B8u, 0x205283BEu, 0xF1431C87u, 0x0C7CF6A8u
};

// data: 0x01A37080
unsigned int Sniper2_FrontEnd_InGame::s_auStoredWidgetHashes[75] = {
    0x8385368Eu, 0x69346E6Eu, 0x4AA3A4E9u, 0xDC689605u, 0x3CF7225Bu,
    0x8557540Cu, 0xBE9B616Fu, 0xD7F2EDE5u, 0x6D317617u, 0x08BBEF9Fu,
    0xABCC4C45u, 0x62833FAAu, 0xBD0BD9A0u, 0x078F18FAu, 0x23AC6A98u,
    0xA6AF0784u, 0x9751C010u, 0x325EF101u, 0x4EA00819u, 0x3417A5E4u,
    0xB3B48E68u, 0x2E2AC64Eu, 0x9DFAF490u, 0x568F8F8Du, 0x8E4BF215u,
    0x0F5FD30Au, 0xBE9B616Fu, 0xF3464A37u, 0x74EEFEC9u, 0xB6740183u,
    0xA33A543Bu, 0xDC9A8C2Bu, 0xDC9A8C2Cu, 0xDC9A8C2Du, 0xDC9A8C2Eu,
    0xDC9A8C2Fu, 0xDC9A8C30u, 0xDC9A8C31u, 0xDC9A8C32u, 0xDC9A8C33u,
    0xDC9A8C34u, 0xDC9A8C35u, 0xB02E8B6Fu, 0xE3B3F9F8u, 0x189F5FD7u,
    0xB642B88Bu, 0x12247046u, 0xB196320Bu, 0xC656DBE9u, 0x5F604893u,
    0xC8B51655u, 0x9D8C440Cu, 0x6D9874B8u, 0xEA067452u, 0x0AB635A6u,
    0x9C7BFC76u, 0x28762822u, 0xEF9FE989u, 0x6829977Fu, 0x68299780u,
    0x68299781u, 0x68299782u, 0x68299783u, 0x68299784u, 0xAEDB689Cu,
    0x81C53FF4u, 0xFD7B4549u, 0x3B7A6910u, 0x2E5BDD4Cu, 0xB4EC10E1u,
    0x1D392B97u, 0xBFF909EDu, 0x8A0772A5u, 0x043FFC5Eu, 0x4FDA175Eu
};

// data: 0x01E66658
Asura_GUIMenu_Root *Sniper2_FrontEnd_InGame::s_apxStoredWidgets[75];

// data: 0x01E66788
bool Sniper2_FrontEnd_InGame::s_abWidgetLookedUp[75];

// data: 0x01E667D3
bool Sniper2_FrontEnd_InGame::s_bIsLastMission;

// data: 0x01E667E0
Asura_Collection_Vector<Sniper2_FrontEnd_InGame::MenuPageRequest> Sniper2_FrontEnd_InGame::s_xPageRequests(11);

// match: 0x01658890
void Sniper2_FrontEnd_InGame::AddCommands()
{
    Sniper2_FrontEnd_MapAndObjectives::AddConsoleCmds();
    Sniper2_FrontEnd_LoadingScreen::AddConsoleCmds();
    Sniper2_Actor_HUDHandler::AddConsoleCmds();
    Sniper2_HUD_Scope::AddCommands();
    Sniper2_HUD_Binoculars::AddCommands();

    Asura_CommandConsole::AddCmd(L"Frontend.IsCurrentMissionTutorial", Sniper2_FrontEnd_InGame::Cmd_IsTutorial);
}

// match: 0x01658910
void Sniper2_FrontEnd_InGame::AddVariables()
{
    Asura_CommandConsole::AddVar(L"Frontend.InGame.IsLastMission", &Sniper2_FrontEnd_InGame::s_bIsLastMission);
    Sniper2_Actor_HeartRateHandler::AddConsoleVars();
    Sniper2_Actor_HUDHandler::AddConsoleVars();
    Sniper2_Actor_InputHandler::AddConsoleVars();
    Sniper2_Actor_MoveTestsHandler::AddConsoleVars();
    Sniper2_Actor_Tagging_System::AddCmdsAndVars();
    Sniper2_FrontEnd_MapAndObjectives::AddConsoleVars();
    Sniper2_FrontEnd_LoadingScreen::AddConsoleVars();
    Sniper2_HUD_Scope::AddVariables();
    Sniper2_HUD_Binoculars::AddVariables();
}

// match: 0x016589A0
void Sniper2_FrontEnd_InGame::ProcessMenuPageRequests()
{
    bool bCloseScopePage;
    bool bCloseBinocularsPage;
    unsigned int u;
    bCloseScopePage = Asura_GUIMenu_System::IsMenuPageOpenByID(Sniper2_FrontEnd_InGame::s_auHashed_GUIMenuNames[2]);
    bCloseBinocularsPage = Asura_GUIMenu_System::IsMenuPageOpenByID(Sniper2_FrontEnd_InGame::s_auHashed_GUIMenuNames[6]);
    u = 0u;
    for (; u < Sniper2_FrontEnd_InGame::s_xPageRequests.GetSize(); u = u + 1) {
        Sniper2_FrontEnd_InGame::MenuPageRequest &xRequest = Sniper2_FrontEnd_InGame::s_xPageRequests[u];
        bool bProcessRequest = true;
        if (Sniper2_Game::GetState() != SNIPER2_GAMESTATE_PLAYING || !Asura_FullScreenSFX_System::IsFadeComplete()) {
            bProcessRequest = xRequest.m_uPageID == GUIMENU_ID_SNIPERSCOPE || xRequest.m_uPageID == GUIMENU_ID_BINOCULARS || xRequest.m_uPageID == GUIMENU_ID_HUD;
        }
        if (bProcessRequest) {
            Asura_GUIMenu_System::OpenMenuPage(Sniper2_FrontEnd_InGame::s_auHashed_GUIMenuNames[xRequest.m_uPageID], xRequest.m_bShouldHaveFocus, true);
        }
        if (xRequest.m_uPageID == GUIMENU_ID_SNIPERSCOPE) {
            bCloseScopePage = false;
        }
        else if (xRequest.m_uPageID == GUIMENU_ID_BINOCULARS) {
            bCloseBinocularsPage = false;
        }
    }
    if (!Sniper2_FrontEnd_InGame::IsPauseMenuOpen(true)) {
        if (bCloseScopePage) {

            Sniper2_FrontEnd_InGame::ReleaseScopeScreen(true, true);
        }
        if (bCloseBinocularsPage) {

            Sniper2_FrontEnd_InGame::ReleaseBinocularsScreen(true, true);
        }
    }
    Sniper2_FrontEnd_InGame::s_xPageRequests.Clear();
}

// match: 0x01658BA0
void Sniper2_FrontEnd_InGame::RequestGameOverMenu(bool bIsSuccess, unsigned int uTextHashID, unsigned int uEndGameState)
{
    const Asura_Blueprint *pxHUDBP;
    unsigned int uGameOverObjectiveFailedSound;
    if (bIsSuccess) {
        if (Sniper2_FrontEnd_InGame::s_bIsLastMission) {
            Sniper2_Settings::GetPlayerProfile().SetHasCompletedGame(true);
            Sniper2_PlayerProfileLoadAndSave::RequestControlConfigSave(false);
        }
        Sniper2_FrontEnd_InGame_MissionComplete::SetMissionCompleteSubtitleTextHashID(uTextHashID);
        Asura_GUIMenu_System::OpenMenuPage(0x95F5FC00, true, true);
        return;
    }
    Sniper2_FrontEnd_InGame_GameOver::SetGameOverSubtitleTextHashID(uTextHashID);
    Asura_GUIMenu_System::OpenMenuPage(0x25AF8B28, true, true);
    if (uEndGameState != 5u) {

        pxHUDBP = Asura_Blueprint_System::GetBlueprintByHashID(0x000194F7, 0x94FD5E8Fu);
        if (pxHUDBP != NULL) {

            uGameOverObjectiveFailedSound = pxHUDBP->GetParameterAsHash(0x692715B7, 0u);
            Asura_Dynamic_Music_System::ActivateTrigger(uGameOverObjectiveFailedSound, NULL);


        }
    }
}
// match: 0x01658D80
// stop: incomplete: needs the original RequestPauseMenu condition shape (target branches to the paused check at +0x5A)
void Sniper2_FrontEnd_InGame::RequestPauseMenu()
{
    Sniper2_FrontEnd_InGame::MenuPageRequest xPauseMenuRequest;
    if (Sniper2_Settings::IsSinglePlayer()) return;
    if (Sniper2_Settings::IsCoop()) return;
    if (!Sniper2_Settings::IsMultiPlayer()) return;
    if (Sniper2_Settings::IsCoop()) return;
    if (Sniper2_Settings::GetIsGameEnding()) return;
    if (!Sniper2_Game_Core::AnyPlayerPaused()) {
        Sniper2_FrontEnd_InGame_Pause::SendPauseRequestMessage();
        return;
    }
    if (Sniper2_FrontEnd_InGame::IsPauseMenuOpen(true)) return;
    if (Asura_GUIMenu_System::AnyMenuPageHasFocus()) return;
    if (Sniper2_FrontEnd_Multiplayer::IsScoreboardOpen()) return;
    xPauseMenuRequest.m_uPageID = GUIMENU_ID_PAUSE;
    xPauseMenuRequest.m_bShouldHaveFocus = true;
    Sniper2_FrontEnd_InGame::s_xPageRequests.PushBack(xPauseMenuRequest);
}
// match: 0x01658EC0
// stop: incomplete: needs the original request-condition shape (byte layout differs by 8 bytes)
void Sniper2_FrontEnd_InGame::RequestMapAndObjectivesScreen(bool bShouldHaveFocus)
{
    Sniper2_FrontEnd_InGame::MenuPageRequest xMapRequest;
    if (Sniper2_Settings::GetIsGameEnding()) return;
    if (Sniper2_FrontEnd_InGame::IsMapAndObjectivesScreenOpen(true)) return;
    if (Asura_GUIMenu_System::AnyMenuPageHasFocus()) return;
    if (Sniper2_FrontEnd_Multiplayer::IsScoreboardOpen()) return;
    xMapRequest.m_uPageID = GUIMENU_ID_MAP;
    xMapRequest.m_bShouldHaveFocus = bShouldHaveFocus;
    Sniper2_FrontEnd_InGame::s_xPageRequests.PushBack(xMapRequest);
}
// match: 0x01658FB0
// stop: incomplete: needs the original request-condition shape (byte layout differs by 8 bytes)
void Sniper2_FrontEnd_InGame::RequestHUDScreen(bool bShouldHaveFocus)
{
    Sniper2_FrontEnd_InGame::MenuPageRequest xHUDRequest;
    if (Sniper2_Settings::GetIsGameEnding()) return;
    if (Sniper2_FrontEnd_InGame::IsHUDOpen(true)) return;
    if (Sniper2_FrontEnd_InGame::IsPauseMenuOpen(true)) return;
    if (Sniper2_FrontEnd_InGame::IsMapAndObjectivesScreenOpen(true)) return;
    if (Sniper2_FrontEnd_Multiplayer::IsScoreboardOpen()) return;
    xHUDRequest.m_uPageID = GUIMENU_ID_HUD;
    xHUDRequest.m_bShouldHaveFocus = bShouldHaveFocus;
    Sniper2_FrontEnd_InGame::s_xPageRequests.PushBack(xHUDRequest);
}
// match: 0x016590B0
// stop: incomplete: needs the original request-condition shape (byte layout differs by 8 bytes)
void Sniper2_FrontEnd_InGame::RequestScopeScreen(bool bShouldHaveFocus)
{
    Sniper2_FrontEnd_InGame::MenuPageRequest xScopeRequest;
    if (Sniper2_Settings::GetIsGameEnding()) return;
    if (Sniper2_FrontEnd_InGame::IsMapAndObjectivesScreenOpen(false)) return;
    if (Sniper2_FrontEnd_Multiplayer::IsScoreboardOpen()) return;
    xScopeRequest.m_uPageID = GUIMENU_ID_SNIPERSCOPE;
    xScopeRequest.m_bShouldHaveFocus = bShouldHaveFocus;
    Sniper2_FrontEnd_InGame::s_xPageRequests.PushBack(xScopeRequest);
}
// match: 0x01659190
// stop: incomplete: needs the original request-condition shape (byte layout differs by 8 bytes)
void Sniper2_FrontEnd_InGame::RequestBinocularsScreen(bool bShouldHaveFocus)
{
    Sniper2_FrontEnd_InGame::MenuPageRequest xBinocularsRequest;
    if (Sniper2_Settings::GetIsGameEnding()) return;
    if (Sniper2_FrontEnd_InGame::IsMapAndObjectivesScreenOpen(false)) return;
    if (Sniper2_FrontEnd_Multiplayer::IsScoreboardOpen()) return;
    xBinocularsRequest.m_uPageID = GUIMENU_ID_BINOCULARS;
    xBinocularsRequest.m_bShouldHaveFocus = bShouldHaveFocus;
    Sniper2_FrontEnd_InGame::s_xPageRequests.PushBack(xBinocularsRequest);
}
// match: 0x01659270
// stop: relocation CRC $LN label base -2 (object-wide label numbering; two header inline bodies of Sniper2_Game.h are missing from this unit)
void Sniper2_FrontEnd_InGame::RequestInGameScreen(GUIMENU_ID uScreenToOpen, bool bShouldHaveFocus)
{
    switch (uScreenToOpen) {
    case GUIMENU_ID_HUD:
        Sniper2_FrontEnd_InGame::RequestHUDScreen(bShouldHaveFocus);
        break;
    case GUIMENU_ID_SNIPERSCOPE:
        Sniper2_FrontEnd_InGame::RequestScopeScreen(bShouldHaveFocus);
        break;
    case GUIMENU_ID_PAUSE:
        Sniper2_FrontEnd_InGame::RequestPauseMenu();
        break;
    case GUIMENU_ID_MAP:
        Sniper2_FrontEnd_InGame::RequestMapAndObjectivesScreen(bShouldHaveFocus);
        break;
    case GUIMENU_ID_BINOCULARS:
        Sniper2_FrontEnd_InGame::RequestBinocularsScreen(bShouldHaveFocus);
        break;
    }
}

// match: 0x01659350
void Sniper2_FrontEnd_InGame::ReleasePauseMenu(bool bCloseImediate)
{
    if (Sniper2_FrontEnd_InGame::IsPauseMenuOpen(false)) {
        Asura_GUIMenu_System::CloseMenuPage(Sniper2_FrontEnd_InGame::s_auHashed_GUIMenuNames[3], bCloseImediate);
    }
}

// match: 0x016593C0
void Sniper2_FrontEnd_InGame::ReleaseMapAndObjectivesScreen(bool bCloseImmediate)
{
    if (Sniper2_FrontEnd_InGame::IsMapAndObjectivesScreenOpen(false)) {
        Asura_GUIMenu_System::CloseMenuPage(Sniper2_FrontEnd_InGame::s_auHashed_GUIMenuNames[4], bCloseImmediate);
    }
}

// match: 0x01659430
void Sniper2_FrontEnd_InGame::ReleaseHUDScreen(bool bCloseImmediate, bool bForceCompleteDestructionOfPage)
{
    Asura_GUIMenu_Menu_Page *pxPage;
    if (Sniper2_FrontEnd_InGame::IsHUDOpen(false)) {
        Asura_GUIMenu_System::CloseMenuPage(Sniper2_FrontEnd_InGame::s_auHashed_GUIMenuNames[0], bCloseImmediate);
        if (bForceCompleteDestructionOfPage) {
            pxPage = Asura_GUIMenu_System::GetMenuPageByID(Sniper2_FrontEnd_InGame::s_auHashed_GUIMenuNames[0]);
            if (pxPage != NULL) {
                Asura_GUIMenu_System::SetMenuPageActiveByID(Sniper2_FrontEnd_InGame::s_auHashed_GUIMenuNames[0], false);
                Asura_GUIMenu_System::RemoveMenuPageFromRenderUpdateList(pxPage, false);
                Asura_GUIMenu_System::CleanUpRenderUpdateList();
            }
        }
    }
}

// match: 0x016594F0
void Sniper2_FrontEnd_InGame::ReleaseScopeScreen(bool bCloseImmediate, bool bOpenHUDPage)
{
    if (Sniper2_FrontEnd_InGame::IsScopeMenuOpen(false)) {
        Asura_GUIMenu_System::CloseMenuPage(Sniper2_FrontEnd_InGame::s_auHashed_GUIMenuNames[2], bCloseImmediate);
        if (bOpenHUDPage) {
            if (Sniper2_Actor_HUDHandler::CanEnableHUD()) {
                Asura_GUIMenu_System::OpenMenuPage(Sniper2_FrontEnd_InGame::s_auHashed_GUIMenuNames[0], false, true);
                Sniper2_Actor_HUDHandler::SetHUDEnabled(true, GUIMENU_ID_MAX);

            }
        }
    }
}

// match: 0x016595A0
void Sniper2_FrontEnd_InGame::ReleaseBinocularsScreen(bool bCloseImmediate, bool bOpenHUDPage)
{
    if (Sniper2_FrontEnd_InGame::IsBinocularsMenuOpen(false)) {
        Asura_GUIMenu_System::CloseMenuPage(Sniper2_FrontEnd_InGame::s_auHashed_GUIMenuNames[6], bCloseImmediate);
        if (bOpenHUDPage) {
            if (Sniper2_Actor_HUDHandler::CanEnableHUD()) {
                Asura_GUIMenu_System::OpenMenuPage(Sniper2_FrontEnd_InGame::s_auHashed_GUIMenuNames[0], false, true);
                Sniper2_Actor_HUDHandler::SetHUDEnabled(true, GUIMENU_ID_MAX);

            }
        }
    }
}

// match: 0x01659650
void Sniper2_FrontEnd_InGame::ReleaseLoadoutScreen(bool bCloseImmediate)
{
    if (Sniper2_FrontEnd_InGame::IsLoadoutMenuOpen(false)) {
        Asura_GUIMenu_System::CloseMenuPage(Sniper2_FrontEnd_InGame::s_auHashed_GUIMenuNames[5], bCloseImmediate);
    }
}

// match: 0x016596C0
void Sniper2_FrontEnd_InGame::ReleaseBriefingScreen(bool bCloseImmediate)
{
    if (Sniper2_FrontEnd_InGame::IsBriefingMenuOpen(false)) {
        Asura_GUIMenu_System::CloseMenuPage(Sniper2_FrontEnd_InGame::s_auHashed_GUIMenuNames[10], bCloseImmediate);
    }
}

// match: 0x01659730
void Sniper2_FrontEnd_InGame::ReleaseMapLoadingScreen(bool bCloseImmediate)
{
    if (Sniper2_FrontEnd_InGame::IsMapLoadingMenuOpen(false)) {
        Asura_GUIMenu_System::CloseMenuPage(Sniper2_FrontEnd_InGame::s_auHashed_GUIMenuNames[9], bCloseImmediate);
    }
}

// match: 0x016597A0
void Sniper2_FrontEnd_InGame::ReleaseAllLoadingScreens(bool bCloseImmediate)
{
    Sniper2_FrontEnd_InGame::ReleaseLoadoutScreen(bCloseImmediate);
    Sniper2_FrontEnd_InGame::ReleaseBriefingScreen(bCloseImmediate);
    Sniper2_FrontEnd_InGame::ReleaseMapLoadingScreen(bCloseImmediate);
}

// match: 0x01659810
unsigned int Sniper2_FrontEnd_InGame::GetPauseMenuID()
{
    return Sniper2_FrontEnd_InGame::s_auHashed_GUIMenuNames[3];
}
// match: 0x01659850
// stop: incomplete: needs the original closing-path negation shape (27 bytes short)
bool Sniper2_FrontEnd_InGame::IsMenuPageOpen(GUIMENU_ID eMenuID, const bool bIgnoreClosing)
{
    bool bIsOpen;
    bIsOpen = false;
    if (bIgnoreClosing) {
        if (Asura_GUIMenu_System::IsMenuPageOpenByID(Sniper2_FrontEnd_InGame::s_auHashed_GUIMenuNames[eMenuID])) {
            bIsOpen = Asura_GUIMenu_System::IsMenuPageClosingByID(Sniper2_FrontEnd_InGame::s_auHashed_GUIMenuNames[eMenuID]) ? false : true;
        }
    }
    else {
        bIsOpen = Asura_GUIMenu_System::IsMenuPageOpenByID(Sniper2_FrontEnd_InGame::s_auHashed_GUIMenuNames[eMenuID]);
    }
    return bIsOpen;
}

// match: 0x01659930
bool Sniper2_FrontEnd_InGame::IsHUDOpen(bool bIgnoreClosing)
{
    return Sniper2_FrontEnd_InGame::IsMenuPageOpen(GUIMENU_ID_HUD, bIgnoreClosing);
}

// match: 0x01659990
bool Sniper2_FrontEnd_InGame::IsPauseMenuOpen(bool bIgnoreClosing)
{
    return Sniper2_FrontEnd_InGame::IsMenuPageOpen(GUIMENU_ID_PAUSE, bIgnoreClosing);
}

// match: 0x016599F0
bool Sniper2_FrontEnd_InGame::IsMapAndObjectivesScreenOpen(bool bIgnoreClosing)
{
    return Sniper2_FrontEnd_InGame::IsMenuPageOpen(GUIMENU_ID_MAP, bIgnoreClosing);
}

// match: 0x01659A50
bool Sniper2_FrontEnd_InGame::IsScopeMenuOpen(bool bIgnoreClosing)
{
    return Sniper2_FrontEnd_InGame::IsMenuPageOpen(GUIMENU_ID_SNIPERSCOPE, bIgnoreClosing);
}

// match: 0x01659AB0
bool Sniper2_FrontEnd_InGame::IsBinocularsMenuOpen(bool bIgnoreClosing)
{
    return Sniper2_FrontEnd_InGame::IsMenuPageOpen(GUIMENU_ID_BINOCULARS, bIgnoreClosing);
}

// match: 0x01659B10
bool Sniper2_FrontEnd_InGame::IsLoadoutMenuOpen(bool bIgnoreClosing)
{
    return Sniper2_FrontEnd_InGame::IsMenuPageOpen(GUIMENU_ID_PLAYERLOUDOUT, bIgnoreClosing);
}

// match: 0x01659B70
bool Sniper2_FrontEnd_InGame::IsBriefingMenuOpen(bool bIgnoreClosing)
{
    return Sniper2_FrontEnd_InGame::IsMenuPageOpen(GUIMENU_ID_BRIEFING_SCREEN, bIgnoreClosing);
}

// match: 0x01659BD0
bool Sniper2_FrontEnd_InGame::IsMapLoadingMenuOpen(bool bIgnoreClosing)
{
    return Sniper2_FrontEnd_InGame::IsMenuPageOpen(GUIMENU_ID_MAP_LOADING, bIgnoreClosing);
}

// match: 0x01659C30
bool Sniper2_FrontEnd_InGame::Cmd_GameWindSpeed(unsigned int uIndex, bool bInterrogate, bool bHelp)
{
    return true;
}

// match: 0x01659C60
bool Sniper2_FrontEnd_InGame::Cmd_LocalPlayerAmmoCount(unsigned int uIndex, bool bInterrogate, bool bHelp)
{
    return true;
}

// match: 0x01659C90
bool Sniper2_FrontEnd_InGame::Cmd_LocalPlayerGrenadeCount(unsigned int uIndex, bool bInterrogate, bool bHelp)
{
    return true;
}

// match: 0x01659CC0
bool Sniper2_FrontEnd_InGame::Cmd_LocalPlayerWeaponType(unsigned int uIndex, bool bInterrogate, bool bHelp)
{
    return true;
}

// match: 0x01659CF0
bool Sniper2_FrontEnd_InGame::Cmd_LocalPlayerHeartRate(unsigned int uIndex, bool bInterrogate, bool bHelp)
{
    return true;
}

// match: 0x01659D20
bool Sniper2_FrontEnd_InGame::Cmd_IsTutorial(bool bHelp)
{
    if (!bHelp) {
        const bool bIsTutorial = Sniper2_Game::IsPlayingTutorial();
        Asura_CommandConsole::PrintRaw(bIsTutorial ? L"1" : L"0");
    }
    return true;
}

// match: 0x01659DF0
unsigned int Sniper2_FrontEnd_InGame::GetMenuPageHash(GUIMENU_ID eMenuPage)
{
    unsigned int uMenuPageHash;
    uMenuPageHash = 0u;
    if (eMenuPage < GUIMENU_ID_MAX) {
        uMenuPageHash = Sniper2_FrontEnd_InGame::s_auHashed_GUIMenuNames[eMenuPage];
    }
    return uMenuPageHash;
}

// match: 0x01659E50
Asura_GUIMenu_Root *Sniper2_FrontEnd_InGame::GetGUIMenuElement(STORED_WIDGETS eWidget, unsigned int uMenuPageHashIndex, bool bCheckMenuPageIsActive, bool bForceLookUp)
{
    unsigned int uPageHash;
    Asura_GUIMenu_Menu_Page *pxPage;
    Asura_GUIMenu_Root *pxItem;
    if (!Sniper2_FrontEnd_InGame::s_abWidgetLookedUp[eWidget] || bForceLookUp) {
        uPageHash = Sniper2_FrontEnd_InGame::s_auHashed_GUIMenuNames[uMenuPageHashIndex];
        if (!bCheckMenuPageIsActive || Asura_GUIMenu_System::IsMenuPageOpenByID(uPageHash)) {
            pxPage = Asura_GUIMenu_System::GetMenuPageByID(uPageHash);
            if (pxPage != NULL) {
                pxItem = pxPage->FindContainerItemByLocalNameHash(Sniper2_FrontEnd_InGame::s_auStoredWidgetHashes[eWidget], true);
                Sniper2_FrontEnd_InGame::s_apxStoredWidgets[eWidget] = pxItem;
                Sniper2_FrontEnd_InGame::s_abWidgetLookedUp[eWidget] = true;
            }
        }
    }
    return Sniper2_FrontEnd_InGame::s_apxStoredWidgets[eWidget];
}

// match: 0x01659F40
void Sniper2_FrontEnd_InGame::ClearStoredHUDWidgets()
{
    int i;
    i = 0;
    for (; i < 75; i = i + 1) {
        Sniper2_FrontEnd_InGame::s_abWidgetLookedUp[i] = false;
        Sniper2_FrontEnd_InGame::s_apxStoredWidgets[i] = NULL;
    }
}
