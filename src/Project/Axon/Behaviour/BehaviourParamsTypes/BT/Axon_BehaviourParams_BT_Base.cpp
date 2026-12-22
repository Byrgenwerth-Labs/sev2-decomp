#include "Axon_BehaviourParams_BT_Base.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"


























// match: 0x01858A50
Axon_BehaviourParams_BT_Base::Axon_BehaviourParams_BT_Base(const unsigned int uParamsType, const unsigned int uBehaviourType)
    : PARENT(uParamsType, uBehaviourType)
{
}
// match: 0x01858B30
Axon_BehaviourParams_BT_Base::~Axon_BehaviourParams_BT_Base()
{
}

// match: 0x01858B90
void Axon_BehaviourParams_BT_Base::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION)
    {
        ASURA_ASSERTF(false, "Axon_BehaviourParams_BT_Base::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    if (uVersion == uCURRENT_CHUNK_VERSION)
    { // RULE-EXCEPTION: R17, compiled-out block of the current version: the $LN labels count it, the lines 51..56 leave its gap and the CRC is exact only with it
    }
}
// match: 0x01858CC0
void Axon_BehaviourParams_BT_Base::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    PARENT::WriteToChunkStream(xStream);
}

// match: 0x01858D30
bool Axon_BehaviourParams_BT_Base::IsBaseOrDerivativeOf(const unsigned int uParamsType) const
{
    return (uParamsType == AXON_BP_TYPE_BT_BASE) ? true : PARENT::IsBaseOrDerivativeOf(uParamsType);
}
