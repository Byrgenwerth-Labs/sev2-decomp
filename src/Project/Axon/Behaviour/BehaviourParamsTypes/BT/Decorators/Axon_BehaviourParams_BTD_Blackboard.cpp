#include "Behaviour/BehaviourParamsTypes/BT/Decorators/Axon_BehaviourParams_BTD_Blackboard.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"






































// match: 0x0186BD80
// Axon_BehaviourParams_BTD_Blackboard::Axon_BehaviourParams_BTD_Blackboard
Axon_BehaviourParams_BTD_Blackboard::Axon_BehaviourParams_BTD_Blackboard(const unsigned int uBehaviourType)
    : PARENT(AXON_BP_TYPE_BTD_BLACKBOARD, uBehaviourType), m_pxBlackboard(NULL)
{
}
// match: 0x0186BF00
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
Axon_BehaviourParams_BTD_Blackboard::~Axon_BehaviourParams_BTD_Blackboard() {
    delete m_pxBlackboard;
}
// match: 0x0186BFB0
bool Axon_BehaviourParams_BTD_Blackboard::IsBaseOrDerivativeOf(const unsigned int uParamsType) const
{
    return (uParamsType == AXON_BP_TYPE_BTD_BLACKBOARD) ? true : PARENT::IsBaseOrDerivativeOf(uParamsType);
}
// match: 0x0186C030
void Axon_BehaviourParams_BTD_Blackboard::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION)
    {
        ASURA_ASSERTF(false, "Axon_BehaviourParams_BTD_Blackboard::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    if (uVersion == 0u)
    {
        bool bSavedBlackboard;
        xStream >> bSavedBlackboard;
        if (bSavedBlackboard)
        {
            m_pxBlackboard = new Asura_Blackboard;
            if (m_pxBlackboard != NULL)
            {
                m_pxBlackboard->ReadFromChunkStream(xStream);
            }
        }
    }
}
// match: 0x0186C230
void Axon_BehaviourParams_BTD_Blackboard::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);

    if (m_pxBlackboard != NULL)
    {
        xStream << true;
        m_pxBlackboard->WriteToChunkStream(xStream);

        return;
    }
    xStream << false;

}
