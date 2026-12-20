#include "Sniper2_BehaviourParams_BTA_CarTurret.h"
#include "Behaviour/Sniper2_BehaviourParam_Types.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"



















// match: 0x014B45E0
Sniper2_BehaviourParams_BTA_CarTurret::Sniper2_BehaviourParams_BTA_CarTurret(const unsigned int uBehaviourType)
    : PARENT(SNIPER2_BP_TYPE_BTA_CARTURRET, uBehaviourType)
    , m_bOnlyFireOnMessage(false)
    , m_bAimContinuously(false)
{
}

// match: 0x014B47B0
bool Sniper2_BehaviourParams_BTA_CarTurret::IsBaseOrDerivativeOf(const unsigned int uParamsType) const
{
    return (uParamsType == SNIPER2_BP_TYPE_BTA_CARTURRET) ? true : PARENT::IsBaseOrDerivativeOf(uParamsType);
}

// match: 0x014B4830
void Sniper2_BehaviourParams_BTA_CarTurret::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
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

// match: 0x014B4990
void Sniper2_BehaviourParams_BTA_CarTurret::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    PARENT::WriteToChunkStream(xStream);
    xStream << m_bOnlyFireOnMessage;
    xStream << m_bAimContinuously;
}
