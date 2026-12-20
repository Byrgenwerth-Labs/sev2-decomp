#include "Entity/StaticMessages/Cutscene/Asura_Message_ActivateCutsceneWithTime.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"





































// match: 0x00F52E30
// Asura_Message_ActivateCutsceneWithTime::Initialise
void Asura_Message_ActivateCutsceneWithTime::Initialise(Asura_StaticMessage *pxMessage)
{
    m_fStartTime = 0.0f;
}


// match: 0x00F52E80
// Asura_Message_ActivateCutsceneWithTime::ReadFromChunkStream
void Asura_Message_ActivateCutsceneWithTime::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion <= 0u) {

        xStream >> m_fStartTime;
    }
}
