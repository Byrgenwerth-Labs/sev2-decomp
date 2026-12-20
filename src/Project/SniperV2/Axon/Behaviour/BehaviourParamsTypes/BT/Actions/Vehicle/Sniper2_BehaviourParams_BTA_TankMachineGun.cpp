#include "Sniper2_BehaviourParams_BTA_TankMachineGun.h"
#include "Behaviour/Sniper2_Behaviour_Types.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"




















// match: 0x014B4A20
Sniper2_BehaviourParams_BTA_TankMachineGun::Sniper2_BehaviourParams_BTA_TankMachineGun(const unsigned int uBehaviourType)
    : PARENT(SNIPER2_BEHAVIOUR_TYPE_BTA_TANKMACHINEGUN, uBehaviourType)
{
}

// match: 0x014B4BE0
bool Sniper2_BehaviourParams_BTA_TankMachineGun::IsBaseOrDerivativeOf(const unsigned int uParamsType) const
{
    return (uParamsType == SNIPER2_BEHAVIOUR_TYPE_BTA_TANKMACHINEGUN) ? true : PARENT::IsBaseOrDerivativeOf(uParamsType);
}
// match: 0x014B4C60
void Sniper2_BehaviourParams_BTA_TankMachineGun::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Sniper2_BehaviourParams_BTA_FindPositionBehindNode::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);
}
// match: 0x014B4D90
void Sniper2_BehaviourParams_BTA_TankMachineGun::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    PARENT::WriteToChunkStream(xStream);
}
