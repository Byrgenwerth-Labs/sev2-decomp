#include "Core/Asura_Core.h"
#include "Core/Asura_Windows.h"
#include "Core/Sniper2_Core.h"
#include "Core/Sniper2_Game_Core.h"
#include "Core/Sniper2_Settings.h"
#include "GUIMenu/Asura_GUIMenu_Includes.h"
#include "GUIMenu/Asura_GUIMenu_System.h"
#include "Input/Asura_ControlMap.h"































// match: 0x017D7AB0
// Asura_Core::PlatformProject_EarlyInitialise
void Asura_Core::PlatformProject_EarlyInitialise()
{



}


// match: 0x017D7AE0
// Asura_Core::PlatformProject_LateInitialise
void Asura_Core::PlatformProject_LateInitialise()
{
    Asura_Windows::SetPauseWhileMinimised(false);
}














// match: 0x017D7B70
// Sniper2_Settings::GetMenuControlMapping
const Asura_ControlMapping *Sniper2_Settings::GetMenuControlMapping(unsigned int &uControlID, unsigned int &uCurrentControllerIndex)
{
    Asura_ControlMap *pxCurrentControlMap;
    pxCurrentControlMap = Asura_GUIMenu_System::GetCurrentControlMap();
    if (pxCurrentControlMap != NULL) {
        uCurrentControllerIndex = pxCurrentControlMap->GetControllerIndex();
        return pxCurrentControlMap->GetMapping(uControlID);
    }

    return NULL;
}
