#include "Interface/Asura_CommandConsole.h"
#include "Core/Sniper2_Core.h"
#include "Network/Sniper2_Player.h"
#include "Core/Asura_HashedList.h"
#include "Actor/Sniper2_Actor_InputHandler.h"
#include "Input/Asura_Input.h"
#include "Core/Asura_Maths.h"
#include "SpecialFX/Pfx/Asura_PFX_Enums.h"
#include "AnimTemplates/Axon_Gamescene_AnimTemplates.h"

















// data: 0x01A37934
static float dbg_fOverLoadTimeout = 3.0f;




// match: 0x01675900
// Asura_CommandConsole::Project_RequestQuit
bool Asura_CommandConsole::Project_RequestQuit()
{
    Sniper2_Core::RequestQuit();
    return true;
}
// match: 0x01675950
// Asura_CommandConsole::Project_OnConsoleUp
bool Asura_CommandConsole::Project_OnConsoleUp()
{
    return true;
}
// match: 0x01675980
bool Asura_CommandConsole::Project_OnConsoleDown()
{
    Asura_CommandConsole::SetBackgroundColour(0xC0202020);
    Asura_CommandConsole::SetTexture(-1);
    return true;
}

// match: 0x016759E0
bool Asura_CommandConsole::Project_IsConsoleToggled()
{






    return Asura_Input::CheckKeyStrike(ASURA_KEYID_GRAVE, 0u, 0u);


}

// match: 0x01675A30
bool Asura_CommandConsole::Project_CheckRestrictions(unsigned int uRestrictions, bool bIsCmd)
{
    return true;
}











// match: 0x01675A60
// Asura_DebugVariableSystem::Project_ShouldOpen
bool Asura_DebugVariableSystem::Project_ShouldOpen()
{
    for (Asura_Hashed_List_ConstIt<Sniper2_Player> xIt(Sniper2_Player::GetList(), true); !xIt.Done(); xIt.Next())
    {
        const Sniper2_Actor_InputHandler *pxInputHandler = xIt.GetCurrent()->GetInputHandler();
        if (pxInputHandler != NULL && pxInputHandler->GetControlMapValue(Sniper2_Actor_InputHandler::TOGGLE_DVS) != 0.0f)
        {
            return true;
        }
    }

    return false;
}

// match: 0x01675C00
bool Asura_DebugVariableSystem::Project_ShouldClose()
{

    return Asura_DebugVariableSystem::Project_ShouldOpen();
}
