#include "Entity/StaticMessages/Container/Asura_Message_Container_ChangeStateExtended.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"






































// match: 0x00F52BE0
// Asura_Message_Container_ChangeStateExtended::Initialise
void Asura_Message_Container_ChangeStateExtended::Initialise(Asura_StaticMessage *pxMessage)
{
    m_uInputIndex = 0u;
    m_uStateHash = 0u;
}


// match: 0x00F52C30
// Asura_Message_Container_ChangeStateExtended::ReadFromChunkStream
void Asura_Message_Container_ChangeStateExtended::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion <= 0u) {

        xStream >> m_uInputIndex;
        xStream >> m_uStateHash;
    }
}
