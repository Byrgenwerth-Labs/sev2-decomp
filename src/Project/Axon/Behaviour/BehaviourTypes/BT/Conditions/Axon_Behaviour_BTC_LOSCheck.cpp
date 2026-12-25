#include "Behaviour/BehaviourTypes/BT/Conditions/Axon_Behaviour_BTC_LOSCheck.h"
#include "Behaviour/BehaviourParamsTypes/BT/Conditions/Axon_BehaviourParams_BTC_LOSCheck.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_Types.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_Any_Type.h"
#include "Core/Asura_LOS.h"
#include "Network/Asura_Guid.h"
#include "Rendering/Asura_Font_System.h"
#include "AnimTemplates/Axon_Gamescene_AnimTemplates.h"




























// match: 0x0183A650
Axon_Behaviour_BTC_LOSCheck::Axon_Behaviour_BTC_LOSCheck(Axon_Brain &xBrain)
    : PARENT(AXON_BEHAVIOUR_TYPE_BTC_LOS_CHECK, xBrain)
{
}

// match: 0x0183A730
bool Axon_Behaviour_BTC_LOSCheck::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{
    return (uBehaviourType == AXON_BEHAVIOUR_TYPE_BTC_LOS_CHECK) ? true : PARENT::IsBaseOrDerivativeOf(uBehaviourType);
}
// match: 0x0183A7B0
void Axon_Behaviour_BTC_LOSCheck::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Axon_Behaviour_BTC_LOSCheck::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);
}

// match: 0x0183A8E0
void Axon_Behaviour_BTC_LOSCheck::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    PARENT::WriteToChunkStream(xStream);
}


// match: 0x0183A950
void Axon_Behaviour_BTC_LOSCheck::RenderDebugInfo(Asura_Vector_2 &xTextPos)
{
    Axon_Behaviour::RenderDebugInfo(xTextPos);
    Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 4098u, "C(%s): %s", GetConditionString(), GetParams().GetName());
    xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
}






































// match: 0x0183AA50
// stop: relocation CRC: $LN base +2 ($LN39..$LN48 -> $LN41..$LN50); two 6-line gaps 150..156 and 161..167 (remastered identical), !(A&&B)/!A||!B and else-if/else{if} same $LN; empty-branch shape unknown
bool Axon_Behaviour_BTC_LOSCheck::CheckCondition(const Axon_Behaviour_BTC_Base::ConditionCheckContext eContext)
{
    const Axon_BehaviourParams &xParams = GetParams();
    if (!xParams.IsBaseOrDerivativeOf(AXON_BEHAVIOUR_TYPE_BTC_LOS_CHECK)) {
        return false;
    }

    const Axon_BehaviourParams_BTC_LOSCheck &xLCParams = static_cast<const Axon_BehaviourParams_BTC_LOSCheck &>(xParams);

    Asura_Any_Type xAnyType;

    Asura_Vector_3 xSourcePosition(Asura_Maths::ZeroVector3);
    if (!(xLCParams.m_xSourcePosition.ResolveToValue(*this, xAnyType, Asura_Hash_ID_Wrapper(xLCParams.m_uSourceHashID))
        && xAnyType.CopyTo<Asura_Vector_3>(xSourcePosition))) {
        return false;
    }

    Asura_Vector_3 xTargetPosition(Asura_Maths::ZeroVector3);
    if (!(xLCParams.m_xTargetPosition.ResolveToValue(*this, xAnyType, Asura_Hash_ID_Wrapper(xLCParams.m_uTargetHashID))
        && xAnyType.CopyTo<Asura_Vector_3>(xTargetPosition))) {
        return false;
    }

    bool bGotTargetObject = true;
    Asura_GuidAndUserData xTargetObject;
    if (!(xLCParams.m_xTargetObject.ResolveToValue(*this, xAnyType, Asura_Any_Type::s_xEmpty)
        && xAnyType.CopyTo<Asura_GuidAndUserData>(xTargetObject))) {
        bGotTargetObject = false;
    }

    bool bGotObjectToIgnore = true;
    Asura_GuidAndUserData xObjectToIgnore;
    if (!(xLCParams.m_xObjectToIgnore.ResolveToValue(*this, xAnyType, Asura_Any_Type::s_xEmpty)
        && xAnyType.CopyTo<Asura_GuidAndUserData>(xObjectToIgnore))) {
        bGotObjectToIgnore = false;
    }

    Asura_Vector_3 xDirection = xTargetPosition - xSourcePosition;
    const float fSourceTargetDistance = xDirection.Normalise();
    if (fSourceTargetDistance < 0.0001f) {
        return false;
    }

    Asura_LOS_InputData xInputData(
        xSourcePosition,
        xDirection,
        bGotObjectToIgnore ? xObjectToIgnore.m_uGuid : Asura_LOS::uNO_ENTITY,
        Asura_Maths::Min(fSourceTargetDistance, xLCParams.m_fMaxRange),
        GetBoundingBoxOnlyFlag(eContext, xLCParams),
        GetFlagsToIgnore(eContext, xLCParams),
        GetFlagsToTestFor(eContext, xLCParams));

    if (xLCParams.m_uTestAgainstType == Axon_BehaviourParams_BTC_LOSCheck::TEST_AGAINST_ENVIRONMENT) {
        const Asura_LOS_OutputData *pxOutputData = Asura_LOS::TestAgainstEnvironment(&xInputData);
        return (pxOutputData != NULL) && (pxOutputData->m_fDistanceToIntersection >= fSourceTargetDistance);
    } else if (xLCParams.m_uTestAgainstType == Axon_BehaviourParams_BTC_LOSCheck::TEST_AGAINST_ENTITIES) {
        const Asura_LOS_OutputData *pxOutputData = Asura_LOS::TestAgainstEntities(&xInputData);
        if (pxOutputData == NULL) {
            return false;
        }
        if (bGotTargetObject) {
            return (pxOutputData->m_fDistanceToIntersection >= fSourceTargetDistance) || (pxOutputData->m_uHitEntity == xTargetObject.m_uGuid);
        } else {
            return pxOutputData->m_fDistanceToIntersection >= fSourceTargetDistance;
        }
    } else {
        const Asura_LOS_OutputData *pxOutputData = Asura_LOS::TestAgainstEverything(&xInputData);
        if (pxOutputData == NULL) {
            return false;
        }
        if (bGotTargetObject) {
            return (pxOutputData->m_fDistanceToIntersection >= fSourceTargetDistance) || (pxOutputData->m_uHitEntity == xTargetObject.m_uGuid);
        } else {
            return pxOutputData->m_fDistanceToIntersection >= fSourceTargetDistance;
        }
    }
}

// match: 0x0183B470
bool Axon_Behaviour_BTC_LOSCheck::GetBoundingBoxOnlyFlag(Axon_Behaviour_BTC_Base::ConditionCheckContext eContext, const Axon_BehaviourParams_BTC_LOSCheck &xLCParams)
{
    return xLCParams.m_bBoundingBoxOnly;
}

// match: 0x0183B4C0
unsigned int Axon_Behaviour_BTC_LOSCheck::GetFlagsToIgnore(Axon_Behaviour_BTC_Base::ConditionCheckContext eContext, const Axon_BehaviourParams_BTC_LOSCheck &xLCParams)
{
    return xLCParams.m_uFlagsToIgnore;
}

// match: 0x0183B510
unsigned int Axon_Behaviour_BTC_LOSCheck::GetFlagsToTestFor(Axon_Behaviour_BTC_Base::ConditionCheckContext eContext, const Axon_BehaviourParams_BTC_LOSCheck &xLCParams)
{
    return xLCParams.m_uFlagsToTestFor;
}
