#include "Axon_BehaviourParams_BTM_Reference.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_Types.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"










































// match: 0x01873AF0
Axon_BehaviourParams_BTM_Reference::Axon_BehaviourParams_BTM_Reference(const unsigned int uBehaviourType)
    : PARENT(AXON_BEHAVIOUR_TYPE_BTM_REFERENCE, uBehaviourType), m_bUseConditions(false)
{




    m_xReferences.Reserve(1u);
    m_xReferences.PushBack(ExpressionAndTarget());
}
// match: 0x01873DC0
bool Axon_BehaviourParams_BTM_Reference::IsBaseOrDerivativeOf(const unsigned int uParamsType) const
{
    return (uParamsType == AXON_BEHAVIOUR_TYPE_BTM_REFERENCE) ? true : PARENT::IsBaseOrDerivativeOf(uParamsType);
}
// match: 0x01873E40
void Axon_BehaviourParams_BTM_Reference::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Axon_BehaviourParams_BTM_Reference::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    m_xReferences.Clear();
    if (uVersion == 1u) {
        unsigned int uNumEntries;
        xStream >> uNumEntries;
        m_xReferences.Reserve(uNumEntries);
        while (uNumEntries--) {
            m_xReferences.PushBack(ExpressionAndTarget());
            m_xReferences.GetBack()->m_xExpression.ReadFromChunkStream(xStream);
            xStream >> m_xReferences.GetBack()->m_uTargetBTHash;
        }
        xStream >> m_bUseConditions;
    } else {
        m_xReferences.Reserve(1u);
        ExpressionAndTarget xEnT;
        xStream >> xEnT.m_uTargetBTHash;
        m_xReferences.PushBack(xEnT);
    }
}







// match: 0x018740C0
void Axon_BehaviourParams_BTM_Reference::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    PARENT::WriteToChunkStream(xStream);
    xStream << m_xReferences.GetSize();
    for (ReferenceCollection::ConstIterator xIter = m_xReferences.GetBegin(); xIter.IsIterating(); xIter.Next()) {
        xIter.GetData().m_xExpression.WriteToChunkStream(xStream);
        xStream << xIter.GetData().m_uTargetBTHash;
    }
    xStream << m_bUseConditions;
}
