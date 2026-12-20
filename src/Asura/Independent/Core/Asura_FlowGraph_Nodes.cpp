#include "Core/Asura_FlowGraph_Nodes.h"
#include "Core/Asura_Timers.h"
#include "Core/Asura_Any_Type.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
// match: 0x00C9B6C0
Asura_FlowGraph_NodeFactory::Asura_FlowGraph_NodeFactory()
    : m_xSupportedNodeTypes(NULL)
{
    AddSupportedType(Asura_FlowGraph_StartNode::uTYPE_HASH);
    AddSupportedType(Asura_FlowGraph_EndNode::uTYPE_HASH);
}


























// match: 0x00C9B750
Asura_FlowGraph_Node *Asura_FlowGraph_NodeFactory::CreateNode(const unsigned int uNodeType) const
{
    switch (uNodeType) {

    case Asura_FlowGraph_StartNode::uTYPE_HASH: return new Asura_FlowGraph_StartNode;
    case Asura_FlowGraph_EndNode::uTYPE_HASH: return new Asura_FlowGraph_EndNode;
    case Asura_FlowGraph_GuideNode::uTYPE_HASH: return new Asura_FlowGraph_GuideNode;


    case 0x9CD7E0C1: return new Asura_FlowGraph_FlowGraphNode;
    default:

        ASURA_ASSERTF(false, "Unknown node type requested for flowgraph: %d", uNodeType);
        return NULL;
    }
}
// match: 0x00C9BA20
void Asura_FlowGraph_NodeFactory::AddSupportedType(const unsigned int uNodeType)
{
    m_xSupportedNodeTypes.PushBack(uNodeType);
}
// match: 0x00C9BA80
void Asura_FlowGraph_NodeFactory::RemoveSupportedType(const unsigned int uNodeType)
{
    m_xSupportedNodeTypes.FindAndErase(uNodeType);
}
// match: 0x00C9BAE0
Asura_FlowGraph_DefaultNodeFactory::Asura_FlowGraph_DefaultNodeFactory()
{
    AddSupportedType(Asura_FlowGraph_PauseNode::uTYPE_HASH);
    AddSupportedType(Asura_FlowGraph_RandomNode::uTYPE_HASH);
    AddSupportedType(Asura_FlowGraph_SendMsgNode::uTYPE_HASH);
    AddSupportedType(Asura_FlowGraph_BranchNode::uTYPE_HASH);
    AddSupportedType(Asura_FlowGraph_AssignNode::uTYPE_HASH);
    AddSupportedType(Asura_FlowGraph_SwitchNode::uTYPE_HASH);
    AddSupportedType(Asura_FlowGraph_FlowGraphNode::uTYPE_HASH);
}





// match: 0x00C9BBB0
Asura_FlowGraph_Node *Asura_FlowGraph_DefaultNodeFactory::CreateNode(const unsigned int uNodeType) const
{
    switch (uNodeType) {

    case Asura_FlowGraph_PauseNode::uTYPE_HASH: return new Asura_FlowGraph_PauseNode;
    case Asura_FlowGraph_RandomNode::uTYPE_HASH: return new Asura_FlowGraph_RandomNode;
    case Asura_FlowGraph_SendMsgNode::uTYPE_HASH: return new Asura_FlowGraph_SendMsgNode;
    case Asura_FlowGraph_BranchNode::uTYPE_HASH: return new Asura_FlowGraph_BranchNode;
    case Asura_FlowGraph_AssignNode::uTYPE_HASH: return new Asura_FlowGraph_AssignNode;
    case Asura_FlowGraph_SwitchNode::uTYPE_HASH: return new Asura_FlowGraph_SwitchNode;
    case Asura_FlowGraph_FlowGraphNode::uTYPE_HASH: return new Asura_FlowGraph_FlowGraphNode;
    default:
        return Asura_FlowGraph_NodeFactory::CreateNode(uNodeType);
    }
}
// match: 0x00C9BF80
Asura_FlowGraph_StartNode::Asura_FlowGraph_StartNode()
{
}
// match: 0x00C9C090
Asura_FlowGraph_StartNode::~Asura_FlowGraph_StartNode()
{
}
// match: 0x00C9C0F0
void Asura_FlowGraph_StartNode::OnEnterNode()
{
    Finish(-1);
}










// match: 0x00C9C150
bool Asura_FlowGraph_StartNode::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    int iVersion;
    xStream >> iVersion;
    if (iVersion > iCHUNK_VERSION) {


        ASURA_ASSERT(false, "Wrong chunk version in flow graph node");
        return false;
    }
    const bool bOk = Asura_FlowGraph_Node::ReadFromChunkStream(xStream);
    return bOk;
}
// match: 0x00C9C270
void Asura_FlowGraph_StartNode::WriteToChunkStream(Asura_Chunk_Stream &xStream)
{
    xStream << iCHUNK_VERSION;
    Asura_FlowGraph_Node::WriteToChunkStream(xStream);
}
// match: 0x00C9C2E0
Asura_FlowGraph_EndNode::Asura_FlowGraph_EndNode()
{
}
// match: 0x00C9C430
Asura_FlowGraph_EndNode::~Asura_FlowGraph_EndNode()
{
}








































// match: 0x00C9C490
bool Asura_FlowGraph_EndNode::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    int iVersion;
    xStream >> iVersion;
    if (iVersion > iCHUNK_VERSION) {


        ASURA_ASSERT(false, "Wrong chunk version in flow graph node");
        return false;
    }
    const bool bOk = Asura_FlowGraph_Node::ReadFromChunkStream(xStream);
    return bOk;
}
// match: 0x00C9C5B0
void Asura_FlowGraph_EndNode::WriteToChunkStream(Asura_Chunk_Stream &xStream)
{
    xStream << iCHUNK_VERSION;
    Asura_FlowGraph_Node::WriteToChunkStream(xStream);
}
// match: 0x00C9C620
Asura_FlowGraph_FlowGraphNode::Asura_FlowGraph_FlowGraphNode()
    : m_pxChildFlowGraph(NULL)
{
}
// match: 0x00C9C740
Asura_FlowGraph_FlowGraphNode::~Asura_FlowGraph_FlowGraphNode()
{
    delete m_pxChildFlowGraph;
    m_pxChildFlowGraph = NULL;
}
// match: 0x00C9C810
void Asura_FlowGraph_FlowGraphNode::OnEnterNode()
{
    if (m_pxChildFlowGraph != NULL) {
        m_pxChildFlowGraph->Execute();
    }
}
// match: 0x00C9C870
void Asura_FlowGraph_FlowGraphNode::OnUpdateNode()
{
    if (m_pxChildFlowGraph != NULL) {
        m_pxChildFlowGraph->Update();
        if (m_pxChildFlowGraph->IsFinished()) {
            Finish(-1);
        }
    }
}
// match: 0x00C9C8F0
void Asura_FlowGraph_FlowGraphNode::OnExitNode()
{
    if (m_pxChildFlowGraph != NULL) {
        m_pxChildFlowGraph->Stop();
    }
}











































// match: 0x00C9C950
bool Asura_FlowGraph_FlowGraphNode::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    int iVersion;
    xStream >> iVersion;
    if (iVersion > iCHUNK_VERSION) {


        ASURA_ASSERT(false, "Wrong chunk version in flow graph node");
        return false;
    }
    if (!Asura_FlowGraph_Node::ReadFromChunkStream(xStream)) {
        return false;
    }
    m_pxChildFlowGraph = CreateFlowGraph();



    ASURA_ASSERT(m_pxChildFlowGraph, "Expected flow graph");
    if (m_pxChildFlowGraph == NULL) {
        return false;
    }
    m_pxChildFlowGraph->SetParentFlowGraph(m_pxParentFlowGraph);
    m_pxChildFlowGraph->SetOwnerGuid(GetOwnerGuid());
    return m_pxChildFlowGraph->ReadFromChunkStream(xStream);
}
// match: 0x00C9CBC0
void Asura_FlowGraph_FlowGraphNode::WriteToChunkStream(Asura_Chunk_Stream &xStream)
{
    xStream << iCHUNK_VERSION;
    Asura_FlowGraph_Node::WriteToChunkStream(xStream);
    m_pxChildFlowGraph->WriteToChunkStream(xStream);
}
// match: 0x00C9CC50
bool Asura_FlowGraph_FlowGraphNode::HandleMessage(const Asura_Message *pxMessage)
{
    return (m_pxChildFlowGraph != NULL) && m_pxChildFlowGraph->HandleMessage(pxMessage);
}






// match: 0x00C9CD00
Asura_FlowGraph *Asura_FlowGraph_FlowGraphNode::CreateFlowGraph()
{
    return new Asura_FlowGraph;
}
// match: 0x00C9CDB0
Asura_FlowGraph_GuideNode::Asura_FlowGraph_GuideNode()
{
}
// match: 0x00C9CEC0
Asura_FlowGraph_GuideNode::~Asura_FlowGraph_GuideNode()
{
}
// match: 0x00C9CF20
void Asura_FlowGraph_GuideNode::OnEnterNode()
{
    Finish(-1);
}








































































































// match: 0x00C9CF80
bool Asura_FlowGraph_GuideNode::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    int iVersion;
    xStream >> iVersion;

    ASURA_ASSERT(iVersion <= iCHUNK_VERSION, "Unexpected chunk version in guide node");
    if (iVersion <= iCHUNK_VERSION) {
        return Asura_FlowGraph_Node::ReadFromChunkStream(xStream);
    }
    return false;
}
// match: 0x00C9D090
void Asura_FlowGraph_GuideNode::WriteToChunkStream(Asura_Chunk_Stream &xStream)
{
    xStream << iCHUNK_VERSION;
    Asura_FlowGraph_Node::WriteToChunkStream(xStream);
}
// match: 0x00C9D100
Asura_FlowGraph_PauseNode::Asura_FlowGraph_PauseNode()
{
    m_fStartTime = 0.0f;
    m_fPauseDuration = 1.0f;
    m_bUseGameTimescale = true;
    m_bPauseIndefinite = false;
}
// match: 0x00C9D250
Asura_FlowGraph_PauseNode::~Asura_FlowGraph_PauseNode()
{
}
// match: 0x00C9D2B0
void Asura_FlowGraph_PauseNode::OnEnterNode()
{
    if (m_bPauseIndefinite) {
        m_pxParentFlowGraph->Pause();
    } else if (m_bUseGameTimescale) {
        m_fStartTime = Asura_Timers::GetLocalScaledTime();
    } else {
        m_fStartTime = Asura_Timers::GetLocalUnscaledTime();
    }
}
// match: 0x00C9D3C0
void Asura_FlowGraph_PauseNode::OnUpdateNode()
{
    if (m_bPauseIndefinite) {
        Finish(-1);
        return;
    }
    float fCurrentTime = 0.0f;
    if (m_bUseGameTimescale) {
        fCurrentTime = Asura_Timers::GetLocalScaledTime();
    } else {
        fCurrentTime = Asura_Timers::GetLocalUnscaledTime();
    }
    if (fCurrentTime - m_fStartTime >= m_fPauseDuration) {
        Finish(-1);
    }
}








































// match: 0x00C9D480
bool Asura_FlowGraph_PauseNode::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    int iVersion;
    xStream >> iVersion;
    if (iVersion > iCHUNK_VERSION) {


        ASURA_ASSERT(false, "Wrong chunk version in flow graph node");
        return false;
    }
    if (!Asura_FlowGraph_Node::ReadFromChunkStream(xStream)) {
        return false;
    }
    xStream >> m_fStartTime;
    xStream >> m_fPauseDuration;
    xStream >> m_bUseGameTimescale;
    xStream >> m_bPauseIndefinite;
    return true;
}
// match: 0x00C9D5F0
void Asura_FlowGraph_PauseNode::WriteToChunkStream(Asura_Chunk_Stream &xStream)
{
    xStream << iCHUNK_VERSION;
    Asura_FlowGraph_Node::WriteToChunkStream(xStream);
    xStream << m_fStartTime;
    xStream << m_fPauseDuration;
    xStream << m_bUseGameTimescale;
    xStream << m_bPauseIndefinite;
}
// match: 0x00C9D6B0
Asura_FlowGraph_RandomNode::Asura_FlowGraph_RandomNode()
    : m_xOutputWeights(0, NULL)
{
}
// match: 0x00C9D810
Asura_FlowGraph_RandomNode::~Asura_FlowGraph_RandomNode()
{
}






































































































// match: 0x00C9D880
void Asura_FlowGraph_RandomNode::OnEnterNode()
{
    if (GetNumOutputs() == 0) {
        return;
    }
    const float fRandomWeight = Asura_Random::GetFloat(0.0f, CalcTotalWeight());
    float fCumulativeWeight = 0.0f;
    unsigned int uOutputIndex = 0;
    for (Asura_Collection_Vector<float>::ConstIterator xIter = m_xOutputWeights.BeginIteration(); xIter.IsIterating(); xIter.Next()) {
        fCumulativeWeight += xIter.GetData();
        if (fCumulativeWeight >= fRandomWeight) {
            break;
        }
        ++uOutputIndex;
    }








    ASURA_ASSERT(uOutputIndex < GetNumOutputs(), "Asura_FlowGraph_RandomNode::OnEnterNode - bad algorithm or data");
    Finish(GetOutput(uOutputIndex));
}
// match: 0x00C9DA50
bool Asura_FlowGraph_RandomNode::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    int iVersion;
    xStream >> iVersion;
    if (iVersion > iCURRENT_CHUNK_VERSION) {


        ASURA_ASSERT(false, "Wrong chunk version in flow graph node");
        return false;
    }
    if (!Asura_FlowGraph_Node::ReadFromChunkStream(xStream)) {
        return false;
    }
    unsigned int uNumWeights;
    xStream >> uNumWeights;
    m_xOutputWeights.Reserve(uNumWeights);
    while (uNumWeights--) {
        float fWeight;
        xStream >> fWeight;
        m_xOutputWeights.PushBack(fWeight);
    }
    return true;
}
// match: 0x00C9DC10
void Asura_FlowGraph_RandomNode::WriteToChunkStream(Asura_Chunk_Stream &xStream)
{
    xStream << iCURRENT_CHUNK_VERSION;
    Asura_FlowGraph_Node::WriteToChunkStream(xStream);
    xStream << m_xOutputWeights.GetSize();
    for (Asura_Collection_Vector<float>::ConstIterator xIter = m_xOutputWeights.BeginIteration(); xIter.IsIterating(); xIter.Next()) {
        xStream << xIter.GetData();
    }
}
// match: 0x00C9DD20
float Asura_FlowGraph_RandomNode::CalcTotalWeight() const
{
    float fSum = 0.0f;
    for (Asura_Collection_Vector<float>::ConstIterator xIter = m_xOutputWeights.BeginIteration(); xIter.IsIterating(); xIter.Next()) {
        fSum += xIter.GetData();
    }
    return fSum;
}
// match: 0x00C9DE00
Asura_FlowGraph_SendMsgNode::Asura_FlowGraph_SendMsgNode()
{
}
// match: 0x00C9DF20
Asura_FlowGraph_SendMsgNode::~Asura_FlowGraph_SendMsgNode()
{
}
// match: 0x00C9DF80
void Asura_FlowGraph_SendMsgNode::OnEnterNode()
{
    m_xMessageBlock.SendMessages(GetOwnerGuid(), 0.0f);
    Finish(-1);
}


































































































































// match: 0x00C9E010
bool Asura_FlowGraph_SendMsgNode::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    int iVersion;
    xStream >> iVersion;
    if (iVersion > iCHUNK_VERSION) {


        ASURA_ASSERT(false, "Wrong chunk version in send message node");
        return false;
    }
    if (!Asura_FlowGraph_Node::ReadFromChunkStream(xStream)) {
        return false;
    }
    m_xMessageBlock.ReadFromChunkStream(xStream, false);
    return true;
}
// match: 0x00C9E150
void Asura_FlowGraph_SendMsgNode::WriteToChunkStream(Asura_Chunk_Stream &xStream)
{
    xStream << iCHUNK_VERSION;
    Asura_FlowGraph_Node::WriteToChunkStream(xStream);
    m_xMessageBlock.WriteToChunkStream(xStream);
}
// match: 0x00C9E1D0
Asura_FlowGraph_BranchNode::Asura_FlowGraph_BranchNode()
{
    m_bTrueIsFirstOutput = true;
}
// match: 0x00C9E340
Asura_FlowGraph_BranchNode::~Asura_FlowGraph_BranchNode()
{
}
// match: 0x00C9E3B0
void Asura_FlowGraph_BranchNode::OnEnterNode()
{
    const unsigned int uTrueOutput = m_bTrueIsFirstOutput ? 0 : 1;
    Asura_Any_Type xResult;
    Asura_Any_Expression::Context xContext(m_pxParentFlowGraph->GetOwnerGuid(), *m_pxParentFlowGraph);
    m_xCondition.Evaluate(xResult, xContext);
    bool *pbResult = xResult.ToPtr<bool>();
    if (pbResult != NULL && *pbResult) {
        Finish(GetOutput(uTrueOutput));
        return;
    }
    Finish(GetOutput(!uTrueOutput));
}














































































































// match: 0x00C9E610
bool Asura_FlowGraph_BranchNode::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    int iVersion;
    xStream >> iVersion;
    if (iVersion > iCHUNK_VERSION) {


        ASURA_ASSERT(false, "Wrong chunk version in send message node");
        return false;
    }
    if (!Asura_FlowGraph_Node::ReadFromChunkStream(xStream)) {
        return false;
    }
    xStream >> m_bTrueIsFirstOutput;
    return m_xCondition.ReadFromChunkStream(xStream);
}
// match: 0x00C9E760
void Asura_FlowGraph_BranchNode::WriteToChunkStream(Asura_Chunk_Stream &xStream)
{
    xStream << iCHUNK_VERSION;
    Asura_FlowGraph_Node::WriteToChunkStream(xStream);
    xStream << m_bTrueIsFirstOutput;
    m_xCondition.WriteToChunkStream(xStream);
}
// match: 0x00C9E7F0
Asura_FlowGraph_AssignNode::Asura_FlowGraph_AssignNode()
{
}
// match: 0x00C9E910
Asura_FlowGraph_AssignNode::~Asura_FlowGraph_AssignNode()
{
}
// match: 0x00C9E980
void Asura_FlowGraph_AssignNode::OnEnterNode()
{
    Asura_Any_Type xResult;
    Asura_Any_Expression::Context xContext(m_pxParentFlowGraph->GetOwnerGuid(), *m_pxParentFlowGraph);
    m_xExpression.Evaluate(xResult, xContext);
    Finish(-1);
}











































































































































































// match: 0x00C9EA80
bool Asura_FlowGraph_AssignNode::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    int iVersion;
    xStream >> iVersion;
    if (iVersion > iCHUNK_VERSION) {


        ASURA_ASSERT(false, "Wrong chunk version in send message node");
        return false;
    }
    if (!Asura_FlowGraph_Node::ReadFromChunkStream(xStream)) {
        return false;
    }
    return m_xExpression.ReadFromChunkStream(xStream);
}
// match: 0x00C9EBB0
void Asura_FlowGraph_AssignNode::WriteToChunkStream(Asura_Chunk_Stream &xStream)
{
    xStream << iCHUNK_VERSION;
    Asura_FlowGraph_Node::WriteToChunkStream(xStream);
    m_xExpression.WriteToChunkStream(xStream);
}
// match: 0x00C9EC30
// stop: relocation CRC only (413/413 bytes and all referents identical; $LN label numbering)
void Asura_FlowGraph_SwitchNode::OnEnterNode()
{
    Asura_Any_Expression::Context xContext(m_pxParentFlowGraph->GetOwnerGuid(), *m_pxParentFlowGraph);
    const unsigned int uNumToEvaluate = m_bUseDefault ? (GetNumOutputs() - 1) : GetNumOutputs();
    for (unsigned int u = 0; u < uNumToEvaluate; ++u) {
        Asura_Any_Type xResult;
        if (m_pxConditionOutputs[u].m_xCondition.Evaluate(xResult, xContext)) {
            bool bResult;
            if (xResult.CopyTo<bool>(bResult) && bResult) {
                Finish(m_pxConditionOutputs[u].m_iOutputHandle);
                return;
            }
        }
    }
    if (m_bUseDefault) {
        Finish(m_pxConditionOutputs[GetNumOutputs() - 1].m_iOutputHandle);
    }
}
// match: 0x00C9EE40
// stop: relocation CRC only (329/329 bytes and all referents identical; $LN label numbering)
void Asura_FlowGraph_SwitchNode::OnUpdateNode()
{
    Asura_Any_Expression::Context xContext(m_pxParentFlowGraph->GetOwnerGuid(), *m_pxParentFlowGraph);
    for (unsigned int u = 0; u < GetNumOutputs(); ++u) {
        Asura_Any_Type xResult;
        if (m_pxConditionOutputs[u].m_xCondition.Evaluate(xResult, xContext)) {
            bool bResult;
            if (xResult.CopyTo<bool>(bResult) && bResult) {
                Finish(m_pxConditionOutputs[u].m_iOutputHandle);
                return;
            }
        }
    }
}






































































































// match: 0x00C9EFE0
bool Asura_FlowGraph_SwitchNode::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    int iVersion;
    xStream >> iVersion;
    if (iVersion > iCHUNK_VERSION) {


        ASURA_ASSERT(false, "Wrong chunk version in switch node");
        return false;
    }
    if (!Asura_FlowGraph_Node::ReadFromChunkStream(xStream)) {
        return false;
    }
    unsigned int uNumOutputs;
    xStream >> uNumOutputs;
    if (uNumOutputs != 0) {




        m_pxConditionOutputs = new ConditionOutput[uNumOutputs];
        for (unsigned int u = 0; u < uNumOutputs; ++u) {
            if (!m_pxConditionOutputs[u].m_xCondition.ReadFromChunkStream(xStream)) {
                return false;
            }
            xStream >> m_pxConditionOutputs[u].m_iOutputHandle;
        }
    }
    xStream >> m_bUseDefault;
    return true;
}
// match: 0x00C9F400
void Asura_FlowGraph_SwitchNode::WriteToChunkStream(Asura_Chunk_Stream &xStream)
{
    xStream << iCHUNK_VERSION;
    Asura_FlowGraph_Node::WriteToChunkStream(xStream);
    xStream << GetNumOutputs();
    for (unsigned int u = 0; u < GetNumOutputs(); ++u) {
        m_pxConditionOutputs[u].m_xCondition.WriteToChunkStream(xStream);
        xStream << m_pxConditionOutputs[u].m_iOutputHandle;
    }
    xStream << m_bUseDefault;
}
// match: 0x00C9F4F0
Asura_FlowGraph_SwitchNode::Asura_FlowGraph_SwitchNode()
    : m_pxConditionOutputs(NULL), m_bUseDefault(false)
{
}
// match: 0x00C9F660
Asura_FlowGraph_SwitchNode::~Asura_FlowGraph_SwitchNode()
{
    delete[] m_pxConditionOutputs;
}
