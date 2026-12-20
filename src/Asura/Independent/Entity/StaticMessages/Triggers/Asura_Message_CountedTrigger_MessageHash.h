#pragma once

#include "Entity/StaticMessages/Asura_StaticMessage_ClassesBase.h"

class Asura_Chunk_Stream;
struct Asura_StaticMessage;

// pdbx: 0x23EFB, 4 bytes
class Asura_Message_CountedTrigger_MessageHash : public Asura_StaticMessage_Base {
public:
    enum {
        CURRENT_VERSION = 0,
    };
    typedef Asura_StaticMessage_Base PARENT;
    void Initialise(Asura_StaticMessage *pxMessage);
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage);
    void SetMessageHash(unsigned int);
    unsigned int GetMessageHash() const;
protected:
    static void EditMessageBlockHashCallback(void *);
private:
    /* 0x0000 */ unsigned int m_uMessageHash;
public:
};
