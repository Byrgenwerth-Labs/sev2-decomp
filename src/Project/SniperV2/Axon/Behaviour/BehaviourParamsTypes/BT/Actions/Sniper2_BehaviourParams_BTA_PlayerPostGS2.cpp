#include "Sniper2_BehaviourParams_BTA_PlayerPostGS2.h"
#include "Behaviour/Sniper2_Behaviour_Types.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"



















// match: 0x014B07D0
Sniper2_BehaviourParams_BTA_PlayerPostGS2::Sniper2_BehaviourParams_BTA_PlayerPostGS2(const unsigned int uBehaviourType)
    : PARENT(SNIPER2_BEHAVIOUR_TYPE_BTA_PLAYERPOSTGS2, uBehaviourType)
{
}
// match: 0x014B0990
bool Sniper2_BehaviourParams_BTA_PlayerPostGS2::IsBaseOrDerivativeOf(const unsigned int uParamsType) const
{
    return (uParamsType == SNIPER2_BEHAVIOUR_TYPE_BTA_PLAYERPOSTGS2) || PARENT::IsBaseOrDerivativeOf(uParamsType);
}
// match: 0x014B0A20
void Sniper2_BehaviourParams_BTA_PlayerPostGS2::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {


        ASURA_ASSERTF(false, "Sniper2_BehaviourParams_BTA_PlayerPostGS2::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);
}
// match: 0x014B0B50
void Sniper2_BehaviourParams_BTA_PlayerPostGS2::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    PARENT::WriteToChunkStream(xStream);
}
