#include "Entity/StaticMessages/Triggers/Asura_Message_ProxyTrigger_Target.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"





































































































// match: 0x00F56ED0
// Asura_Message_ProxyTrigger_Target::Initialise
void Asura_Message_ProxyTrigger_Target::Initialise(Asura_StaticMessage *pxMessage)
{
    m_uTargetGuid = 999u;
}


// match: 0x00F56F20
// Asura_Message_ProxyTrigger_Target::ReadFromChunkStream
void Asura_Message_ProxyTrigger_Target::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion <= 0u) {

        xStream >> m_uTargetGuid;
    }
}
