#include "Axon_BehaviourParams_BTC_AND.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_Types.h"
#include "Behaviour/BehaviourTypes/BT/Conditions/Axon_Behaviour_BTC_Base.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
































// match: 0x018627D0
Axon_BehaviourParams_BTC_AND::Axon_BehaviourParams_BTC_AND(const unsigned int uBehaviourType)
    : PARENT(AXON_BEHAVIOUR_TYPE_BTC_AND, uBehaviourType)
{
    m_xUpdatePeriod = Axon_Behaviour_BTC_Base::s_fUPDATE_PERIOD_ALWAYS;
}
// match: 0x018629A0
bool Axon_BehaviourParams_BTC_AND::IsBaseOrDerivativeOf(const unsigned int uParamsType) const
{
    return (uParamsType == AXON_BEHAVIOUR_TYPE_BTC_AND) ? true : PARENT::IsBaseOrDerivativeOf(uParamsType);
}
// match: 0x01862A20
void Axon_BehaviourParams_BTC_AND::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Axon_BehaviourParams_BTC_AND::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    if (uVersion < 1) {
        m_xUpdatePeriod = Axon_Behaviour_BTC_Base::s_fUPDATE_PERIOD_ALWAYS;
    }
}



// match: 0x01862B70
void Axon_BehaviourParams_BTC_AND::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    PARENT::WriteToChunkStream(xStream);
}
