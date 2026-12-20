#pragma once

#include "Entity/StaticMessages/Asura_StaticMessage_ClassesBase.h"

class Asura_Chunk_Stream;
struct Asura_StaticMessage;

// pdbx: 0x23ED1, 4 bytes
class Asura_Message_TimeTrigger_SetTriggerTime : public Asura_StaticMessage_Base {
public:
    enum {
        CURRENT_VERSION = 0,
    };
    typedef Asura_StaticMessage_Base PARENT;
    void Initialise(Asura_StaticMessage *pxMessage);
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage);
    void SetTimer(float);
    // match: 0x00E8F600
    float GetTimer() const { return m_fTriggerTime; }
private:
    /* 0x0000 */ float m_fTriggerTime;
public:
};
