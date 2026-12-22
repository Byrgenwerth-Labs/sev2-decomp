#include "Behaviour/BehaviourParamsTypes/BT/Actions/Sniper2_BehaviourParams_BTA_Strafe.h"

#include "Behaviour/Sniper2_BehaviourParam_Types.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Debugging/Asura_Assert.h"




































// match: 0x014B3B00
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
Sniper2_BehaviourParams_BTA_Strafe::Sniper2_BehaviourParams_BTA_Strafe(const unsigned int uBehaviourType)
    : PARENT(SNIPER2_BP_TYPE_BTA_STRAFE, uBehaviourType)
    , m_xTargetPosition(Asura_Maths::ZeroVector3, Axon_MetaValue::METATYPE_BLACKBOARD_VAR_REF)
    , m_xMovementDistance(2.0f, Axon_MetaValue::METATYPE_BLACKBOARD_VAR_REF)
    , m_xQueryDistance(3.0f, Axon_MetaValue::METATYPE_BLACKBOARD_VAR_REF)
    , m_xPreferBackwards(false, Axon_MetaValue::METATYPE_BLACKBOARD_VAR_REF)
{
    SetRequestUpdateOnFinish(true);
}







// match: 0x014B3E80
bool Sniper2_BehaviourParams_BTA_Strafe::IsBaseOrDerivativeOf(const unsigned int uParamsType) const
{
    return (uParamsType == SNIPER2_BP_TYPE_BTA_STRAFE) ? true : PARENT::IsBaseOrDerivativeOf(uParamsType);
}
// match: 0x014B3F00
void Sniper2_BehaviourParams_BTA_Strafe::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_Chunk_Stream_ReadHelper<1> xReadHelper(xStream);
    if (!xReadHelper.ReadAndCheckVersion(uCURRENT_CHUNK_VERSION)) {

        ASURA_ASSERTF(false, "Sniper2_BehaviourParams_BTA_Strafe::ReadFromChunkStream - unhandled chunk version (%u)", xReadHelper.GetVersion());
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    xReadHelper.Read(1, m_xTargetPosition);
    xReadHelper.Read(2, m_xMovementDistance);
    xReadHelper.Read(2, m_xQueryDistance);
    xReadHelper.Read(2, m_xPreferBackwards);
}

// match: 0x014B40A0
void Sniper2_BehaviourParams_BTA_Strafe::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);

    xStream << m_xTargetPosition;
    xStream << m_xMovementDistance;
    xStream << m_xQueryDistance;
    xStream << m_xPreferBackwards;
}
