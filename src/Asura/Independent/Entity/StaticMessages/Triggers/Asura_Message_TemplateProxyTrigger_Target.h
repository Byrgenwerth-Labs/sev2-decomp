#pragma once

#include "Entity/StaticMessages/Asura_StaticMessage_ClassesBase.h"

class Asura_Chunk_Stream;
struct Asura_StaticMessage;

// pdbx: 0x23EE6, 8 bytes
class Asura_Message_TemplateProxyTrigger_Target : public Asura_StaticMessage_Base {
public:
    enum {
        CURRENT_VERSION = 0,
    };
    typedef Asura_StaticMessage_Base PARENT;
    void Initialise(Asura_StaticMessage *pxMessage);
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage);
    void SetTargetGuid(unsigned int);
    // match: 0x00E6B530
    unsigned int GetTargetGuid() const { return m_uTargetGuid; }
    // match: 0x00E6B570
    unsigned int GetProxyGuid() const { return m_uProxyGuid; }
private:
    /* 0x0000 */ unsigned int m_uTargetGuid;
    /* 0x0004 */ unsigned int m_uProxyGuid;
public:
};
