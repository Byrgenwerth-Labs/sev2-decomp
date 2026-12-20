#include "Sniper2_BehaviourParams_BTA_ReloadWeapon.h"
#include "Behaviour/Sniper2_BehaviourParam_Types.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"






























// match: 0x014B16A0
Sniper2_BehaviourParams_BTA_ReloadWeapon::Sniper2_BehaviourParams_BTA_ReloadWeapon(const unsigned int uBehaviourType)
    : PARENT(SNIPER2_BP_TYPE_BTA_RELOADWEAPON, uBehaviourType)
{
}

// match: 0x014B1880
bool Sniper2_BehaviourParams_BTA_ReloadWeapon::IsBaseOrDerivativeOf(const unsigned int uParamsType) const
{
    return (uParamsType == SNIPER2_BP_TYPE_BTA_RELOADWEAPON) ? true : PARENT::IsBaseOrDerivativeOf(uParamsType);
}

// match: 0x014B1900
void Sniper2_BehaviourParams_BTA_ReloadWeapon::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Sniper2_BehaviourParams_BTA_ReloadWeapon::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);
}

// match: 0x014B1A30
void Sniper2_BehaviourParams_BTA_ReloadWeapon::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    PARENT::WriteToChunkStream(xStream);
}
