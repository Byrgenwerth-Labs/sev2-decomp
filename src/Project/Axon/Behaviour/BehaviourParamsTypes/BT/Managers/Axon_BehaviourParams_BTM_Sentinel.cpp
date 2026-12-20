#include "Axon_BehaviourParams_BTM_Sentinel.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_Types.h"
#include "Behaviour/BehaviourTypes/BT/Managers/Axon_Behaviour_BTM_Sentinel.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"






























// match: 0x01874C10
Axon_BehaviourParams_BTM_Sentinel::Axon_BehaviourParams_BTM_Sentinel(const unsigned int uBehaviourType)
    : PARENT(AXON_BEHAVIOUR_TYPE_BTM_SENTINEL, uBehaviourType)
{
    for (unsigned int u = 0; u < Axon_Behaviour_BTM_Sentinel::CSTT_NUM_SUB_TREE_TYPES; ++u) {
        m_auChildUniqueID[u] = 0;
    }
}

// match: 0x01874E00
bool Axon_BehaviourParams_BTM_Sentinel::IsBaseOrDerivativeOf(const unsigned int uParamsType) const
{
    return (uParamsType == AXON_BEHAVIOUR_TYPE_BTM_SENTINEL) ? true : PARENT::IsBaseOrDerivativeOf(uParamsType);
}
// match: 0x01874E80
void Axon_BehaviourParams_BTM_Sentinel::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {



        ASURA_ASSERTF(false, "Axon_BehaviourParams_BTM_Sentinel::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    unsigned int uNumCSTTs;
    xStream >> uNumCSTTs;

    for (unsigned int u = 0; u < uNumCSTTs && u < Axon_Behaviour_BTM_Sentinel::CSTT_NUM_SUB_TREE_TYPES; ++u) {
        unsigned int uUniqueID;
        xStream >> uUniqueID;
        m_auChildUniqueID[u] = uUniqueID;
    }
}



// match: 0x01875040
void Axon_BehaviourParams_BTM_Sentinel::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    PARENT::WriteToChunkStream(xStream);
    xStream << Axon_Behaviour_BTM_Sentinel::CSTT_NUM_SUB_TREE_TYPES;
    for (unsigned int u = 0; u < Axon_Behaviour_BTM_Sentinel::CSTT_NUM_SUB_TREE_TYPES; ++u) {
        xStream << m_auChildUniqueID[u];
    }
}
