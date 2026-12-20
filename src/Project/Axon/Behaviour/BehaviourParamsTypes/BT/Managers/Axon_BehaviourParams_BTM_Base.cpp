#include "Axon_BehaviourParams_BTM_Base.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_Types.h"
#include "Behaviour/BehaviourTypes/BT/Managers/Axon_Behaviour_BTM_Base.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"










































// match: 0x01870F80
Axon_BehaviourParams_BTM_Base::Axon_BehaviourParams_BTM_Base(const unsigned int uParamsType, const unsigned int uBehaviourType)
    : PARENT(uParamsType, uBehaviourType), m_iExecutionPolicy(Axon_Behaviour_BTM_Base::EXECUTE_UNTIL_FAILURE)
{
}
// match: 0x01871070
bool Axon_BehaviourParams_BTM_Base::IsBaseOrDerivativeOf(const unsigned int uParamsType) const
{
    return (uParamsType == AXON_BEHAVIOUR_TYPE_BTM_BASE) ? true : PARENT::IsBaseOrDerivativeOf(uParamsType);
}
// match: 0x018710F0
void Axon_BehaviourParams_BTM_Base::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Axon_BehaviourParams_BTM_Base::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    if (uVersion == 0) {
        xStream >> m_iExecutionPolicy;
    }
}

// match: 0x01871240
void Axon_BehaviourParams_BTM_Base::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    PARENT::WriteToChunkStream(xStream);

    xStream << m_iExecutionPolicy;
}
