#include "Entity/StaticMessages/PhysicalObject/Vehicle/Sniper2_Message_CommanderUnemerge.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"

// match: 0x01648470
void Sniper2_Message_CommanderUnemerge::Initialise(Asura_StaticMessage *pxMessage)
{
}

// match: 0x016484B0
void Sniper2_Message_CommanderUnemerge::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage)
{
    unsigned int uVersion;
    xStream >> uVersion;
}

// match: 0x01648550
void Sniper2_Message_CommanderUnemerge::WriteToChunkStream(Asura_Chunk_Stream &xStream, const Asura_StaticMessage *pxStaticMessage) const
{
    xStream << (unsigned int)CURRENT_VERSION;
}
