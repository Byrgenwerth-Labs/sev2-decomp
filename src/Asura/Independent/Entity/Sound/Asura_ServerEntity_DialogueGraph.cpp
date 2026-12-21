#include "Entity/Sound/Asura_ServerEntity_DialogueGraph.h"
#include "Sound/Asura_Dialogue_FlowGraph.h"
#include "Core/Asura_HashedList.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Entity/Asura_Entity_Classification.h"
#include "Core/Asura_Any_Type.h"
#include "Network/Asura_Message.h"
#include "Blackboard/Asura_Blackboard_System.h"
#include "Blackboard/Asura_Blackboard.h"
















// data: 0x01BA3470
Asura_Hashed_List<Asura_ServerEntity_DialogueGraph> Asura_ServerEntity_DialogueGraph::s_xList(5, false);

// match: 0x00E64D40
// Asura_ServerEntity_DialogueGraph::Asura_ServerEntity_DialogueGraph
Asura_ServerEntity_DialogueGraph::Asura_ServerEntity_DialogueGraph(unsigned short usClassification)
    : Asura_ServerEntity_Activatable(usClassification, true)
{
    Constructor();
}
// match: 0x00E64E30
// Asura_ServerEntity_DialogueGraph::Asura_ServerEntity_DialogueGraph
Asura_ServerEntity_DialogueGraph::Asura_ServerEntity_DialogueGraph(unsigned short usClassification, unsigned int uGuid) : Asura_ServerEntity_Activatable(usClassification, uGuid)
{
    Constructor();
}
// match: 0x00E64EB0
Asura_ServerEntity_DialogueGraph::~Asura_ServerEntity_DialogueGraph()
{
    s_xList.RemoveFromList(this);
    delete m_pxFlowGraph;
}
// match: 0x00E64F80
void Asura_ServerEntity_DialogueGraph::Constructor()
{
    m_pxFlowGraph = new Asura_Dialogue_FlowGraph;
    if (m_pxFlowGraph != NULL) {

        m_pxFlowGraph->SetOwnerGuid(GetGuid());
    }

    s_xList.AddToList(this, true);
}
// match: 0x00E65070
Asura_Entity *Asura_ServerEntity_DialogueGraph::Create(unsigned int uGuid)
{
    return new Asura_ServerEntity_DialogueGraph(AsuraEntityClass_DialogueGraph, uGuid);
}

// match: 0x00E65120
void Asura_ServerEntity_DialogueGraph::CreateFromChunkStream(unsigned int uGuid, Asura_Chunk_Stream &xStream)
{
    Asura_ServerEntity_DialogueGraph *pxEntity = new Asura_ServerEntity_DialogueGraph(AsuraEntityClass_DialogueGraph, uGuid);
    if (pxEntity != NULL) {

        pxEntity->ReadFromChunkStream(xStream);
    }
}
// match: 0x00E651F0
bool Asura_ServerEntity_DialogueGraph::IsExecuting() const
{
    return m_pxFlowGraph != NULL && m_pxFlowGraph->IsExecuting();
}
// match: 0x00E65280
bool Asura_ServerEntity_DialogueGraph::IsPaused() const
{
    return m_pxFlowGraph != NULL && m_pxFlowGraph->IsPaused();
}
// match: 0x00E65310
bool Asura_ServerEntity_DialogueGraph::IsFinished() const
{
    return m_pxFlowGraph != NULL && m_pxFlowGraph->IsFinished();
}
// match: 0x00E653A0
void Asura_ServerEntity_DialogueGraph::Update()
{
    if (m_pxFlowGraph != NULL) {

        m_pxFlowGraph->Update();
    }

    Asura_Entity::Update();
}



// match: 0x00E65410
bool Asura_ServerEntity_DialogueGraph::GetProperty(const unsigned int uProperty, Asura_Any_Type &xOutputValue, const Asura_Any_Type &xAdditionalData) const
{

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

// match: 0x00E65510
void Asura_ServerEntity_DialogueGraph::OnTrigger()
{
    if (m_pxFlowGraph != NULL) {

        if (m_pxFlowGraph->IsPaused()) {

            m_pxFlowGraph->Resume();

            return;
        }
        m_pxFlowGraph->Execute();
    }


}

// match: 0x00E655A0
void Asura_ServerEntity_DialogueGraph::OnUnTrigger()
{
    if (m_pxFlowGraph != NULL) {

        if (m_pxFlowGraph->IsExecuting()) {

            m_pxFlowGraph->Stop();
        }
    }
}

// match: 0x00E65620
bool Asura_ServerEntity_DialogueGraph::IsTriggered()
{
    if (m_pxFlowGraph != NULL) {


        return m_pxFlowGraph->IsExecuting();
    }
    return false;
}

// match: 0x00E65690
void Asura_ServerEntity_DialogueGraph::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    Asura_ServerEntity_Activatable::WriteToChunkStream(xStream);

    xStream << iCHUNK_VERSION;

    ASURA_ASSERT(m_pxFlowGraph, "No flowgraph in dialogue graph entity");
    if (m_pxFlowGraph != NULL) {

        m_pxFlowGraph->WriteToChunkStream(xStream);
    }
}

// match: 0x00E65790
void Asura_ServerEntity_DialogueGraph::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_ServerEntity_Activatable::ReadFromChunkStream(xStream);

    int iVersion;
    xStream >> iVersion;

    if (iVersion != iCHUNK_VERSION) {

        ASURA_ASSERT(false, "Read wrong chunk version from dialogue graph entity");
        return;
    }

    delete m_pxFlowGraph;
    m_pxFlowGraph = new Asura_Dialogue_FlowGraph;
    if (m_pxFlowGraph != NULL) {

        m_pxFlowGraph->SetOwnerGuid(GetGuid());

        m_pxFlowGraph->ReadFromChunkStream(xStream);
    }
}

// match: 0x00E659C0
bool Asura_ServerEntity_DialogueGraph::HandleMessage(const Asura_Message *pxMessage)
{
    if (m_pxFlowGraph != NULL) {

        if (m_pxFlowGraph->HandleMessage(pxMessage)) {

            return true;
        }

        switch (pxMessage->GetMsgID()) {

        case ASURA_MSG_FLOWGRAPH_PAUSE:

            if (m_pxFlowGraph->IsExecuting()) {

                m_pxFlowGraph->Pause();
            }
            return true;
        }
    }


    return Asura_ServerEntity_Activatable::HandleMessage(pxMessage);
}
