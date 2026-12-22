#include "Sniper2_Behaviour_BTA_PickupIncapacitatedAI.h"
#include "Behaviour/Sniper2_Behaviour_Types.h"
#include "Behaviour/Axon_BehaviourParams.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/BrainTypes/Axon_Project_Brain.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ClientEntity_Actor.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ServerEntity_Actor.h"
#include "Entity/PhysicalObject/Moves/Sniper2_Moves.h"
#include "Physics/Asura_Physics_Object.h"
#include "Rendering/Asura_Font_System.h"
#include "Inventory/Items/Weapons/Sniper2_InventoryWeapon_RangedWeapon.h"






























// match: 0x0148D890
Sniper2_Behaviour_BTA_PickupIncapacitatedAI::Sniper2_Behaviour_BTA_PickupIncapacitatedAI(Axon_Brain &xBrain)
    : PARENT(SNIPER2_BEHAVIOUR_TYPE_BTA_PICKUPINCAPACITATEDAI, xBrain)
{

}
// match: 0x0148D9C0
bool Sniper2_Behaviour_BTA_PickupIncapacitatedAI::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{
    return (uBehaviourType == SNIPER2_BEHAVIOUR_TYPE_BTA_PICKUPINCAPACITATEDAI) ? true : PARENT::IsBaseOrDerivativeOf(uBehaviourType);
}

// match: 0x0148DA40
void Sniper2_Behaviour_BTA_PickupIncapacitatedAI::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Sniper2_Behaviour_BTA_PickupIncapacitatedAI::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);
}

// match: 0x0148DB70
void Sniper2_Behaviour_BTA_PickupIncapacitatedAI::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);
}
// match: 0x0148DBE0
bool Sniper2_Behaviour_BTA_PickupIncapacitatedAI::Activate()
{
    bool bOk = PARENT::Activate();
    if (bOk && GetProjectBrain().GetActorToRescueGuid() != 999u) {
        Sniper2_ServerEntity_Actor *pxIncapacitatedActor = Sniper2_ServerEntity_Actor::FindEntity(GetProjectBrain().GetActorToRescueGuid());
        if (GetProjectBrain().GetActor().GetPhysicsObject() && pxIncapacitatedActor != NULL && pxIncapacitatedActor->GetPhysicsObject()) {
            GetProjectBrain().GetActor().GetPhysicsObject()->SetHandleToIgnore(pxIncapacitatedActor->GetPhysicsObjectHandle());
            pxIncapacitatedActor->GetPhysicsObject()->SetHandleToIgnore(pxIncapacitatedActor->GetPhysicsObjectHandle());
        } else {
            bOk = false;
        }
        if (bOk) {
            bOk = Sniper2_Actor_MoveTestsHandler::AIMoveRequest(
                Sniper2_Actor_MoveTestsHandler::SNIPER2_GRAB_BODY,
                GetProjectBrain().GetClientActor(),
                GetProjectBrain().GetActorToRescueGuid(),
                NULL,
                GetProjectBrain().IsRescuingFromLeft());
        }
    } else {
        bOk = false;
    }

    if (!bOk) {
        SetFinished(true);
        SetInError(true);
    }
    return bOk;
}












// match: 0x0148DDC0
void Sniper2_Behaviour_BTA_PickupIncapacitatedAI::PerFrameUpdate(const float fTimeslice)
{
    if (GetProjectBrain().GetActorToRescueGuid() == 999u) {
        SetFinished(true);
        SetInError(true);
    } else {
        const Sniper2_ClientEntity_Actor *pxAIClient = GetProjectBrain().GetClientActor();
        if (pxAIClient != NULL) {
            if (!pxAIClient->IsMoveInProgress()) {
                SetFinished(true);
                SetInError(false);
            }
        } else {
            SetFinished(true);
            SetInError(true);
        }
    }

    PARENT::PerFrameUpdate(fTimeslice);
}








// match: 0x0148DED0
Axon_Project_Brain &Sniper2_Behaviour_BTA_PickupIncapacitatedAI::GetProjectBrain()
{
    return static_cast<Axon_Project_Brain &>(GetBrain());
}

// match: 0x0148DF20
void Sniper2_Behaviour_BTA_PickupIncapacitatedAI::RenderDebugInfo(Asura_Vector_2 &xTextPos)
{
    Axon_Behaviour::RenderDebugInfo(xTextPos);
    Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 4098, "A: %s", GetParams().GetName());
    xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
}
