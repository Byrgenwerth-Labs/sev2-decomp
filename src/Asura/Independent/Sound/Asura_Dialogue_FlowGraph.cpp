#include "Sound/Asura_Dialogue_FlowGraph.h"
#include "Core/Asura_Timers.h"
#include "Network/Asura_Network.h"
#include "Network/Asura_Message.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"

























// data: 0x01BE9094
Asura_Dialogue_FlowGraphNodeFactory Asura_Dialogue_FlowGraph::s_xDefaultNodeFactory;















// match: 0x01193100
Asura_FlowGraph_DialogueLineNode::Asura_FlowGraph_DialogueLineNode()
    : m_uDialogueLine(0x5C13D641), m_bWaitingToPlay(false), m_bIsRetryingPlay(false), m_bCompleted(false)
{
    m_fLastPlayAttempt = 0.0f;
    m_uTemplateOverride = 0u;
}
// match: 0x01193260
Asura_FlowGraph_DialogueLineNode::~Asura_FlowGraph_DialogueLineNode()
{
}

// match: 0x011932C0
void Asura_FlowGraph_DialogueLineNode::OnEnterNode()
{
    m_bWaitingToPlay = false;
    m_bIsRetryingPlay = false;
    m_bCompleted = false;
    Play();
}

// match: 0x01193340
void Asura_FlowGraph_DialogueLineNode::OnUpdateNode()
{
    if (m_bCompleted) {
        Finish(-1);
    }

    if (m_bWaitingToPlay) {
        if (Asura_Timers::GetServerAbsoluteTime() - m_fLastPlayAttempt > 0.1f) {
            m_bWaitingToPlay = false;
            m_bIsRetryingPlay = true;
            Play();
        }
    }
}






// match: 0x01193400
void Asura_FlowGraph_DialogueLineNode::OnPauseNode(bool bPause)
{
    if (bPause) {
        Stop();
    }
}

// match: 0x01193470
void Asura_FlowGraph_DialogueLineNode::OnExitNode()
{
    Stop();
}

// match: 0x011934D0
void Asura_FlowGraph_DialogueLineNode::Stop()
{
    if (m_bCompleted) {
        return;
    }

    Asura_Message *pxMsg = Asura_Network::CreateMessage(210, sizeof(Asura_Msg_Dialogue_StopLine_Graph), 0, NULL);
    if (pxMsg != NULL) {
        Asura_Msg_Dialogue_StopLine_Graph *pxData = static_cast<Asura_Msg_Dialogue_StopLine_Graph *>(pxMsg->GetData());
        pxData->m_uLineID = m_uDialogueLine;
        pxMsg->To = 8u;
        pxMsg->From = GetOwnerGuid();
        Asura_Network::Send(pxMsg, true, true);
    }

    m_bWaitingToPlay = false;
    m_bIsRetryingPlay = false;
}






// match: 0x011935C0
bool Asura_FlowGraph_DialogueLineNode::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    if (!Asura_FlowGraph_Node::ReadFromChunkStream(xStream)) {
        return false;
    }

    int iVersion;
    xStream >> iVersion;

    if (iVersion > iCHUNK_VERSION) {
        return false;
    }

    xStream >> m_uDialogueLine;

    if (iVersion > 0) {
        xStream >> m_bWaitingToPlay;
        xStream >> m_bIsRetryingPlay;
        xStream >> m_fLastPlayAttempt;
    }
    if (iVersion > 1) {
        xStream >> m_uTemplateOverride;
    }
    if (iVersion > 2) {
        xStream >> m_bCompleted;
    }

    return true;
}

// match: 0x01193710
void Asura_FlowGraph_DialogueLineNode::WriteToChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_FlowGraph_Node::WriteToChunkStream(xStream);
    xStream << iCHUNK_VERSION;
    xStream << m_uDialogueLine;
    xStream << m_bWaitingToPlay;
    xStream << m_bIsRetryingPlay;
    xStream << m_fLastPlayAttempt;
    xStream << m_uTemplateOverride;
    xStream << m_bCompleted;
}

// match: 0x011937F0
void Asura_FlowGraph_DialogueLineNode::SetDialogueLine(unsigned int uLine)
{
    m_uDialogueLine = uLine;
}

// match: 0x01193840
void Asura_FlowGraph_DialogueLineNode::Play()
{
    m_fLastPlayAttempt = Asura_Timers::GetServerAbsoluteTime();

    const Asura_Dialogue_FlowGraph *pxDialogueGraph = static_cast<const Asura_Dialogue_FlowGraph *>(m_pxParentFlowGraph);

    unsigned int uCharacter = 999u;

    const Asura_Dialogue_Line *pxLine = Asura_Dialogue_Storage::FindLine(m_uDialogueLine);


    ASURA_ASSERTF(pxLine, "Failed to find line with hash %u", m_uDialogueLine);
    if (pxLine == NULL) {
        Finish(-1);
        return;
    }

    Asura_Dialogue_CharacterMappingList &xMappings = static_cast<Asura_Dialogue_FlowGraph *>(m_pxParentFlowGraph)->GetCharacterMappings();
    uCharacter = xMappings.GetGuidForCharacter(pxLine->GetCharacter());

    unsigned int uTemplate = m_uTemplateOverride;
    if (uTemplate == 0u) {
        uTemplate = static_cast<Asura_Dialogue_FlowGraph *>(m_pxParentFlowGraph)->GetDialogueTemplateHash();
    }

    Asura_Message *pxMsg = Asura_Network::CreateMessage(209, sizeof(Asura_Msg_Dialogue_PlayLine_Graph), 0, NULL);
    if (pxMsg != NULL) {
        Asura_Msg_Dialogue_PlayLine_Graph *pxData = static_cast<Asura_Msg_Dialogue_PlayLine_Graph *>(pxMsg->GetData());
        pxData->m_uLineID = m_uDialogueLine;
        pxData->m_uSpeaker = uCharacter;
        pxData->m_iNotifyFinishedMessageData = GetHandle();
        pxData->m_ucPriority = pxDialogueGraph->GetPriority();
        pxData->m_uTemplate = uTemplate;
        pxMsg->To = 8u;
        pxMsg->From = GetOwnerGuid();
        Asura_Network::Send(pxMsg, true, true);
    }
}














// match: 0x01193A60
bool Asura_FlowGraph_DialogueLineNode::HandleMessage(const Asura_Message *pxMessage)
{
    if (pxMessage->GetMsgID() == 175) {
        const Asura_Message_Dialogue_NotifyFinished *pxData = static_cast<const Asura_Message_Dialogue_NotifyFinished *>(pxMessage->GetData());
        if (pxData->m_iMessageData == GetHandle()) {
            if (!IsActivated()) {
                return true;
            }

            const Asura_Dialogue_FlowGraph *pxDialogueGraph = static_cast<const Asura_Dialogue_FlowGraph *>(m_pxParentFlowGraph);

            switch (pxData->m_eReason) {
            case ASURA_DIALOGUE_COMPLETION_ERROR:
                {








                ASURA_ASSERT(false, "Error playing dialogue, skipping this play line node in the dialogue graph");
                }
            case ASURA_DIALOGUE_COMPLETION_FINISHED:
                m_bCompleted = true;
                break;
            case ASURA_DIALOGUE_COMPLETION_CANNOT_START:
                if (m_bIsRetryingPlay) {
                    m_bWaitingToPlay = true;
                    break;
                }
            case ASURA_DIALOGUE_COMPLETION_INTERRUPTED:
                {
                    ASURA_DLGG_PRIORITY_BEHAVIOUR eBehaviour = ASURA_DLGG_PRIORITY_SKIPLINE;
                    if (pxData->m_eReason == ASURA_DIALOGUE_COMPLETION_CANNOT_START) {
                        eBehaviour = pxDialogueGraph->GetPriorityStartBehaviour();
                    } else if (pxData->m_eReason == ASURA_DIALOGUE_COMPLETION_INTERRUPTED) {
                        eBehaviour = pxDialogueGraph->GetPriorityInterruptBehaviour();
                    }

                    switch (eBehaviour) {
                    case ASURA_DLGG_PRIORITY_WAIT_RESUME:
                        m_bWaitingToPlay = true;
                        break;
                    case ASURA_DLGG_PRIORITY_SKIPLINE:
                        m_bCompleted = true;
                        break;
                    case ASURA_DLGG_PRIORITY_FINISHGRAPH:
                        m_pxParentFlowGraph->Stop();
                        break;
                    }
                }
                break;
            }
            return true;
        }
    }

    return false;
}


































































































































































































































// match: 0x01193C80
Asura_FlowGraph *Asura_FlowGraph_DialogueFlowGraphNode::CreateFlowGraph()
{
    return new Asura_Dialogue_FlowGraph;
}




























// match: 0x01193D30
Asura_Dialogue_FlowGraphNodeFactory::Asura_Dialogue_FlowGraphNodeFactory()
{
    RemoveSupportedType(0x1E8A8AE2);
    AddSupportedType(Asura_FlowGraph_DialogueLineNode::uTYPE_HASH);
    AddSupportedType(Asura_FlowGraph_DialogueFlowGraphNode::uTYPE_HASH);
}

// match: 0x01193E90
Asura_FlowGraph_Node *Asura_Dialogue_FlowGraphNodeFactory::CreateNode(const unsigned int uNodeType) const
{
    switch (uNodeType)
    {
    case Asura_FlowGraph_DialogueLineNode::uTYPE_HASH: return new Asura_FlowGraph_DialogueLineNode;
    case Asura_FlowGraph_DialogueFlowGraphNode::uTYPE_HASH: return new Asura_FlowGraph_DialogueFlowGraphNode;
    default: return Asura_FlowGraph_DefaultNodeFactory::CreateNode(uNodeType);
    }
}










// match: 0x01194140
Asura_Dialogue_FlowGraph::Asura_Dialogue_FlowGraph()
    : m_uDialogueTemplate(0x5C13D641), m_ucPriority(100), m_ePriorityStart(ASURA_DLGG_PRIORITY_WAIT_RESUME), m_ePriorityInterrupt(ASURA_DLGG_PRIORITY_SKIPLINE)
{
    SetNodeFactory(&s_xDefaultNodeFactory);
}

// match: 0x01194310
Asura_Dialogue_FlowGraph::~Asura_Dialogue_FlowGraph()
{
}

// match: 0x011943D0
Asura_Dialogue_FlowGraph &Asura_Dialogue_FlowGraph::operator=(const Asura_Dialogue_FlowGraph &xRHS)
{
    Asura_FlowGraph::operator=(xRHS);
    if (this != &xRHS) {
        m_xCharMappings = xRHS.m_xCharMappings;
        m_uDialogueTemplate = xRHS.m_uDialogueTemplate;
        m_ucPriority = xRHS.m_ucPriority;
        m_ePriorityStart = xRHS.m_ePriorityStart;
        m_ePriorityInterrupt = xRHS.m_ePriorityInterrupt;
    }
    return *this;
}




// match: 0x01194560
bool Asura_Dialogue_FlowGraph::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    int iVersion;
    xStream >> iVersion;
    if (iVersion > iCHUNK_VERSION) {


        ASURA_ASSERT(false, "Unknown chunk version in Asura_Dialogue_FlowGraph");
        return false;
    }
    if (!m_xCharMappings.ReadFromChunkStream(xStream)) {
        return false;
    }

    xStream >> m_uDialogueTemplate;

    if (iVersion > 0) {
        xStream >> m_ucPriority;

        unsigned int uTemp;
        xStream >> uTemp;
        m_ePriorityStart = static_cast<ASURA_DLGG_PRIORITY_BEHAVIOUR>(uTemp);
        xStream >> uTemp;
        m_ePriorityInterrupt = static_cast<ASURA_DLGG_PRIORITY_BEHAVIOUR>(uTemp);
    }

    return Asura_FlowGraph::ReadFromChunkStream(xStream);
}




// match: 0x01194710
void Asura_Dialogue_FlowGraph::WriteToChunkStream(Asura_Chunk_Stream &xStream)
{
    xStream << iCHUNK_VERSION;
    m_xCharMappings.WriteToChunkStream(xStream);
    xStream << m_uDialogueTemplate;

    xStream << m_ucPriority;
    xStream << static_cast<unsigned int>(m_ePriorityStart);
    xStream << static_cast<unsigned int>(m_ePriorityInterrupt);

    Asura_FlowGraph::WriteToChunkStream(xStream);
}




// match: 0x011947E0
void Asura_Dialogue_FlowGraph::DestroyNode(int iNodeHandle)
{
    Asura_FlowGraph_Node *pxNode = GetNode(iNodeHandle);
    if (pxNode != NULL) {
        Asura_FlowGraph::DestroyNode(iNodeHandle);
    }
}














// match: 0x01194870
void Asura_Dialogue_FlowGraph::Clear()
{
    Asura_FlowGraph::Clear();
    m_xCharMappings.m_xMappings.Clear();
    m_uDialogueTemplate = 0x5C13D641;
}

// match: 0x011948E0
unsigned int Asura_Dialogue_FlowGraph::GetDialogueTemplateHash() const
{
    return m_uDialogueTemplate;
}

// match: 0x01194920
void Asura_Dialogue_FlowGraph::SetDialogueTemplateHash(unsigned int uTemplate)
{
    m_uDialogueTemplate = uTemplate;
}

// match: 0x01194970
Asura_Dialogue_CharacterMappingList &Asura_Dialogue_FlowGraph::GetCharacterMappings()
{
    return m_xCharMappings;
}

// match: 0x011949B0
const Asura_Dialogue_CharacterMappingList &Asura_Dialogue_FlowGraph::GetCharacterMappings() const
{
    return m_xCharMappings;
}

// match: 0x011949F0
unsigned char Asura_Dialogue_FlowGraph::GetPriority() const
{
    return m_ucPriority;
}

// match: 0x01194A30
ASURA_DLGG_PRIORITY_BEHAVIOUR Asura_Dialogue_FlowGraph::GetPriorityStartBehaviour() const
{
    return m_ePriorityStart;
}

// match: 0x01194A70
ASURA_DLGG_PRIORITY_BEHAVIOUR Asura_Dialogue_FlowGraph::GetPriorityInterruptBehaviour() const
{
    return m_ePriorityInterrupt;
}
