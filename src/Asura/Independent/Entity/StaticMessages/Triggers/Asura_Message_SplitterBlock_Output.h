#pragma once

#include "Entity/StaticMessages/Asura_StaticMessage_ClassesBase.h"

class Asura_Chunk_Stream;
struct Asura_StaticMessage;

// pdbx: 0x23EEF, 4 bytes
class Asura_Message_SplitterBlock_Output : public Asura_StaticMessage_Base {
public:
    enum {
        CURRENT_VERSION = 0,
    };
    typedef Asura_StaticMessage_Base PARENT;
    void Initialise(Asura_StaticMessage *pxMessage);
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage);
    void SetOutputIndex(unsigned int);
    // match: 0x00E8BF80
    unsigned int GetOutputIndex() const { return m_uOutputIndex; }
private:
    /* 0x0000 */ unsigned int m_uOutputIndex;
public:
};
