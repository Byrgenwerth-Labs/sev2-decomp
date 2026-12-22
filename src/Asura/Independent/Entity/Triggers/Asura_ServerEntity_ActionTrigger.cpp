#include "Entity/Triggers/Asura_ServerEntity_ActionTrigger.h"
#include "Core/Asura_HashedList.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Network/Asura_Network.h"
#include "Network/Asura_Message.h"

























// data: 0x01BA35C0
Asura_Hashed_List<Asura_ServerEntity_ActionTrigger> Asura_ServerEntity_ActionTrigger::s_xList(4);
// match: 0x00E762C0
Asura_ServerEntity_ActionTrigger::Asura_ServerEntity_ActionTrigger(unsigned short usClassification, bool bActive)
    : Asura_ServerEntity_Trigger(usClassification, bActive)
    , m_uActionHash(0u)
    , m_bTriggerOnce(true)
    , m_bShouldTrigger(false)
{
    s_xList.AddToList(this, true);
}
// match: 0x00E76490
Asura_ServerEntity_ActionTrigger::Asura_ServerEntity_ActionTrigger(unsigned short usClassification, unsigned int uGuid)
    : Asura_ServerEntity_Trigger(usClassification, uGuid)
    , m_uActionHash(0u)
    , m_bTriggerOnce(true)
    , m_bShouldTrigger(false)
{
    s_xList.AddToList(this, true);
}
// match: 0x00E76530
Asura_ServerEntity_ActionTrigger::~Asura_ServerEntity_ActionTrigger()
{
    s_xList.RemoveFromList(this);
}

// match: 0x00E765A0
Asura_Entity *Asura_ServerEntity_ActionTrigger::Create(unsigned int uGuid)
{
    return new Asura_ServerEntity_ActionTrigger(97, uGuid);
}
// match: 0x00E76650
void Asura_ServerEntity_ActionTrigger::CreateFromChunkStream(unsigned int uGuid, Asura_Chunk_Stream &xStream)
{
    Asura_ServerEntity_ActionTrigger *pxEntity = new Asura_ServerEntity_ActionTrigger(97, uGuid);
    if (pxEntity != NULL) {

        pxEntity->ReadFromChunkStream(xStream);
    }
}
// match: 0x00E76720
void Asura_ServerEntity_ActionTrigger::TriggerAction(unsigned int uActionHash)
{
    if (Asura_Network::IsServer()) {

        for (Asura_Hashed_List_It<Asura_ServerEntity_ActionTrigger> xIt(GetList(), true); !xIt.Done(); xIt.Next()) {

            Asura_ServerEntity_ActionTrigger *pxCurrent = xIt.GetCurrent();
            if (pxCurrent != NULL && pxCurrent->IsActive() && pxCurrent->m_uActionHash == uActionHash) {

                pxCurrent->m_bShouldTrigger = true;
            }
        }
    }
    else {

        Asura_Message *pxMessage = Asura_Network::CreateMessage(214, sizeof(unsigned int), 0, NULL);
        if (pxMessage != NULL) {

            if (pxMessage->GetData() != NULL) {

                *static_cast<unsigned int *>(pxMessage->GetData()) = uActionHash;
            }
            pxMessage->SetToGuid(0u);
            pxMessage->SetFromGuid(999u);
            Asura_Network::Send(pxMessage, true, true);
        }
    }
}
// match: 0x00E768E0
bool Asura_ServerEntity_ActionTrigger::ShouldTrigger()
{
    return m_bShouldTrigger;
}
// match: 0x00E76920
void Asura_ServerEntity_ActionTrigger::OnTrigger()
{
    m_bShouldTrigger = false;
    Asura_ServerEntity_Trigger::OnTrigger();
    if (m_bTriggerOnce) {


        SetEntityActive(false);
    }
}

// match: 0x00E769A0
void Asura_ServerEntity_ActionTrigger::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    Asura_ServerEntity_Trigger::WriteToChunkStream(xStream);

    xStream << m_uActionHash;
    xStream << m_bTriggerOnce;
}
// match: 0x00E76A30
void Asura_ServerEntity_ActionTrigger::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_Chunk_Stream_ReadHelper<uCURRENT_CHUNK_VERSION> xHelper(xStream);
    if (!xHelper.ReadAndCheckVersion(uMIN_SUPPORTED_CHUNK_VERSION)) {

        return;
    }

    Asura_ServerEntity_Trigger::ReadFromChunkStream(xStream);

    xHelper.Read(0u, m_uActionHash);
    xHelper.Read(0u, m_bTriggerOnce);
}
