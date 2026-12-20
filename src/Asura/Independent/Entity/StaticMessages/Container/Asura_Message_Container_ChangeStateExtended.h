#pragma once

#include "Entity/StaticMessages/Asura_StaticMessage_ClassesBase.h"

class Asura_Chunk_Stream;
struct Asura_StaticMessage;

// pdbx: 0x23F53, 8 bytes
class Asura_Message_Container_ChangeStateExtended : public Asura_StaticMessage_Base {
public:
    enum {
        CURRENT_VERSION = 0,
    };
    typedef Asura_StaticMessage_Base PARENT;
    void Initialise(Asura_StaticMessage *pxMessage);
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage);
    void SetInputIndex(unsigned int);
    unsigned int GetInputIndex() const;
    void SetStateHashID(unsigned int);
    unsigned int GetStateHashID() const;
    unsigned int *GetStateHashID();
private:
    /* 0x0000 */ unsigned int m_uInputIndex;
    /* 0x0004 */ unsigned int m_uStateHash;
public:
};
