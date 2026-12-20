#include "Entity/StaticMessages/PhysicalObject/Actor/Sniper2_Message_StowWeapon.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"

// match: 0x016480B0
void Sniper2_Message_StowWeapon::Initialise(Asura_StaticMessage *pxMessage)
{
}

// match: 0x016480F0
void Sniper2_Message_StowWeapon::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage)
{
    unsigned int uVersion;
    xStream >> uVersion;
}

// match: 0x01648190
void Sniper2_Message_StowWeapon::WriteToChunkStream(Asura_Chunk_Stream &xStream, const Asura_StaticMessage *pxStaticMessage) const
{
    xStream << (unsigned int)CURRENT_VERSION;
}
