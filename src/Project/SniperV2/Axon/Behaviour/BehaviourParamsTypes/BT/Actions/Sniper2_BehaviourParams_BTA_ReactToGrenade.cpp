#include "Behaviour/BehaviourParamsTypes/BT/Actions/Sniper2_BehaviourParams_BTA_ReactToGrenade.h"
#include "Behaviour/Sniper2_Behaviour_Types.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"

























// match: 0x014B12B0
Sniper2_BehaviourParams_BTA_ReactToGrenade::Sniper2_BehaviourParams_BTA_ReactToGrenade(const unsigned int uBehaviourType)
    : PARENT(SNIPER2_BEHAVIOUR_TYPE_BTA_REACTTOGRENADE, uBehaviourType)
{
}

// match: 0x014B1470
bool Sniper2_BehaviourParams_BTA_ReactToGrenade::IsBaseOrDerivativeOf(const unsigned int uParamsType) const
{
    return (uParamsType == SNIPER2_BEHAVIOUR_TYPE_BTA_REACTTOGRENADE) ? true : PARENT::IsBaseOrDerivativeOf(uParamsType);
}

// match: 0x014B14F0
void Sniper2_BehaviourParams_BTA_ReactToGrenade::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_Chunk_Stream_ReadHelper<uCURRENT_CHUNK_VERSION> xReadHelper(xStream);
    if (!xReadHelper.ReadAndCheckVersion(uCURRENT_CHUNK_VERSION)) {

        ASURA_ASSERTF(false, "Sniper2_BehaviourParams_BTA_ReactToGrenade::ReadFromChunkStream - unhandled chunk version (%u)", xReadHelper.GetVersion());
        return;
    }

    PARENT::ReadFromChunkStream(xStream);
}


// match: 0x014B1630
void Sniper2_BehaviourParams_BTA_ReactToGrenade::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    PARENT::WriteToChunkStream(xStream);
}
