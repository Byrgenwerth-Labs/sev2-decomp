#include "Entity/Asura_Entity_StaticMessageBlock.h"
#include "Entity/Asura_StaticMessageBlock.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"

// match: 0x00D80120
Asura_Entity_StaticMessageBlock::Asura_Entity_StaticMessageBlock()
{
    m_usBlockIndex = 0xFFFF;
}

// match: 0x00D80170
void Asura_Entity_StaticMessageBlock::ReadFromChunkStream(Asura_Chunk_Stream &xStream, bool bConvertingOldData)
{
    if (bConvertingOldData)
    {
        unsigned short usBlockID;
        xStream >> usBlockID;
        m_usBlockIndex = 0xFFFF;
    }
    else
    {
        xStream >> m_usBlockIndex;
    }
}

// match: 0x00D80230
void Asura_Entity_StaticMessageBlock::SkipInChunkStream(Asura_Chunk_Stream &xStream, bool bConvertingOldData)
{
    xStream.Skip(sizeof(unsigned short));
}

// match: 0x00D80290
void Asura_Entity_StaticMessageBlock::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << m_usBlockIndex;
}

// match: 0x00D802F0
void Asura_Entity_StaticMessageBlock::SendMessages(unsigned int uFrom, float fDelay) const
{
    const Asura_StaticMessageBlock *pxBlock = GetMessageBlock();
    if (pxBlock)
    {
        pxBlock->SendMessages(uFrom, fDelay);
    }
}

// match: 0x00D80430
unsigned int Asura_Entity_StaticMessageBlock::GetNumberOfMessagesInBlock() const
{
    const Asura_StaticMessageBlock *pxBlock = GetMessageBlock();
    return pxBlock ? pxBlock->GetNumberOfMessagesInBlock() : 0;
}

// match: 0x00D80500
const Asura_StaticMessage *Asura_Entity_StaticMessageBlock::GetMessagePointer(unsigned int uIndex) const
{
    const Asura_StaticMessageBlock *pxBlock = GetMessageBlock();
    return pxBlock ? pxBlock->GetMessagePointer(uIndex) : NULL;
}
