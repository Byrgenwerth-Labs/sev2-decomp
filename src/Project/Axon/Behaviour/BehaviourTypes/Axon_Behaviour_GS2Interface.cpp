#include "Behaviour/BehaviourTypes/Axon_Behaviour_GS2Interface.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_GS2Actor.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_Types.h"
#include "AnimTemplates/Axon_Gamescene_AnimTemplates.h"






















// match: 0x01805590
// Axon_Behaviour_GS2Interface::GetGSActorBehaviour
Axon_Behaviour_GS2Actor *Axon_Behaviour_GS2Interface::GetGSActorBehaviour() const
{
    Axon_Behaviour *pxParent = GetParent();
    while (pxParent != NULL && !pxParent->IsBaseOrDerivativeOf(AXON_BEHAVIOUR_TYPE_GS2_ACTOR))
    {
        pxParent = pxParent->GetParent();
    }









    return static_cast<Axon_Behaviour_GS2Actor *>(pxParent);
}
