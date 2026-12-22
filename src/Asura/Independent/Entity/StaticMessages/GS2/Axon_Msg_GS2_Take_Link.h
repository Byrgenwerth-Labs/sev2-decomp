#pragma once

#include "Entity/StaticMessages/Asura_StaticMessage_ClassesBase.h"

class Asura_Chunk_Stream;
struct Asura_StaticMessage;

// pdbx: 0x234D5, 4 bytes
class Axon_Msg_GS2_Take_Link : public Asura_StaticMessage_Base {
public:
    enum {
        CURRENT_VERSION = 0,
    };
    typedef Asura_StaticMessage_Base PARENT;
    void Initialise(Asura_StaticMessage *pxMessage);
    void WriteToChunkStream(Asura_Chunk_Stream &xStream, const Asura_StaticMessage *pxStaticMessage) const;
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage);


































    // match: 0x0181A170
    void SetLinkGuid(unsigned int uLinkGuid) { m_uLinkGuid = uLinkGuid; }
    // match: 0x017FBC60
    unsigned int GetLinkGuid() const { return m_uLinkGuid; }
private:
    /* 0x0000 */ unsigned int m_uLinkGuid;
    static Axon_Msg_GS2_Take_Link *s_pxTakeLinkMessage;
public:
};
