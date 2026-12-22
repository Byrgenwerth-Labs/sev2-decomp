#include "Sniper2_BehaviourParams_BTA_PlayDialogue.h"
#include "Behaviour/Sniper2_BehaviourParam_Types.h"
#include "Core/BrainTypes/Axon_Project_Brain.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_Enum_Wrapper.h"

































// match: 0x014B0360
Sniper2_BehaviourParams_BTA_PlayDialogue::Sniper2_BehaviourParams_BTA_PlayDialogue(const unsigned int uBehaviourType)
    : PARENT(SNIPER2_BP_TYPE_BTA_PLAY_DIALOGUE, uBehaviourType)
    , m_xDialogueTypeValue(Asura_Enum_Wrapper(0, 0x570A73FA), Axon_MetaValue::METATYPE_BLACKBOARD_VAR_REF)
{




}
// match: 0x014B0580
bool Sniper2_BehaviourParams_BTA_PlayDialogue::IsBaseOrDerivativeOf(const unsigned int uParamsType) const
{
    return (uParamsType == SNIPER2_BP_TYPE_BTA_PLAY_DIALOGUE) ? true : PARENT::IsBaseOrDerivativeOf(uParamsType);
}
// match: 0x014B0600
void Sniper2_BehaviourParams_BTA_PlayDialogue::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Sniper2_BehaviourParams_BTA_PlayDialogue::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    if (uVersion >= 1) {
        m_xDialogueTypeValue.ReadFromChunkStream(xStream);
    }
}



// match: 0x014B0750
void Sniper2_BehaviourParams_BTA_PlayDialogue::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);

    m_xDialogueTypeValue.WriteToChunkStream(xStream);
}
