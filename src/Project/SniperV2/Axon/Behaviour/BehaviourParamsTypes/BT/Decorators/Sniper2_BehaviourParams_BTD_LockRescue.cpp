#include "Sniper2_BehaviourParams_BTD_LockRescue.h"
#include "Behaviour/Sniper2_BehaviourParam_Types.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"

































// match: 0x014B77E0
Sniper2_BehaviourParams_BTD_LockRescue::Sniper2_BehaviourParams_BTD_LockRescue(const unsigned int uBehaviourType)
    : PARENT(SNIPER2_BP_TYPE_BTD_LOCK_RESCUE, uBehaviourType)
{
}
// match: 0x014B79A0
bool Sniper2_BehaviourParams_BTD_LockRescue::IsBaseOrDerivativeOf(const unsigned int uParamsType) const
{
    return (uParamsType == SNIPER2_BP_TYPE_BTD_LOCK_RESCUE) ? true : PARENT::IsBaseOrDerivativeOf(uParamsType);
}
// match: 0x014B7A20
// stop: CRC: $LN +1: an empty `if (uVersion == uCURRENT_CHUNK_VERSION) { }` on lines 61..63 gives the exact CRC and line table (an else has no room: the return is on line 56); held for the ruling on empty blocks
void Sniper2_BehaviourParams_BTD_LockRescue::ReadFromChunkStream(Asura_Chunk_Stream &xStream) {
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Sniper2_BehaviourParams_BTD_LockRescue::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);




}
// match: 0x014B7B50
void Sniper2_BehaviourParams_BTD_LockRescue::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);
}
