#include "Entity/Triggers/Asura_ClientEntity_Trigger.h"
#include "Entity/ASURA_ENTITY_EVENT.h"
#include "Entity/Asura_Entity_StaticMessageBlock.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"

static const int ASURA_CLIENTENTITY_TRIGGER_VERSION_NUMBER = 6;











// match: 0x00E74730
Asura_ClientEntity_Trigger::Asura_ClientEntity_Trigger(unsigned short usClassification, unsigned int uGuid)
    : Asura_Entity(usClassification, uGuid), Asura_ClientEntity_Activatable(usClassification, uGuid), m_iNumberOfEvents(0), m_pxEvents(NULL)
{
    Asura_Entity_Client::AddToUpdateableClientList(this);
}


// match: 0x00E74910
void Asura_ClientEntity_Trigger::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_Entity_Server::SkippedServerData xSkippedData;
    xSkippedData.SetReadEvents(true);
    Asura_ClientEntity_Activatable::ReadFromChunkStream(xStream, &xSkippedData);
    xSkippedData.TakeOwnershipOfEvents(m_iNumberOfEvents, m_pxEvents);
    int iVersion;
    xStream >> iVersion;




    ASURA_ASSERT(iVersion >= 4 && iVersion <= ASURA_CLIENTENTITY_TRIGGER_VERSION_NUMBER, "FATAL ERROR: unknown version number for Asura_ClientEntity_Trigger");
    if (iVersion < 6) {
        for (int i = 0; i < 5; i++) {
            Asura_Entity_StaticMessageBlock::SkipInChunkStream(xStream, iVersion < 5);
        }
    }
    xStream.Skip4BytePadding();
}










// match: 0x00E74B90
void Asura_ClientEntity_Trigger::ReadFromClientCreateStream(Asura_Chunk_Stream &xStream)
{
    xStream >> m_iNumberOfEvents;
    if (m_iNumberOfEvents != 0) {
        if (m_pxEvents != NULL) {
            delete[] m_pxEvents;
        }



        m_pxEvents = new Asura_EventAndMessage[m_iNumberOfEvents];
        for (int i = 0; i < m_iNumberOfEvents; i++) {
            xStream >> m_pxEvents[i].m_usEventID;
            m_pxEvents[i].m_xMessageBlock.ReadFromChunkStream(xStream, false);
        }
    }
}

// match: 0x00E74D40
Asura_ClientEntity_Trigger::~Asura_ClientEntity_Trigger()
{
    Asura_Entity_Client::RemoveFromUpdateableClientList(this);
    delete[] m_pxEvents;
}

// match: 0x00E74E10
void Asura_ClientEntity_Trigger::Update()
{
    if (IsDestroyed()) {
        return;
    }
    if (IsActive()) {
        if (ShouldTrigger()) {
            OnTrigger();
        } else if (ShouldUnTrigger()) {
            OnUnTrigger();
        }
    }
}

// match: 0x00E74F30
void Asura_ClientEntity_Trigger::OnActivation()
{
    Asura_ClientEntity_Activatable::OnActivation();
    SendMessages(0);
    Reset();
}

// match: 0x00E74FB0
void Asura_ClientEntity_Trigger::OnDeactivation()
{
    Asura_ClientEntity_Activatable::OnDeactivation();
    SendMessages(1);
}

// match: 0x00E75010
void Asura_ClientEntity_Trigger::OnTrigger()
{
    Asura_ClientEntity_Activatable::OnTrigger();
    SendMessages(2);
}

// match: 0x00E75070
void Asura_ClientEntity_Trigger::OnDestruction()
{
    SendMessages(119);
    Asura_ClientEntity_Activatable::OnDestruction();
}

// match: 0x00E750D0
void Asura_ClientEntity_Trigger::OnUnTrigger()
{
    Asura_ClientEntity_Activatable::OnUnTrigger();
    SendMessages(4);
}

// match: 0x00E75130
void Asura_ClientEntity_Trigger::SendMessages(int iEventID)
{
    if (SendMessagesOnClient()) {
        for (int i = 0; i < m_iNumberOfEvents; i++) {
            if (m_pxEvents[i].m_usEventID == iEventID) {
                m_pxEvents[i].m_xMessageBlock.SendMessages(GetGuid(), 0.0f);
            }
        }
    }
}
