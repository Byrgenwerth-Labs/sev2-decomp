#pragma once

#include "Entity/StaticMessages/Asura_StaticMessage_ClassesBase.h"
#include "Entity/Asura_StaticMessageBlock.h"

class Asura_Chunk_Stream;
class Asura_Message;

// pdbx: 0x23EC2, 1 bytes
class Asura_Message_Expression : public Asura_StaticMessage_Base {
public:
    typedef Asura_StaticMessage_Base PARENT;
    void Initialise(Asura_StaticMessage *pxMessage);
    void WriteToChunkStream(Asura_Chunk_Stream &xStream, const Asura_StaticMessage *pxStaticMessage) const;
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage);
    static bool UseStructSizeForDataSize();
    int GetDataSize(Asura_StaticMessage *pxStaticMessage) const;
    // match: 0x00F580E0
    static unsigned int GetExpressionChunkDataSize(const Asura_StaticMessage *pxStaticMessage)
    {
        return (pxStaticMessage->m_usDataSize > 1) ? pxStaticMessage->m_usDataSize : 0;
    }
    static unsigned int GetExpressionChunkDataSize(const Asura_Message *pxMessage);
    // match: 0x00F58150
    static const unsigned char *GetExpressionChunkDataPtr(const Asura_StaticMessage *pxStaticMessage)
    {
        return static_cast<const unsigned char *>(pxStaticMessage->m_pData);
    }
    // match: 0x00F58340
    static unsigned char *GetExpressionChunkDataPtr(Asura_StaticMessage *pxStaticMessage)
    {
        return static_cast<unsigned char *>(pxStaticMessage->m_pData);
    }
    static const unsigned char *GetExpressionChunkDataPtr(const Asura_Message *pxMessage);
private:
    static const unsigned int uCURRENT_CHUNK_VERSION;
};
