#include "Axon_BehaviourParams_BTA_ExitGamescene.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_Types.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"



























// match: 0x0185BAD0
Axon_BehaviourParams_BTA_ExitGamescene::Axon_BehaviourParams_BTA_ExitGamescene(const unsigned int uBehaviourType)
    : PARENT(AXON_BEHAVIOUR_TYPE_BTA_EXIT_GAMESCENE, uBehaviourType), m_bPreserveMomentum(false)
{
}
// match: 0x0185BC90
bool Axon_BehaviourParams_BTA_ExitGamescene::IsBaseOrDerivativeOf(const unsigned int uParamsType) const
{
    return (uParamsType == AXON_BEHAVIOUR_TYPE_BTA_EXIT_GAMESCENE) ? true : PARENT::IsBaseOrDerivativeOf(uParamsType);
}
// match: 0x0185BD10
void Axon_BehaviourParams_BTA_ExitGamescene::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_Chunk_Stream_ReadHelper<0> xReadHelper(xStream);

    if (!xReadHelper.ReadAndCheckVersion(uCURRENT_CHUNK_VERSION)) {
        ASURA_ASSERTF(false, "Axon_BehaviourParams_BTA_ExitGamescene::ReadFromChunkStream - unhandled chunk version (%u)", xReadHelper.GetVersion());
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    xReadHelper.Read(1, m_bPreserveMomentum);
}

// match: 0x0185BE70
void Axon_BehaviourParams_BTA_ExitGamescene::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    PARENT::WriteToChunkStream(xStream);
    xStream << m_bPreserveMomentum;
}
