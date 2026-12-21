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
// Sniper2_FrontEnd_LoadingScreen::AddConsoleCmds
void Sniper2_FrontEnd_LoadingScreen::AddConsoleCmds()
{
    Asura_CommandConsole::AddCmd(L"Frontend.LoadingScreen.OnInit", Sniper2_FrontEnd_LoadingScreen::Cmd_OnInit);
    Asura_CommandConsole::AddCmd(L"Frontend.LoadingScreen.OnUpdate", Sniper2_FrontEnd_LoadingScreen::Cmd_OnUpdate);
    Asura_CommandConsole::AddCmd(L"Frontend.LoadingScreen.OnDeInit", Sniper2_FrontEnd_LoadingScreen::Cmd_OnDeInit);

    Asura_CommandConsole::AddCmd(L"Frontend.LoadingScreen.PopulateHintText", Sniper2_FrontEnd_LoadingScreen::Cmd_Loading_PopulateHintText);

    Asura_CommandConsole::AddCmd(L"Frontend.LoadingScreen.Loadout.ConfirmLoadout", Sniper2_FrontEnd_LoadingScreen::Cmd_Loadout_ConfirmLoadout);
    Asura_CommandConsole::AddCmd(L"Frontend.LoadingScreen.Loadout.ConfirmedLoadout", Sniper2_FrontEnd_LoadingScreen::Cmd_Loadout_ConfirmedLoadout);
    Asura_CommandConsole::AddCmd(L"Frontend.LoadingScreen.Loadout.AllConfirmedLoadout", Sniper2_FrontEnd_LoadingScreen::Cmd_Loadout_AllConfirmedLoadout);
    Asura_CommandConsole::AddCmd(L"Frontend.LoadingScreen.Loadout.DummyCommand", Sniper2_FrontEnd_LoadingScreen::Cmd_Loadout_DummyCommand);

    Asura_CommandConsole::AddCmd(L"Frontend.LoadingScreen.Loadout.PopulateRifle", Sniper2_FrontEnd_LoadingScreen::Cmd_Loadout_PopulateCurrentRifle);
    Asura_CommandConsole::AddCmd(L"Frontend.LoadingScreen.Loadout.PopulateRifleIsNew", Sniper2_FrontEnd_LoadingScreen::Cmd_Loadout_PopulateCurrentRifleNew);
    Asura_CommandConsole::AddCmd(L"Frontend.LoadingScreen.Loadout.PopulatePistol", Sniper2_FrontEnd_LoadingScreen::Cmd_Loadout_PopulateCurrentPistol);
    Asura_CommandConsole::AddCmd(L"Frontend.LoadingScreen.Loadout.PopulatePistolIsNew", Sniper2_FrontEnd_LoadingScreen::Cmd_Loadout_PopulateCurrentPistolNew);
    Asura_CommandConsole::AddCmd(L"Frontend.LoadingScreen.Loadout.PopulateScondary", Sniper2_FrontEnd_LoadingScreen::Cmd_Loadout_PopulateCurrentSecondary);
    Asura_CommandConsole::AddCmd(L"Frontend.LoadingScreen.Loadout.PopulateSecondaryIsNew", Sniper2_FrontEnd_LoadingScreen::Cmd_Loadout_PopulateCurrentSecondaryNew);
    Asura_CommandConsole::AddCmd(L"Frontend.LoadingScreen.Loadout.PopulateRemaingItemCount", Sniper2_FrontEnd_LoadingScreen::Cmd_Loadout_PopulateRemainingItems);
    Asura_CommandConsole::AddCmd(L"Frontend.LoadingScreen.Loadout.PopulateItemCount", Sniper2_FrontEnd_LoadingScreen::Cmd_Loadout_PopulateItemCount);
    Asura_CommandConsole::AddCmd(L"Frontend.LoadingScreen.Loadout.PopulateItemName", Sniper2_FrontEnd_LoadingScreen::Cmd_Loadout_PopulateItemName);
    Asura_CommandConsole::AddCmd(L"Frontend.LoadingScreen.Loadout.PopulateItemIsNew", Sniper2_FrontEnd_LoadingScreen::Cmd_Loadout_PopulateItemNew);
    Asura_CommandConsole::AddCmd(L"Frontend.LoadingScreen.Loadout.PopulateDisplayImage", Sniper2_FrontEnd_LoadingScreen::Cmd_Loadout_PopulateImageBox);
    Asura_CommandConsole::AddCmd(L"Frontend.LoadingScreen.Loadout.PopulateDescription", Sniper2_FrontEnd_LoadingScreen::Cmd_Loadout_PopulateDescription);

    Asura_CommandConsole::AddCmd(L"Frontend.LoadingScreen.Loadout.DisplayItemNumeric", Sniper2_FrontEnd_LoadingScreen::Cmd_Loadout_DisplayNumeric);
    Asura_CommandConsole::AddCmd(L"Frontend.LoadingScreen.Loadout.DisplayRifleBox", Sniper2_FrontEnd_LoadingScreen::Cmd_Loadout_DisplayRifleBox);
    Asura_CommandConsole::AddCmd(L"Frontend.LoadingScreen.Loadout.DisplayPistolBox", Sniper2_FrontEnd_LoadingScreen::Cmd_Loadout_DisplayPistolBox);
    Asura_CommandConsole::AddCmd(L"Frontend.LoadingScreen.Loadout.DisplaySMGBox", Sniper2_FrontEnd_LoadingScreen::Cmd_Loadout_DisplaySecondaryWeaponBox);

    Asura_CommandConsole::AddCmd(L"Frontend.LoadingScreen.Map.DisplayObjectiveNumber", Sniper2_FrontEnd_LoadingScreen::Cmd_Map_DisplayObjectiveNumber);
    Asura_CommandConsole::AddCmd(L"Frontend.LoadingScreen.Map.DisplayObjectiveText", Sniper2_FrontEnd_LoadingScreen::Cmd_Map_DisplayObjectiveText);
    Asura_CommandConsole::AddCmd(L"Frontend.LoadingScreen.Map.IsObjectiveReady", Sniper2_FrontEnd_LoadingScreen::Cmd_Map_IsObjectiveReady);
    Asura_CommandConsole::AddCmd(L"Frontend.LoadingScreen.Map.IsObjectiveComplete", Sniper2_FrontEnd_LoadingScreen::Cmd_Map_IsObjectiveComplete);
    Asura_CommandConsole::AddCmd(L"Frontend.LoadingScreen.Map.Render", Sniper2_FrontEnd_LoadingScreen::Cmd_Map_Render);
}
// pdbx: overlap: the first line entry of Sniper2_FrontEnd_LoadingScreen::AddConsoleVars is line 116, but line 113 is the first free one
// match: 0x0165B1B0
// Sniper2_FrontEnd_LoadingScreen::AddConsoleVars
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
} // pdbx: the closing brace's line entry is line 127
// pdbx: overlap: the first line entry of Sniper2_FrontEnd_LoadingScreen::Cmd_OnInit is line 130, but line 128 is the first free one
// match: 0x0165B300
// Sniper2_FrontEnd_LoadingScreen::Cmd_OnInit
bool Sniper2_FrontEnd_LoadingScreen::Cmd_OnInit(int iValue, bool bInterrogate, bool bHelp)
{
    const Asura_Blueprint *pxTacticalDiff;
    unsigned int uHintsBPHash;
    const Asura_Blueprint *pxHints;
    unsigned int uHintHashID;
    unsigned int uLoopCounter;
    unsigned int uMapTextureHash;
    unsigned int uBriefingTextHash;
    unsigned int uBriefingTextPage;
    unsigned int uDialogueEventHash;
    const Asura_Blueprint *pxLevel;
    Asura_GUIMenu_Root *pxRoot;
    Asura_GUIMenu_Element_Text *pxBriefingText;
    unsigned int uBriefingImages;
    Asura_GUIMenu_Element_Image *pxBriefingImage;
    const Asura_Dialogue_Event *pxEvent;
    if (bHelp) return true;
    if (g_bCanInitLoadout) {
        Sniper2_Actor_PlayerLoadoutSelector::Initialise();
        Sniper2_FrontEnd_LoadingScreen::InitialiseNumericMinAndMaxValues();
        g_bCanInitLoadout = false;
        g_bLoadoutConfirmed = false;
        pxTacticalDiff = Sniper2_Settings::GetDifficultyBPTactical();
        if (pxTacticalDiff != NULL) {
            uHintsBPHash = pxTacticalDiff->GetParameterAsHash(0x72A9EAC0, 0u);
            pxHints = Asura_Blueprint_System::GetBlueprintByHashID(0x54A17710, uHintsBPHash);
            if (pxHints != NULL) {
                pxHints->EnumerateParamsIntoCollection<unsigned int>("Hint", 2u, Sniper2_FrontEnd_LoadingScreen::s_xHintList);
            }
            if (Sniper2_FrontEnd_LoadingScreen::s_xHintList.GetCapacity() > 0) {
                uHintHashID = 0u;
                uLoopCounter = 0u;
                do {
                    Sniper2_FrontEnd_LoadingScreen::s_uRandomHintIndex = Asura_Random::GetIntU(0u, Sniper2_FrontEnd_LoadingScreen::s_xHintList.GetCapacity() - 1);
                    uHintHashID = Sniper2_FrontEnd_LoadingScreen::s_xHintList[Sniper2_FrontEnd_LoadingScreen::s_uRandomHintIndex];
                    uLoopCounter = uLoopCounter + 1;
                } while (!Asura_HashedLocalisedText::IsValidString(0x33155F, uHintHashID) && !Asura_HashedLocalisedText::IsValidString(0x200EB5AB, uHintHashID) && uLoopCounter < Sniper2_FrontEnd_LoadingScreen::s_xHintList.GetCapacity());
            }
        }
    }
    switch (iValue) {
    case 0:
            uMapTextureHash = Sniper2_Settings::GetBaseMissionHashID();
            uBriefingTextHash = 0u;
            uBriefingTextPage = 0u;
            uDialogueEventHash = 0u;
            pxLevel = Asura_Blueprint_System::GetBlueprintByHashID(0x85253153, uMapTextureHash);
            if (pxLevel != NULL) {
                uBriefingTextHash = pxLevel->GetParameterAsHash(0x84F34869, 0u);
                uBriefingTextPage = pxLevel->GetParameterAsHash(0x84F165CB, 0u);
                uDialogueEventHash = pxLevel->GetParameterAsHash(0xFDE0DF14, 0u);
            }
            pxRoot = Sniper2_FrontEnd_InGame::GetGUIMenuElement(BRIEFING_TEXT, 10u, false, true);
            if (pxRoot != NULL && pxRoot->GetType() == 1002) {
                pxBriefingText = static_cast<Asura_GUIMenu_Element_Text *>(pxRoot);
                pxBriefingText->SetTextID(uBriefingTextHash);
                pxBriefingText->SetTextPageHash(uBriefingTextPage);
            }
            uBriefingImages = Sniper2_Settings::GetLevelBriefingImageHashID();
            pxRoot = Sniper2_FrontEnd_InGame::GetGUIMenuElement(BRIEFING_SCREEN_IMAGES, 10u, false, true);
            if (pxRoot != NULL && pxRoot->GetType() == 1001) {
                pxBriefingImage = static_cast<Asura_GUIMenu_Element_Image *>(pxRoot);
                pxBriefingImage->SetTexture(Asura_Texture_Management::GetIndexFromHashID(uBriefingImages));
            }

            if (uDialogueEventHash != 0u) {
                pxEvent = Asura_Dialogue_System::FindEvent(uDialogueEventHash);
                if (pxEvent != NULL && !Asura_Dialogue_System::IsPlaying(Sniper2_FrontEnd_LoadingScreen::s_iDialogueEventHandle) && Sniper2_FrontEnd_LoadingScreen::s_iDialogueEventHandle == -1) {
                    Asura_Dialogue_System::PlayEvent(pxEvent, 999u, &Sniper2_FrontEnd_LoadingScreen::s_iDialogueEventHandle);
                }
            }
        break;
    case 1:
            Sniper2_Actor_Map::DoInitialise();
            Sniper2_Actor_Map::SetMenuPageID(GUIMENU_ID_MAP_LOADING);


            if (Sniper2_FrontEnd_LoadingScreen::s_xObjectives.GetSize() > 0) {

                Sniper2_Actor_Map::InitialiseLoadingScreenObjectiveDots(Sniper2_FrontEnd_LoadingScreen::s_xObjectives[Sniper2_FrontEnd_LoadingScreen::s_uNumObjectiveToDisplay - 1]);
            }


            if (Sniper2_FrontEnd_LoadingScreen::s_xStartPoints.GetSize() > 0) {

                Sniper2_Actor_Map::InitialiseLoadingScreenPlayerPositionDots(Sniper2_FrontEnd_LoadingScreen::s_xStartPoints);
            }
        break;










    }
    return true;
} // pdbx: the closing brace's line entry is line 254
























// match: 0x0165B7B0
// Sniper2_FrontEnd_LoadingScreen::Cmd_OnUpdate
bool Sniper2_FrontEnd_LoadingScreen::Cmd_OnUpdate(int iValue, bool bInterrogate, bool bHelp)
{
    const Asura_GUIMenu_Menu_Page *pxLoadout;
    const Asura_GUIMenu_Root *pxActiveWidget;
    unsigned int u;
    if (bHelp) return true;
    switch (iValue) {
    case 0:
        break;
    case 1:
        break;
    case 2:
        pxLoadout = Asura_GUIMenu_System::GetMenuPageByID(Sniper2_FrontEnd_InGame::GetMenuPageHash(GUIMENU_ID_PLAYERLOUDOUT));
        if (pxLoadout != NULL) {

            pxActiveWidget = pxLoadout->GetActiveWidget();
            if (pxActiveWidget != NULL) {

                u = 0u;
                for (; u <= Sniper2_Actor_PlayerLoadoutSelector::GetNumberOfItems() + 2; u = u + 1) {
                    if (pxActiveWidget->GetNameHash() == g_uWidgetHashes[u]) {

                        Sniper2_FrontEnd_LoadingScreen::s_uImagePopulationIndex = u;
                    }
                }
            }
        }

        Sniper2_Actor_PlayerLoadoutSelector::Update();
        Sniper2_FrontEnd_LoadingScreen::UpdateItemNumericMinAndMaxValues();
        break;
    }





    if (Sniper2_FrontEnd_LoadingScreen::s_bRecievedChecpointData && !g_bUpdatedLocalCheckpointData) {

        Sniper2_FrontEnd_LoadingScreen::s_uNumObjectiveToDisplay = Sniper2_Game::GetNumberOfObjectivesToDisplayInLoadingScreen();
        Sniper2_FrontEnd_LoadingScreen::s_uNumCompletedObjectives = Sniper2_Game::GetNumberOfCompletedObjectivesInLoadingScreen();

        Sniper2_FrontEnd_LoadingScreen::s_xStartPoints = Sniper2_Game::GetPlayerCheckpointInfo();

        if (Sniper2_FrontEnd_LoadingScreen::s_xStartPoints.GetSize() > 0) {

            Sniper2_Actor_Map::InitialiseLoadingScreenPlayerPositionDots(Sniper2_FrontEnd_LoadingScreen::s_xStartPoints);
        }

        g_bUpdatedLocalCheckpointData = true;
    }

    Asura_Dialogue_System::Update();

    return true;
}




// pdbx: overlap: the first line entry of Sniper2_FrontEnd_LoadingScreen::Cmd_OnDeInit is line 322, but line 319 is the first free one
// match: 0x0165BA80
// Sniper2_FrontEnd_LoadingScreen::Cmd_OnDeInit
bool Sniper2_FrontEnd_LoadingScreen::Cmd_OnDeInit(int iValue, bool bInterrogate, bool bHelp)
{
    if (bHelp) return true;
    switch (iValue) {
    case 0:
        break;
    case 1:
        Sniper2_Actor_Map::Shutdown();

        if (g_bLoadoutConfirmed) {

            Sniper2_FrontEnd_LoadingScreen::ReleaseObjectiveInfo();
            Sniper2_FrontEnd_LoadingScreen::ReleaseStartPointInfo();
        }
        break;
    }










    return true;
}



// pdbx: overlap: the first line entry of Sniper2_FrontEnd_LoadingScreen::Cmd_Loadout_ConfirmLoadout is line 356, but line 353 is the first free one
// match: 0x0165BB10
// Sniper2_FrontEnd_LoadingScreen::Cmd_Loadout_ConfirmLoadout
bool Sniper2_FrontEnd_LoadingScreen::Cmd_Loadout_ConfirmLoadout(bool bHelp)
{
    if (bHelp) {
        return true;
    }
    if (Sniper2_Game_Core::GetPlayer()) {
        Sniper2_Game_Core::GetPlayer();
        if (!Sniper2_Player::ConfirmedLoadout()) {
            Sniper2_Game_Core::GetPlayer();
            Sniper2_Player::ConfirmLoadout();
            g_bCanInitLoadout = true;
            g_bLoadoutConfirmed = true;
            if (Asura_Dialogue_System::IsPlaying(Sniper2_FrontEnd_LoadingScreen::s_iDialogueEventHandle)) {
                Asura_Dialogue_System::Stop(Sniper2_FrontEnd_LoadingScreen::s_iDialogueEventHandle);
            } else {
                Sniper2_FrontEnd_LoadingScreen::s_iDialogueEventHandle = -1;
            }
        }
    }
    return true;
} // pdbx: the closing brace's line entry is line 376
// pdbx: overlap: the first line entry of Sniper2_FrontEnd_LoadingScreen::Cmd_Loadout_ConfirmedLoadout is line 379, but line 377 is the first free one
// match: 0x0165BC20
// Sniper2_FrontEnd_LoadingScreen::Cmd_Loadout_ConfirmedLoadout
bool Sniper2_FrontEnd_LoadingScreen::Cmd_Loadout_ConfirmedLoadout(bool bHelp)
{
    if (bHelp) return true;
    if (Sniper2_Game_Core::GetPlayer() != NULL && Sniper2_Game_Core::GetPlayer()->ConfirmedLoadout()) {
        Asura_CommandConsole::PrintRaw(L"1");
    } else {
        Asura_CommandConsole::PrintRaw(L"0");
    }
    return true;
} // pdbx: the closing brace's line entry is line 392


// pdbx: overlap: the first line entry of Sniper2_FrontEnd_LoadingScreen::Cmd_Loadout_AllConfirmedLoadout is line 395, but line 395 is the first free one
// match: 0x0165BCC0
// Sniper2_FrontEnd_LoadingScreen::Cmd_Loadout_AllConfirmedLoadout
bool Sniper2_FrontEnd_LoadingScreen::Cmd_Loadout_AllConfirmedLoadout(bool bHelp)
{
    if (bHelp) return true;
    if (Sniper2_Game_Core::HasGameStarted() || Sniper2_Settings::IsSinglePlayer()) {
        Asura_CommandConsole::PrintRaw(L"1");
    } else {
        Asura_CommandConsole::PrintRaw(L"0");
    }
    return true;
} // pdbx: the closing brace's line entry is line 408



// pdbx: overlap: the first line entry of Sniper2_FrontEnd_LoadingScreen::Cmd_Loadout_DummyCommand is line 411, but line 412 is the first free one
// match: 0x0165BD60
// Sniper2_FrontEnd_LoadingScreen::Cmd_Loadout_DummyCommand
bool Sniper2_FrontEnd_LoadingScreen::Cmd_Loadout_DummyCommand(bool bHelp)
{
    return true;
} // pdbx: the closing brace's line entry is line 413
// pdbx: overlap: the first line entry of Sniper2_FrontEnd_LoadingScreen::Cmd_Map_Render is line 416, but line 419 is the first free one
// match: 0x0165BD90
// Sniper2_FrontEnd_LoadingScreen::Cmd_Map_Render
bool Sniper2_FrontEnd_LoadingScreen::Cmd_Map_Render(bool bHelp)
{
    if (bHelp) {
        return true;
    }
    Sniper2_Actor_Map::DoRender();
    return true;
} // pdbx: the closing brace's line entry is line 422
// pdbx: overlap: the first line entry of Sniper2_FrontEnd_LoadingScreen::Cmd_Loadout_PopulateCurrentRifle is line 425, but line 430 is the first free one
// match: 0x0165BDF0
// Sniper2_FrontEnd_LoadingScreen::Cmd_Loadout_PopulateCurrentRifle
bool Sniper2_FrontEnd_LoadingScreen::Cmd_Loadout_PopulateCurrentRifle(int iValue, bool bInterrogate, bool bHelp)
{
    if (bInterrogate || bHelp) return true;
    if (static_cast<unsigned int>(iValue) < Sniper2_Actor_PlayerLoadoutSelector::GetRifleCount()) {
        Asura_CommandConsole::Printf(Sniper2_Actor_PlayerLoadoutSelector::GetRifleName());
        return true;
    }
    return false;
} // pdbx: the closing brace's line entry is line 436
// pdbx: overlap: the first line entry of Sniper2_FrontEnd_LoadingScreen::Cmd_Loadout_PopulateCurrentRifleNew is line 439, but line 446 is the first free one
// match: 0x0165BEC0
// Sniper2_FrontEnd_LoadingScreen::Cmd_Loadout_PopulateCurrentRifleNew
bool Sniper2_FrontEnd_LoadingScreen::Cmd_Loadout_PopulateCurrentRifleNew(int iValue, bool bInterrogate, bool bHelp)
{
    if (bInterrogate || bHelp) return true;
    if (static_cast<unsigned int>(iValue) < Sniper2_Actor_PlayerLoadoutSelector::GetRifleCount()) {
        Asura_CommandConsole::PrintRaw(Sniper2_Actor_PlayerLoadoutSelector::GetRifleNew() ? L"1" : L"0");
        return true;
    }
    return false;
} // pdbx: the closing brace's line entry is line 450
// pdbx: overlap: the first line entry of Sniper2_FrontEnd_LoadingScreen::Cmd_Loadout_PopulateCurrentPistol is line 453, but line 462 is the first free one
// match: 0x0165BF70
// Sniper2_FrontEnd_LoadingScreen::Cmd_Loadout_PopulateCurrentPistol
bool Sniper2_FrontEnd_LoadingScreen::Cmd_Loadout_PopulateCurrentPistol(int iValue, bool bInterrogate, bool bHelp)
{
    if (bInterrogate || bHelp) return true;
    if (static_cast<unsigned int>(iValue) < Sniper2_Actor_PlayerLoadoutSelector::GetPistolCount()) {
        Asura_CommandConsole::Printf(Sniper2_Actor_PlayerLoadoutSelector::GetPistolName());
        return true;
    }
    return false;
} // pdbx: the closing brace's line entry is line 464


// pdbx: overlap: the first line entry of Sniper2_FrontEnd_LoadingScreen::Cmd_Loadout_PopulateCurrentPistolNew is line 467, but line 478 is the first free one
// match: 0x0165C040
// Sniper2_FrontEnd_LoadingScreen::Cmd_Loadout_PopulateCurrentPistolNew
bool Sniper2_FrontEnd_LoadingScreen::Cmd_Loadout_PopulateCurrentPistolNew(int iValue, bool bInterrogate, bool bHelp)
{
    if (bInterrogate || bHelp) return true;
    if (static_cast<unsigned int>(iValue) < Sniper2_Actor_PlayerLoadoutSelector::GetPistolCount()) {
        Asura_CommandConsole::PrintRaw(Sniper2_Actor_PlayerLoadoutSelector::GetPistolNew() ? L"1" : L"0");
        return true;
    }
    return false;
} // pdbx: the closing brace's line entry is line 478


// pdbx: overlap: the first line entry of Sniper2_FrontEnd_LoadingScreen::Cmd_Loadout_PopulateCurrentSecondary is line 481, but line 494 is the first free one
// match: 0x0165C0F0
// Sniper2_FrontEnd_LoadingScreen::Cmd_Loadout_PopulateCurrentSecondary
bool Sniper2_FrontEnd_LoadingScreen::Cmd_Loadout_PopulateCurrentSecondary(int iValue, bool bInterrogate, bool bHelp)
{
    if (bInterrogate || bHelp) return true;
    if (static_cast<unsigned int>(iValue) < Sniper2_Actor_PlayerLoadoutSelector::GetSecondaryCount()) {
        Asura_CommandConsole::Printf(Sniper2_Actor_PlayerLoadoutSelector::GetSecondaryName());
        return true;
    }
    return false;
} // pdbx: the closing brace's line entry is line 492


// pdbx: overlap: the first line entry of Sniper2_FrontEnd_LoadingScreen::Cmd_Loadout_PopulateCurrentSecondaryNew is line 495, but line 510 is the first free one
// match: 0x0165C1C0
// Sniper2_FrontEnd_LoadingScreen::Cmd_Loadout_PopulateCurrentSecondaryNew
bool Sniper2_FrontEnd_LoadingScreen::Cmd_Loadout_PopulateCurrentSecondaryNew(int iValue, bool bInterrogate, bool bHelp)
{
    if (bInterrogate || bHelp) return true;
    if (static_cast<unsigned int>(iValue) < Sniper2_Actor_PlayerLoadoutSelector::GetSecondaryCount()) {
        Asura_CommandConsole::PrintRaw(Sniper2_Actor_PlayerLoadoutSelector::GetSecondaryNew() ? L"1" : L"0");
        return true;
    }
    return false;
} // pdbx: the closing brace's line entry is line 506


// pdbx: overlap: the first line entry of Sniper2_FrontEnd_LoadingScreen::Cmd_Loadout_PopulateRemainingItems is line 509, but line 526 is the first free one
// match: 0x0165C270
// Sniper2_FrontEnd_LoadingScreen::Cmd_Loadout_PopulateRemainingItems
bool Sniper2_FrontEnd_LoadingScreen::Cmd_Loadout_PopulateRemainingItems(int iValue, bool bInterrogate, bool bHelp)
{
    if (bInterrogate || bHelp) return true;
    Asura_CommandConsole::Printf(L"%u", Sniper2_Actor_PlayerLoadoutSelector::GetRemainingItemCount());
    return true;
} // pdbx: the closing brace's line entry is line 515
// pdbx: overlap: the first line entry of Sniper2_FrontEnd_LoadingScreen::Cmd_Loadout_PopulateItemCount is line 518, but line 539 is the first free one
// match: 0x0165C330
// Sniper2_FrontEnd_LoadingScreen::Cmd_Loadout_PopulateItemCount
bool Sniper2_FrontEnd_LoadingScreen::Cmd_Loadout_PopulateItemCount(int iValue, bool bInterrogate, bool bHelp)
{
    if (bInterrogate || bHelp) return true;
    Asura_CommandConsole::Printf(L"%u", Sniper2_Actor_PlayerLoadoutSelector::GetItemCount(iValue));
    return true;
} // pdbx: the closing brace's line entry is line 524
// pdbx: overlap: the first line entry of Sniper2_FrontEnd_LoadingScreen::Cmd_Loadout_PopulateItemName is line 527, but line 552 is the first free one
// match: 0x0165C3B0
// Sniper2_FrontEnd_LoadingScreen::Cmd_Loadout_PopulateItemName
bool Sniper2_FrontEnd_LoadingScreen::Cmd_Loadout_PopulateItemName(int iValue, bool bInterrogate, bool bHelp)
{
    if (bInterrogate || bHelp) return true;
    if (static_cast<unsigned int>(iValue) < Sniper2_Actor_PlayerLoadoutSelector::GetNumberOfItems()) {
        Asura_CommandConsole::Printf(Sniper2_Actor_PlayerLoadoutSelector::GetItemName(iValue));
        return true;
    }
    return false;
} // pdbx: the closing brace's line entry is line 538


// pdbx: overlap: the first line entry of Sniper2_FrontEnd_LoadingScreen::Cmd_Loadout_PopulateItemNew is line 541, but line 568 is the first free one
// match: 0x0165C440
// Sniper2_FrontEnd_LoadingScreen::Cmd_Loadout_PopulateItemNew
bool Sniper2_FrontEnd_LoadingScreen::Cmd_Loadout_PopulateItemNew(int iValue, bool bInterrogate, bool bHelp)
{
    if (bInterrogate || bHelp) return true;
    if (static_cast<unsigned int>(iValue) < Sniper2_Actor_PlayerLoadoutSelector::GetNumberOfItems()) {
        Asura_CommandConsole::PrintRaw(Sniper2_Actor_PlayerLoadoutSelector::GetItemNew(iValue) ? L"1" : L"0");
        return true;
    }
    return false;
} // pdbx: the closing brace's line entry is line 552


// pdbx: overlap: the first line entry of Sniper2_FrontEnd_LoadingScreen::Cmd_Loadout_PopulateImageBox is line 555, but line 584 is the first free one
// match: 0x0165C500
// Sniper2_FrontEnd_LoadingScreen::Cmd_Loadout_PopulateImageBox
bool Sniper2_FrontEnd_LoadingScreen::Cmd_Loadout_PopulateImageBox(bool bHelp)
{
    unsigned int uPopulationHash;
    if (!bHelp) {
        uPopulationHash = 0u;
        switch (Sniper2_FrontEnd_LoadingScreen::s_uImagePopulationIndex) {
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
            uPopulationHash = Sniper2_Actor_PlayerLoadoutSelector::GetItemTextureHash(Sniper2_FrontEnd_LoadingScreen::s_uImagePopulationIndex - 3);
            break;
        }
        if (uPopulationHash != 0u) {
            Asura_GUIMenu_ImageDesc xImageDesc(Asura_Texture_Management::GetIndexFromHashID(uPopulationHash));
            Asura_GUIMenu_Element_Image::ImagePopulationCallback(xImageDesc);
        }
    }
    return true;
} // pdbx: the closing brace's line entry is line 600














// pdbx: overlap: the first line entry of Sniper2_FrontEnd_LoadingScreen::Cmd_Loadout_PopulateDescription is line 603, but line 610 is the first free one
// match: 0x0165C7A0
// Sniper2_FrontEnd_LoadingScreen::Cmd_Loadout_PopulateDescription
bool Sniper2_FrontEnd_LoadingScreen::Cmd_Loadout_PopulateDescription(bool bHelp)
{
    unsigned int uPopulationHash;
    if (!bHelp) {
        uPopulationHash = 0u;
        switch (Sniper2_FrontEnd_LoadingScreen::s_uImagePopulationIndex) {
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
            uPopulationHash = Sniper2_Actor_PlayerLoadoutSelector::GetItemDescriptionHash(Sniper2_FrontEnd_LoadingScreen::s_uImagePopulationIndex - 3);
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









// pdbx: overlap: the first line entry of Sniper2_FrontEnd_LoadingScreen::Cmd_Loadout_DisplayNumeric is line 654, but line 651 is the first free one
// match: 0x0165C8E0
// Sniper2_FrontEnd_LoadingScreen::Cmd_Loadout_DisplayNumeric
bool Sniper2_FrontEnd_LoadingScreen::Cmd_Loadout_DisplayNumeric(int iValue, bool bInterrogate, bool bHelp)
{
    if (bInterrogate || bHelp) return true;
    Asura_CommandConsole::Printf(Sniper2_Actor_PlayerLoadoutSelector::CanSelectItem(iValue) ? L"1" : L"0");
    return true;
} // pdbx: the closing brace's line entry is line 660
// pdbx: overlap: the first line entry of Sniper2_FrontEnd_LoadingScreen::Cmd_Loadout_DisplayRifleBox is line 663, but line 664 is the first free one
// match: 0x0165C980
// Sniper2_FrontEnd_LoadingScreen::Cmd_Loadout_DisplayRifleBox
bool Sniper2_FrontEnd_LoadingScreen::Cmd_Loadout_DisplayRifleBox(int iValue, bool bInterrogate, bool bHelp)
{
    if (bInterrogate || bHelp) return true;
    Asura_CommandConsole::Printf(Sniper2_Actor_PlayerLoadoutSelector::CanSelectRifles() ? L"1" : L"0");
    return true;
} // pdbx: the closing brace's line entry is line 669
// pdbx: overlap: the first line entry of Sniper2_FrontEnd_LoadingScreen::Cmd_Loadout_DisplayPistolBox is line 672, but line 677 is the first free one
// match: 0x0165CA20
// Sniper2_FrontEnd_LoadingScreen::Cmd_Loadout_DisplayPistolBox
bool Sniper2_FrontEnd_LoadingScreen::Cmd_Loadout_DisplayPistolBox(int iValue, bool bInterrogate, bool bHelp)
{
    if (bInterrogate || bHelp) return true;
    Asura_CommandConsole::Printf(Sniper2_Actor_PlayerLoadoutSelector::CanSelectPistols() ? L"1" : L"0");
    return true;
} // pdbx: the closing brace's line entry is line 678
// pdbx: overlap: the first line entry of Sniper2_FrontEnd_LoadingScreen::Cmd_Loadout_DisplaySecondaryWeaponBox is line 681, but line 690 is the first free one
// match: 0x0165CAC0
// Sniper2_FrontEnd_LoadingScreen::Cmd_Loadout_DisplaySecondaryWeaponBox
bool Sniper2_FrontEnd_LoadingScreen::Cmd_Loadout_DisplaySecondaryWeaponBox(int iValue, bool bInterrogate, bool bHelp)
{
    if (bInterrogate || bHelp) return true;
    Asura_CommandConsole::Printf(Sniper2_Actor_PlayerLoadoutSelector::CanSelectSecondaryWeapons() ? L"1" : L"0");
    return true;
} // pdbx: the closing brace's line entry is line 687
// pdbx: overlap: the first line entry of Sniper2_FrontEnd_LoadingScreen::Cmd_Map_DisplayObjectiveNumber is line 690, but line 703 is the first free one
// match: 0x0165CB60
// Sniper2_FrontEnd_LoadingScreen::Cmd_Map_DisplayObjectiveNumber
bool Sniper2_FrontEnd_LoadingScreen::Cmd_Map_DisplayObjectiveNumber(unsigned int uIndex, bool bInterrogate, bool bHelp)
{
    if (bInterrogate || bHelp) return true;
    if (uIndex >= Sniper2_FrontEnd_LoadingScreen::s_xObjectives.GetSize() || uIndex >= Sniper2_FrontEnd_LoadingScreen::s_uNumObjectiveToDisplay) {
        Asura_CommandConsole::Printf(L"");
    } else {
        const Sniper2_LoadingScreen_ObjectiveInfo &xObjective = Sniper2_FrontEnd_LoadingScreen::s_xObjectives[Sniper2_FrontEnd_LoadingScreen::s_uNumObjectiveToDisplay - 1 - uIndex];
        Asura_CommandConsole::Printf(L"%u", xObjective.m_uObjectiveNumber);
    }
    return true;
} // pdbx: the closing brace's line entry is line 705




// pdbx: overlap: the first line entry of Sniper2_FrontEnd_LoadingScreen::Cmd_Map_DisplayObjectiveText is line 708, but line 724 is the first free one
// match: 0x0165CC30
// Sniper2_FrontEnd_LoadingScreen::Cmd_Map_DisplayObjectiveText
bool Sniper2_FrontEnd_LoadingScreen::Cmd_Map_DisplayObjectiveText(unsigned int uIndex, bool bInterrogate, bool bHelp)
{
    if (bInterrogate || bHelp) return true;
    if (uIndex >= Sniper2_FrontEnd_LoadingScreen::s_xObjectives.GetSize() || uIndex >= Sniper2_FrontEnd_LoadingScreen::s_uNumObjectiveToDisplay) {
        Asura_CommandConsole::Printf(L"");
    } else {
        const Sniper2_LoadingScreen_ObjectiveInfo &xObjective = Sniper2_FrontEnd_LoadingScreen::s_xObjectives[Sniper2_FrontEnd_LoadingScreen::s_uNumObjectiveToDisplay - 1 - uIndex];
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
} // pdbx: the closing brace's line entry is line 737









// pdbx: overlap: the first line entry of Sniper2_FrontEnd_LoadingScreen::Cmd_Map_IsObjectiveReady is line 740, but line 756 is the first free one
// match: 0x0165CD60
// Sniper2_FrontEnd_LoadingScreen::Cmd_Map_IsObjectiveReady
bool Sniper2_FrontEnd_LoadingScreen::Cmd_Map_IsObjectiveReady(unsigned int uIndex, bool bInterrogate, bool bHelp)
{
    if (!bInterrogate && !bHelp) {
        Asura_CommandConsole::Printf(Sniper2_FrontEnd_LoadingScreen::s_uNumObjectiveToDisplay - 1 - uIndex >= Sniper2_FrontEnd_LoadingScreen::s_uNumCompletedObjectives ? L"1" : L"0");
    }
    return true;
} // pdbx: the closing brace's line entry is line 747
// pdbx: overlap: the first line entry of Sniper2_FrontEnd_LoadingScreen::Cmd_Map_IsObjectiveComplete is line 750, but line 766 is the first free one
// match: 0x0165CE00
// Sniper2_FrontEnd_LoadingScreen::Cmd_Map_IsObjectiveComplete
bool Sniper2_FrontEnd_LoadingScreen::Cmd_Map_IsObjectiveComplete(unsigned int uIndex, bool bInterrogate, bool bHelp)
{
    if (!bInterrogate && !bHelp) {
        Asura_CommandConsole::Printf(Sniper2_FrontEnd_LoadingScreen::s_uNumObjectiveToDisplay - 1 - uIndex < Sniper2_FrontEnd_LoadingScreen::s_uNumCompletedObjectives ? L"1" : L"0");
    }
    return true;
} // pdbx: the closing brace's line entry is line 757
// pdbx: overlap: the first line entry of Sniper2_FrontEnd_LoadingScreen::Cmd_Loading_PopulateHintText is line 760, but line 776 is the first free one
// match: 0x0165CEA0
// Sniper2_FrontEnd_LoadingScreen::Cmd_Loading_PopulateHintText
bool Sniper2_FrontEnd_LoadingScreen::Cmd_Loading_PopulateHintText(bool bHelp)
{
    unsigned int uHintHashID;
    if (!bHelp) {
        if (Sniper2_FrontEnd_LoadingScreen::s_xHintList.GetCapacity() > 0) {
            uHintHashID = Sniper2_FrontEnd_LoadingScreen::s_xHintList[Sniper2_FrontEnd_LoadingScreen::s_uRandomHintIndex];
            if (Asura_HashedLocalisedText::IsValidString(0x33155F, uHintHashID)) {
                Asura_CommandConsole::PrintRaw(Asura_HashedLocalisedText::GetString(0x33155F, uHintHashID));
            } else if (Asura_HashedLocalisedText::IsValidString(0x200EB5AB, uHintHashID)) {
                Asura_CommandConsole::PrintRaw(Asura_HashedLocalisedText::GetString(0x200EB5AB, uHintHashID));
            } else {
                Asura_CommandConsole::PrintRaw(L"");
            }
        }
    }
    return true;
} // pdbx: the closing brace's line entry is line 780



// pdbx: overlap: the first line entry of Sniper2_FrontEnd_LoadingScreen::ReadObjectiveInfoFromStream is line 783, but line 799 is the first free one
// match: 0x0165CFC0
// Sniper2_FrontEnd_LoadingScreen::ReadObjectiveInfoFromStream
void Sniper2_FrontEnd_LoadingScreen::ReadObjectiveInfoFromStream(Asura_Chunk_Stream &xStream, unsigned int uVersion)
{
    if (uVersion == 0u) {
        unsigned int uNumberOfObjective = 0u;
        xStream >> uNumberOfObjective;
        Sniper2_FrontEnd_LoadingScreen::s_xObjectives.Reserve(uNumberOfObjective);
        xStream >> Sniper2_FrontEnd_LoadingScreen::s_uNumObjectiveToDisplay;
        Sniper2_FrontEnd_LoadingScreen::s_uNumCompletedObjectives = 0u;
        if (!Sniper2_Game::IsContinuingFromCheckpoint()) {
            Sniper2_Game::SetNumberOfObjectivesToDisplayInLoadingScreen(Sniper2_FrontEnd_LoadingScreen::s_uNumObjectiveToDisplay);
            Sniper2_Game::SetNumberOfCompletedObjectivesInLoadingScreen(Sniper2_FrontEnd_LoadingScreen::s_uNumCompletedObjectives);
        }
        for (unsigned int u = 0u; u < uNumberOfObjective; u = u + 1) {
            Sniper2_LoadingScreen_ObjectiveInfo xNewObjective;
            xStream >> xNewObjective.m_uObjectiveNumber;
            xStream >> xNewObjective.m_uTextPage;
            xStream >> xNewObjective.m_uTextID;
            xStream >> xNewObjective.m_uTargetValue;
            xNewObjective.m_uMarkerCount = 0u;
            Sniper2_FrontEnd_LoadingScreen::AddObjective(xNewObjective);
        }
    } else if (uVersion == 1u) {
        unsigned int uNumberOfObjective = 0u;
        xStream >> uNumberOfObjective;
        Sniper2_FrontEnd_LoadingScreen::s_xObjectives.Reserve(uNumberOfObjective);
        xStream >> Sniper2_FrontEnd_LoadingScreen::s_uNumObjectiveToDisplay;
        Sniper2_FrontEnd_LoadingScreen::s_uNumCompletedObjectives = 0u;




        if (!Sniper2_Game::IsContinuingFromCheckpoint()) {


            Sniper2_Game::SetNumberOfObjectivesToDisplayInLoadingScreen(Sniper2_FrontEnd_LoadingScreen::s_uNumObjectiveToDisplay);
            Sniper2_Game::SetNumberOfCompletedObjectivesInLoadingScreen(Sniper2_FrontEnd_LoadingScreen::s_uNumCompletedObjectives);
        }

        for (unsigned int u = 0u; u < uNumberOfObjective; u = u + 1) {
            Sniper2_LoadingScreen_ObjectiveInfo xNewObjective;
            xStream >> xNewObjective.m_uObjectiveNumber;
            xStream >> xNewObjective.m_uTextPage;
            xStream >> xNewObjective.m_uTextID;
            xStream >> xNewObjective.m_uTargetValue;
            unsigned int uMarkerCount = 0u;
            xStream >> uMarkerCount;
            xNewObjective.m_uMarkerCount = uMarkerCount;
            for (unsigned int uMarker = 0u; uMarker < uMarkerCount && uMarker < 8u; uMarker = uMarker + 1) {
                xStream >> xNewObjective.m_axMarkerPositions[uMarker];
            }
            Sniper2_FrontEnd_LoadingScreen::AddObjective(xNewObjective);
        }
    } else if (uVersion == 2u) {
        unsigned int uNumberOfObjective = 0u;
        xStream >> uNumberOfObjective;
        Sniper2_FrontEnd_LoadingScreen::s_xObjectives.Reserve(uNumberOfObjective);


        xStream >> Sniper2_FrontEnd_LoadingScreen::s_uNumObjectiveToDisplay;


        Sniper2_FrontEnd_LoadingScreen::s_uNumCompletedObjectives = 0u;








        if (!Sniper2_Game::IsContinuingFromCheckpoint()) {


            Sniper2_Game::SetNumberOfObjectivesToDisplayInLoadingScreen(Sniper2_FrontEnd_LoadingScreen::s_uNumObjectiveToDisplay);
            Sniper2_Game::SetNumberOfCompletedObjectivesInLoadingScreen(Sniper2_FrontEnd_LoadingScreen::s_uNumCompletedObjectives);
        }

        for (unsigned int u = 0u; u < uNumberOfObjective; u = u + 1) {
            Sniper2_LoadingScreen_ObjectiveInfo xNewObjective;
            xStream >> xNewObjective.m_uObjectiveNumber;
            xStream >> xNewObjective.m_uTextPage;
            xStream >> xNewObjective.m_uTextID;
            xStream >> xNewObjective.m_uTargetValue;
            unsigned int uMarkerCount = 0u;
            xStream >> uMarkerCount;
            xNewObjective.m_uMarkerCount = uMarkerCount;
            for (unsigned int uMarker = 0u; uMarker < uMarkerCount && uMarker < 8u; uMarker = uMarker + 1) {
                xStream >> xNewObjective.m_axMarkerPositions[uMarker];
            }
            Sniper2_FrontEnd_LoadingScreen::AddObjective(xNewObjective);
        }


        unsigned int uNumberOfStartPositions = 0u;
        xStream >> uNumberOfStartPositions;
        if (Sniper2_Settings::IsMultiPlayer()) {

            Sniper2_FrontEnd_LoadingScreen::s_xStartPoints.Reserve(uNumberOfStartPositions);

        } else {

            Sniper2_FrontEnd_LoadingScreen::s_xStartPoints.Reserve(1u);
        }


        for (unsigned int u = 0u; u < uNumberOfStartPositions; u = u + 1) {
            Sniper2_LoadingScreen_StartPoint xNewStartPosition;
            xStream >> xNewStartPosition.m_xPosition;
            xStream >> xNewStartPosition.m_xAimDirection;
            unsigned int uPlayerSlot = 0u;
            xStream >> uPlayerSlot;
            xNewStartPosition.m_ePlayerSlot = static_cast<PlayerSlot>(uPlayerSlot);

            Sniper2_FrontEnd_LoadingScreen::AddStartPoint(xNewStartPosition, uPlayerSlot);
        }

        Asura_Collection_Vector<Sniper2_LoadingScreen_StartPoint> &xPlayerCheckpointInfo = Sniper2_Game::GetPlayerCheckpointInfo();


        if (!Sniper2_Game::IsContinuingFromCheckpoint()) {


            if (xPlayerCheckpointInfo.GetSize() > 0) {

                xPlayerCheckpointInfo.Release();
            }

            xPlayerCheckpointInfo.Reserve(Sniper2_FrontEnd_LoadingScreen::s_xStartPoints.GetSize());

            for (unsigned int u = 0u; u < Sniper2_FrontEnd_LoadingScreen::s_xStartPoints.GetSize(); u = u + 1) {
                Sniper2_LoadingScreen_StartPoint xNewStartPosition(Sniper2_FrontEnd_LoadingScreen::s_xStartPoints[u]);

                xPlayerCheckpointInfo.PushBack(xNewStartPosition);


            }
        }
    }
} // pdbx: the closing brace's line entry is line 971

















































// pdbx: overlap: the first line entry of Sniper2_FrontEnd_LoadingScreen::ReleaseObjectiveInfo is line 974, but line 973 is the first free one
// match: 0x0165D9A0
// Sniper2_FrontEnd_LoadingScreen::ReleaseObjectiveInfo
void Sniper2_FrontEnd_LoadingScreen::ReleaseObjectiveInfo()
{
    Sniper2_FrontEnd_LoadingScreen::s_xObjectives.Release();
} // pdbx: the closing brace's line entry is line 976
// pdbx: overlap: the first line entry of Sniper2_FrontEnd_LoadingScreen::ReleaseStartPointInfo is line 979, but line 980 is the first free one
// match: 0x0165D9F0
// Sniper2_FrontEnd_LoadingScreen::ReleaseStartPointInfo
void Sniper2_FrontEnd_LoadingScreen::ReleaseStartPointInfo()
{
    Sniper2_FrontEnd_LoadingScreen::s_xStartPoints.Release();
} // pdbx: the closing brace's line entry is line 981
// pdbx: overlap: the first line entry of Sniper2_FrontEnd_LoadingScreen::ReleaseHintText is line 985, but line 987 is the first free one
// match: 0x0165DA40
// Sniper2_FrontEnd_LoadingScreen::ReleaseHintText
void Sniper2_FrontEnd_LoadingScreen::ReleaseHintText()
{
    Sniper2_FrontEnd_LoadingScreen::s_xHintList.Release();
} // pdbx: the closing brace's line entry is line 987
// pdbx: overlap: the first line entry of Sniper2_FrontEnd_LoadingScreen::AddObjective is line 990, but line 994 is the first free one
// match: 0x0165DA90
// Sniper2_FrontEnd_LoadingScreen::AddObjective
void Sniper2_FrontEnd_LoadingScreen::AddObjective(const Sniper2_LoadingScreen_ObjectiveInfo &xNewObjective)
{
    if (Sniper2_FrontEnd_LoadingScreen::s_xObjectives.GetCapacity() > 0) {
        if (!Sniper2_FrontEnd_LoadingScreen::s_xObjectives.GetSize()) {
            Sniper2_FrontEnd_LoadingScreen::s_xObjectives.PushBack(xNewObjective);
            return;
        }
        for (unsigned int u = 0u; u < Sniper2_FrontEnd_LoadingScreen::s_xObjectives.GetSize(); u = u + 1) {
            const Sniper2_LoadingScreen_ObjectiveInfo &xObjective = Sniper2_FrontEnd_LoadingScreen::s_xObjectives[u];
            if (static_cast<int>(xNewObjective.m_uObjectiveNumber - xObjective.m_uObjectiveNumber) < 0) {
                Sniper2_FrontEnd_LoadingScreen::s_xObjectives.InsertIndex(u, xNewObjective);
                return;
            }
        }
        Sniper2_FrontEnd_LoadingScreen::s_xObjectives.PushBack(xNewObjective);
    }
} // pdbx: the closing brace's line entry is line 1013

// pdbx: overlap: the first line entry of Sniper2_FrontEnd_LoadingScreen::AddStartPoint is line 1016, but line 1017 is the first free one
// match: 0x0165DB90
// Sniper2_FrontEnd_LoadingScreen::AddStartPoint
void Sniper2_FrontEnd_LoadingScreen::AddStartPoint(const Sniper2_LoadingScreen_StartPoint &xNewStartPosition, const unsigned int uIndex)
{
    if (Sniper2_FrontEnd_LoadingScreen::s_xStartPoints.GetCapacity() > 0) {
        if (uIndex < Sniper2_FrontEnd_LoadingScreen::s_xStartPoints.GetCapacity()) {
            Sniper2_FrontEnd_LoadingScreen::s_xStartPoints.InsertIndex(uIndex, xNewStartPosition);
        }
    }
} // pdbx: the closing brace's line entry is line 1025

// pdbx: overlap: the first line entry of Sniper2_FrontEnd_LoadingScreen::InitialiseNumericMinAndMaxValues is line 1028, but line 1028 is the first free one
// match: 0x0165DC10
// Sniper2_FrontEnd_LoadingScreen::InitialiseNumericMinAndMaxValues
void Sniper2_FrontEnd_LoadingScreen::InitialiseNumericMinAndMaxValues()
{
    Asura_GUIMenu_Root *pxRoot;
    pxRoot = Sniper2_FrontEnd_InGame::GetGUIMenuElement(LOADOUT_RIFLEBOX, 5u, false, true);
    if (pxRoot != NULL && pxRoot->GetType() == 2010) {
        Asura_GUIMenu_Widget_ListBox *pxListBox = static_cast<Asura_GUIMenu_Widget_ListBox *>(pxRoot);
        pxListBox->SetMaxAllowedEntries(Sniper2_Actor_PlayerLoadoutSelector::GetRifleCount());
    }
    pxRoot = Sniper2_FrontEnd_InGame::GetGUIMenuElement(LOADOUT_SMGBOX, 5u, false, true);
    if (pxRoot != NULL && pxRoot->GetType() == 2010) {
        Asura_GUIMenu_Widget_ListBox *pxListBox = static_cast<Asura_GUIMenu_Widget_ListBox *>(pxRoot);
        pxListBox->SetMaxAllowedEntries(Sniper2_Actor_PlayerLoadoutSelector::GetSecondaryCount());
    }
    pxRoot = Sniper2_FrontEnd_InGame::GetGUIMenuElement(LOADOUT_PISTOLBOX, 5u, false, true);
    if (pxRoot != NULL && pxRoot->GetType() == 2010) {
        Asura_GUIMenu_Widget_ListBox *pxListBox = static_cast<Asura_GUIMenu_Widget_ListBox *>(pxRoot);
        pxListBox->SetMaxAllowedEntries(Sniper2_Actor_PlayerLoadoutSelector::GetPistolCount());
    }
    Sniper2_FrontEnd_LoadingScreen::UpdateNumericMinAndMaxValues();
} // pdbx: the closing brace's line entry is line 1055







// pdbx: overlap: the first line entry of Sniper2_FrontEnd_LoadingScreen::UpdateItemNumericMinAndMaxValues is line 1058, but line 1058 is the first free one
// match: 0x0165DD50
// Sniper2_FrontEnd_LoadingScreen::UpdateItemNumericMinAndMaxValues
void Sniper2_FrontEnd_LoadingScreen::UpdateItemNumericMinAndMaxValues()
{
    if (Sniper2_Actor_PlayerLoadoutSelector::HasRemainingItemCountChanged()) {
        Sniper2_FrontEnd_LoadingScreen::UpdateNumericMinAndMaxValues();
    }
} // pdbx: the closing brace's line entry is line 1063
// pdbx: overlap: the first line entry of Sniper2_FrontEnd_LoadingScreen::UpdateNumericMinAndMaxValues is line 1066, but line 1067 is the first free one
// match: 0x0165DE00
// Sniper2_FrontEnd_LoadingScreen::UpdateNumericMinAndMaxValues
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
    for (unsigned int u = 0u; u < Sniper2_Actor_PlayerLoadoutSelector::GetNumberOfItems(); u = u + 1) {
        const Asura_Blueprint *const pxItemBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(0x2D6282F8, Sniper2_Actor_PlayerLoadoutSelector::GetItemOverride(u));
        if (pxItemBlueprint != NULL) {
            float fMaxQuantity = pxItemBlueprint->GetParameterAsFloat(0x28B065EF, 1.0f);
            float fMaxAllowedByLoadout = static_cast<float>(Sniper2_Actor_PlayerLoadoutSelector::GetItemCount(u + 1) + Sniper2_Actor_PlayerLoadoutSelector::GetRemainingItemCount());
            if (fMaxQuantity > fMaxAllowedByLoadout) {
                fMaxQuantity = fMaxAllowedByLoadout;
            }
            Asura_GUIMenu_Root *pxRoot = Sniper2_FrontEnd_InGame::GetGUIMenuElement(auItemNumerics[u], 5u, false, true);
            if (pxRoot != NULL && pxRoot->GetType() == 2009) {
                Asura_GUIMenu_Widget_Numeric *pxNumeric = static_cast<Asura_GUIMenu_Widget_Numeric *>(pxRoot);
                pxNumeric->SetMaximumValue(fMaxQuantity);
            }
        }
    }
} // pdbx: the closing brace's line entry is line 1098
