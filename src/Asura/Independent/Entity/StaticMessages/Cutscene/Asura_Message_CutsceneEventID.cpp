#include "Entity/StaticMessages/Cutscene/Asura_Message_CutsceneEventID.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"





































// match: 0x00F53030
// Asura_Message_CutsceneEventID::Initialise
void Asura_Message_CutsceneEventID::Initialise(Asura_StaticMessage *pxMessage)
{
    m_iEventID = 0;
}


// match: 0x00F53080
// Asura_Message_CutsceneEventID::ReadFromChunkStream
void Asura_Message_CutsceneEventID::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion <= 0u) {

        xStream >> m_iEventID;
    }
}
