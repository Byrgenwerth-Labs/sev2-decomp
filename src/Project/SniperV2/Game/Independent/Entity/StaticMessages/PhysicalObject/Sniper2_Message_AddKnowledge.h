#pragma once

#include "Entity/StaticMessages/Asura_StaticMessage_ClassesBase.h"

class Asura_Chunk_Stream;
struct Asura_StaticMessage;













// pdbx: 0x23930, 16 bytes
class Sniper2_Message_AddKnowledge : public Asura_StaticMessage_Base {
public:
    enum {
        CURRENT_VERSION = 0,
    };
    void Initialise(Asura_StaticMessage *pxMessage);
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage);
    void WriteToChunkStream(Asura_Chunk_Stream &xStream, const Asura_StaticMessage *pxStaticMessage) const;
    // match: 0x015154C0
    int GetDataSize(Asura_StaticMessage *pxStaticMessage) const { return sizeof(*this); }
    // match: 0x014C9AA0
    int GetSenseType() const { return m_iSenseType; }
    // match: 0x014C9AE0
    int GetKnowledgeType() const { return m_iKnowledgeType; }
    // match: 0x014C9B20
    unsigned int GetSourceGuid() const { return m_uSourceGuid; }
    // match: 0x014C9B60
    float GetThreatValue() const { return m_fThreatValue; }
private:
    /* 0x0000 */ int m_iSenseType;
    /* 0x0004 */ int m_iKnowledgeType;
    /* 0x0008 */ unsigned int m_uSourceGuid;
    /* 0x000C */ float m_fThreatValue;
public:
    typedef Asura_StaticMessage_Base PARENT;
};
