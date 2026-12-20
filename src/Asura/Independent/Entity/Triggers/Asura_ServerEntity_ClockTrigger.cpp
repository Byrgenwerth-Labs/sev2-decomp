#include "Entity/Triggers/Asura_ServerEntity_ClockTrigger.h"
#include "Animation/Asura_Hierarchy.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_Timers.h"
#include "Entity/Asura_Entity_Classification.h"
#include "Entity/PhysicalObject/Asura_ServerEntity_PhysicalObject.h"
#include "Network/Asura_GUID.h"

// data: 0x01A2DCB4
float Asura_ServerEntity_ClockTrigger::s_fUpdatePeriod = 1.0f;










































// match: 0x00E79F30
Asura_ServerEntity_ClockTrigger::Asura_ServerEntity_ClockTrigger(unsigned short usClassification, const bool bInitiallyActive)
    : Asura_ServerEntity_Trigger(usClassification, bInitiallyActive)
    , m_fUpdateTimer(0.0f)
    , m_xPrevTime(Asura_Time_System::GetCurrentDateAndTime())
    , m_eHourRepeatState(UNSET)
    , m_ucNumHourRepeats(0)
    , m_fHourRepeatTimer(0.0f)
    , m_iTriggerType(TRIGGER_TYPE_UNSET)
    , m_bIncludeHourCount(false)
    , m_fRepeatDelay(0.0f)
    , m_fTimeBetweenRepeats(0.0f)
    , m_iSpecifiedTimeHour(0)
    , m_iSpecifiedTimeMinute(0)
    , m_iSpecifiedTimeSecond(0)
    , m_uHourHandObjectGuid(ASURA_GUID_UNREGISTERED)
    , m_uMinuteHandObjectGuid(ASURA_GUID_UNREGISTERED)
{
    SetNeverUpdateClient();
}






// match: 0x00E7A230
Asura_ServerEntity_ClockTrigger::Asura_ServerEntity_ClockTrigger(unsigned short usClassification, unsigned int uGuid)
    : Asura_ServerEntity_Trigger(usClassification, uGuid)
    , m_fUpdateTimer(0.0f)
    , m_xPrevTime(Asura_Time_System::GetCurrentDateAndTime())
    , m_eHourRepeatState(UNSET)
    , m_ucNumHourRepeats(0)
    , m_fHourRepeatTimer(0.0f)
    , m_iTriggerType(TRIGGER_TYPE_UNSET)
    , m_bIncludeHourCount(false)
    , m_fRepeatDelay(0.0f)
    , m_fTimeBetweenRepeats(0.0f)
    , m_iSpecifiedTimeHour(0)
    , m_iSpecifiedTimeMinute(0)
    , m_iSpecifiedTimeSecond(0)
    , m_uHourHandObjectGuid(ASURA_GUID_UNREGISTERED)
    , m_uMinuteHandObjectGuid(ASURA_GUID_UNREGISTERED)
{
    SetNeverUpdateClient();
}






// match: 0x00E7A390
Asura_Entity *Asura_ServerEntity_ClockTrigger::Create(unsigned int uGuid)
{
    return new Asura_ServerEntity_ClockTrigger(AsuraEntityClass_ClockTrigger, uGuid);
}
// match: 0x00E7A440
void Asura_ServerEntity_ClockTrigger::Update()
{
    if (IsDestroyed()) {
        return;
    }

    m_fUpdateTimer -= Asura_Timers::GetGameTimeSlice();
    if (m_fUpdateTimer <= 0.0f) {
        m_fUpdateTimer += s_fUpdatePeriod;
        const Asura_Time &xCurrentTime = Asura_Time_System::GetCurrentDateAndTime();

        if (m_iTriggerType & TRIGGER_ON_THE_QUARTER_HOUR) {
            if (xCurrentTime.m_ucMinute == 15 && m_xPrevTime.m_ucMinute == 14) {
                SendMessagesInMessageBlock(QUARTER_HOUR_MESSAGES);
            }
        }

        if (m_iTriggerType & TRIGGER_ON_THE_HALF_HOUR) {
            if (xCurrentTime.m_ucMinute == 30 && m_xPrevTime.m_ucMinute == 29) {
                SendMessagesInMessageBlock(HALF_HOUR_MESSAGES);
            }
        }

        if (m_iTriggerType & TRIGGER_ON_THE_THREE_QUARTER_HOUR) {
            if (xCurrentTime.m_ucMinute == 45 && m_xPrevTime.m_ucMinute == 44) {
                SendMessagesInMessageBlock(THREE_QUARTER_HOUR_MESSAGES);
            }
        }

        if (m_iTriggerType & TRIGGER_ON_THE_HOUR) {
            if (xCurrentTime.m_ucHour != m_xPrevTime.m_ucHour) {
                SendMessagesInMessageBlock(HOUR_MESSAGES);
                if (m_bIncludeHourCount) {
                    m_eHourRepeatState = INITIAL_PAUSE;
                    m_ucNumHourRepeats = xCurrentTime.m_ucHour % 12;
                    if (m_ucNumHourRepeats == 0) {
                        m_ucNumHourRepeats = 12;
                    }
                    m_fHourRepeatTimer = m_fRepeatDelay;
                }
            }
        }

        if (m_iTriggerType & TRIGGER_AT_SPECIFIED_TIME) {
            const bool bPrevTimeNotEqual = !(m_xPrevTime.m_ucHour == m_iSpecifiedTimeHour && m_xPrevTime.m_ucMinute == m_iSpecifiedTimeMinute && m_xPrevTime.m_ucSecond == m_iSpecifiedTimeSecond);
            const bool bCurrentTimeEqual = (xCurrentTime.m_ucHour == m_iSpecifiedTimeHour && xCurrentTime.m_ucMinute == m_iSpecifiedTimeMinute && xCurrentTime.m_ucSecond == m_iSpecifiedTimeSecond);
            if (bPrevTimeNotEqual && bCurrentTimeEqual) {
                SendMessagesInMessageBlock(SPECIFIED_TIME_MESSAGES);
            }
        }

        if (xCurrentTime.m_ucHour != m_xPrevTime.m_ucHour) {
            UpdateHourHandOrientation(xCurrentTime.m_ucHour);
        }

        if (xCurrentTime.m_ucMinute != m_xPrevTime.m_ucMinute) {
            UpdateMinuteHandOrientation(xCurrentTime.m_ucMinute);
        }

        m_xPrevTime = xCurrentTime;
    }

    UpdateHourRepeat();
}



























































// match: 0x00E7A780
void Asura_ServerEntity_ClockTrigger::UpdateHourRepeat()
{
    switch (m_eHourRepeatState) {
    case INITIAL_PAUSE:
        m_fHourRepeatTimer -= Asura_Timers::GetGameTimeSlice();
        if (m_fHourRepeatTimer <= 0.0f) {
            SendMessagesInMessageBlock(HOUR_COUNT_MESSAGES);
            --m_ucNumHourRepeats;
            if (m_ucNumHourRepeats > 0) {
                m_eHourRepeatState = MID_DONG_PAUSE;
                m_fHourRepeatTimer += m_fRepeatDelay;
            } else {
                m_eHourRepeatState = UNSET;
            }
        }
        break;
    case MID_DONG_PAUSE:
        m_fHourRepeatTimer -= Asura_Timers::GetGameTimeSlice();
        if (m_fHourRepeatTimer <= 0.0f) {
            SendMessagesInMessageBlock(HOUR_COUNT_MESSAGES);
            --m_ucNumHourRepeats;
            if (m_ucNumHourRepeats > 0) {
                m_fHourRepeatTimer += m_fRepeatDelay;
            } else {
                m_eHourRepeatState = UNSET;
            }
        }
        break;
    }
}



















// match: 0x00E7A910
void Asura_ServerEntity_ClockTrigger::SendMessagesInMessageBlock(const int iMessageBlockIndex)
{
    m_axTriggerMessageBlocks[iMessageBlockIndex].SendMessages(GetGuid(), 0.0f);
}
// match: 0x00E7A980
void Asura_ServerEntity_ClockTrigger::UpdateHourHandOrientation(const unsigned char ucHour)
{
    if (m_uHourHandObjectGuid == ASURA_GUID_UNREGISTERED) {
        return;
    }

    Asura_ServerEntity_PhysicalObject *pxHourHand = Asura_ServerEntity_PhysicalObject::FindEntity(m_uHourHandObjectGuid);
    if (pxHourHand != NULL) {
        const unsigned char ucTwelveHour = ucHour % 12;
        const float fZOrient = (Pi * (2.0f / 12.0f)) * static_cast<float>(ucTwelveHour);
        Asura_Euler_3 xEuler;
        xEuler.FromMatrix(pxHourHand->GetOrientation());
        xEuler.z = fZOrient;
        Asura_Matrix_3x3 xNewOrient;
        xEuler.ToMatrix(xNewOrient);
        pxHourHand->SetOrientation(xNewOrient);
        pxHourHand->RequestClientUpdate();
    }
}




// match: 0x00E7AC60
void Asura_ServerEntity_ClockTrigger::UpdateMinuteHandOrientation(const unsigned char ucMinute)
{
    if (m_uMinuteHandObjectGuid == ASURA_GUID_UNREGISTERED) {
        return;
    }

    Asura_ServerEntity_PhysicalObject *pxMinuteHand = Asura_ServerEntity_PhysicalObject::FindEntity(m_uMinuteHandObjectGuid);
    if (pxMinuteHand != NULL) {
        const float fZOrient = (Pi * (2.0f / 60.0f)) * static_cast<float>(ucMinute);
        Asura_Euler_3 xEuler;
        xEuler.FromMatrix(pxMinuteHand->GetOrientation());
        xEuler.z = fZOrient;
        Asura_Matrix_3x3 xNewOrient;
        xEuler.ToMatrix(xNewOrient);
        pxMinuteHand->SetOrientation(xNewOrient);
        pxMinuteHand->RequestClientUpdate();
    }
}



// match: 0x00E7ADF0
void Asura_ServerEntity_ClockTrigger::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    Asura_ServerEntity_Trigger::WriteToChunkStream(xStream);
    int iVersion = ChunkData::CURRENT_VERSION;
    xStream << iVersion;
    xStream << m_iTriggerType;
    xStream << m_bIncludeHourCount;
    const unsigned int uZero = 0;
    xStream.Write(3, &uZero);
    xStream << m_fRepeatDelay;
    xStream << m_fTimeBetweenRepeats;
    xStream << m_iSpecifiedTimeHour;
    xStream << m_iSpecifiedTimeMinute;
    xStream << m_iSpecifiedTimeSecond;
    xStream << m_uHourHandObjectGuid;
    xStream << m_uMinuteHandObjectGuid;
    for (int i = 0; i < NUM_TRIGGER_TYPES; ++i) {
        m_axTriggerMessageBlocks[i].WriteToChunkStream(xStream);
    }
}










// match: 0x00E7AFB0
void Asura_ServerEntity_ClockTrigger::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_ServerEntity_Trigger::ReadFromChunkStream(xStream);
    int iVersion = 0;
    xStream >> iVersion;





    ASURA_ASSERT(iVersion <= ChunkData::CURRENT_VERSION, "FATAL ERROR: unknown version number for Asura_ServerEntity_ClockTrigger");
    if (iVersion == 2 || iVersion == 1) {
        xStream >> m_iTriggerType;
        xStream >> m_bIncludeHourCount;
        xStream.Skip(3);
        xStream >> m_fRepeatDelay;
        xStream >> m_fTimeBetweenRepeats;
        xStream >> m_iSpecifiedTimeHour;
        xStream >> m_iSpecifiedTimeMinute;
        xStream >> m_iSpecifiedTimeSecond;
        xStream >> m_uHourHandObjectGuid;
        xStream >> m_uMinuteHandObjectGuid;
        for (int i = 0; i < NUM_TRIGGER_TYPES; ++i) {
            m_axTriggerMessageBlocks[i].ReadFromChunkStream(xStream, iVersion < 2);
        }
    } else if (iVersion == 0) {
        xStream >> m_iTriggerType;
        xStream >> m_bIncludeHourCount;
        xStream >> m_fRepeatDelay;
        xStream >> m_fTimeBetweenRepeats;
        xStream >> m_iSpecifiedTimeHour;
        xStream >> m_iSpecifiedTimeMinute;
        xStream >> m_iSpecifiedTimeSecond;
        m_uHourHandObjectGuid = ASURA_GUID_UNREGISTERED;
        m_uMinuteHandObjectGuid = ASURA_GUID_UNREGISTERED;
        for (int i = 0; i < NUM_TRIGGER_TYPES; ++i) {
            m_axTriggerMessageBlocks[i].ReadFromChunkStream(xStream, iVersion < 2);
        }
    }
}
