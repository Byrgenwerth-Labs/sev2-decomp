#include "Behaviour/BehaviourParamsTypes/BT/Actions/Axon_BehaviourParams_BTA_TeleportTo.h"

#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Debugging/Asura_Assert.h"



































// match: 0x018604A0
Axon_BehaviourParams_BTA_TeleportTo::Axon_BehaviourParams_BTA_TeleportTo(const unsigned int uBehaviourType)
    : PARENT(AXON_BP_TYPE_BTA_TELEPORT_TO, uBehaviourType)
    , m_xTeleportToPosition(Asura_Maths::ZeroVector3, Axon_MetaValue::METATYPE_BLACKBOARD_VAR_REF)
    , m_xTeleportToOrientation(Asura_Maths::IdentityQuat, Axon_MetaValue::METATYPE_BLACKBOARD_VAR_REF)
    , m_bUseOrientation(false)
{
}




// match: 0x01860700
bool Axon_BehaviourParams_BTA_TeleportTo::IsBaseOrDerivativeOf(const unsigned int uParamsType) const
{
    return (uParamsType == AXON_BP_TYPE_BTA_TELEPORT_TO) ? true : PARENT::IsBaseOrDerivativeOf(uParamsType);
}
// match: 0x01860780
void Axon_BehaviourParams_BTA_TeleportTo::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Axon_BehaviourParams_BTA_TeleportTo::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    if (uVersion == 6) {
        m_xTeleportToPosition.ReadFromChunkStream(xStream);
        m_xTeleportToOrientation.ReadFromChunkStream(xStream);
        xStream >> m_bUseOrientation;
    }
}

// match: 0x018608F0
void Axon_BehaviourParams_BTA_TeleportTo::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);

    m_xTeleportToPosition.WriteToChunkStream(xStream);
    m_xTeleportToOrientation.WriteToChunkStream(xStream);
    xStream << m_bUseOrientation;
}
