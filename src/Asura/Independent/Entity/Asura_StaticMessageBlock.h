#pragma once

#include "Asura_StaticMessage_System.h"

class Asura_Chunk_Stream;










































class Asura_StaticMessageBlock {
public:
    Asura_StaticMessageBlock();
    Asura_StaticMessageBlock(unsigned int uNumMessages);
    ~Asura_StaticMessageBlock();
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    // match: 0x00D804C0
    // Asura_StaticMessageBlock::GetNumberOfMessagesInBlock
    unsigned int GetNumberOfMessagesInBlock() const { return m_uNumMessages; }
    const Asura_StaticMessage *GetMessagePointer(unsigned int uIndex) const;
    Asura_StaticMessage *GetMessagePointer(unsigned int uIndex);
    void SendMessages(unsigned int uSenderGuid, float fDelay) const;
    void SendMessages(unsigned int uSenderGuid, float fDelay, Asura_StaticMessage_Handler *pxHandler) const;
    void AddMessage(const Asura_StaticMessage &xMessage);
    void DeleteMessage(unsigned int uIndex);
    void DeleteAllMessages();
    void AllocateMessages(unsigned int uNumMessages);
private:
    /* 0x0000 */ unsigned int m_uNumMessages;
    /* 0x0004 */ Asura_StaticMessage *m_pxMessages;
};
