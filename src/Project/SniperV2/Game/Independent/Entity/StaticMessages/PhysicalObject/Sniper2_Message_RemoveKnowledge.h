#pragma once

#include "Entity/StaticMessages/Asura_StaticMessage_ClassesBase.h"

class Asura_Chunk_Stream;
struct Asura_StaticMessage;













// pdbx: 0x2392E, 12 bytes
class Sniper2_Message_RemoveKnowledge : public Asura_StaticMessage_Base {
public:
    enum {
        CURRENT_VERSION = 0,
    };
    void Initialise(Asura_StaticMessage *pxMessage);
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage);
    void WriteToChunkStream(Asura_Chunk_Stream &xStream, const Asura_StaticMessage *pxStaticMessage) const;
    // match: 0x01515750
    int GetDataSize(Asura_StaticMessage *pxStaticMessage) const { return sizeof(*this); }
    // match: 0x014C9BA0
    int GetSenseType() const { return m_iSenseType; }
    int GetKnowledgeType() const { return m_iKnowledgeType; }
    // match: 0x014C9BE0
    unsigned int GetSourceGuid() const { return m_uSourceGuid; }
private:
    /* 0x0000 */ int m_iSenseType;
    /* 0x0004 */ int m_iKnowledgeType;
    /* 0x0008 */ unsigned int m_uSourceGuid;
public:
    typedef Asura_StaticMessage_Base PARENT;
};
