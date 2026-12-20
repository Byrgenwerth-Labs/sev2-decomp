#include "Behaviour/BehaviourParamsTypes/BT/Conditions/Axon_BehaviourParams_BTC_LookDirectionCheck.h"

#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Debugging/Asura_Assert.h"




































// match: 0x018670B0
Axon_BehaviourParams_BTC_LookDirectionCheck::Axon_BehaviourParams_BTC_LookDirectionCheck(const unsigned int uBehaviourType)
    : PARENT(AXON_BP_TYPE_BTC_LOOK_DIRECTION_CHECK, uBehaviourType)
    , m_xPosition(Asura_Maths::ZeroVector3, Axon_MetaValue::METATYPE_BLACKBOARD_VAR_REF)
    , m_xTolerance(1.0f, Axon_MetaValue::METATYPE_BLACKBOARD_VAR_REF)
{
}




// match: 0x01867320
bool Axon_BehaviourParams_BTC_LookDirectionCheck::IsBaseOrDerivativeOf(const unsigned int uParamsType) const
{
    return (uParamsType == AXON_BP_TYPE_BTC_LOOK_DIRECTION_CHECK) ? true : PARENT::IsBaseOrDerivativeOf(uParamsType);
}
// match: 0x018673A0
void Axon_BehaviourParams_BTC_LookDirectionCheck::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Axon_BehaviourParams_BTC_LookDirectionCheck::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    if (uVersion == 0) {
        m_xPosition.ReadFromChunkStream(xStream);
        m_xTolerance.ReadFromChunkStream(xStream);
    }
}

// match: 0x01867500
void Axon_BehaviourParams_BTC_LookDirectionCheck::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);

    m_xPosition.WriteToChunkStream(xStream);
    m_xTolerance.WriteToChunkStream(xStream);
}
