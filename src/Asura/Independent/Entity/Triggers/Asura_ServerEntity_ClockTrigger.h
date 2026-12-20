#pragma once

#include "Core/Asura_Time_System.h"
#include "Entity/Asura_Entity_StaticMessageBlock.h"
#include "Entity/Triggers/Asura_ServerEntity_Trigger.h"

class Asura_Chunk_Stream;
class Asura_Entity;

// vtable: 0x01957690
class Asura_ServerEntity_ClockTrigger : public Asura_ServerEntity_Trigger {
public:
    enum TriggerType {
        TRIGGER_TYPE_UNSET = 0,
        TRIGGER_ON_THE_QUARTER_HOUR = 1,
        TRIGGER_ON_THE_HALF_HOUR = 2,
        TRIGGER_ON_THE_THREE_QUARTER_HOUR = 4,
        TRIGGER_ON_THE_HOUR = 8,
        TRIGGER_AT_SPECIFIED_TIME = 16,
    };
    enum MessageTypeIndexHelper {
        QUARTER_HOUR_MESSAGES = 0,
        HALF_HOUR_MESSAGES = 1,
        THREE_QUARTER_HOUR_MESSAGES = 2,
        HOUR_MESSAGES = 3,
        HOUR_COUNT_MESSAGES = 4,
        SPECIFIED_TIME_MESSAGES = 5,
        NUM_TRIGGER_TYPES = 6,
    };
    enum HourRepeatState {
        UNSET = 0,
        INITIAL_PAUSE = 1,
        MID_DONG_PAUSE = 2,
    };
    struct ChunkData;
    struct ChunkData_V0;
    struct ChunkData {
        enum {
            CURRENT_VERSION = 2,
        };
        /* 0x0000 */ int m_iTriggerType;
        /* 0x0004 */ bool m_bIncludeHourCount;
        /* 0x0008 */ float m_fRepeatDelay;
        /* 0x000C */ float m_fTimeBetweenRepeats;
        /* 0x0010 */ int m_iSpecifiedTimeHour;
        /* 0x0014 */ int m_iSpecifiedTimeMinute;
        /* 0x0018 */ int m_iSpecifiedTimeSecond;
        /* 0x001C */ unsigned int m_uHourHandObjectGuid;
        /* 0x0020 */ unsigned int m_uMinuteHandObjectGuid;
    };
    struct ChunkData_V0 {
        /* 0x0000 */ int m_iTriggerType;
        /* 0x0004 */ bool m_bIncludeHourCount;
        /* 0x0008 */ float m_fRepeatDelay;
        /* 0x000C */ float m_fTimeBetweenRepeats;
        /* 0x0010 */ int m_iSpecifiedTimeHour;
        /* 0x0014 */ int m_iSpecifiedTimeMinute;
        /* 0x0018 */ int m_iSpecifiedTimeSecond;
    };
    Asura_ServerEntity_ClockTrigger(unsigned short usClassification, const bool bInitiallyActive);
    Asura_ServerEntity_ClockTrigger(unsigned short usClassification, unsigned int uGuid);
    // match: 0x00E7A1D0
    virtual ~Asura_ServerEntity_ClockTrigger() {}
    static Asura_Entity *Create(unsigned int uGuid);
    virtual void Update();
protected:




    // match: 0x00E7A0A0
    virtual bool ShouldTrigger() { return false; }
    // match: 0x00E7A0E0
    virtual void OnTrigger() {}
    // match: 0x00E7A120
    virtual void OnUnTrigger() {}
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    void UpdateHourRepeat();
    void SendMessagesInMessageBlock(const int iMessageBlockIndex);
    void UpdateHourHandOrientation(const unsigned char ucHour);
    void UpdateMinuteHandOrientation(const unsigned char ucMinute);
public:
protected:
    /* 0x0028 */ float m_fUpdateTimer;
    /* 0x002C */ Asura_Time m_xPrevTime;
    /* 0x0034 */ Asura_ServerEntity_ClockTrigger::HourRepeatState m_eHourRepeatState;
    /* 0x0038 */ unsigned char m_ucNumHourRepeats;
    /* 0x003C */ float m_fHourRepeatTimer;
    /* 0x0040 */ int m_iTriggerType;
    /* 0x0044 */ bool m_bIncludeHourCount;
    /* 0x0048 */ float m_fRepeatDelay;
    /* 0x004C */ float m_fTimeBetweenRepeats;
    /* 0x0050 */ int m_iSpecifiedTimeHour;
    /* 0x0054 */ int m_iSpecifiedTimeMinute;
    /* 0x0058 */ int m_iSpecifiedTimeSecond;
    /* 0x005C */ unsigned int m_uHourHandObjectGuid;
    /* 0x0060 */ unsigned int m_uMinuteHandObjectGuid;
    /* 0x0064 */ Asura_Entity_StaticMessageBlock m_axTriggerMessageBlocks[6];
    static float s_fUpdatePeriod;
};
