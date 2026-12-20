#include "Entity/StaticMessages/Triggers/Asura_Message_TimeTrigger_AddTime.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"





































// match: 0x00F57720
// Asura_Message_TimeTrigger_AddTime::Initialise
void Asura_Message_TimeTrigger_AddTime::Initialise(Asura_StaticMessage *pxMessage)
{
    m_fTimeDelta = 0.0f;
}


// match: 0x00F57770
// Asura_Message_TimeTrigger_AddTime::ReadFromChunkStream
void Asura_Message_TimeTrigger_AddTime::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion <= 0u) {

        xStream >> m_fTimeDelta;
    }
}
