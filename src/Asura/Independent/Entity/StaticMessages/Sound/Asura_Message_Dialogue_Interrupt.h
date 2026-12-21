#pragma once

#include "Entity/StaticMessages/Asura_StaticMessage_ClassesBase.h"

class Asura_Chunk_Stream;
struct Asura_StaticMessage;

// pdbx: 0x23F1B, 1 bytes
class Asura_Message_Dialogue_Interrupt : public Asura_StaticMessage_Base {
public:
    enum {
        CURRENT_VERSION = 1,
    };
    typedef Asura_StaticMessage_Base PARENT;
    void Initialise(Asura_StaticMessage *pxMessage);
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage);
    void SetDefaults();
    void SetImmediate(bool);
    // match: 0x00E623F0
    bool GetImmediate() const { return m_bImmediate; }
private:
    /* 0x0000 */ bool m_bImmediate;
public:
};
