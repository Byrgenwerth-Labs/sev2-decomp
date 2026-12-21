#include "Sniper2_Behaviour_BTA_DismountTurret.h"
#include "Behaviour/Sniper2_Behaviour_Types.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_Types.h"
#include "Core/BrainTypes/Axon_Project_Brain.h"
#include "Core/Axon_Brain.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ClientEntity_Actor.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ServerEntity_Actor.h"
#include "Actor/Sniper2_Actor_MoveTestsHandler.h"
#include "Network/Asura_Message.h"
#include "Rendering/Asura_Font_System.h"
#include "Behaviour/Axon_BehaviourParams.h"
#include "Inventory/Items/Weapons/Sniper2_InventoryWeapon_RangedWeapon.h"




























// match: 0x01486C90
// Sniper2_Behaviour_BTA_DismountTurret::Sniper2_Behaviour_BTA_DismountTurret
Sniper2_Behaviour_BTA_DismountTurret::Sniper2_Behaviour_BTA_DismountTurret(Axon_Brain &xBrain)
    : PARENT(SNIPER2_BEHAVIOUR_TYPE_BTA_DISMOUNTTURRET, xBrain), m_bCanTerminate(true)
{
}
// match: 0x01486DD0
bool Sniper2_Behaviour_BTA_DismountTurret::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{
    return (uBehaviourType == SNIPER2_BEHAVIOUR_TYPE_BTA_DISMOUNTTURRET) ? true : PARENT::IsBaseOrDerivativeOf(uBehaviourType);
}
// match: 0x01486E50
void Sniper2_Behaviour_BTA_DismountTurret::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Sniper2_Behaviour_BTA_DismountTurret::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);
}
// match: 0x01486F80
void Sniper2_Behaviour_BTA_DismountTurret::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);
}
// match: 0x01486FF0
bool Sniper2_Behaviour_BTA_DismountTurret::Activate()
{
    bool bOk = Axon_Behaviour::Activate();

    if (GetProjectBrain().GetTurretToMountGuid() != ASURA_GUID_UNREGISTERED) {

        if (bOk) {


            if (GetProjectBrain().GetActor().GetOccupiedTurretGuid() == GetProjectBrain().GetTurretToMountGuid()) {


                Sniper2_Actor_MoveTestsHandler::AIMoveRequest(Sniper2_Actor_MoveTestsHandler::SNIPER2_DISMOUNT, GetProjectBrain().GetClientActor(), ASURA_GUID_UNREGISTERED, NULL, true);

                GetProjectBrain().SetIsDismountingTurret(true);
                GetProjectBrain().ClearDismountTurretRequest();


                m_bCanTerminate = false;
            }
        }
    }




    else {


        bOk = false;
    }

    if (!bOk) {

        SetFinished(true);
        SetInError(true);
    }

    return bOk;
}
// match: 0x014871D0
bool Sniper2_Behaviour_BTA_DismountTurret::CanTerminate() const
{
    return m_bCanTerminate;
}
// match: 0x01487210
void Sniper2_Behaviour_BTA_DismountTurret::PerFrameUpdate(const float fTimeslice)
{
    const Sniper2_ClientEntity_Actor *pxOwnerClient = GetProjectBrain().GetClientActor();
    const bool bIsDismounting = (pxOwnerClient != NULL) && pxOwnerClient->IsDismounting();


    if (!bIsDismounting && GetProjectBrain().GetActor().GetOccupiedTurretGuid() == ASURA_GUID_UNREGISTERED) {


        m_bCanTerminate = true;

        GetProjectBrain().SetIsDismountingTurret(false);
        GetProjectBrain().SetTurretToMountGuid(ASURA_GUID_UNREGISTERED, false);

        SetFinished(true);
        SetInError(false);
    }

    Axon_Behaviour::PerFrameUpdate(fTimeslice);
}
// match: 0x01487340
Axon_Project_Brain &Sniper2_Behaviour_BTA_DismountTurret::GetProjectBrain()
{
    return static_cast<Axon_Project_Brain &>(GetBrain());
}

// match: 0x01487390
void Sniper2_Behaviour_BTA_DismountTurret::RenderDebugInfo(Asura_Vector_2 &xTextPos)
{
    Axon_Behaviour::RenderDebugInfo(xTextPos);










    Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 0x1002u, "A: %s", GetParams().GetName());

    xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
}
