#include "Entity/StaticMessages/PhysicalObject/Vehicle/Sniper2_Message_DismountPassengers.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"

// match: 0x016485B0
void Sniper2_Message_DismountPassengers::Initialise(Asura_StaticMessage *pxMessage)
{
    m_iBitFlags = 0;
}

// match: 0x01648600
void Sniper2_Message_DismountPassengers::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion <= CURRENT_VERSION)
    {
        xStream >> m_iBitFlags;
    }
}

// match: 0x016486B0
void Sniper2_Message_DismountPassengers::WriteToChunkStream(Asura_Chunk_Stream &xStream, const Asura_StaticMessage *pxStaticMessage) const
{
    xStream << (unsigned int)CURRENT_VERSION;
    xStream << m_iBitFlags;
}
