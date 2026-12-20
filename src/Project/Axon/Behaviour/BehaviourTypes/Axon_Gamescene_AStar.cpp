#include "Behaviour/BehaviourTypes/Axon_Gamescene_AStar.h"
#include "Entity/Locations/Asura_ServerEntity_Node.h"
#include "Entity/Locations/Spline/Asura_ServerNode_Spline.h"
#include "Entity/Asura_Entity_Classification.h"
























// match: 0x01812CC0
unsigned int Asura_GenerateEntityNodeHash::operator()(const Asura_ServerEntity_Node &xNode) const
{
    return xNode.GetGuid();
}
// match: 0x01812D20
bool Asura_EntityNodeAStar::InitialiseSearch()
{
    return PARENT::InitialiseSearch() && (m_pxDestinationNode != NULL);
}
// match: 0x01812DB0
bool Asura_EntityNodeAStar::GetNumberOfLinks(const Asura_ServerEntity_Node &xNode, unsigned int &uNumLinks)
{
    uNumLinks = xNode.GetNumberLinks();
    return true;
}
// match: 0x01812E10
bool Asura_EntityNodeAStar::CanUseLink(const Asura_ServerEntity_Node &xSourceNode, const unsigned int uLinkIndex)
{
    const Asura_ServerEntity_Node *pxNode = Asura_ServerEntity_Node::FindEntity(xSourceNode.GetLink(uLinkIndex));
    if (pxNode != NULL) {
        if (pxNode->IsBaseOrDerivativeOf(AsuraEntityClass_Spline)) {
            const Asura_ServerNode_Spline *pxLink = static_cast<const Asura_ServerNode_Spline *>(pxNode);
            return pxLink->IsEntityActive();
        }
    }

    return false;
}

// match: 0x01812EC0
bool Asura_EntityNodeAStar::GetLinkedNode(const Asura_ServerEntity_Node &xSourceNode, const unsigned int uLinkIndex, const Asura_ServerEntity_Node *&pxNode)
{
    pxNode = NULL;
    const Asura_ServerEntity_Node *pxLinkedNode = Asura_ServerEntity_Node::FindEntity(xSourceNode.GetLink(uLinkIndex));
    if (pxLinkedNode != NULL) {
        if (pxLinkedNode->IsBaseOrDerivativeOf(AsuraEntityClass_Spline)) {
            const Asura_ServerNode_Spline *pxLink = static_cast<const Asura_ServerNode_Spline *>(pxLinkedNode);
            pxNode = Asura_ServerEntity_Node::FindEntity(pxLink->GetTargetGuid());
        }
    }

    return pxNode != NULL;
}
// match: 0x01812FA0
float Asura_EntityNodeAStar::EstimateCostToGoal(const Asura_ServerEntity_Node &xNode)
{
    if (m_pxDestinationNode != NULL) {
        return (m_pxDestinationNode->GetPosition() - xNode.GetPosition()).Magnitude();
    } else {
        return 0.0f;
    }
}





// match: 0x018130D0
float Asura_EntityNodeAStar::CalculateTraversalCost(const Asura_ServerEntity_Node &xSourceNode, const unsigned int uLinkIndex, const Asura_ServerEntity_Node &xTargetNode)
{
    const Asura_ServerEntity_Node *pxLinkedNode = Asura_ServerEntity_Node::FindEntity(xSourceNode.GetLink(uLinkIndex));
    if (pxLinkedNode != NULL) {
        if (pxLinkedNode->IsBaseOrDerivativeOf(AsuraEntityClass_Spline)) {
            const Asura_ServerNode_Spline *pxLink = static_cast<const Asura_ServerNode_Spline *>(pxLinkedNode);
            return pxLink->GetTotalLength();
        }
    }

    return 0.0f;
}
// match: 0x01813180
bool Asura_EntityNodeAStar::GoalAchieved(const Asura_ServerEntity_Node &xNode)
{
    if (m_pxDestinationNode != NULL) {
        return xNode.GetGuid() == m_pxDestinationNode->GetGuid();
    } else {
        return true;
    }
}
