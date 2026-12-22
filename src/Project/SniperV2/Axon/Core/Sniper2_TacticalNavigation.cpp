#include "Core/Sniper2_TacticalNavigation.h"
#include "Entity/Locations/TacticalNode/Sniper2_ServerEntity_TacticalNode.h"
#include "Core/Asura_Maths.h"
// data: 0x01A3152C
static float dbg_fThreshold = 0.85f;
// data: 0x01A31530
static float dbg_fTowardsGlobalPunishModifier = 100.0f;
// data: 0x01A31534
static float dbg_fAwayFromGlobalPunishModifier = 100.0f;
// data: 0x01A31538
static float dbg_fSmallAwayFromLocalPunishModifier = 5.0f;
// data: 0x01A3153C
static float dbg_fMediumAwayFromLocalPunishModifier = 20.0f;
// data: 0x01A31540
static float dbg_fLargeAwayFromLocalPunishModifier = 50.0f;
// data: 0x01A31544
static float dbg_fTurningBackOnSelfPunishModifier = 40.0f;
// data: 0x01E61E1C
Asura_Vector_3 Sniper2_TacticalNavigation::s_xStartPosition(Asura_Maths::ZeroVector3);
// data: 0x01E61E28
Asura_Vector_3 Sniper2_TacticalNavigation::s_xDestPosition(Asura_Maths::ZeroVector3);
// match: 0x01442630
void Sniper2_TacticalNavigation::GetNearestTacticalPoint(unsigned int &uGuid, Asura_Vector_3 &xPosition)
{
    unsigned int uBestNodeGuid = 999;
    float fBestDistance = LargeFloat;

    for (Asura_Hashed_List_ConstIt<Sniper2_ServerEntity_TacticalNode> xTacNodeIt(Sniper2_ServerEntity_TacticalNode::GetList(), true); !xTacNodeIt.Done(); xTacNodeIt.Next()) {

        const Sniper2_ServerEntity_TacticalNode *pxTacNode = xTacNodeIt.GetCurrent();

        if (pxTacNode != NULL) {

            float fDistance = (xPosition - pxTacNode->GetPosition()).MagnitudeSquared();

            if (fDistance < fBestDistance) {

                fBestDistance = fDistance;
                uBestNodeGuid = pxTacNode->GetGuid();
            }
        }
    }

    uGuid = uBestNodeGuid;
}

// match: 0x01442810
void Sniper2_TacticalNavigation::GetNearestTacticalPointInDirection(unsigned int &uGuid, Asura_Vector_3 &xPosition, Asura_Vector_3 &xDirection)
{
    unsigned int uBestNodeGuid = 999;
    unsigned int uBestDotNodeGuid = 999;
    float fBestDistance = LargeFloat;
    float fBestDotDistance = LargeFloat;
    float fBestDot = -1.0f;

    for (Asura_Hashed_List_ConstIt<Sniper2_ServerEntity_TacticalNode> xTacNodeIt(Sniper2_ServerEntity_TacticalNode::GetList(), true); !xTacNodeIt.Done(); xTacNodeIt.Next()) {

        const Sniper2_ServerEntity_TacticalNode *pxTacNode = xTacNodeIt.GetCurrent();

        if (pxTacNode != NULL) {

            Asura_Vector_3 xDirectionToTacNode = pxTacNode->GetPosition() - xPosition;

            float fDistance = xDirectionToTacNode.Normalise();
            float fDot = xDirectionToTacNode * xDirection;

            if (fDot < 0.0f) {

                continue;
            }

            if (fDistance < fBestDistance) {

                fBestDistance = fDistance;
                uBestNodeGuid = pxTacNode->GetGuid();
            }

            if (fDot > fBestDot && fDistance < fBestDistance) {

                fBestDot = fDot;
                fBestDotDistance = fDistance;
                uBestDotNodeGuid = pxTacNode->GetGuid();
            }
        }
    }

    if (Asura_Maths::Abs(fBestDistance - fBestDotDistance) > 30.0f) {

        uGuid = uBestNodeGuid;

    } else {

        uGuid = uBestDotNodeGuid;

    }
}
// match: 0x01442B70
void Sniper2_TacticalNavigation::GetNearestTacticalPointFromDirection(unsigned int &uGuid, Asura_Vector_3 &xPosition, Asura_Vector_3 &xDirection)
{
    unsigned int uBestNodeGuid = 999;
    unsigned int uBestDotNodeGuid = 999;
    float fBestDistance = LargeFloat;
    float fBestDotDistance = LargeFloat;
    float fBestDot = -1.0f;

    for (Asura_Hashed_List_ConstIt<Sniper2_ServerEntity_TacticalNode> xTacNodeIt(Sniper2_ServerEntity_TacticalNode::GetList(), true); !xTacNodeIt.Done(); xTacNodeIt.Next()) {

        const Sniper2_ServerEntity_TacticalNode *pxTacNode = xTacNodeIt.GetCurrent();

        if (pxTacNode != NULL) {

            Asura_Vector_3 xDirectionToTacNode = pxTacNode->GetPosition() - xPosition;

            float fDistance = xDirectionToTacNode.Normalise();
            float fDot = xDirectionToTacNode * xDirection;

            if (fDistance < fBestDistance) {

                fBestDistance = fDistance;
                uBestNodeGuid = pxTacNode->GetGuid();
            }

            if (fDot > fBestDot && fDistance < 50.0f) {

                fBestDot = fDot;
                fBestDotDistance = fDistance;
                uBestDotNodeGuid = pxTacNode->GetGuid();
            }
        }
    }

    if (Asura_Maths::Abs(fBestDistance - fBestDotDistance) > 30.0f) {

        uGuid = uBestNodeGuid;

    } else {

        uGuid = uBestDotNodeGuid;

    }
}

// match: 0x01442DC0
bool Sniper2_TacticalNavigation::GetRouteTo(TacticalNavData &xNavData, Asura_Vector_3 &xStartPosition, Asura_Vector_3 &xDestinationPosition, RouteType eRouteType)
{
    s_xStartPosition = xStartPosition;
    s_xDestPosition = xDestinationPosition;



    switch (eRouteType) {

        case FLANKING_ROUTE:

            return GetFlankingRouteTo(xNavData, xStartPosition, xDestinationPosition);

            break;

        default:


            return GetDirectRouteTo(xNavData, xStartPosition, xDestinationPosition);

    }

}

// match: 0x01442E80
bool Sniper2_TacticalNavigation::GetDirectRouteTo(TacticalNavData &xNavData, Asura_Vector_3 &xStartPosition, Asura_Vector_3 &xDestinationPosition)
{



    Sniper2_ServerEntity_TacticalNode *pxTacNode = Sniper2_ServerEntity_TacticalNode::FindEntity(xNavData.m_uNearestTacticalNode);

    if (pxTacNode == NULL) {

        return false;
    }

    SniperV2_TacticalAStarSearch xAStar(xNavData, DIRECT_ROUTE, 0);

    SniperV2_TacticalAStarSearch::RouteCollection xRoute1(NULL);

    if (xAStar.Search(*pxTacNode, xRoute1)) {

        unsigned int uNumEntries = xRoute1.GetSize();

        xNavData.m_uRouteLength = uNumEntries;


        if (xNavData.m_puRoute != NULL) delete[] xNavData.m_puRoute;

        xNavData.m_puRoute = new unsigned int[uNumEntries];

        unsigned int uCount = 0;

        for (SniperV2_TacticalAStarSearch::RouteCollection::ConstIterator xIt(xRoute1.BeginIteration()); xIt.IsIterating(); xIt.Next()) {

            const Sniper2_ServerEntity_TacticalNode &xCurrentNode = xIt.GetData();

            xNavData.m_puRoute[uCount++] = xCurrentNode.GetGuid();
        }

        return true;
    }

    return false;
}
// match: 0x01443180
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
bool Sniper2_TacticalNavigation::GetFlankingRouteTo(TacticalNavData &xNavData, Asura_Vector_3 &xStartPosition, Asura_Vector_3 &xDestinationPosition)
{
    SniperV2_TacticalAStarSearch xAStar(xNavData, FLANKING_ROUTE, 0);
    Sniper2_ServerEntity_TacticalNode *pxTacNode = Sniper2_ServerEntity_TacticalNode::FindEntity(xNavData.m_uNearestTacticalNode);

    if (pxTacNode != NULL) {

        SniperV2_TacticalAStarSearch::RouteCollection xRoute1(NULL);

        if (xAStar.Search(*pxTacNode, xRoute1)) {

            unsigned int uNumEntries = xRoute1.GetSize();

            xNavData.m_uRouteLength = uNumEntries;


            if (xNavData.m_puRoute != NULL) delete[] xNavData.m_puRoute;

            xNavData.m_puRoute = new unsigned int[uNumEntries];

            unsigned int uCount = 0;

            for (SniperV2_TacticalAStarSearch::RouteCollection::ConstIterator xIt(xRoute1.BeginIteration()); xIt.IsIterating(); xIt.Next()) {

                const Sniper2_ServerEntity_TacticalNode &xCurrentNode = xIt.GetData();

                xNavData.m_puRoute[uCount++] = xCurrentNode.GetGuid();
            }


            SniperV2_TacticalAStarSearch xAStar2(xNavData, FLANKING_ROUTE, xNavData.m_uRouteLength);

            delete[] xNavData.m_puRoute;

            xNavData.m_uRouteLength = 0;

            SniperV2_TacticalAStarSearch::RouteCollection xRoute2(NULL);

            if (xAStar2.Search(*pxTacNode, xRoute2)) {

                uNumEntries = xRoute2.GetSize();

                xNavData.m_uRouteLength = uNumEntries;

                xNavData.m_puRoute = new unsigned int[uNumEntries];

                uCount = 0;

                for (SniperV2_TacticalAStarSearch::RouteCollection::ConstIterator xIt(xRoute2.BeginIteration()); xIt.IsIterating(); xIt.Next()) {

                    const Sniper2_ServerEntity_TacticalNode &xCurrentNode = xIt.GetData();

                    xNavData.m_puRoute[uCount++] = xCurrentNode.GetGuid();
                }

                return true;
            }
        }
    }

    return false;
}












// match: 0x01443640
SniperV2_TacticalAStarSearch::SniperV2_TacticalAStarSearch(TacticalNavData &xNavData, RouteType eRouteType, unsigned int uLastSearchLength)
    : Asura_AStarSearch<Sniper2_ServerEntity_TacticalNode, Sniper2_TacticalAStar_GenerateNodeHash>(8), m_uStartTacNodeGuid(xNavData.m_uNearestTacticalNode), m_uDestTacNodeGuid(xNavData.m_uDestinationTacticalNode), m_uLastSearchLength(uLastSearchLength), m_eRouteType(eRouteType)
{














}

// match: 0x01443750
SniperV2_TacticalAStarSearch::~SniperV2_TacticalAStarSearch()
{
}

// match: 0x014437B0
bool SniperV2_TacticalAStarSearch::GetLinkedNode(const Sniper2_ServerEntity_TacticalNode &xSourceNode, const unsigned int uLinkIndex, const Sniper2_ServerEntity_TacticalNode *&pxNode)
{
    const Asura_List<unsigned int> &xConnectionList = xSourceNode.GetConnectionList();

    const unsigned int *pGuid = xConnectionList.GetEntryByIndex(uLinkIndex);

    if (pGuid == NULL) {

        return false;
    }

    pxNode = Sniper2_ServerEntity_TacticalNode::FindEntity(*pGuid);

    return pxNode != NULL;
}

// match: 0x01443890
bool SniperV2_TacticalAStarSearch::GoalAchieved(const Sniper2_ServerEntity_TacticalNode &xNode)
{
    if (xNode.GetGuid() == m_uDestTacNodeGuid) {

        return true;
    }

    return false;
}

// match: 0x01443900
bool SniperV2_TacticalAStarSearch::GetNumberOfLinks(const Sniper2_ServerEntity_TacticalNode &xNode, unsigned int &uNumLinks)
{
    uNumLinks = xNode.GetConnectionList().GetNumEntries();
    return true;
}

// match: 0x01443970
float SniperV2_TacticalAStarSearch::CalculateTraversalCost(const Sniper2_ServerEntity_TacticalNode &xSourceNode, const unsigned int uLinkIndex, const Sniper2_ServerEntity_TacticalNode &xTargetNode)
{
    switch (m_eRouteType) {
        case FLANKING_ROUTE:


            return CalculateFlankingTraversalCost(xSourceNode, uLinkIndex, xTargetNode);
            break;

        default:


            return CalculateDirectTraversalCost(xSourceNode, uLinkIndex, xTargetNode);

    }
}

// match: 0x01443A10
float SniperV2_TacticalAStarSearch::CalculateDirectTraversalCost(const Sniper2_ServerEntity_TacticalNode &xSourceNode, const unsigned int uLinkIndex, const Sniper2_ServerEntity_TacticalNode &xTargetNode)
{
    return 1.0f;
}



// match: 0x01443A50
bool SniperV2_TacticalAStarSearch::CanUseLink(const Sniper2_ServerEntity_TacticalNode &xSourceNode, const unsigned int uLinkIndex)
{
    if (m_eRouteType == DIRECT_ROUTE) {

        return true;
    }










































    return true;
}









// match: 0x01443AA0
float SniperV2_TacticalAStarSearch::CalculateFlankingTraversalCost(const Sniper2_ServerEntity_TacticalNode &xSourceNode, const unsigned int uLinkIndex, const Sniper2_ServerEntity_TacticalNode &xTargetNode)
{
    float fScore = 0.0f;

    AStarNode *pxAStarNode = GetAStarNode(xSourceNode);

    float fDot = 0.0f;

    if (pxAStarNode != NULL && pxAStarNode->m_pxParent != NULL) {

        const Sniper2_ServerEntity_TacticalNode &xParent = pxAStarNode->m_pxParent->m_xNode;


        Asura_Vector_3 xToSource = xSourceNode.GetPosition() - xParent.GetPosition();
        Asura_Vector_3 xToTarget = xTargetNode.GetPosition() - xSourceNode.GetPosition();
        xToSource.Normalise();
        xToTarget.Normalise();

        fDot = xToSource * xToTarget;

    } else {


        Asura_Vector_3 xStartPos = Sniper2_TacticalNavigation::GetStartPosition();

        Asura_Vector_3 xToSource = xSourceNode.GetPosition() - xStartPos;
        Asura_Vector_3 xToTarget = xTargetNode.GetPosition() - xSourceNode.GetPosition();
        xToSource.Normalise();
        xToTarget.Normalise();
        fDot = xToSource * xToTarget;
    }

    if (fDot < dbg_fThreshold && fDot >= 0.15f)


        fScore = Asura_Maths::Abs(fDot) * dbg_fSmallAwayFromLocalPunishModifier;

    else if (fDot < 0.15f && fDot > 0.0f)

        fScore = Asura_Maths::Abs(fDot) * dbg_fMediumAwayFromLocalPunishModifier;

    else if (fDot < 0.0f)

        fScore = Asura_Maths::Abs(fDot) * dbg_fLargeAwayFromLocalPunishModifier;


    Sniper2_ServerEntity_TacticalNode *pxDestNode = Sniper2_ServerEntity_TacticalNode::FindEntity(m_uDestTacNodeGuid);

    Asura_Vector_3 xDirToTestNode = xTargetNode.GetPosition() - xSourceNode.GetPosition();
    xDirToTestNode.Normalise();

    Asura_Vector_3 xDirToDestNode = pxDestNode->GetPosition() - xSourceNode.GetPosition();
    float fDistanceToDest = xDirToDestNode.Normalise();

    fDot = xDirToDestNode * xDirToTestNode;

    Asura_Vector_3 xDirToStartPos = Sniper2_TacticalNavigation::s_xStartPosition - xSourceNode.GetPosition();
    float fDistanceToStart = xDirToStartPos.Normalise();

    if (fDot < -0.35f)

        fScore += Asura_Maths::Abs(fDot) * dbg_fAwayFromGlobalPunishModifier;

    else if (fDot < 0.0f)

        fScore += Asura_Maths::Abs(fDot);

    else if (fDot > dbg_fThreshold) {


        if (fDistanceToStart < fDistanceToDest * 0.5f) {

            fScore += Asura_Maths::Abs(fDot) * dbg_fTowardsGlobalPunishModifier;
        }
    }

























    fDot = xDirToTestNode * xDirToStartPos;

    if (fDot > 0.35f) {

        fScore += Asura_Maths::Abs(fDot) * dbg_fTurningBackOnSelfPunishModifier;
    }








    return fScore;
}
// match: 0x01444040
void SniperV2_TacticalAStarSearch::Shutdown()
{














}
// match: 0x01444070
float SniperV2_TacticalAStarSearch::EstimateCostToGoal(const Sniper2_ServerEntity_TacticalNode &xNode)
{
    return 0.0f;
}
