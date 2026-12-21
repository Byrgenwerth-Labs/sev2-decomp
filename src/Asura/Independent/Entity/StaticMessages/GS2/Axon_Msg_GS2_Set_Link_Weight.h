#pragma once

#include "Entity/StaticMessages/Asura_StaticMessage_ClassesBase.h"
#include "Entity/Asura_StaticMessageBlock.h"
class Asura_Chunk_Stream;
struct Asura_StaticMessage;

// pdbx: 0x23F43, 4 bytes
class Axon_Msg_GS2_Set_Link_Weight : public Asura_StaticMessage_Base {
public:
    enum {
        CURRENT_VERSION = 1,
    };
    struct BoolGuidWeight {
        /* 0x0000 */ unsigned int m_uLinkGuid;
        /* 0x0004 */ bool m_bInUse;
        /* 0x0008 */ float m_fWeight;
    };
    typedef Asura_StaticMessage_Base PARENT;
    void Initialise(Asura_StaticMessage *pxMessage);
    void WriteToChunkStream(Asura_Chunk_Stream &xStream, const Asura_StaticMessage *pxStaticMessage) const;
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage);
    void SetNumEntries(unsigned int);























    // match: 0x00F46DB0
    static bool UseStructSizeForDataSize() { return false; }
    // match: 0x00F46DE0
    int GetDataSize(Asura_StaticMessage *pxStaticMessage) const { return pxStaticMessage->m_usDataSize; }  // pdbx: line 49








    // match: 0x00DE1F50
    const Axon_Msg_GS2_Set_Link_Weight::BoolGuidWeight *GetBGWArray() const { return reinterpret_cast<const BoolGuidWeight *>(&m_uNumEntries + 1); }  // RULE-EXCEPTION: R4, trailing variable-length BoolGuidWeight array after m_uNumEntries
    // match: 0x00F53D20
    Axon_Msg_GS2_Set_Link_Weight::BoolGuidWeight *GetBGWArray() { return reinterpret_cast<BoolGuidWeight *>(&m_uNumEntries + 1); }  // RULE-EXCEPTION: R4, trailing variable-length BoolGuidWeight array after m_uNumEntries; pdbx: line 61
















    // match: 0x00DE1F90
    unsigned int GetNumEntries() const { return m_uNumEntries; }
private:
    /* 0x0000 */ unsigned int m_uNumEntries;
};
