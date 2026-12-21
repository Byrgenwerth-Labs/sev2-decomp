#include "Sniper2_Behaviour_BTA_CreateTacticalRoute.h"
#include "Behaviour/BehaviourParamsTypes/BT/Actions/Sniper2_BehaviourParams_BTA_CreateTacticalRoute.h"
#include "Behaviour/Axon_BehaviourParams.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_Types.h"
#include "Behaviour/Sniper2_Behaviour_Types.h"
#include "Behaviour/Sniper2_BehaviourParam_Types.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Rendering/Asura_Font_System.h"
#include "Network/Asura_Guid.h"
#include "Core/BrainTypes/Axon_Project_Brain.h"
#include "Entity/Locations/TacticalNode/Sniper2_ServerEntity_TacticalNode.h"
















// match: 0x01485EF0
// Sniper2_Behaviour_BTA_CreateTacticalRoute::Sniper2_Behaviour_BTA_CreateTacticalRoute
Sniper2_Behaviour_BTA_CreateTacticalRoute::Sniper2_Behaviour_BTA_CreateTacticalRoute(Axon_Project_Brain &xBrain)
    : PARENT(SNIPER2_BEHAVIOUR_TYPE_BTA_CREATE_TACTICAL_ROUTE, xBrain), m_xProjectBrain(xBrain), m_xDestinationPos(Asura_Maths::ZeroVector3), m_xStartPosition(Asura_Maths::ZeroVector3), m_eRouteType(DIRECT_ROUTE)
{

}
// match: 0x01486060
// Sniper2_Behaviour_BTA_CreateTacticalRoute::IsBaseOrDerivativeOf
bool Sniper2_Behaviour_BTA_CreateTacticalRoute::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{
    return (uBehaviourType == SNIPER2_BEHAVIOUR_TYPE_BTA_CREATE_TACTICAL_ROUTE) ? true : PARENT::IsBaseOrDerivativeOf(uBehaviourType);
}
// match: 0x014860E0
// Sniper2_Behaviour_BTA_CreateTacticalRoute::ReadFromChunkStream
void Sniper2_Behaviour_BTA_CreateTacticalRoute::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Axon_Behaviour_BTA_MoveTo::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    xStream >> m_xDestinationPos.x;
    xStream >> m_xDestinationPos.y;
    xStream >> m_xDestinationPos.z;

    xStream >> m_xStartPosition.x;
    xStream >> m_xStartPosition.y;
    xStream >> m_xStartPosition.z;

    int iRouteType;
    xStream >> iRouteType;
    m_eRouteType = static_cast<RouteType>(iRouteType);

}
// match: 0x014862C0
// Sniper2_Behaviour_BTA_CreateTacticalRoute::WriteToChunkStream
void Sniper2_Behaviour_BTA_CreateTacticalRoute::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);

    xStream << m_xDestinationPos.x;
    xStream << m_xDestinationPos.y;
    xStream << m_xDestinationPos.z;

    xStream << m_xStartPosition.x;
    xStream << m_xStartPosition.y;
    xStream << m_xStartPosition.z;

    xStream << m_eRouteType;
}
// match: 0x014863C0
// Sniper2_Behaviour_BTA_CreateTacticalRoute::Activate
bool Sniper2_Behaviour_BTA_CreateTacticalRoute::Activate()
{
    bool bOk = Axon_Behaviour::Activate();

    const Axon_BehaviourParams &xParams = GetParams();
    Asura_Any_Type xAnyType;

    if (xParams.IsBaseOrDerivativeOf(SNIPER2_BP_TYPE_BTA_CREATE_TACTICAL_ROUTE)) {

        const Sniper2_BehaviourParams_BTA_CreateTacticalRoute &xCTRParams = static_cast<const Sniper2_BehaviourParams_BTA_CreateTacticalRoute &>(xParams);
        // RULE-EXCEPTION: R17, empty then-branch: the PDB puts the jmp over the else on line 103 and no code on 101-102
        if (xCTRParams.m_xStartPosition.ResolveToValue(*this, xAnyType, Asura_Any_Type::s_xEmpty) && xAnyType.CopyTo<Asura_Vector_3>(m_xStartPosition)) {

        }
        else {


            bOk = false;
        }
        // RULE-EXCEPTION: R17, empty then-branch: the PDB puts the jmp over the else on line 113 and no code on 110-112
        if (xCTRParams.m_xDestinationPosition.ResolveToValue(*this, xAnyType, Asura_Any_Type::s_xEmpty) && xAnyType.CopyTo<Asura_Vector_3>(m_xDestinationPos)) {


        }
        else {


            bOk = false;
        }

        m_eRouteType = static_cast<RouteType>(xCTRParams.m_eRouteType);

        if (m_eRouteType < DIRECT_ROUTE || m_eRouteType >= MAX_ROUTE_TYPES) {

            bOk = false;
        }
    }

    if (bOk) {

        bOk = CalculateTacticalRoute();
    }

    if (!bOk) {

        SetInError(true);
    }

    SetFinished(true);

    return bOk;
}
// match: 0x014865D0
// Sniper2_Behaviour_BTA_CreateTacticalRoute::CalculateTacticalRoute
bool Sniper2_Behaviour_BTA_CreateTacticalRoute::CalculateTacticalRoute()
{
    TacticalNavData &xNavData = GetProjectBrain().GetTacticalNavData();

    if (m_eRouteType == DIRECT_ROUTE) {

        Asura_Vector_3 xStartDir = m_xDestinationPos - m_xStartPosition;
        Asura_Vector_3 xDestDir = m_xStartPosition - m_xDestinationPos;

        xStartDir.Normalise();
        xDestDir.Normalise();

        Sniper2_TacticalNavigation::GetNearestTacticalPointInDirection(xNavData.m_uNearestTacticalNode, m_xStartPosition, xStartDir);
        Sniper2_TacticalNavigation::GetNearestTacticalPointFromDirection(xNavData.m_uDestinationTacticalNode, m_xDestinationPos, xDestDir);
    }
    else {

        Asura_Vector_3 xUp(0.0f, -1.0f, 0.0f);

        Asura_Vector_3 xStartDir = m_xDestinationPos - m_xStartPosition;
        xStartDir = xStartDir ^ xUp;

        Asura_Vector_3 xDestDir = m_xStartPosition - m_xDestinationPos;
        xDestDir = xDestDir ^ xUp;



        xStartDir.Normalise();
        xDestDir.Normalise();

        if (Asura_Random::GetNormalFloat() > 0.5f) {

            xStartDir = -xStartDir;
            xDestDir = -xDestDir;
        }

        Sniper2_TacticalNavigation::GetNearestTacticalPointInDirection(xNavData.m_uNearestTacticalNode, m_xStartPosition, xStartDir);
        Sniper2_TacticalNavigation::GetNearestTacticalPointFromDirection(xNavData.m_uDestinationTacticalNode, m_xDestinationPos, xDestDir);
    }

    if (xNavData.m_uNearestTacticalNode != ASURA_GUID_UNREGISTERED && xNavData.m_uDestinationTacticalNode != ASURA_GUID_UNREGISTERED) {

        Sniper2_ServerEntity_TacticalNode *pxTacNode = Sniper2_ServerEntity_TacticalNode::FindEntity(xNavData.m_uNearestTacticalNode);

        if (pxTacNode != NULL) {

            float fDistanceToDestFromStart = (m_xStartPosition - m_xDestinationPos).MagnitudeSquared();
            float fDistanceToNearestTacNodeFromStart = (m_xStartPosition - pxTacNode->GetPosition()).MagnitudeSquared();

            if (fDistanceToNearestTacNodeFromStart > fDistanceToDestFromStart) {

                return false;
            }

            if (!Sniper2_TacticalNavigation::GetRouteTo(xNavData, m_xStartPosition, m_xDestinationPos, m_eRouteType)) {

                delete[] xNavData.m_puRoute;
                xNavData.m_puRoute = NULL;
                xNavData.m_uRouteLength = 0u;
                xNavData.m_uCurrentRouteSegmentIndex = 0u;
                xNavData.m_uNearestTacticalNode = ASURA_GUID_UNREGISTERED;
                xNavData.m_uDestinationTacticalNode = ASURA_GUID_UNREGISTERED;

                return false;
            }
            else {


                xNavData.m_uCurrentRouteSegmentIndex = 0u;
            }

            return true;
        }
    }

    return false;
}
// match: 0x01486B70
// Sniper2_Behaviour_BTA_CreateTacticalRoute::Deactivate
void Sniper2_Behaviour_BTA_CreateTacticalRoute::Deactivate()
{
    Axon_Behaviour::Deactivate();
}

// match: 0x01486BC0
// Sniper2_Behaviour_BTA_CreateTacticalRoute::RenderDebugInfo
void Sniper2_Behaviour_BTA_CreateTacticalRoute::RenderDebugInfo(Asura_Vector_2 &xTextPos)
{
    Axon_Behaviour::RenderDebugInfo(xTextPos);









    Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 2u, "A: Create Tactical Route");

    xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
}
