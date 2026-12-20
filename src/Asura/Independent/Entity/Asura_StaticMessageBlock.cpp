#include "Entity/Asura_StaticMessageBlock.h"
#include "Entity/Asura_StaticMessage_System.h"
#include "ChunkSystem/Asura_Chunk_StaticMessages.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"

static const int iASURA_STATICMESSAGEBLOCK_VERSION = 1;





























// match: 0x00DA8F20
Asura_StaticMessageBlock::Asura_StaticMessageBlock()
{
    m_uNumMessages = 0;
    m_pxMessages = NULL;
}









// match: 0x00DA8F70
Asura_StaticMessageBlock::~Asura_StaticMessageBlock()
{
    for (unsigned int i = 0; i < m_uNumMessages; ++i)
    {
        m_pxMessages[i].DeallocateMessageData();
    }
    delete[] m_pxMessages;
    m_pxMessages = NULL;
}































































// match: 0x00DA9020
// stop: MATCH? repeated ucIgnore statics (tool gap)
void Asura_StaticMessageBlock::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    ASURA_ASSERT(m_uNumMessages == 0, "Calling ReadFromChunkStream on a non-empty Asura_StaticMessageBlock");

    int iVersion;
    xStream >> iVersion;
    ASURA_ASSERTF(iVersion <= iASURA_STATICMESSAGEBLOCK_VERSION, "Unexpected version %d for static message block.", iVersion);

    int iMessageVersion;
    xStream >> iMessageVersion;

    unsigned int uChunkFlags;
    xStream >> uChunkFlags;

    xStream >> m_uNumMessages;

    if (m_uNumMessages != 0)
    {
        m_pxMessages = new Asura_StaticMessage[m_uNumMessages];
    }

    bool bHasToolsData = (uChunkFlags & Asura_Chunk_StaticMessages::ChunkFlag_HasToolsData) ? true : false;

    for (unsigned int i = 0; i < m_uNumMessages; ++i)
    {
        Asura_Chunk_StaticMessages::ReadSingleMessageFromChunkStream(iMessageVersion, xStream, &m_pxMessages[i], bHasToolsData);
    }

    if (bHasToolsData && iVersion >= 1)
    {
        xStream.Skip(sizeof(unsigned int));
    }
}








































































































// match: 0x00DA9350
Asura_StaticMessage *Asura_StaticMessageBlock::GetMessagePointer(unsigned int uIndex)
{












    ASURA_ASSERTF(uIndex<m_uNumMessages, "Invalid index for static message block: %d (maximum %d).", uIndex, m_uNumMessages);
    return &m_pxMessages[uIndex];
}


// match: 0x00DA9430
const Asura_StaticMessage *Asura_StaticMessageBlock::GetMessagePointer(unsigned int uIndex) const
{












    ASURA_ASSERTF(uIndex<m_uNumMessages, "Invalid index for static message block: %d (maximum %d).", uIndex, m_uNumMessages);
    return &m_pxMessages[uIndex];
}


















// match: 0x00DA9510
void Asura_StaticMessageBlock::AddMessage(const Asura_StaticMessage &xMessage)
{


    Asura_StaticMessage *pxMessages = new Asura_StaticMessage[m_uNumMessages + 1];

    for (unsigned int i = 0; i < m_uNumMessages; ++i)
    {
        pxMessages[i] = m_pxMessages[i];
    }
    pxMessages[m_uNumMessages] = xMessage;

    delete[] m_pxMessages;
    m_pxMessages = pxMessages;
    ++m_uNumMessages;
}










// match: 0x00DA96F0
void Asura_StaticMessageBlock::DeleteMessage(unsigned int uIndex)
{
    ASURA_ASSERT(uIndex < m_uNumMessages, "");
    m_pxMessages[uIndex].DeallocateMessageData();

    for (unsigned int i = uIndex; i < m_uNumMessages - 1; ++i)
    {
        m_pxMessages[i] = m_pxMessages[i + 1];
    }

    --m_uNumMessages;
}










// match: 0x00DA9840
void Asura_StaticMessageBlock::DeleteAllMessages()
{
    for (unsigned int i = 0; i < m_uNumMessages; ++i)
    {
        m_pxMessages[i].DeallocateMessageData();
    }
    delete[] m_pxMessages;
    m_pxMessages = NULL;
    m_uNumMessages = 0;
}









// match: 0x00DA9900
void Asura_StaticMessageBlock::AllocateMessages(unsigned int uNumMessages)
{
    ASURA_ASSERT(!m_uNumMessages, "Not expecting AllocateMessages() to be called on a message block that already has messages");
    m_uNumMessages = uNumMessages;
    if (m_uNumMessages)
    {


        m_pxMessages = new Asura_StaticMessage[m_uNumMessages];
    }
    else
    {
        m_pxMessages = NULL;
    }
}

// match: 0x00DA9A80
void Asura_StaticMessageBlock::SendMessages(unsigned int uFrom, float fDelay, Asura_StaticMessage_Handler *pxHandler) const
{
    ASURA_ASSERT(pxHandler, "No static message handler?");
    if (!pxHandler)
    {
        pxHandler = &Asura_StaticMessage_System::GetCurrentHandler();
    }

    const Asura_StaticMessage *pxStaticMessage = m_pxMessages;
    for (unsigned int i = 0; i < m_uNumMessages; ++i, ++pxStaticMessage)
    {
        if (!Asura_StaticMessage_System::ShouldSendMessage(pxStaticMessage))
        {
            continue;
        }

        if (pxStaticMessage->m_fDelay + fDelay > 0.0f)
        {
            pxHandler->QueueMessage(pxStaticMessage, uFrom, i, fDelay);
        }
        else
        {
            Asura_StaticMessage_Handler::SendMessage(pxStaticMessage, uFrom);
        }
    }
}

// match: 0x00DA9BE0
void Asura_StaticMessageBlock::SendMessages(unsigned int uFrom, float fDelay) const
{
    SendMessages(uFrom, fDelay, &Asura_StaticMessage_System::GetCurrentHandler());
}
