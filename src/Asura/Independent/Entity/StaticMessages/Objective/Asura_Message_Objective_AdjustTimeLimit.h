#pragma once

#include "Entity/StaticMessages/Asura_StaticMessage_ClassesBase.h"

class Asura_Chunk_Stream;
struct Asura_StaticMessage;

// pdbx: 0x23ECE, 4 bytes
class Asura_Message_Objective_AdjustTimeLimit : public Asura_StaticMessage_Base {
public:
    enum {
        CURRENT_VERSION = 0,
    };
    typedef Asura_StaticMessage_Base PARENT;
    void Initialise(Asura_StaticMessage *pxMessage);
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage);
    void SetTimeDelta(float);
    // match: 0x00E07A00
    float GetTimeDelta() const { return m_fTimeDelta; }
private:
    /* 0x0000 */ float m_fTimeDelta;
public:
};
