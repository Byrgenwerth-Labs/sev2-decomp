#pragma once

#include "Entity/StaticMessages/Asura_StaticMessage_ClassesBase.h"

class Asura_Chunk_Stream;
struct Asura_StaticMessage;

// pdbx: 0x239E9, 4 bytes
class Asura_Message_Container_ChangeState : public Asura_StaticMessage_Base {
public:
    enum {
        CURRENT_VERSION = 0,
    };
    typedef Asura_StaticMessage_Base PARENT;
    void Initialise(Asura_StaticMessage *pxMessage);
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage);
    void SetStateHash(unsigned int);
















































    // match: 0x00F24C10
    unsigned int GetStateHash() const { return m_uStateHash; }
    unsigned int *GetStateHash();
private:
    /* 0x0000 */ unsigned int m_uStateHash;
public:
};
