#pragma once

#include "Entity/StaticMessages/Asura_StaticMessage_ClassesBase.h"

class Asura_Chunk_Stream;
struct Asura_StaticMessage;

// pdbx: 0x23EF8, 4 bytes
class Asura_Message_Set_Input_State : public Asura_StaticMessage_Base {
public:
    enum {
        CURRENT_VERSION = 0,
    };
    typedef Asura_StaticMessage_Base PARENT;
    void Initialise(Asura_StaticMessage *pxMessage);
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage);
    void SetInputHash(unsigned int);
    // match: 0x00E819D0
    unsigned int GetInputHash() const { return m_uInputHash; }
private:
    static void EditInputMessage(Asura_StaticMessage *);
    /* 0x0000 */ unsigned int m_uInputHash;
public:
};
