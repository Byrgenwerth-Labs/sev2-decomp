#include "FrontEnd/Sniper2_FrontEnd.h"
#include "Animation/Asura_Hierarchy.h"
#include "Blueprint/Asura_Blueprint.h"
#include "Blueprint/Asura_Blueprint_System.h"
#include "Blueprint/Sniper2_Blueprint_HashIDs.h"
#include "Camera/Asura_Camera.h"
#include "FileAccess/Asura_AsyncLoader.h"
#include "Core/Asura_FunctionSequencer.h"
#include "Core/Asura_MainLoop.h"
#include "Core/Asura_StringBuffer.h"
#include "Core/Asura_Timers.h"
#include "Core/Resources/Asura_Resource_System.h"
#include "Core/Sniper2_Core.h"
#include "Core/Sniper2_Game.h"
#include "Core/Sniper2_Settings.h"
#include "Entity/Asura_Entity_System.h"
#include "Entity/Container/Asura_ContainerState.h"
#include "FrontEnd/Sniper2_FrontEnd_3DMenuHandler.h"
#include "FrontEnd/Sniper2_FrontEnd_HashIDs.h"
#include "FrontEnd/Sniper2_FrontEnd_Lobby.h"
#include "FrontEnd/Sniper2_FrontEnd_MainMenu.h"
#include "GUIMenu/Asura_GUIMenu_Menu_Page.h"
#include "GUIMenu/Asura_GUIMenu_MessageBoxes.h"
#include "GUIMenu/Asura_GUIMenu_System.h"
#include "Interface/Asura_CommandConsole.h"
#include "Core/Asura_HashedLocalisedText.h"
#include "LoadAndSave/PlayerProfile/Sniper2_PlayerProfileLoadAndSave.h"
#include "Core/Sniper2_MapRotation.h"
#include "Multiplayer/Sniper2_Multiplayer_GameMessageSystem.h"
#include "Network/Asura_NetLinkManager.h"
#include "Network/Asura_Network.h"
#include "Network/Online/Asura_Lobby.h"
#include "Rendering/Asura_Render.h"
#include "Rendering/Asura_RenderStates.h"
#include "Animation/Asura_Hierarchy_Tween.h"
// data: 0x01E66510
char Sniper2_FrontEnd::s_acLevelName[96];
// data: 0x01E66570
Sniper2_FrontEnd::SNIPER2_FRONTEND_STATE Sniper2_FrontEnd::s_eState = SNIPER2_FRONTEND_VOID;
// data: 0x01E66574
Sniper2_FrontEnd::SNIPER2_FRONTEND_STATE Sniper2_FrontEnd::s_ePendingState = SNIPER2_FRONTEND_VOID;
// data: 0x01A36DA8
bool Sniper2_FrontEnd::s_bRequestedIIS = true;
// data: 0x01E66578
bool Sniper2_FrontEnd::s_bWaitingForPlayers = false;
// data: 0x01E6657C
float Sniper2_FrontEnd::s_fTimeWaitingForPlayers = 0.0f;
// data: 0x01E66580
int Sniper2_FrontEnd::s_iBackToMenu = 0;
// data: 0x01E66579
bool Sniper2_FrontEnd::s_bPassedThroughMainMenu = false;
// data: 0x01E6657A
bool Sniper2_FrontEnd::s_bCheatUnlockLevels = false;
// data: 0x01E6657B
bool Sniper2_FrontEnd::s_bSniperDemo = false;

// data: 0x01E66598
static Asura_StringBuffer<64> s_x3DFrontEndLevelPath("Envs\\3D_FrontEnd\\3D_FrontEnd");
// data: 0x019F0F04
static const float g_fConnectionTimeoutDuration = 25.0f;

static const char *szSNIPER2_LOADING_SCREEN_FILENAME = "GUIMenu\\loading.gui";

























// match: 0x01655210
void Sniper2_FrontEnd::Initialise()
{
    RequestState(SNIPER2_FRONTEND_VOID);
    Asura_Timers::SetGameTimeScale(1.0f);
    CustomiseMainLoop(true);
    Sniper2_Multiplayer_GameMessageSystem::Initialise();

    if (Sniper2_Core::GetIsToFrontEndFromInGame()) {
        if (Asura_NetLinkManager::IsConnected(ASURA_NETLINK_FULL) && !Asura_GUIMenu_MessageBox_System::IsAnyMsgBoxOpen()) {
            if (Asura_Lobby_System::GetState() == ASURA_LOBBY_STATE_PRE_GAME) {
                Sniper2_FrontEnd_3DMenuHandler::Cmd_ActivateCutscene(szSNIPER2_PREGAME_CUTSCENE, false, false);
            } else {
                Sniper2_FrontEnd_3DMenuHandler::Cmd_ActivateCutscene(szSNIPER2_PREGAME_MULTIPLAYER_CUTSCENE, false, false);
            }
        }
    }
}
















// match: 0x01655370
void Sniper2_FrontEnd::AddVariables()
{
    Asura_CommandConsole::AddVar(L"Frontend.BackToMenu", &s_iBackToMenu, 0, 0x7FFFFFFF);
    Asura_CommandConsole::AddVar(L"Frontend.Cheat.UnlockLevels", &s_bCheatUnlockLevels);
    Asura_CommandConsole::AddVar(L"Frontend.Sniper2.IsDemo", &s_bSniperDemo);
}
// match: 0x01655400
void Sniper2_FrontEnd::AddCommands()
{
    Asura_CommandConsole::AddCmd(L"FrontEnd.SetBackToMenu", Cmd_SetBackToMenu);
    Asura_CommandConsole::AddCmd(L"FrontEnd.GetMenuHeader", Cmd_GetMenuHeader);
}
// match: 0x01655470
void Sniper2_FrontEnd::Shutdown()
{
    Sniper2_Multiplayer_GameMessageSystem::Shutdown();
    if (!Asura_Network::IsExternalNetworkActive()) {
        Sniper2_Core::ShutdownNetwork();
    }
    Sniper2_Core::Reset();
    Sniper2_FrontEnd_3DMenuHandler::Reset();
    Asura_Resource_System::DestroyResourceBank(uASURA_RESOURCE_BANK_HASH_FRONTEND);
    CustomiseMainLoop(false);
}








// match: 0x01655500
void Sniper2_FrontEnd::CustomiseMainLoop(bool bAdd)
{
    Asura_FunctionSequencer &xUpdateSequence = Asura_MainLoop::GetUpdateSequence();
    bAdd ? xUpdateSequence.AddBefore(0x62A16D37, Sniper2_FrontEnd_3DMenuHandler::Update, 0x607292AA, "Sniper2_FrontEnd_3DMenuHandler::Update", "Update 3D Menu", 70u)
         : xUpdateSequence.Remove(0x62A16D37);
}

// match: 0x016555B0
void Sniper2_FrontEnd::Update()
{
    if (s_ePendingState != s_eState) {
        switch (s_eState) {
        case SNIPER2_FRONTEND_LOADING_FRONTEND: {
            Exit_LoadingFrontEnd();
            break; }
        case SNIPER2_FRONTEND_IIS: {
            Exit_IIS();
            break; }
        case SNIPER2_FRONTEND_IN_MENUS: {
            Exit_InMenus();
            break; }
        case SNIPER2_FRONTEND_ACTIVE_ONLINE_MENU: {
            Exit_ActiveOnlineMenu();
            break; }
        case SNIPER2_FRONTEND_VOID: {
            Exit_Void();
            break; }
        default: {













            ASURA_ASSERT(0, "Invalid frontend state");
            break; }
        }

        switch (s_ePendingState) {
        case SNIPER2_FRONTEND_LOADING_FRONTEND: {
            Enter_LoadingFrontEnd();
            break; }
        case SNIPER2_FRONTEND_IIS: {
            Enter_IIS();
            break; }
        case SNIPER2_FRONTEND_IN_MENUS: {
            Enter_InMenus();
            break; }
        case SNIPER2_FRONTEND_ACTIVE_ONLINE_MENU: {
            Enter_ActiveOnlineMenu();
            break; }
        case SNIPER2_FRONTEND_VOID: {
            Enter_Void();
            break; }
        default: {













            ASURA_ASSERT(0, "Invalid frontend state");
            break; }
        }

        s_eState = s_ePendingState;
    }

    switch (s_eState) {
    case SNIPER2_FRONTEND_LOADING_FRONTEND: {
        Update_LoadingFrontEnd();
        break; }
    case SNIPER2_FRONTEND_IIS: {
        Update_IIS();
        break; }
    case SNIPER2_FRONTEND_IN_MENUS: {
        Update_InMenus();
        break; }
    case SNIPER2_FRONTEND_ACTIVE_ONLINE_MENU: {
        Update_ActiveOnlineMenu();
        break; }
    case SNIPER2_FRONTEND_VOID: {
        Update_Void();
        break; }
    default: {












        ASURA_ASSERT(0, "Invalid frontend state");
        break; }
    }
}

// match: 0x016558B0
void Sniper2_FrontEnd::Enter_Void()
{
}
// match: 0x016558E0
void Sniper2_FrontEnd::Update_Void()
{
    RequestState(SNIPER2_FRONTEND_LOADING_FRONTEND);
}
// match: 0x01655930
void Sniper2_FrontEnd::Exit_Void()
{
}

// match: 0x01655960
const char *Sniper2_FrontEnd::Get3DEnvLevelPath()
{
    if (s_x3DFrontEndLevelPath.FindChar('.') < 0) {
        s_x3DFrontEndLevelPath += Sniper2_Core::GetLevelExt();
    }
    return s_x3DFrontEndLevelPath.GetString();
}




// match: 0x016559E0
void Sniper2_FrontEnd::StartAsyncLoad(bool bInitialiseAsyncLoader, bool bSetLoadingScreen)
{
    if (!Asura_Network::IsNetworkInitialised()) {
        Sniper2_Core::InitialiseNetwork();
    }
    if (bInitialiseAsyncLoader) {
        Asura_AsyncLoader::SetAutoFinish(false);
        Asura_AsyncLoader::Reset();
    }
    if (bSetLoadingScreen) {
        Asura_AsyncLoader::SetLoadingScreen(szSNIPER2_LOADING_SCREEN_FILENAME, 0x4EEE1B37, false);
    }
    Asura_AsyncLoader::AddFile(Get3DEnvLevelPath());

    static char szLevelTextureStreamingIdxPath[96];
    Asura_StringUtil::Copy(szLevelTextureStreamingIdxPath, Get3DEnvLevelPath(), 96u);
    Asura_StringUtil::StripExtension(szLevelTextureStreamingIdxPath);
    Asura_StringUtil::Concatenate(szLevelTextureStreamingIdxPath, ".ts", 96u);

    Asura_AsyncLoader::AddFile(szLevelTextureStreamingIdxPath);
    Asura_AsyncLoader::AddFile("GUIMenu\\Frontend.gui");
    Asura_AsyncLoader::AddFile("GUIMenu\\Options.gui");
    Asura_AsyncLoader::AddFile("GUIMenu\\global.gui");

    Asura_AsyncLoader::BeginLoad(uASURA_RESOURCE_BANK_HASH_FRONTEND, szASURA_RESOURCE_BANK_NAME_FRONTEND, uASURA_TEXTURE_RESETTABLE_GROUP_FRONTEND);
}






// match: 0x01655B30
void Sniper2_FrontEnd::RequestIIS()
{
    RequestState(SNIPER2_FRONTEND_IIS);
}
// match: 0x01655B80
void Sniper2_FrontEnd::Enter_LoadingFrontEnd()
{
    if (!s_bRequestedIIS || Sniper2_Core::GetIsToFrontEndFromInGame()) {
        StartAsyncLoad(true, true);
    }
}
















// match: 0x01655BF0
void Sniper2_FrontEnd::Update_LoadingFrontEnd()
{
    if (Asura_AsyncLoader::IsComplete()) {
        Asura_AsyncLoader::Finish();
        Asura_Entity_System::InitialiseServerEntitiesFromBlueprints();
        Asura_Entity_System::PostLoadInitialise();
        Asura_Network::SetReadyForMessages(true);
        Asura_Network::RegisterClientForCreateMessages(1000u);
        Asura_Entity_System::PostCreateInitialise();

        if (s_bRequestedIIS) {
            RequestState(SNIPER2_FRONTEND_IIS);
        } else {
            RequestState(SNIPER2_FRONTEND_IN_MENUS);
        }
    } else {
        Asura_AsyncLoader::Update();
        Asura_Render::BeginFrame();
        Asura_AsyncLoader::Render();
        Asura_Render::EndFrame();
    }
}
















// match: 0x01655CC0
void Sniper2_FrontEnd::Exit_LoadingFrontEnd()
{
}

// match: 0x01655CF0
void Sniper2_FrontEnd::Enter_IIS()
{
    s_bRequestedIIS = false;
    Asura_GUIMenu_MessageBox_System::CloseAllMessageBoxes();
    Asura_GUIMenu_System::CloseAllMenuPages(false);
    Asura_GUIMenu_System::OpenMenuPage(0x42F0E8A4, true, true);
    Sniper2_Game::ClearReasonForDisconnection();
}










// match: 0x01655D70
void Sniper2_FrontEnd::Update_IIS()
{
    if (Sniper2_PlayerProfileLoadAndSave::ProfileFlowFinished() && !s_bRequestedIIS) {
        RequestState(SNIPER2_FRONTEND_IN_MENUS);
    }
    Update_InMenus();
}


// match: 0x01655DE0
void Sniper2_FrontEnd::Exit_IIS()
{
    Asura_GUIMenu_System::CloseMenuPage(0x42F0E8A4, false);
}
// match: 0x01655E40
void Sniper2_FrontEnd::Enter_InMenus()
{
    unsigned int uMenuID;
    s_bPassedThroughMainMenu = true;
    if (Asura_Lobby_System::IsInitialised()) {
        if (Sniper2_FrontEnd_Lobby::IsInitialised()) {
            uMenuID = 0xE214AF19;
            Sniper2_FrontEnd_Lobby::SetupForReturnToLobby();
            if (Asura_Lobby_System::IsHost()) {
                Sniper2_MapRotation::RotateMap();
                Sniper2_FrontEnd_Lobby::ResetCountdownTimer();
                Sniper2_FrontEnd_Lobby::SetupTeamNames();
            }
        } else {
            uMenuID = 0xC0D6DF5A;
            Sniper2_FrontEnd_Lobby::Initialise();
        }
    } else {
        if (!Sniper2_Core::GetIsToFrontEndFromInGame()) {
            uMenuID = 0x45EB29D6;
        } else {
            uMenuID = 0x77C8197B;
        }
        Sniper2_Settings::SetExternalNetworkActive(false);
        Sniper2_Settings::SetIsSinglePlayer(true);

        if (!Sniper2_Core::GetIsToFrontEndFromInGame()) {
            Asura_GUIMenu_System::CloseAllMenuPages(false);
            Sniper2_FrontEnd_3DMenuHandler::Cmd_ActivateCutscene(szSNIPER2_MAIN_MENU_CUTSCENE_TRANSITION, false, false);
        }
    }

    Asura_GUIMenu_System::OpenMenuPage(uMenuID, true, true);
}































// match: 0x01655F70
void Sniper2_FrontEnd::Update_InMenus()
{
    Asura_MainLoop::Update();
    bool bPlayPregameCutscene = false;

    if (Sniper2_PlayerProfileLoadAndSave::IsProfileLoaded()) {
        if (Asura_NetLinkManager::IsConnected(ASURA_NETLINK_FULL)) {
            if (!Asura_GUIMenu_MessageBox_System::IsAnyMsgBoxOpen()) {
                RequestState(SNIPER2_FRONTEND_ACTIVE_ONLINE_MENU);
            }
        } else {
            if (Sniper2_FrontEnd_Lobby::IsRequested() && !Asura_NetLinkManager::IsConnected(ASURA_NETLINK_FULL)) {
                Asura_NetLinkManager::Connect(0);
            }
        }

        bool bInvited = Sniper2_FrontEnd_Lobby::IsRequested();

        if (Sniper2_FrontEnd_Lobby::IsInitialised()) {
            if (!Asura_GUIMenu_MessageBox_System::IsAnyMsgBoxOpen() && !Sniper2_FrontEnd_3DMenuHandler::GetIsTransitionCutscene()) {
                if (Sniper2_FrontEnd_MainMenu::IsInvitedToGame() && !Sniper2_FrontEnd_Lobby::IsLobbyEntryRequested()) {
                    unsigned int uCurrentMenuHashID = Asura_GUIMenu_System::GetFocusedMenuHashID();
                    if (uCurrentMenuHashID == Asura_GUIMenu_MessageBox_System::GetMessageBoxPageHashID()) {
                        uCurrentMenuHashID = Asura_GUIMenu_MessageBox_System::GetLastOpenedMenuHashID();
                    }

                    if (!Asura_GUIMenu_System::IsMenuPageOpenByID(0xE214AF19)) {
                        Asura_GUIMenu_System::CloseAllMenuPages(false);
                        Asura_GUIMenu_System::OpenMenuPage(0xE214AF19, true, true);
                    }

                    bPlayPregameCutscene = true;

                    Asura_GUIMenu_Menu_Page *pxLobbyPage = Asura_GUIMenu_System::GetMenuPageByID(0xE214AF19);
                    if (pxLobbyPage != NULL) {
                        pxLobbyPage->SetBackMenuHash(0xC0D6DF5A, 0u);
                    }

                    Sniper2_FrontEnd_Lobby::RequestLobbyEntry();
                }
            }

            if (s_bWaitingForPlayers) {
                s_fTimeWaitingForPlayers += Asura_Timers::GetFrameTime();

                if (Asura_Lobby_System::IsInitialised() && Asura_Lobby_System::GetErrorCode()) {








































                    ASURA_ASSERT(false, Asura_Network::GetStringFromNDR(static_cast<ASURA_NETWORK_DISCONNECT_REASON>(Asura_Lobby_System::GetErrorCode())));
                    Sniper2_Core::ShutdownNetwork();
                    Sniper2_FrontEnd_Lobby::ClearLobbyRequest();
                    s_fTimeWaitingForPlayers = 0.0f;
                    s_bWaitingForPlayers = false;
                    Sniper2_Core::InitialiseNetwork();
                } else if (Asura_Network::GetReasonForDisconnection()) {
                    Asura_Lobby_System::LeaveLobby(Asura_Network::GetReasonForDisconnection());
                    Sniper2_Core::ShutdownNetwork();
                    Sniper2_FrontEnd_Lobby::ClearLobbyRequest();
                    s_fTimeWaitingForPlayers = 0.0f;
                    s_bWaitingForPlayers = false;
                    Sniper2_Core::InitialiseNetwork();
                } else if (Asura_Lobby_System::IsInitialised() && !Asura_Lobby_System::IsReadyToLoadGame()) {
                    if (s_fTimeWaitingForPlayers > g_fConnectionTimeoutDuration) {








                        ASURA_ASSERT(false, "Timeout waiting for game to load");
                        Sniper2_Core::ShutdownNetwork();
                        Sniper2_FrontEnd_Lobby::ClearLobbyRequest();
                        s_fTimeWaitingForPlayers = 0.0f;
                        s_bWaitingForPlayers = false;
                        Sniper2_Core::InitialiseNetwork();
                    }
                } else {
                    Sniper2_Core::RequestState(SNIPER2_GAMESTATE_IN_GAME);
                    Sniper2_FrontEnd_Lobby::ClearLobbyRequest();
                    s_fTimeWaitingForPlayers = 0.0f;
                    s_bWaitingForPlayers = false;
                }
                Asura_Network::FlushBufferedMessages();
            } else if (Sniper2_FrontEnd_Lobby::Update()) {
                if (Sniper2_FrontEnd_Lobby::IsQuitRequested()) {
                    Sniper2_FrontEnd_Lobby::Shutdown(false);
                } else {
                    s_bWaitingForPlayers = true;
                    s_fTimeWaitingForPlayers = 0.0f;
                    Sniper2_Core::ShutdownNetwork();
                    Sniper2_Core::InitialiseNetwork();
                }
            }
        } else if (bInvited && !Asura_NetLinkManager::GetStatus() && !Asura_NetLinkManager::IsConnected(ASURA_NETLINK_FULL)) {
            Asura_NetLinkManager::Connect(0);
        }
    }

    bool bFakeRender = false;
    const Asura_GUIMenu_Menu_Page *pxPage = Asura_GUIMenu_System::GetMenuPageByID(0x42F0E8A4);
    if (pxPage != NULL) {
        const Asura_GUIMenu_System::RenderUpdatePageData *pxData = Asura_GUIMenu_System::FindMenuPageInRenderUpdateList(pxPage);
        if (pxData != NULL && !pxData->m_bHasBeenUpdatedAtLeastOnce) {
            bFakeRender = true;
        }
    }

    Render(bFakeRender);

    if (bPlayPregameCutscene) {
        Sniper2_FrontEnd_3DMenuHandler::Cmd_ActivateCutscene(szSNIPER2_PREGAME_CUTSCENE, false, false);
    }
}






























// match: 0x01656650
void Sniper2_FrontEnd::Exit_InMenus()
{
    if (Sniper2_FrontEnd_Lobby::IsInitialised()) {
        if (!Asura_Lobby_System::GetAllowReturnToLobbyAfterGame()) {
            Sniper2_FrontEnd_Lobby::Shutdown(false);
        }
    }
}









// match: 0x01656700
void Sniper2_FrontEnd::Enter_ActiveOnlineMenu()
{
    unsigned int uMenuID = 0xC0D6DF5A;
    Sniper2_Settings::SetExternalNetworkActive(true);
    Sniper2_Settings::SetIsSinglePlayer(false);
    if (Asura_Lobby_System::IsInitialised() && Asura_Lobby_System::GetLobby()) {
        uMenuID = 0xE214AF19;
    }
    if (!Sniper2_FrontEnd_Lobby::IsInitialised()) {
        Sniper2_FrontEnd_Lobby::Initialise();
    }

    if (!Asura_GUIMenu_System::IsMenuPageOpenByID(uMenuID)) {
        Asura_GUIMenu_System::CloseAllMenuPages(false);
        Asura_GUIMenu_System::OpenMenuPage(uMenuID, true, true);
    }

    if (uMenuID == 0xC0D6DF5A) {
        Sniper2_FrontEnd_3DMenuHandler::Cmd_ActivateCutscene(szSNIPER2_MULTIPLAYER_CUTSCENE, false, false);
    } else {
        Sniper2_FrontEnd_3DMenuHandler::Cmd_ActivateCutscene(szSNIPER2_PREGAME_CUTSCENE, false, false);
    }

    if (uMenuID != 0xC0D6DF5A) {
        Asura_GUIMenu_Menu_Page *pxPage = Asura_GUIMenu_System::GetMenuPageByID(uMenuID);
        if (pxPage != NULL && !pxPage->GetBackMenuHash(false)) {
            pxPage->SetBackMenuHash(0xC0D6DF5A, 0u);
        }
    }
}















// match: 0x01656860
void Sniper2_FrontEnd::Update_ActiveOnlineMenu()
{
    if (Sniper2_FrontEnd_Lobby::IsInitialised()) {
        if (Sniper2_FrontEnd_Lobby::Update()) {
            if (Sniper2_FrontEnd_Lobby::IsQuitRequested()) {
                RequestState(SNIPER2_FRONTEND_IN_MENUS);
            }
        }
    }

    if (!Asura_NetLinkManager::IsConnected(ASURA_NETLINK_FULL)) {
        Asura_GUIMenu_MessageBox_System::CloseAllMessageBoxes();
        Asura_GUIMenu_System::CloseAllMenuPages(false);
        RequestState(SNIPER2_FRONTEND_IN_MENUS);
    }

    Update_InMenus();
}







// match: 0x01656920
void Sniper2_FrontEnd::Exit_ActiveOnlineMenu()
{
    if (Sniper2_FrontEnd_Lobby::IsInitialised()) {
        Sniper2_FrontEnd_Lobby::Shutdown(false);
    }
}























// match: 0x01656980
void Sniper2_FrontEnd::UpdateProjectedCursor()
{
}








































































































// match: 0x016569B0
void Sniper2_FrontEnd::Render(bool bFakeRender)
{
    Asura_Render::BeginFrame();
    Asura_Camera::SetCameraIndex(0u);
    Asura_Render::CurrentStates.ResetAll();
    Asura_MainLoop::Render();
    if (bFakeRender) {
        Asura_Render::ClearScreen(0u);
    }
    Asura_Render::EndFrame();
}



// match: 0x01656A30
bool Sniper2_FrontEnd::Cmd_SetBackToMenu(int iMenu, bool bInterrogate, bool bHelp)
{
    if (bHelp || bInterrogate) {
        Asura_CommandConsole::Printf(L"Sets the menu to back to");
        return false;
    } else {
        s_iBackToMenu = iMenu;
        return true;
    }
}



// match: 0x01656AB0
bool Sniper2_FrontEnd::Cmd_GetMenuHeader(unsigned int uElementIndex, bool bInterrogate, bool bHelp)
{
    if (bHelp || bInterrogate) {
        Asura_CommandConsole::Printf(L"Menu header");
        return false;
    } else {
        const Asura_GUIMenu_Menu_Page *pxFocusedMenu = Asura_GUIMenu_System::GetFocusedMenu();
        if (pxFocusedMenu != NULL) {
            const Asura_Blueprint *pxBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(0x5CBB6B70, 0x25126147);
            if (pxBlueprint != NULL) {
                if (Asura_HashedLocalisedText::IsValidString(0x33155F, pxBlueprint->GetParameterAsHash(pxFocusedMenu->GetID(), 0u))) {
                    Asura_CommandConsole::Printf(L"%s", Asura_HashedLocalisedText::GetString(0x33155F, pxBlueprint->GetParameterAsHash(pxFocusedMenu->GetID(), 0u)));
                }
            }
        }
        return true;
    }
}
