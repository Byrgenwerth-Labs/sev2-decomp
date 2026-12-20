#include "Axon_Behaviour_BTA_Base.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"























// match: 0x01813800
Axon_Behaviour_BTA_Base::Axon_Behaviour_BTA_Base(const unsigned int uBehaviourType, Axon_Brain &xBrain) : PARENT(uBehaviourType, xBrain)
{
}
// match: 0x018138E0
void Axon_Behaviour_BTA_Base::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Axon_Behaviour_BTA_Base::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);
}

// match: 0x01813A10
void Axon_Behaviour_BTA_Base::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    PARENT::WriteToChunkStream(xStream);
}

// match: 0x01813A80
Axon_Behaviour::CanRunResult Axon_Behaviour_BTA_Base::CanRun()
{
    Axon_Behaviour::CanRunResult eParentResult = PARENT::CanRun();
    if (eParentResult != KEEP_EVALUATING) {
        return eParentResult;
    }
    return CAN_RUN;
}

// match: 0x01813AF0
bool Axon_Behaviour_BTA_Base::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{
    return (uBehaviourType == AXON_BEHAVIOUR_TYPE_BTA_BASE) ? true : PARENT::IsBaseOrDerivativeOf(uBehaviourType);
}
