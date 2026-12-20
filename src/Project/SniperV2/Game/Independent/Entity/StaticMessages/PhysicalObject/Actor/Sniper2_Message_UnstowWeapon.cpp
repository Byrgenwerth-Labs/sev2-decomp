#include "Entity/StaticMessages/PhysicalObject/Actor/Sniper2_Message_UnstowWeapon.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"

// match: 0x016481F0
void Sniper2_Message_UnstowWeapon::Initialise(Asura_StaticMessage *pxMessage)
{
}

// match: 0x01648230
void Sniper2_Message_UnstowWeapon::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage)
{
    unsigned int uVersion;
    xStream >> uVersion;
}

// match: 0x016482D0
void Sniper2_Message_UnstowWeapon::WriteToChunkStream(Asura_Chunk_Stream &xStream, const Asura_StaticMessage *pxStaticMessage) const
{
    xStream << (unsigned int)CURRENT_VERSION;
}
