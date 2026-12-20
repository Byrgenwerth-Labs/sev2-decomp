



















#include "Core/NodeGraph/Asura_FG_Nodes.h"
#include "Core/NodeGraph/Asura_FlowGraph_WIP.h"
#include "Core/NodeGraph/Asura_NodeGraph.h"
#include "Core/Asura_Any_Expression.h"
#include "Core/Asura_Any_Type.h"
#include "Core/Asura_Timers.h"
#include "Blackboard/Asura_Blackboard.h"
#include "Blackboard/Asura_Blackboard_System.h"
#include "Entity/Asura_StaticMessage_System.h"
#include "Entity/Asura_StaticMessageBlock.h"
#include "Entity/Asura_Entity_StaticMessageBlock.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Debugging/Asura_LogFile.h"



// match: 0x00D166A0
Asura_FG_StartNode::Asura_FG_StartNode()
{
}
// match: 0x00D168F0
Asura_FG_StartNode::~Asura_FG_StartNode()
{
}
// match: 0x00D169A0
void Asura_FG_StartNode::OnEnterNode()
{
    Finish(-1);
}


// match: 0x00D16A00
bool Asura_FG_StartNode::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    int iVersion;
    xStream >> iVersion;

    if (iVersion > 0)
    {
        ASURA_ASSERT(false, "Wrong chunk version in flow graph node");
        return false;
    }

    const bool bOk = Asura_FG_Node::ReadFromChunkStream(xStream);

    return bOk;
}


// match: 0x00D16B20
// Asura_FG_StartNode::WriteToChunkStream
void Asura_FG_StartNode::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << 0;

    Asura_FG_Node::WriteToChunkStream(xStream);
}





































// match: 0x00D16B90
Asura_FG_EndNode::Asura_FG_EndNode()
{
}
// match: 0x00D16D20
Asura_FG_EndNode::~Asura_FG_EndNode()
{
}
// match: 0x00D16D80
bool Asura_FG_EndNode::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    int iVersion;
    xStream >> iVersion;

    if (iVersion > 0)
    {
        ASURA_ASSERT(false, "Wrong chunk version in flow graph node");
        return false;
    }

    const bool bOk = Asura_FG_Node::ReadFromChunkStream(xStream);

    return bOk;
}



// match: 0x00D16EA0
// Asura_FG_EndNode::WriteToChunkStream
void Asura_FG_EndNode::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << 0;

    Asura_FG_Node::WriteToChunkStream(xStream);
}




































// match: 0x00D16F10
Asura_FG_FlowGraphNode::Asura_FG_FlowGraphNode()
    : m_pxChildFlowGraph(NULL)
{
}
// match: 0x00D17030
Asura_FG_FlowGraphNode::~Asura_FG_FlowGraphNode()
{
    delete m_pxChildFlowGraph;
    m_pxChildFlowGraph = NULL;
}
// match: 0x00D17100
void Asura_FG_FlowGraphNode::OnEnterNode()
{
    if (m_pxChildFlowGraph != NULL) {
        m_pxChildFlowGraph->Execute();
    }
}


// match: 0x00D17160
void Asura_FG_FlowGraphNode::OnUpdateNode()
{
    if (m_pxChildFlowGraph != NULL) {
        m_pxChildFlowGraph->Update();
        if (m_pxChildFlowGraph->IsFinished()) {
            Finish(-1);
        }
    }
}


// match: 0x00D171E0
void Asura_FG_FlowGraphNode::OnExitNode()
{
    if (m_pxChildFlowGraph != NULL) {
        m_pxChildFlowGraph->Stop();
    }
}

// match: 0x00D17240
bool Asura_FG_FlowGraphNode::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    int iVersion;
    xStream >> iVersion;

    if (iVersion > 0)
    {
        ASURA_ASSERT(false, "Wrong chunk version in flow graph node");
        return false;
    }
    if (!Asura_FG_Node::ReadFromChunkStream(xStream))
    {
        return false;
    }

    m_pxChildFlowGraph = CreateFlowGraph();

    ASURA_ASSERT(m_pxChildFlowGraph, "Expected flow graph");
    if (m_pxChildFlowGraph == NULL) {
        return false;
    }
    m_pxChildFlowGraph->SetParentFlowGraph(GetParentFlowGraph());
    m_pxChildFlowGraph->SetOwnerGuid(GetOwnerGuid());

    return m_pxChildFlowGraph->ReadFromChunkStream(xStream);
}



// match: 0x00D174A0
void Asura_FG_FlowGraphNode::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << 0;

    Asura_FG_Node::WriteToChunkStream(xStream);

    m_pxChildFlowGraph->WriteToChunkStream(xStream);
}
// match: 0x00D17530
Asura_FlowGraph_WIP *Asura_FG_FlowGraphNode::GetNestedGraph() const
{
    return m_pxChildFlowGraph;
}
// match: 0x00D17570
bool Asura_FG_FlowGraphNode::HandleMessage(const Asura_Message *pxMessage)
{
    return m_pxChildFlowGraph != NULL && m_pxChildFlowGraph->HandleMessage(pxMessage);
}
// match: 0x00D17620
Asura_FlowGraph_WIP *Asura_FG_FlowGraphNode::CreateFlowGraph()
{
    return new Asura_FlowGraph_WIP;
}































































































// match: 0x00D176D0
Asura_FG_GuideNode::Asura_FG_GuideNode()
{
}

// match: 0x00D177E0
Asura_FG_GuideNode::~Asura_FG_GuideNode()
{
}

// match: 0x00D17840
void Asura_FG_GuideNode::OnEnterNode()
{
    Finish(-1);
}
// match: 0x00D178A0
bool Asura_FG_GuideNode::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    int iVersion;
    xStream >> iVersion;

    ASURA_ASSERT(iVersion <= iCHUNK_VERSION, "Unexpected chunk version in guide node");
    if (iVersion <= 0) {
        return Asura_FG_Node::ReadFromChunkStream(xStream);
    }
    return false;
}


// match: 0x00D179B0
void Asura_FG_GuideNode::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << 0;
    Asura_FG_Node::WriteToChunkStream(xStream);
}




























// match: 0x00D17A20
// Asura_FG_PauseNode::Asura_FG_PauseNode
Asura_FG_PauseNode::Asura_FG_PauseNode()
{
    m_fStartTime = 0.0f;
    m_fPauseDuration = 1.0f;
    m_bUseGameTimescale = true;
    m_bPauseIndefinite = false;
} // pdbx: the closing brace's line entry is line 442
// pdbx: overlap: the first line entry of Asura_FG_PauseNode::~Asura_FG_PauseNode is line 445, but line 446 is the first free one
// match: 0x00D17B70
// Asura_FG_PauseNode::~Asura_FG_PauseNode
Asura_FG_PauseNode::~Asura_FG_PauseNode()
{
} // pdbx: the closing brace's line entry is line 446
// pdbx: overlap: the first line entry of Asura_FG_PauseNode::OnEnterNode is line 449, but line 452 is the first free one
// match: 0x00D17BD0
// Asura_FG_PauseNode::OnEnterNode
void Asura_FG_PauseNode::OnEnterNode()
{
    if (m_bPauseIndefinite) {
        GetParentFlowGraph()->Pause();
        return;
    }
    if (m_bUseGameTimescale) {
        m_fStartTime = Asura_Timers::GetLocalScaledTime();
        return;
    }
    m_fStartTime = Asura_Timers::GetLocalUnscaledTime();
} // pdbx: the closing brace's line entry is line 466
// pdbx: overlap: the first line entry of Asura_FG_PauseNode::OnUpdateNode is line 469, but line 467 is the first free one
// match: 0x00D17C70
// Asura_FG_PauseNode::OnUpdateNode
void Asura_FG_PauseNode::OnUpdateNode()
{
    float fCurrentTime;
    if (m_bPauseIndefinite) {
        Finish(-1);
        return;
    }
    fCurrentTime = 0.0f;
    if (m_bUseGameTimescale) {
        fCurrentTime = Asura_Timers::GetLocalScaledTime();

    } else {

        fCurrentTime = Asura_Timers::GetLocalUnscaledTime();
    }

    if (fCurrentTime - m_fStartTime >= m_fPauseDuration) {

        Finish(-1);

    }
}
// match: 0x00D17D30
bool Asura_FG_PauseNode::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    int iVersion;
    xStream >> iVersion;

    if (iVersion > 0)
    {
        ASURA_ASSERT(false, "Wrong chunk version in flow graph node");
        return false;
    }

    if (!Asura_FG_Node::ReadFromChunkStream(xStream)) {

        return false;
    }

    xStream >> m_fStartTime;
    xStream >> m_fPauseDuration;
    xStream >> m_bUseGameTimescale;
    xStream >> m_bPauseIndefinite;

    return true;
}
// pdbx: overlap: the first line entry of Asura_FG_PauseNode::WriteToChunkStream is line 519, but line 516 is the first free one
// match: 0x00D17EA0
// Asura_FG_PauseNode::WriteToChunkStream
void Asura_FG_PauseNode::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << 0;
    Asura_FG_Node::WriteToChunkStream(xStream);
    xStream << m_fStartTime;
    xStream << m_fPauseDuration;
    xStream << m_bUseGameTimescale;
    xStream << m_bPauseIndefinite;
}






































































































// match: 0x00D17F60
// Asura_FG_RandomNode::Asura_FG_RandomNode
Asura_FG_RandomNode::Asura_FG_RandomNode()
    : m_xOutputWeights(0u, NULL)
{
}



// match: 0x00D180C0
Asura_FG_RandomNode::~Asura_FG_RandomNode()
{
}
// match: 0x00D18130
void Asura_FG_RandomNode::OnEnterNode()
{
    Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<int,float> > > xIter(m_xOutputWeights.BeginIteration());
    if (xIter.IsInvalid())
    {
        return;
    }

    const float fRandomWeight = Asura_Random::GetFloat(0.0f, CalcTotalWeight());
    float fCumulativeWeight = 0.0f;

    for (; xIter.IsIterating(); xIter.Next())
    {
        fCumulativeWeight = fCumulativeWeight + xIter.GetData().GetValue2();
        if (fCumulativeWeight >= fRandomWeight)
        {
            break;
        }
    }

    ASURA_ASSERT(xIter.IsValid(), "Asura_FG_RandomNode::OnEnterNode - bad algorithm or data");
    Finish(xIter.GetData().GetValue1());
}
// match: 0x00D18300
bool Asura_FG_RandomNode::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    int iVersion;
    xStream >> iVersion;

    if (iVersion > 0)
    {
        ASURA_ASSERT(false, "Wrong chunk version in flow graph node");
        return false;
    }
    if (!Asura_FG_Node::ReadFromChunkStream(xStream)) {
        return false;
    }
    unsigned int uNumWeights;
    xStream >> uNumWeights;
    m_xOutputWeights.Reserve(uNumWeights);
    while (uNumWeights--) {
        int iHandle;
        xStream >> iHandle;
        float fWeight;
        xStream >> fWeight;
        m_xOutputWeights.PushBack(Asura_Pair<int,float>(iHandle, fWeight));
    }
    return true;
}





// match: 0x00D18500
void Asura_FG_RandomNode::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << 0;
    Asura_FG_Node::WriteToChunkStream(xStream);
    xStream << m_xOutputWeights.GetSize();
    Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<int,float> > > xIter = m_xOutputWeights.BeginIteration();
    for (; xIter.IsIterating(); xIter.Next()) {
        xStream << xIter.GetData().GetValue1();
        xStream << xIter.GetData().GetValue2();
    }
}


// match: 0x00D18630
float Asura_FG_RandomNode::CalcTotalWeight() const
{
    float fSum;
    fSum = 0.0f;
    Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<int,float> > > xIter = m_xOutputWeights.BeginIteration();
    for (; xIter.IsIterating(); xIter.Next()) {
        fSum = fSum + xIter.GetData().GetValue2();
    }
    return fSum;
}



































































































































// match: 0x00D18720
// Asura_FG_SendMsgNode::Asura_FG_SendMsgNode
Asura_FG_SendMsgNode::Asura_FG_SendMsgNode()
{



}
// pdbx: overlap: the first line entry of Asura_FG_SendMsgNode::~Asura_FG_SendMsgNode is line 865, but line 862 is the first free one
// match: 0x00D18840
// Asura_FG_SendMsgNode::~Asura_FG_SendMsgNode
Asura_FG_SendMsgNode::~Asura_FG_SendMsgNode()
{

}
// pdbx: overlap: the first line entry of Asura_FG_SendMsgNode::OnEnterNode is line 872, but line 869 is the first free one
// match: 0x00D188A0
// Asura_FG_SendMsgNode::OnEnterNode
void Asura_FG_SendMsgNode::OnEnterNode()
{
    m_xMessageBlock.SendMessages(GetOwnerGuid(), 0.0f);

    Finish(-1);
}
// match: 0x00D18920
bool Asura_FG_SendMsgNode::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    int iVersion;
    xStream >> iVersion;

    if (iVersion > 0)
    {
        ASURA_ASSERT(false, "Wrong chunk version in send message node");
        return false;
    }

    if (!Asura_FG_Node::ReadFromChunkStream(xStream)) {

        return false;
    }

    m_xMessageBlock.ReadFromChunkStream(xStream, false);

    return true;
}


// pdbx: overlap: the first line entry of Asura_FG_SendMsgNode::WriteToChunkStream is line 906, but line 903 is the first free one
// match: 0x00D18A60
// Asura_FG_SendMsgNode::WriteToChunkStream
void Asura_FG_SendMsgNode::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << 0;
    Asura_FG_Node::WriteToChunkStream(xStream);
    m_xMessageBlock.WriteToChunkStream(xStream);
}






















































































// match: 0x00D18AE0
// Asura_FG_BranchNode::Asura_FG_BranchNode
Asura_FG_BranchNode::Asura_FG_BranchNode()
    : m_iTrueOutputHandle(-1), m_iFalseOutputHandle(-1)
{



}
// pdbx: overlap: the first line entry of Asura_FG_BranchNode::~Asura_FG_BranchNode is line 1008, but line 1005 is the first free one
// match: 0x00D18C60
// Asura_FG_BranchNode::~Asura_FG_BranchNode
Asura_FG_BranchNode::~Asura_FG_BranchNode()
{
} // pdbx: the closing brace's line entry is line 1010
// match: 0x00D18CD0
void Asura_FG_BranchNode::OnEnterNode()
{
    Asura_Any_Type xResult;
    Asura_Any_Expression::Context xContext(GetParentFlowGraph()->GetOwnerGuid(), *GetParentFlowGraph());
    m_xCondition.Evaluate(xResult, xContext);
    bool *pbResult = xResult.ToPtr<bool>();
    if (pbResult != NULL && *pbResult) {
        Finish(m_iTrueOutputHandle);
    } else {
        Finish(m_iFalseOutputHandle);
    }
}




// match: 0x00D18EE0
bool Asura_FG_BranchNode::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    int iVersion;
    xStream >> iVersion;

    if (iVersion > 0)
    {
        ASURA_ASSERT(false, "Wrong chunk version in send message node");
        return false;
    }

    if (!Asura_FG_Node::ReadFromChunkStream(xStream)) {

        return false;
    }

    xStream >> m_iTrueOutputHandle;
    xStream >> m_iFalseOutputHandle;

    return m_xCondition.ReadFromChunkStream(xStream);
}
// pdbx: overlap: the first line entry of Asura_FG_BranchNode::WriteToChunkStream is line 1053, but line 1050 is the first free one
// match: 0x00D19040
// Asura_FG_BranchNode::WriteToChunkStream
void Asura_FG_BranchNode::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << 0;
    Asura_FG_Node::WriteToChunkStream(xStream);
    xStream << m_iTrueOutputHandle;
    xStream << m_iFalseOutputHandle;

    m_xCondition.WriteToChunkStream(xStream);
}

















































































































































































































// match: 0x00D190E0
Asura_FG_AssignNode::Asura_FG_AssignNode()
{
}



// match: 0x00D19200
Asura_FG_AssignNode::~Asura_FG_AssignNode()
{
}
// match: 0x00D19270
void Asura_FG_AssignNode::OnEnterNode()
{
    Asura_Any_Type xResult;
    Asura_Any_Expression::Context xContext(GetParentFlowGraph()->GetOwnerGuid(), *GetParentFlowGraph());
    m_xExpression.Evaluate(xResult, xContext);
    Finish(-1);
}
// match: 0x00D19380
bool Asura_FG_AssignNode::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    int iVersion;
    xStream >> iVersion;

    if (iVersion > 0)
    {
        ASURA_ASSERT(false, "Wrong chunk version in send message node");
        return false;
    }
    if (!Asura_FG_Node::ReadFromChunkStream(xStream)) {
        return false;
    }
    return m_xExpression.ReadFromChunkStream(xStream);
}

// pdbx: overlap: the first line entry of Asura_FG_AssignNode::WriteToChunkStream is line 1312, but line 1310 is the first free one
// match: 0x00D194B0
// Asura_FG_AssignNode::WriteToChunkStream
void Asura_FG_AssignNode::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << 0;
    Asura_FG_Node::WriteToChunkStream(xStream);
    m_xExpression.WriteToChunkStream(xStream);
} // pdbx: the closing brace's line entry is line 1318



































































































// match: 0x00D19530
// stop: byte-exact; relocation CRC differs on internal $LN labels in _RTC_CheckStackVars
void Asura_FG_SwitchNode::OnEnterNode()
{
    Asura_Any_Expression::Context xContext(GetParentFlowGraph()->GetOwnerGuid(), *GetParentFlowGraph());
    const unsigned int uNumConditions = m_xConditionOutputs.GetSize();
    const unsigned int uNumToEvaluate = m_bUseDefault ? (uNumConditions - 1) : uNumConditions;
    for (unsigned int u = 0u; u < uNumToEvaluate; ++u) {
        Asura_Any_Type xResult;
        if (m_xConditionOutputs[u].m_xCondition.Evaluate(xResult, xContext)) {
            bool bResult;
            if (xResult.CopyTo<bool>(bResult) && bResult) {
                Finish(m_xConditionOutputs[u].m_iOutputHandle);
                return;
            }
        }
    }
    if (m_bUseDefault) {
        Finish(m_xConditionOutputs[uNumConditions - 1].m_iOutputHandle);
    }
} // pdbx: the closing brace's line entry is line 1442




// pdbx: overlap: the first line entry of Asura_FG_SwitchNode::OnUpdateNode is line 1445, but line 1445 is the first free one
// match: 0x00D19760
// stop: byte-exact; relocation CRC differs on internal $LN labels in _RTC_CheckStackVars
void Asura_FG_SwitchNode::OnUpdateNode()
{
    Asura_Any_Expression::Context xContext(GetParentFlowGraph()->GetOwnerGuid(), *GetParentFlowGraph());
    const unsigned int uNumConditions = m_xConditionOutputs.GetSize();
    for (unsigned int u = 0u; u < uNumConditions; ++u) {
        Asura_Any_Type xResult;
        if (m_xConditionOutputs[u].m_xCondition.Evaluate(xResult, xContext)) {
            bool bResult;
            if (xResult.CopyTo<bool>(bResult) && bResult) {
                Finish(m_xConditionOutputs[u].m_iOutputHandle);
                return;
            }
        }
    }
} // pdbx: the closing brace's line entry is line 1461

// pdbx: overlap: the first line entry of Asura_FG_SwitchNode::ReadFromChunkStream is line 1464, but line 1467 is the first free one
// match: 0x00D19930
// Asura_FG_SwitchNode::ReadFromChunkStream
bool Asura_FG_SwitchNode::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    int iVersion;
    unsigned int uNumConditions;
    unsigned int u;
    xStream >> iVersion;
    if (iVersion > 0) {
        ASURA_ASSERT(false, "Wrong chunk version in switch node");
        return false;
    }
    if (!Asura_FG_Node::ReadFromChunkStream(xStream)) {
        return false;
    }
    xStream >> uNumConditions;
    if (uNumConditions != 0u) {
        m_xConditionOutputs.Reserve(uNumConditions);
        u = 0u;
        for (; u < uNumConditions; u = u + 1) {
            m_xConditionOutputs.PushBack(Asura_FG_SwitchNode::ConditionOutput());
            xStream >> m_xConditionOutputs[u].m_iOutputHandle;
            if (!m_xConditionOutputs[u].m_xCondition.ReadFromChunkStream(xStream)) {
                return false;
            }
        }
    }
    xStream >> m_bUseDefault;
    return true;
}








// match: 0x00D19C20
void Asura_FG_SwitchNode::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << 0;
    Asura_FG_Node::WriteToChunkStream(xStream);
    xStream << m_xConditionOutputs.GetSize();
    Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_FG_SwitchNode::ConditionOutput> > xIter = m_xConditionOutputs.BeginIteration();

    for (; xIter.IsIterating(); xIter.Next()) {
        xStream << xIter.GetData().m_iOutputHandle;
        xIter.GetData().m_xCondition.WriteToChunkStream(xStream);
    }
    xStream << m_bUseDefault;
}




// match: 0x00D19D50
// Asura_FG_SwitchNode::Asura_FG_SwitchNode
Asura_FG_SwitchNode::Asura_FG_SwitchNode()
    : m_bUseDefault(false)
{



}
// pdbx: overlap: the first line entry of Asura_FG_SwitchNode::~Asura_FG_SwitchNode is line 1528, but line 1525 is the first free one
// match: 0x00D19EC0
// Asura_FG_SwitchNode::~Asura_FG_SwitchNode
Asura_FG_SwitchNode::~Asura_FG_SwitchNode()
{
} // pdbx: the closing brace's line entry is line 1530

// pdbx: functions the PDB places in Asura_FG_Nodes.obj whose lines are in other files (or that have none):
//   0x00D1A030  Asura_Collection_Vector<Asura_FG_SwitchNode::ConditionOutput>::operator[]  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:166
//   0x00D1A560  Asura_Collection_Vector<Asura_Pair<int,float> >::operator[]  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:167
//   0x00D1A620  Asura_Collection_Vector<Asura_FG_SwitchNode::ConditionOutput>::operator[]  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:167
//   0x00D1A6E0  Asura_Collection_Vector<Asura_FG_SwitchNode::ConditionOutput>::IsIndexValid  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:182
//   0x00D1A730  Asura_Collection_Vector<Asura_Pair<int,float> >::IsIndexValid  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:182
//   0x00D19F30  Asura_Collection_Vector<Asura_Pair<int,float> >::GetSize  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:188
//   0x00D1A0F0  Asura_Collection_Vector<Asura_FG_SwitchNode::ConditionOutput>::GetSize  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:188
//   0x00D1C1D0  Asura_Collection_Vector<Asura_Pair<int,float> >::GetCapacity  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:189
//   0x00D1C210  Asura_Collection_Vector<Asura_FG_SwitchNode::ConditionOutput>::GetCapacity  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:189
//   0x00D1B000  Asura_Collection_Vector<Asura_Pair<int,float> >::IsFull  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:191
//   0x00D1B0D0  Asura_Collection_Vector<Asura_FG_SwitchNode::ConditionOutput>::IsFull  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:191
//   0x00D19F70  Asura_Collection_Vector<Asura_Pair<int,float> >::BeginIteration  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:204
//   0x00D19FD0  Asura_Collection_Vector<Asura_Pair<int,float> >::BeginIteration  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:205
//   0x00D1A130  Asura_Collection_Vector<Asura_FG_SwitchNode::ConditionOutput>::BeginIteration  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:205
//   0x00D1B050  Asura_Collection_Vector<Asura_Pair<int,float> >::GetPointerToBegin  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:237
//   0x00D1B090  Asura_Collection_Vector<Asura_Pair<int,float> >::GetPointerToBegin  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:240
//   0x00D1B120  Asura_Collection_Vector<Asura_FG_SwitchNode::ConditionOutput>::GetPointerToBegin  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:240
//   0x00D1AB80  Asura_Collection_Vector<Asura_FG_SwitchNode::ConditionOutput>::Asura_Collection_Vector<Asura_FG_SwitchNode::ConditionOutput>  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:262
//   0x00D1A780  Asura_Collection_Vector<Asura_Pair<int,float> >::Asura_Collection_Vector<Asura_Pair<int,float> >  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:278
//   0x00D1A810  Asura_Collection_Vector<Asura_Pair<int,float> >::~Asura_Collection_Vector<Asura_Pair<int,float> >  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:310
//   0x00D1AC00  Asura_Collection_Vector<Asura_FG_SwitchNode::ConditionOutput>::~Asura_Collection_Vector<Asura_FG_SwitchNode::ConditionOutput>  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:310
//   0x00D1A870  Asura_Collection_Vector<Asura_Pair<int,float> >::Reserve  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:368
//   0x00D1AC60  Asura_Collection_Vector<Asura_FG_SwitchNode::ConditionOutput>::Reserve  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:368
//   0x00D1B160  Asura_Collection_Vector<Asura_Pair<int,float> >::Release  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:409
//   0x00D1B550  Asura_Collection_Vector<Asura_FG_SwitchNode::ConditionOutput>::Release  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:409
//   0x00D1AB10  Asura_Collection_Vector<Asura_Pair<int,float> >::GetBegin  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:423
//   0x00D1AAA0  Asura_Collection_Vector<Asura_Pair<int,float> >::GetBegin  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:435
//   0x00D1AE90  Asura_Collection_Vector<Asura_FG_SwitchNode::ConditionOutput>::GetBegin  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:435
//   0x00D1A990  Asura_Collection_Vector<Asura_Pair<int,float> >::PushBack  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:527
//   0x00D1AD80  Asura_Collection_Vector<Asura_FG_SwitchNode::ConditionOutput>::PushBack  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:527
//   0x00D1BAD0  Asura_Collection_Vector<Asura_Pair<int,float> >::Clear  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:689
//   0x00D1BE50  Asura_Collection_Vector<Asura_FG_SwitchNode::ConditionOutput>::Clear  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:689
//   0x00D1B1D0  Asura_Collection_Vector<Asura_Pair<int,float> >::Allocate  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:748
//   0x00D1B5C0  Asura_Collection_Vector<Asura_FG_SwitchNode::ConditionOutput>::Allocate  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:748
//   0x00D1B2C0  Asura_Collection_Vector<Asura_Pair<int,float> >::Deallocate  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:771
//   0x00D1B6B0  Asura_Collection_Vector<Asura_FG_SwitchNode::ConditionOutput>::Deallocate  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:771
//   0x00D1B360  Asura_Collection_Vector<Asura_Pair<int,float> >::ElementConstructor  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:793
//   0x00D1B750  Asura_Collection_Vector<Asura_FG_SwitchNode::ConditionOutput>::ElementConstructor  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:793
//   0x00D1B400  Asura_Collection_Vector<Asura_Pair<int,float> >::ElementDestructor  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:811
//   0x00D1B7F0  Asura_Collection_Vector<Asura_FG_SwitchNode::ConditionOutput>::ElementDestructor  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:811
//   0x00D1BB60  Asura_CollectionHelper_Allocation::AllocateArray<Asura_Pair<int,float> >  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_allocation.h:51
//   0x00D1BEE0  Asura_CollectionHelper_Allocation::AllocateArray<Asura_FG_SwitchNode::ConditionOutput>  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_allocation.h:51
//   0x00D1BBD0  Asura_CollectionHelper_Allocation::DeallocateArray<Asura_Pair<int,float> >  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_allocation.h:52
//   0x00D1BF50  Asura_CollectionHelper_Allocation::DeallocateArray<Asura_FG_SwitchNode::ConditionOutput>  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_allocation.h:52
//   0x00D1B450  Asura_CollectionIterator_Factory<Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<int,float> > > >::Create<Asura_Collection_Vector<Asura_Pair<int,float> > const ,Asura_Pair<int,float> const >  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_iteration.h:83
//   0x00D1B4D0  Asura_CollectionIterator_Factory<Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<int,float> > > >::Create<Asura_Collection_Vector<Asura_Pair<int,float> >,Asura_Pair<int,float> >  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_iteration.h:83
//   0x00D1B850  Asura_CollectionIterator_Factory<Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_FG_SwitchNode::ConditionOutput> > >::Create<Asura_Collection_Vector<Asura_FG_SwitchNode::ConditionOutput> const ,Asura_FG_SwitchNode::ConditionOutput const >  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_iteration.h:83
//   0x00D1A190  Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<int,float> > >::Next  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:87
//   0x00D1A440  Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_FG_SwitchNode::ConditionOutput> >::Next  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:87
//   0x00D1A1F0  Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<int,float> > >::GetData  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:94
//   0x00D1A4A0  Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_FG_SwitchNode::ConditionOutput> >::GetData  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:94
//   0x00D1A250  Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<int,float> > >::IsIterating  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:96
//   0x00D1A500  Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_FG_SwitchNode::ConditionOutput> >::IsIterating  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:96
//   0x00D1A2B0  Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<int,float> > >::IsValid  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:98
//   0x00D1A300  Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<int,float> > >::IsInvalid  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:99
//   0x00D1B9B0  Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<int,float> > >::Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<int,float> > >  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:191
//   0x00D1BA10  Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<int,float> > >::Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<int,float> > >  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:192
//   0x00D1BDC0  Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<int,float> > >::Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<int,float> > >  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:216
//   0x00D1C140  Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_FG_SwitchNode::ConditionOutput> >::Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_FG_SwitchNode::ConditionOutput> >  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:216
//   0x00D1BC50  Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<int,float> > >::Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<int,float> > >  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:224
//   0x00D1BFD0  Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_FG_SwitchNode::ConditionOutput> >::Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_FG_SwitchNode::ConditionOutput> >  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:224
//   0x00D1AF00  Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<int,float> > >::Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<int,float> > >  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:241
//   0x00D1AF60  Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<int,float> > >::Increment  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:311
//   0x00D1AFB0  Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_FG_SwitchNode::ConditionOutput> >::Increment  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:311
//   0x00D1A360  Asura_Pair<int,float>::Asura_Pair<int,float>  c:\sourcecode\asura_root\asura\independent\collections\asura_pair.h:50
//   0x00D1BA70  Asura_Pair<int,float>::Asura_Pair<int,float>  c:\sourcecode\asura_root\asura\independent\collections\asura_pair.h:52
//   0x00D1A3C0  Asura_Pair<int,float>::GetValue1  c:\sourcecode\asura_root\asura\independent\collections\asura_pair.h:82
//   0x00D1A400  Asura_Pair<int,float>::GetValue2  c:\sourcecode\asura_root\asura\independent\collections\asura_pair.h:87
//   0x00D18E20  Asura_Any_Expression::Context::Context  c:\sourcecode\asura_root\asura\independent\core\asura_any_expression.h:100
//   0x00D16840  Asura_FG_StartNode::GetTypeHash  c:\sourcecode\asura_root\asura\independent\core\nodegraph\asura_fg_nodes.h:51
//   0x00D16C30  Asura_FG_EndNode::GetTypeHash  c:\sourcecode\asura_root\asura\independent\core\nodegraph\asura_fg_nodes.h:99
//   0x00D16C70  Asura_FG_EndNode::GetMaxOutputs  c:\sourcecode\asura_root\asura\independent\core\nodegraph\asura_fg_nodes.h:109
//   0x00D16F80  Asura_FG_FlowGraphNode::GetTypeHash  c:\sourcecode\asura_root\asura\independent\core\nodegraph\asura_fg_nodes.h:147
//   0x00D17730  Asura_FG_GuideNode::GetTypeHash  c:\sourcecode\asura_root\asura\independent\core\nodegraph\asura_fg_nodes.h:208
//   0x00D17AC0  Asura_FG_PauseNode::GetTypeHash  c:\sourcecode\asura_root\asura\independent\core\nodegraph\asura_fg_nodes.h:247
//   0x00D17FD0  Asura_FG_RandomNode::GetTypeHash  c:\sourcecode\asura_root\asura\independent\core\nodegraph\asura_fg_nodes.h:309
//   0x00D18010  Asura_FG_RandomNode::GetMaxOutputs  c:\sourcecode\asura_root\asura\independent\core\nodegraph\asura_fg_nodes.h:321
//   0x00D18790  Asura_FG_SendMsgNode::GetTypeHash  c:\sourcecode\asura_root\asura\independent\core\nodegraph\asura_fg_nodes.h:371
//   0x00D18B70  Asura_FG_BranchNode::GetTypeHash  c:\sourcecode\asura_root\asura\independent\core\nodegraph\asura_fg_nodes.h:427
//   0x00D18BB0  Asura_FG_BranchNode::GetMaxOutputs  c:\sourcecode\asura_root\asura\independent\core\nodegraph\asura_fg_nodes.h:439
//   0x00D19150  Asura_FG_AssignNode::GetTypeHash  c:\sourcecode\asura_root\asura\independent\core\nodegraph\asura_fg_nodes.h:487
//   0x00D19DD0  Asura_FG_SwitchNode::GetTypeHash  c:\sourcecode\asura_root\asura\independent\core\nodegraph\asura_fg_nodes.h:538
//   0x00D19E10  Asura_FG_SwitchNode::GetMaxOutputs  c:\sourcecode\asura_root\asura\independent\core\nodegraph\asura_fg_nodes.h:551
//   0x00D18EA0  Asura_FlowGraph_WIP::GetOwnerGuid  c:\sourcecode\asura_root\asura\independent\core\nodegraph\asura_flowgraph_wip.h:65
//   0x00D17450  Asura_FlowGraph_WIP::SetParentFlowGraph  c:\sourcecode\asura_root\asura\independent\core\nodegraph\asura_flowgraph_wip.h:67
//   0x00D16700  Asura_FG_Node::GetMaxOutputs  c:\sourcecode\asura_root\asura\independent\core\nodegraph\asura_flowgraph_wip.h:146
//   0x00D16740  Asura_FG_Node::GetNestedGraph  c:\sourcecode\asura_root\asura\independent\core\nodegraph\asura_flowgraph_wip.h:152
//   0x00D16BF0  Asura_FG_Node::OnEnterNode  c:\sourcecode\asura_root\asura\independent\core\nodegraph\asura_flowgraph_wip.h:160
//   0x00D16780  Asura_FG_Node::OnUpdateNode  c:\sourcecode\asura_root\asura\independent\core\nodegraph\asura_flowgraph_wip.h:161
//   0x00D167C0  Asura_FG_Node::OnPauseNode  c:\sourcecode\asura_root\asura\independent\core\nodegraph\asura_flowgraph_wip.h:162
//   0x00D16800  Asura_FG_Node::OnExitNode  c:\sourcecode\asura_root\asura\independent\core\nodegraph\asura_flowgraph_wip.h:163
//   0x00D1C250  Asura_Maths::Max<unsigned int>  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:57
//   0x00D1C2C0  Asura_Maths::Min<unsigned int>  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:63
//   0x00D16880  Asura_FG_StartNode::`scalar deleting destructor'  (no line entries)
//   0x00D16950  Asura_FG_Node::~Asura_FG_Node  (no line entries)
//   0x00D16CB0  Asura_FG_EndNode::`scalar deleting destructor'  (no line entries)
//   0x00D16FC0  Asura_FG_FlowGraphNode::`scalar deleting destructor'  (no line entries)
//   0x00D17770  Asura_FG_GuideNode::`scalar deleting destructor'  (no line entries)
//   0x00D17B00  Asura_FG_PauseNode::`scalar deleting destructor'  (no line entries)
//   0x00D18050  Asura_FG_RandomNode::`scalar deleting destructor'  (no line entries)
//   0x00D187D0  Asura_FG_SendMsgNode::`scalar deleting destructor'  (no line entries)
//   0x00D18BF0  Asura_FG_BranchNode::`scalar deleting destructor'  (no line entries)
//   0x00D19190  Asura_FG_AssignNode::`scalar deleting destructor'  (no line entries)
//   0x00D19B60  Asura_FG_SwitchNode::ConditionOutput::ConditionOutput  (no line entries)
//   0x00D19BC0  Asura_FG_SwitchNode::ConditionOutput::~ConditionOutput  (no line entries)
//   0x00D19E50  Asura_FG_SwitchNode::`scalar deleting destructor'  (no line entries)
//   0x00D1B8D0  Asura_FG_SwitchNode::ConditionOutput::ConditionOutput  (no line entries)
//   0x00D1B940  Asura_FG_SwitchNode::ConditionOutput::`scalar deleting destructor'  (no line entries)
