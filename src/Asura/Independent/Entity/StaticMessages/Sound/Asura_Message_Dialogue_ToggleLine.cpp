#include "Entity/StaticMessages/Sound/Asura_Message_Dialogue_ToggleLine.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"






































// match: 0x00F55BF0
// Asura_Message_Dialogue_ToggleLine::Initialise
void Asura_Message_Dialogue_ToggleLine::Initialise(Asura_StaticMessage *pxMessage)
{
    m_uLineID = 0u;
    m_bEnable = true;
}


// match: 0x00F55C40
// Asura_Message_Dialogue_ToggleLine::ReadFromChunkStream
void Asura_Message_Dialogue_ToggleLine::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage)
{
    unsigned int uVersion;
    xStream >> uVersion;



    xStream >> m_uLineID;
    xStream >> m_bEnable;
    if (uVersion == 0u) {


        xStream.Skip(3u);
    }
}
