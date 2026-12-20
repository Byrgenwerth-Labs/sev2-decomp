#include "Entity/StaticMessages/PhysicalObject/Vehicle/Sniper2_Message_StartVehicle.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"

// match: 0x01648A30
void Sniper2_Message_StartVehicle::Initialise(Asura_StaticMessage *pxMessage)
{
}

// match: 0x01648A70
void Sniper2_Message_StartVehicle::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage)
{
    unsigned int uVersion;
    xStream >> uVersion;
}

// match: 0x01648B10
void Sniper2_Message_StartVehicle::WriteToChunkStream(Asura_Chunk_Stream &xStream, const Asura_StaticMessage *pxStaticMessage) const
{
    xStream << (unsigned int)CURRENT_VERSION;
}
