#include "Behaviour/BehaviourTypes/BT/Conditions/Axon_Behaviour_BTC_ProvidesCoverFrom.h"
#include "Behaviour/BehaviourParamsTypes/BT/Conditions/Axon_BehaviourParams_BTC_ProvidesCoverFrom.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_Types.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_Any_Type.h"
#include "Entity/Asura_Entity.h"
#include "Entity/Locations/OrientedNode/CoverpointNode/Asura_ServerNode_Coverpoint.h"
#include "Rendering/Asura_Font_System.h"
#include "AnimTemplates/Axon_Gamescene_AnimTemplates.h"

































// match: 0x0183E9E0
// Axon_Behaviour_BTC_ProvidesCoverFrom::Axon_Behaviour_BTC_ProvidesCoverFrom
Axon_Behaviour_BTC_ProvidesCoverFrom::Axon_Behaviour_BTC_ProvidesCoverFrom(Axon_Brain &xBrain)
    : PARENT(AXON_BEHAVIOUR_TYPE_BTC_PROVIDES_COVER_FROM, xBrain)
{
}
// match: 0x0183EB10
bool Axon_Behaviour_BTC_ProvidesCoverFrom::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{
    return (uBehaviourType == AXON_BEHAVIOUR_TYPE_BTC_RANGE_CHECK) ? true : PARENT::IsBaseOrDerivativeOf(uBehaviourType); // BUG: tests RangeCheck's type, not AXON_BEHAVIOUR_TYPE_BTC_PROVIDES_COVER_FROM
}
// match: 0x0183EB90
void Axon_Behaviour_BTC_ProvidesCoverFrom::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Axon_Behaviour_BTC_ProvidesCoverFrom::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);
}
// match: 0x0183ECC0
void Axon_Behaviour_BTC_ProvidesCoverFrom::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);
}

// match: 0x0183ED30
void Axon_Behaviour_BTC_ProvidesCoverFrom::RenderDebugInfo(Asura_Vector_2 &xTextPos)
{
    PARENT::RenderDebugInfo(xTextPos);



    Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 0x1002u, "C(%s): %s", GetConditionString(), GetParams().GetName());
    xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
}









































































// match: 0x0183EE30
bool Axon_Behaviour_BTC_ProvidesCoverFrom::CheckCondition(const Axon_Behaviour_BTC_Base::ConditionCheckContext eContext)
{
    const Axon_BehaviourParams &xParams = GetParams();
    if (!xParams.IsBaseOrDerivativeOf(AXON_BEHAVIOUR_TYPE_BTC_PROVIDES_COVER_FROM)) {

        return false;
    }


    const Axon_BehaviourParams_BTC_ProvidesCoverFrom &xPCFParams = static_cast<const Axon_BehaviourParams_BTC_ProvidesCoverFrom &>(xParams);

    Asura_Any_Type xAnyType;
    Asura_GuidAndUserData xCoverpointGnT;
    if (!(xPCFParams.m_xCoverpointObject.ResolveToValue(*this, xAnyType, Asura_Any_Type::s_xEmpty) && xAnyType.CopyTo<Asura_GuidAndUserData>(xCoverpointGnT))) {


        return false;
    }

    Asura_Vector_3 xTargetPosition;
    if (!(xPCFParams.m_xTargetPosition.ResolveToValue(*this, xAnyType, Asura_Any_Type::s_xEmpty) && xAnyType.CopyTo<Asura_Vector_3>(xTargetPosition))) {


        return false;
    }

    const Asura_ServerNode_Coverpoint *pxCoverpoint = Asura_ServerNode_Coverpoint::FindEntity(xCoverpointGnT.m_uGuid);

    bool bSuccess = false;

    if (pxCoverpoint != NULL && pxCoverpoint->IsValid() && pxCoverpoint->IsEntityActive()) {

        if (xPCFParams.m_bMustSeePositionFromEmerge) {

            bSuccess = pxCoverpoint->ProvidesCoverFromAndCanSeePosition(xTargetPosition);

        } else {

            bSuccess = pxCoverpoint->ProvidesCoverFrom(xTargetPosition);
        }
    }

    return bSuccess;
}
