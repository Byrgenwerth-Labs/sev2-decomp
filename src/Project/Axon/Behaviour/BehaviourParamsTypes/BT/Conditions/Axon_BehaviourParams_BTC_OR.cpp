#include "Behaviour/BehaviourParamsTypes/BT/Conditions/Axon_BehaviourParams_BTC_OR.h"

#include "Behaviour/BehaviourTypes/BT/Conditions/Axon_Behaviour_BTC_Base.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Debugging/Asura_Assert.h"
































// match: 0x01868070
Axon_BehaviourParams_BTC_OR::Axon_BehaviourParams_BTC_OR(const unsigned int uBehaviourType) : PARENT(AXON_BP_TYPE_BTC_OR, uBehaviourType)
{
    m_xUpdatePeriod = Axon_Behaviour_BTC_Base::s_fUPDATE_PERIOD_ALWAYS;
}
// match: 0x01868240
bool Axon_BehaviourParams_BTC_OR::IsBaseOrDerivativeOf(const unsigned int uParamsType) const
{
    return (uParamsType == AXON_BP_TYPE_BTC_OR) ? true : PARENT::IsBaseOrDerivativeOf(uParamsType);
}
// match: 0x018682C0
void Axon_BehaviourParams_BTC_OR::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Axon_BehaviourParams_BTC_OR::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    if (uVersion < 1) {
        m_xUpdatePeriod = Axon_Behaviour_BTC_Base::s_fUPDATE_PERIOD_ALWAYS;
    }
}




// match: 0x01868410
void Axon_BehaviourParams_BTC_OR::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);
}
