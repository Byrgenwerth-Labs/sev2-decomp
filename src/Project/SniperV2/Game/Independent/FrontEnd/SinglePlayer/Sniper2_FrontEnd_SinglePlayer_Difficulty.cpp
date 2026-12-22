#include "FrontEnd/SinglePlayer/Sniper2_FrontEnd_SinglePlayer_Difficulty.h"
#include "Core/Asura_Hash.h"
#include "Core/Asura_HashedLocalisedText.h"
#include "Core/Asura_String.h"
#include "Core/Asura_Timers.h"
#include "GUIMenu/Asura_GUIMenu_MessageBoxes.h"
#include "GUIMenu/Asura_GUIMenu_Menu_Page.h"
#include "GUIMenu/Asura_GUIMenu_Root.h"
#include "GUIMenu/Asura_GUIMenu_System.h"
#include "GUIMenu/Asura_GUIMenu_Widget_Base.h"
#include "GUIMenu/Asura_GUIMenu_Widget_Button.h"
#include "GUIMenu/Asura_GUIMenu_Widget_ListBox.h"
#include "Interface/Asura_CommandConsole.h"
#include "Core/Profile/Sniper2_PlayerProfile.h"
#include "Core/Profile/Sniper2_PlayerProfile_Game.h"
#include "Core/Sniper2_Core.h"
#include "Core/Sniper2_Settings.h"
#include "DLC/DLC_Assets/Sniper2_Asset_MetaData_Level.h"
#include "FrontEnd/Sniper2_FrontEnd_3DMenuHandler.h"
#include "FrontEnd/Sniper2_FrontEnd_HashIDs.h"
#include "FrontEnd/SinglePlayer/Sniper2_FrontEnd_SinglePlayer_Challenge.h"
#include "FrontEnd/SinglePlayer/Sniper2_FrontEnd_SinglePlayer_Mission_Select.h"
#include "GUIMenu/Sniper2_GUIMenu_MessageBox_Confirm.h"
#include "LoadAndSave/PlayerProfile/Sniper2_PlayerProfileLoadAndSave.h"
#include "Blueprint/Sniper2_Blueprint_HashIDs.h"



























// match: 0x0166F6E0
void Sniper2_FrontEnd_SinglePlayer_Difficulty::AddCommands()
{
    Asura_CommandConsole::AddCmd(L"Frontend.SinglePlayer.Difficulty.OnInit", Cmd_OnInit);
    Asura_CommandConsole::AddCmd(L"Frontend.SinglePlayer.Difficulty.OnCustomDiffInit", Cmd_OnInitCustom);
    Asura_CommandConsole::AddCmd(L"Frontend.SinglePlayer.Difficulty.OnUpdate", Cmd_OnUpdate);
    Asura_CommandConsole::AddCmd(L"Frontend.SinglePlayer.Difficulty.OnDeInit", Cmd_OnDeInit);
    Asura_CommandConsole::AddCmd(L"Frontend.SinglePlayer.Difficulty.SetDifficulty", Cmd_SetDifficulty);
    Asura_CommandConsole::AddCmd(L"Frontend.SinglePlayer.Difficulty.OnDifficultyPressed", Cmd_OnDifficultyPressed);
    Asura_CommandConsole::AddCmd(L"Frontend.SinglePlayer.Difficulty.PopulateDiffList", Cmd_PopDiffList);
    Asura_CommandConsole::AddCmd(L"Frontend.SinglePlayer.Difficulty.OnCustomDiffPressed", Cmd_OnCustomDiffPressed);
}
// match: 0x0166F7E0
bool Sniper2_FrontEnd_SinglePlayer_Difficulty::Cmd_PopDiffList(unsigned int uIndex, bool bInterrogate, bool bHelp)
{
    if (bInterrogate || bHelp) return true;

    unsigned int uDiff = 0;

    if ((uDiff = GetDiffStringHashFromIndex(uIndex)) == 0)
    {
        return false;
    }

    if (Asura_HashedLocalisedText::IsValidString(0x33155F, uDiff))
    {
        Asura_CommandConsole::Printf(Asura_HashedLocalisedText::GetString(0x33155F, uDiff));
    }
    else
    {
        Asura_CommandConsole::Printf(L"Error, can't get diff from BP");
    }

    return true;
}
// match: 0x0166F8C0
unsigned int Sniper2_FrontEnd_SinglePlayer_Difficulty::GetDiffStringHashFromIndex(unsigned int uIndex)
{
    if (uIndex == 0)
    {
        return 0x643B919E;
    }
    else if (uIndex == 1)
    {
        return 0x5175C611;
    }
    else if (uIndex == 2)
    {
        return 0x643CEE87;
    }
    else
    {
        return 0;
    }
}
// match: 0x0166F930
unsigned int Sniper2_FrontEnd_SinglePlayer_Difficulty::GetDiffBPHashFromIndex(unsigned int uIndex)
{
    if (uIndex == 0)
    {
        return 0x002F6402;
    }
    else if (uIndex == 1)
    {
        return 0xBFBE8F75;
    }
    else if (uIndex == 2)
    {
        return 0x0030C0EB;
    }
    else
    {
        return 0;
    }
}
// match: 0x0166F9A0
unsigned int Sniper2_FrontEnd_SinglePlayer_Difficulty::GetIndexFromDiffBPHash(unsigned int uDiffHash)
{
    if (uDiffHash == 0x002F6402)
    {
        return 0;
    }
    else if (uDiffHash == 0xBFBE8F75)
    {
        return 1;
    }
    else if (uDiffHash == 0x0030C0EB)
    {
        return 2;
    }
    else
    {
        return 0;
    }
}
// match: 0x0166FA10
unsigned int Sniper2_FrontEnd_SinglePlayer_Difficulty::GetSelectedCustomDiffIndex(unsigned int uListBoxHash)
{
    if (Asura_GUIMenu_System::GetFocusedMenu())
    {
        Asura_GUIMenu_Root *pxRoot = Asura_GUIMenu_System::GetFocusedMenu()->FindContainerItemByLocalNameHash(uListBoxHash, true);
        if (pxRoot && pxRoot->GetType() == Asura_GUIMenu_Root::ASURA_GUIMENU_TYPEID_WIDGET_LISTBOX)
        {
            Asura_GUIMenu_Widget_ListBox *pxListBox = static_cast<Asura_GUIMenu_Widget_ListBox *>(pxRoot);
            if (pxListBox)
            {
                return pxListBox->GetSelectedIndex();
            }
        }
    }
    return 0;
}
// match: 0x0166FAB0
void Sniper2_FrontEnd_SinglePlayer_Difficulty::SetCustomDiffIndex(unsigned int uListBoxHash, unsigned int uIndex)
{
    if (Asura_GUIMenu_System::GetFocusedMenu())
    {
        Asura_GUIMenu_Root *pxRoot = Asura_GUIMenu_System::GetFocusedMenu()->FindContainerItemByLocalNameHash(uListBoxHash, true);
        if (pxRoot && pxRoot->GetType() == Asura_GUIMenu_Root::ASURA_GUIMENU_TYPEID_WIDGET_LISTBOX)
        {
            Asura_GUIMenu_Widget_ListBox *pxListBox = static_cast<Asura_GUIMenu_Widget_ListBox *>(pxRoot);
            if (pxListBox)
            {
                pxListBox->Update(Asura_Timers::GetGameTimeSlice());
                pxListBox->SetSelectedIndex(uIndex);
            }
        }
    }
}
// match: 0x0166FB80
bool Sniper2_FrontEnd_SinglePlayer_Difficulty::Cmd_OnCustomDiffPressed(bool bHelp)
{
    if (!bHelp)
    {
        SetDifficultyAI(GetDiffBPHashFromIndex(GetSelectedCustomDiffIndex(0x2F165D3A)));
        SetDifficultyWeapon(GetDiffBPHashFromIndex(GetSelectedCustomDiffIndex(0x82F166F5)));
        SetDifficultyTactical(GetDiffBPHashFromIndex(GetSelectedCustomDiffIndex(0x644E2AF5)));

        if (Sniper2_Settings::IsSinglePlayer())
        {
            Sniper2_Settings::GetPlayerProfile().GetGeneralGameSettings().SetDifficultyBPHash(0);
        }
        else
        {
            Sniper2_Settings::GetPlayerProfile().GetGeneralGameSettings().SetDifficultyCoopBPHash(0);
        }
        Sniper2_Settings::SetDifficultyBP(0);

        Asura_GUIMenu_System::CloseAllMenuPages(false);
        Asura_GUIMenu_System::OpenMenuPage(0xC8A2CE56, true, true);
    }

    return true;
}
// match: 0x0166FD60
void Sniper2_FrontEnd_SinglePlayer_Difficulty::AddVariables()
{
}
// match: 0x0166FD90
bool Sniper2_FrontEnd_SinglePlayer_Difficulty::Cmd_OnInit(bool bHelp)
{
    if (!bHelp)
    {
        if (Sniper2_Settings::IsSinglePlayer())
        {
            FocusOnCurrentDifficultyButton(Sniper2_Settings::GetPlayerProfile().GetGeneralGameSettings().GetDifficultyBPHash(), 0xDD627DF8);
        }
        else
        {
            FocusOnCurrentDifficultyButton(Sniper2_Settings::GetPlayerProfile().GetGeneralGameSettings().GetDifficultyCoopBPHash(), 0xDD627DF8);
        }
    }
    else
    {
        Asura_CommandConsole::PrintRaw(L"Controls menu init");
    }

    return true;
}
// match: 0x0166FE60
bool Sniper2_FrontEnd_SinglePlayer_Difficulty::Cmd_OnInitCustom(bool bHelp)
{
    if (!bHelp)
    {
        if (Sniper2_Settings::IsSinglePlayer())
        {
            SetCustomDiffIndex(0x2F165D3A, GetIndexFromDiffBPHash(Sniper2_Settings::GetPlayerProfile().GetGeneralGameSettings().GetDifficultyAIBPHash()));
            SetCustomDiffIndex(0x82F166F5, GetIndexFromDiffBPHash(Sniper2_Settings::GetPlayerProfile().GetGeneralGameSettings().GetDifficultyWeaponBPHash()));
            SetCustomDiffIndex(0x644E2AF5, GetIndexFromDiffBPHash(Sniper2_Settings::GetPlayerProfile().GetGeneralGameSettings().GetDifficultyTacticalBPHash()));
        }

        else
        {
            SetCustomDiffIndex(0x2F165D3A, GetIndexFromDiffBPHash(Sniper2_Settings::GetPlayerProfile().GetGeneralGameSettings().GetDifficultyCoopAIBPHash()));
            SetCustomDiffIndex(0x82F166F5, GetIndexFromDiffBPHash(Sniper2_Settings::GetPlayerProfile().GetGeneralGameSettings().GetDifficultyCoopWeaponBPHash()));
            SetCustomDiffIndex(0x644E2AF5, GetIndexFromDiffBPHash(Sniper2_Settings::GetPlayerProfile().GetGeneralGameSettings().GetDifficultyCoopTacticalBPHash()));
        }
    }
    else
    {
        Asura_CommandConsole::PrintRaw(L"Controls menu init");
    }

    return true;
}
// match: 0x016701A0
bool Sniper2_FrontEnd_SinglePlayer_Difficulty::Cmd_OnUpdate(bool bHelp)
{
    if (!bHelp) { // RULE-EXCEPTION: R17, the target jumps over the else from an empty then-branch


    }
    else
    {
        Asura_CommandConsole::PrintRaw(L"Controls menu update");
    }

    return true;
}
// match: 0x01670200
bool Sniper2_FrontEnd_SinglePlayer_Difficulty::Cmd_OnDeInit(bool bHelp)
{
    if (!bHelp) { // RULE-EXCEPTION: R17, the target jumps over the else from an empty then-branch

    }
    else
    {
        Asura_CommandConsole::PrintRaw(L"Controls menu shutdown");
    }

    return true;
}
// match: 0x01670260
bool Sniper2_FrontEnd_SinglePlayer_Difficulty::Cmd_SetDifficulty(const char *szArg, bool bInterrogate, bool bHelp)
{
    if (bHelp || bInterrogate)
    {
        Asura_CommandConsole::Printf(L"Selects Difficulty Type");
        return false;
    }
    else
    {
        const unsigned int uDiffHash = Asura_GetHashID(szArg);
        if (Sniper2_Settings::IsSinglePlayer())
        {
            Sniper2_Settings::GetPlayerProfile().GetGeneralGameSettings().SetDifficultyBPHash(uDiffHash);
            Sniper2_Settings::GetPlayerProfile().GetGeneralGameSettings().SetDifficultyAIBPHash(uDiffHash);
            Sniper2_Settings::GetPlayerProfile().GetGeneralGameSettings().SetDifficultyWeaponBPHash(uDiffHash);
            Sniper2_Settings::GetPlayerProfile().GetGeneralGameSettings().SetDifficultyTacticalBPHash(uDiffHash);
        }
        else
        {
            Sniper2_Settings::GetPlayerProfile().GetGeneralGameSettings().SetDifficultyCoopBPHash(uDiffHash);
            Sniper2_Settings::GetPlayerProfile().GetGeneralGameSettings().SetDifficultyCoopAIBPHash(uDiffHash);
            Sniper2_Settings::GetPlayerProfile().GetGeneralGameSettings().SetDifficultyCoopWeaponBPHash(uDiffHash);
            Sniper2_Settings::GetPlayerProfile().GetGeneralGameSettings().SetDifficultyCoopTacticalBPHash(uDiffHash);
        }
        Sniper2_Settings::SetDifficultyBP(uDiffHash);
        return true;
    }
}
// match: 0x016705D0
void Sniper2_FrontEnd_SinglePlayer_Difficulty::SetDifficultyAI(unsigned int uBPHash)
{
    if (Sniper2_Settings::IsSinglePlayer())
    {
        Sniper2_Settings::GetPlayerProfile().GetGeneralGameSettings().SetDifficultyAIBPHash(uBPHash);
    }
    else
    {
        Sniper2_Settings::GetPlayerProfile().GetGeneralGameSettings().SetDifficultyCoopAIBPHash(uBPHash);
    }
    Sniper2_Settings::SetDifficultyBPAI(uBPHash);
}
// match: 0x01670670
void Sniper2_FrontEnd_SinglePlayer_Difficulty::SetDifficultyWeapon(unsigned int uBPHash)
{
    if (Sniper2_Settings::IsSinglePlayer())
    {
        Sniper2_Settings::GetPlayerProfile().GetGeneralGameSettings().SetDifficultyWeaponBPHash(uBPHash);
    }
    else
    {
        Sniper2_Settings::GetPlayerProfile().GetGeneralGameSettings().SetDifficultyCoopWeaponBPHash(uBPHash);
    }
    Sniper2_Settings::SetDifficultyBPWeapon(uBPHash);
}
// match: 0x01670710
void Sniper2_FrontEnd_SinglePlayer_Difficulty::SetDifficultyTactical(unsigned int uBPHash)
{
    if (Sniper2_Settings::IsSinglePlayer())
    {
        Sniper2_Settings::GetPlayerProfile().GetGeneralGameSettings().SetDifficultyTacticalBPHash(uBPHash);
    }
    else
    {
        Sniper2_Settings::GetPlayerProfile().GetGeneralGameSettings().SetDifficultyCoopTacticalBPHash(uBPHash);
    }
    Sniper2_Settings::SetDifficultyBPTactical(uBPHash);
}
// match: 0x016707B0
bool Sniper2_FrontEnd_SinglePlayer_Difficulty::Cmd_OnDifficultyPressed(bool bHelp)
{
    if (!bHelp)
    {
        if (Sniper2_Settings::IsSinglePlayer())
        {


            if (Sniper2_Settings::GetPlayerProfile().TutorialsEnabled() && !Sniper2_Settings::GetPlayerProfile().GetDisableTutorialAlreadyPoppedUp() && Sniper2_Settings::GetPlayerProfile().GetHasCompletedGame())
            {
                Sniper2_GUIMenu_MessageBox_Confirm &xConfirmMsgBox = Sniper2_GUIMenu_MessageBox_Confirm::GetInstance();
                xConfirmMsgBox.OpenConfirmExecute(Confirm, Cancel, Asura_GUIMenu_MessageBox::BUTTON_YESNO, false);
                xConfirmMsgBox.SetConfirmationText(0x045F4763);
                Sniper2_Settings::GetPlayerProfile().SetDisableTutorialAlreadyPoppedUp(true);
            }
            else
            {
                StartGame();
            }
        }
        else
        {
            Asura_GUIMenu_System::CloseAllMenuPages(false);
            Asura_GUIMenu_System::OpenMenuPage(0xE214AF19, true, false);
            Sniper2_FrontEnd_3DMenuHandler::Cmd_ActivateCutscene(szSNIPER2_DIFFICULTY_PREGAME_CUTSCENE_TRANSITION, false, false);
        }
    }
    else
    {
        Asura_CommandConsole::PrintRaw(L"Responds to a difficulty selection button press");
    }

    return true;
}
// match: 0x016709D0
void Sniper2_FrontEnd_SinglePlayer_Difficulty::Cancel()
{
    Sniper2_Settings::GetPlayerProfile().SetTutorialsEnabled(true);
    StartGame();
}
// match: 0x01670AE0
void Sniper2_FrontEnd_SinglePlayer_Difficulty::Confirm()
{
    Sniper2_Settings::GetPlayerProfile().SetTutorialsEnabled(false);
    StartGame();
}
// match: 0x01670B40
void Sniper2_FrontEnd_SinglePlayer_Difficulty::StartGame()
{
    Asura_String xFullLevelName;




    const int iMissionIndex = Sniper2_FrontEnd_SinglePlayer_Mission_Select::GetMissionIndex();
    unsigned int uMission = 0;
    if (iMissionIndex >= 0)
    {

        uMission = Sniper2_Asset_MetaData_Level::GetCampaignMissionByIndex(iMissionIndex, false);
    }
    else
    {

        uMission = Sniper2_FrontEnd_SinglePlayer_Challenge::GetCurrentChallengeMission();
    }
    Sniper2_Asset_MetaData_Level::GetEnvironmentFilename(uMission, 0, xFullLevelName, NULL);

    Sniper2_Settings::SetLevelName(xFullLevelName.GetString());
    Sniper2_Settings::SetIsServer(true);
    Sniper2_Settings::SetExternalNetworkActive(false);


    Sniper2_Settings::GetPlayerProfile().GetGeneralGameSettings().SetCampaignCurrentMission(Sniper2_Settings::GetBaseMissionHashID());
    Sniper2_PlayerProfileLoadAndSave::RequestControlConfigSave(false);

    Sniper2_Core::RequestState(SNIPER2_GAMESTATE_IN_GAME);
}
// match: 0x01670D20
void Sniper2_FrontEnd_SinglePlayer_Difficulty::FocusOnCurrentDifficultyButton(unsigned int uBPDiff, unsigned int uMenuPage)
{
    unsigned int uDiffButtonToFocus = 0xB424AEAA;
    if (uBPDiff == 0x002F6402)
    {
        uDiffButtonToFocus = 0x4C39F923;
    }
    else if (uBPDiff == 0xBFBE8F75)
    {
        uDiffButtonToFocus = 0xD2CBDB50;
    }
    else if (uBPDiff == 0x0030C0EB)
    {
        uDiffButtonToFocus = 0x4C64395A;
    }
    else
    {
        if (Sniper2_Settings::IsSinglePlayer())
        {
            uDiffButtonToFocus = 0xB424AEAA;
        }
        else
        {
            uDiffButtonToFocus = 0x11C1C7B9;
        }
    }

    Asura_GUIMenu_Menu_Page *pxPage = Asura_GUIMenu_System::GetMenuPageByID(uMenuPage);
    if (pxPage)
    {
        Asura_GUIMenu_Root *pxRoot = pxPage->FindContainerItemByLocalNameHash(uDiffButtonToFocus, true);
        if (pxRoot && pxRoot->GetType() == Asura_GUIMenu_Root::ASURA_GUIMENU_TYPEID_WIDGET_BUTTON)
        {
            Asura_GUIMenu_Widget_Button *pxButton = static_cast<Asura_GUIMenu_Widget_Button *>(pxRoot);
            if (pxButton)
            {
                pxButton->SetAsFocusedObject(true);
                pxPage->SelectWidget(pxButton->GetID());
                pxPage->SetStartupOverrideWidgetID(pxButton->GetID());
            }
        }
    }
}
