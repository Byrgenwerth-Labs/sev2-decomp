#include "Entity/StaticMessages/PhysicalObject/Asura_Message_TriggerEvent.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Entity/PhysicalObject/Asura_ServerEntity_PhysicalObject.h"































// match: 0x00F55870
// Asura_Message_TriggerEvent::Initialise
void Asura_Message_TriggerEvent::Initialise(Asura_StaticMessage *pxMessage)
{
}
// match: 0x00F558B0
void Asura_Message_TriggerEvent::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion <= CURRENT_VERSION)
    {
        xStream >> m_uNameHash;
    }
}
