#include "Entity/StaticMessages/Sound/Asura_Message_Dialogue_TriggerLine.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"







































// match: 0x00F55E20
// Asura_Message_Dialogue_TriggerLine::Initialise
void Asura_Message_Dialogue_TriggerLine::Initialise(Asura_StaticMessage *pxMessage)
{
    m_uLineID = 0;
}


// match: 0x00F55E70
// Asura_Message_Dialogue_TriggerLine::ReadFromChunkStream
void Asura_Message_Dialogue_TriggerLine::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion <= 0) {
        xStream >> m_uLineID;
    }

    uVersion = 0;
}
