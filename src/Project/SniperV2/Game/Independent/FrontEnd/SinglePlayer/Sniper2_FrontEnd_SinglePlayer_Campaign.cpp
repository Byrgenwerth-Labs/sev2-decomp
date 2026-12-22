#include "FrontEnd/SinglePlayer/Sniper2_FrontEnd_SinglePlayer_Campaign.h"
#include "FrontEnd/SinglePlayer/Sniper2_FrontEnd_SinglePlayer_Challenge.h"
#include "FrontEnd/SinglePlayer/Sniper2_FrontEnd_SinglePlayer_Mission_Select.h"
#include "FrontEnd/Sniper2_FrontEnd.h"
#include "FrontEnd/Sniper2_FrontEnd_3DMenuHandler.h"
#include "FrontEnd/Sniper2_FrontEnd_HashIDs.h"
#include "Core/Sniper2_Core.h"
#include "Core/Sniper2_Game.h"
#include "Core/Sniper2_Settings.h"
#include "DLC/DLC_Assets/Sniper2_Asset_MetaData_Level.h"
#include "GUIMenu/Asura_GUIMenu_System.h"
#include "GUIMenu/Sniper2_GUIMenu_MessageBox_Confirm.h"
#include "Interface/Asura_CommandConsole.h"
#include "LoadAndSave/PlayerProfile/Sniper2_PlayerProfileLoadAndSave.h"
#include "Network/Sniper2_Leaderboards.h"
#include "Blueprint/Sniper2_Blueprint_HashIDs.h"
#include "AnimTemplates/Axon_Gamescene_AnimTemplates.h"
// data: 0x01E66C0C
bool Sniper2_FrontEnd_SinglePlayer_Campaign::s_bCanContinue = false;





















// match: 0x0166E7C0
// Sniper2_FrontEnd_SinglePlayer_Campaign::AddCommands
void Sniper2_FrontEnd_SinglePlayer_Campaign::AddCommands()
{
    Asura_CommandConsole::AddCmd(L"Frontend.SinglePlayer.Campaign.OnInit", Cmd_OnInit);
    Asura_CommandConsole::AddCmd(L"Frontend.SinglePlayer.Campaign.OnUpdate", Cmd_OnUpdate);
    Asura_CommandConsole::AddCmd(L"Frontend.SinglePlayer.Campaign.OnDeInit", Cmd_OnDeInit);
    Asura_CommandConsole::AddCmd(L"FrontEnd.SinglePlayer.Campaign.OnContinuePressed", Cmd_OnContinuePressed);
    Asura_CommandConsole::AddCmd(L"FrontEnd.SinglePlayer.Campaign.OnNewGamePressed", Cmd_OnNewGamePressed);
    Asura_CommandConsole::AddCmd(L"FrontEnd.SinglePlayer.Campaign.OnMissionSelectPressed", Cmd_OnMissionSelectPressed);
    Asura_CommandConsole::AddCmd(L"Frontend.SinglePlayer.Campaign.AllowMissionSelect", Cmd_AllowMissionSelect);
    Asura_CommandConsole::AddCmd(L"Frontend.SinglePlayer.Campaign.PopulateBottlesFound", Cmd_PopulateBottlesFound);
    Asura_CommandConsole::AddCmd(L"Frontend.SinglePlayer.Campaign.PopulatePlayedTime", Cmd_PopulatePlayedTime);
}

// match: 0x0166E8D0
// Sniper2_FrontEnd_SinglePlayer_Campaign::AddVariables
void Sniper2_FrontEnd_SinglePlayer_Campaign::AddVariables()
{
    Asura_CommandConsole::AddVar(L"FrontEnd.SinglePlayer.Campaign.CanContinue", &s_bCanContinue);
}

// match: 0x0166E930
// Sniper2_FrontEnd_SinglePlayer_Campaign::Cmd_OnInit
bool Sniper2_FrontEnd_SinglePlayer_Campaign::Cmd_OnInit(bool bHelp)
{
    if (!bHelp) {
        unsigned int uMissionHash = Sniper2_Settings::GetPlayerProfile().GetGeneralGameSettings().GetSPCampaignCurrentMission();
        int iMissionIndex = Sniper2_Asset_MetaData_Level::FindCampaignMissionIndex(uMissionHash, false);
        s_bCanContinue = Sniper2_PlayerProfileLoadAndSave::Platform_GetHasCheckpointSave() || (iMissionIndex > 0);
        Sniper2_FrontEnd_SinglePlayer_Challenge::ResetCurrentChallengeMission();
    } else {
        Asura_CommandConsole::PrintRaw(L"Controls menu init");
    }
    return true;
}

// match: 0x0166EA50
// Sniper2_FrontEnd_SinglePlayer_Campaign::Cmd_OnUpdate
bool Sniper2_FrontEnd_SinglePlayer_Campaign::Cmd_OnUpdate(bool bHelp)
{
    if (!bHelp) { // RULE-EXCEPTION: R17, target jumps over help on the empty non-help path
    } else {
        Asura_CommandConsole::PrintRaw(L"Controls menu update");
    }
    return true;
}

// match: 0x0166EAB0
// Sniper2_FrontEnd_SinglePlayer_Campaign::Cmd_OnDeInit
bool Sniper2_FrontEnd_SinglePlayer_Campaign::Cmd_OnDeInit(bool bHelp)
{
    if (!bHelp) { // RULE-EXCEPTION: R17, target jumps over help on the empty non-help path
    } else {
        Asura_CommandConsole::PrintRaw(L"Controls menu shutdown");
    }
    return true;
}

// match: 0x0166EB10
// Sniper2_FrontEnd_SinglePlayer_Campaign::Cmd_OnContinuePressed
bool Sniper2_FrontEnd_SinglePlayer_Campaign::Cmd_OnContinuePressed(bool bHelp)
{
    if (!bHelp) {
        unsigned int uCurrentMissionHash = Sniper2_Settings::IsSinglePlayer()
            ? Sniper2_Settings::GetPlayerProfile().GetGeneralGameSettings().GetSPCampaignCurrentMission()
            : Sniper2_Settings::GetPlayerProfile().GetGeneralGameSettings().GetCoopCampaignCurrentMission();
        if (uCurrentMissionHash != 0u) {
            if (Sniper2_PlayerProfileLoadAndSave::Platform_GetHasCheckpointSave()) {
                Sniper2_Game::ContinueFromCheckPoint();
            }

            Asura_String xFullLevelName;
            Sniper2_Asset_MetaData_Level::GetEnvironmentFilename(uCurrentMissionHash, 0, xFullLevelName, NULL);
            Sniper2_Settings::SetLevelName(xFullLevelName.GetString());
            Sniper2_Settings::SetIsServer(true);
            Sniper2_Settings::SetExternalNetworkActive(false);

            Sniper2_Core::RequestState(SNIPER2_GAMESTATE_IN_GAME);
        }
    } else {
        Asura_CommandConsole::PrintRaw(L"Responds to a continue button press");
    }
    return true;
}

// match: 0x0166ECA0
// Sniper2_FrontEnd_SinglePlayer_Campaign::GoToAndOpenDifficultyMenu
void Sniper2_FrontEnd_SinglePlayer_Campaign::GoToAndOpenDifficultyMenu()
{
    Asura_GUIMenu_System::CloseAllMenuPages(false);
    Asura_GUIMenu_System::OpenMenuPage(0xDD627DF8u, true, true);
    Sniper2_FrontEnd_3DMenuHandler::Cmd_ActivateCutscene(szSNIPER2_SINGLEPLAYER_DIFFICULTY, false, false);
}

// match: 0x0166ED20
// Sniper2_FrontEnd_SinglePlayer_Campaign::Cmd_OnNewGamePressed
bool Sniper2_FrontEnd_SinglePlayer_Campaign::Cmd_OnNewGamePressed(bool bHelp)
{
    if (!bHelp) {
        Sniper2_FrontEnd_SinglePlayer_Mission_Select::SetMissionIndex(0);
        unsigned int uMissionHash = Sniper2_Settings::GetPlayerProfile().GetGeneralGameSettings().GetSPCampaignCurrentMission();
        int iMissionIndex = Sniper2_Asset_MetaData_Level::FindCampaignMissionIndex(uMissionHash, false);
        if (Sniper2_PlayerProfileLoadAndSave::Platform_GetHasCheckpointSave() || iMissionIndex > 0) {
            Sniper2_GUIMenu_MessageBox_Confirm &xConfirmMsgBox = Sniper2_GUIMenu_MessageBox_Confirm::GetInstance();
            xConfirmMsgBox.OpenConfirmExecute(GoToAndOpenDifficultyMenu, NULL, Asura_GUIMenu_MessageBox::BUTTON_YESNO, false);
            xConfirmMsgBox.SetConfirmationText(0x7F5A2556u);
        } else {
            GoToAndOpenDifficultyMenu();
        }
    } else {
        Asura_CommandConsole::PrintRaw(L"Responds to a New game menu button press");
    }
    return true;
}

// match: 0x0166EE10
// Sniper2_FrontEnd_SinglePlayer_Campaign::Cmd_OnMissionSelectPressed
bool Sniper2_FrontEnd_SinglePlayer_Campaign::Cmd_OnMissionSelectPressed(bool bHelp)
{
    if (!bHelp) {
        if (Sniper2_Settings::GetPlayerProfile().GetGeneralGameSettings().GetSPCampaignCurrentMission()) {
            Sniper2_GUIMenu_MessageBox_Confirm &xConfirmMsgBox = Sniper2_GUIMenu_MessageBox_Confirm::GetInstance();
            xConfirmMsgBox.OpenConfirmGoingForward(0x401567EAu, Asura_GUIMenu_MessageBox::BUTTON_YESNO);
            xConfirmMsgBox.SetConfirmationText(0x7F5A2556u);
        } else {
            Asura_GUIMenu_System::CloseAllMenuPages(false);
            Asura_GUIMenu_System::OpenMenuPage(0x401567EAu, true, true);
        }
    } else {
        Asura_CommandConsole::PrintRaw(L"Responds to a mission select button press");
    }
    return true;
}

// match: 0x0166EEE0
// Sniper2_FrontEnd_SinglePlayer_Campaign::Cmd_AllowMissionSelect
bool Sniper2_FrontEnd_SinglePlayer_Campaign::Cmd_AllowMissionSelect(bool bHelp)
{
    if (!bHelp) {
        if (Sniper2_FrontEnd::GetCheatUnlockLevels() || Sniper2_Settings::GetPlayerProfile().GetGeneralGameSettings().GetLatestMissionIndex() > 0) {
            Asura_CommandConsole::PrintRaw(L"1");
        } else {
            Asura_CommandConsole::PrintRaw(L"0");
        }
    } else {
        Asura_CommandConsole::PrintRaw(L"return is mission select screen should be shown");
    }
    return true;
}

// match: 0x0166EF90
// Sniper2_FrontEnd_SinglePlayer_Campaign::Cmd_PopulateBottlesFound
bool Sniper2_FrontEnd_SinglePlayer_Campaign::Cmd_PopulateBottlesFound(unsigned int uIndex, bool bInterrogate, bool bHelp)
{
    if (!bHelp && !bInterrogate) {
        const Sniper2_GeneralGameSettings &xGenGameSettings = Sniper2_Settings::GetPlayerProfile().GetGeneralGameSettings();
        unsigned int uBottlesFound = xGenGameSettings.GetNumBottlesFound();
        unsigned int uTotalBottles = xGenGameSettings.GetMaxBottles();
        Asura_CommandConsole::Printf(L"%d / %d", uBottlesFound, uTotalBottles);
        return true;
    }
    return false;
}

// match: 0x0166F080
// Sniper2_FrontEnd_SinglePlayer_Campaign::Cmd_PopulatePlayedTime
bool Sniper2_FrontEnd_SinglePlayer_Campaign::Cmd_PopulatePlayedTime(unsigned int uIndex, bool bInterrogate, bool bHelp)
{
    if (!bHelp && !bInterrogate) {
        unsigned int uTimePlayed = 0u;
        uTimePlayed = Sniper2_Leaderboards::GetStatResultById(1067u, 999u);
        unsigned int uHours = uTimePlayed / 3600;
        unsigned int uRemainingTime = uTimePlayed % 3600;
        unsigned int uMinutes = uRemainingTime / 60;
        unsigned int uSeconds = uRemainingTime % 60;
        Asura_CommandConsole::Printf(L"%02d : %02d : %02d", uHours, uMinutes, uSeconds);
        return true;
    }
    return false;
}
