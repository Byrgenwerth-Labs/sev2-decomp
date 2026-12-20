#include "Entity/StaticMessages/PhysicalObject/Vehicle/Sniper2_Message_VehicleCantStop.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"

// match: 0x01648FA0
void Sniper2_Message_VehicleCantStop::Initialise(Asura_StaticMessage *pxMessage)
{
}

// match: 0x01648FE0
void Sniper2_Message_VehicleCantStop::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage)
{
    unsigned int uVersion;
    xStream >> uVersion;
}

// match: 0x01649080
void Sniper2_Message_VehicleCantStop::WriteToChunkStream(Asura_Chunk_Stream &xStream, const Asura_StaticMessage *pxStaticMessage) const
{
    xStream << (unsigned int)CURRENT_VERSION;
}
