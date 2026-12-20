#pragma once

#include "Entity/StaticMessages/Asura_StaticMessage_ClassesBase.h"

class Asura_Chunk_Stream;
struct Asura_StaticMessage;

// pdbx: 0x23EE9, 4 bytes
class Asura_Message_ProxyTrigger_Target : public Asura_StaticMessage_Base {
public:
    enum {
        CURRENT_VERSION = 0,
    };
    typedef Asura_StaticMessage_Base PARENT;
    void Initialise(Asura_StaticMessage *pxMessage);
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage);
    // match: 0x00E6B4E0
    void SetTargetGuid(unsigned int uTargetGuid) { m_uTargetGuid = uTargetGuid; }
    // match: 0x00E86C50
    unsigned int GetTargetGuid() const { return m_uTargetGuid; }
private:
    /* 0x0000 */ unsigned int m_uTargetGuid;
public:
};
