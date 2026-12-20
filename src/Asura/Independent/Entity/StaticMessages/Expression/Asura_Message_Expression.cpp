#include "Entity/StaticMessages/Expression/Asura_Message_Expression.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_Any_Expression.h"































// match: 0x00F57F70
// Asura_Message_Expression::Initialise
void Asura_Message_Expression::Initialise(Asura_StaticMessage *pxMessage)
{
}
// pdbx: overlap: the first line entry of Asura_Message_Expression::WriteToChunkStream is line 42, but line 39 is the first free one
// match: 0x00F57FB0
// Asura_Message_Expression::WriteToChunkStream
void Asura_Message_Expression::WriteToChunkStream(Asura_Chunk_Stream &xStream, const Asura_StaticMessage *pxStaticMessage) const
{
    xStream << 1u;
    const unsigned int uChunkDataSize = Asura_Message_Expression::GetExpressionChunkDataSize(pxStaticMessage);
    if (uChunkDataSize > 0u) {
        Asura_Chunk_Memory_Stream xMemoryStream(uChunkDataSize, Asura_Message_Expression::GetExpressionChunkDataPtr(pxStaticMessage));
        Asura_Any_Expression xExpression;
        xExpression.ReadFromChunkStream(xMemoryStream);
        xExpression.WriteToChunkStream(xStream);
    }
}

// match: 0x00F58190
void Asura_Message_Expression::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage)
{
    unsigned int uVersion;
    xStream >> uVersion;
    if (uVersion <= 1u) {
        unsigned int uChunkDataSize = Asura_Message_Expression::GetExpressionChunkDataSize(pxStaticMessage);
        if (uVersion == 0u) {



            ASURA_ASSERT(uChunkDataSize >= 4, "");
            uChunkDataSize -= 4;
            if (uChunkDataSize == 0) {
                pxStaticMessage->DeallocateMessageData();
            } else {
                pxStaticMessage->m_usDataSize = static_cast<unsigned short>(pxStaticMessage->m_usDataSize - 4);
            }
        }

        if (uChunkDataSize > 0u) {
            xStream.Read(uChunkDataSize, Asura_Message_Expression::GetExpressionChunkDataPtr(pxStaticMessage));
            if (uVersion == 0u) {
                const unsigned int u4ByteCeiling = (uChunkDataSize + 3) & 0xFFFFFFFC;
                const unsigned int uPadSize = u4ByteCeiling - uChunkDataSize;
                if (uPadSize > 0) {
                    xStream.SkipPadding(uPadSize);
                }
            }
        }
    }
}
