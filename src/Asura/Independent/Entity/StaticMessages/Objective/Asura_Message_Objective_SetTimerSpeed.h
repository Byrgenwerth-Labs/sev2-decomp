#pragma once

#include "Entity/StaticMessages/Asura_StaticMessage_ClassesBase.h"

class Asura_Chunk_Stream;
struct Asura_StaticMessage;

// pdbx: 0x23EC5, 4 bytes
class Asura_Message_Objective_SetTimerSpeed : public Asura_StaticMessage_Base {
public:
    enum {
        CURRENT_VERSION = 0,
    };
    typedef Asura_StaticMessage_Base PARENT;
    void Initialise(Asura_StaticMessage *pxMessage);
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage);
    void SetTimerSpeed(float);
    // match: 0x00E07A80
    float GetTimerSpeed() const { return m_fTimerSpeed; }
private:
    /* 0x0000 */ float m_fTimerSpeed;
public:
};
