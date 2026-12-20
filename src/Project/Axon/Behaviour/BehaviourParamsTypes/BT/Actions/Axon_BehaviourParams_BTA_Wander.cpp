#include "Axon_BehaviourParams_BTA_Wander.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"

// data: 0x01A1E5D4
const float fDEFAULT_WANDER_RANGE = 10.0f;
// data: 0x01A1E5D8
const float fDEFAULT_MIN_WAIT_TIME = 1.0f;
// data: 0x01A1E5DC
const float fDEFAULT_MAX_WAIT_TIME = 2.0f;

































// match: 0x018621B0
Axon_BehaviourParams_BTA_Wander::Axon_BehaviourParams_BTA_Wander(const unsigned int uBehaviourType)
    : PARENT(AXON_BP_TYPE_BTA_WANDER, uBehaviourType)
    , m_xBasePosition(Asura_Maths::ZeroVector3, Axon_MetaValue::METATYPE_BLACKBOARD_VAR_REF)
{
    m_fRadius = fDEFAULT_WANDER_RANGE;
    m_fMinWaitTime = fDEFAULT_MIN_WAIT_TIME;
    m_fMaxWaitTime = fDEFAULT_MAX_WAIT_TIME;
}



// match: 0x018623F0
bool Axon_BehaviourParams_BTA_Wander::IsBaseOrDerivativeOf(const unsigned int uParamsType) const
{
    return (uParamsType == AXON_BP_TYPE_BTA_WANDER) ? true : PARENT::IsBaseOrDerivativeOf(uParamsType);
}
// match: 0x01862470
void Axon_BehaviourParams_BTA_Wander::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Axon_BehaviourParams_BTA_Wander::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    if (uVersion == 3) {
        m_xBasePosition.ReadFromChunkStream(xStream);
        xStream >> m_fRadius;
        xStream >> m_fMinWaitTime;
        xStream >> m_fMaxWaitTime;
    } else if (uVersion == 2) {
        xStream >> m_fRadius;
        xStream >> m_fMinWaitTime;
        xStream >> m_fMaxWaitTime;
    } else if (uVersion == 1) {
        float fDuration;
        xStream >> fDuration;
        xStream >> m_fRadius;
        xStream >> m_fMinWaitTime;
        xStream >> m_fMaxWaitTime;
    } else if (uVersion == 0) {
        float fDuration;
        xStream >> fDuration;
        xStream >> m_fRadius;
        xStream.Skip(sizeof(Asura_Vector_3));
    }
}



// match: 0x01862710
void Axon_BehaviourParams_BTA_Wander::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    PARENT::WriteToChunkStream(xStream);
    m_xBasePosition.WriteToChunkStream(xStream);
    xStream << m_fRadius;
    xStream << m_fMinWaitTime;
    xStream << m_fMaxWaitTime;
}
