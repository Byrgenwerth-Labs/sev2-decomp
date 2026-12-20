#include "Core/Asura_FlowGraph.h"
#include "Core/Asura_FlowGraph_Nodes.h"
#include "Blackboard/Asura_Blackboard.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Network/Asura_Message.h"
#include "Core/Asura_String.h"
#include "Core/Asura_Handle.h"

// data: 0x01A2CAB8
int Asura_FlowGraph::s_iNextHandle = 10;















// data: 0x01A453C0
Asura_FlowGraph_DefaultNodeFactory Asura_FlowGraph::s_xDefaultNodeFactory; // dynamic initializer 0x018BD430





























// match: 0x00C94420
// Asura_FlowGraph::Asura_FlowGraph
Asura_FlowGraph::Asura_FlowGraph()
    : m_xNodes(NULL), m_xComments(NULL), m_bIsPaused(false), m_uOwnerGuid(999u), m_pxBlackboard(NULL), m_pxParentFlowGraph(NULL), m_pxNodeFactory(&Asura_FlowGraph::s_xDefaultNodeFactory)
{
    Clear();




}
// pdbx: overlap: the first line entry of Asura_FlowGraph::~Asura_FlowGraph is line 69, but line 66 is the first free one
// match: 0x00C94550
// Asura_FlowGraph::~Asura_FlowGraph
Asura_FlowGraph::~Asura_FlowGraph()
{
    while (!m_xNodes.IsEmpty()) {
        delete *m_xNodes.GetFront();
        m_xNodes.PopFront();
    }
    while (!m_xComments.IsEmpty()) {
        delete *m_xComments.GetFront();
        m_xComments.PopFront();
    }
    delete m_pxBlackboard;
}








// match: 0x00C94830
// Asura_FlowGraph::Execute
void Asura_FlowGraph::Execute()
{
    Asura_FlowGraph_Node *pxEndNode = GetNode(1);
    if (pxEndNode != NULL && pxEndNode->IsActivated()) {
        pxEndNode->SetActivated(false);
    }


    Asura_Iterator_List<Asura_Collection_LinkedList<Asura_FlowGraph_Node *>,Asura_FlowGraph_Node *,Asura_CollectionNode_DoublyLinkedList_Base<Asura_FlowGraph_Node *> > xIter = m_xNodes.BeginIteration();
    while (!xIter.IsDone()) {
        Asura_FlowGraph_Node *pxNode = xIter.GetData();




        ASURA_ASSERTF(!pxNode->IsActivated(), "Flowgraph own by GUID %d is already executing, did you mean to 'Restart'?", pxNode->GetOwnerGuid());
        xIter.Next();
    }
    m_bIsPaused = false;
    Asura_FlowGraph_Node *pxStartNode = GetNode(0);
    if (pxStartNode != NULL) {
        pxStartNode->SetActivated(true);
    }
    Update();
} // pdbx: the closing brace's line entry is line 124
// pdbx: overlap: the first line entry of Asura_FlowGraph::IsExecuting is line 128, but line 130 is the first free one
// match: 0x00C94A30
// Asura_FlowGraph::IsExecuting
bool Asura_FlowGraph::IsExecuting() const
{
    if (IsFinished()) {
        return false;
    }
    Asura_ConstIterator_List<Asura_Collection_LinkedList<Asura_FlowGraph_Node *>,Asura_FlowGraph_Node *,Asura_CollectionNode_DoublyLinkedList_Base<Asura_FlowGraph_Node *> > xIter = m_xNodes.BeginIteration();
    while (!xIter.IsDone()) {
        Asura_FlowGraph_Node *pxNode = xIter.GetData();
        if (pxNode->IsActivated()) {
            return true;
        }

        xIter.Next();
    }
    return false;
}
// match: 0x00C94B30
// Asura_FlowGraph::Restart
void Asura_FlowGraph::Restart()
{
    Asura_Iterator_List<Asura_Collection_LinkedList<Asura_FlowGraph_Node *>,Asura_FlowGraph_Node *,Asura_CollectionNode_DoublyLinkedList_Base<Asura_FlowGraph_Node *> > xIter = m_xNodes.BeginIteration();
    while (!xIter.IsDone()) {
        Asura_FlowGraph_Node *pxNode = xIter.GetData();
        if (pxNode != NULL && pxNode->IsActivated()) {
            pxNode->SetActivated(false);
        }
        xIter.Next();
    }
    m_bIsPaused = false;
    Execute();
}
// match: 0x00C94C30
// Asura_FlowGraph::Stop
void Asura_FlowGraph::Stop()
{
    if (!IsExecuting()) {
        return;
    }


    Asura_Iterator_List<Asura_Collection_LinkedList<Asura_FlowGraph_Node *>,Asura_FlowGraph_Node *,Asura_CollectionNode_DoublyLinkedList_Base<Asura_FlowGraph_Node *> > xIter = m_xNodes.BeginIteration();
    while (!xIter.IsDone()) {

        Asura_FlowGraph_Node *pxNode = xIter.GetData();
        if (pxNode != NULL && pxNode->IsActivated()) {
            pxNode->SetActivated(false);
        }
        xIter.Next();
    }

    Asura_FlowGraph_Node *pxEndNode = GetNode(1);
    if (pxEndNode != NULL) {

        pxEndNode->SetActivated(true);
    }



    m_bIsPaused = false;
}
// match: 0x00C94D70
// Asura_FlowGraph::Pause
void Asura_FlowGraph::Pause()
{
    m_bIsPaused = true;
    Asura_Iterator_List<Asura_Collection_LinkedList<Asura_FlowGraph_Node *>,Asura_FlowGraph_Node *,Asura_CollectionNode_DoublyLinkedList_Base<Asura_FlowGraph_Node *> > xIter = m_xNodes.BeginIteration();
    while (!xIter.IsDone()) {

        Asura_FlowGraph_Node *pxNode = xIter.GetData();
        if (pxNode->IsActivated()) {
            pxNode->OnPauseNode(true);
        }
        xIter.Next();
    }
}
// match: 0x00C94E70
// Asura_FlowGraph::Resume
void Asura_FlowGraph::Resume()
{
    m_bIsPaused = false;
    Asura_Iterator_List<Asura_Collection_LinkedList<Asura_FlowGraph_Node *>,Asura_FlowGraph_Node *,Asura_CollectionNode_DoublyLinkedList_Base<Asura_FlowGraph_Node *> > xIter = m_xNodes.BeginIteration();
    while (!xIter.IsDone()) {

        Asura_FlowGraph_Node *pxNode = xIter.GetData();
        if (pxNode->IsActivated()) {
            pxNode->OnPauseNode(false);
        }
        xIter.Next();
    }
}
// match: 0x00C94F70
// Asura_FlowGraph::IsPaused
bool Asura_FlowGraph::IsPaused() const
{
    return m_bIsPaused;
}
// match: 0x00C94FB0
// Asura_FlowGraph::Update
void Asura_FlowGraph::Update()
{
    if (m_bIsPaused) {
        return;
    }





    Asura_Iterator_List<Asura_Collection_LinkedList<Asura_FlowGraph_Node *>,Asura_FlowGraph_Node *,Asura_CollectionNode_DoublyLinkedList_Base<Asura_FlowGraph_Node *> > xIter = m_xNodes.BeginIteration();
    while (!xIter.IsDone()) {

        Asura_FlowGraph_Node *pxNode = xIter.GetData();
        if (pxNode->IsActivated()) {
            pxNode->Update();
            return;
        }
        xIter.Next();
    }
}
// match: 0x00C950A0
// Asura_FlowGraph::IsFinished
bool Asura_FlowGraph::IsFinished() const
{
    const Asura_FlowGraph_Node *pxEndNode = GetNode(1);
    return (pxEndNode != NULL) ? pxEndNode->IsActivated() : true;
}
// match: 0x00C95140
// Asura_FlowGraph::CreateNode
int Asura_FlowGraph::CreateNode(unsigned int uNodeType)
{
    // pdbx: partial lift (1 of 33 instructions unrecognised)
    const Asura_FlowGraph_NodeFactory *pxFactory;
    Asura_FlowGraph_Node *pxNewNode;
    pxFactory = GetNodeFactory();
    if (pxFactory != NULL) {
        pxNewNode = pxFactory->CreateNode(uNodeType);
        if (pxNewNode != NULL) {
            pxNewNode->m_pxParentFlowGraph = this;
            pxNewNode->m_iHandle = Asura_FlowGraph::GetNextNodeHandle();
            m_xNodes.PushBack(pxNewNode);

            return pxNewNode->m_iHandle;
        }
    }

    return -1;
}
// match: 0x00C95210
// Asura_FlowGraph::GetNodeFactory
const Asura_FlowGraph_NodeFactory *Asura_FlowGraph::GetNodeFactory() const
{
    if (m_pxParentFlowGraph != NULL) {


        return m_pxParentFlowGraph->GetNodeFactory();
    }

    if (m_pxNodeFactory != NULL) {

        return m_pxNodeFactory;
    }

    return NULL;
}
// match: 0x00C95290
// Asura_FlowGraph::GetNode
Asura_FlowGraph_Node *Asura_FlowGraph::GetNode(int iNodeHandle)
{
    Asura_Iterator_List<Asura_Collection_LinkedList<Asura_FlowGraph_Node *>,Asura_FlowGraph_Node *,Asura_CollectionNode_DoublyLinkedList_Base<Asura_FlowGraph_Node *> > xIter = m_xNodes.BeginIteration();
    while (!xIter.IsDone()) {
        Asura_FlowGraph_Node *pxNode = xIter.GetData();
        if (pxNode != NULL && pxNode->GetHandle() == iNodeHandle) {
            return pxNode;
        }
        xIter.Next();
    }
    return NULL;
} // pdbx: the closing brace's line entry is line 334
// pdbx: overlap: the first line entry of Asura_FlowGraph::GetNode is line 337, but line 336 is the first free one
// match: 0x00C95380
// Asura_FlowGraph::GetNode
const Asura_FlowGraph_Node *Asura_FlowGraph::GetNode(int iNodeHandle) const
{
    Asura_ConstIterator_List<Asura_Collection_LinkedList<Asura_FlowGraph_Node *>,Asura_FlowGraph_Node *,Asura_CollectionNode_DoublyLinkedList_Base<Asura_FlowGraph_Node *> > xIter = m_xNodes.BeginIteration();
    while (!xIter.IsDone()) {
        Asura_FlowGraph_Node *pxNode = xIter.GetData();
        if (pxNode != NULL && pxNode->GetHandle() == iNodeHandle) {
            return pxNode;
        }
        xIter.Next();
    }
    return NULL;
} // pdbx: the closing brace's line entry is line 349
// pdbx: overlap: the first line entry of Asura_FlowGraph::DestroyNode is line 352, but line 355 is the first free one
// match: 0x00C95470
// Asura_FlowGraph::DestroyNode
void Asura_FlowGraph::DestroyNode(int iNodeHandle)
{
    Asura_Iterator_List<Asura_Collection_LinkedList<Asura_FlowGraph_Node *>,Asura_FlowGraph_Node *,Asura_CollectionNode_DoublyLinkedList_Base<Asura_FlowGraph_Node *> > xIter = m_xNodes.BeginIteration();
    while (!xIter.IsDone()) {
        Asura_FlowGraph_Node *pxNode = xIter.GetData();
        if (pxNode->GetHandle() == iNodeHandle) {
            m_xNodes.Erase(xIter);
            delete pxNode;
        } else {
            if (pxNode->IsOutput(iNodeHandle)) {
                pxNode->RemoveOutput(iNodeHandle);
            }
        }
        xIter.Next();
    }
}
// pdbx: overlap: the first line entry of Asura_FlowGraph::ReadFromChunkStream is line 371, but line 381 is the first free one


































// match: 0x00C955F0
// Asura_FlowGraph::ReadFromChunkStream
bool Asura_FlowGraph::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    int iVersion;
    xStream >> iVersion;
    if (iVersion > 0) {
        return false;
    }
    xStream >> m_bIsPaused;
    unsigned int uNodes;
    xStream >> uNodes;
    while (!m_xNodes.IsEmpty()) {
        delete *m_xNodes.GetBack();
        m_xNodes.PopBack();
    }
    while (!m_xComments.IsEmpty()) {
        delete *m_xComments.GetBack();
        m_xComments.PopBack();
    }
    delete m_pxBlackboard;
    for (unsigned int uNode = 0u; uNode < uNodes; uNode++) {
        unsigned int uNodeHash;
        xStream >> uNodeHash;
        int iNewNode = CreateNode(uNodeHash);
        Asura_FlowGraph_Node *pxNewNode = GetNode(iNewNode);
        if (pxNewNode == NULL) {
            return false;
        }
        if (!pxNewNode->ReadFromChunkStream(xStream)) {
            return false;
        } else {
            Asura_FlowGraph::s_iNextHandle = Asura_Maths::Max<int>(pxNewNode->GetHandle() + 1, Asura_FlowGraph::s_iNextHandle);
        }
    }
    unsigned int uNumComments;
    xStream >> uNumComments;
    for (unsigned int uComment = 0u; uComment < uNumComments; uComment++) {




























        Asura_FlowGraph_Comment *pxNewComment = new Asura_FlowGraph_Comment;
        if (pxNewComment == NULL) {
            return false;
        }
        pxNewComment->m_pxParentFlowGraph = this;
        if (!pxNewComment->ReadFromChunkStream(xStream)) {
            delete pxNewComment;
            return false;
        } else {
            m_xComments.PushBack(pxNewComment);
            Asura_FlowGraph::s_iNextHandle = Asura_Maths::Max<int>(pxNewComment->GetHandle() + 1, Asura_FlowGraph::s_iNextHandle);
        }
    }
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

// match: 0x00C95B70
// Asura_FlowGraph::WriteToChunkStream
void Asura_FlowGraph::WriteToChunkStream(Asura_Chunk_Stream &xStream)
{
    xStream << 0;
    xStream << m_bIsPaused;


    xStream << m_xNodes.GetSize();

    for (Asura_Iterator_List<Asura_Collection_LinkedList<Asura_FlowGraph_Node *>,Asura_FlowGraph_Node *,Asura_CollectionNode_DoublyLinkedList_Base<Asura_FlowGraph_Node *> > xIter = m_xNodes.BeginIteration(); xIter.IsIterating(); xIter.Next()) {
        Asura_FlowGraph_Node *pxNode = xIter.GetData();
        xStream << pxNode->GetTypeHash();
        pxNode->WriteToChunkStream(xStream);
    }

    xStream << m_xComments.GetSize();

    for (Asura_Iterator_List<Asura_Collection_LinkedList<Asura_FlowGraph_Comment *>,Asura_FlowGraph_Comment *,Asura_CollectionNode_DoublyLinkedList_Base<Asura_FlowGraph_Comment *> > xIter = m_xComments.BeginIteration(); xIter.IsIterating(); xIter.Next()) {
        xIter.GetData()->WriteToChunkStream(xStream);
    }

    if (m_pxBlackboard != NULL) {

        xStream << true;
        m_pxBlackboard->WriteToChunkStream(xStream);
    } else {
        xStream << false;
    }

}
// match: 0x00C95D70
// Asura_FlowGraph::NodeHasInputs
bool Asura_FlowGraph::NodeHasInputs(int iNodeHandle)
{
    Asura_Iterator_List<Asura_Collection_LinkedList<Asura_FlowGraph_Node *>,Asura_FlowGraph_Node *,Asura_CollectionNode_DoublyLinkedList_Base<Asura_FlowGraph_Node *> > xIter = m_xNodes.BeginIteration();
    while (!xIter.IsDone()) {
        Asura_FlowGraph_Node *pxNode = xIter.GetData();
        if (pxNode->IsOutput(iNodeHandle)) {

            return true;
        }

        xIter.Next();
    }

    return false;
}
// match: 0x00C95E50
// Asura_FlowGraph::NodeHasOutputs
bool Asura_FlowGraph::NodeHasOutputs(int iNodeHandle)
{
    Asura_FlowGraph_Node *pxNode;
    pxNode = GetNode(iNodeHandle);
    if (pxNode != NULL) {
        return pxNode->m_xOutputs.IsEmpty() == 0;
    }
    return false;
}
// match: 0x00C95EF0
// Asura_FlowGraph::GetNextNodeHandle
int Asura_FlowGraph::GetNextNodeHandle()
{
    return Asura_FlowGraph::s_iNextHandle++;
}
// pdbx: overlap: the first line entry of Asura_FlowGraph::Clear is line 548, but line 546 is the first free one












// match: 0x00C95F50
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
// Asura_FlowGraph::Clear
void Asura_FlowGraph::Clear()
{
    // pdbx: partial lift (1 of 110 instructions unrecognised)
    Asura_FlowGraph_Node *pxStartNode;
    Asura_FlowGraph_Node *pxEndNode;
    while (!m_xNodes.IsEmpty()) {
        delete *m_xNodes.GetFront();
        m_xNodes.PopFront();
    }
    while (!m_xComments.IsEmpty()) {
        delete *m_xComments.GetFront();
        m_xComments.PopFront();
    }







    pxStartNode = new Asura_FlowGraph_StartNode;
    pxStartNode->m_iHandle = 0;
    pxStartNode->m_pxParentFlowGraph = this;
    m_xNodes.PushBack(pxStartNode);

    pxEndNode = new Asura_FlowGraph_EndNode;
    pxEndNode->m_iHandle = 1;
    pxEndNode->m_pxParentFlowGraph = this;
    m_xNodes.PushBack(pxEndNode);


    pxStartNode->AddOutput(pxEndNode);





}
// match: 0x00C961B0
// Asura_FlowGraph::HandleMessage
bool Asura_FlowGraph::HandleMessage(const Asura_Message *pxMessage)
{
    Asura_Iterator_List<Asura_Collection_LinkedList<Asura_FlowGraph_Node *>,Asura_FlowGraph_Node *,Asura_CollectionNode_DoublyLinkedList_Base<Asura_FlowGraph_Node *> > xIter = m_xNodes.BeginIteration();
    while (!xIter.IsDone()) {
        Asura_FlowGraph_Node *pxNode = xIter.GetData();
        if (pxNode->HandleMessage(pxMessage)) {

            return true;
        }

        xIter.Next();
    }

    return false;
}
// pdbx: overlap: the first line entry of Asura_FlowGraph::SetOwnerGuid is line 607, but line 604 is the first free one
// match: 0x00C962B0
// Asura_FlowGraph::SetOwnerGuid
void Asura_FlowGraph::SetOwnerGuid(const unsigned int uGuid)
{
    m_uOwnerGuid = uGuid;


    Asura_Iterator_List<Asura_Collection_LinkedList<Asura_FlowGraph_Node *>,Asura_FlowGraph_Node *,Asura_CollectionNode_DoublyLinkedList_Base<Asura_FlowGraph_Node *> > xIter = m_xNodes.BeginIteration();

    for (; xIter.IsIterating(); xIter.Next()) {

        Asura_FlowGraph_Node *pxNode = xIter.GetData();
        if (pxNode->HasNestedGraph()) {
            pxNode->GetNestedGraph()->SetOwnerGuid(uGuid);
        }
    }
}
// pdbx: overlap: the first line entry of Asura_FlowGraph::GetOwnerGuid is line 627, but line 624 is the first free one
// match: 0x00C963C0
// Asura_FlowGraph::GetOwnerGuid
unsigned int Asura_FlowGraph::GetOwnerGuid() const
{
    return m_uOwnerGuid;
} // pdbx: the closing brace's line entry is line 629
// pdbx: overlap: the first line entry of Asura_FlowGraph::FindBlackboardRecursive is line 632, but line 631 is the first free one
// match: 0x00C96400
// Asura_FlowGraph::FindBlackboardRecursive
Asura_Blackboard *Asura_FlowGraph::FindBlackboardRecursive(const unsigned int uBBDTemplateHashID) const
{
    const Asura_FlowGraph *pxGraph;
    pxGraph = this;
    while (pxGraph != NULL) {
        if (pxGraph->m_pxBlackboard != NULL) {
            if (pxGraph->m_pxBlackboard->GetTemplateHashID() == uBBDTemplateHashID) {
                return pxGraph->m_pxBlackboard;
            }
        }
        pxGraph = pxGraph->GetParentFlowGraph();
    }
    return NULL;
} // pdbx: the closing brace's line entry is line 645


































































































































































































































































































































































































































































































































































































































// match: 0x00C96520
// Asura_FlowGraph_Node::Asura_FlowGraph_Node
Asura_FlowGraph_Node::Asura_FlowGraph_Node()
    : m_pxParentFlowGraph(NULL), m_bEnabled(true), m_xOutputs(static_cast<Asura_CollectionHelper_Allocation *>(NULL)), m_iHandle(-1), m_eExecutionState(FLOWGRAPH_NODE_EXECUTION_IDLE)
{
    m_xOutputs.Reserve(16u);







}
// match: 0x00C96740
// Asura_FlowGraph_Node::~Asura_FlowGraph_Node
Asura_FlowGraph_Node::~Asura_FlowGraph_Node()
{

}
// pdbx: overlap: the first line entry of Asura_FlowGraph_Node::Update is line 1281, but line 1278 is the first free one
// match: 0x00C967A0
// Asura_FlowGraph_Node::Update
void Asura_FlowGraph_Node::Update()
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
// pdbx: overlap: the first line entry of Asura_FlowGraph_Node::AddOutput is line 1317, but line 1314 is the first free one
// match: 0x00C96870
// Asura_FlowGraph_Node::AddOutput
void Asura_FlowGraph_Node::AddOutput(const Asura_FlowGraph_Node *pxNode)
{
    if (pxNode == NULL) {
        return;
    }
    AddOutput(pxNode->GetHandle());
}
// pdbx: overlap: the first line entry of Asura_FlowGraph_Node::AddOutput is line 1327, but line 1324 is the first free one



// match: 0x00C968E0
// Asura_FlowGraph_Node::AddOutput
void Asura_FlowGraph_Node::AddOutput(int iHandle)
{
    for (unsigned int uOutput = 0u; uOutput < m_xOutputs.GetSize(); uOutput++) {
        if (m_xOutputs[uOutput] == iHandle) {
            return;
        }
    }




    ASURA_ASSERTF(m_pxParentFlowGraph->GetNode( iHandle ), "%d is not a valid node handle", iHandle);
    if (m_xOutputs.GetSize() == GetMaxOutputs()) {
        m_xOutputs.PopFront();
    }
    m_xOutputs.PushBack(iHandle);
}
// pdbx: overlap: the first line entry of Asura_FlowGraph_Node::ClearOutputs is line 1354, but line 1355 is the first free one
// match: 0x00C96A70
// Asura_FlowGraph_Node::ClearOutputs
void Asura_FlowGraph_Node::ClearOutputs()
{
    m_xOutputs.Clear();
} // pdbx: the closing brace's line entry is line 1360
// pdbx: overlap: the first line entry of Asura_FlowGraph_Node::GetMaxOutputs is line 1364, but line 1362 is the first free one
// match: 0x00C96AD0
// Asura_FlowGraph_Node::GetMaxOutputs
unsigned int Asura_FlowGraph_Node::GetMaxOutputs() const
{
    return 1u;
} // pdbx: the closing brace's line entry is line 1366
// pdbx: overlap: the first line entry of Asura_FlowGraph_Node::IsOutput is line 1370, but line 1369 is the first free one
// match: 0x00C96B10
// Asura_FlowGraph_Node::IsOutput
bool Asura_FlowGraph_Node::IsOutput(int iHandle) const
{
    unsigned int uOutput;
    uOutput = 0u;
    for (; uOutput < m_xOutputs.GetSize(); uOutput = uOutput + 1) {
        if (m_xOutputs[uOutput] == iHandle) {
            return true;
        }
    }
    return false;
} // pdbx: the closing brace's line entry is line 1379
// pdbx: overlap: the first line entry of Asura_FlowGraph_Node::RemoveOutput is line 1383, but line 1383 is the first free one
// match: 0x00C96BB0
// Asura_FlowGraph_Node::RemoveOutput
void Asura_FlowGraph_Node::RemoveOutput(int iHandle)
{
    Asura_Iterator_RandomAccess<Asura_Collection_Vector<int> > xIter = m_xOutputs.BeginIteration();
    while (!xIter.IsDone()) {
        if (xIter.GetData() == iHandle) {
            m_xOutputs.Erase(xIter);
        }
        xIter.Next();
    }
}
// pdbx: overlap: the first line entry of Asura_FlowGraph_Node::GetHandle is line 1400, but line 1397 is the first free one
// match: 0x00C96C90
// Asura_FlowGraph_Node::GetHandle
int Asura_FlowGraph_Node::GetHandle() const
{
    return m_iHandle;
} // pdbx: the closing brace's line entry is line 1402
// pdbx: overlap: the first line entry of Asura_FlowGraph_Node::ReadFromChunkStream is line 1406, but line 1404 is the first free one
// match: 0x00C96CD0
// Asura_FlowGraph_Node::ReadFromChunkStream
bool Asura_FlowGraph_Node::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    int iVersion;
    xStream >> iVersion;
    if (iVersion > 0) {
        return false;
    }
    xStream >> m_iHandle;
    int iOutputs = 0;
    xStream >> iOutputs;
    ClearOutputs();
    for (int iOutput = 0; iOutput < iOutputs; iOutput++) {
        int iHandle;
        xStream >> iHandle;
        m_xOutputs.PushBack(iHandle);
    }
    xStream.Skip(8u);
    xStream >> m_bEnabled;
    xStream.Skip(1u);
    xStream.SkipString();
    int iExecutionState;
    xStream >> iExecutionState;
    m_eExecutionState = static_cast<FLOWGRAPH_NODE_EXECUTION>(iExecutionState);
    return true;
}
// match: 0x00C96EC0
// Asura_FlowGraph_Node::WriteToChunkStream
void Asura_FlowGraph_Node::WriteToChunkStream(Asura_Chunk_Stream &xStream)
{
    xStream << 0;
    xStream << m_iHandle;
    xStream << m_xOutputs.GetSize();
    Asura_Iterator_RandomAccess<Asura_Collection_Vector<int> > xIter = m_xOutputs.BeginIteration();
    while (!xIter.IsDone()) {
        xStream << xIter.GetData();
        xIter.Next();
    }
    Asura_Vector_2 xJunk;
    xJunk.Zero();
    xStream << xJunk;
    xStream << m_bEnabled;
    bool bJunk = false;
    xStream << bJunk;
    Asura_String xJunkString;
    xStream << xJunkString;
    xStream << m_eExecutionState;
}
// match: 0x00C970E0
// Asura_FlowGraph_Node::HandleMessage
bool Asura_FlowGraph_Node::HandleMessage(const Asura_Message *pxMessage)
{
    return false;
}
// match: 0x00C97120
// Asura_FlowGraph_Node::GetOwnerGuid
unsigned int Asura_FlowGraph_Node::GetOwnerGuid()
{
    if (m_pxParentFlowGraph != NULL) {

        return m_pxParentFlowGraph->GetOwnerGuid();
    }
    return 999u;
}
























































// match: 0x00C97190
// Asura_FlowGraph_Node::Finish
void Asura_FlowGraph_Node::Finish(int iOutputNodeHandle)
{
    if (!IsActivated()) {

        ASURA_ASSERT(false, "Node is calling 'Finish' when it is not activated");
        return;
    }

    ASURA_ASSERT(m_pxParentFlowGraph, "Expected flow graph object");
    int iNextNode = iOutputNodeHandle;
    if (iNextNode == -1 && m_xOutputs.GetSize()) {




        ASURA_ASSERT(m_xOutputs.GetSize() == 1, "Expected only 1 output to exist, since an output node was not specified");
        iNextNode = *m_xOutputs.GetFront();
    }

    ASURA_ASSERT(iNextNode != ASURA_INVALID_HANDLE, "Node has finished, but has no outputs");
    SetActivated(false);
    Asura_FlowGraph_Node *pxNode = m_pxParentFlowGraph->GetNode(iNextNode);




    ASURA_ASSERTF(pxNode, "Failed to find output node %d", iNextNode);
    bool bIsOutput = false;
    Asura_Iterator_RandomAccess<Asura_Collection_Vector<int> > xIter = m_xOutputs.BeginIteration();
    while (!xIter.IsDone()) {
        if (iNextNode == xIter.GetData()) {
            bIsOutput = true;
            break;
        }
        xIter.Next();
    }


    ASURA_ASSERT(bIsOutput, "Passing control to a node which is not one of our outputs");
    if (pxNode != NULL) {
        pxNode->SetActivated(true);
    }
} // pdbx: the closing brace's line entry is line 1560
// pdbx: overlap: the first line entry of Asura_FlowGraph_Node::IsActivated is line 1564, but line 1563 is the first free one
// match: 0x00C97560
// Asura_FlowGraph_Node::IsActivated
bool Asura_FlowGraph_Node::IsActivated() const
{
    return m_eExecutionState != FLOWGRAPH_NODE_EXECUTION_IDLE;
} // pdbx: the closing brace's line entry is line 1566
// pdbx: overlap: the first line entry of Asura_FlowGraph_Node::IsEnabled is line 1570, but line 1570 is the first free one
// match: 0x00C975B0
// Asura_FlowGraph_Node::IsEnabled
bool Asura_FlowGraph_Node::IsEnabled() const
{
    return m_bEnabled;
} // pdbx: the closing brace's line entry is line 1572
// pdbx: overlap: the first line entry of Asura_FlowGraph_Node::SetActivated is line 1575, but line 1577 is the first free one
// match: 0x00C975F0
// Asura_FlowGraph_Node::SetActivated
void Asura_FlowGraph_Node::SetActivated(const bool bActivated)
{
    if (bActivated == IsActivated()) {
        return;
    }
    if (bActivated) {





        m_eExecutionState = FLOWGRAPH_NODE_EXECUTION_STARTING;

        if (!m_bEnabled) {

            Finish(-1);
        }

        return;
    }

    m_eExecutionState = FLOWGRAPH_NODE_EXECUTION_IDLE;

    if (m_bEnabled) {

        OnExitNode();

    }
}
// match: 0x00C976C0
// Asura_FlowGraph_Node::GetNumOutputs
unsigned int Asura_FlowGraph_Node::GetNumOutputs() const
{
    return m_xOutputs.GetSize();
}
// match: 0x00C97720
// Asura_FlowGraph_Node::GetOutput
int Asura_FlowGraph_Node::GetOutput(unsigned int uOutputIndex) const
{
    if (uOutputIndex >= m_xOutputs.GetSize()) {
        return -1;
    }
    return m_xOutputs[uOutputIndex];
}
// pdbx: overlap: the first line entry of Asura_FlowGraph_Node::FindOutputIndex is line 1628, but line 1627 is the first free one
// match: 0x00C977A0
// Asura_FlowGraph_Node::FindOutputIndex
bool Asura_FlowGraph_Node::FindOutputIndex(const int iHandle, unsigned int &uOutputIndex) const
{
    return m_xOutputs.FindIndex(iHandle, uOutputIndex);
} // pdbx: the closing brace's line entry is line 1630
// pdbx: overlap: the first line entry of Asura_FlowGraph_Node::HasNestedGraph is line 1633, but line 1634 is the first free one
// match: 0x00C97800
// Asura_FlowGraph_Node::HasNestedGraph
bool Asura_FlowGraph_Node::HasNestedGraph() const
{
    return GetNestedGraph() != NULL;
} // pdbx: the closing brace's line entry is line 1635
// pdbx: overlap: the first line entry of Asura_FlowGraph_Node::GetNestedGraph is line 1638, but line 1641 is the first free one
// match: 0x00C97870
// Asura_FlowGraph_Node::GetNestedGraph
Asura_FlowGraph *Asura_FlowGraph_Node::GetNestedGraph() const
{
    return NULL;
} // pdbx: the closing brace's line entry is line 1640
































































































































































































































































































































// match: 0x00C978B0
// Asura_FlowGraph_Comment::Asura_FlowGraph_Comment
Asura_FlowGraph_Comment::Asura_FlowGraph_Comment()
    : m_iHandle(-1), m_pxParentFlowGraph(NULL)
{
}
// pdbx: overlap: the first line entry of Asura_FlowGraph_Comment::ReadFromChunkStream is line 1977, but line 1974 is the first free one
// match: 0x00C97900
// Asura_FlowGraph_Comment::ReadFromChunkStream
bool Asura_FlowGraph_Comment::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    int iVersion;
    xStream >> iVersion;
    if (iVersion > 0) {
        return false;
    }

    xStream >> m_iHandle;








    xStream.SkipString();
    xStream.Skip(8u);
    xStream.Skip(1u);


    return true;
}
// pdbx: overlap: the first line entry of Asura_FlowGraph_Comment::WriteToChunkStream is line 2004, but line 2001 is the first free one
// match: 0x00C97A00
// Asura_FlowGraph_Comment::WriteToChunkStream
void Asura_FlowGraph_Comment::WriteToChunkStream(Asura_Chunk_Stream &xStream)
{
    xStream << 0;
    xStream << m_iHandle;





    xStream << Asura_String();
    xStream << Asura_Maths::ZeroVector2;
    xStream << false;

}

// pdbx: globals the PDB places in Asura_FlowGraph.obj (their lines are not recorded):
//   0x01A2CAB8  int Asura_FlowGraph::s_iNextHandle;

// pdbx: functions the PDB places in Asura_FlowGraph.obj whose lines are in other files (or that have none):
//   0x00C964A0  Asura_Blackboard::GetTemplateHashID  c:\sourcecode\asura_root\asura\independent\blackboard\asura_blackboard.h:81
//   0x00C97B00  Asura_Collection_LinkedList<Asura_FlowGraph_Node *>::GetBack  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_linkedlist.h:130
//   0x00C97D10  Asura_Collection_LinkedList<Asura_FlowGraph_Comment *>::GetBack  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_linkedlist.h:130
//   0x00C97B60  Asura_Collection_LinkedList<Asura_FlowGraph_Node *>::GetFront  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_linkedlist.h:134
//   0x00C97D70  Asura_Collection_LinkedList<Asura_FlowGraph_Comment *>::GetFront  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_linkedlist.h:134
//   0x00C97BC0  Asura_Collection_LinkedList<Asura_FlowGraph_Node *>::GetSize  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_linkedlist.h:149
//   0x00C97DD0  Asura_Collection_LinkedList<Asura_FlowGraph_Comment *>::GetSize  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_linkedlist.h:149
//   0x00C97C00  Asura_Collection_LinkedList<Asura_FlowGraph_Node *>::IsEmpty  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_linkedlist.h:150
//   0x00C97E10  Asura_Collection_LinkedList<Asura_FlowGraph_Comment *>::IsEmpty  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_linkedlist.h:150
//   0x00C97C50  Asura_Collection_LinkedList<Asura_FlowGraph_Node *>::BeginIteration  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_linkedlist.h:163
//   0x00C97E60  Asura_Collection_LinkedList<Asura_FlowGraph_Comment *>::BeginIteration  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_linkedlist.h:163
//   0x00C97CB0  Asura_Collection_LinkedList<Asura_FlowGraph_Node *>::BeginIteration  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_linkedlist.h:164
//   0x00C9A420  Asura_Collection_LinkedList<Asura_FlowGraph_Node *>::GetBackSentinel  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_linkedlist.h:194
//   0x00C9A590  Asura_Collection_LinkedList<Asura_FlowGraph_Comment *>::GetBackSentinel  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_linkedlist.h:194
//   0x00C9A460  Asura_Collection_LinkedList<Asura_FlowGraph_Node *>::GetFrontSentinel  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_linkedlist.h:195
//   0x00C9A5D0  Asura_Collection_LinkedList<Asura_FlowGraph_Comment *>::GetFrontSentinel  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_linkedlist.h:195
//   0x00C9A4A0  Asura_CollectionNode_DoublyLinkedList_Base<Asura_FlowGraph_Node *>::SetPrevious  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_linkedlist.h:234
//   0x00C9A610  Asura_CollectionNode_DoublyLinkedList_Base<Asura_FlowGraph_Comment *>::SetPrevious  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_linkedlist.h:234
//   0x00C9A4F0  Asura_CollectionNode_DoublyLinkedList_Base<Asura_FlowGraph_Node *>::SetNext  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_linkedlist.h:235
//   0x00C9A660  Asura_CollectionNode_DoublyLinkedList_Base<Asura_FlowGraph_Comment *>::SetNext  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_linkedlist.h:235
//   0x00C98670  Asura_CollectionNode_DoublyLinkedList_Base<Asura_FlowGraph_Node *>::GetData  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_linkedlist.h:237
//   0x00C98770  Asura_CollectionNode_DoublyLinkedList_Base<Asura_FlowGraph_Comment *>::GetData  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_linkedlist.h:237
//   0x00C986B0  Asura_CollectionNode_DoublyLinkedList_Base<Asura_FlowGraph_Node *>::GetDataPointer  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_linkedlist.h:240
//   0x00C987B0  Asura_CollectionNode_DoublyLinkedList_Base<Asura_FlowGraph_Comment *>::GetDataPointer  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_linkedlist.h:240
//   0x00C986F0  Asura_CollectionNode_DoublyLinkedList_Base<Asura_FlowGraph_Node *>::GetPrevious  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_linkedlist.h:243
//   0x00C987F0  Asura_CollectionNode_DoublyLinkedList_Base<Asura_FlowGraph_Comment *>::GetPrevious  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_linkedlist.h:243
//   0x00C98730  Asura_CollectionNode_DoublyLinkedList_Base<Asura_FlowGraph_Node *>::GetNext  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_linkedlist.h:246
//   0x00C98830  Asura_CollectionNode_DoublyLinkedList_Base<Asura_FlowGraph_Comment *>::GetNext  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_linkedlist.h:246
//   0x00C9A540  Asura_CollectionNode_DoublyLinkedList_Base<Asura_FlowGraph_Node *>::IsSentinel  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_linkedlist.h:249
//   0x00C9A6B0  Asura_CollectionNode_DoublyLinkedList_Base<Asura_FlowGraph_Comment *>::IsSentinel  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_linkedlist.h:249
//   0x00C99C00  Asura_CollectionNode_DoublyLinkedList_Base<Asura_FlowGraph_Node *>::Asura_CollectionNode_DoublyLinkedList_Base<Asura_FlowGraph_Node *>  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_linkedlist.h:301
//   0x00C9A1C0  Asura_CollectionNode_DoublyLinkedList_Base<Asura_FlowGraph_Comment *>::Asura_CollectionNode_DoublyLinkedList_Base<Asura_FlowGraph_Comment *>  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_linkedlist.h:301
//   0x00C9B180  Asura_CollectionNode_DoublyLinkedList<Asura_FlowGraph_Node *>::Asura_CollectionNode_DoublyLinkedList<Asura_FlowGraph_Node *>  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_linkedlist.h:307
//   0x00C9B2E0  Asura_CollectionNode_DoublyLinkedList<Asura_FlowGraph_Comment *>::Asura_CollectionNode_DoublyLinkedList<Asura_FlowGraph_Comment *>  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_linkedlist.h:307
//   0x00C98C30  Asura_Collection_LinkedList<Asura_FlowGraph_Node *>::Asura_Collection_LinkedList<Asura_FlowGraph_Node *>  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_linkedlist.h:320
//   0x00C98F90  Asura_Collection_LinkedList<Asura_FlowGraph_Comment *>::Asura_Collection_LinkedList<Asura_FlowGraph_Comment *>  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_linkedlist.h:320
//   0x00C98CC0  Asura_Collection_LinkedList<Asura_FlowGraph_Node *>::~Asura_Collection_LinkedList<Asura_FlowGraph_Node *>  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_linkedlist.h:345
//   0x00C99020  Asura_Collection_LinkedList<Asura_FlowGraph_Comment *>::~Asura_Collection_LinkedList<Asura_FlowGraph_Comment *>  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_linkedlist.h:345
//   0x00C99780  Asura_Collection_LinkedList<Asura_FlowGraph_Node *>::Clear  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_linkedlist.h:381
//   0x00C99D40  Asura_Collection_LinkedList<Asura_FlowGraph_Comment *>::Clear  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_linkedlist.h:381
//   0x00C98F30  Asura_Collection_LinkedList<Asura_FlowGraph_Node *>::GetBegin  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_linkedlist.h:403
//   0x00C991C0  Asura_Collection_LinkedList<Asura_FlowGraph_Comment *>::GetBegin  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_linkedlist.h:403
//   0x00C98ED0  Asura_Collection_LinkedList<Asura_FlowGraph_Node *>::GetBegin  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_linkedlist.h:409
//   0x00C99830  Asura_Collection_LinkedList<Asura_FlowGraph_Node *>::InsertBetweenNodes  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_linkedlist.h:503
//   0x00C99DF0  Asura_Collection_LinkedList<Asura_FlowGraph_Comment *>::InsertBetweenNodes  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_linkedlist.h:503
//   0x00C98D20  Asura_Collection_LinkedList<Asura_FlowGraph_Node *>::PushBack  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_linkedlist.h:562
//   0x00C99080  Asura_Collection_LinkedList<Asura_FlowGraph_Comment *>::PushBack  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_linkedlist.h:562
//   0x00C99940  Asura_Collection_LinkedList<Asura_FlowGraph_Node *>::EraseNode  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_linkedlist.h:581
//   0x00C99F00  Asura_Collection_LinkedList<Asura_FlowGraph_Comment *>::EraseNode  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_linkedlist.h:581
//   0x00C98E60  Asura_Collection_LinkedList<Asura_FlowGraph_Node *>::Erase  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_linkedlist.h:610
//   0x00C98DA0  Asura_Collection_LinkedList<Asura_FlowGraph_Node *>::PopBack  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_linkedlist.h:634
//   0x00C99100  Asura_Collection_LinkedList<Asura_FlowGraph_Comment *>::PopBack  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_linkedlist.h:634
//   0x00C98E00  Asura_Collection_LinkedList<Asura_FlowGraph_Node *>::PopFront  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_linkedlist.h:640
//   0x00C99160  Asura_Collection_LinkedList<Asura_FlowGraph_Comment *>::PopFront  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_linkedlist.h:640
//   0x00C9A880  Asura_Collection_LinkedList<Asura_FlowGraph_Node *>::AllocateNode  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_linkedlist.h:649
//   0x00C9AB90  Asura_Collection_LinkedList<Asura_FlowGraph_Comment *>::AllocateNode  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_linkedlist.h:649
//   0x00C9A9E0  Asura_Collection_LinkedList<Asura_FlowGraph_Node *>::DeallocateNode  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_linkedlist.h:676
//   0x00C9ACF0  Asura_Collection_LinkedList<Asura_FlowGraph_Comment *>::DeallocateNode  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_linkedlist.h:676
//   0x00C99A10  Asura_Collection_LinkedList<Asura_FlowGraph_Node *>::InitialiseSentinels  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_linkedlist.h:704
//   0x00C99FD0  Asura_Collection_LinkedList<Asura_FlowGraph_Comment *>::InitialiseSentinels  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_linkedlist.h:704
//   0x00C97EC0  Asura_Collection_Vector<int>::GetFront  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:162
//   0x00C97F30  Asura_Collection_Vector<int>::operator[]  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:166
//   0x00C97FF0  Asura_Collection_Vector<int>::GetSize  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:188
//   0x00C9B100  Asura_Collection_Vector<int>::GetCapacity  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:189
//   0x00C98030  Asura_Collection_Vector<int>::IsEmpty  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:190
//   0x00C996F0  Asura_Collection_Vector<int>::IsFull  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:191
//   0x00C98080  Asura_Collection_Vector<int>::BeginIteration  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:204
//   0x00C98BF0  Asura_Collection_Vector<int>::GetPointerToBegin  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:237
//   0x00C9B140  Asura_Collection_Vector<int>::GetPointerToBegin  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:240
//   0x00C99500  Asura_Collection_Vector<int>::GetBegin  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:423
//   0x00C99220  Asura_Collection_Vector<int>::PushBack  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:527
//   0x00C9A290  Asura_Collection_Vector<int>::EraseIndex  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:609
//   0x00C99390  Asura_Collection_Vector<int>::Erase  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:625
//   0x00C99330  Asura_Collection_Vector<int>::PopFront  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:668
//   0x00C99470  Asura_Collection_Vector<int>::FindIndex  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:704
//   0x00C9B1F0  Asura_CollectionHelper_Allocation::Allocate<Asura_CollectionNode_DoublyLinkedList<Asura_FlowGraph_Node *> >  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_allocation.h:48
//   0x00C9B350  Asura_CollectionHelper_Allocation::Allocate<Asura_CollectionNode_DoublyLinkedList<Asura_FlowGraph_Comment *> >  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_allocation.h:48
//   0x00C9B260  Asura_CollectionHelper_Allocation::Deallocate<Asura_CollectionNode_DoublyLinkedList<Asura_FlowGraph_Node *> >  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_allocation.h:49
//   0x00C9B3C0  Asura_CollectionHelper_Allocation::Deallocate<Asura_CollectionNode_DoublyLinkedList<Asura_FlowGraph_Comment *> >  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_allocation.h:49
//   0x00C99C60  Asura_CollectionIterator_Factory<Asura_ConstIterator_List<Asura_Collection_LinkedList<Asura_FlowGraph_Node *>,Asura_FlowGraph_Node *,Asura_CollectionNode_DoublyLinkedList_Base<Asura_FlowGraph_Node *> > >::Create<Asura_Collection_LinkedList<Asura_FlowGraph_Node *> const >  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_iteration.h:74
//   0x00C99CD0  Asura_CollectionIterator_Factory<Asura_Iterator_List<Asura_Collection_LinkedList<Asura_FlowGraph_Node *>,Asura_FlowGraph_Node *,Asura_CollectionNode_DoublyLinkedList_Base<Asura_FlowGraph_Node *> > >::Create<Asura_Collection_LinkedList<Asura_FlowGraph_Node *> >  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_iteration.h:74
//   0x00C9A220  Asura_CollectionIterator_Factory<Asura_Iterator_List<Asura_Collection_LinkedList<Asura_FlowGraph_Comment *>,Asura_FlowGraph_Comment *,Asura_CollectionNode_DoublyLinkedList_Base<Asura_FlowGraph_Comment *> > >::Create<Asura_Collection_LinkedList<Asura_FlowGraph_Comment *> >  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_iteration.h:74
//   0x00C9A3A0  Asura_CollectionIterator_Factory<Asura_Iterator_RandomAccess<Asura_Collection_Vector<int> > >::Create<Asura_Collection_Vector<int>,int>  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_iteration.h:83
//   0x00C98140  Asura_ConstIterator_List<Asura_Collection_LinkedList<Asura_FlowGraph_Node *>,Asura_FlowGraph_Node *,Asura_CollectionNode_DoublyLinkedList_Base<Asura_FlowGraph_Node *> >::GetData  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_listdata.h:64
//   0x00C98870  Asura_ConstIterator_List<Asura_Collection_LinkedList<Asura_FlowGraph_Node *>,Asura_FlowGraph_Node *,Asura_CollectionNode_DoublyLinkedList_Base<Asura_FlowGraph_Node *> >::GetDataPointer  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_listdata.h:65
//   0x00C988D0  Asura_ConstIterator_List<Asura_Collection_LinkedList<Asura_FlowGraph_Comment *>,Asura_FlowGraph_Comment *,Asura_CollectionNode_DoublyLinkedList_Base<Asura_FlowGraph_Comment *> >::GetDataPointer  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_listdata.h:65
//   0x00C981A0  Asura_ConstIterator_List<Asura_Collection_LinkedList<Asura_FlowGraph_Node *>,Asura_FlowGraph_Node *,Asura_CollectionNode_DoublyLinkedList_Base<Asura_FlowGraph_Node *> >::IsIterating  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_listdata.h:67
//   0x00C982C0  Asura_ConstIterator_List<Asura_Collection_LinkedList<Asura_FlowGraph_Comment *>,Asura_FlowGraph_Comment *,Asura_CollectionNode_DoublyLinkedList_Base<Asura_FlowGraph_Comment *> >::IsIterating  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_listdata.h:67
//   0x00C98200  Asura_ConstIterator_List<Asura_Collection_LinkedList<Asura_FlowGraph_Node *>,Asura_FlowGraph_Node *,Asura_CollectionNode_DoublyLinkedList_Base<Asura_FlowGraph_Node *> >::IsDone  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_listdata.h:68
//   0x00C99740  Asura_ConstIterator_List<Asura_Collection_LinkedList<Asura_FlowGraph_Node *>,Asura_FlowGraph_Node *,Asura_CollectionNode_DoublyLinkedList_Base<Asura_FlowGraph_Node *> >::GetCurrentNode  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_listdata.h:73
//   0x00C980E0  Asura_Iterator_List<Asura_Collection_LinkedList<Asura_FlowGraph_Node *>,Asura_FlowGraph_Node *,Asura_CollectionNode_DoublyLinkedList_Base<Asura_FlowGraph_Node *> >::GetData  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_listdata.h:140
//   0x00C98260  Asura_Iterator_List<Asura_Collection_LinkedList<Asura_FlowGraph_Comment *>,Asura_FlowGraph_Comment *,Asura_CollectionNode_DoublyLinkedList_Base<Asura_FlowGraph_Comment *> >::GetData  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_listdata.h:140
//   0x00C9A700  Asura_Iterator_List<Asura_Collection_LinkedList<Asura_FlowGraph_Node *>,Asura_FlowGraph_Node *,Asura_CollectionNode_DoublyLinkedList_Base<Asura_FlowGraph_Node *> >::Asura_Iterator_List<Asura_Collection_LinkedList<Asura_FlowGraph_Node *>,Asura_FlowGraph_Node *,Asura_CollectionNode_DoublyLinkedList_Base<Asura_FlowGraph_Node *> >  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_listdata.h:148
//   0x00C9A760  Asura_Iterator_List<Asura_Collection_LinkedList<Asura_FlowGraph_Comment *>,Asura_FlowGraph_Comment *,Asura_CollectionNode_DoublyLinkedList_Base<Asura_FlowGraph_Comment *> >::Asura_Iterator_List<Asura_Collection_LinkedList<Asura_FlowGraph_Comment *>,Asura_FlowGraph_Comment *,Asura_CollectionNode_DoublyLinkedList_Base<Asura_FlowGraph_Comment *> >  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_listdata.h:148
//   0x00C9AB20  Asura_ConstIterator_List<Asura_Collection_LinkedList<Asura_FlowGraph_Node *>,Asura_FlowGraph_Node *,Asura_CollectionNode_DoublyLinkedList_Base<Asura_FlowGraph_Node *> >::Asura_ConstIterator_List<Asura_Collection_LinkedList<Asura_FlowGraph_Node *>,Asura_FlowGraph_Node *,Asura_CollectionNode_DoublyLinkedList_Base<Asura_FlowGraph_Node *> >  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_listdata.h:175
//   0x00C9B090  Asura_ConstIterator_List<Asura_Collection_LinkedList<Asura_FlowGraph_Comment *>,Asura_FlowGraph_Comment *,Asura_CollectionNode_DoublyLinkedList_Base<Asura_FlowGraph_Comment *> >::Asura_ConstIterator_List<Asura_Collection_LinkedList<Asura_FlowGraph_Comment *>,Asura_FlowGraph_Comment *,Asura_CollectionNode_DoublyLinkedList_Base<Asura_FlowGraph_Comment *> >  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_listdata.h:175
//   0x00C99570  Asura_ConstIterator_List<Asura_Collection_LinkedList<Asura_FlowGraph_Node *>,Asura_FlowGraph_Node *,Asura_CollectionNode_DoublyLinkedList_Base<Asura_FlowGraph_Node *> >::Next  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_listdata.h:237
//   0x00C99640  Asura_ConstIterator_List<Asura_Collection_LinkedList<Asura_FlowGraph_Comment *>,Asura_FlowGraph_Comment *,Asura_CollectionNode_DoublyLinkedList_Base<Asura_FlowGraph_Comment *> >::Next  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_listdata.h:237
//   0x00C98370  Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<int> >::Next  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:87
//   0x00C98990  Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<int> >::IsIterating  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:96
//   0x00C983D0  Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<int> >::IsDone  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:97
//   0x00C98930  Asura_Iterator_RandomAccess<Asura_Collection_Vector<int> >::GetDataPointer  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:183
//   0x00C98320  Asura_Iterator_RandomAccess<Asura_Collection_Vector<int> >::GetData  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:184
//   0x00C9A7C0  Asura_Iterator_RandomAccess<Asura_Collection_Vector<int> >::Asura_Iterator_RandomAccess<Asura_Collection_Vector<int> >  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:191
//   0x00C9A820  Asura_Iterator_RandomAccess<Asura_Collection_Vector<int> >::Asura_Iterator_RandomAccess<Asura_Collection_Vector<int> >  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:192
//   0x00C9AFA0  Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<int> >::Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<int> >  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:216
//   0x00C9AE30  Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<int> >::Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<int> >  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:224
//   0x00C9B030  Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<int> >::operator=  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:249
//   0x00C996A0  Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<int> >::Increment  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:311
//   0x00C9A340  Asura_Iterator_RandomAccess<Asura_Collection_Vector<int> >::operator=  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:330
//   0x00C97AB0  Asura_TemplateTree<unsigned int,Asura_Blackboard::ValueAndName,Asura_TemplateTree_DefaultCompareFunction>::~Asura_TemplateTree<unsigned int,Asura_Blackboard::ValueAndName,Asura_TemplateTree_DefaultCompareFunction>  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_templatetree.h:262
//   0x00C98430  Asura_TemplateTree<unsigned int,Asura_Blackboard::ValueAndName,Asura_TemplateTree_DefaultCompareFunction>::FreeAll  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_templatetree.h:706
//   0x00C989F0  Asura_TemplateTree<unsigned int,Asura_Blackboard::ValueAndName,Asura_TemplateTree_DefaultCompareFunction>::FreeAllRecursive  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_templatetree.h:734
//   0x00C964E0  Asura_FlowGraph::GetParentFlowGraph  c:\sourcecode\asura_root\asura\independent\core\asura_flowgraph.h:85
//   0x00C965D0  Asura_FlowGraph_Node::OnEnterNode  c:\sourcecode\asura_root\asura\independent\core\asura_flowgraph.h:215
//   0x00C96610  Asura_FlowGraph_Node::OnUpdateNode  c:\sourcecode\asura_root\asura\independent\core\asura_flowgraph.h:216
//   0x00C96650  Asura_FlowGraph_Node::OnPauseNode  c:\sourcecode\asura_root\asura\independent\core\asura_flowgraph.h:217
//   0x00C96690  Asura_FlowGraph_Node::OnExitNode  c:\sourcecode\asura_root\asura\independent\core\asura_flowgraph.h:218
//   0x00C95B30  Asura_FlowGraph_Comment::GetHandle  c:\sourcecode\asura_root\asura\independent\core\asura_flowgraph.h:348
//   0x00C9B580  Asura_FlowGraph_NodeFactory::~Asura_FlowGraph_NodeFactory  c:\sourcecode\asura_root\asura\independent\core\asura_flowgraph_nodes.h:49
//   0x00C9B520  Asura_FlowGraph_DefaultNodeFactory::~Asura_FlowGraph_DefaultNodeFactory  c:\sourcecode\asura_root\asura\independent\core\asura_flowgraph_nodes.h:78
//   0x00C995D0  Asura_Maths::Max<int>  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:57
//   0x00C9B440  Asura_Maths::Max<unsigned int>  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:57
//   0x00C9B4B0  Asura_Maths::Min<unsigned int>  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:63
//   0x00C98600  Asura_Maths::GetCeilLog2  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:131
//   0x00C97080  Asura_Vector_2::Zero  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:583
//   0x00C944E0  Asura_FlowGraph::`scalar deleting destructor'  (no line entries)
//   0x00C94700  Asura_Blackboard::`scalar deleting destructor'  (no line entries)
//   0x00C94770  Asura_Blackboard::~Asura_Blackboard  (no line entries)
//   0x00C947E0  Asura_TemplateHashTree<Asura_Blackboard::ValueAndName>::~Asura_TemplateHashTree<Asura_Blackboard::ValueAndName>  (no line entries)
//   0x00C966D0  Asura_FlowGraph_Node::`scalar deleting destructor'  (no line entries)
//   0x00C98AC0  Asura_TemplateTree_Node<unsigned int,Asura_Blackboard::ValueAndName,Asura_TemplateTree_DefaultCompareFunction>::`scalar deleting destructor'  (no line entries)
//   0x00C98B30  Asura_TemplateTree_Node<unsigned int,Asura_Blackboard::ValueAndName,Asura_TemplateTree_DefaultCompareFunction>::~Asura_TemplateTree_Node<unsigned int,Asura_Blackboard::ValueAndName,Asura_TemplateTree_DefaultCompareFunction>  (no line entries)
//   0x00C98B90  Asura_Blackboard::ValueAndName::~ValueAndName  (no line entries)
//   0x00C9B5E0  Asura_FlowGraph_NodeFactory::`scalar deleting destructor'  (no line entries)
//   0x00C9B650  Asura_FlowGraph_DefaultNodeFactory::`scalar deleting destructor'  (no line entries)
//   0x018FB6A0  `dynamic atexit destructor for 'Asura_FlowGraph::s_xDefaultNodeFactory''  (no line entries)
