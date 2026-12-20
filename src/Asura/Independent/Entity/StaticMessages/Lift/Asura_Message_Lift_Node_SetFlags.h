#pragma once

#include "Entity/StaticMessages/Asura_StaticMessage_ClassesBase.h"

class Asura_Chunk_Stream;
struct Asura_StaticMessage;

// pdbx: 0x23F3A, 4 bytes
class Asura_Message_Lift_Node_SetFlags : public Asura_StaticMessage_Base {
public:
    enum {
        uCURRENT_CHUNK_VERSION = 0,
    };
    typedef Asura_StaticMessage_Base PARENT;
    void Initialise(Asura_StaticMessage *pxMessage);
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage);
    // match: 0x00F54820
    void Reset() { m_uFlags = 0u; }
    unsigned int *GetFlagsPtr();
    void SetStopHereOn(bool);
    // match: 0x00DE9A20
    bool GetStopHereOn() const { return static_cast<bool>(m_bStopHereOn); }
    void SetStopHereOff(bool);
    // match: 0x00DE9A60
    bool GetStopHereOff() const { return static_cast<bool>(m_bStopHereOff); }
private:
    union {
        /* 0x0000 */ unsigned int m_uFlags;
        struct {
            /* 0x0000:0 */ unsigned int m_bStopHereOn : 1;
            /* 0x0000:1 */ unsigned int m_bStopHereOff : 1;
            /* 0x0000:2 */ unsigned int m_uSpareFlags : 30;
        };
    };
public:
};
