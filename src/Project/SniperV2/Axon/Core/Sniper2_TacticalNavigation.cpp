#include "Core/Sniper2_TacticalNavigation.h"
#include "Entity/Locations/TacticalNode/Sniper2_ServerEntity_TacticalNode.h"
#include "Core/Asura_Maths.h"
// data: 0x01E61E1C
Asura_Vector_3 Sniper2_TacticalNavigation::s_xStartPosition(Asura_Maths::ZeroVector3);
// data: 0x01E61E28
Asura_Vector_3 Sniper2_TacticalNavigation::s_xDestPosition(Asura_Maths::ZeroVector3);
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
// match: 0x01442630
// Sniper2_TacticalNavigation::GetNearestTacticalPoint
void Sniper2_TacticalNavigation::GetNearestTacticalPoint(unsigned int &uGuid, Asura_Vector_3 &xPosition)
{
    unsigned int uBestNodeGuid;
    float fBestDistance;
    uBestNodeGuid = 999u;
    fBestDistance = LargeFloat;
    for (Asura_Hashed_List_ConstIt<Sniper2_ServerEntity_TacticalNode> xTacNodeIt(Sniper2_ServerEntity_TacticalNode::GetList(), true); !xTacNodeIt.Done(); xTacNodeIt.Next()) {
        const Sniper2_ServerEntity_TacticalNode *pxTacNode = xTacNodeIt.GetCurrent();
        if (pxTacNode != NULL) {
            float fDistance = (xPosition - pxTacNode->GetPosition()).MagnitudeSquared();
            if (fBestDistance > fDistance) {
                fBestDistance = fDistance;
                uBestNodeGuid = pxTacNode->GetGuid();
            }
        }
    }
    uGuid = uBestNodeGuid;
}




// match: 0x01442810
// Sniper2_TacticalNavigation::GetNearestTacticalPointInDirection
void Sniper2_TacticalNavigation::GetNearestTacticalPointInDirection(unsigned int &uGuid, Asura_Vector_3 &xPosition, Asura_Vector_3 &xDirection)
{
    unsigned int uBestNodeGuid;
    unsigned int uBestDotNodeGuid;
    float fBestDistance;
    float fBestDotDistance;
    float fBestDot;
    uBestNodeGuid = 999u;
    uBestDotNodeGuid = 999u;
    fBestDistance = LargeFloat;
    fBestDotDistance = LargeFloat;
    fBestDot = -1.0f;
    for (Asura_Hashed_List_ConstIt<Sniper2_ServerEntity_TacticalNode> xTacNodeIt(Sniper2_ServerEntity_TacticalNode::GetList(), true); !xTacNodeIt.Done(); xTacNodeIt.Next()) {
        const Sniper2_ServerEntity_TacticalNode *pxTacNode = xTacNodeIt.GetCurrent();
        if (pxTacNode != NULL) {
            Asura_Vector_3 xDirectionToTacNode = pxTacNode->GetPosition() - xPosition;
            float fDistance = xDirectionToTacNode.Normalise();
            float fDot = xDirectionToTacNode * xDirection;
            if (0.0f > fDot) {
                continue;
            }
            if (fBestDistance > fDistance) {
                fBestDistance = fDistance;
                uBestNodeGuid = pxTacNode->GetGuid();
            }
            if (fDot > fBestDot && fBestDistance > fDistance) {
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
// Sniper2_TacticalNavigation::GetNearestTacticalPointFromDirection
void Sniper2_TacticalNavigation::GetNearestTacticalPointFromDirection(unsigned int &uGuid, Asura_Vector_3 &xPosition, Asura_Vector_3 &xDirection)
{
    unsigned int uBestNodeGuid;
    unsigned int uBestDotNodeGuid;
    float fBestDistance;
    float fBestDotDistance;
    float fBestDot;
    uBestNodeGuid = 999u;
    uBestDotNodeGuid = 999u;
    fBestDistance = LargeFloat;
    fBestDotDistance = LargeFloat;
    fBestDot = -1.0f;
    for (Asura_Hashed_List_ConstIt<Sniper2_ServerEntity_TacticalNode> xTacNodeIt(Sniper2_ServerEntity_TacticalNode::GetList(), true); !xTacNodeIt.Done(); xTacNodeIt.Next()) {
        const Sniper2_ServerEntity_TacticalNode *pxTacNode = xTacNodeIt.GetCurrent();
        if (pxTacNode != NULL) {
            Asura_Vector_3 xDirectionToTacNode = pxTacNode->GetPosition() - xPosition;
            float fDistance = xDirectionToTacNode.Normalise();
            float fDot = xDirectionToTacNode * xDirection;
            if (fBestDistance > fDistance) {
                fBestDistance = fDistance;
                uBestNodeGuid = pxTacNode->GetGuid();
            }
            if (fDot > fBestDot && 50.0f > fDistance) {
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
// stop: VC9 switch lowering emits a second jmp after the returning case (2-byte SIZE) not reproduced by switch/if forms
// Sniper2_TacticalNavigation::GetRouteTo
bool Sniper2_TacticalNavigation::GetRouteTo(TacticalNavData &xNavData, Asura_Vector_3 &xStartPosition, Asura_Vector_3 &xDestinationPosition, RouteType eRouteType)
{
    Sniper2_TacticalNavigation::s_xStartPosition = xStartPosition;
    Sniper2_TacticalNavigation::s_xDestPosition = xDestinationPosition;



    switch (eRouteType) {
    case FLANKING_ROUTE:


        return Sniper2_TacticalNavigation::GetFlankingRouteTo(xNavData, xStartPosition, xDestinationPosition);
    default:
        break;
    }



    return Sniper2_TacticalNavigation::GetDirectRouteTo(xNavData, xStartPosition, xDestinationPosition);



}
// match: 0x01442E80
// Sniper2_TacticalNavigation::GetDirectRouteTo
bool Sniper2_TacticalNavigation::GetDirectRouteTo(TacticalNavData &xNavData, Asura_Vector_3 &xStartPosition, Asura_Vector_3 &xDestinationPosition)
{
    Sniper2_ServerEntity_TacticalNode *pxTacNode;
    
    
    pxTacNode = Sniper2_ServerEntity_TacticalNode::FindEntity(xNavData.m_uNearestTacticalNode);

    if (pxTacNode == NULL) {

        return false;
    }

    SniperV2_TacticalAStarSearch xAStar(xNavData, DIRECT_ROUTE, 0u);

    Asura_Collection_LinkedList<Asura_ConstReferenceWrapper<Sniper2_ServerEntity_TacticalNode> > xRoute1(NULL);

    if (xAStar.Search(*pxTacNode, xRoute1)) {
        unsigned int uNumEntries;
        uNumEntries = xRoute1.GetSize();
        unsigned int uCount;
        xNavData.m_uRouteLength = uNumEntries;


        if (xNavData.m_puRoute != NULL) delete[] xNavData.m_puRoute;

        xNavData.m_puRoute = new unsigned int[uNumEntries];

        uCount = 0u;

        for (Asura_ConstIterator_List<Asura_Collection_LinkedList<Asura_ConstReferenceWrapper<Sniper2_ServerEntity_TacticalNode> >,Asura_ConstReferenceWrapper<Sniper2_ServerEntity_TacticalNode>,Asura_CollectionNode_DoublyLinkedList_Base<Asura_ConstReferenceWrapper<Sniper2_ServerEntity_TacticalNode> > > xIt(xRoute1.BeginIteration()); xIt.IsIterating(); xIt.Next()) {

            const Sniper2_ServerEntity_TacticalNode &xCurrentNode = xIt.GetData();

            xNavData.m_puRoute[uCount++] = xCurrentNode.GetGuid();
        }

        return true;
    }

    return false;
}
// match: 0x01443180
// Sniper2_TacticalNavigation::GetFlankingRouteTo
bool Sniper2_TacticalNavigation::GetFlankingRouteTo(TacticalNavData &xNavData, Asura_Vector_3 &xStartPosition, Asura_Vector_3 &xDestinationPosition)
{
    SniperV2_TacticalAStarSearch xAStar(xNavData, FLANKING_ROUTE, 0u);
    Sniper2_ServerEntity_TacticalNode *pxTacNode;
    pxTacNode = Sniper2_ServerEntity_TacticalNode::FindEntity(xNavData.m_uNearestTacticalNode);
    if (pxTacNode != NULL) {
        Asura_Collection_LinkedList<Asura_ConstReferenceWrapper<Sniper2_ServerEntity_TacticalNode> > xRoute1(NULL);
        if (xAStar.Search(*pxTacNode, xRoute1)) {
            unsigned int uNumEntries;
            unsigned int uCount;
            uNumEntries = xRoute1.GetSize();
            xNavData.m_uRouteLength = uNumEntries;
            if (xNavData.m_puRoute != NULL) {
                delete[] xNavData.m_puRoute;
            }



            xNavData.m_puRoute = new unsigned int[uNumEntries];
            uCount = 0u;
            for (Asura_ConstIterator_List<Asura_Collection_LinkedList<Asura_ConstReferenceWrapper<Sniper2_ServerEntity_TacticalNode> >,Asura_ConstReferenceWrapper<Sniper2_ServerEntity_TacticalNode>,Asura_CollectionNode_DoublyLinkedList_Base<Asura_ConstReferenceWrapper<Sniper2_ServerEntity_TacticalNode> > > xIt(xRoute1.BeginIteration()); xIt.IsIterating(); xIt.Next()) {
                const Sniper2_ServerEntity_TacticalNode &xCurrentNode = xIt.GetData();
                xNavData.m_puRoute[uCount++] = xCurrentNode.GetGuid();
            }
            SniperV2_TacticalAStarSearch xAStar2(xNavData, FLANKING_ROUTE, xNavData.m_uRouteLength);
            delete[] xNavData.m_puRoute;
            xNavData.m_uRouteLength = 0u;
            Asura_Collection_LinkedList<Asura_ConstReferenceWrapper<Sniper2_ServerEntity_TacticalNode> > xRoute2(NULL);
            if (xAStar2.Search(*pxTacNode, xRoute2)) {
                uNumEntries = xRoute2.GetSize();
                xNavData.m_uRouteLength = uNumEntries;













                xNavData.m_puRoute = new unsigned int[uNumEntries];
                uCount = 0u;
                for (Asura_ConstIterator_List<Asura_Collection_LinkedList<Asura_ConstReferenceWrapper<Sniper2_ServerEntity_TacticalNode> >,Asura_ConstReferenceWrapper<Sniper2_ServerEntity_TacticalNode>,Asura_CollectionNode_DoublyLinkedList_Base<Asura_ConstReferenceWrapper<Sniper2_ServerEntity_TacticalNode> > > xIt(xRoute2.BeginIteration()); xIt.IsIterating(); xIt.Next()) {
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
// SniperV2_TacticalAStarSearch::SniperV2_TacticalAStarSearch
SniperV2_TacticalAStarSearch::SniperV2_TacticalAStarSearch(TacticalNavData &xNavData, RouteType eRouteType, unsigned int uLastSearchLength)
    : Asura_AStarSearch<Sniper2_ServerEntity_TacticalNode,Sniper2_TacticalAStar_GenerateNodeHash>(8u), m_uStartTacNodeGuid(xNavData.m_uNearestTacticalNode), m_uDestTacNodeGuid(xNavData.m_uDestinationTacticalNode), m_uLastSearchLength(uLastSearchLength), m_eRouteType(eRouteType)
{














}
// match: 0x01443750
// SniperV2_TacticalAStarSearch::~SniperV2_TacticalAStarSearch
SniperV2_TacticalAStarSearch::~SniperV2_TacticalAStarSearch()
{
}
// match: 0x014437B0
// SniperV2_TacticalAStarSearch::GetLinkedNode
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
// SniperV2_TacticalAStarSearch::GoalAchieved
bool SniperV2_TacticalAStarSearch::GoalAchieved(const Sniper2_ServerEntity_TacticalNode &xNode)
{
    if (xNode.GetGuid() == m_uDestTacNodeGuid) {

        return true;
    }

    return false;
}
// match: 0x01443900
// SniperV2_TacticalAStarSearch::GetNumberOfLinks
bool SniperV2_TacticalAStarSearch::GetNumberOfLinks(const Sniper2_ServerEntity_TacticalNode &xNode, unsigned int &uNumLinks)
{
    uNumLinks = xNode.GetConnectionList().GetNumEntries();
    return true;
}
// match: 0x01443970
// stop: VC9 switch lowering emits a second jmp after the returning case (2-byte SIZE) not reproduced by switch/if forms
// SniperV2_TacticalAStarSearch::CalculateTraversalCost
float SniperV2_TacticalAStarSearch::CalculateTraversalCost(const Sniper2_ServerEntity_TacticalNode &xSourceNode, const unsigned int uLinkIndex, const Sniper2_ServerEntity_TacticalNode &xTargetNode)
{
    if (m_eRouteType == FLANKING_ROUTE) {
        return CalculateFlankingTraversalCost(xSourceNode, uLinkIndex, xTargetNode);
    } else {
        return CalculateDirectTraversalCost(xSourceNode, uLinkIndex, xTargetNode);
    }
}







// match: 0x01443A10
// SniperV2_TacticalAStarSearch::CalculateDirectTraversalCost
float SniperV2_TacticalAStarSearch::CalculateDirectTraversalCost(const Sniper2_ServerEntity_TacticalNode &xSourceNode, const unsigned int uLinkIndex, const Sniper2_ServerEntity_TacticalNode &xTargetNode)
{
    return 1.0f;
}


// match: 0x01443A50
// SniperV2_TacticalAStarSearch::CanUseLink
bool SniperV2_TacticalAStarSearch::CanUseLink(const Sniper2_ServerEntity_TacticalNode &xSourceNode, const unsigned int uLinkIndex)
{
    if (m_eRouteType == DIRECT_ROUTE) {

        return true;
    }










































    return true;
}







// match: 0x01443AA0
// stop: incomplete: needs the AStarNode definition in Asura_SortAndSearch.h
// SniperV2_TacticalAStarSearch::CalculateFlankingTraversalCost
float SniperV2_TacticalAStarSearch::CalculateFlankingTraversalCost(const Sniper2_ServerEntity_TacticalNode &xSourceNode, const unsigned int uLinkIndex, const Sniper2_ServerEntity_TacticalNode &xTargetNode)
{
    return 0.0f;
}















































































































// match: 0x01444040
// SniperV2_TacticalAStarSearch::Shutdown
void SniperV2_TacticalAStarSearch::Shutdown()
{
}













// match: 0x01444070
// SniperV2_TacticalAStarSearch::EstimateCostToGoal
float SniperV2_TacticalAStarSearch::EstimateCostToGoal(const Sniper2_ServerEntity_TacticalNode &xNode)
{
    return 0.0f;
}
