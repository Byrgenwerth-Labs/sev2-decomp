#include "Core/NodeGraph/Asura_FlowGraph_WIP.h"
#include "Blackboard/Asura_Blackboard.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/NodeGraph/Asura_FG_Nodes.h"

#define ASURA_INVALID_HANDLE -1






















































// match: 0x00D1C330
Asura_FlowGraph_WIP::Asura_FlowGraph_WIP()
    : m_iStartNodeHandle(-1)
    , m_iEndNodeHandle(-1)
    , m_bIsPaused(false)
    , m_uOwnerGuid(999u)
    , m_pxBlackboard(NULL)
    , m_pxParentFlowGraph(NULL)
{



}
// match: 0x00D1C450
Asura_FlowGraph_WIP::~Asura_FlowGraph_WIP()
{
}



// match: 0x00D1C4B0
void Asura_FlowGraph_WIP::Execute()
{
    Asura_FG_Node *pxEndNode = GetFlowGraphNode(m_iEndNodeHandle);
    if (pxEndNode != NULL && pxEndNode->IsActivated()) {


        pxEndNode->SetActivated(false);
    }


    NodeConstIter xIter(BeginNodeIteration());
    while (!xIter.IsDone()) {

        const Asura_FG_Node *pxFGNode = static_cast<const Asura_FG_Node *>(xIter.GetData());
        ASURA_ASSERT(!pxFGNode->IsActivated(), "Flowgraph is already executing, did you mean to 'Restart'?");
        xIter.Next();
    }


    m_bIsPaused = false;



    Asura_FG_Node *pxStartNode = GetFlowGraphNode(m_iStartNodeHandle);
    if (pxStartNode != NULL) {

        pxStartNode->SetActivated(true);
    }

    Update();
}

// match: 0x00D1C6C0
bool Asura_FlowGraph_WIP::IsExecuting() const
{
    if (IsFinished()) {
        return false;
    }

    NodeConstIter xIter = BeginNodeIteration();
    while (!xIter.IsDone()) {
        const Asura_FG_Node *pxFGNode = static_cast<const Asura_FG_Node *>(xIter.GetData());
        if (pxFGNode->IsActivated()) {
            return true;
        }
        xIter.Next();
    }

    return false;
}









// match: 0x00D1C810
void Asura_FlowGraph_WIP::Restart()
{
    NodeIter xIter = BeginNodeIteration();
    while (!xIter.IsDone()) {
        Asura_FG_Node *pxFGNode = static_cast<Asura_FG_Node *>(xIter.GetData());
        if (pxFGNode != NULL && pxFGNode->IsActivated()) {
            pxFGNode->SetActivated(false);
        }


        xIter.Next();
    }

    m_bIsPaused = false;
    Execute();
}


// match: 0x00D1C910
void Asura_FlowGraph_WIP::Stop()
{
    if (!IsExecuting()) {
        return;
    }

    NodeIter xIter = BeginNodeIteration();
    while (!xIter.IsDone()) {
        Asura_FG_Node *pxFGNode = static_cast<Asura_FG_Node *>(xIter.GetData());
        if (pxFGNode != NULL && pxFGNode->IsActivated()) {
            pxFGNode->SetActivated(false);
        }


        xIter.Next();
    }

    Asura_FG_Node *pxEndNode = GetFlowGraphNode(m_iEndNodeHandle);
    if (pxEndNode != NULL) {
        pxEndNode->SetActivated(true);
    }

    m_bIsPaused = false;
}









// match: 0x00D1CA40
void Asura_FlowGraph_WIP::Pause()
{
    m_bIsPaused = true;
    NodeIter xIter = BeginNodeIteration();
    while (!xIter.IsDone()) {
        Asura_FG_Node *pxFGNode = static_cast<Asura_FG_Node *>(xIter.GetData());
        if (pxFGNode->IsActivated()) {
            pxFGNode->OnPauseNode(true);
        }
        xIter.Next();
    }
}




// match: 0x00D1CB40
void Asura_FlowGraph_WIP::Resume()
{
    m_bIsPaused = false;
    NodeIter xIter = BeginNodeIteration();
    while (!xIter.IsDone()) {
        Asura_FG_Node *pxFGNode = static_cast<Asura_FG_Node *>(xIter.GetData());
        if (pxFGNode->IsActivated()) {
            pxFGNode->OnPauseNode(false);
        }
        xIter.Next();
    }
}




// match: 0x00D1CC40
bool Asura_FlowGraph_WIP::IsPaused() const
{
    return m_bIsPaused;
}

// match: 0x00D1CC80
Asura_FG_Node *Asura_FlowGraph_WIP::GetFlowGraphNode(const int iHandle)
{
    Asura_FG_Node *pxFGNode = static_cast<Asura_FG_Node *>(GetNode(iHandle));
    return pxFGNode;
}

// match: 0x00D1CCE0
const Asura_FG_Node *Asura_FlowGraph_WIP::GetFlowGraphNode(const int iHandle) const
{
    const Asura_FG_Node *pxFGNode = static_cast<const Asura_FG_Node *>(GetNode(iHandle));
    return pxFGNode;
}

// match: 0x00D1CD40
void Asura_FlowGraph_WIP::Update()
{
    if (m_bIsPaused) {
        return;
    }

    NodeIter xIter = BeginNodeIteration();
    while (!xIter.IsDone()) {
        Asura_FG_Node *pxFGNode = static_cast<Asura_FG_Node *>(xIter.GetData());
        if (pxFGNode->IsActivated()) {
            pxFGNode->Update();
            return;
        }
        xIter.Next();
    }
}








// match: 0x00D1CE30
bool Asura_FlowGraph_WIP::IsFinished() const
{
    const Asura_FG_Node *pxEndNode = GetFlowGraphNode(m_iEndNodeHandle);

    return pxEndNode ? pxEndNode->IsActivated() : true;



}
// match: 0x00D1CEC0
void Asura_FlowGraph_WIP::SetOwnerGuid(const unsigned int uGuid)
{
    m_uOwnerGuid = uGuid;
    for (NodeIter xIter = BeginNodeIteration(); xIter.IsIterating(); xIter.Next()) {
        Asura_FG_Node *pxFGNode = static_cast<Asura_FG_Node *>(xIter.GetData());
        if (pxFGNode->HasNestedGraph()) {
            pxFGNode->GetNestedGraph()->SetOwnerGuid(uGuid);
        }
    }
}






// match: 0x00D1D040
bool Asura_FlowGraph_WIP::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        return false;
    }

    if (!Asura_NodeGraph::ReadFromChunkStream(xStream)) {

        return false;
    }


    delete m_pxBlackboard;
    m_pxBlackboard = NULL;

    xStream >> m_iStartNodeHandle;
    xStream >> m_iEndNodeHandle;
    xStream >> m_bIsPaused;



    bool bSavedBlackboard;
    xStream >> bSavedBlackboard;
    if (bSavedBlackboard) {

        m_pxBlackboard = new Asura_Blackboard;
        if (m_pxBlackboard != NULL) {

            m_pxBlackboard->ReadFromChunkStream(xStream);
        }
    }

    return true;
}
// match: 0x00D1D260
void Asura_FlowGraph_WIP::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    Asura_NodeGraph::WriteToChunkStream(xStream);
    xStream << m_iStartNodeHandle;
    xStream << m_iEndNodeHandle;
    xStream << m_bIsPaused;

    if (m_pxBlackboard != NULL) {
        xStream << true;
        m_pxBlackboard->WriteToChunkStream(xStream);
    } else {
        xStream << false;
    }
}






// match: 0x00D1D340
Asura_Blackboard *Asura_FlowGraph_WIP::FindBlackboardRecursive(const unsigned int uBBDTemplateHashID) const
{
    const Asura_FlowGraph_WIP *pxGraph = this;

    while (pxGraph != NULL) {

        if (pxGraph->m_pxBlackboard != NULL) {

            if (pxGraph->m_pxBlackboard->GetTemplateHashID() == uBBDTemplateHashID) {

                return pxGraph->m_pxBlackboard;
            }
        }
        pxGraph = pxGraph->GetParentFlowGraph();
    }
    return NULL;
}
















































































































































































































































































































































































// match: 0x00D1D420
bool Asura_FG_Node::IsActivated() const
{
    return m_eExecutionState != FLOWGRAPH_NODE_EXECUTION_IDLE;
}
// match: 0x00D1D470
void Asura_FG_Node::Finish(int iOutputNodeHandle)
{
    if (!IsActivated()) {

        ASURA_ASSERT(false, "Node is calling 'Finish' when it is not activated");
        return;
    }

    ASURA_ASSERT(GetParentFlowGraph(), "Expected flow graph object");

    int iNextNodeHandle = iOutputNodeHandle;

    Asura_NG_LinkConstIterator xOutputLinkIter(*this, true);
    if (iNextNodeHandle == ASURA_INVALID_HANDLE && xOutputLinkIter.IsValid()) {


        iNextNodeHandle = xOutputLinkIter.GetData()->GetTargetNodeHandle();

        xOutputLinkIter.Next();
        ASURA_ASSERT(xOutputLinkIter.IsInvalid(), "Expected only 1 output to exist, since an output node was not specified");
    }


    ASURA_ASSERT(iNextNodeHandle != ASURA_INVALID_HANDLE, "Node has finished, but has no outputs");

    SetActivated(false);

    Asura_FG_Node *pxFGNode = GetParentFlowGraph()->GetFlowGraphNode(iNextNodeHandle);


    ASURA_ASSERTF(pxFGNode, "Failed to find output node %d", iNextNodeHandle);
    bool bIsOutput = false;
    Asura_NG_LinkConstIterator xOutputLinkIterAssert(*this, true);
    while (!xOutputLinkIterAssert.IsDone()) {

        if (iNextNodeHandle == xOutputLinkIterAssert.GetData()->GetTargetNodeHandle()) {

            bIsOutput = true;
            break;
        }
        xOutputLinkIterAssert.Next();
    }
    ASURA_ASSERT(bIsOutput, "Passing control to a node which is not one of our outputs");


    if (pxFGNode != NULL) {

        pxFGNode->SetActivated(true);
    }
}
// match: 0x00D1D9F0
bool Asura_FG_Node::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;
    if (uVersion > uCURRENT_CHUNK_VERSION) {
        return false;
    }
    if (!Asura_NG_Node::ReadFromChunkStream(xStream)) {
        return false;
    }
    xStream >> m_bEnabled;

    int iExecutionState;
    xStream >> iExecutionState;
    m_eExecutionState = static_cast<FLOWGRAPH_NODE_EXECUTION>(iExecutionState);

    return true;
}





// match: 0x00D1DB00
void Asura_FG_Node::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    Asura_NG_Node::WriteToChunkStream(xStream);
    xStream << m_bEnabled;
    xStream << static_cast<int>(m_eExecutionState);
}



// match: 0x00D1DB90
unsigned int Asura_FG_Node::GetOwnerGuid()
{
    if (GetParentNodeGraph()) {

        Asura_FlowGraph_WIP *pxParentFlowGraph = static_cast<Asura_FlowGraph_WIP *>(GetParentNodeGraph());
        return pxParentFlowGraph->GetOwnerGuid();
    }
    return 999u;
}
// match: 0x00D1DC50
Asura_FG_Node::Asura_FG_Node()
    : m_bEnabled(true)
    , m_eExecutionState(FLOWGRAPH_NODE_EXECUTION_IDLE)
{
}
// match: 0x00D1DD80
Asura_FlowGraph_WIP *Asura_FG_Node::GetParentFlowGraph() const
{
    return static_cast<Asura_FlowGraph_WIP *>(GetParentNodeGraph());
}
// match: 0x00D1DDD0
void Asura_FG_Node::SetActivated(const bool bActivated)
{
    if (bActivated == IsActivated()) {
        return;
    }

    if (bActivated) {
        m_eExecutionState = FLOWGRAPH_NODE_EXECUTION_STARTING;
        if (!m_bEnabled) {
            Finish(-1);
        }
    } else {
        m_eExecutionState = FLOWGRAPH_NODE_EXECUTION_IDLE;
        if (m_bEnabled) {
            OnExitNode();
        }
    }
}


















// match: 0x00D1DEA0
void Asura_FG_Node::Update()
{


    if (m_eExecutionState == FLOWGRAPH_NODE_EXECUTION_DEBUGPAUSED) {

        return;
    }



    if (m_eExecutionState == FLOWGRAPH_NODE_EXECUTION_IDLE) {

        return;
    }



    if (m_eExecutionState == FLOWGRAPH_NODE_EXECUTION_STARTING) {

        OnEnterNode();

        if (m_eExecutionState == FLOWGRAPH_NODE_EXECUTION_STARTING) {

            m_eExecutionState = FLOWGRAPH_NODE_EXECUTION_RUNNING;
        }
    }



    if (m_eExecutionState == FLOWGRAPH_NODE_EXECUTION_RUNNING) {

        OnUpdateNode();
    }
}
















































































































































// match: 0x00D1DF70
Asura_FG_NodeFactory::Asura_FG_NodeFactory()
{
    AddSupportedType(0x81217164u);
    AddSupportedType(0xA03F515Du);
    AddSupportedType(0x317BE8F8u);
    AddSupportedType(0x06F07945u);
    AddSupportedType(0xC5FE277Fu);
    AddSupportedType(0x50B332A4u);
    AddSupportedType(0x3D2C1F71u);
    AddSupportedType(0xEB58AB36u);
    AddSupportedType(0x1E8A8AE2u);
}
// match: 0x00D1E1F0
Asura_NG_Node *Asura_FG_NodeFactory::CreateNode(const unsigned int uNodeTypeHash) const
{
    Asura_NG_Node *pxNewNode = Asura_NG_NodeFactory::CreateNode(uNodeTypeHash);
    if (pxNewNode != NULL) {

        return pxNewNode;
    }

    switch (uNodeTypeHash) {

    case 0x81217164u: return new Asura_FG_StartNode;
    case 0xA03F515Du: return new Asura_FG_EndNode;
    case 0xD23ECD83u: return new Asura_FG_GuideNode;
    case 0x317BE8F8u: return new Asura_FG_PauseNode;
    case 0x06F07945u: return new Asura_FG_RandomNode;
    case 0xC5FE277Fu: return new Asura_FG_SendMsgNode;
    case 0x50B332A4u: return new Asura_FG_BranchNode;
    case 0x3D2C1F71u: return new Asura_FG_AssignNode;
    case 0xEB58AB36u: return new Asura_FG_SwitchNode;
    case 0x1E8A8AE2u: return new Asura_FG_FlowGraphNode;


    default:
        ASURA_ASSERTF(false, "Unknown node type requested for flowgraph: %d", uNodeTypeHash);
    }
    return NULL;
}









