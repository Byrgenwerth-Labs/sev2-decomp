#include "Entity/StaticMessages/PhysicalObject/Vehicle/Sniper2_Message_VehicleForceLinkToTake.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"

// data: 0x01E661C0
Sniper2_Message_VehicleForceLinkToTake *Sniper2_Message_VehicleForceLinkToTake::s_pxCurrentMsgData = NULL;

// match: 0x016490E0
void Sniper2_Message_VehicleForceLinkToTake::Initialise(Asura_StaticMessage *pxMessage)
{
    m_uLinkGuid = 999;
}

// match: 0x01649130
void Sniper2_Message_VehicleForceLinkToTake::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion <= CURRENT_VERSION)
    {
        xStream >> m_uLinkGuid;
    }
}

// match: 0x016491E0
void Sniper2_Message_VehicleForceLinkToTake::WriteToChunkStream(Asura_Chunk_Stream &xStream, const Asura_StaticMessage *pxStaticMessage) const
{
    xStream << (unsigned int)CURRENT_VERSION;
    xStream << m_uLinkGuid;
}
