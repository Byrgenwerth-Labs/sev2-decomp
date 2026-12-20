#include "Behaviour/BehaviourParamsTypes/BT/Actions/Sniper2_BehaviourParams_BTA_ThrowGrenade.h"
#include "Behaviour/Sniper2_Behaviour_Types.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"






























// match: 0x014B4200
Sniper2_BehaviourParams_BTA_ThrowGrenade::Sniper2_BehaviourParams_BTA_ThrowGrenade(const unsigned int uBehaviourType)
    : PARENT(SNIPER2_BEHAVIOUR_TYPE_BTA_THROWGRENADE, uBehaviourType)
{
}

// match: 0x014B43C0
bool Sniper2_BehaviourParams_BTA_ThrowGrenade::IsBaseOrDerivativeOf(const unsigned int uParamsType) const
{
    return (uParamsType == SNIPER2_BEHAVIOUR_TYPE_BTA_THROWGRENADE) ? true : PARENT::IsBaseOrDerivativeOf(uParamsType);
}

// match: 0x014B4440
void Sniper2_BehaviourParams_BTA_ThrowGrenade::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Sniper2_BehaviourParams_BTA_ThrowGrenade::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);
}


// match: 0x014B4570
void Sniper2_BehaviourParams_BTA_ThrowGrenade::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    PARENT::WriteToChunkStream(xStream);
}
