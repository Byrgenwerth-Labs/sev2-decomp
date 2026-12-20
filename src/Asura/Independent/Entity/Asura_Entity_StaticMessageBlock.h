#pragma once

#include "Entity/Asura_StaticMessage_System.h"

class Asura_Chunk_Stream;
struct Asura_StaticMessage;
class Asura_StaticMessageBlock;

class Asura_Entity_StaticMessageBlock {
public:
    Asura_Entity_StaticMessageBlock();
    void SendMessages(unsigned int uFrom, float fDelay) const;
    unsigned int GetNumberOfMessagesInBlock() const;
    const Asura_StaticMessage *GetMessagePointer(unsigned int uIndex) const;
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream, bool bConvertingOldData);
    void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    static void SkipInChunkStream(Asura_Chunk_Stream &xStream, bool bConvertingOldData);

    // match: 0x00D80370
    // Asura_Entity_StaticMessageBlock::GetMessageBlock
    const Asura_StaticMessageBlock *GetMessageBlock() const
    {
        return Asura_StaticMessage_System::GetMessageBlock(m_usBlockIndex);
    }

private:
    unsigned short m_usBlockIndex;
};

// pdbx: 0x14DCE, 4 bytes
struct Asura_EventAndMessage {
    /* 0x0000 */ unsigned short m_usEventID;
    /* 0x0002 */ Asura_Entity_StaticMessageBlock m_xMessageBlock;
};
