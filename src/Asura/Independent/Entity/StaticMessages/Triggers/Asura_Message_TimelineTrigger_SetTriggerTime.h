#pragma once

#include "Asura_Message_TimelineTrigger.h"





















































class Asura_Message_TimelineTrigger_SetTriggerTime : public Asura_Message_TimelineTrigger {
    typedef Asura_Message_TimelineTrigger PARENT;
public:
    void Initialise(Asura_StaticMessage *);
    void ReadFromChunkStream(Asura_Chunk_Stream &, Asura_StaticMessage *);
    void SetTriggerTime(float);
    // match: 0x00E8DD50
    float GetTriggerTime() const { return m_fTriggerTime; }

protected:
    static void EditEnableMessageCallback(void *);

private:
    float m_fTriggerTime;
};
