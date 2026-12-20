#include "Behaviour/BehaviourParamsTypes/BT/Actions/Vehicle/Sniper2_BehaviourParams_BTA_TankTurret.h"
#include "Behaviour/Sniper2_Behaviour_Types.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"






















// match: 0x014B4E00
Sniper2_BehaviourParams_BTA_TankTurret::Sniper2_BehaviourParams_BTA_TankTurret(const unsigned int uBehaviourType)
    : PARENT(SNIPER2_BEHAVIOUR_TYPE_BTA_TANKTURRET, uBehaviourType), m_bOnlyFireOnMessage(false), m_bAimContinuously(false)
{
}
// match: 0x014B4FD0
bool Sniper2_BehaviourParams_BTA_TankTurret::IsBaseOrDerivativeOf(const unsigned int uParamsType) const
{
    return (uParamsType == SNIPER2_BEHAVIOUR_TYPE_BTA_TANKTURRET) ? true : PARENT::IsBaseOrDerivativeOf(uParamsType);
}

// match: 0x014B5050
void Sniper2_BehaviourParams_BTA_TankTurret::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Sniper2_BehaviourParams_BTA_FindPositionBehindNode::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);
    if (uVersion == 1) {
        xStream >> m_bOnlyFireOnMessage;
        xStream >> m_bAimContinuously;
    }
}



// match: 0x014B51B0
void Sniper2_BehaviourParams_BTA_TankTurret::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    PARENT::WriteToChunkStream(xStream);
    xStream << m_bOnlyFireOnMessage;
    xStream << m_bAimContinuously;
}
