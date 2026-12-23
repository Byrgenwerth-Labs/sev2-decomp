#include "Entity/Triggers/Asura_ServerEntity_TimeTrigger.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Entity/Asura_Entity_Classification.h"
#include "Network/Asura_Message.h"
#include "Core/Asura_Timers.h"
#include "Rendering/Asura_Render.h"
#include "Entity/StaticMessages/Triggers/Asura_Message_SetTimer.h"
#include "Entity/StaticMessages/Triggers/Asura_Message_TimeTrigger_AddToTriggerTime.h"
#include "Entity/StaticMessages/Triggers/Asura_Message_TimeTrigger_SetTriggerTime.h"
#include "Entity/StaticMessages/Triggers/Asura_Message_TimeTrigger_AddTime.h"






















// match: 0x00E8E890
Asura_ServerEntity_TimeTrigger::Asura_ServerEntity_TimeTrigger(unsigned short usClassification, float time, bool bActive)
    : Asura_ServerEntity_Trigger(usClassification, bActive)
{
    Time = time;
    m_fTimeRemaining = Time;
    m_uTimeTriggerFlags = 0;
}

// match: 0x00E8E9F0
Asura_ServerEntity_TimeTrigger::Asura_ServerEntity_TimeTrigger(unsigned short usClassification, unsigned int uGuid)
    : Asura_ServerEntity_Trigger(usClassification, uGuid)
{
    Time = 0.0f;
    m_fTimeRemaining = 0.0f;
    m_uTimeTriggerFlags = 0;
}

// match: 0x00E8EA90
Asura_Entity *Asura_ServerEntity_TimeTrigger::Create(unsigned int uGuid)
{
    return new Asura_ServerEntity_TimeTrigger(AsuraEntityClass_TimeTrigger, uGuid);
}

// match: 0x00E8EB40
Asura_ServerEntity_TimeTrigger::~Asura_ServerEntity_TimeTrigger()
{
}

// match: 0x00E8EBA0
void Asura_ServerEntity_TimeTrigger::Update()
{
    if (IsActive()) {
        if (!IsPaused()) {
            const bool bPauseDuringCutscenes = (m_uTimeTriggerFlags & 2) ? true : false;
            if (!bPauseDuringCutscenes || !Asura_Render::GetCutsceneHasCameraControl()) {
                m_fTimeRemaining -= Asura_Timers::GetGameTimeSlice();
            }
        }
        m_uTimeTriggerFlags &= 0x7FFFFFFF;
    }
    Asura_ServerEntity_Trigger::Update();
}

// match: 0x00E8ECC0
bool Asura_ServerEntity_TimeTrigger::IsBaseOrDerivativeOf(unsigned short usClassification) const
{
    return (usClassification == AsuraEntityClass_TimeTrigger) ? true : Asura_Entity::IsBaseOrDerivativeOf(usClassification);
}

// match: 0x00E8ED40
bool Asura_ServerEntity_TimeTrigger::ShouldTrigger()
{
    if (m_fTimeRemaining <= 0.0f) {
        if (!IsPaused()) {
            if (IsLooped()) {
                if (Time > 0.0f) {
                    m_fTimeRemaining = Asura_Maths::FloatMod(m_fTimeRemaining, Time) + Time;
                } else {
                    m_fTimeRemaining = 0.0f;
                }
            } else {
                SetEntityActive(false);
                m_fTimeRemaining = Time;
                m_uTimeTriggerFlags |= 0x80000000;
            }
            return true;
        }
    }
    return false;
}

// match: 0x00E8EFF0
void Asura_ServerEntity_TimeTrigger::Reset()
{
    m_fTimeRemaining = Time;
    m_uTimeTriggerFlags &= 0x7FFFFFFF;
}

// match: 0x00E8F050
void Asura_ServerEntity_TimeTrigger::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    const int version = 4;
    Asura_ServerEntity_Trigger::WriteToChunkStream(xStream);
    xStream << version;
    xStream << Time;
    xStream << m_fTimeRemaining;
    xStream << m_uTimeTriggerFlags;
}
















// match: 0x00E8F100
void Asura_ServerEntity_TimeTrigger::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_ServerEntity_Trigger::ReadFromChunkStream(xStream);
    int iVersion = 0;
    xStream >> iVersion;
    if (iVersion < 4) {












        ASURA_ASSERTF(false, "Version %d is not supported by this class' ReadFromChunkStream", iVersion);
        return;
    }
    xStream >> Time;
    xStream >> m_fTimeRemaining;
    xStream >> m_uTimeTriggerFlags;
}

// match: 0x00E8F270
bool Asura_ServerEntity_TimeTrigger::HandleMessage(const Asura_Message *pxMessage)
{
    if (IsDestroyed()) {
        return true;
    }
    if (pxMessage != NULL) {
        switch (pxMessage->GetMsgID()) {
        case ASURA_MSG_RESET:
            Reset();
            SetEntityActive(true);
            return true;
        case ASURA_MSG_SETTIMER:
        {
            const Asura_Message_SetTimer *pxMessageData = static_cast<const Asura_Message_SetTimer *>(pxMessage->GetData());
            m_fTimeRemaining = Time - pxMessageData->GetTimer();
            return true;
        }
        case ASURA_MSG_TIMETRIGGER_SETTRIGGERTIME:
        {
            const Asura_Message_TimeTrigger_SetTriggerTime *pxMessageData = static_cast<const Asura_Message_TimeTrigger_SetTriggerTime *>(pxMessage->GetData());
            float fCurrentTime = Time - m_fTimeRemaining;
            Time = pxMessageData->GetTimer();
            m_fTimeRemaining = Time - fCurrentTime;
            return true;
        }
        case ASURA_MSG_TIMETRIGGER_ADDTOTRIGGERTIME:
        {
            const Asura_Message_TimeTrigger_AddToTriggerTime *pxMessageData = static_cast<const Asura_Message_TimeTrigger_AddToTriggerTime *>(pxMessage->GetData());
            float fCurrentTime = Time - m_fTimeRemaining;
            Time += pxMessageData->GetTriggerTimeDelta();
            if (Time < 0.0f) {
                Time = 0.0f;
            }
            m_fTimeRemaining = Time - fCurrentTime;
            return true;
        }
        case ASURA_MSG_TIMETRIGGER_ADDTIME:
        {
            const Asura_Message_TimeTrigger_AddTime *pxMessageData = static_cast<const Asura_Message_TimeTrigger_AddTime *>(pxMessage->GetData());
            m_fTimeRemaining += pxMessageData->GetTimeDelta();
            if (m_fTimeRemaining < 0.0f) {
                m_fTimeRemaining = 0.0f;
            }
            return true;
        }
        case ASURA_MSG_PAUSETIMER:
            m_uTimeTriggerFlags |= 4;
            return true;
        case ASURA_MSG_UNPAUSETIMER:
            m_uTimeTriggerFlags &= ~4;
            return true;
        }
    }
    return Asura_ServerEntity_Activatable::HandleMessage(pxMessage);
}
