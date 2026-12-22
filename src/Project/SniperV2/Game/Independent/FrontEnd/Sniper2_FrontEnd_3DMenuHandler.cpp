#include "FrontEnd/Sniper2_FrontEnd_3DMenuHandler.h"

#include "Blueprint/Asura_Blueprint.h"
#include "Blueprint/Asura_Blueprint_System.h"
#include "Camera/Asura_Camera.h"
#include "Core/Asura_Hash.h"
#include "Core/Asura_HashedList.h"
#include "Core/Asura_String.h"
#include "Core/Sniper2_Core.h"
#include "Cutscene/Asura_Cutscene.h"
#include "Cutscene/Asura_Cutscene_System.h"
#include "Entity/Cutscene/Asura_ServerEntity_CutsceneController.h"
#include "FrontEnd/Sniper2_FrontEnd_HashIDs.h"
#include "GUIMenu/Asura_GUIMenu_System.h"
#include "GUIMenu/Sniper2_GUIMenu_MessageBox_Lobby_State.h"
#include "Interface/Asura_CommandConsole.h"
#include "Network/Asura_Message.h"
#include "Network/Asura_Network.h"
#include "Animation/Asura_Hierarchy_Tween.h"
#include "Entity/Container/Asura_ContainerState.h"
#include "Blueprint/Sniper2_Blueprint_HashIDs.h"


// data: 0x01E66614
bool Sniper2_FrontEnd_3DMenuHandler::s_bIsTransitionCutscene = false;
// data: 0x01E66618
float Sniper2_FrontEnd_3DMenuHandler::s_f3DMenuOffset = 0.0f;
// data: 0x01E6661C
float Sniper2_FrontEnd_3DMenuHandler::s_fPreviousOffsetDistance = 0.0f;
// data: 0x01E66624
Asura_String Sniper2_FrontEnd_3DMenuHandler::s_xCurrentCutscene("");
Asura_String Sniper2_FrontEnd_3DMenuHandler::s_xRequestedCutscene(""); // data: 0x01E66630
Asura_String Sniper2_FrontEnd_3DMenuHandler::s_xTargetCutscene(""); // data: 0x01E6663C


// match: 0x01656D70
// Sniper2_FrontEnd_3DMenuHandler::AddCommands
void Sniper2_FrontEnd_3DMenuHandler::AddCommands()
{
    Asura_CommandConsole::AddCmd(L"FrontEnd.ActivateCutscene", Cmd_ActivateCutscene);
    Asura_CommandConsole::AddVar(L"FrontEnd.3DMenuOffset", &s_f3DMenuOffset, -1.0f, 1.0f);
    Asura_CommandConsole::AddVar(L"FrontEnd.IsTransitionCutscene", &s_bIsTransitionCutscene);
}
// match: 0x01656E10
void Sniper2_FrontEnd_3DMenuHandler::Update()
{
    if (s_xRequestedCutscene != "") {


        Asura_String xRequestedCutscene(s_xRequestedCutscene);
        Cmd_ActivateCutscene(xRequestedCutscene.GetString(), false, false);
    }

    Asura_Cutscene *pxCutscene = Asura_Cutscene_System::GetCurrentHandler().GetCutsceneByHash(Asura_GetHashID(s_xCurrentCutscene.GetString()));
    if (pxCutscene != NULL) {

        if (s_bIsTransitionCutscene) {


            Asura_GUIMenu_System::IgnoreControlsThisUpdate();

            if (Asura_GUIMenu_System::IsActionRequested(Asura_GUIMenu_System::ASURA_GUIMENU_CONTROL_CANCEL) && pxCutscene->IsSkippable()) {


                pxCutscene->SkipToEndOfCutscene();
                Cmd_ActivateCutscene(s_xTargetCutscene.GetString(), false, false);
                return;

            }


            else if (!pxCutscene->IsPlaying()) {

                Cmd_ActivateCutscene(s_xTargetCutscene.GetString(), false, false);
                return;
            }
        }


        CheckIfCorrectMenuIsOpen();
    }

    UpdateCutsceneCameraPosition();
}
// match: 0x01657040
void Sniper2_FrontEnd_3DMenuHandler::CheckIfCorrectMenuIsOpen()
{

    if (s_xCurrentCutscene == szSNIPER2_MAIN_MENU_CUTSCENE) {


        if (!Asura_GUIMenu_System::IsMenuPageOpenByID(0x45EB29D6)) {

            Asura_GUIMenu_System::OpenMenuPage(0x45EB29D6, true, true);
        }
    }

}
// match: 0x016570D0
void Sniper2_FrontEnd_3DMenuHandler::UpdateCutsceneCameraPosition()
{
    Asura_Cutscene *pxCutscene = Asura_Cutscene_System::GetCurrentHandler().GetCutsceneByHash(Asura_GetHashID(s_xCurrentCutscene.GetString()));
    if (pxCutscene != NULL) {


        const float fPreviousOffsetDistance = s_bIsTransitionCutscene ? s_fPreviousOffsetDistance : 0.0f;

        float fXOffset = 0.0f;
        if ((pxCutscene->m_iCutsceneFlags & 2) == 0) {


            fXOffset = GetOffsetDistance() * (pxCutscene->Timer / pxCutscene->CutsceneEndTime) + (pxCutscene->CutsceneEndTime - pxCutscene->Timer) / pxCutscene->CutsceneEndTime * fPreviousOffsetDistance;

        } else {

            fXOffset = GetOffsetDistance() + fPreviousOffsetDistance;
        }

        Asura_Vector_3 xCamPos(*Asura_Camera::GetPosition());
        Asura_Vector_3 xOffset(fXOffset, 0.0f, 0.0f);
        xOffset = xOffset * *Asura_Camera::GetOrientation();
        xCamPos += xOffset;
        Asura_Camera::SetPosition(xCamPos, true);
    }
}
// match: 0x016572D0
const Asura_ServerEntity_CutsceneController *Sniper2_FrontEnd_3DMenuHandler::GetCutsceneController(const Asura_String &xCutsceneName)
{
    Asura_Hashed_List_ConstIt<Asura_ServerEntity_CutsceneController> xIt(Asura_ServerEntity_CutsceneController::GetList(), true);

    while (!xIt.Done()) {

        const Asura_ServerEntity_CutsceneController *pxController = xIt.GetCurrent();
        if (pxController != NULL) {

            if (*pxController->GetCutsceneName() == xCutsceneName) {

                return pxController;
            }
        }
        xIt.Next();
    }

    return NULL;
}
// match: 0x01657480
bool Sniper2_FrontEnd_3DMenuHandler::Cmd_ActivateCutscene(const char *szArg, bool bInterrogate, bool bHelp)
{
    if (bHelp || bInterrogate) {

        Asura_CommandConsole::Printf(L"Selects Difficulty Type");
        return false;

    } else {


        if (Sniper2_Core::GetGamestate() != SNIPER2_GAMESTATE_FRONT_END) {

            s_xRequestedCutscene = "";
            return true;
        }

        const unsigned int uFocusedMenuHash = Asura_GUIMenu_System::GetFocusedMenuHashID();
        const bool bIsClosingMenu = (uFocusedMenuHash == 0 || Asura_GUIMenu_System::IsMenuPageClosingByID(uFocusedMenuHash)) ? 1 : 0;

        const bool bIsLeavingLobby = Sniper2_GUIMenu_MessageBox_Lobby_State::GetInstance().IsLeavingLobby();





        if ((Asura_StringUtil::Compare(szArg, "pregame-multiplayer", true) == 0 && bIsClosingMenu) || bIsLeavingLobby) {

            if (s_xRequestedCutscene.GetString() != szArg) {

                s_xRequestedCutscene = szArg;
            }
            return true;
        }

        s_xRequestedCutscene = "";


        if (s_xCurrentCutscene == szArg) {

            return true;
        }


        unsigned int uFrom = 0, uLen = 0;
        if (Asura_StringUtil::FindStringPartByIndex(szArg, '-', 1, uFrom, uLen)) {

            if (s_xCurrentCutscene == Asura_String(szArg + uFrom, uLen)) {

                return true;
            }
        }

        Asura_Cutscene *pxCutscene = Asura_Cutscene_System::GetCurrentHandler().GetCutsceneByHash(Asura_GetHashID(s_xCurrentCutscene.GetString()));
        if (pxCutscene != NULL) {


            if (s_bIsTransitionCutscene) {

                if (pxCutscene->IsPlaying() && s_xTargetCutscene == szArg) {

                    return true;
                }

                if (Asura_StringUtil::FindStringPartByIndex(szArg, '-', 1, uFrom, uLen)) {

                    return true;
                }
            }

            pxCutscene->SkipToEndOfCutscene();
        }

        s_xCurrentCutscene = szArg;

        if (Asura_StringUtil::FindStringPartByIndex(szArg, '-', 1, uFrom, uLen)) {

            s_xTargetCutscene = Asura_String(szArg + uFrom, uLen);
            s_bIsTransitionCutscene = true;
            s_f3DMenuOffset = GetOffsetValueFromBP(s_xTargetCutscene);

        } else {

            s_xTargetCutscene = "";
            s_bIsTransitionCutscene = false;
            s_fPreviousOffsetDistance = GetOffsetDistance();
            s_f3DMenuOffset = GetOffsetValueFromBP(s_xCurrentCutscene);
        }

        ActivateCutscene(s_xCurrentCutscene);
        UpdateCutsceneCameraPosition();
    }
    return true;
}
// match: 0x016578E0
void Sniper2_FrontEnd_3DMenuHandler::ActivateCutscene(const Asura_String &xCutscene)
{
    const Asura_ServerEntity_CutsceneController *pxController = GetCutsceneController(xCutscene);
    if (pxController != NULL) {

        Asura_Message *pxMessage = Asura_Network::CreateMessage(ASURA_MSG_ACTIVATE, 0, 0, NULL);
        if (pxMessage != NULL) {

            pxMessage->To = pxController->GetGuid();
            Asura_Network::Send(pxMessage, true, true);
        }
    }
}
// match: 0x01657980
float Sniper2_FrontEnd_3DMenuHandler::GetOffsetDistance()
{
    return (Asura_Camera::GetPhysicalScreenAspectRatio() <= 1.33333337f) ? s_f3DMenuOffset : 0.0f;
}
// match: 0x01657A10
float Sniper2_FrontEnd_3DMenuHandler::GetOffsetValueFromBP(const Asura_String &xMenu)
{
    const Asura_Blueprint *pxBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(0x5CBB6B70, 0x5CBB6B70);
    if (pxBlueprint != NULL)
    {
        return pxBlueprint->GetParameterAsFloat(xMenu.GetHash(), 0.0f);

    } else {

        return 0.0f;
    }
}
// match: 0x01657AA0
void Sniper2_FrontEnd_3DMenuHandler::Reset()
{
    s_xCurrentCutscene = "";
    s_xRequestedCutscene = "";
    s_xTargetCutscene = "";
    s_bIsTransitionCutscene = false;
    s_f3DMenuOffset = 0.0f;
    s_fPreviousOffsetDistance = 0.0f;
}
