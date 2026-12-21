#include "Actor/Sniper2_Actor_Map.h"
#include "Actor/Sniper2_Actor_PlayerLoadoutSelector.h"
#include "AnimTemplates/Axon_Gamescene_AnimTemplates.h"
#include "Blueprint/Asura_Blueprint.h"
#include "Blueprint/Asura_Blueprint_System.h"
#include "Blueprint/Sniper2_Blueprint_HashIDs.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Collections/Asura_Collection_Vector.h"
#include "Core/Asura_HashedLocalisedText.h"
#include "Core/Asura_Maths.h"
#include "Core/Asura_TextureManagement.h"
#include "Core/Sniper2_Game.h"
#include "Core/Sniper2_Game_Core.h"
#include "Core/Sniper2_Settings.h"
#include "FrontEnd/Sniper2_Frontend_LoadingScreen.h"
#include "FrontEnd/Sniper2_FrontEnd_InGame.h"
#include "GUIMenu/Asura_GUIMenu_Element_Image.h"
#include "GUIMenu/Asura_GUIMenu_Element_Text.h"
#include "GUIMenu/Asura_GUIMenu_Menu_Page.h"
#include "GUIMenu/Asura_GUIMenu_Root.h"
#include "GUIMenu/Asura_GUIMenu_System.h"
#include "GUIMenu/Asura_GUIMenu_Widget_ListBox.h"
#include "GUIMenu/Asura_GUIMenu_Widget_Numeric.h"
#include "Interface/Asura_CommandConsole.h"
#include "Network/Sniper2_Player.h"
#include "Sound/Asura_Dialogue_System.h"

// data: 0x01A372AC
static bool g_bCanInitLoadout = true;
// data: 0x01E6685D
static bool g_bLoadoutConfirmed;
// data: 0x01E6685E
static bool g_bUpdatedLocalCheckpointData;
// data: 0x01A372B0
static unsigned int g_uWidgetHashes[9] = {
    0x9C7BFC76, 0x28762822, 0xEF9FE989, 0x6829977F, 0x68299780,
    0x68299781, 0x68299782, 0x68299783, 0x68299784,
};



// data: 0x01E66868
Asura_Collection_Vector<unsigned int> Sniper2_FrontEnd_LoadingScreen::s_xHintList;
// data: 0x01E66878
Asura_Collection_Vector<unsigned int> Sniper2_FrontEnd_LoadingScreen::s_xHintCache;
// data: 0x01E66888
Asura_Collection_Vector<Sniper2_LoadingScreen_ObjectiveInfo> Sniper2_FrontEnd_LoadingScreen::s_xObjectives;
// data: 0x01E66898
Asura_Collection_Vector<Sniper2_LoadingScreen_StartPoint> Sniper2_FrontEnd_LoadingScreen::s_xStartPoints;

// data: 0x01A372A8
int Sniper2_FrontEnd_LoadingScreen::s_iDialogueEventHandle = -1;
// data: 0x01E6684C
unsigned int Sniper2_FrontEnd_LoadingScreen::s_uNumObjectiveToDisplay;
// data: 0x01E66850
unsigned int Sniper2_FrontEnd_LoadingScreen::s_uNumCompletedObjectives;
// data: 0x01E66854
unsigned int Sniper2_FrontEnd_LoadingScreen::s_uImagePopulationIndex;
// data: 0x01E66858
unsigned int Sniper2_FrontEnd_LoadingScreen::s_uRandomHintIndex;
// data: 0x01E6685C
bool Sniper2_FrontEnd_LoadingScreen::s_bRecievedChecpointData;













// match: 0x0165AEE0
void Sniper2_FrontEnd_LoadingScreen::AddConsoleCmds()
{
    Asura_CommandConsole::AddCmd(L"Frontend.LoadingScreen.OnInit", Cmd_OnInit);
    Asura_CommandConsole::AddCmd(L"Frontend.LoadingScreen.OnUpdate", Cmd_OnUpdate);
    Asura_CommandConsole::AddCmd(L"Frontend.LoadingScreen.OnDeInit", Cmd_OnDeInit);

    Asura_CommandConsole::AddCmd(L"Frontend.LoadingScreen.PopulateHintText", Cmd_Loading_PopulateHintText);

    Asura_CommandConsole::AddCmd(L"Frontend.LoadingScreen.Loadout.ConfirmLoadout", Cmd_Loadout_ConfirmLoadout);
    Asura_CommandConsole::AddCmd(L"Frontend.LoadingScreen.Loadout.ConfirmedLoadout", Cmd_Loadout_ConfirmedLoadout);
    Asura_CommandConsole::AddCmd(L"Frontend.LoadingScreen.Loadout.AllConfirmedLoadout", Cmd_Loadout_AllConfirmedLoadout);
    Asura_CommandConsole::AddCmd(L"Frontend.LoadingScreen.Loadout.DummyCommand", Cmd_Loadout_DummyCommand);

    Asura_CommandConsole::AddCmd(L"Frontend.LoadingScreen.Loadout.PopulateRifle", Cmd_Loadout_PopulateCurrentRifle);
    Asura_CommandConsole::AddCmd(L"Frontend.LoadingScreen.Loadout.PopulateRifleIsNew", Cmd_Loadout_PopulateCurrentRifleNew);
    Asura_CommandConsole::AddCmd(L"Frontend.LoadingScreen.Loadout.PopulatePistol", Cmd_Loadout_PopulateCurrentPistol);
    Asura_CommandConsole::AddCmd(L"Frontend.LoadingScreen.Loadout.PopulatePistolIsNew", Cmd_Loadout_PopulateCurrentPistolNew);
    Asura_CommandConsole::AddCmd(L"Frontend.LoadingScreen.Loadout.PopulateScondary", Cmd_Loadout_PopulateCurrentSecondary);
    Asura_CommandConsole::AddCmd(L"Frontend.LoadingScreen.Loadout.PopulateSecondaryIsNew", Cmd_Loadout_PopulateCurrentSecondaryNew);
    Asura_CommandConsole::AddCmd(L"Frontend.LoadingScreen.Loadout.PopulateRemaingItemCount", Cmd_Loadout_PopulateRemainingItems);
    Asura_CommandConsole::AddCmd(L"Frontend.LoadingScreen.Loadout.PopulateItemCount", Cmd_Loadout_PopulateItemCount);
    Asura_CommandConsole::AddCmd(L"Frontend.LoadingScreen.Loadout.PopulateItemName", Cmd_Loadout_PopulateItemName);
    Asura_CommandConsole::AddCmd(L"Frontend.LoadingScreen.Loadout.PopulateItemIsNew", Cmd_Loadout_PopulateItemNew);
    Asura_CommandConsole::AddCmd(L"Frontend.LoadingScreen.Loadout.PopulateDisplayImage", Cmd_Loadout_PopulateImageBox);
    Asura_CommandConsole::AddCmd(L"Frontend.LoadingScreen.Loadout.PopulateDescription", Cmd_Loadout_PopulateDescription);

    Asura_CommandConsole::AddCmd(L"Frontend.LoadingScreen.Loadout.DisplayItemNumeric", Cmd_Loadout_DisplayNumeric);
    Asura_CommandConsole::AddCmd(L"Frontend.LoadingScreen.Loadout.DisplayRifleBox", Cmd_Loadout_DisplayRifleBox);
    Asura_CommandConsole::AddCmd(L"Frontend.LoadingScreen.Loadout.DisplayPistolBox", Cmd_Loadout_DisplayPistolBox);
    Asura_CommandConsole::AddCmd(L"Frontend.LoadingScreen.Loadout.DisplaySMGBox", Cmd_Loadout_DisplaySecondaryWeaponBox);

    Asura_CommandConsole::AddCmd(L"Frontend.LoadingScreen.Map.DisplayObjectiveNumber", Cmd_Map_DisplayObjectiveNumber);
    Asura_CommandConsole::AddCmd(L"Frontend.LoadingScreen.Map.DisplayObjectiveText", Cmd_Map_DisplayObjectiveText);
    Asura_CommandConsole::AddCmd(L"Frontend.LoadingScreen.Map.IsObjectiveReady", Cmd_Map_IsObjectiveReady);
    Asura_CommandConsole::AddCmd(L"Frontend.LoadingScreen.Map.IsObjectiveComplete", Cmd_Map_IsObjectiveComplete);
    Asura_CommandConsole::AddCmd(L"Frontend.LoadingScreen.Map.Render", Cmd_Map_Render);
}
// match: 0x0165B1B0
void Sniper2_FrontEnd_LoadingScreen::AddConsoleVars()
{
    Asura_CommandConsole::AddVar(L"Frontend.LoadingScreen.Loadout.CurrentRifle", &Sniper2_Actor_PlayerLoadoutSelector::s_uCurrentRifle, 0u, 0x7FFFFFFF);
    Asura_CommandConsole::AddVar(L"Frontend.LoadingScreen.Loadout.CurrentPistol", &Sniper2_Actor_PlayerLoadoutSelector::s_uCurrentPistol, 0u, 0x7FFFFFFF);
    Asura_CommandConsole::AddVar(L"Frontend.LoadingScreen.Loadout.CurrentSecondaryWeapon", &Sniper2_Actor_PlayerLoadoutSelector::s_uCurrentSecondaryWeapon, 0u, 0x7FFFFFFF);

    Asura_CommandConsole::AddVar(L"Frontend.LoadingScreen.Loadout.ItemCount_1", &Sniper2_Actor_PlayerLoadoutSelector::s_uItemCount_1, 0u, 20u);
    Asura_CommandConsole::AddVar(L"Frontend.LoadingScreen.Loadout.ItemCount_2", &Sniper2_Actor_PlayerLoadoutSelector::s_uItemCount_2, 0u, 20u);
    Asura_CommandConsole::AddVar(L"Frontend.LoadingScreen.Loadout.ItemCount_3", &Sniper2_Actor_PlayerLoadoutSelector::s_uItemCount_3, 0u, 20u);
    Asura_CommandConsole::AddVar(L"Frontend.LoadingScreen.Loadout.ItemCount_4", &Sniper2_Actor_PlayerLoadoutSelector::s_uItemCount_4, 0u, 20u);
    Asura_CommandConsole::AddVar(L"Frontend.LoadingScreen.Loadout.ItemCount_5", &Sniper2_Actor_PlayerLoadoutSelector::s_uItemCount_5, 0u, 20u);
    Asura_CommandConsole::AddVar(L"Frontend.LoadingScreen.Loadout.ItemCount_6", &Sniper2_Actor_PlayerLoadoutSelector::s_uItemCount_6, 0u, 20u);
}
// match: 0x0165B300
bool Sniper2_FrontEnd_LoadingScreen::Cmd_OnInit(int iValue, bool bInterrogate, bool bHelp)
{
    if (bHelp) return true;


    if (g_bCanInitLoadout) {

        Sniper2_Actor_PlayerLoadoutSelector::Initialise();
        InitialiseNumericMinAndMaxValues();

        g_bCanInitLoadout = false;
        g_bLoadoutConfirmed = false;

        const Asura_Blueprint *pxTacticalDiff = Sniper2_Settings::GetDifficultyBPTactical();
        if (pxTacticalDiff != NULL) {

            unsigned int uHintsBPHash = pxTacticalDiff->GetParameterAsHash(0x72A9EAC0, 0u);
            const Asura_Blueprint *pxHints = Asura_Blueprint_System::GetBlueprintByHashID(0x54A17710, uHintsBPHash);

            if (pxHints != NULL) {

                pxHints->EnumerateParamsIntoCollection<unsigned int>("Hint", 2u, s_xHintList);
            }

            if (s_xHintList.GetCapacity() > 0) {

                unsigned int uHintHashID = 0u;
                unsigned int uLoopCounter = 0u;
                do {

                    s_uRandomHintIndex = Asura_Random::GetIntU(0u, s_xHintList.GetCapacity() - 1);
                    uHintHashID = s_xHintList[s_uRandomHintIndex];
                    uLoopCounter++;



                } while (!Asura_HashedLocalisedText::IsValidString(0x33155F, uHintHashID) && !Asura_HashedLocalisedText::IsValidString(0x200EB5AB, uHintHashID) && uLoopCounter < s_xHintList.GetCapacity());
            }
        }
    }

    switch (iValue) {


    case 0:
    {

        unsigned int uMapTextureHash = Sniper2_Settings::GetBaseMissionHashID();
        unsigned int uBriefingTextHash = 0u;
        unsigned int uBriefingTextPage = 0u;
        unsigned int uDialogueEventHash = 0u;

        const Asura_Blueprint *pxLevel = Asura_Blueprint_System::GetBlueprintByHashID(0x85253153, uMapTextureHash);
        if (pxLevel != NULL) {

            uBriefingTextHash = pxLevel->GetParameterAsHash(0x84F34869, 0u);
            uBriefingTextPage = pxLevel->GetParameterAsHash(0x84F165CB, 0u);
            uDialogueEventHash = pxLevel->GetParameterAsHash(0xFDE0DF14, 0u);
        }


        Asura_GUIMenu_Root *pxRoot = Sniper2_FrontEnd_InGame::GetGUIMenuElement(BRIEFING_TEXT, GUIMENU_ID_BRIEFING_SCREEN, false, true);
        if (pxRoot != NULL && pxRoot->GetType() == Asura_GUIMenu_Root::ASURA_GUIMENU_TYPEID_ELEMENT_TEXT) {

            Asura_GUIMenu_Element_Text *pxBriefingText = static_cast<Asura_GUIMenu_Element_Text *>(pxRoot);
            pxBriefingText->SetTextID(uBriefingTextHash);
            pxBriefingText->SetTextPageHash(uBriefingTextPage);
        }


        unsigned int uBriefingImages = Sniper2_Settings::GetLevelBriefingImageHashID();

        pxRoot = Sniper2_FrontEnd_InGame::GetGUIMenuElement(BRIEFING_SCREEN_IMAGES, GUIMENU_ID_BRIEFING_SCREEN, false, true);
        if (pxRoot != NULL && pxRoot->GetType() == Asura_GUIMenu_Root::ASURA_GUIMENU_TYPEID_ELEMENT_IMAGE) {

            Asura_GUIMenu_Element_Image *pxBriefingImage = static_cast<Asura_GUIMenu_Element_Image *>(pxRoot);
            pxBriefingImage->SetTexture(Asura_Texture_Management::GetIndexFromHashID(uBriefingImages));
        }



        if (uDialogueEventHash != 0u) {


            const Asura_Dialogue_Event *pxEvent = Asura_Dialogue_System::FindEvent(uDialogueEventHash);
            if (pxEvent != NULL && !Asura_Dialogue_System::IsPlaying(s_iDialogueEventHandle) && s_iDialogueEventHandle == -1) {

                Asura_Dialogue_System::PlayEvent(pxEvent, 999u, &s_iDialogueEventHandle);
            }
        }

        break;
    }

    case 1:

        Sniper2_Actor_Map::DoInitialise();
        Sniper2_Actor_Map::SetMenuPageID(GUIMENU_ID_MAP_LOADING);


        if (s_xObjectives.GetSize() > 0) {

            Sniper2_Actor_Map::InitialiseLoadingScreenObjectiveDots(s_xObjectives[s_uNumObjectiveToDisplay - 1]);
        }


        if (s_xStartPoints.GetSize() > 0) {

            Sniper2_Actor_Map::InitialiseLoadingScreenPlayerPositionDots(s_xStartPoints);
        }
        break;











    }

    return true;
}


// match: 0x0165B7B0
bool Sniper2_FrontEnd_LoadingScreen::Cmd_OnUpdate(int iValue, bool bInterrogate, bool bHelp)
{
    if (bHelp) return true;

    switch (iValue) {

    case 0:


        break;

    case 1:


        break;

    case 2:
    {

        const Asura_GUIMenu_Menu_Page *pxLoadout = Asura_GUIMenu_System::GetMenuPageByID(Sniper2_FrontEnd_InGame::GetMenuPageHash(GUIMENU_ID_PLAYERLOUDOUT));
        if (pxLoadout != NULL) {

            const Asura_GUIMenu_Root *pxActiveWidget = pxLoadout->GetActiveWidget();
            if (pxActiveWidget != NULL) {

                for (unsigned int u = 0u; u <= Sniper2_Actor_PlayerLoadoutSelector::GetNumberOfItems() + 2; u++) {

                    if (pxActiveWidget->GetNameHash() == g_uWidgetHashes[u]) {

                        s_uImagePopulationIndex = u;
                    }
                }
            }
        }

        Sniper2_Actor_PlayerLoadoutSelector::Update();
        UpdateItemNumericMinAndMaxValues();
        break;
    }
    }



    if (s_bRecievedChecpointData && !g_bUpdatedLocalCheckpointData) {

        s_uNumObjectiveToDisplay = Sniper2_Game::GetNumberOfObjectivesToDisplayInLoadingScreen();
        s_uNumCompletedObjectives = Sniper2_Game::GetNumberOfCompletedObjectivesInLoadingScreen();

        s_xStartPoints = Sniper2_Game::GetPlayerCheckpointInfo();

        if (s_xStartPoints.GetSize() > 0) {

            Sniper2_Actor_Map::InitialiseLoadingScreenPlayerPositionDots(s_xStartPoints);
        }

        g_bUpdatedLocalCheckpointData = true;
    }

    Asura_Dialogue_System::Update();

    return true;
}
// match: 0x0165BA80
bool Sniper2_FrontEnd_LoadingScreen::Cmd_OnDeInit(int iValue, bool bInterrogate, bool bHelp)
{
    if (bHelp) return true;

    switch (iValue) {

    case 0:


        break;

    case 1:


        Sniper2_Actor_Map::Shutdown();

        if (g_bLoadoutConfirmed) {

            ReleaseObjectiveInfo();
            ReleaseStartPointInfo();
        }
        break;







    }

    return true;
}
// match: 0x0165BB10
bool Sniper2_FrontEnd_LoadingScreen::Cmd_Loadout_ConfirmLoadout(bool bHelp)
{
    if (bHelp) return true;

    if (Sniper2_Game_Core::GetPlayer() != NULL && !Sniper2_Game_Core::GetPlayer()->ConfirmedLoadout()) {

        Sniper2_Game_Core::GetPlayer()->ConfirmLoadout();
        g_bCanInitLoadout = true;
        g_bLoadoutConfirmed = true;

        if (Asura_Dialogue_System::IsPlaying(s_iDialogueEventHandle)) {

            Asura_Dialogue_System::Stop(s_iDialogueEventHandle);

        } else {

            s_iDialogueEventHandle = -1;
        }
    }

    return true;
}
// match: 0x0165BC20
bool Sniper2_FrontEnd_LoadingScreen::Cmd_Loadout_ConfirmedLoadout(bool bHelp)
{
    if (bHelp) return true;

    if (Sniper2_Game_Core::GetPlayer() != NULL && Sniper2_Game_Core::GetPlayer()->ConfirmedLoadout()) {

        Asura_CommandConsole::PrintRaw(L"1");

    } else {

        Asura_CommandConsole::PrintRaw(L"0");
    }

    return true;
}
// match: 0x0165BCC0
bool Sniper2_FrontEnd_LoadingScreen::Cmd_Loadout_AllConfirmedLoadout(bool bHelp)
{
    if (bHelp) return true;

    if (Sniper2_Game_Core::HasGameStarted() || Sniper2_Settings::IsSinglePlayer()) {

        Asura_CommandConsole::PrintRaw(L"1");

    } else {

        Asura_CommandConsole::PrintRaw(L"0");
    }

    return true;
}
// match: 0x0165BD60
bool Sniper2_FrontEnd_LoadingScreen::Cmd_Loadout_DummyCommand(bool bHelp)
{
    return true;
}
// match: 0x0165BD90
bool Sniper2_FrontEnd_LoadingScreen::Cmd_Map_Render(bool bHelp)
{
    if (bHelp) return true;

    Sniper2_Actor_Map::DoRender();

    return true;
}
// match: 0x0165BDF0
bool Sniper2_FrontEnd_LoadingScreen::Cmd_Loadout_PopulateCurrentRifle(int iValue, bool bInterrogate, bool bHelp)
{
    if (bInterrogate || bHelp) return true;

    if (static_cast<unsigned int>(iValue) < Sniper2_Actor_PlayerLoadoutSelector::GetRifleCount()) {

        Asura_CommandConsole::Printf(Sniper2_Actor_PlayerLoadoutSelector::GetRifleName());

        return true;
    }

    return false;
}
// match: 0x0165BEC0
bool Sniper2_FrontEnd_LoadingScreen::Cmd_Loadout_PopulateCurrentRifleNew(int iValue, bool bInterrogate, bool bHelp)
{
    if (bInterrogate || bHelp) return true;

    if (static_cast<unsigned int>(iValue) < Sniper2_Actor_PlayerLoadoutSelector::GetRifleCount()) {

        Asura_CommandConsole::PrintRaw(Sniper2_Actor_PlayerLoadoutSelector::GetRifleNew() ? L"1" : L"0");

        return true;
    }

    return false;
}
// match: 0x0165BF70
bool Sniper2_FrontEnd_LoadingScreen::Cmd_Loadout_PopulateCurrentPistol(int iValue, bool bInterrogate, bool bHelp)
{
    if (bInterrogate || bHelp) return true;

    if (static_cast<unsigned int>(iValue) < Sniper2_Actor_PlayerLoadoutSelector::GetPistolCount()) {

        Asura_CommandConsole::Printf(Sniper2_Actor_PlayerLoadoutSelector::GetPistolName());

        return true;
    }

    return false;
}
// match: 0x0165C040
bool Sniper2_FrontEnd_LoadingScreen::Cmd_Loadout_PopulateCurrentPistolNew(int iValue, bool bInterrogate, bool bHelp)
{
    if (bInterrogate || bHelp) return true;

    if (static_cast<unsigned int>(iValue) < Sniper2_Actor_PlayerLoadoutSelector::GetPistolCount()) {

        Asura_CommandConsole::PrintRaw(Sniper2_Actor_PlayerLoadoutSelector::GetPistolNew() ? L"1" : L"0");

        return true;
    }

    return false;
}
// match: 0x0165C0F0
bool Sniper2_FrontEnd_LoadingScreen::Cmd_Loadout_PopulateCurrentSecondary(int iValue, bool bInterrogate, bool bHelp)
{
    if (bInterrogate || bHelp) return true;

    if (static_cast<unsigned int>(iValue) < Sniper2_Actor_PlayerLoadoutSelector::GetSecondaryCount()) {

        Asura_CommandConsole::Printf(Sniper2_Actor_PlayerLoadoutSelector::GetSecondaryName());

        return true;
    }

    return false;
}
// match: 0x0165C1C0
bool Sniper2_FrontEnd_LoadingScreen::Cmd_Loadout_PopulateCurrentSecondaryNew(int iValue, bool bInterrogate, bool bHelp)
{
    if (bInterrogate || bHelp) return true;

    if (static_cast<unsigned int>(iValue) < Sniper2_Actor_PlayerLoadoutSelector::GetSecondaryCount()) {

        Asura_CommandConsole::PrintRaw(Sniper2_Actor_PlayerLoadoutSelector::GetSecondaryNew() ? L"1" : L"0");

        return true;
    }

    return false;
}
// match: 0x0165C270
bool Sniper2_FrontEnd_LoadingScreen::Cmd_Loadout_PopulateRemainingItems(int iValue, bool bInterrogate, bool bHelp)
{
    if (bInterrogate || bHelp) return true;

    Asura_CommandConsole::Printf(L"%u", Sniper2_Actor_PlayerLoadoutSelector::GetRemainingItemCount());

    return true;
}
// match: 0x0165C330
bool Sniper2_FrontEnd_LoadingScreen::Cmd_Loadout_PopulateItemCount(int iValue, bool bInterrogate, bool bHelp)
{
    if (bInterrogate || bHelp) return true;

    Asura_CommandConsole::Printf(L"%u", Sniper2_Actor_PlayerLoadoutSelector::GetItemCount(iValue));

    return true;
}
// match: 0x0165C3B0
bool Sniper2_FrontEnd_LoadingScreen::Cmd_Loadout_PopulateItemName(int iValue, bool bInterrogate, bool bHelp)
{
    if (bInterrogate || bHelp) return true;

    if (static_cast<unsigned int>(iValue) < Sniper2_Actor_PlayerLoadoutSelector::GetNumberOfItems()) {

        Asura_CommandConsole::Printf(Sniper2_Actor_PlayerLoadoutSelector::GetItemName(iValue));

        return true;
    }

    return false;
}
// match: 0x0165C440
bool Sniper2_FrontEnd_LoadingScreen::Cmd_Loadout_PopulateItemNew(int iValue, bool bInterrogate, bool bHelp)
{
    if (bInterrogate || bHelp) return true;

    if (static_cast<unsigned int>(iValue) < Sniper2_Actor_PlayerLoadoutSelector::GetNumberOfItems()) {

        Asura_CommandConsole::PrintRaw(Sniper2_Actor_PlayerLoadoutSelector::GetItemNew(iValue) ? L"1" : L"0");

        return true;
    }

    return false;
}
// match: 0x0165C500
bool Sniper2_FrontEnd_LoadingScreen::Cmd_Loadout_PopulateImageBox(bool bHelp)
{
    if (!bHelp) {

        unsigned int uPopulationHash = 0u;
        switch (s_uImagePopulationIndex) {

        case 0:


            uPopulationHash = Sniper2_Actor_PlayerLoadoutSelector::GetRifleTextureHash();
            break;

        case 1:


            uPopulationHash = Sniper2_Actor_PlayerLoadoutSelector::GetSecondaryTextureHash();
            break;

        case 2:


            uPopulationHash = Sniper2_Actor_PlayerLoadoutSelector::GetPistolTextureHash();
            break;

        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:


            uPopulationHash = Sniper2_Actor_PlayerLoadoutSelector::GetItemTextureHash(s_uImagePopulationIndex - 3);
            break;
        }


        if (uPopulationHash != 0u) {

            Asura_GUIMenu_ImageDesc xImageDesc(Asura_Texture_Management::GetIndexFromHashID(uPopulationHash));
            Asura_GUIMenu_Element_Image::ImagePopulationCallback(xImageDesc);
        }
    }

    return true;
}
// match: 0x0165C7A0
bool Sniper2_FrontEnd_LoadingScreen::Cmd_Loadout_PopulateDescription(bool bHelp)
{
    if (!bHelp) {

        unsigned int uPopulationHash = 0u;
        switch (s_uImagePopulationIndex) {

        case 0:


            uPopulationHash = Sniper2_Actor_PlayerLoadoutSelector::GetRifleDescriptionHash();
            break;

        case 1:


            uPopulationHash = Sniper2_Actor_PlayerLoadoutSelector::GetSecondaryDescriptionHash();
            break;

        case 2:


            uPopulationHash = Sniper2_Actor_PlayerLoadoutSelector::GetPistolDescriptionHash();
            break;

        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:


            uPopulationHash = Sniper2_Actor_PlayerLoadoutSelector::GetItemDescriptionHash(s_uImagePopulationIndex - 3);
            break;
        }


        if (Asura_HashedLocalisedText::IsValidString(0x9372777F, uPopulationHash)) {

            Asura_CommandConsole::PrintRaw(Asura_HashedLocalisedText::GetString(0x9372777F, uPopulationHash));

        } else {

            Asura_CommandConsole::PrintRaw(L"");
        }
    }

    return true;
}
// match: 0x0165C8E0
bool Sniper2_FrontEnd_LoadingScreen::Cmd_Loadout_DisplayNumeric(int iValue, bool bInterrogate, bool bHelp)
{
    if (bInterrogate || bHelp) return true;

    Asura_CommandConsole::Printf(Sniper2_Actor_PlayerLoadoutSelector::CanSelectItem(iValue) ? L"1" : L"0");

    return true;
}
// match: 0x0165C980
bool Sniper2_FrontEnd_LoadingScreen::Cmd_Loadout_DisplayRifleBox(int iValue, bool bInterrogate, bool bHelp)
{
    if (bInterrogate || bHelp) return true;

    Asura_CommandConsole::Printf(Sniper2_Actor_PlayerLoadoutSelector::CanSelectRifles() ? L"1" : L"0");

    return true;
}
// match: 0x0165CA20
bool Sniper2_FrontEnd_LoadingScreen::Cmd_Loadout_DisplayPistolBox(int iValue, bool bInterrogate, bool bHelp)
{
    if (bInterrogate || bHelp) return true;

    Asura_CommandConsole::Printf(Sniper2_Actor_PlayerLoadoutSelector::CanSelectPistols() ? L"1" : L"0");

    return true;
}
// match: 0x0165CAC0
bool Sniper2_FrontEnd_LoadingScreen::Cmd_Loadout_DisplaySecondaryWeaponBox(int iValue, bool bInterrogate, bool bHelp)
{
    if (bInterrogate || bHelp) return true;

    Asura_CommandConsole::Printf(Sniper2_Actor_PlayerLoadoutSelector::CanSelectSecondaryWeapons() ? L"1" : L"0");

    return true;
}
// match: 0x0165CB60
bool Sniper2_FrontEnd_LoadingScreen::Cmd_Map_DisplayObjectiveNumber(unsigned int uIndex, bool bInterrogate, bool bHelp)
{
    if (bInterrogate || bHelp) return true;

    if (uIndex >= s_xObjectives.GetSize() || uIndex >= s_uNumObjectiveToDisplay) {

        Asura_CommandConsole::Printf(L"");

    } else {

        const Sniper2_LoadingScreen_ObjectiveInfo &xObjective = s_xObjectives[s_uNumObjectiveToDisplay - 1 - uIndex];

        Asura_CommandConsole::Printf(L"%u", xObjective.m_uObjectiveNumber);
    }

    return true;
}
// match: 0x0165CC30
bool Sniper2_FrontEnd_LoadingScreen::Cmd_Map_DisplayObjectiveText(unsigned int uIndex, bool bInterrogate, bool bHelp)
{
    if (bInterrogate || bHelp) return true;

    if (uIndex >= s_xObjectives.GetSize() || uIndex >= s_uNumObjectiveToDisplay) {

        Asura_CommandConsole::Printf(L"");

    } else {

        const Sniper2_LoadingScreen_ObjectiveInfo &xObjective = s_xObjectives[s_uNumObjectiveToDisplay - 1 - uIndex];

        const wchar_t *wszText = Asura_HashedLocalisedText::GetString(xObjective.m_uTextPage, xObjective.m_uTextID);
        if (wszText == NULL) {

            wszText = L"";
        }
        const unsigned int uTargetCount = xObjective.m_uTargetValue;
        if (uTargetCount != 0u) {


            Asura_CommandConsole::Printf(L"%s (0 / %u)", wszText, uTargetCount);

        } else {

            Asura_CommandConsole::Printf(L"%s", wszText);
        }
    }

    return true;
}
// match: 0x0165CD60
bool Sniper2_FrontEnd_LoadingScreen::Cmd_Map_IsObjectiveReady(unsigned int uIndex, bool bInterrogate, bool bHelp)
{
    if (!bInterrogate && !bHelp) {

        Asura_CommandConsole::Printf(s_uNumObjectiveToDisplay - 1 - uIndex >= s_uNumCompletedObjectives ? L"1" : L"0");
    }

    return true;
}
// match: 0x0165CE00
bool Sniper2_FrontEnd_LoadingScreen::Cmd_Map_IsObjectiveComplete(unsigned int uIndex, bool bInterrogate, bool bHelp)
{
    if (!bInterrogate && !bHelp) {

        Asura_CommandConsole::Printf(s_uNumObjectiveToDisplay - 1 - uIndex < s_uNumCompletedObjectives ? L"1" : L"0");
    }

    return true;
}
// match: 0x0165CEA0
bool Sniper2_FrontEnd_LoadingScreen::Cmd_Loading_PopulateHintText(bool bHelp)
{
    if (!bHelp && s_xHintList.GetCapacity() > 0) {

        unsigned int uHintHashID = s_xHintList[s_uRandomHintIndex];

        if (Asura_HashedLocalisedText::IsValidString(0x33155F, uHintHashID)) {

            Asura_CommandConsole::PrintRaw(Asura_HashedLocalisedText::GetString(0x33155F, uHintHashID));

        } else if (Asura_HashedLocalisedText::IsValidString(0x200EB5AB, uHintHashID)) {

            Asura_CommandConsole::PrintRaw(Asura_HashedLocalisedText::GetString(0x200EB5AB, uHintHashID));

        } else {

            Asura_CommandConsole::PrintRaw(L"");
        }
    }

    return true;
}
// match: 0x0165CFC0
void Sniper2_FrontEnd_LoadingScreen::ReadObjectiveInfoFromStream(Asura_Chunk_Stream &xStream, unsigned int uVersion)
{
    if (uVersion == 0u) {


        unsigned int uNumberOfObjective = 0u;
        xStream >> uNumberOfObjective;
        s_xObjectives.Reserve(uNumberOfObjective);


        xStream >> s_uNumObjectiveToDisplay;


        s_uNumCompletedObjectives = 0u;








        if (!Sniper2_Game::IsContinuingFromCheckpoint()) {


            Sniper2_Game::SetNumberOfObjectivesToDisplayInLoadingScreen(s_uNumObjectiveToDisplay);
            Sniper2_Game::SetNumberOfCompletedObjectivesInLoadingScreen(s_uNumCompletedObjectives);
        }

        for (unsigned int u = 0u; u < uNumberOfObjective; u++) {

            Sniper2_LoadingScreen_ObjectiveInfo xNewObjective;
            xStream >> xNewObjective.m_uObjectiveNumber;
            xStream >> xNewObjective.m_uTextPage;
            xStream >> xNewObjective.m_uTextID;
            xStream >> xNewObjective.m_uTargetValue;

            xNewObjective.m_uMarkerCount = 0u;


            AddObjective(xNewObjective);
        }
    }
    else if (uVersion == 1u) {


        unsigned int uNumberOfObjective = 0u;
        xStream >> uNumberOfObjective;
        s_xObjectives.Reserve(uNumberOfObjective);


        xStream >> s_uNumObjectiveToDisplay;


        s_uNumCompletedObjectives = 0u;








        if (!Sniper2_Game::IsContinuingFromCheckpoint()) {


            Sniper2_Game::SetNumberOfObjectivesToDisplayInLoadingScreen(s_uNumObjectiveToDisplay);
            Sniper2_Game::SetNumberOfCompletedObjectivesInLoadingScreen(s_uNumCompletedObjectives);
        }

        for (unsigned int u = 0u; u < uNumberOfObjective; u++) {

            Sniper2_LoadingScreen_ObjectiveInfo xNewObjective;
            xStream >> xNewObjective.m_uObjectiveNumber;
            xStream >> xNewObjective.m_uTextPage;
            xStream >> xNewObjective.m_uTextID;
            xStream >> xNewObjective.m_uTargetValue;


            unsigned int uMarkerCount = 0u;
            xStream >> uMarkerCount;
            xNewObjective.m_uMarkerCount = uMarkerCount;


            for (unsigned int uMarker = 0u; uMarker < uMarkerCount && uMarker < 8u; uMarker++) {

                xStream >> xNewObjective.m_axMarkerPositions[uMarker];
            }


            AddObjective(xNewObjective);
        }
    }
    else if (uVersion == 2u) {


        unsigned int uNumberOfObjective = 0u;
        xStream >> uNumberOfObjective;
        s_xObjectives.Reserve(uNumberOfObjective);


        xStream >> s_uNumObjectiveToDisplay;


        s_uNumCompletedObjectives = 0u;








        if (!Sniper2_Game::IsContinuingFromCheckpoint()) {


            Sniper2_Game::SetNumberOfObjectivesToDisplayInLoadingScreen(s_uNumObjectiveToDisplay);
            Sniper2_Game::SetNumberOfCompletedObjectivesInLoadingScreen(s_uNumCompletedObjectives);
        }

        for (unsigned int u = 0u; u < uNumberOfObjective; u++) {

            Sniper2_LoadingScreen_ObjectiveInfo xNewObjective;
            xStream >> xNewObjective.m_uObjectiveNumber;
            xStream >> xNewObjective.m_uTextPage;
            xStream >> xNewObjective.m_uTextID;
            xStream >> xNewObjective.m_uTargetValue;


            unsigned int uMarkerCount = 0u;
            xStream >> uMarkerCount;
            xNewObjective.m_uMarkerCount = uMarkerCount;


            for (unsigned int uMarker = 0u; uMarker < uMarkerCount && uMarker < 8u; uMarker++) {

                xStream >> xNewObjective.m_axMarkerPositions[uMarker];
            }


            AddObjective(xNewObjective);
        }


        unsigned int uNumberOfStartPositions = 0u;
        xStream >> uNumberOfStartPositions;
        if (Sniper2_Settings::IsMultiPlayer()) {

            s_xStartPoints.Reserve(uNumberOfStartPositions);

        } else {

            s_xStartPoints.Reserve(1u);
        }


        for (unsigned int u = 0u; u < uNumberOfStartPositions; u++) {

            Sniper2_LoadingScreen_StartPoint xNewStartPosition;
            xStream >> xNewStartPosition.m_xPosition;
            xStream >> xNewStartPosition.m_xAimDirection;
            unsigned int uPlayerSlot = 0u;
            xStream >> uPlayerSlot;
            xNewStartPosition.m_ePlayerSlot = static_cast<PlayerSlot>(uPlayerSlot);

            AddStartPoint(xNewStartPosition, uPlayerSlot);
        }

        Asura_Collection_Vector<Sniper2_LoadingScreen_StartPoint> &xPlayerCheckpointInfo = Sniper2_Game::GetPlayerCheckpointInfo();


        if (!Sniper2_Game::IsContinuingFromCheckpoint()) {


            if (xPlayerCheckpointInfo.GetSize() > 0) {

                xPlayerCheckpointInfo.Release();
            }

            xPlayerCheckpointInfo.Reserve(s_xStartPoints.GetSize());

            for (unsigned int u = 0u; u < s_xStartPoints.GetSize(); u++) {

                Sniper2_LoadingScreen_StartPoint xNewStartPosition(s_xStartPoints[u]);

                xPlayerCheckpointInfo.PushBack(xNewStartPosition);
            }
        }
    }
}
// match: 0x0165D9A0
void Sniper2_FrontEnd_LoadingScreen::ReleaseObjectiveInfo()
{
    s_xObjectives.Release();
}
// match: 0x0165D9F0
void Sniper2_FrontEnd_LoadingScreen::ReleaseStartPointInfo()
{
    s_xStartPoints.Release();
}

// match: 0x0165DA40
void Sniper2_FrontEnd_LoadingScreen::ReleaseHintText()
{
    s_xHintList.Release();
}
// match: 0x0165DA90
void Sniper2_FrontEnd_LoadingScreen::AddObjective(const Sniper2_LoadingScreen_ObjectiveInfo &xNewObjective)
{
    if (s_xObjectives.GetCapacity() > 0) {

        if (!s_xObjectives.GetSize()) {


            s_xObjectives.PushBack(xNewObjective);
            return;
        }

        for (unsigned int u = 0u; u < s_xObjectives.GetSize(); u++) {

            const Sniper2_LoadingScreen_ObjectiveInfo &xObjective = s_xObjectives[u];

            if (static_cast<int>(xNewObjective.m_uObjectiveNumber - xObjective.m_uObjectiveNumber) < 0) {

                s_xObjectives.InsertIndex(u, xNewObjective);
                return;
            }
        }

        s_xObjectives.PushBack(xNewObjective);
    }
}
// match: 0x0165DB90
void Sniper2_FrontEnd_LoadingScreen::AddStartPoint(const Sniper2_LoadingScreen_StartPoint &xNewStartPosition, const unsigned int uIndex)
{
    if (s_xStartPoints.GetCapacity() > 0) {


        if (uIndex < s_xStartPoints.GetCapacity()) {

            s_xStartPoints.InsertIndex(uIndex, xNewStartPosition);
        }
    }
}
// match: 0x0165DC10
void Sniper2_FrontEnd_LoadingScreen::InitialiseNumericMinAndMaxValues()
{

    Asura_GUIMenu_Root *pxRoot = Sniper2_FrontEnd_InGame::GetGUIMenuElement(LOADOUT_RIFLEBOX, GUIMENU_ID_PLAYERLOUDOUT, false, true);
    if (pxRoot != NULL && pxRoot->GetType() == Asura_GUIMenu_Root::ASURA_GUIMENU_TYPEID_WIDGET_LISTBOX) {

        Asura_GUIMenu_Widget_ListBox *pxListBox = static_cast<Asura_GUIMenu_Widget_ListBox *>(pxRoot);
        pxListBox->SetMaxAllowedEntries(Sniper2_Actor_PlayerLoadoutSelector::GetRifleCount());
    }


    pxRoot = Sniper2_FrontEnd_InGame::GetGUIMenuElement(LOADOUT_SMGBOX, GUIMENU_ID_PLAYERLOUDOUT, false, true);
    if (pxRoot != NULL && pxRoot->GetType() == Asura_GUIMenu_Root::ASURA_GUIMENU_TYPEID_WIDGET_LISTBOX) {

        Asura_GUIMenu_Widget_ListBox *pxListBox = static_cast<Asura_GUIMenu_Widget_ListBox *>(pxRoot);
        pxListBox->SetMaxAllowedEntries(Sniper2_Actor_PlayerLoadoutSelector::GetSecondaryCount());
    }


    pxRoot = Sniper2_FrontEnd_InGame::GetGUIMenuElement(LOADOUT_PISTOLBOX, GUIMENU_ID_PLAYERLOUDOUT, false, true);
    if (pxRoot != NULL && pxRoot->GetType() == Asura_GUIMenu_Root::ASURA_GUIMENU_TYPEID_WIDGET_LISTBOX) {

        Asura_GUIMenu_Widget_ListBox *pxListBox = static_cast<Asura_GUIMenu_Widget_ListBox *>(pxRoot);
        pxListBox->SetMaxAllowedEntries(Sniper2_Actor_PlayerLoadoutSelector::GetPistolCount());
    }


    UpdateNumericMinAndMaxValues();
}
// match: 0x0165DD50
void Sniper2_FrontEnd_LoadingScreen::UpdateItemNumericMinAndMaxValues()
{
    if (Sniper2_Actor_PlayerLoadoutSelector::HasRemainingItemCountChanged()) {

        UpdateNumericMinAndMaxValues();
    }
}
// match: 0x0165DE00
void Sniper2_FrontEnd_LoadingScreen::UpdateNumericMinAndMaxValues()
{


    const STORED_WIDGETS auItemNumerics[6] = {
        LOADOUT_ITEM_NUMERIC_1,
        LOADOUT_ITEM_NUMERIC_2,
        LOADOUT_ITEM_NUMERIC_3,
        LOADOUT_ITEM_NUMERIC_4,
        LOADOUT_ITEM_NUMERIC_5,
        LOADOUT_ITEM_NUMERIC_6,
    };

    for (unsigned int u = 0u; u < Sniper2_Actor_PlayerLoadoutSelector::GetNumberOfItems(); u++) {

        const Asura_Blueprint *const pxItemBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(0x2D6282F8, Sniper2_Actor_PlayerLoadoutSelector::GetItemOverride(u));
        if (pxItemBlueprint != NULL) {

            float fMaxQuantity = pxItemBlueprint->GetParameterAsFloat(0x28B065EF, 1.0f);
            float fMaxAllowedByLoadout = static_cast<float>(Sniper2_Actor_PlayerLoadoutSelector::GetItemCount(u + 1) + Sniper2_Actor_PlayerLoadoutSelector::GetRemainingItemCount());
            if (fMaxQuantity > fMaxAllowedByLoadout) {

                fMaxQuantity = fMaxAllowedByLoadout;
            }

            Asura_GUIMenu_Root *pxRoot = Sniper2_FrontEnd_InGame::GetGUIMenuElement(auItemNumerics[u], GUIMENU_ID_PLAYERLOUDOUT, false, true);
            if (pxRoot != NULL && pxRoot->GetType() == Asura_GUIMenu_Root::ASURA_GUIMENU_TYPEID_WIDGET_NUMERIC) {

                Asura_GUIMenu_Widget_Numeric *pxNumeric = static_cast<Asura_GUIMenu_Widget_Numeric *>(pxRoot);
                pxNumeric->SetMaximumValue(fMaxQuantity);
            }
        }
    }
}
