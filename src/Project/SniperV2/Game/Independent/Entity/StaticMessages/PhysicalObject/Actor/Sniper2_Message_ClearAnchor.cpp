#include "Entity/StaticMessages/PhysicalObject/Actor/Sniper2_Message_ClearAnchor.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"

// match: 0x01647F70
void Sniper2_Message_ClearAnchor::Initialise(Asura_StaticMessage *pxMessage)
{
}

// match: 0x01647FB0
void Sniper2_Message_ClearAnchor::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage)
{
    unsigned int uVersion;
    xStream >> uVersion;
}

// match: 0x01648050
void Sniper2_Message_ClearAnchor::WriteToChunkStream(Asura_Chunk_Stream &xStream, const Asura_StaticMessage *pxStaticMessage) const
{
    xStream << (unsigned int)CURRENT_VERSION;
}
