#include "Entity/Triggers/FlowGraphBlock/Asura_ServerEntity_FlowGraphBlock.h"
#include "Core/Asura_FlowGraph.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Entity/Asura_Entity_Classification.h"
#include "Entity/Asura_Entity_Property.h"
#include "Core/Asura_Any_Type.h"
#include "Entity/StaticMessages/Triggers/Asura_Message_LogicTrigger_Input.h"
#include "Network/Asura_Message.h"
#include "Blackboard/Asura_Blackboard_System.h"
#include "Blackboard/Asura_Blackboard.h"

































// match: 0x00E9AA80
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target Asura_ServerEntity_FlowGraphBlock.obj has no .rtc contributions)
Asura_ServerEntity_FlowGraphBlock::Asura_ServerEntity_FlowGraphBlock(unsigned short usClassification, unsigned int uGuid)
    : Asura_ServerEntity_Activatable(usClassification, uGuid)
    , m_pxFlowGraph(NULL)
    , m_uNumInputs(0)
    , m_puInputHashIDs(NULL)
    , m_pbInputStates(NULL)
    , m_pxInputNames(NULL)
{
    m_pxFlowGraph = new Asura_FlowGraph;
    if (m_pxFlowGraph != NULL) {
        m_pxFlowGraph->SetOwnerGuid(GetGuid());
    }
}

// match: 0x00E9AC70
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target Asura_ServerEntity_FlowGraphBlock.obj has no .rtc contributions)
Asura_ServerEntity_FlowGraphBlock::~Asura_ServerEntity_FlowGraphBlock()
{
    delete m_pxFlowGraph;
    delete[] m_puInputHashIDs;
    delete[] m_pbInputStates;
    delete[] m_pxInputNames;
}

// match: 0x00E9ADD0
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target Asura_ServerEntity_FlowGraphBlock.obj has no .rtc contributions)
bool Asura_ServerEntity_FlowGraphBlock::HandleMessage(const Asura_Message *pxMessage)
{
    if (m_pxFlowGraph != NULL) {
        if (m_pxFlowGraph->HandleMessage(pxMessage)) {
            return true;
        }
        if (pxMessage->GetMsgID() == ASURA_MSG_FLOWGRAPH_PAUSE) {
            if (m_pxFlowGraph->IsExecuting()) {
                m_pxFlowGraph->Pause();
            }
            return true;
        }
    }

    if (pxMessage->GetMsgID() == ASURA_MSG_SET_INPUT_ON || pxMessage->GetMsgID() == ASURA_MSG_SET_INPUT_OFF) {
        const Asura_Message_Set_Input_State *pxMessageData = static_cast<const Asura_Message_Set_Input_State *>(pxMessage->GetData());
        for (unsigned int u = 0; u < m_uNumInputs; u++) {
            if (m_puInputHashIDs[u] == pxMessageData->GetInputHash()) {
                m_pbInputStates[u] = (pxMessage->GetMsgID() == ASURA_MSG_SET_INPUT_ON);
                break;
            }
        }
        return true;
    }
    return Asura_ServerEntity_Activatable::HandleMessage(pxMessage);
}

// match: 0x00E9AF60
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target Asura_ServerEntity_FlowGraphBlock.obj has no .rtc contributions)
void Asura_ServerEntity_FlowGraphBlock::Update()
{
    Asura_Entity::Update();
    if (m_pxFlowGraph != NULL) {
        m_pxFlowGraph->Update();
    }
}

// match: 0x00E9AFD0
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target Asura_ServerEntity_FlowGraphBlock.obj has no .rtc contributions)
void Asura_ServerEntity_FlowGraphBlock::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    Asura_ServerEntity_Activatable::WriteToChunkStream(xStream);
    if (m_pxFlowGraph != NULL) {
        xStream << true;
        m_pxFlowGraph->WriteToChunkStream(xStream);
    } else {
        xStream << false;
    }

    xStream << m_uNumInputs;
    for (unsigned int u = 0; u < m_uNumInputs; u++) {
        xStream << m_puInputHashIDs[u];
        xStream << m_pbInputStates[u];
        xStream << m_pxInputNames[u];
    }
}

// match: 0x00E9B110
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target Asura_ServerEntity_FlowGraphBlock.obj has no .rtc contributions)
void Asura_ServerEntity_FlowGraphBlock::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;
    if (uVersion > uCURRENT_CHUNK_VERSION) {
        ASURA_ASSERT(false, "Asura_ServerEntity_FlowGraphBlock::ReadFromChunkStream - unhandled chunk version");
        return;
    }

    Asura_ServerEntity_Activatable::ReadFromChunkStream(xStream);

    bool bHadFlowGraph;
    xStream >> bHadFlowGraph;
    if (bHadFlowGraph) {
        if (m_pxFlowGraph != NULL) {
            m_pxFlowGraph->ReadFromChunkStream(xStream);
        } else {
            m_pxFlowGraph = new Asura_FlowGraph;
            if (m_pxFlowGraph != NULL) {
                m_pxFlowGraph->SetOwnerGuid(GetGuid());
                m_pxFlowGraph->ReadFromChunkStream(xStream);
            }
        }
    } else {
        delete m_pxFlowGraph;
        m_pxFlowGraph = NULL;
    }

    if (uVersion >= 1) {
        xStream >> m_uNumInputs;
        if (m_uNumInputs != 0) {
            m_puInputHashIDs = new unsigned int[m_uNumInputs];
            m_pbInputStates = new bool[m_uNumInputs];
            m_pxInputNames = new Asura_String[m_uNumInputs];
            for (unsigned int u = 0; u < m_uNumInputs; u++) {
                xStream >> m_puInputHashIDs[u];
                xStream >> m_pbInputStates[u];
                xStream >> m_pxInputNames[u];
            }
        }
    }
}

// match: 0x00E9B5C0
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target Asura_ServerEntity_FlowGraphBlock.obj has no .rtc contributions)
bool Asura_ServerEntity_FlowGraphBlock::IsBaseOrDerivativeOf(unsigned short usClassification) const
{
    return (usClassification == AsuraEntityClass_FlowGraphBlock) ? true : Asura_Entity::IsBaseOrDerivativeOf(usClassification);
}

// match: 0x00E9B640
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target Asura_ServerEntity_FlowGraphBlock.obj has no .rtc contributions)
bool Asura_ServerEntity_FlowGraphBlock::GetProperty(const unsigned int uProperty, Asura_Any_Type &xOutputValue, const Asura_Any_Type &xAdditionalData) const
{
    for (unsigned int u = 0; u < m_uNumInputs; u++) {
        if (m_puInputHashIDs[u] == uProperty) {
            xOutputValue = m_pbInputStates[u];
            return true;
        }
    }
    if (uProperty == 0x4D04EFF1) {
        if (m_pxFlowGraph != NULL) {
            Asura_Blackboard_Fetcher xBBFetcher(*m_pxFlowGraph);
            xOutputValue = xBBFetcher;
            return true;
        } else {
            return false;
        }
    }
    return Asura_Entity::GetProperty(uProperty, xOutputValue, xAdditionalData);
}

// match: 0x00E9B7A0
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target Asura_ServerEntity_FlowGraphBlock.obj has no .rtc contributions)
bool Asura_ServerEntity_FlowGraphBlock::SetProperty(const unsigned int uProperty, const Asura_Any_Type &xValueToSet, const Asura_Any_Type &xAdditionalData)
{
    for (unsigned int u = 0; u < m_uNumInputs; u++) {
        if (m_puInputHashIDs[u] == uProperty) {
            return xValueToSet.CopyTo<bool>(m_pbInputStates[u]);
        }
    }
    return Asura_Entity::SetProperty(uProperty, xValueToSet, xAdditionalData);
}

// match: 0x00E9B860
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target Asura_ServerEntity_FlowGraphBlock.obj has no .rtc contributions)
void Asura_ServerEntity_FlowGraphBlock::EnumerateProperties(Asura_Ent_Prop_Enumerator &xEnumerator) const
{
    Asura_Entity::EnumerateProperties(xEnumerator);
    for (unsigned int u = 0; u < m_uNumInputs; u++) {
        xEnumerator.Enumerate(m_puInputHashIDs[u], false, 3, 3, m_pxInputNames[u], "Input");
    }
}

// match: 0x00E9B990
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target Asura_ServerEntity_FlowGraphBlock.obj has no .rtc contributions)
Asura_Entity *Asura_ServerEntity_FlowGraphBlock::Create(const unsigned int uGuid)
{
    return new Asura_ServerEntity_FlowGraphBlock(AsuraEntityClass_FlowGraphBlock, uGuid);
}

// match: 0x00E9BA40
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target Asura_ServerEntity_FlowGraphBlock.obj has no .rtc contributions)
void Asura_ServerEntity_FlowGraphBlock::OnTrigger()
{
    if (m_pxFlowGraph != NULL) {
        if (m_pxFlowGraph->IsPaused()) {
            m_pxFlowGraph->Resume();
            return;
        }
        m_pxFlowGraph->Execute();
    }
}

// match: 0x00E9BAD0
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target Asura_ServerEntity_FlowGraphBlock.obj has no .rtc contributions)
void Asura_ServerEntity_FlowGraphBlock::OnUnTrigger()
{
    if (m_pxFlowGraph != NULL) {
        if (m_pxFlowGraph->IsExecuting()) {
            m_pxFlowGraph->Stop();
        }
    }
}

// match: 0x00E9BB50
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target Asura_ServerEntity_FlowGraphBlock.obj has no .rtc contributions)
bool Asura_ServerEntity_FlowGraphBlock::IsTriggered()
{
    return m_pxFlowGraph != NULL && m_pxFlowGraph->IsExecuting();
}
