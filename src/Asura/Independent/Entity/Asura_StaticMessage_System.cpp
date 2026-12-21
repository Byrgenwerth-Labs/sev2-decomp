#include "Entity/Asura_StaticMessage_System.h"
#include "Entity/Asura_StaticMessageBlock.h"
#include "Entity/StaticMessages/Asura_StaticMessage_ClassesBase.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Collections/Asura_Collection_HashTable.h"
#include "Collections/Asura_Iterator_HashTable.h"
#include "Core/Asura_Timers.h"
#include "Core/Asura_Maths.h"
#include "Core/Memory/Asura_Mem.h"
#include "Debugging/Asura_Assert.h"
#include "Network/Asura_Message.h"
#include "Network/Asura_Network.h"
#include "Entity/Asura_Entity_Renderable.h"

#define ASURA_STATICMESSAGE_MAXDELAYEDMESSAGES 100

bool (*g_pfnMessageFilterCallback)(const Asura_StaticMessage *) = NULL;





























// data: 0x01BA2210
Asura_StaticMessage_Handler Asura_StaticMessage_System::s_xHandler;











// data: 0x01BA2860
Asura_Collection_HashTable<int, Asura_StaticMessageNode *, Asura_Default_Hash<int> > Asura_StaticMessage_System::s_xStaticMessageNodes(128);



// match: 0x00DA6380
// Asura_StaticMessage_System::Initialise
void Asura_StaticMessage_System::Initialise()
{


    Asura_StaticMessage_System::s_xHandler.Initialise();


    Asura_StaticMessage_System::RegisterStaticMessages();
}
// match: 0x00DA63E0
// Asura_StaticMessage_System::Shutdown
void Asura_StaticMessage_System::Shutdown()
{



    Asura_StaticMessage_System::s_xHandler.Shutdown();

    Asura_Iterator_HashTable<Asura_Collection_HashTable<int, Asura_StaticMessageNode *, Asura_Default_Hash<int> >, Asura_StaticMessageNode *, Asura_CollectionNode_HashTable<int, Asura_StaticMessageNode *> > xIt = Asura_StaticMessage_System::s_xStaticMessageNodes.GetBegin();
    for (; !xIt.IsDone(); xIt.Next()) {
        delete xIt.GetData();
    }
    Asura_StaticMessage_System::s_xStaticMessageNodes.Clear();
}




// match: 0x00DA6510
// Asura_StaticMessage_System::Reset
void Asura_StaticMessage_System::Reset()
{





    Asura_StaticMessage_System::s_xHandler.Reset();

}
// match: 0x00DA6560
// Asura_StaticMessage_System::Update
void Asura_StaticMessage_System::Update()
{




    Asura_StaticMessage_System::GetCurrentHandler().Update();

}



// match: 0x00DA65B0
// Asura_StaticMessage_System::ResetDelayedMessages
void Asura_StaticMessage_System::ResetDelayedMessages()
{





    Asura_StaticMessage_System::s_xHandler.ResetDelayedMessages();

}














































































































// match: 0x00DA6600
// Asura_StaticMessage_System::ShouldSendMessage
bool Asura_StaticMessage_System::ShouldSendMessage(const Asura_StaticMessage *pxMessage)
{




    if (pxMessage->IsRandom() && Asura_Random::GetFloat() > pxMessage->m_fProbability) {

        return false;
    }

    if (g_pfnMessageFilterCallback != NULL && !g_pfnMessageFilterCallback(pxMessage)) {

        return false;
    }

    return true;
}
// match: 0x00DA6780
// Asura_StaticMessage_System::SetMessageFilterCallback
void Asura_StaticMessage_System::SetMessageFilterCallback(bool (__cdecl *pfnCallback)(const Asura_StaticMessage *))
{
    g_pfnMessageFilterCallback = pfnCallback;
}











































// match: 0x00DA67C0
// Asura_StaticMessage_Handler::Asura_StaticMessage_Handler
Asura_StaticMessage_Handler::Asura_StaticMessage_Handler()
{



    m_iNumDelayedMessages = 0;
    m_iNumDelayedMessagesBeingSent = 0;
}

// match: 0x00DA6820
// Asura_StaticMessage_Handler::~Asura_StaticMessage_Handler
Asura_StaticMessage_Handler::~Asura_StaticMessage_Handler()
{


}

// match: 0x00DA6860
// Asura_StaticMessage_Handler::Initialise
void Asura_StaticMessage_Handler::Initialise()
{
    m_uNumberOfMessageBlocks = 0u;
    m_pxMessageBlocks = NULL;

    m_iNumDelayedMessages = 0;
    m_iNumDelayedMessagesBeingSent = 0;
}

// match: 0x00DA68D0
// Asura_StaticMessage_Handler::Shutdown
void Asura_StaticMessage_Handler::Shutdown()
{
    ResetDelayedMessages();
    if (m_pxMessageBlocks != NULL) {
        delete[] m_pxMessageBlocks;
        m_pxMessageBlocks = NULL;
        m_uNumberOfMessageBlocks = 0u;
    }
}



// match: 0x00DA6A60
// Asura_StaticMessage_Handler::Reset
void Asura_StaticMessage_Handler::Reset()
{
    Shutdown();
    Initialise();
}
// match: 0x00DA6AC0
// Asura_StaticMessage_Handler::ResetDelayedMessages
void Asura_StaticMessage_Handler::ResetDelayedMessages()
{
    int i;
    i = 0;
    for (; i < m_iNumDelayedMessages; i = i + 1) {
        m_xDelayedMessages[i].DeallocateMessage();
    }
    m_iNumDelayedMessages = 0;
    m_iNumDelayedMessagesBeingSent = 0;
}
// match: 0x00DA6B60
void Asura_StaticMessage_Handler::Update()
{
    float fTime = Asura_Timers::GetGameTimeSlice();

    ASURA_ASSERTF(m_iNumDelayedMessages <= ASURA_STATICMESSAGE_MAXDELAYEDMESSAGES, "Number of Delayed Messages is too high. Max %d, count %d", ASURA_STATICMESSAGE_MAXDELAYEDMESSAGES, m_iNumDelayedMessages);

    m_iNumDelayedMessagesBeingSent = 0;

    Asura_DelayedStaticMessage *pxDelayedMessage;
    pxDelayedMessage = m_xDelayedMessages;
    for (int i = 0; i < m_iNumDelayedMessages; ) {

        pxDelayedMessage->m_fDelay = pxDelayedMessage->m_fDelay - fTime;
        if (0.0f >= pxDelayedMessage->m_fDelay) {
            Asura_DelayedStaticMessage xTemp;



            xTemp = *pxDelayedMessage;

            m_iNumDelayedMessages = m_iNumDelayedMessages - 1;
            *pxDelayedMessage = m_xDelayedMessages[m_iNumDelayedMessages]; m_xDelayedMessages[m_iNumDelayedMessages].m_pxStaticMessage = NULL;
            ASURA_ASSERTF(m_iNumDelayedMessages <= ASURA_STATICMESSAGE_MAXDELAYEDMESSAGES, "Number of Delayed Messages is too high. Max %d, count %d", ASURA_STATICMESSAGE_MAXDELAYEDMESSAGES, m_iNumDelayedMessages);

            m_iNumDelayedMessagesBeingSent = m_iNumDelayedMessagesBeingSent + 1;
            m_xDelayedMessages[ASURA_STATICMESSAGE_MAXDELAYEDMESSAGES - m_iNumDelayedMessagesBeingSent] = xTemp;


        } else {

            i = i + 1;
            pxDelayedMessage = pxDelayedMessage + 1;
        }
    }



    if (m_iNumDelayedMessagesBeingSent != 0) {

        pxDelayedMessage = &m_xDelayedMessages[ASURA_STATICMESSAGE_MAXDELAYEDMESSAGES - m_iNumDelayedMessagesBeingSent];

        qsort(pxDelayedMessage, m_iNumDelayedMessagesBeingSent, sizeof(Asura_DelayedStaticMessage), Asura_StaticMessage_Handler::DelayedMessageSort);

        while (m_iNumDelayedMessagesBeingSent != 0) {

            m_iNumDelayedMessagesBeingSent = m_iNumDelayedMessagesBeingSent - 1;


            Asura_StaticMessage *pxStaticMessage;
            pxStaticMessage = pxDelayedMessage->m_pxStaticMessage;
            pxDelayedMessage->m_pxStaticMessage = NULL;
            if (pxStaticMessage != NULL) {




                Asura_StaticMessage_Handler::SendMessageA(pxStaticMessage, pxDelayedMessage->m_uFromGuid);



                pxStaticMessage->DeallocateMessageData();
                delete pxStaticMessage;
            }

            pxDelayedMessage = pxDelayedMessage + 1;
        }
    }
}
// match: 0x00DA6F30
int Asura_StaticMessage_Handler::DelayedMessageSort(const void *p1, const void *p2) // Asura_StaticMessage_Handler::DelayedMessageSort
{
    const Asura_DelayedStaticMessage *pxDelayedMessage1 = static_cast<const Asura_DelayedStaticMessage *>(p1);
    const Asura_DelayedStaticMessage *pxDelayedMessage2 = static_cast<const Asura_DelayedStaticMessage *>(p2);



    if (pxDelayedMessage2->m_fDelay > pxDelayedMessage1->m_fDelay) return -1;
    if (pxDelayedMessage1->m_fDelay > pxDelayedMessage2->m_fDelay) return 1;
    if (pxDelayedMessage1->m_uMessageIndex < pxDelayedMessage2->m_uMessageIndex) return -1;
    if (pxDelayedMessage1->m_uMessageIndex > pxDelayedMessage2->m_uMessageIndex) return 1;

    return 0;
}
// match: 0x00DA6FE0
// Asura_StaticMessage_Handler::QueueMessage
void Asura_StaticMessage_Handler::QueueMessage(const Asura_StaticMessage *pxStaticMessage, unsigned int uFrom, unsigned int uMessageIndex, float fExtraDelay)
{
    bool bHasDisplacedMessage = false;
    Asura_DelayedStaticMessage xDisplacedMessage = { NULL, 0u, 0.0f, 0u };

    Asura_DelayedStaticMessage *pxNewDelayedMessage;
    pxNewDelayedMessage = NULL;

    ASURA_ASSERTF(m_iNumDelayedMessages <= ASURA_STATICMESSAGE_MAXDELAYEDMESSAGES, "Number of Delayed Messages is too high. Max %d, count %d", ASURA_STATICMESSAGE_MAXDELAYEDMESSAGES, m_iNumDelayedMessages);

    if (m_iNumDelayedMessages + m_iNumDelayedMessagesBeingSent < ASURA_STATICMESSAGE_MAXDELAYEDMESSAGES) {

        pxNewDelayedMessage = &m_xDelayedMessages[m_iNumDelayedMessages++];
        ASURA_ASSERTF(m_iNumDelayedMessages <= ASURA_STATICMESSAGE_MAXDELAYEDMESSAGES, "Number of Delayed Messages is too high. Max %d, count %d", ASURA_STATICMESSAGE_MAXDELAYEDMESSAGES, m_iNumDelayedMessages);

    } else {

        ASURA_ASSERT(0, "Too many delayed messages already stored up.\nASURA_STATICMESSAGE_MAXDELAYEDMESSAGES may need to be changed for this project.");



        Asura_DelayedStaticMessage *pxDelayedMessage;
        pxDelayedMessage = m_xDelayedMessages;
        Asura_DelayedStaticMessage *pxMessageToReplace = NULL;
        float fLowestDelay = pxStaticMessage->m_fDelay + fExtraDelay;

        for (int i = 0; i < m_iNumDelayedMessages; i = i + 1, pxDelayedMessage++) {

            if (fLowestDelay > pxDelayedMessage->m_fDelay) {

                fLowestDelay = pxDelayedMessage->m_fDelay;
                pxMessageToReplace = pxDelayedMessage;
            }
        }

        if (pxMessageToReplace != NULL) {


            xDisplacedMessage = *pxMessageToReplace;
            pxMessageToReplace->m_pxStaticMessage = NULL;
            bHasDisplacedMessage = true;

            pxNewDelayedMessage = pxMessageToReplace;
        }
    }

    if (pxNewDelayedMessage == NULL) {


        Asura_StaticMessage_Handler::SendMessageA(pxStaticMessage, uFrom);
        return;
    }


    pxNewDelayedMessage->SetMessage(pxStaticMessage);
    pxNewDelayedMessage->m_uMessageIndex = uMessageIndex;
    pxNewDelayedMessage->m_uFromGuid = uFrom;
    pxNewDelayedMessage->m_fDelay = pxStaticMessage->m_fDelay + fExtraDelay;

















    if (bHasDisplacedMessage) {
        const Asura_StaticMessage *pxDisplacedStaticMessage;
        pxDisplacedStaticMessage = xDisplacedMessage.m_pxStaticMessage;
        if (pxDisplacedStaticMessage != NULL) {

            Asura_StaticMessage_Handler::SendMessageA(pxDisplacedStaticMessage, xDisplacedMessage.m_uFromGuid);
        }
        xDisplacedMessage.DeallocateMessage();
    }
}



// match: 0x00DA73C0
// Asura_StaticMessage_Handler::SendMessageA
void Asura_StaticMessage_Handler::SendMessageA(const Asura_StaticMessage *pxStaticMessage, unsigned int uFrom)
{
    ASURA_ASSERT(!Asura_Entity_Renderable::IsRenderableBVHInUse(), "Static messages being sent while the renderable BVH is in use.\nPossible cause of subsequent BVH asserts.");
    Asura_Message *pxMessage;












    pxMessage = Asura_Network::CreateMessage(pxStaticMessage->m_usMsgID, pxStaticMessage->m_usDataSize, 0, NULL);
    if (pxMessage != NULL) {

        pxMessage->To = pxStaticMessage->m_uSendTo;
        pxMessage->From = uFrom;
        if (pxStaticMessage->m_usDataSize) {

            Asura_Mem::Copy(pxMessage->GetData(), pxStaticMessage->m_pData, pxStaticMessage->m_usDataSize);
        }





        Asura_Network::Send(pxMessage, true, true);
    }





}





// match: 0x00DA75B0
// Asura_StaticMessage_Handler::SetupStorageSpace
void Asura_StaticMessage_Handler::SetupStorageSpace(unsigned int uNumberOfMessageBlocks)
{
    ASURA_ASSERT(!m_pxMessageBlocks, "Storage already alocated.");

    m_uNumberOfMessageBlocks = uNumberOfMessageBlocks;
    if (m_uNumberOfMessageBlocks != 0) {

        m_pxMessageBlocks = new Asura_StaticMessageBlock[m_uNumberOfMessageBlocks];
    }
}
// match: 0x00DA7750
const Asura_StaticMessageBlock *Asura_StaticMessage_Handler::GetMessageBlock(unsigned short usID) // Asura_StaticMessage_Handler::GetMessageBlock
{
    if (usID == 65535) return NULL;

    ASURA_ASSERT(usID < m_uNumberOfMessageBlocks, "Invalid message block index");

    if (usID < m_uNumberOfMessageBlocks)
    {
        return &m_pxMessageBlocks[usID];
    }
    else
    {
        return NULL;
    }
}







// match: 0x00DA7840
// Asura_StaticMessage::AllocateMessageData
void Asura_StaticMessage::AllocateMessageData(unsigned int uSize, bool bZero)
{
    ASURA_ASSERT(!m_pData, "Message data already allocated");

    m_usDataSize = static_cast<unsigned short>(uSize);
    if (m_usDataSize) {

        m_pData = new char[m_usDataSize];
        if (bZero) {

            Asura_Mem::Set(m_pData, 0, m_usDataSize);
        }

        return;
    }
    m_pData = NULL;

}
// match: 0x00DA7980
void Asura_StaticMessage::DeallocateMessageData() // Asura_StaticMessage::DeallocateMessageData
{
    if (m_pData != NULL) {

        if (!m_usDataSize && m_pData != NULL) {

            ASURA_ASSERT(false, "Static-message has zero data-size but data-pointer is not NULL - ignoring deletion to prevent crash.");

        } else {

            delete[] static_cast<char *>(m_pData);
        }

        m_pData = NULL;
        m_usDataSize = 0;
    }
}
// match: 0x00DA7A90
void Asura_StaticMessage::Copy(const Asura_StaticMessage *pxMessageToCopy) // Asura_StaticMessage::Copy
{
    if (this == pxMessageToCopy) return;

    if (!m_usDataSize && m_pData != NULL) {

        ASURA_ASSERT(false, "Static-message has zero data-size but data-pointer is not NULL - ignoring deletion to prevent crash.");

    } else {

        delete[] static_cast<char *>(m_pData);
        m_pData = NULL;
    }

    m_usMsgID = pxMessageToCopy->m_usMsgID;
    m_usDataSize = pxMessageToCopy->m_usDataSize;
    m_uSendTo = pxMessageToCopy->m_uSendTo;
    m_fDelay = pxMessageToCopy->m_fDelay;
    m_fProbability = pxMessageToCopy->m_fProbability;
    m_uFlags = pxMessageToCopy->m_uFlags;




    if (m_usDataSize) {

        m_pData = new char[m_usDataSize];
        Asura_Mem::Copy(m_pData, pxMessageToCopy->m_pData, m_usDataSize);

        return;
    }
    m_pData = NULL;

}























// match: 0x00DA7C70
// Asura_DelayedStaticMessage::SetMessage
void Asura_DelayedStaticMessage::SetMessage(const Asura_StaticMessage *pxStaticMessage)
{
    ASURA_ASSERT(!m_pxStaticMessage, "Already have a message set for this delayed message");

    m_pxStaticMessage = new Asura_StaticMessage;
    m_pxStaticMessage->Copy(pxStaticMessage);
}
// match: 0x00DA7E90
// Asura_DelayedStaticMessage::DeallocateMessage
void Asura_DelayedStaticMessage::DeallocateMessage()
{
    if (m_pxStaticMessage != NULL) {
        m_pxStaticMessage->DeallocateMessageData();
        delete m_pxStaticMessage;
        m_pxStaticMessage = NULL;
    }
}
// match: 0x00DA7F20
void Asura_DelayedStaticMessage::ReadFromChunkStream(Asura_Chunk_Stream &xStream) // Asura_DelayedStaticMessage::ReadFromChunkStream
{
    m_pxStaticMessage = new Asura_StaticMessage;

    unsigned short usDataSize;
    xStream >> m_pxStaticMessage->m_usMsgID;
    xStream >> usDataSize;
    xStream >> m_pxStaticMessage->m_uSendTo;
    xStream >> m_pxStaticMessage->m_fDelay;
    xStream >> m_pxStaticMessage->m_fProbability;
    xStream >> m_pxStaticMessage->m_uFlags;

    if (usDataSize) {

        m_pxStaticMessage->AllocateMessageData(usDataSize, false);
        xStream.Read(usDataSize, m_pxStaticMessage->m_pData);
    }

    xStream >> m_fDelay;
    xStream >> m_uFromGuid;



}
// match: 0x00DA80F0
// Asura_DelayedStaticMessage::WriteToChunkStream
void Asura_DelayedStaticMessage::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << m_pxStaticMessage->m_usMsgID;
    xStream << m_pxStaticMessage->m_usDataSize;
    xStream << m_pxStaticMessage->m_uSendTo;
    xStream << m_pxStaticMessage->m_fDelay;
    xStream << m_pxStaticMessage->m_fProbability;
    xStream << m_pxStaticMessage->m_uFlags;
    if (m_pxStaticMessage->m_usDataSize) {
        xStream.Write(m_pxStaticMessage->m_usDataSize, m_pxStaticMessage->m_pData);
    }
    xStream << m_fDelay;
    xStream << m_uFromGuid;
}
