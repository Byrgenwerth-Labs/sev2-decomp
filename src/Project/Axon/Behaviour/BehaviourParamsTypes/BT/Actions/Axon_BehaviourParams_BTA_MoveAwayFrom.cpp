#include "Behaviour/BehaviourParamsTypes/BT/Actions/Axon_BehaviourParams_BTA_MoveAwayFrom.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_Types.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"

// data: 0x01A1D72C
const float fDEFAULT_MAXIMUM_RANGE = 10.0f;











































// match: 0x0185D570
Axon_BehaviourParams_BTA_MoveAwayFrom::Axon_BehaviourParams_BTA_MoveAwayFrom(const unsigned int uBehaviourType)
    : PARENT(AXON_BEHAVIOUR_TYPE_BTA_MOVE_AWAY_FROM, uBehaviourType)
    , m_xSource(Asura_Maths::ZeroVector3, Axon_MetaValue::METATYPE_BLACKBOARD_VAR_REF)
    , m_xMaximumRange(fDEFAULT_MAXIMUM_RANGE, Axon_MetaValue::METATYPE_BLACKBOARD_VAR_REF)
{
    SetRequestUpdateOnFinish(true);
}



// match: 0x0185D7D0
bool Axon_BehaviourParams_BTA_MoveAwayFrom::IsBaseOrDerivativeOf(const unsigned int uParamsType) const
{
    return (uParamsType == AXON_BEHAVIOUR_TYPE_BTA_MOVE_AWAY_FROM) ? true : PARENT::IsBaseOrDerivativeOf(uParamsType);
}
// match: 0x0185D850
void Axon_BehaviourParams_BTA_MoveAwayFrom::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Axon_BehaviourParams_BTA_MoveAwayFrom::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);
    if (uVersion == 1 || uVersion == 0) {
        m_xSource.ReadFromChunkStream(xStream);
        m_xMaximumRange.ReadFromChunkStream(xStream);
    }
    if (uVersion == 0) {
        SetRequestUpdateOnFinish(true);
    }
}






// match: 0x0185D9C0
void Axon_BehaviourParams_BTA_MoveAwayFrom::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    PARENT::WriteToChunkStream(xStream);
    m_xSource.WriteToChunkStream(xStream);
    m_xMaximumRange.WriteToChunkStream(xStream);
}
