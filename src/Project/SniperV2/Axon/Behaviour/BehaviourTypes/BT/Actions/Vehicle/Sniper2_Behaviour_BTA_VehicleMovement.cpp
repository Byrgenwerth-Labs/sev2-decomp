#include "Sniper2_Behaviour_BTA_VehicleMovement.h"
#include "Behaviour/Sniper2_Behaviour_Types.h"
#include "Behaviour/BehaviourTypes/Sniper2_Behaviour_Tank_Movement.h"
#include "Behaviour/BehaviourTypes/Sniper2_Behaviour_Truck_Movement.h"
#include "Behaviour/BehaviourParamsTypes/BT/Actions/Vehicle/Sniper2_BehaviourParams_BTA_VehicleMovement.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/BrainTypes/Sniper2_Brain_Vehicle.h"
#include "Debugging/Asura_Assert.h"
#include "Entity/PhysicalObject/Vehicle/Sniper2_ServerEntity_Vehicle.h"
#include "Entity/Sniper2_Entity_Classification.h"
#include "Rendering/Asura_Font_System.h"















// match: 0x014A43B0
// Sniper2_Behaviour_BTA_VehicleMovement::Sniper2_Behaviour_BTA_VehicleMovement
Sniper2_Behaviour_BTA_VehicleMovement::Sniper2_Behaviour_BTA_VehicleMovement(Sniper2_Brain_Vehicle &xBrain)
    : PARENT(SNIPER2_BEHAVIOUR_TYPE_BTA_VEHICLEMOVEMENT, xBrain), m_xVehicleBrain(xBrain), m_pxTankMovementChild(NULL), m_pxTruckMovementChild(NULL)
{

}
// match: 0x014A4500
bool Sniper2_Behaviour_BTA_VehicleMovement::Activate()
{
    bool bOK = Axon_Behaviour::Activate();

    const Axon_BehaviourParams &xParams = GetParams();

    bool bTurnToFaceMGThreat = true;

    if (xParams.IsBaseOrDerivativeOf(AXON_BEHAVIOUR_TYPE_MOVEMENT)) { // BUG: tests type 5 (guess: AXON_BEHAVIOUR_TYPE_MOVEMENT); no params type is 5 (these params are 1018), so this never runs

        const Sniper2_BehaviourParams_BTA_VehicleMovement &xTTParams = static_cast<const Sniper2_BehaviourParams_BTA_VehicleMovement &>(xParams);

        bTurnToFaceMGThreat = xTTParams.m_bTurnToMGThreat;
    }

    if (GetVehicleBrain().GetOwnerVehicle()->GetClassification() == SNIPER2_ENTITYCLASS_TANK) {

        m_pxTankMovementChild = static_cast<Sniper2_Behaviour_Tank_Movement *>(CreateChildWithType(AXON_BEHAVIOUR_TYPE_MOVEMENT, NULL, true));

        if (m_pxTankMovementChild == NULL) {


            bOK = false;
        }
        else
        {
            m_pxTankMovementChild->SetShouldTurnToFaceMGThreat(bTurnToFaceMGThreat);
        }
    }
    else if (GetVehicleBrain().GetOwnerVehicle()->GetClassification() != SNIPER2_ENTITYCLASS_TANK) {

        m_pxTruckMovementChild = static_cast<Sniper2_Behaviour_Truck_Movement *>(CreateChildWithType(AXON_BEHAVIOUR_TYPE_MOVEMENT, NULL, true));

        if (m_pxTruckMovementChild == NULL) {


            bOK = false;
        }
    }

    return bOK;
}
// match: 0x014A4750
bool Sniper2_Behaviour_BTA_VehicleMovement::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{
    return (uBehaviourType == SNIPER2_BEHAVIOUR_TYPE_BTA_VEHICLEMOVEMENT) ? true : PARENT::IsBaseOrDerivativeOf(uBehaviourType);
}
// match: 0x014A47D0
void Sniper2_Behaviour_BTA_VehicleMovement::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Sniper2_Behaviour_BTA_FindPositionBehindNode::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);
}
// match: 0x014A4900
void Sniper2_Behaviour_BTA_VehicleMovement::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);
}
// match: 0x014A4970
// Sniper2_Behaviour_BTA_VehicleMovement::RenderDebugInfo
void Sniper2_Behaviour_BTA_VehicleMovement::RenderDebugInfo(Asura_Vector_2 &xTextPos)
{
    Axon_Behaviour::RenderDebugInfo(xTextPos);


    Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 2u, "A: Vehicle Movement ");
    xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
}
