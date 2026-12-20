#include "Entity/StaticMessages/PhysicalObject/Vehicle/Sniper2_Message_CommanderEmerge.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"

// match: 0x01648330
void Sniper2_Message_CommanderEmerge::Initialise(Asura_StaticMessage *pxMessage)
{
}

// match: 0x01648370
void Sniper2_Message_CommanderEmerge::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage)
{
    unsigned int uVersion;
    xStream >> uVersion;
}

// match: 0x01648410
void Sniper2_Message_CommanderEmerge::WriteToChunkStream(Asura_Chunk_Stream &xStream, const Asura_StaticMessage *pxStaticMessage) const
{
    xStream << (unsigned int)CURRENT_VERSION;
}
