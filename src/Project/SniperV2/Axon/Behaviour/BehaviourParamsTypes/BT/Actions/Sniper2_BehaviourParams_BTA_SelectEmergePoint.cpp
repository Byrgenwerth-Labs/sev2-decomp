#include "Behaviour/BehaviourParamsTypes/BT/Actions/Sniper2_BehaviourParams_BTA_SelectEmergePoint.h"
#include "Behaviour/Sniper2_BehaviourParam_Types.h"
#include "Blackboard/Asura_Blackboard_System.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_Any_Type.h"
#include "Core/Asura_Hash.h"
#include "Core/Asura_Maths.h"
#include "Network/Asura_GUID.h"














// match: 0x014B1E80
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
// Sniper2_BehaviourParams_BTA_SelectEmergePoint::Sniper2_BehaviourParams_BTA_SelectEmergePoint
Sniper2_BehaviourParams_BTA_SelectEmergePoint::Sniper2_BehaviourParams_BTA_SelectEmergePoint(const unsigned int uBehaviourType)
    : PARENT(SNIPER2_BP_TYPE_BTA_SELECTEMERGEPOINT, uBehaviourType)
    , m_xCoverNode(Asura_Guid_Wrapper(ASURA_GUID_UNREGISTERED), Axon_MetaValue::METATYPE_BLACKBOARD_VAR_REF)
    , m_xThreatPosition(Asura_Maths::ZeroVector3, Axon_MetaValue::METATYPE_BLACKBOARD_VAR_REF)
    , m_xPosition(Asura_Maths::ZeroVector3, Axon_MetaValue::METATYPE_BLACKBOARD_VAR_REF)
    , m_xOrientation(Asura_Maths::IdentityQuat, Axon_MetaValue::METATYPE_BLACKBOARD_VAR_REF)
    , m_xPopOutAnim(Asura_Hash_ID_Wrapper(0u), Axon_MetaValue::METATYPE_BLACKBOARD_VAR_REF)
    , m_xPopInAnim(Asura_Hash_ID_Wrapper(0u), Axon_MetaValue::METATYPE_BLACKBOARD_VAR_REF)
{













}
// match: 0x014B2230
bool Sniper2_BehaviourParams_BTA_SelectEmergePoint::IsBaseOrDerivativeOf(const unsigned int uParamsType) const
{
    return (uParamsType == SNIPER2_BP_TYPE_BTA_SELECTEMERGEPOINT) ? true : PARENT::IsBaseOrDerivativeOf(uParamsType);
}
// match: 0x014B22B0
void Sniper2_BehaviourParams_BTA_SelectEmergePoint::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_Chunk_Stream_ReadHelper<0> xReadHelper(xStream);
    if (!xReadHelper.ReadAndCheckVersion(uCURRENT_CHUNK_VERSION)) {

        ASURA_ASSERTF(false, "Sniper2_BehaviourParams_BTA_SelectEmergePoint::ReadFromChunkStream - unhandled chunk version (%u)", xReadHelper.GetVersion());
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    xReadHelper.Read(0, m_xCoverNode);
    xReadHelper.Read(0, m_xThreatPosition);


    Asura_Blackboard_Var_Ref xBlackboardVar(0u, 0u);

    xReadHelper.ReadOld(0, 2, xBlackboardVar.m_uBlackboardTemplateHashID);
    xReadHelper.ReadOld(0, 2, xBlackboardVar.m_uBlackboardVarHashID);
    m_xPosition.ForceMetaType(Axon_MetaValue::METATYPE_BLACKBOARD_VAR_REF);
    m_xPosition.ForceValue(xBlackboardVar);

    xReadHelper.ReadOld(0, 2, xBlackboardVar.m_uBlackboardTemplateHashID);
    xReadHelper.ReadOld(0, 2, xBlackboardVar.m_uBlackboardVarHashID);
    m_xOrientation.ForceMetaType(Axon_MetaValue::METATYPE_BLACKBOARD_VAR_REF);
    m_xOrientation.ForceValue(xBlackboardVar);

    xReadHelper.ReadOld(1, 2, xBlackboardVar.m_uBlackboardTemplateHashID);
    xReadHelper.ReadOld(1, 2, xBlackboardVar.m_uBlackboardVarHashID);
    m_xPopOutAnim.ForceMetaType(Axon_MetaValue::METATYPE_BLACKBOARD_VAR_REF);
    m_xPopOutAnim.ForceValue(xBlackboardVar);

    xReadHelper.ReadOld(1, 2, xBlackboardVar.m_uBlackboardTemplateHashID);
    xReadHelper.ReadOld(1, 2, xBlackboardVar.m_uBlackboardVarHashID);
    m_xPopInAnim.ForceMetaType(Axon_MetaValue::METATYPE_BLACKBOARD_VAR_REF);
    m_xPopInAnim.ForceValue(xBlackboardVar);

    xReadHelper.Read(2, m_xPosition);
    xReadHelper.Read(2, m_xOrientation);
    xReadHelper.Read(2, m_xPopOutAnim);
    xReadHelper.Read(2, m_xPopInAnim);

}
// match: 0x014B2790
void Sniper2_BehaviourParams_BTA_SelectEmergePoint::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);

    xStream << m_xCoverNode;
    xStream << m_xThreatPosition;
    xStream << m_xPosition;
    xStream << m_xOrientation;
    xStream << m_xPopOutAnim;
    xStream << m_xPopInAnim;

}
