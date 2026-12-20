#pragma once

#include "Entity/StaticMessages/Triggers/Asura_Message_TimelineTrigger.h"

class Asura_Chunk_Stream;
struct Asura_StaticMessage;

// pdbx: 0x23EE0, 8 bytes
class Asura_Message_TimelineTrigger_AddToTriggerTime : public Asura_Message_TimelineTrigger {
public:
    typedef Asura_Message_TimelineTrigger PARENT;
    void Initialise(Asura_StaticMessage *pxMessage);
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage);
    void SetTimeDelta(float);
    // match: 0x00E8DDD0
    float GetTimeDelta() const { return m_fTimeDelta; }
private:
    /* 0x0004 */ float m_fTimeDelta;
};
