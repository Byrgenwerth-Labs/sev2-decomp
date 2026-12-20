#include "Entity/StaticMessages/Triggers/Asura_Message_CountedTrigger_AddCounter.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"





































// match: 0x00F56990
// Asura_Message_CountedTrigger_AddCounter::Initialise
void Asura_Message_CountedTrigger_AddCounter::Initialise(Asura_StaticMessage *pxMessage)
{
    m_iChange = 0;
    m_bSendMessages = true;
    m_bSendInterveningMessages = true;
}


// match: 0x00F569F0
// Asura_Message_CountedTrigger_AddCounter::ReadFromChunkStream
void Asura_Message_CountedTrigger_AddCounter::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage)
{
    unsigned int uVersion;
    xStream >> uVersion;
    if (uVersion <= 2u) {

        xStream >> m_iChange;
        xStream >> m_bSendMessages;
        xStream >> m_bSendInterveningMessages;
        if (uVersion < 2u) {


            xStream.SkipPadding(2u);

        }
    }
} // pdbx: the closing brace's line entry is line 67
