#include "Behaviour/BehaviourTypes/Sniper2_Behaviour_GS2Actor.h"
#include "Core/BrainTypes/Axon_Project_Brain.h"
#include "AnimTemplates/Axon_Gamescene_AnimTemplate_System.h"
#include "AnimTemplates/Axon_Gamescene_AnimTemplates.h"
#include "Entity/Sniper2_Messages.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ServerEntity_Actor.h"
#include "Network/Asura_Message.h"
#include "Knowledge/Sniper2_Knowledge.h"
#include "Blueprint/Sniper2_Blueprint_HashIDs.h"
#include "SpecialFX/Pfx/Asura_PFX_Enums.h"
#include "Core/Sniper2_TacticalNavigation.h"
#include "Entity/Locations/TacticalNode/Sniper2_ServerEntity_TacticalNode.h"

// data: 0x01A318A8
static float dbg_fOverLoadTimeout = 3.0f;


















// match: 0x01467270
// Sniper2_Behaviour_GS2Actor::Sniper2_Behaviour_GS2Actor
Sniper2_Behaviour_GS2Actor::Sniper2_Behaviour_GS2Actor(Axon_Project_Brain &xBrain)
    : Axon_Behaviour_GS2Actor(xBrain)
{

}
// match: 0x01467780
bool Sniper2_Behaviour_GS2Actor::HandleMessage(const Asura_Message *pxMessage)
{
    switch (pxMessage->GetMsgID()) {
    case SNIPER2_MSGID_EXIT_GS2_ON_DAMAGE:
    {

        Axon_Project_Brain &xBrain = static_cast<Axon_Project_Brain &>(GetBrain());
        const Axon_Gamescene_AnimTemplate *pxTemplate = Axon_Gamescene_AnimTemplate_System::GetAnimTemplateByID(xBrain.GetCurrentAnimTemplateID());
        Sniper2_ServerEntity_Actor &xActor = xBrain.GetActor();

        if (pxTemplate != NULL) {




            if (pxTemplate->GetExitEntry() || (!pxTemplate->GetExitEntry() && !pxTemplate->GetFirstEntry())) {

                SwitchToState(4, 999u);


            } else {

                xActor.SetGS2CalledKill();
            }

        }
        return true;

        break;
    }

    default:
        return Axon_Behaviour_GS2Actor::HandleMessage(pxMessage);
    }

}
