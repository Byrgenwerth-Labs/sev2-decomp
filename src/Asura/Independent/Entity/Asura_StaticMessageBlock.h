#pragma once

class Asura_Chunk_Stream;
struct Asura_StaticMessage;
class Asura_StaticMessage_Handler;

class Asura_StaticMessageBlock {
public:
    Asura_StaticMessageBlock(unsigned int uNumMessages);
    Asura_StaticMessageBlock();
    ~Asura_StaticMessageBlock();

    void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    void ReadOldStaticMessageChunkFromChunkStream(Asura_Chunk_Stream &xStream, unsigned int uVersion, bool bOld);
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
    unsigned int m_uNumMessages;
    Asura_StaticMessage *m_pxMessages;
};
