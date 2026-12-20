#include "Axon_BehaviourParams_BTA_PlayDialogue.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"









































// match: 0x0185E680
Axon_BehaviourParams_BTA_PlayDialogue::Axon_BehaviourParams_BTA_PlayDialogue(const unsigned int uBehaviourType)
    : PARENT(AXON_BP_TYPE_BTA_PLAY_DIALOGUE, uBehaviourType)
    , m_xDialogueMeta(Asura_Hash_ID_Wrapper(0u, ASURA_HASH_RT_DIALOGUEEVENT))
    , m_uFlags(0)
{
}

// match: 0x0185E8A0
bool Axon_BehaviourParams_BTA_PlayDialogue::IsBaseOrDerivativeOf(const unsigned int uParamsType) const
{
    return (uParamsType == AXON_BP_TYPE_BTA_PLAY_DIALOGUE) ? true : PARENT::IsBaseOrDerivativeOf(uParamsType);
}

// match: 0x0185E920
void Axon_BehaviourParams_BTA_PlayDialogue::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    if (uVersion == 0) {
        m_xDialogueMeta.ReadFromChunkStream(xStream);
    }

    Asura_ReadFromStream_Bitfield_Wrapper<unsigned int> xReadBitfieldWrapper(m_uFlags);
    xStream >> xReadBitfieldWrapper;
}

// match: 0x0185EAB0
void Axon_BehaviourParams_BTA_PlayDialogue::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    PARENT::WriteToChunkStream(xStream);
    m_xDialogueMeta.WriteToChunkStream(xStream);

    Asura_WriteToStream_Bitfield_Wrapper<unsigned int> xWriteBitfieldWrapper(m_uFlags);
    xWriteBitfieldWrapper.Add(m_bWaitForDialogueCompletion, 1);
    xStream << xWriteBitfieldWrapper;
}
