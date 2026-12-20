#include "Entity/StaticMessages/Container/Asura_Message_Container_ChangeState.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"






































// match: 0x00F52AE0
// Asura_Message_Container_ChangeState::Initialise
void Asura_Message_Container_ChangeState::Initialise(Asura_StaticMessage *pxMessage)
{
    m_uStateHash = 0u;
}


// match: 0x00F52B30
// Asura_Message_Container_ChangeState::ReadFromChunkStream
void Asura_Message_Container_ChangeState::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion <= 0u) {

        xStream >> m_uStateHash;
    }
}
