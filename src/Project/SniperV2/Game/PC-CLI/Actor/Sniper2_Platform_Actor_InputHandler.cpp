#include "Actor/Sniper2_Actor_InputHandler.h"
#include "AnimTemplates/Axon_Gamescene_AnimTemplates.h"


























// match: 0x017DAF60
void Sniper2_Actor_InputHandler::Platform_InitialiseControlMap()
{

}
// match: 0x017DAFA0
const Asura_ControlMapping *Sniper2_Actor_InputHandler::Platform_GetCorrectControlMapping(unsigned int uControlID, unsigned int &uCurrentControllerIndex) const
{
    if (m_pxCurrentControlMap != NULL) {

        uCurrentControllerIndex = m_pxCurrentControlMap->GetControllerIndex();
        return m_pxCurrentControlMap->GetMapping(uControlID);
    }

    return NULL;
}
