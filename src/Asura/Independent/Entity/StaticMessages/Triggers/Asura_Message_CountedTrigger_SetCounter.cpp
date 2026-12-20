#include "Entity/StaticMessages/Triggers/Asura_Message_CountedTrigger_SetCounter.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"





































// match: 0x00F56BD0
// Asura_Message_CountedTrigger_SetCounter::Initialise
void Asura_Message_CountedTrigger_SetCounter::Initialise(Asura_StaticMessage *pxMessage)
{
    m_iCounter = 0;
    m_bSendMessages = true;
    m_bSendInterveningMessages = true;
}


// match: 0x00F56C30
// Asura_Message_CountedTrigger_SetCounter::ReadFromChunkStream
void Asura_Message_CountedTrigger_SetCounter::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion <= 2u) {

        xStream >> m_iCounter;
        xStream >> m_bSendMessages;
        xStream >> m_bSendInterveningMessages;
        if (uVersion < 2u) {


            xStream.SkipPadding(2u);

        }
    }
} // pdbx: the closing brace's line entry is line 68
