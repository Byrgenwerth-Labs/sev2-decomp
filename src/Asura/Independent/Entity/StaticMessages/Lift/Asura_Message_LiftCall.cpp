#include "Entity/StaticMessages/Lift/Asura_Message_LiftCall.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"





































// match: 0x00F54AA0
// Asura_Message_LiftCall::Initialise
void Asura_Message_LiftCall::Initialise(Asura_StaticMessage *pxMessage)
{
    m_uStopNumber = 0u;
}



// match: 0x00F54AF0
// Asura_Message_LiftCall::ReadFromChunkStream
void Asura_Message_LiftCall::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion <= 0u) {

        xStream >> m_uStopNumber;
    }
}
