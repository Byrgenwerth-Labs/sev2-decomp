#include "Sniper2_Behaviour_BTA_DropIncapacitatedAI.h"
#include "Behaviour/Sniper2_Behaviour_Types.h"
#include "Behaviour/Axon_BehaviourParams.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/BrainTypes/Axon_Project_Brain.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ClientEntity_Actor.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ServerEntity_Actor.h"
#include "Inventory/Items/Weapons/Sniper2_InventoryWeapon_RangedWeapon.h"
#include "Physics/Asura_Physics_Object.h"
#include "Rendering/Asura_Font_System.h"
































// match: 0x01487480
Sniper2_Behaviour_BTA_DropIncapacitatedAI::Sniper2_Behaviour_BTA_DropIncapacitatedAI(Axon_Brain &xBrain)
    : PARENT(SNIPER2_BEHAVIOUR_TYPE_BTA_DROPINCAPACITATEDAI, xBrain), m_pxMe(NULL)
{

}
// match: 0x014875C0
bool Sniper2_Behaviour_BTA_DropIncapacitatedAI::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{
    return (uBehaviourType == SNIPER2_BEHAVIOUR_TYPE_BTA_DROPINCAPACITATEDAI) ? true : PARENT::IsBaseOrDerivativeOf(uBehaviourType);
}

// match: 0x01487640
void Sniper2_Behaviour_BTA_DropIncapacitatedAI::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Sniper2_Behaviour_BTA_DropIncapacitatedAI::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);
}

// match: 0x01487770
void Sniper2_Behaviour_BTA_DropIncapacitatedAI::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);
}
// match: 0x014877E0
bool Sniper2_Behaviour_BTA_DropIncapacitatedAI::Activate()
{
    bool bOk = PARENT::Activate();

    if (GetProjectBrain().GetActorToRescueGuid() != ASURA_GUID_UNREGISTERED) {

        if (bOk) {


            bOk = Sniper2_Actor_MoveTestsHandler::AIMoveRequest(Sniper2_Actor_MoveTestsHandler::SNIPER2_DROP_BODY, GetProjectBrain().GetClientActor(), GetProjectBrain().GetActorToRescueGuid(), NULL, true);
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
// match: 0x01487920
void Sniper2_Behaviour_BTA_DropIncapacitatedAI::PerFrameUpdate(const float fTimeslice)
{
    if (GetProjectBrain().GetActorToRescueGuid() == ASURA_GUID_UNREGISTERED) {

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

// match: 0x01487A30
void Sniper2_Behaviour_BTA_DropIncapacitatedAI::RenderDebugInfo(Asura_Vector_2 &xTextPos)
{
    Axon_Behaviour::RenderDebugInfo(xTextPos);










    Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 0x1002u, "A: %s", GetParams().GetName());

    xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
}
