#include "Entity/StaticMessages/PhysicalObject/Vehicle/Sniper2_Message_VehicleCanStop.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"

// match: 0x01648E60
void Sniper2_Message_VehicleCanStop::Initialise(Asura_StaticMessage *pxMessage)
{
}

// match: 0x01648EA0
void Sniper2_Message_VehicleCanStop::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage)
{
    unsigned int uVersion;
    xStream >> uVersion;
}

// match: 0x01648F40
void Sniper2_Message_VehicleCanStop::WriteToChunkStream(Asura_Chunk_Stream &xStream, const Asura_StaticMessage *pxStaticMessage) const
{
    xStream << (unsigned int)CURRENT_VERSION;
}
