#include "FrontEnd/InGame/Sniper2_FrontEnd_InGame_Pause.h"
#include "Actor/Sniper2_Actor_HUDHandler.h"
#include "Blueprint/Sniper2_Blueprint_HashIDs.h"
#include "Core/Asura_Callback.h"
#include "Core/Sniper2_Game_Core.h"
#include "Core/Sniper2_Settings.h"
#include "FrontEnd/Sniper2_FrontEnd_InGame.h"
#include "GUIMenu/Asura_GUIMenu_MessageBoxes.h"
#include "GUIMenu/Sniper2_GUIMenu_MessageBox_Generic.h"
#include "Interface/Asura_CommandConsole.h"
#include "LoadAndSave/PlayerProfile/Sniper2_PlayerProfileLoadAndSave.h"
#include "Network/Sniper2_Player.h"
#include "AnimTemplates/Axon_Gamescene_AnimTemplates.h"






















// data: 0x01E66CAC
bool Sniper2_FrontEnd_InGame_Pause::s_bRemotePause = false;

// match: 0x01672AC0
void Sniper2_FrontEnd_InGame_Pause::AddCommands()
{
    Asura_CommandConsole::AddCmd(L"Frontend.InGame.Pause.OnInit", Cmd_OnInit);
    Asura_CommandConsole::AddCmd(L"Frontend.InGame.Pause.OnUpdate", Cmd_OnUpdate);
    Asura_CommandConsole::AddCmd(L"Frontend.InGame.Pause.OnDeInit", Cmd_OnDeInit);
    Asura_CommandConsole::AddCmd(L"Frontend.InGame.Pause.OnBack", Cmd_OnBack);
    Asura_CommandConsole::AddCmd(L"Frontend.InGame.Pause.OnBackRequest", Cmd_OnBackRequest);
}
// match: 0x01672B70
void Sniper2_FrontEnd_InGame_Pause::AddVariables()
{
    Asura_CommandConsole::AddVar(L"FrontEnd.InGame.Pause.OtherPlayerPaused", &s_bRemotePause);
}
// match: 0x01672BD0
void Sniper2_FrontEnd_InGame_Pause::SendPauseRequestMessage()
{

    Sniper2_Player *pxPlayer = Sniper2_Game_Core::GetPlayer();
    if (pxPlayer)
    {
        pxPlayer->SendPlayerPausedMessage(true);
    }
}
// match: 0x01672C30
bool Sniper2_FrontEnd_InGame_Pause::Cmd_OnInit(bool bHelp)
{
    if (bHelp) return true;

    Sniper2_Actor_HUDHandler::SetHUDEnabled(false, GUIMENU_ID_MAX);





    return true;
}
// match: 0x01672C90
bool Sniper2_FrontEnd_InGame_Pause::Cmd_OnUpdate(bool bHelp)
{
    if (bHelp) return true;


    if (!Sniper2_Game_Core::AnyPlayerPaused())
    {
        if (Sniper2_GUIMenu_MessageBox_Generic::IsMessageBoxOpen())
        {
            Asura_GUIMenu_MessageBox_System::CloseAllMessageBoxes();
        }
        else
        {
            Sniper2_FrontEnd_InGame::ReleasePauseMenu(false);
        }
    }

    return true;
}
// match: 0x01672D20
bool Sniper2_FrontEnd_InGame_Pause::Cmd_OnDeInit(bool bHelp)
{
    if (bHelp) return true;




    Sniper2_PlayerProfileLoadAndSave::Autosave();






    Sniper2_Actor_HUDHandler::SetHUDEnabled(true, GUIMENU_ID_HUD);

    return true;
}
// match: 0x01672D90
bool Sniper2_FrontEnd_InGame_Pause::Cmd_OnBack(bool bHelp) {
    if (bHelp) return true;

    return true;
}
// match: 0x01672DD0
bool Sniper2_FrontEnd_InGame_Pause::Cmd_OnBackRequest(bool bHelp)
{
    if (bHelp)
    {
        return true;
    }
    else
    {

        Sniper2_Player *pxPlayer = Sniper2_Game_Core::GetPlayer();
        if (pxPlayer)
        {
            pxPlayer->SendPlayerPausedMessage(false);
        }

        if (Sniper2_Settings::IsMultiPlayer())
        {
            Sniper2_GUIMenu_MessageBox_Generic::OpenMsgBox(0xA3560DB8, 0x0033155F, Asura_GUIMenu_MessageBox::PRIORITY_MEDIUM,
                NULL,
                new Asura_Callback_Void<void>(SendPauseRequestMessage),
                static_cast<Asura_GUIMenu_MessageBox::FLAGS>(Asura_GUIMenu_MessageBox::BUTTON_CANCEL | Asura_GUIMenu_MessageBox::STYLE_ACTIVITY), NULL);
        }
    }

    return true;
}
