#include "Sniper2_Behaviour_BTA_MountTurret.h"
#include "Behaviour/Sniper2_Behaviour_Types.h"
#include "Behaviour/Axon_BehaviourParams.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/BrainTypes/Axon_Project_Brain.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ClientEntity_Actor.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ServerEntity_Actor.h"
#include "Entity/PhysicalObject/Moves/Sniper2_Moves.h"
#include "Inventory/Items/Weapons/Sniper2_InventoryWeapon_RangedWeapon.h"
#include "Rendering/Asura_Font_System.h"































// match: 0x0148C360
Sniper2_Behaviour_BTA_MountTurret::Sniper2_Behaviour_BTA_MountTurret(Axon_Brain &xBrain)
    : PARENT(SNIPER2_BEHAVIOUR_TYPE_BTA_MOUNTTURRET, xBrain)
{

}
// match: 0x0148C490
bool Sniper2_Behaviour_BTA_MountTurret::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{
    return (uBehaviourType == SNIPER2_BEHAVIOUR_TYPE_BTA_MOUNTTURRET) ? true : PARENT::IsBaseOrDerivativeOf(uBehaviourType);
}

// match: 0x0148C510
void Sniper2_Behaviour_BTA_MountTurret::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Sniper2_Behaviour_BTA_MountTurret::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);
}

// match: 0x0148C640
void Sniper2_Behaviour_BTA_MountTurret::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);
}
// match: 0x0148C6B0
bool Sniper2_Behaviour_BTA_MountTurret::Activate()
{
    bool bOk = Axon_Behaviour::Activate();

    if (GetProjectBrain().GetTurretToMountGuid() != ASURA_GUID_UNREGISTERED) {

        if (bOk) {

            GetProjectBrain().GetActor().SetStance(SNIPER2_STAND, NULL, true);


            Sniper2_Actor_MoveTestsHandler::AIMoveRequest(Sniper2_Actor_MoveTestsHandler::SNIPER2_MOUNT, GetProjectBrain().GetClientActor(), GetProjectBrain().GetTurretToMountGuid(), NULL, true);
            bOk = true;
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
// match: 0x0148C7C0
void Sniper2_Behaviour_BTA_MountTurret::PerFrameUpdate(const float fTimeslice)
{

    if (GetProjectBrain().GetActor().GetOccupiedTurretGuid() == GetProjectBrain().GetTurretToMountGuid()) {

        SetFinished(true);
        SetInError(false);
    }

    Axon_Behaviour::PerFrameUpdate(fTimeslice);
}
// match: 0x0148C870
Axon_Project_Brain &Sniper2_Behaviour_BTA_MountTurret::GetProjectBrain()
{
    return static_cast<Axon_Project_Brain &>(GetBrain());
}

// match: 0x0148C8C0
void Sniper2_Behaviour_BTA_MountTurret::RenderDebugInfo(Asura_Vector_2 &xTextPos)
{
    Axon_Behaviour::RenderDebugInfo(xTextPos);










    Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 0x1002u, "A: %s", GetParams().GetName());

    xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
}
