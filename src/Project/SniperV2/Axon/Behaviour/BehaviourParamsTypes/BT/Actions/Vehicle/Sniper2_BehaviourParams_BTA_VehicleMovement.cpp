#include "Behaviour/BehaviourParamsTypes/BT/Actions/Vehicle/Sniper2_BehaviourParams_BTA_VehicleMovement.h"

#include "Behaviour/Sniper2_BehaviourParam_Types.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Debugging/Asura_Assert.h"























// match: 0x014B5240
Sniper2_BehaviourParams_BTA_VehicleMovement::Sniper2_BehaviourParams_BTA_VehicleMovement(const unsigned int uBehaviourType)
    : PARENT(SNIPER2_BP_TYPE_BTA_VEHICLEMOVEMENT, uBehaviourType)
    , m_bTurnToMGThreat(true)
{
}

// match: 0x014B5410
bool Sniper2_BehaviourParams_BTA_VehicleMovement::IsBaseOrDerivativeOf(const unsigned int uParamsType) const
{
    return (uParamsType == SNIPER2_BP_TYPE_BTA_VEHICLEMOVEMENT) ? true : PARENT::IsBaseOrDerivativeOf(uParamsType);
}
// match: 0x014B5490
void Sniper2_BehaviourParams_BTA_VehicleMovement::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Sniper2_BehaviourParams_BTA_FindPositionBehindNode::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    if (uVersion >= 1) {
        xStream >> m_bTurnToMGThreat;
    }
}

// match: 0x014B55E0
void Sniper2_BehaviourParams_BTA_VehicleMovement::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);

    xStream << m_bTurnToMGThreat;
}
