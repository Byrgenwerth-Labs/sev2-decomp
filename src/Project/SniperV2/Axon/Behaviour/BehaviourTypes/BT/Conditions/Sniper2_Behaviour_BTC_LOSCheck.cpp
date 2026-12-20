#include "Behaviour/BehaviourTypes/BT/Conditions/Sniper2_Behaviour_BTC_LOSCheck.h"
#include "Behaviour/BehaviourParamsTypes/BT/Conditions/Sniper2_BehaviourParams_BTC_LOSCheck.h"
#include "Behaviour/BehaviourParamsTypes/BT/Conditions/Axon_BehaviourParams_BTC_LOSCheck.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_Any_Type.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ClientEntity_Actor.h"
#include "Entity/PhysicalObject/Sniper2_ClientEntity_PhysicalObject.h"
#include "Animation/Asura_Hierarchy.h"




























// match: 0x014A6F40
Sniper2_Behaviour_BTC_LOSCheck::Sniper2_Behaviour_BTC_LOSCheck(Axon_Brain &xBrain) : Axon_Behaviour_BTC_LOSCheck(xBrain)
{
}
// match: 0x014A70C0
bool Sniper2_Behaviour_BTC_LOSCheck::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{
    return (uBehaviourType == 905u) ? true : PARENT::IsBaseOrDerivativeOf(uBehaviourType);
}
// match: 0x014A7140
void Sniper2_Behaviour_BTC_LOSCheck::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION)
    {
        ASURA_ASSERTF(false, "Sniper2_Behaviour_BTC_LOSCheck::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);
}
// match: 0x014A7270
void Sniper2_Behaviour_BTC_LOSCheck::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    PARENT::WriteToChunkStream(xStream);
}

// match: 0x014A72E0
bool Sniper2_Behaviour_BTC_LOSCheck::CheckCondition(const Axon_Behaviour_BTC_Base::ConditionCheckContext eContext)
{
    const Axon_BehaviourParams &xParams = GetParams();
    if (!xParams.IsBaseOrDerivativeOf(905u))
    {
        return false;
    }

    const Sniper2_BehaviourParams_BTC_LOSCheck &xLCParams = static_cast<const Sniper2_BehaviourParams_BTC_LOSCheck &>(xParams);
    const bool bUseIgnoreForAIVisionLOSFlag = xLCParams.m_bUseIgnoreForAIVisionLOSFlag;
    Sniper2_ClientEntity_PhysicalObject::SetUseIgnoreForAIVisionFlagInLOSTest(bUseIgnoreForAIVisionLOSFlag);
    const bool bCheckCondition = PARENT::CheckCondition(eContext);
    Sniper2_ClientEntity_PhysicalObject::SetUseIgnoreForAIVisionFlagInLOSTest(false);
    return bCheckCondition;
}






// match: 0x014A73C0
bool Sniper2_Behaviour_BTC_LOSCheck::GetBoundingBoxOnlyFlag(Axon_Behaviour_BTC_Base::ConditionCheckContext eContext, const Axon_BehaviourParams_BTC_LOSCheck &xLCParams)
{
    bool bGotTargetObject = false;
    Asura_GuidAndUserData xTargetObject;
    bool bBoundingBoxOnly = xLCParams.m_bBoundingBoxOnly;
    if (!bBoundingBoxOnly)
    {
        Asura_Any_Type xAnyType;
        if (xLCParams.m_xTargetObject.ResolveToValue(*this, xAnyType, Asura_Any_Type::s_xEmpty) &&
            xAnyType.CopyTo<Asura_GuidAndUserData>(xTargetObject))
        {
            bGotTargetObject = true;
        }
    }

    if (bGotTargetObject && static_cast<unsigned short>(xTargetObject.m_iUserData) == 32769)
    {
        const Sniper2_ClientEntity_Actor *pxClient = Sniper2_ClientEntity_Actor::FindEntity(xTargetObject.m_uGuid);
        if (pxClient != NULL)
        {
            Sniper2_CoverState eCoverState = pxClient->GetCoverState(false);
            bBoundingBoxOnly = (eCoverState != SNIPER2_COVER_NONE &&
                                eCoverState != SNIPER2_COVER_EMERGED_TOP &&
                                eCoverState != SNIPER2_COVER_EMERGED_LEFT &&
                                eCoverState != SNIPER2_COVER_EMERGED_RIGHT &&
                                eCoverState != SNIPER2_COVER_END_EXIT &&
                                eCoverState != SNIPER2_COVER_BEGIN_ENTER);
        }
    }

    return bBoundingBoxOnly;
}
