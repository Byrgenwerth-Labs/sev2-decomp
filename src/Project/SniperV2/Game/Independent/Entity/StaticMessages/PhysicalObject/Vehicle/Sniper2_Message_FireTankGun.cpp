#include "Entity/StaticMessages/PhysicalObject/Vehicle/Sniper2_Message_FireTankGun.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"

// match: 0x01648720
void Sniper2_Message_FireTankGun::Initialise(Asura_StaticMessage *pxMessage)
{
}

// match: 0x01648760
void Sniper2_Message_FireTankGun::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage)
{
    unsigned int uVersion;
    xStream >> uVersion;
}

// match: 0x01648800
void Sniper2_Message_FireTankGun::WriteToChunkStream(Asura_Chunk_Stream &xStream, const Asura_StaticMessage *pxStaticMessage) const
{
    xStream << (unsigned int)CURRENT_VERSION;
}
