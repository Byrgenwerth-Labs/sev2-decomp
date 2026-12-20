#include "Sniper2_BehaviourParams_BTA_ChangeWeapon.h"
#include "Behaviour/Sniper2_BehaviourParam_Types.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"






























// match: 0x014ACCA0
Sniper2_BehaviourParams_BTA_ChangeWeapon::Sniper2_BehaviourParams_BTA_ChangeWeapon(const unsigned int uBehaviourType)
    : PARENT(SNIPER2_BP_TYPE_BTA_CHANGEWEAPON, uBehaviourType)
    , m_iChangeWeaponToType(SNIPER2_CHANGE_WEAPON_TO_RIFLE)
{
}
// match: 0x014ACE70
bool Sniper2_BehaviourParams_BTA_ChangeWeapon::IsBaseOrDerivativeOf(const unsigned int uParamsType) const
{
    return (uParamsType == SNIPER2_BP_TYPE_BTA_CHANGEWEAPON) ? true : PARENT::IsBaseOrDerivativeOf(uParamsType);
}
// match: 0x014ACEF0
void Sniper2_BehaviourParams_BTA_ChangeWeapon::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Sniper2_BehaviourParams_BTA_ChangeWeapon::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    if (uVersion == 0) {
        xStream >> m_iChangeWeaponToType;
    }
}

// match: 0x014AD040
void Sniper2_BehaviourParams_BTA_ChangeWeapon::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    PARENT::WriteToChunkStream(xStream);
    xStream << m_iChangeWeaponToType;
}
