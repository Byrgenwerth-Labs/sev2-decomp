#include "Entity/StaticMessages/Triggers/Asura_Message_SplitterBlock_Output.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"











































// match: 0x00F570C0
// Asura_Message_SplitterBlock_Output::Initialise
void Asura_Message_SplitterBlock_Output::Initialise(Asura_StaticMessage *pxMessage)
{
    m_uOutputIndex = 0u;
}


// match: 0x00F57110
// Asura_Message_SplitterBlock_Output::ReadFromChunkStream
void Asura_Message_SplitterBlock_Output::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion <= 0u) {

        xStream >> m_uOutputIndex;
    }
}
