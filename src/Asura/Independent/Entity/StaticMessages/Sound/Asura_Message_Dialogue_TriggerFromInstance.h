#pragma once

#include "Entity/StaticMessages/Asura_StaticMessage_ClassesBase.h"

class Asura_Chunk_Stream;
struct Asura_StaticMessage;

// guess: Asura_Message_Dialogue_TriggerFromInstance: out-of-line functions in Asura_Message_Dialogue_TriggerFromInstance.cpp (2)
// pdbx: 0x23F13, 4 bytes
class Asura_Message_Dialogue_TriggerFromInstance : public Asura_StaticMessage_Base {
public:
    enum {
        CURRENT_VERSION = 0,
    };
    typedef Asura_StaticMessage_Base PARENT;
    void Initialise(Asura_StaticMessage *pxMessage);
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage);
    void SetMessageIndex(unsigned int);
    unsigned int GetMessageIndex() const;
private:
    /* 0x0000 */ unsigned int m_uMessageIndex;
public:
};
