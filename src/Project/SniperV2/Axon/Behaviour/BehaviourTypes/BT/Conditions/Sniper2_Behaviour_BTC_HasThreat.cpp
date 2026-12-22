#include "Behaviour/BehaviourTypes/BT/Conditions/Sniper2_Behaviour_BTC_HasThreat.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Knowledge/Sniper2_Knowledge_System_Actor.h"
#include "SpecialFX/Pfx/Asura_PFX_Enums.h"
#include "Inventory/Items/Weapons/Sniper2_InventoryWeapon_RangedWeapon.h"






















// match: 0x014A5D40
Sniper2_Behaviour_BTC_HasThreat::Sniper2_Behaviour_BTC_HasThreat(Axon_Brain &xBrain)
    : PARENT(xBrain)
{
}

// match: 0x014A5F10
void Sniper2_Behaviour_BTC_HasThreat::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Sniper2_Behaviour_BTC_HasThreat::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);
}

// match: 0x014A6040
void Sniper2_Behaviour_BTC_HasThreat::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    PARENT::WriteToChunkStream(xStream);
}

// match: 0x014A60B0
bool Sniper2_Behaviour_BTC_HasThreat::CheckCondition(const Axon_Behaviour_BTC_Base::ConditionCheckContext eContext)
{
    return GetActorBrain().GetActorKnowledgeSystem()->HasThreat();
}
