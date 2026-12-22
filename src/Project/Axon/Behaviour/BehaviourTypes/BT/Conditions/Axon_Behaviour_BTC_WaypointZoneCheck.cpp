#include "Behaviour/BehaviourTypes/BT/Conditions/Axon_Behaviour_BTC_WaypointZoneCheck.h"
#include "Behaviour/BehaviourParamsTypes/BT/Conditions/Axon_BehaviourParams_BTC_WaypointZoneCheck.h"
#include "Behaviour/Axon_BehaviourParams.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_Types.h"
#include "Core/Axon_Brain.h"
#include "AI/Asura_AI_Navigation.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Rendering/Asura_Font_System.h"































// match: 0x018415E0
Axon_Behaviour_BTC_WaypointZoneCheck::Axon_Behaviour_BTC_WaypointZoneCheck(Axon_Brain &xBrain)
    : PARENT(AXON_BEHAVIOUR_TYPE_BTC_WAYPOINT_ZONE_CHECK, xBrain)
    , m_uFromPositionNearestWPID(ASURA_INVALID_WAYPOINT_ID)
    , m_uToPositionNearestWPID(ASURA_INVALID_WAYPOINT_ID)
{
}
// match: 0x01841740
bool Axon_Behaviour_BTC_WaypointZoneCheck::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{
    return (uBehaviourType == AXON_BEHAVIOUR_TYPE_BTC_WAYPOINT_ZONE_CHECK) ? true : PARENT::IsBaseOrDerivativeOf(uBehaviourType);
}
// match: 0x018417C0
void Axon_Behaviour_BTC_WaypointZoneCheck::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_Chunk_Stream_ReadHelper<0> xReadHelper(xStream);
    if (!xReadHelper.ReadAndCheckVersion(uCURRENT_CHUNK_VERSION))
    {
        ASURA_ASSERTF(false, "Axon_Behaviour_BTC_WaypointZoneCheck::ReadFromChunkStream - unhandled chunk version (%u)", xReadHelper.GetVersion());
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    xReadHelper.Read(1u, m_uFromPositionNearestWPID);
    xReadHelper.Read(1u, m_uToPositionNearestWPID);
}
// match: 0x01841930
void Axon_Behaviour_BTC_WaypointZoneCheck::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);

    xStream << m_uFromPositionNearestWPID;
    xStream << m_uToPositionNearestWPID;
}

// match: 0x018419C0
void Axon_Behaviour_BTC_WaypointZoneCheck::RenderDebugInfo(Asura_Vector_2 &xTextPos)
{
    Axon_Behaviour::RenderDebugInfo(xTextPos);
    Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f,
                             GetDebugTextColour(), 0x1002,
                             "C(%s): %s", GetConditionString(), GetParams().GetName());
    xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
}































































// match: 0x01841AC0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
bool Axon_Behaviour_BTC_WaypointZoneCheck::CheckCondition(const Axon_Behaviour_BTC_Base::ConditionCheckContext eContext)
{
    const Axon_BehaviourParams &xParams = GetParams();
    if (!xParams.IsBaseOrDerivativeOf(AXON_BP_TYPE_BTC_WAYPOINT_ZONE_CHECK))
    {
        return false;
    }

    const Axon_BehaviourParams_BTC_WaypointZoneCheck &xWZCParams = static_cast<const Axon_BehaviourParams_BTC_WaypointZoneCheck &>(xParams);


    Asura_Any_Type xAnyType;
    Asura_Vector_3 xFromPosition;
    if (!xWZCParams.m_xPositionFrom.ResolveToValue(*this, xAnyType, Asura_Any_Type::s_xEmpty) || !xAnyType.CopyTo(xFromPosition))
    {

        return false;
    }

    Asura_Vector_3 xToPosition;
    if (!xWZCParams.m_xPositionTo.ResolveToValue(*this, xAnyType, Asura_Any_Type::s_xEmpty) || !xAnyType.CopyTo(xToPosition))
    {

        return false;
    }


    Asura_AI_Navigation_System::UpdateNearestWaypointID(xFromPosition, m_uFromPositionNearestWPID, GetBrain().GetTestParams());
    if (m_uFromPositionNearestWPID == ASURA_INVALID_WAYPOINT_ID)
    {
        return false;
    }

    Asura_AI_Navigation_System::UpdateNearestWaypointID(xToPosition, m_uToPositionNearestWPID, GetBrain().GetTestParams());
    if (m_uToPositionNearestWPID == ASURA_INVALID_WAYPOINT_ID)
    {
        return false;
    }

    const Asura_AI_NavVertex *pxFromWP = Asura_AI_Navigation_System::GetWaypoint(m_uFromPositionNearestWPID);
    if (pxFromWP == NULL)
    {
        return false;
    }

    const Asura_AI_NavVertex *pxToWP = Asura_AI_Navigation_System::GetWaypoint(m_uToPositionNearestWPID);
    if (pxToWP == NULL)
    {
        return false;
    }


    return pxFromWP->GetZone() == pxToWP->GetZone();
}
