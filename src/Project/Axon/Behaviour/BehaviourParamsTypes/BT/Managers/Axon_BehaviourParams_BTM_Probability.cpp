#include "Axon_BehaviourParams_BTM_Probability.h"
#include "Behaviour/BehaviourTypes/BT/Managers/Axon_Behaviour_BTM_Base.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"































// match: 0x01872040
Axon_BehaviourParams_BTM_Probability::Axon_BehaviourParams_BTM_Probability(const unsigned int uBehaviourType)
    : PARENT(AXON_BP_TYPE_BTM_PROBABILITY, uBehaviourType)
    , m_xChildWeights(8)
{
    m_iExecutionPolicy = Axon_Behaviour_BTM_Base::EXECUTE_ONE;
}

// match: 0x01872230
bool Axon_BehaviourParams_BTM_Probability::IsBaseOrDerivativeOf(const unsigned int uParamsType) const
{
    return (uParamsType == AXON_BP_TYPE_BTM_PROBABILITY) ? true : PARENT::IsBaseOrDerivativeOf(uParamsType);
}

// match: 0x018722B0
void Axon_BehaviourParams_BTM_Probability::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Axon_BehaviourParams_BTM_Probability::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    if (m_iExecutionPolicy == Axon_Behaviour_BTM_Base::EXECUTE_ALL) {
        m_iExecutionPolicy = Axon_Behaviour_BTM_Base::EXECUTE_ONE;


        ASURA_ASSERTF(false, "Changed Probability manager '%s' to use EXECUTE_ONE execution scheme.", GetName());
    }

    if (uVersion == 1) {
        unsigned int uNumWeights;
        xStream >> uNumWeights;

        for (unsigned int u = 0; u < uNumWeights; ++u) {
            unsigned int uPerTreeUniqueID;
            xStream >> uPerTreeUniqueID;

            Axon_MetaValue xMetaValue;
            xMetaValue.ReadFromChunkStream(xStream);
            m_xChildWeights.Insert(uPerTreeUniqueID, xMetaValue);
        }
    } else if (uVersion == 0) {
        unsigned int uNumWeights;
        xStream >> uNumWeights;

        Axon_BehaviourParams *pxChild = GetChild();
        unsigned int u = 0;
        while (pxChild != NULL && u < uNumWeights) {
            float fChildWeight;
            xStream >> fChildWeight;

            Axon_MetaValue xMetaValue;
            xMetaValue.ForceValue(fChildWeight);
            xMetaValue.ForceMetaType(Axon_MetaValue::METATYPE_CONSTANT);
            m_xChildWeights.Insert(pxChild->GetPerTreeUniqueID(), xMetaValue);

            pxChild = pxChild->GetSibling();
            ++u;
        }
    }
}

// match: 0x018726F0
void Axon_BehaviourParams_BTM_Probability::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    PARENT::WriteToChunkStream(xStream);
    xStream << m_xChildWeights.GetSize();

    for (ChildWeightCollection::ConstIterator xIter = m_xChildWeights.BeginIteration(); xIter.IsIterating(); xIter.Next()) {
        xStream << xIter.GetKey();
        xIter.GetData().WriteToChunkStream(xStream);
    }
}
