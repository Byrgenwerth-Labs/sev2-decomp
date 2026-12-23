#include "Sniper2_BehaviourParams_BTD_LockRescue.h"
#include "Behaviour/Sniper2_BehaviourParam_Types.h"
#include "Core/BrainTypes/Axon_Project_Brain.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Inventory/Items/Weapons/Sniper2_InventoryWeapon_RangedWeapon.h"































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
void Sniper2_BehaviourParams_BTD_LockRescue::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION)
    {
        ASURA_ASSERTF(false, "Sniper2_BehaviourParams_BTD_LockRescue::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    if (uVersion == uCURRENT_CHUNK_VERSION)
    { // RULE-EXCEPTION: R17, compiled-out block of the current version: the $LN labels count it, the lines 61..63 leave its gap and the CRC is exact only with it
    }
}
// match: 0x014B7B50
void Sniper2_BehaviourParams_BTD_LockRescue::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);
}
