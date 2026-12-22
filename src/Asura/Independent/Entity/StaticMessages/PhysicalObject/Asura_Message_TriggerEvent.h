#pragma once

#include "Entity/StaticMessages/Asura_StaticMessage_ClassesBase.h"

class Asura_Chunk_Stream;
struct Asura_StaticMessage;




































// pdbx: 0x234CC, 4 bytes
class Asura_Message_TriggerEvent : public Asura_StaticMessage_Base {
public:
    enum {
        CURRENT_VERSION = 0,
    };
    typedef Asura_StaticMessage_Base PARENT;
    void Initialise(Asura_StaticMessage *pxMessage);
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage);
    // match: 0x018487E0
    void SetNameHash(unsigned int uHash) { m_uNameHash = uHash; }
    unsigned int GetNameHash() const { return m_uNameHash; } // match: 0x00E340F0
protected:
    void EditTriggerEventMessage(Asura_StaticMessage *);
private:
    /* 0x0000 */ unsigned int m_uNameHash;
public:
};
