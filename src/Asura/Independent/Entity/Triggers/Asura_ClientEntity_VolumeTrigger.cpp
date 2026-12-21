#include "Entity/Triggers/Asura_ClientEntity_VolumeTrigger.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Network/Asura_Message.h"
#include "Entity/Asura_Entity_Classification.h"
#include "Volume/Asura_Volume.h"
#include "Core/Asura_Timers.h"















// match: 0x00E753A0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
Asura_ClientEntity_VolumeTrigger::Asura_ClientEntity_VolumeTrigger(unsigned short usClassification, unsigned int uGuid)
    : Asura_Entity(usClassification, uGuid)
    , Asura_ClientEntity_Trigger(usClassification, uGuid)
{
    m_uFlags = 0;
    m_uSpecificGuid = 999;
    m_bTriggersOnClient = 0;
    m_pxVolumeGroup = new Asura_VolumeGroup;
    m_fUntriggerDelay = -1.0f;
    m_fNextUntriggerTime = LargeFloat;
}
// match: 0x00E755F0
Asura_ClientEntity_VolumeTrigger::~Asura_ClientEntity_VolumeTrigger()
{
    if (m_pxVolumeGroup != NULL) {
        delete m_pxVolumeGroup;
    }
}


// match: 0x00E75700
Asura_Entity *Asura_ClientEntity_VolumeTrigger::CreateFromCreateMessage(const Asura_Message *pxMessage)
{
    ASURA_ASSERT(pxMessage, "No message to create from!");
    if (pxMessage == NULL) {
        return NULL;
    }

    ASURA_ASSERT(pxMessage->GetMsgID() == ASURA_MSG_CLIENTCREATE, "can only create from create message");
    if (pxMessage->GetMsgID() != ASURA_MSG_CLIENTCREATE) {
        return NULL;
    }

    Asura_ClientEntity_VolumeTrigger *pxTrigger = new Asura_ClientEntity_VolumeTrigger(AsuraEntityClass_VolumeTrigger, pxMessage->GetFromGuid());
    if (pxTrigger != NULL) {
        pxTrigger->HandleMessage(pxMessage);
    }

    return pxTrigger;
}



// match: 0x00E75930
bool Asura_ClientEntity_VolumeTrigger::HandleMessage(const Asura_Message *pxMessage)
{
    switch (pxMessage->GetMsgID()) {
    case ASURA_MSG_CLIENTCREATE:
    {
        Asura_Chunk_Memory_Stream xStream(pxMessage->GetDataSize(), pxMessage->GetData());
        ReadFromClientCreateStream(xStream);



        const int iBytesRemaining = xStream.GetMemorySize() - xStream.GetPosition();
        ASURA_ASSERTF(!iBytesRemaining, "Failed to read all data in client creation chunk for entity %d, %d bytes unread, this is bad, call a coder", GetGuid(), iBytesRemaining);
        return true;
    }
    }

    return Asura_ClientEntity_Activatable::HandleMessage(pxMessage);
}

// match: 0x00E75B10
bool Asura_ClientEntity_VolumeTrigger::ShouldTrigger()
{
    if (m_bHasAlreadyTriggered) {
        return false;
    }
    if (IsVolumeOccupied() != (m_bTriggerOnNotOccupied ? true : false)) {
        m_bHasAlreadyTriggered = 1;
        if (m_fUntriggerDelay >= 0.0f) {
            m_fNextUntriggerTime = Asura_Timers::GetServerAbsoluteTime() + m_fUntriggerDelay;
        } else {
            m_fNextUntriggerTime = LargeFloat;
        }
        return true;
    }
    return false;
}

// match: 0x00E75C00
bool Asura_ClientEntity_VolumeTrigger::ShouldUnTrigger()
{
    if (!m_bHasAlreadyTriggered) {
        return false;
    }
    if (IsVolumeOccupied() == (m_bTriggerOnNotOccupied ? true : false)) {
        m_bHasAlreadyTriggered = 0;
        return true;
    }
    if (Asura_Timers::GetServerAbsoluteTime() > m_fNextUntriggerTime) {
        m_bHasAlreadyTriggered = 0;
        return true;
    }
    return false;
}

// match: 0x00E75CE0
bool Asura_ClientEntity_VolumeTrigger::IsVolumeOccupied()
{
    return false;
}

// match: 0x00E75D20
void Asura_ClientEntity_VolumeTrigger::OnUnTrigger()
{
    Asura_ClientEntity_Trigger::OnUnTrigger();
    if (m_bTriggerOnce) {
        OnDeactivation();
    }
}

// match: 0x00E75DA0
void Asura_ClientEntity_VolumeTrigger::ReadFromClientCreateStream(Asura_Chunk_Stream &xStream)
{
    Asura_ClientEntity_Trigger::ReadFromClientCreateStream(xStream);
    Asura_ReadFromStream_Bitfield_Wrapper<unsigned int> xFlagsBitfield(m_uFlags);
    xStream >> xFlagsBitfield;
    xStream >> m_uSpecificGuid;
    xStream >> m_fUntriggerDelay;
    m_pxVolumeGroup->ReadFromChunkStream(xStream);
}












// match: 0x00E75EA0
void Asura_ClientEntity_VolumeTrigger::Update()
{
    ASURA_ASSERT(m_bTriggersOnClient, "Why does this exist if it doesnt trigger on client?");
    if (!m_bTriggersOnClient) {
        return;
    }
    Asura_ClientEntity_Trigger::Update();
    if (m_bHasAlreadyTriggered && !IsActive()) {
        m_bHasAlreadyTriggered = 0;
        OnUnTrigger();
    }
}

// match: 0x00E75FD0
void Asura_ClientEntity_VolumeTrigger::RenderDebugInfo()
{
    Asura_Entity::RenderDebugInfo();
    if (m_pxVolumeGroup != NULL) {
        for (unsigned int u = 0; u < m_pxVolumeGroup->GetNumberOfVolumes(); u++) {
            Asura_Volume *pxVolume = m_pxVolumeGroup->GetVolume(u);
            if (pxVolume != NULL) {
                pxVolume->DebugRender(IsVolumeOccupied() ? 0xFF0000FF : 0xFF00FF00);
            }
        }
    }
}
