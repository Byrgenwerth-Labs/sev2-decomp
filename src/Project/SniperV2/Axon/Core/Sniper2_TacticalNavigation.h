#pragma once

#include "Core/Asura_SortAndSearch.h"
#include "Entity/Locations/TacticalNode/Sniper2_ServerEntity_TacticalNode.h"

class Asura_Vector_3;

// guess: RouteType: read by 170 modules; narrowest common header (170 readers)
// pdbx: 0xD09E, 4 bytes
enum RouteType {
    DIRECT_ROUTE = 0,
    FLANKING_ROUTE = 1,
    MAX_ROUTE_TYPES = 2,
};

// guess: TacticalNavData: read by 170 modules; narrowest common header (170 readers)
// pdbx: 0xD7DE, 20 bytes
struct TacticalNavData {
    /* 0x0000 */ unsigned int m_uNearestTacticalNode;
    /* 0x0004 */ unsigned int m_uDestinationTacticalNode;
    /* 0x0008 */ unsigned int m_uCurrentRouteSegmentIndex;
    /* 0x000C */ unsigned int m_uRouteLength;
    /* 0x0010 */ unsigned int *m_puRoute;
};























// pdbx: 0xD56B, 1 bytes
class Sniper2_TacticalNavigation {
public:
    static void GetNearestTacticalPoint(unsigned int &uGuid, Asura_Vector_3 &xPosition);
    static void GetNearestTacticalPointInDirection(unsigned int &uGuid, Asura_Vector_3 &xPosition, Asura_Vector_3 &xDirection);
    static void GetNearestTacticalPointFromDirection(unsigned int &uGuid, Asura_Vector_3 &xPosition, Asura_Vector_3 &xDirection);
    static bool GetRouteTo(TacticalNavData &xNavData, Asura_Vector_3 &xStartPosition, Asura_Vector_3 &xDestinationPosition, RouteType eRouteType);
    static bool GetDirectRouteTo(TacticalNavData &xNavData, Asura_Vector_3 &xStartPosition, Asura_Vector_3 &xDestinationPosition);
    static bool GetFlankingRouteTo(TacticalNavData &xNavData, Asura_Vector_3 &xStartPosition, Asura_Vector_3 &xDestinationPosition);
    // match: 0x01444000
    static Asura_Vector_3 &GetStartPosition() { return s_xStartPosition; }
    static Asura_Vector_3 &GetDestinationPosition();
    static Asura_Vector_3 s_xStartPosition;
    static Asura_Vector_3 s_xDestPosition;
};


// pdbx: 0xD571, 1 bytes
class Sniper2_TacticalAStar_GenerateNodeHash {
public:
    // match: 0x01448050
    unsigned int operator()(const Sniper2_ServerEntity_TacticalNode &xTacNode) const
    {
        return xTacNode.GetGuid();
    }
};

// guess: SniperV2_TacticalAStarSearch: out-of-line functions in Sniper2_TacticalNavigation.cpp (11)
// vtable: 0x019C722C
class SniperV2_TacticalAStarSearch : public Asura_AStarSearch<Sniper2_ServerEntity_TacticalNode,Sniper2_TacticalAStar_GenerateNodeHash> {
public:
    SniperV2_TacticalAStarSearch(TacticalNavData &xNavData, RouteType eRouteType, unsigned int uLastSearchLength);
    virtual ~SniperV2_TacticalAStarSearch();
    void SelectAllLinked();
    static void Shutdown();
protected:
    virtual bool GetNumberOfLinks(const Sniper2_ServerEntity_TacticalNode &xNode, unsigned int &uNumLinks);
    virtual bool CanUseLink(const Sniper2_ServerEntity_TacticalNode &xSourceNode, const unsigned int uLinkIndex);
    virtual bool GetLinkedNode(const Sniper2_ServerEntity_TacticalNode &xSourceNode, const unsigned int uLinkIndex, const Sniper2_ServerEntity_TacticalNode *&pxNode);
    virtual float EstimateCostToGoal(const Sniper2_ServerEntity_TacticalNode &xNode);
    virtual float CalculateTraversalCost(const Sniper2_ServerEntity_TacticalNode &xSourceNode, const unsigned int uLinkIndex, const Sniper2_ServerEntity_TacticalNode &xTargetNode);
    virtual bool GoalAchieved(const Sniper2_ServerEntity_TacticalNode &xNode);
    float CalculateDirectTraversalCost(const Sniper2_ServerEntity_TacticalNode &xSourceNode, const unsigned int uLinkIndex, const Sniper2_ServerEntity_TacticalNode &xTargetNode);
    float CalculateFlankingTraversalCost(const Sniper2_ServerEntity_TacticalNode &xSourceNode, const unsigned int uLinkIndex, const Sniper2_ServerEntity_TacticalNode &xTargetNode);
private:
    /* 0x0038 */ unsigned int m_uStartTacNodeGuid;
    /* 0x003C */ unsigned int m_uDestTacNodeGuid;
    /* 0x0040 */ unsigned int m_uLastSearchLength;
    /* 0x0044 */ RouteType m_eRouteType;
};
