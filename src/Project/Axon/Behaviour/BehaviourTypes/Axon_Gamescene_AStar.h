#pragma once

#include "Core/Asura_SortAndSearch.h"

class Asura_GenerateEntityNodeHash;
class Asura_ServerEntity_Node;































// vtable: 0x01A12D4C
class Asura_EntityNodeAStar : public Asura_AStarSearch<Asura_ServerEntity_Node,Asura_GenerateEntityNodeHash> {
public:
    // match: 0x017FBCE0
    Asura_EntityNodeAStar() : PARENT(8), m_pxDestinationNode(NULL) {}
    // match: 0x017FBD50
    void SetDestinationNode(const Asura_ServerEntity_Node &xNode) { m_pxDestinationNode = &xNode; }
protected:
    virtual bool InitialiseSearch();
    virtual bool GetNumberOfLinks(const Asura_ServerEntity_Node &xNode, unsigned int &uNumLinks);
    virtual bool CanUseLink(const Asura_ServerEntity_Node &xSourceNode, const unsigned int uLinkIndex);
    virtual bool GetLinkedNode(const Asura_ServerEntity_Node &xSourceNode, const unsigned int uLinkIndex, const Asura_ServerEntity_Node *&pxNode);
    virtual float EstimateCostToGoal(const Asura_ServerEntity_Node &xNode);
    virtual float CalculateTraversalCost(const Asura_ServerEntity_Node &xSourceNode, const unsigned int uLinkIndex, const Asura_ServerEntity_Node &xTargetNode);
    virtual bool GoalAchieved(const Asura_ServerEntity_Node &xNode);
private:
    /* 0x0038 */ const Asura_ServerEntity_Node *m_pxDestinationNode;
public:
    typedef Asura_AStarSearch<Asura_ServerEntity_Node,Asura_GenerateEntityNodeHash> PARENT;
};

// guess: Asura_GenerateEntityNodeHash: out-of-line functions in Axon_Gamescene_AStar.cpp (1)
// pdbx: 0x8C47, 1 bytes
class Asura_GenerateEntityNodeHash {
public:
    unsigned int operator()(const Asura_ServerEntity_Node &xNode) const;
};
