#include "Entity/Triggers/Asura_ServerEntity_CountedTrigger.h"
#include "Entity/StaticMessages/Triggers/Asura_Message_CountedTrigger_MessageHash.h"
#include "Entity/StaticMessages/Triggers/Asura_Message_CountedTrigger_SetCounter.h"
#include "Entity/StaticMessages/Triggers/Asura_Message_CountedTrigger_SetTriggerCount.h"
#include "Entity/StaticMessages/Triggers/Asura_Message_CountedTrigger_AddCounter.h"
#include "Core/Asura_Any_Type.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Entity/Asura_Entity_Property.h"
#include "Network/Asura_Message.h"

static const int ASURA_SERVERENTITY_COUNTEDTRIGGER_VERSION_NUMBER = 3;






































// match: 0x00E7B2D0
void Asura_CountedTrigger_MessageBlock::SetDefaultValues()
{
    m_uHashID = 0u;
    m_iTriggerCount = 1;
    m_usFlags = 0;
    m_bRetriggerable = 1;
    m_bActive = 1;
}

// match: 0x00E7B360
Asura_ServerEntity_CountedTrigger::Asura_ServerEntity_CountedTrigger(unsigned short usClassification, bool bInitiallyActive)
    : Asura_ServerEntity_Trigger(usClassification, bInitiallyActive)
{
    m_iCounter = 0;
    m_uNumberOfMessageBlocks = 0u;
    m_pxMessageBlocks = NULL;
}

// match: 0x00E7B4B0
Asura_ServerEntity_CountedTrigger::Asura_ServerEntity_CountedTrigger(unsigned short usClassification, unsigned int uGuid)
    : Asura_ServerEntity_Trigger(usClassification, uGuid)
{
    m_iCounter = 0;
    m_uNumberOfMessageBlocks = 0u;
    m_pxMessageBlocks = NULL;
}

// match: 0x00E7B550
Asura_ServerEntity_CountedTrigger::~Asura_ServerEntity_CountedTrigger()
{
    delete[] m_pxMessageBlocks;
}

// match: 0x00E7B5D0
bool Asura_ServerEntity_CountedTrigger::IsBaseOrDerivativeOf(unsigned short usClassification) const
{
    return (usClassification == 13) ? true : Asura_Entity::IsBaseOrDerivativeOf(usClassification);
}

// match: 0x00E7B650
bool Asura_ServerEntity_CountedTrigger::GetProperty(const unsigned int uProperty, Asura_Any_Type &xValue, const Asura_Any_Type &xAdditionalData) const
{
    if (uProperty == 0x8B66641A) {
        xValue = m_iCounter;
        return true;
    } else {
        return Asura_ServerEntity_Trigger::GetProperty(uProperty, xValue, xAdditionalData);
    }
}



// match: 0x00E7B6E0
void Asura_ServerEntity_CountedTrigger::EnumerateProperties(Asura_Ent_Prop_Enumerator &xEnumerator) const
{
    Asura_ServerEntity_Trigger::EnumerateProperties(xEnumerator);
    xEnumerator.Enumerate(0x8B66641A, 0, 3u, 1u, "Trigger Counter", "The current trigger counter.");
}






































// match: 0x00E7B7F0
Asura_Entity *Asura_ServerEntity_CountedTrigger::Create(const unsigned int uGuid)
{
    return new Asura_ServerEntity_CountedTrigger(13, uGuid);
}

// match: 0x00E7B8A0
bool Asura_ServerEntity_CountedTrigger::HandleMessage(const Asura_Message *pxMessage)
{
    if (IsDestroyed()) {
        return true;
    }
    if (pxMessage != NULL) {
        switch (pxMessage->GetMsgID()) {
        case 14:
            m_iCounter = 0;
            return true;
        case ASURA_MSG_COUNTEDTRIGGER_ENABLEMESSAGE:
        case ASURA_MSG_COUNTEDTRIGGER_DISABLEMESSAGE:
            {
                const Asura_Message_CountedTrigger_MessageHash *pxMessageData = static_cast<const Asura_Message_CountedTrigger_MessageHash *>(pxMessage->GetData());
                for (unsigned int i = 0u; i < m_uNumberOfMessageBlocks; i++) {
                    if (m_pxMessageBlocks[i].m_uHashID == pxMessageData->GetMessageHash()) {
                        m_pxMessageBlocks[i].m_bActive = (pxMessage->GetMsgID() == ASURA_MSG_COUNTEDTRIGGER_ENABLEMESSAGE) ? 1 : 0;
                        break;
                    }
                }
                return true;
            }
        case ASURA_MSG_COUNTEDTRIGGER_SETTRIGGERCOUNT:
            {
                const Asura_Message_CountedTrigger_SetTriggerCount *pxMessageData = static_cast<const Asura_Message_CountedTrigger_SetTriggerCount *>(pxMessage->GetData());
                for (unsigned int i = 0u; i < m_uNumberOfMessageBlocks; i++) {
                    if (m_pxMessageBlocks[i].m_uHashID == pxMessageData->GetMessageHash()) {
                        SetTriggerCount(i, pxMessageData->GetTriggerCount());
                        break;
                    }
                }
                return true;
            }
        case ASURA_MSG_COUNTEDTRIGGER_SETCOUNTER:
            {
                const Asura_Message_CountedTrigger_SetCounter *pxMessageData = static_cast<const Asura_Message_CountedTrigger_SetCounter *>(pxMessage->GetData());
                int iOldCount = m_iCounter;
                m_iCounter = pxMessageData->GetCounter();
                if (pxMessageData->GetSendMessages()) {
                    if (pxMessageData->GetSendInterveningMessages()) {
                        TriggerMessages(iOldCount, m_iCounter);
                    } else {
                        TriggerMessages(m_iCounter - 1, m_iCounter);
                    }
                }
                return true;
            }
        case ASURA_MSG_COUNTEDTRIGGER_ADDCOUNTER:
            {
                const Asura_Message_CountedTrigger_AddCounter *pxMessageData = static_cast<const Asura_Message_CountedTrigger_AddCounter *>(pxMessage->GetData());
                int iOldCount = m_iCounter;
                m_iCounter += pxMessageData->GetChange();
                if (m_iCounter < 0) {
                    m_iCounter = 0;
                }
                if (pxMessageData->GetSendMessages()) {
                    if (pxMessageData->GetSendInterveningMessages()) {
                        TriggerMessages(iOldCount, m_iCounter);
                    } else {
                        TriggerMessages(m_iCounter - 1, m_iCounter);
                    }
                }
                return true;
            }
        }
    }
    return Asura_ServerEntity_Activatable::HandleMessage(pxMessage);
}

// match: 0x00E7BE70
void Asura_ServerEntity_CountedTrigger::OnTrigger()
{
    m_iCounter++;
    TriggerMessages(m_iCounter - 1, m_iCounter);
}

// match: 0x00E7BEF0
void Asura_ServerEntity_CountedTrigger::OnUnTrigger()
{
    m_iCounter--;
    if (m_iCounter < 0) {
        m_iCounter = 0;
    }
}

// match: 0x00E7BF50
void Asura_ServerEntity_CountedTrigger::TriggerMessages(int iOldCounter, int iNewCounter)
{
    if (!IsActive()) {
        return;
    }
    Asura_CountedTrigger_MessageBlock *pxMessage = m_pxMessageBlocks;
    for (unsigned int i = 0u; i < m_uNumberOfMessageBlocks; i++, pxMessage++) {
        if (!pxMessage->m_bActive) {
            continue;
        }
        if (iNewCounter < iOldCounter) {
            if (pxMessage->m_iTriggerCount >= iOldCounter) {
                continue;
            }
            if (pxMessage->m_iTriggerCount < iNewCounter) {
                continue;
            }
        } else {
            if (pxMessage->m_iTriggerCount <= iOldCounter) {
                continue;
            }
            if (pxMessage->m_iTriggerCount > iNewCounter) {
                continue;
            }
        }
        if (!pxMessage->m_bRetriggerable) {
            pxMessage->m_bActive = 0;
        }
        pxMessage->m_xMessageBlock.SendMessages(GetGuid(), 0.0f);
    }
}
































// match: 0x00E7C0B0
void Asura_ServerEntity_CountedTrigger::SetTriggerCount(unsigned int uOutput, int iTriggerCount)
{
    ASURA_ASSERT(uOutput < m_uNumberOfMessageBlocks, "");
    Asura_CountedTrigger_MessageBlock *pxMessage = &m_pxMessageBlocks[uOutput];
    int iOldTriggerCount = pxMessage->m_iTriggerCount;
    pxMessage->m_iTriggerCount = iTriggerCount;
    if (IsActive() && pxMessage->m_bActive && iTriggerCount <= m_iCounter && m_iCounter < iOldTriggerCount) {
        if (!pxMessage->m_bRetriggerable) {
            pxMessage->m_bActive = 0;
        }
        pxMessage->m_xMessageBlock.SendMessages(GetGuid(), 0.0f);
    }
}























// match: 0x00E7C220
void Asura_ServerEntity_CountedTrigger::CreateFromChunkStream(unsigned int uGuid, Asura_Chunk_Stream &xStream)
{
    Asura_ServerEntity_CountedTrigger *pxEntity = new Asura_ServerEntity_CountedTrigger(13, uGuid);
    if (pxEntity != NULL) {
        pxEntity->ReadFromChunkStream(xStream);
    }
}








// match: 0x00E7C2F0
void Asura_ServerEntity_CountedTrigger::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_ServerEntity_Trigger::ReadFromChunkStream(xStream);
    int iVersion;
    xStream >> iVersion;





    ASURA_ASSERT(iVersion <= ASURA_SERVERENTITY_COUNTEDTRIGGER_VERSION_NUMBER, "unknown counted trigger version number");

    if (iVersion < 2) {




        ASURA_ASSERTF(0, "Version %d of counted trigger no longer supported", iVersion);
    } else {
        xStream >> m_iCounter;
        xStream >> m_uNumberOfMessageBlocks;



        m_pxMessageBlocks = (m_uNumberOfMessageBlocks != 0u) ? new Asura_CountedTrigger_MessageBlock[m_uNumberOfMessageBlocks] : NULL;
        for (unsigned int i = 0u; i < m_uNumberOfMessageBlocks; i++) {
            xStream >> m_pxMessageBlocks[i].m_uHashID;
            xStream >> m_pxMessageBlocks[i].m_iTriggerCount;
            m_pxMessageBlocks[i].m_xMessageBlock.ReadFromChunkStream(xStream, iVersion < 3);
            xStream >> m_pxMessageBlocks[i].m_usFlags;
        }
        int iToolsDataSize;
        xStream >> iToolsDataSize;
        xStream.Skip(iToolsDataSize);
    }
    SetNeverUpdates(true);
}

// match: 0x00E7C6F0
void Asura_ServerEntity_CountedTrigger::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    Asura_ServerEntity_Trigger::WriteToChunkStream(xStream);
    int iVersion = ASURA_SERVERENTITY_COUNTEDTRIGGER_VERSION_NUMBER;
    xStream << iVersion;
    xStream << m_iCounter;
    xStream << m_uNumberOfMessageBlocks;

    for (unsigned int i = 0u; i < m_uNumberOfMessageBlocks; i++) {
        xStream << m_pxMessageBlocks[i].m_uHashID;
        xStream << m_pxMessageBlocks[i].m_iTriggerCount;
        m_pxMessageBlocks[i].m_xMessageBlock.WriteToChunkStream(xStream);
        Asura_WriteToStream_Bitfield_Wrapper<unsigned short> xBitfieldWrapper(m_pxMessageBlocks[i].m_usFlags);
        xBitfieldWrapper.Add(m_pxMessageBlocks[i].m_bActive, 1);
        xBitfieldWrapper.Add(m_pxMessageBlocks[i].m_bRetriggerable, 1);
        xStream << xBitfieldWrapper;
    }
    {
        int iToolsDataSize = 0;
        xStream << iToolsDataSize;
    }
}
