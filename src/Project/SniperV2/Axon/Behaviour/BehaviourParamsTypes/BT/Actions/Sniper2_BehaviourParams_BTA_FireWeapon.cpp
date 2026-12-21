#include "Sniper2_BehaviourParams_BTA_FireWeapon.h"
#include "Behaviour/Sniper2_BehaviourParam_Types.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
































// match: 0x014AE600
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
Sniper2_BehaviourParams_BTA_FireWeapon::Sniper2_BehaviourParams_BTA_FireWeapon(const unsigned int uBehaviourType)
    : PARENT(SNIPER2_BP_TYPE_BTA_FIREWEAPON, uBehaviourType)
    , m_xTargetValue(Asura_GuidAndUserData(999u, 2), Axon_MetaValue::METATYPE_BLACKBOARD_VAR_REF)
    , m_bExitOnReload(false)
    , m_bExitOnTargetDead(true)
    , m_bFullAuto(false)
{




}
// match: 0x014AE840
bool Sniper2_BehaviourParams_BTA_FireWeapon::IsBaseOrDerivativeOf(const unsigned int uParamsType) const
{
    return (uParamsType == SNIPER2_BP_TYPE_BTA_FIREWEAPON) ? true : PARENT::IsBaseOrDerivativeOf(uParamsType);
}
// match: 0x014AE8C0
void Sniper2_BehaviourParams_BTA_FireWeapon::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_Chunk_Stream_ReadHelper<0> xReadHelper(xStream);
    if (!xReadHelper.ReadAndCheckVersion(uCURRENT_CHUNK_VERSION)) {

        ASURA_ASSERTF(false, "Sniper2_BehaviourParams_BTA_FireWeapon::ReadFromChunkStream - unhandled chunk version (%u)", xReadHelper.GetVersion());
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    xReadHelper.Read(0, m_xTargetValue);
    xReadHelper.Read(2, m_bExitOnReload, false);
    xReadHelper.Read(3, m_bExitOnTargetDead, true);
    xReadHelper.Read(4, m_bFullAuto, false);

}
// match: 0x014AEA60
void Sniper2_BehaviourParams_BTA_FireWeapon::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);

    xStream << m_xTargetValue;
    xStream << m_bExitOnReload;
    xStream << m_bExitOnTargetDead;
    xStream << m_bFullAuto;
}
