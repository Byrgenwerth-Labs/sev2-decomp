#pragma once

#include "Entity/StaticMessages/Asura_StaticMessage_ClassesBase.h"

class Asura_Chunk_Stream;
struct Asura_StaticMessage;

// pdbx: 0x23ED4, 4 bytes
class Asura_Message_TimeTrigger_AddToTriggerTime : public Asura_StaticMessage_Base {
public:
    enum {
        CURRENT_VERSION = 0,
    };
    typedef Asura_StaticMessage_Base PARENT;
    void Initialise(Asura_StaticMessage *pxMessage);
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage);
    void SetTriggerTimeDelta(float);
    // match: 0x00E8F5C0
    float GetTriggerTimeDelta() const { return m_fTriggerTimeDelta; }
private:
    /* 0x0000 */ float m_fTriggerTimeDelta;
public:
};
