#pragma once

class Asura_Chunk_Stream;
class Asura_StaticMessageBlock;
class Asura_StaticMessageNode;
template<typename T> struct Asura_Default_Hash;
template<typename TKey, typename TVal, typename THash> class Asura_Collection_HashTable;

#define ASURA_STATICMESSAGE_MAXDELAYEDMESSAGES 100 // guess: the name the target's assert strings give the bound

































struct Asura_StaticMessage {
    // match: 0x00DA7D90
    // Asura_StaticMessage::Asura_StaticMessage
    Asura_StaticMessage() { Initialise(); }
    /* 0x0000 */ unsigned short m_usMsgID;
    /* 0x0002 */ unsigned short m_usDataSize;
    /* 0x0004 */ unsigned int m_uSendTo;
    /* 0x0008 */ void *m_pData;
    /* 0x000C */ float m_fDelay;
    /* 0x0010 */ float m_fProbability;
    /* 0x0014 */ unsigned int m_uFlags;








    // match: 0x00DA7DF0
    // Asura_StaticMessage::Initialise
    void Initialise()
    {
        m_usMsgID = 0;
        m_usDataSize = 0;
        m_uSendTo = 0;
        m_pData = NULL;
        m_fDelay = 0.0f;
        m_fProbability = 1.0f;
        m_uFlags = 0;




    }
    void AllocateMessageData(unsigned int uSize, bool bZero);
    void DeallocateMessageData();




    // match: 0x00DA6700
    // Asura_StaticMessage::IsRandom
    bool IsRandom() const { return m_fProbability != 1.0f; }
    void Copy(const Asura_StaticMessage *pxMessageToCopy);
};


class Asura_DelayedStaticMessage {
public:
    void SetMessage(const Asura_StaticMessage *pxStaticMessage);
    void DeallocateMessage();
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    /* 0x0000 */ Asura_StaticMessage *m_pxStaticMessage;
    /* 0x0004 */ unsigned int m_uMessageIndex;
    /* 0x0008 */ float m_fDelay;
    /* 0x000C */ unsigned int m_uFromGuid;
};

class Asura_StaticMessage_Handler {
public:
    Asura_StaticMessage_Handler();
    ~Asura_StaticMessage_Handler();
    void Initialise();
    void Shutdown();
    void Reset();
    void SetupStorageSpace(unsigned int uNumberOfMessageBlocks);
    const Asura_StaticMessageBlock *GetMessageBlock(unsigned short usID);
    void ResetDelayedMessages();
    void Update();
    int GetNumDelayedMessages() const;
    int GetNumDelayedMessagesBeingSent() const;
    static void SendMessageA(const Asura_StaticMessage *pxStaticMessage, unsigned int uFrom);
    void QueueMessage(const Asura_StaticMessage *pxStaticMessage, unsigned int uFrom, unsigned int uMessageIndex, float fExtraDelay);
    friend class Asura_Chunk_StaticMessages; friend class Asura_Chunk_StaticMessages_InGame; // guess: Asura_Chunk_Entity.cpp's chunk processors read the handler's private delayed-message members
private:
    static int DelayedMessageSort(const void *p1, const void *p2);
    /* 0x0000 */ unsigned int m_uNumberOfMessageBlocks;
    /* 0x0004 */ Asura_StaticMessageBlock *m_pxMessageBlocks;
    /* 0x0008 */ int m_iNumDelayedMessages;
    /* 0x000C */ int m_iNumDelayedMessagesBeingSent;
    /* 0x0010 */ Asura_DelayedStaticMessage m_xDelayedMessages[ASURA_STATICMESSAGE_MAXDELAYEDMESSAGES];
};






















































































class Asura_StaticMessage_System {
public:
    static void Initialise();
    static void Shutdown();
    static void Reset();
    static void ResetDelayedMessages();
    // match: 0x00D803D0
    // Asura_StaticMessage_System::GetMessageBlock
    static const Asura_StaticMessageBlock *GetMessageBlock(unsigned short usID)
    {
        return GetCurrentHandler().GetMessageBlock(usID);
    }
    static void Update();
    static void RegisterStaticMessages();
    static void Project_RegisterStaticMessages();
    static Asura_StaticMessageNode *GetMessageNode(int iMessageID);
    static const Asura_Collection_HashTable<int, Asura_StaticMessageNode *, Asura_Default_Hash<int> > &GetMessageNodes();




















    // match: 0x00C26240
    // Asura_StaticMessage_System::GetCurrentHandler
    static Asura_StaticMessage_Handler &GetCurrentHandler() { return s_xHandler; }
    static bool ShouldSendMessage(const Asura_StaticMessage *pxMessage);
    static void SetMessageFilterCallback(bool (__cdecl *pfnCallback)(const Asura_StaticMessage *));
private:
    static Asura_StaticMessage_Handler s_xHandler;
    static Asura_Collection_HashTable<int, Asura_StaticMessageNode *, Asura_Default_Hash<int> > s_xStaticMessageNodes;
};
