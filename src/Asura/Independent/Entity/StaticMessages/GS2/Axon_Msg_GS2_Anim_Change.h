#pragma once

#include "Entity/StaticMessages/Asura_StaticMessage_ClassesBase.h"

class Asura_Chunk_Stream;
struct Asura_StaticMessage;

// pdbx: 0x234E1, 4 bytes
class Axon_Msg_GS2_Anim_Change : public Asura_StaticMessage_Base {
public:
    enum {
        CURRENT_VERSION = 0,
    };
    typedef Asura_StaticMessage_Base PARENT;
    void Initialise(Asura_StaticMessage *pxMessage);
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage);
    void SetAnimSet(unsigned int);
    // match: 0x01806410
    unsigned int GetAnimSet() const { return m_uAnimSet; }
private:
    /* 0x0000 */ unsigned int m_uAnimSet;
    static Axon_Msg_GS2_Anim_Change *s_pxGS2AnimChangeMessage;
public:
};
