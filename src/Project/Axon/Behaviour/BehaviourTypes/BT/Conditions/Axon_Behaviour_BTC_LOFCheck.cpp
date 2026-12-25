#include "Axon_Behaviour_BTC_LOFCheck.h"
#include "AI/Asura_AI_Navigation.h"
#include "AI/Asura_Nav_Types.h"
#include "Behaviour/BehaviourParamsTypes/BT/Conditions/Axon_BehaviourParams_BTC_LOFCheck.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_Types.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Rendering/Asura_Font_System.h"
#include "AnimTemplates/Axon_Gamescene_AnimTemplates.h"

































// match: 0x01839320
Axon_Behaviour_BTC_LOFCheck::Axon_Behaviour_BTC_LOFCheck(Axon_Brain &xBrain) : PARENT(AXON_BEHAVIOUR_TYPE_BTC_LOF_CHECK, xBrain)
{
}
// match: 0x01839460
bool Axon_Behaviour_BTC_LOFCheck::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{
    return (uBehaviourType == AXON_BEHAVIOUR_TYPE_BTC_LOF_CHECK) ? true : PARENT::IsBaseOrDerivativeOf(uBehaviourType);
}
// match: 0x018394E0
void Axon_Behaviour_BTC_LOFCheck::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_Chunk_Stream_ReadHelper<0> xReadHelper(xStream);
    if (!xReadHelper.ReadAndCheckVersion(uCURRENT_CHUNK_VERSION)) {

        ASURA_ASSERTF(false, "Axon_Behaviour_BTC_LOFCheck::ReadFromChunkStream - unhandled chunk version (%u)", xReadHelper.GetVersion());
        return;
    }

    PARENT::ReadFromChunkStream(xStream);
}
// match: 0x01839620
void Axon_Behaviour_BTC_LOFCheck::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    PARENT::WriteToChunkStream(xStream);
}


// match: 0x01839690
void Axon_Behaviour_BTC_LOFCheck::RenderDebugInfo(Asura_Vector_2 &xTextPos)
{
    Axon_Behaviour::RenderDebugInfo(xTextPos);

    Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 0x1002u, "C(%s): %s", GetConditionString(), GetParams().GetName());

    xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
}



























































// match: 0x01839790
// stop: relocation CRC: $LN base +2 ($LN17..$LN24 -> $LN19..$LN26); line table exact (28/28); 21-line gap 169..189 inside waypoint null check (remastered identical), !(A&&B) vs !A||!B same $LN; multiple empty-branch shapes match
bool Axon_Behaviour_BTC_LOFCheck::CheckCondition(const Axon_Behaviour_BTC_Base::ConditionCheckContext eContext)
{
    if (!Asura_AI_Navigation_System::GetLOFData()) return false;

    const Axon_BehaviourParams &xBaseParams = GetParams();
    if (!xBaseParams.IsBaseOrDerivativeOf(AXON_BP_TYPE_BTC_LOF_CHECK)) return false;
    const Axon_BehaviourParams_BTC_LOFCheck &xParams = static_cast<const Axon_BehaviourParams_BTC_LOFCheck &>(xBaseParams);


    Asura_Any_Type xP1AnyType;
    Asura_Vector_3 xPositionFrom;
    if (!xParams.m_xPositionFrom.ResolveToValue(*this, xP1AnyType, Asura_Any_Type::s_xEmpty) || !xP1AnyType.CopyTo<Asura_Vector_3>(xPositionFrom))
    {

        return false;
    }

    Asura_Any_Type xP2AnyType;
    Asura_Vector_3 xPositionTo;
    if (!xParams.m_xPositionTo.ResolveToValue(*this, xP2AnyType, Asura_Any_Type::s_xEmpty) || !xP2AnyType.CopyTo<Asura_Vector_3>(xPositionTo))
    {

        return false;
    }

    Asura_AI_NavVertex *pxWaypointFrom = Asura_AI_Navigation_System::GetNearestWaypoint(xPositionFrom, Asura_Navigation::s_xDefaultTestParams);
    Asura_AI_NavVertex *pxWaypointTo = Asura_AI_Navigation_System::GetNearestWaypoint(xPositionTo, Asura_Navigation::s_xDefaultTestParams);
    if (pxWaypointFrom == NULL || pxWaypointTo == NULL)
    {




















        return false;
    }

    Asura_Any_Type xUseMinLOFAnyType;
    bool bUseMinLOFDistance;
    if (!xParams.m_xUseMinLOFDistance.ResolveToValue(*this, xUseMinLOFAnyType, Asura_Any_Type::s_xEmpty) || !xUseMinLOFAnyType.CopyTo<bool>(bUseMinLOFDistance))
    {

        return false;
    }

    if (bUseMinLOFDistance)
    {
        const Asura_AI_LOFData *pxLOFData = Asura_AI_Navigation_System::GetLOFData();
        unsigned int uSector = Asura_AI_LOFData::GetSectorFromDirection(xPositionTo - xPositionFrom);
        float fMinDistance = pxLOFData->GetMaxLOFValue(pxWaypointFrom->GetID(), uSector);
        return (xPositionTo - xPositionFrom).Magnitude() < fMinDistance;
    }
    else
    {

        return !Asura_AI_Navigation_System::GetLOFData()->HasCoverFrom(pxWaypointFrom->GetID(), pxWaypointTo->GetID());
    }
}
