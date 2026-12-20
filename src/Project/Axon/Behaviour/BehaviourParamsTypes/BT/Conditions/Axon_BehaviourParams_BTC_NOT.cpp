#include "Axon_BehaviourParams_BTC_NOT.h"
#include "Behaviour/BehaviourTypes/BT/Conditions/Axon_Behaviour_BTC_Base.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"


































// match: 0x01867C60
Axon_BehaviourParams_BTC_NOT::Axon_BehaviourParams_BTC_NOT(const unsigned int uBehaviourType) : PARENT(AXON_BP_TYPE_BTC_NOT, uBehaviourType)
{
    m_xUpdatePeriod = Axon_Behaviour_BTC_Base::s_fUPDATE_PERIOD_ALWAYS;
}
// match: 0x01867E30
bool Axon_BehaviourParams_BTC_NOT::IsBaseOrDerivativeOf(const unsigned int uParamsType) const
{
    return (uParamsType == AXON_BP_TYPE_BTC_NOT) ? true : PARENT::IsBaseOrDerivativeOf(uParamsType);
}
// match: 0x01867EB0
void Axon_BehaviourParams_BTC_NOT::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Axon_BehaviourParams_BTC_NOT::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    if (uVersion < 1) {
        m_xUpdatePeriod = Axon_Behaviour_BTC_Base::s_fUPDATE_PERIOD_ALWAYS;
    }
}



// match: 0x01868000
void Axon_BehaviourParams_BTC_NOT::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    PARENT::WriteToChunkStream(xStream);
}
