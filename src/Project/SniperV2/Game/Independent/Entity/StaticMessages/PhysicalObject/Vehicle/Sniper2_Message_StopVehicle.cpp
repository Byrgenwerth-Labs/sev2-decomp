#include "Entity/StaticMessages/PhysicalObject/Vehicle/Sniper2_Message_StopVehicle.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"

// match: 0x01648CE0
void Sniper2_Message_StopVehicle::Initialise(Asura_StaticMessage *pxMessage)
{
    m_bWasSentFromCode = false;
}

// match: 0x01648D20
void Sniper2_Message_StopVehicle::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion >= 1)
    {
        xStream >> m_bWasSentFromCode;
    }

    if (uVersion == 1)
    {
        xStream.Skip(3);
    }
}

// match: 0x01648DF0
void Sniper2_Message_StopVehicle::WriteToChunkStream(Asura_Chunk_Stream &xStream, const Asura_StaticMessage *pxStaticMessage) const
{
    xStream << (unsigned int)CURRENT_VERSION;
    xStream << m_bWasSentFromCode;
}
