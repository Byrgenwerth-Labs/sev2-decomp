#pragma once

#include "Entity/Asura_Entity_StaticMessageBlock.h"
#include "Entity/StaticMessages/Asura_StaticMessage_ClassesBase.h"

class Asura_Chunk_Stream;
struct Asura_StaticMessage;

// pdbx: 0x23EEC, 4 bytes
class Asura_Message_Template_Trigger : public Asura_StaticMessage_Base {
public:
    enum {
        CURRENT_VERSION = 0,
    };
    typedef Asura_StaticMessage_Base PARENT;
    void Initialise(Asura_StaticMessage *pxMessage);
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage);
    void SetNameHash(unsigned int);
    // match: 0x00E6B220
    unsigned int GetNameHash() const { return m_uNameHash; }
protected:
    static void EditTriggerInputMessage(void *);
    static void EditTriggerOutputMessage(void *);
private:
    /* 0x0000 */ unsigned int m_uNameHash;
public:
};

// guess: Asura_TemplateEntityMessage: read by 1 modules; narrowest common header (3 readers)
// pdbx: 0x1E050, 8 bytes
struct Asura_TemplateEntityMessage {
    /* 0x0000 */ unsigned int m_uNameHash;
    /* 0x0004 */ Asura_Entity_StaticMessageBlock m_xMessageBlock;
};
