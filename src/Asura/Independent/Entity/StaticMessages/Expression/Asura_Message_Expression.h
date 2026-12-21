#pragma once

#include "Entity/StaticMessages/Asura_StaticMessage_ClassesBase.h"
#include "Entity/Asura_StaticMessageBlock.h"
#include "Network/Asura_Message.h"

class Asura_Chunk_Stream;
class Asura_Message;

// pdbx: 0x23EC2, 1 bytes
class Asura_Message_Expression : public Asura_StaticMessage_Base {
public:
    typedef Asura_StaticMessage_Base PARENT;
    void Initialise(Asura_StaticMessage *pxMessage);
    void WriteToChunkStream(Asura_Chunk_Stream &xStream, const Asura_StaticMessage *pxStaticMessage) const;
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage);






























    // match: 0x00F437A0
    static bool UseStructSizeForDataSize() { return false; }
    // match: 0x00F437D0
    int GetDataSize(Asura_StaticMessage *pxStaticMessage) const { return pxStaticMessage->m_usDataSize; }  // pdbx: line 49
    // match: 0x00F580E0
    static unsigned int GetExpressionChunkDataSize(const Asura_StaticMessage *pxStaticMessage) {
        return (pxStaticMessage->m_usDataSize > 1) ? pxStaticMessage->m_usDataSize : 0;


    }
    // match: 0x00F58150
    static const unsigned char *GetExpressionChunkDataPtr(const Asura_StaticMessage *pxStaticMessage) {
        return static_cast<const unsigned char *>(pxStaticMessage->m_pData);
    }
    // match: 0x00F58340
    static unsigned char *GetExpressionChunkDataPtr(Asura_StaticMessage *pxStaticMessage) {
        return static_cast<unsigned char *>(pxStaticMessage->m_pData);
    }
    // match: 0x00D705E0
    static unsigned int GetExpressionChunkDataSize(const Asura_Message *pxMessage) {
        return pxMessage->GetDataSize();
    }
    // match: 0x00D70670
    static const unsigned char *GetExpressionChunkDataPtr(const Asura_Message *pxMessage) {
        return static_cast<const unsigned char *>(pxMessage->GetData());
    }
private:
    static const unsigned int uCURRENT_CHUNK_VERSION;
};
