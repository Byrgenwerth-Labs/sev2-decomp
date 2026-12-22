#include "Entity/Triggers/Asura_ServerEntity_TimelineTrigger.h"
#include "Entity/StaticMessages/Triggers/Asura_Message_SetTimer.h"
#include "Entity/StaticMessages/Triggers/Asura_Message_TimelineTrigger.h"
#include "Entity/StaticMessages/Triggers/Asura_Message_TimelineTrigger_AddTime.h"
#include "Entity/StaticMessages/Triggers/Asura_Message_TimelineTrigger_AddToTriggerTime.h"
#include "Entity/StaticMessages/Triggers/Asura_Message_TimelineTrigger_SetTriggerTime.h"
#include "Core/Asura_HashedList.h"
#include "Core/Asura_Timers.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Network/Asura_Message.h"



































// match: 0x00E8C700
void Asura_TimelineTrigger_MessageBlock::SetDefaultValues()
{
    m_uHashID = 0u;
    m_fTime = 0.0f;
    m_usFlags = 0;
    m_bActive = 1;
}

// data: 0x01BA457C
Asura_Hashed_List<Asura_ServerEntity_TimelineTrigger> Asura_ServerEntity_TimelineTrigger::s_xList(1);

// match: 0x00E8C780
Asura_ServerEntity_TimelineTrigger::Asura_ServerEntity_TimelineTrigger(unsigned short usClassification)
    : Asura_ServerEntity_Activatable(usClassification, true)
    , m_uNumberOfMessageBlocks(0u)
    , m_pxMessageBlocks(NULL)
{
    m_fTimer = 0.0f;
    m_uTimelineTriggerFlags = 0u;
    m_fMaxTriggerTime = -1.0f;
    s_xList.AddToList(this, true);
}

// match: 0x00E8C8C0
Asura_ServerEntity_TimelineTrigger::Asura_ServerEntity_TimelineTrigger(unsigned short usClassification, const unsigned int uGuid)
    : Asura_ServerEntity_Activatable(usClassification, uGuid)
    , m_uNumberOfMessageBlocks(0u)
    , m_pxMessageBlocks(NULL)
{
    m_fTimer = 0.0f;
    m_uTimelineTriggerFlags = 0u;
    m_fMaxTriggerTime = -1.0f;
    s_xList.AddToList(this, true);
}











// match: 0x00E8C990
Asura_Entity *Asura_ServerEntity_TimelineTrigger::Create(const unsigned int uGuid)
{
    return new Asura_ServerEntity_TimelineTrigger(42, uGuid);
}

// match: 0x00E8CA40
Asura_ServerEntity_TimelineTrigger::~Asura_ServerEntity_TimelineTrigger()
{
    s_xList.RemoveFromList(this);
    delete[] m_pxMessageBlocks;
}











// match: 0x00E8CAD0
void Asura_ServerEntity_TimelineTrigger::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    int iVersion = xStream.PeekInt();
    if (iVersion < 1000) {
        Asura_ServerEntity_Activatable::ReadFromChunkStream(xStream);
        xStream >> iVersion;
    } else {
        xStream >> iVersion;
        Asura_ServerEntity_Activatable::ReadFromChunkStream(xStream);
    }
    if (iVersion == 1001 || iVersion == 1000 || iVersion == 1 || iVersion == 0) {
        xStream >> m_fTimer;
        xStream >> m_uNumberOfMessageBlocks;
        m_pxMessageBlocks = NULL;
        if (m_uNumberOfMessageBlocks != 0u) {








            m_pxMessageBlocks = new Asura_TimelineTrigger_MessageBlock[m_uNumberOfMessageBlocks];
            for (unsigned int i = 0u; i < m_uNumberOfMessageBlocks; i++) {
                xStream >> m_pxMessageBlocks[i].m_uHashID;
                xStream >> m_pxMessageBlocks[i].m_fTime;
                m_pxMessageBlocks[i].m_xMessageBlock.ReadFromChunkStream(xStream, iVersion < 1001);
                xStream >> m_pxMessageBlocks[i].m_usFlags;
            }
        }
        InvalidateMaxTriggerTime();
        if (iVersion >= 1) {
            xStream >> m_uTimelineTriggerFlags;
        } else {
            m_uTimelineTriggerFlags = 0u;
        }
        int iToolsDataSize;
        xStream >> iToolsDataSize;
        xStream.Skip(iToolsDataSize);
    } else {































        ASURA_ASSERTF(false, "Asura_ServerEntity_TimelineTrigger::ReadFromChunkStream - unhandled chunk version (%d)", iVersion);
    }
}

// match: 0x00E8CF40
void Asura_ServerEntity_TimelineTrigger::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << static_cast<int>(CURRENT_CHUNK_VERSION);
    Asura_ServerEntity_Activatable::WriteToChunkStream(xStream);
    xStream << m_fTimer;
    xStream << m_uNumberOfMessageBlocks;
    for (unsigned int i = 0u; i < m_uNumberOfMessageBlocks; i++) {
        xStream << m_pxMessageBlocks[i].m_uHashID;
        xStream << m_pxMessageBlocks[i].m_fTime;
        m_pxMessageBlocks[i].m_xMessageBlock.WriteToChunkStream(xStream);
        Asura_WriteToStream_Bitfield_Wrapper<unsigned short> xFlagsBitfield(m_pxMessageBlocks[i].m_usFlags);
        xFlagsBitfield.Add(m_pxMessageBlocks[i].m_bActive, 1u);
        xFlagsBitfield.Add(m_pxMessageBlocks[i].m_usSpareBits, 15u);
        xStream << xFlagsBitfield;
    }
    xStream << m_uTimelineTriggerFlags;
    xStream << 0;
}

// match: 0x00E8D150
void Asura_ServerEntity_TimelineTrigger::Update()
{
    if (IsActive() && m_uNumberOfMessageBlocks != 0u) {
        if (!IsPaused()) {
            SetTimer(m_fTimer + Asura_Timers::GetGameTimeSlice());
        }
    }
    Asura_Entity::Update();
}

// match: 0x00E8D240
void Asura_ServerEntity_TimelineTrigger::SetTimer(float fTimer)
{
    float fOldTime = m_fTimer;
    m_fTimer = fTimer;
    if (IsActive()) {
        if (!IsPaused() && m_uNumberOfMessageBlocks != 0u && fTimer > fOldTime) {
            if (!IsLooped()) {
                if (m_fTimer > GetMaxTriggerTime()) {
                    SetEntityActive(false);
                }
            }
            TriggerMessages(fOldTime, m_fTimer);

            float fMaxTriggerTime = GetMaxTriggerTime();
            if (IsLooped()) {
                if (IsActive() && m_fTimer > fMaxTriggerTime) {
                    if (fMaxTriggerTime > 0.0f) {
                        m_fTimer = Asura_Maths::FloatMod(m_fTimer, fMaxTriggerTime);
                        TriggerMessages(0.0f, m_fTimer);
                    } else {
                        m_fTimer = 0.0f;
                    }
                }
            }
        }
    }
}

// match: 0x00E8D590
void Asura_ServerEntity_TimelineTrigger::TriggerMessages(float fStartTime, float fEndTime)
{
    Asura_TimelineTrigger_MessageBlock *pxMessage = m_pxMessageBlocks;
    for (unsigned int i = 0u; i < m_uNumberOfMessageBlocks; i++, pxMessage++) {
        if (pxMessage->m_fTime < fStartTime) {
            continue;
        }
        if (pxMessage->m_fTime < fEndTime && pxMessage->m_bActive) {
            pxMessage->m_xMessageBlock.SendMessages(GetGuid(), 0.0f);
        }
    }
}

// match: 0x00E8D680
float Asura_ServerEntity_TimelineTrigger::GetMaxTriggerTime() const
{
    if (m_fMaxTriggerTime < 0.0f) {
        m_fMaxTriggerTime = 0.0f;
        const Asura_TimelineTrigger_MessageBlock *pxMessage = m_pxMessageBlocks;
        for (unsigned int i = 0u; i < m_uNumberOfMessageBlocks; i++, pxMessage++) {
            m_fMaxTriggerTime = Asura_Maths::Max(m_fMaxTriggerTime, pxMessage->m_fTime);
        }
    }
    return m_fMaxTriggerTime;
}

















































// match: 0x00E8D760
void Asura_ServerEntity_TimelineTrigger::SetTriggerTime(unsigned int uOutput, float fTime)
{
    ASURA_ASSERT(uOutput < m_uNumberOfMessageBlocks, "");
    Asura_TimelineTrigger_MessageBlock *pxMessage = &m_pxMessageBlocks[uOutput];
    float fOldTriggerTime = pxMessage->m_fTime;
    pxMessage->m_fTime = fTime;
    InvalidateMaxTriggerTime();
    if (IsActive()) {
        if (!IsPaused() && fTime < m_fTimer && m_fTimer <= fOldTriggerTime && pxMessage->m_bActive) {
            pxMessage->m_xMessageBlock.SendMessages(GetGuid(), 0.0f);
        }
    }
}


// match: 0x00E8D8D0
bool Asura_ServerEntity_TimelineTrigger::HandleMessage(const Asura_Message *pxMessage)
{
    if (pxMessage == NULL) { return false; }


    switch (pxMessage->GetMsgID()) {
    case ASURA_MSG_TIMELINETRIGGER_ENABLEMESSAGE:
    case ASURA_MSG_TIMELINETRIGGER_DISABLEMESSAGE:
        {
            const Asura_Message_TimelineTrigger *pxMessageData = static_cast<const Asura_Message_TimelineTrigger *>(pxMessage->GetData());
            for (unsigned int i = 0u; i < m_uNumberOfMessageBlocks; i++) {
                if (m_pxMessageBlocks[i].m_uHashID == pxMessageData->GetMessageHash()) {
                    m_pxMessageBlocks[i].m_bActive = (pxMessage->GetMsgID() == ASURA_MSG_TIMELINETRIGGER_ENABLEMESSAGE) ? 1 : 0;
                    break;
                }
            }
            return true;
        }
    case ASURA_MSG_SETTIMER:
        {
            const Asura_Message_SetTimer *pxMessageData = static_cast<const Asura_Message_SetTimer *>(pxMessage->GetData());
            SetTimer(pxMessageData->GetTimer());
            return true;
        }
    case ASURA_MSG_TIMELINETRIGGER_SETTRIGGERTIME:
        {
            const Asura_Message_TimelineTrigger_SetTriggerTime *pxMessageData = static_cast<const Asura_Message_TimelineTrigger_SetTriggerTime *>(pxMessage->GetData());
            for (unsigned int i = 0u; i < m_uNumberOfMessageBlocks; i++) {
                if (m_pxMessageBlocks[i].m_uHashID == pxMessageData->GetMessageHash()) {
                    SetTriggerTime(i, pxMessageData->GetTriggerTime());
                    break;
                }
            }
            return true;
        }
    case ASURA_MSG_TIMELINETRIGGER_ADDTOTRIGGERTIME:
        {
            const Asura_Message_TimelineTrigger_AddToTriggerTime *pxMessageData = static_cast<const Asura_Message_TimelineTrigger_AddToTriggerTime *>(pxMessage->GetData());
            for (unsigned int i = 0u; i < m_uNumberOfMessageBlocks; i++) {
                if (m_pxMessageBlocks[i].m_uHashID == pxMessageData->GetMessageHash()) {
                    SetTriggerTime(i, m_pxMessageBlocks[i].m_fTime + pxMessageData->GetTimeDelta());
                    break;
                }
            }
            return true;
        }
    case ASURA_MSG_TIMELINETRIGGER_ADDTIME:
        {
            const Asura_Message_TimelineTrigger_AddTime *pxMessageData = static_cast<const Asura_Message_TimelineTrigger_AddTime *>(pxMessage->GetData());
            SetTimer(m_fTimer + pxMessageData->GetTimeDelta());
            return true;
        }
    case ASURA_MSG_PAUSETIMER:
        m_uTimelineTriggerFlags |= 2u;
        return true;
    case ASURA_MSG_UNPAUSETIMER:
        m_uTimelineTriggerFlags &= ~2u;
        return true;
    case ASURA_MSG_RESET:
        m_fTimer = 0.0f;
        SetEntityActive(true);
        return true;
    default: break;
    }
    return Asura_ServerEntity_Activatable::HandleMessage(pxMessage);
}
// match: 0x00E8DE10
bool Asura_ServerEntity_TimelineTrigger::IsBaseOrDerivativeOf(unsigned short usClassification) const
{
    return (usClassification == 42) ? true : Asura_Entity::IsBaseOrDerivativeOf(usClassification);
}










































































































































// match: 0x00E8DE90
void Asura_ServerEntity_TimelineTrigger::CreateFromChunkStream(const unsigned int uGuid, Asura_Chunk_Stream &xStream)
{
    Asura_ServerEntity_TimelineTrigger *pxTT = new Asura_ServerEntity_TimelineTrigger(42, uGuid);
    if (pxTT != NULL) {
        pxTT->ReadFromChunkStream(xStream);
    }
}
