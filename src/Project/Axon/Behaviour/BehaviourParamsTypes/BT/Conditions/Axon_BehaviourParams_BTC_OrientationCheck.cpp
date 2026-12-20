#include "Axon_BehaviourParams_BTC_OrientationCheck.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_Types.h"
#include "Behaviour/BehaviourTypes/BT/Conditions/Axon_Behaviour_BTC_OrientationCheck.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"












































// match: 0x01868480
Axon_BehaviourParams_BTC_OrientationCheck::Axon_BehaviourParams_BTC_OrientationCheck(const unsigned int uBehaviourType)
    : PARENT(AXON_BEHAVIOUR_TYPE_BTC_ORIENTATION_CHECK, uBehaviourType)
    , m_iOrientationCheckMode(Axon_Behaviour_BTC_OrientationCheck::OCM_TOWARDS_POSITION)
    , m_xPositionOrOrientation(Asura_Maths::ZeroVector3)
    , m_xTolerance(1.0f)
    , m_bResolveToPlane(true)
{
}




// match: 0x01868700
bool Axon_BehaviourParams_BTC_OrientationCheck::IsBaseOrDerivativeOf(const unsigned int uParamsType) const
{
    return (uParamsType == AXON_BEHAVIOUR_TYPE_BTC_ORIENTATION_CHECK) ? true : PARENT::IsBaseOrDerivativeOf(uParamsType);
}
// match: 0x01868780
void Axon_BehaviourParams_BTC_OrientationCheck::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Axon_BehaviourParams_BTC_OrientationCheck::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    if (uVersion == 0) {
        xStream >> m_iOrientationCheckMode;
        m_xPositionOrOrientation.ReadFromChunkStream(xStream);
        m_xTolerance.ReadFromChunkStream(xStream);
        xStream >> m_bResolveToPlane;
    }
}

// match: 0x01868900
void Axon_BehaviourParams_BTC_OrientationCheck::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    PARENT::WriteToChunkStream(xStream);
    xStream << m_iOrientationCheckMode;
    m_xPositionOrOrientation.WriteToChunkStream(xStream);
    m_xTolerance.WriteToChunkStream(xStream);
    xStream << m_bResolveToPlane;
}
