#pragma once

class Asura_Chunk_Stream;
struct Asura_StaticMessage;
class Asura_StaticMessageBlock;
class Asura_StaticMessageNode;

template<typename T> struct Asura_Default_Hash;
template<typename TKey, typename TVal, typename THash> class Asura_Collection_HashTable;

class Asura_DelayedStaticMessage {
public:
    void SetMessage(const Asura_StaticMessage *pxMessage);
    void DeallocateMessage();
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;

    Asura_StaticMessage *m_pxStaticMessage;
    unsigned int m_uMessageIndex;
    float m_fDelay;
    unsigned int m_uFromGuid;
};

class Asura_StaticMessage_Handler {
public:
    Asura_StaticMessage_Handler();
    ~Asura_StaticMessage_Handler();

    void Initialise();
    void Shutdown();
    void Reset();
    void SetupStorageSpace(unsigned int uNumBlocks);
    const Asura_StaticMessageBlock *GetMessageBlock(unsigned short usBlockIndex);
    void ResetDelayedMessages();
    void Update();
    int GetNumDelayedMessages() const;
    int GetNumDelayedMessagesBeingSent() const;
    static void SendMessage(const Asura_StaticMessage *pxMessage, unsigned int uFromGuid);
    void QueueMessage(const Asura_StaticMessage *pxMessage, unsigned int uMessageIndex, unsigned int uFromGuid, float fDelay);
    friend class Asura_Chunk_StaticMessages; friend class Asura_Chunk_StaticMessages_InGame;
private:
    static int DelayedMessageSort(const void *pA, const void *pB);

    unsigned int m_uNumberOfMessageBlocks;
    Asura_StaticMessageBlock *m_pxMessageBlocks;
    int m_iNumDelayedMessages;
    int m_iNumDelayedMessagesBeingSent;
    Asura_DelayedStaticMessage m_xDelayedMessages[100];
};

class Asura_StaticMessage_System {
public:
    static void Initialise();
    static void Shutdown();
    static void Reset();
    static void ResetDelayedMessages();

    // match: 0x00D803D0
    // Asura_StaticMessage_System::GetMessageBlock
    static const Asura_StaticMessageBlock *GetMessageBlock(unsigned short usBlockIndex)
    {
        return GetCurrentHandler().GetMessageBlock(usBlockIndex);
    }

    static void Update();
    static void RegisterStaticMessages();
    static void Project_RegisterStaticMessages();
    static Asura_StaticMessageNode *GetMessageNode(int iMessageID);
    static const Asura_Collection_HashTable<int, Asura_StaticMessageNode *, Asura_Default_Hash<int> > &GetMessageNodes();
    static Asura_StaticMessage_Handler &GetCurrentHandler();
    static bool ShouldSendMessage(const Asura_StaticMessage *pxMessage);
    static void SetMessageFilterCallback(bool (__cdecl *pfnCallback)(const Asura_StaticMessage *));

private:
    static Asura_StaticMessage_Handler s_xHandler;
    static Asura_Collection_HashTable<int, Asura_StaticMessageNode *, Asura_Default_Hash<int> > s_xStaticMessageNodes;
};













































































































































































// match: 0x00C26240
inline Asura_StaticMessage_Handler &Asura_StaticMessage_System::GetCurrentHandler() { return Asura_StaticMessage_System::s_xHandler; }
