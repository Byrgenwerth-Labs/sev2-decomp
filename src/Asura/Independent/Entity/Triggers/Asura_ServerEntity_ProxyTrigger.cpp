#include "Entity/Triggers/Asura_ServerEntity_ProxyTrigger.h"
#include "Entity/StaticMessages/Triggers/Asura_Message_ProxyTrigger_Target.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Network/Asura_Message.h"
#include "Network/Asura_Network.h"

static const int iASURA_SERVERENTITY_PROXYTRIGGER_VERSION_NUMBER = 2;
































// match: 0x00E85F80
Asura_ServerEntity_ProxyTrigger::Asura_ServerEntity_ProxyTrigger(unsigned short usClassification, unsigned int uGuid)
    : Asura_Entity_Server(usClassification, uGuid)
{
    Initialise();
}





// match: 0x00E86100
Asura_ServerEntity_ProxyTrigger::~Asura_ServerEntity_ProxyTrigger()
{
}



// match: 0x00E86170
void Asura_ServerEntity_ProxyTrigger::Create(unsigned int uGuid, Asura_Chunk_Stream &xStream)
{
    Asura_ServerEntity_ProxyTrigger *pxTrigger = new Asura_ServerEntity_ProxyTrigger(52, uGuid);
    if (pxTrigger != NULL) {
        pxTrigger->ReadFromChunkStream(xStream);
    }
}


// match: 0x00E86240
Asura_Entity *Asura_ServerEntity_ProxyTrigger::Create(unsigned int uGuid)
{
    return new Asura_ServerEntity_ProxyTrigger(52, uGuid);
}

// match: 0x00E862F0
void Asura_ServerEntity_ProxyTrigger::Initialise()
{
    m_iTargetClass = 0;
    m_uProxyFlags = 0u;
    SetNeverUpdateClient();
    SetNeverUpdates(true);
}

// match: 0x00E86370
void Asura_ServerEntity_ProxyTrigger::PostLoadInitialise()
{
    Asura_Entity_Server::PostLoadInitialise();
    if (m_bUseTargetEvents && GetNumEvents()) {
        for (const Asura_ListElt<unsigned int> *pxIt = m_xTargetList.Front(); pxIt != NULL; pxIt = pxIt->Next()) {
            Asura_Entity_Server *pxEntity = Asura_Entity_Server::FindEntity(pxIt->Data(), true);
            if (pxEntity != NULL) {
                pxEntity->AddProxyTriggerGuid(GetGuid());
            }
        }
    }
}


// match: 0x00E86450
void Asura_ServerEntity_ProxyTrigger::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    int iVersion;
    xStream >> iVersion;
    ASURA_ASSERTF(iVersion <= iASURA_SERVERENTITY_PROXYTRIGGER_VERSION_NUMBER, "Unknown chunk version %d for proxy trigger", iVersion);
    if (iVersion >= 1) {
        Asura_Entity_Server::ReadFromChunkStream(xStream);
    }
    xStream >> m_uProxyFlags;
    xStream >> m_iTargetClass;
    unsigned int uNumTargets;
    xStream >> uNumTargets;
    for (unsigned int i = 0u; i < uNumTargets; i++) {
        unsigned int uGuid;
        xStream >> uGuid;
        m_xTargetList.Push_Back(uGuid);
    }
    if (iVersion < 2) {
        SetStatusFromLoad(Asura_Entity::Status(m_uProxyFlags != 0, false));
        m_uProxyFlags = 0u;
    }
}

// match: 0x00E86660
void Asura_ServerEntity_ProxyTrigger::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << iASURA_SERVERENTITY_PROXYTRIGGER_VERSION_NUMBER;
    Asura_Entity_Server::WriteToChunkStream(xStream);
    Asura_WriteToStream_Bitfield_Wrapper<unsigned int> xFlagsBitfield(m_uProxyFlags);
    xFlagsBitfield.Add(m_bUseTargetEvents, 1u);
    xStream << xFlagsBitfield;
    xStream << m_iTargetClass;
    xStream << m_xTargetList.Size();
    for (const Asura_ListElt<unsigned int> *pxIt = m_xTargetList.Front(); pxIt != NULL; pxIt = pxIt->Next()) {
        xStream << pxIt->Data();
    }
}




















// match: 0x00E867B0
bool Asura_ServerEntity_ProxyTrigger::HandleMessage(const Asura_Message *pxMessage)
{
    if (IsDestroyed())
        return true;
    if (pxMessage != NULL) {
        int iMessageType = pxMessage->GetMsgID();
        switch (iMessageType) {
        case 52:
            SetEntityActive(true);
            return true;
        case 53:
            SetEntityActive(false);
            return false;
        case 54:
        case 55:
        case 56: {
            const Asura_Message_ProxyTrigger_Target *pxMessageData = static_cast<const Asura_Message_ProxyTrigger_Target *>(pxMessage->GetData());
            unsigned int uGuid = pxMessageData->GetTargetGuid();
            if (iMessageType == 55) {
                Asura_ListElt<unsigned int> *pxElem = m_xTargetList.Find(uGuid);
                if (pxElem != NULL)
                    m_xTargetList.Remove(pxElem);
                if (m_bUseTargetEvents && GetNumEvents()) {
                    Asura_Entity_Server *pxEntity = Asura_Entity_Server::FindEntity(uGuid, true);
                    if (pxEntity != NULL)
                        pxEntity->RemoveProxyTriggerGuid(GetGuid());
                }
            } else {
                if (iMessageType == 56) {
                    if (m_bUseTargetEvents && GetNumEvents()) {
                        for (const Asura_ListElt<unsigned int> *pxIt = m_xTargetList.Front(); pxIt != NULL; pxIt = pxIt->Next()) {
                            Asura_Entity_Server *pxEntity = Asura_Entity_Server::FindEntity(pxIt->Data(), true);
                            if (pxEntity != NULL) {
                                pxEntity->RemoveProxyTriggerGuid(GetGuid());
                            }
                        }
                    }
                    m_xTargetList.Clear();
                }
                if (uGuid != 999u) {
                    if (!m_xTargetList.Find(uGuid)) {
                        Asura_Entity_Server *pxEntity = Asura_Entity_Server::FindEntity(uGuid, true);
                        if (pxEntity != NULL) {
                            if (pxEntity->GetClassification() == m_iTargetClass || m_iTargetClass == 0) {
                                m_xTargetList.Push_Back(uGuid);
                                if (m_bUseTargetEvents && GetNumEvents()) {
                                    pxEntity->AddProxyTriggerGuid(GetGuid());
                                }
                            } else {



























                                ASURA_ASSERTF(0, "Target guid '%d' that is being added to proxy '%d' is of the wrong type", uGuid, GetGuid());
                            }
                        }
                    }
                }
            }
            return true;
        }
        default: {
            if (IsEntityActive()) {
                for (const Asura_ListElt<unsigned int> *pxIt = m_xTargetList.Front(); pxIt != NULL; pxIt = pxIt->Next()) {
                    ForwardMessage(pxMessage, pxIt->Data());
                }
                SetSentBaseEventMessage(true);
            }
            return true;
        }
        }
    }
    return false;
}

// match: 0x00E86C90
void Asura_ServerEntity_ProxyTrigger::ForwardMessage(const Asura_Message *pxMessage, unsigned int uToGuid)
{
    Asura_Network::Forward(pxMessage, uToGuid, GetGuid(), false, true);
}

// match: 0x00E86D00
void Asura_ServerEntity_ProxyTrigger::OnEntityActivateMessage()
{
    if (m_bUseTargetEvents) {
        SetSentBaseEventMessage(true);
    } else {
        Asura_Entity_Server::OnEntityActivateMessage();
    }
}

// match: 0x00E86D70
void Asura_ServerEntity_ProxyTrigger::OnEntityDeactivateMessage()
{
    if (m_bUseTargetEvents) {
        SetSentBaseEventMessage(true);
    } else {
        Asura_Entity_Server::OnEntityDeactivateMessage();
    }
}
