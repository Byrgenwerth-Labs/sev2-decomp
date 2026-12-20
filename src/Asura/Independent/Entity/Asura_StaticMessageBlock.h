#pragma once

class Asura_Chunk_Stream;
class Asura_StaticMessage_Handler;

struct Asura_StaticMessage {
    Asura_StaticMessage();

    unsigned short m_usMsgID;
    unsigned short m_usDataSize;
    unsigned int m_uSendTo;
    void *m_pData;
    float m_fDelay;
    float m_fProbability;
    unsigned int m_uFlags;

    void Initialise();
    void AllocateMessageData(unsigned int uSize, bool bZero);
    void DeallocateMessageData();
    bool IsRandom() const;
    void Copy(const Asura_StaticMessage *pxOther);
};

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
