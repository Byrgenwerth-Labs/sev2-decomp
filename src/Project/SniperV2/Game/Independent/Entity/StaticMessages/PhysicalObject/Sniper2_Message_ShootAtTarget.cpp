#include "Entity/StaticMessages/PhysicalObject/Sniper2_Message_ShootAtTarget.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"

// data: 0x01E661B0
Sniper2_Message_ShootAtTarget *Sniper2_Message_ShootAtTarget::s_pxCurrentMsgData = NULL;

// match: 0x01647C40
void Sniper2_Message_ShootAtTarget::Initialise(Asura_StaticMessage *pxMessage)
{
    m_uShootAtGuid = 999;
    m_bIsTurret = true;
}

// match: 0x01647C90
void Sniper2_Message_ShootAtTarget::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage)
{
    unsigned int uVersion;
    xStream >> uVersion;
    xStream >> m_uShootAtGuid;
    m_bIsTurret = true;

    if (uVersion >= 1)
    {
        xStream >> m_bIsTurret;
    }

    if (uVersion == 1)
    {
        xStream.Skip(3);
    }
}

// match: 0x01647D80
void Sniper2_Message_ShootAtTarget::WriteToChunkStream(Asura_Chunk_Stream &xStream, const Asura_StaticMessage *pxStaticMessage) const
{
    xStream << (unsigned int)CURRENT_VERSION;
    xStream << m_uShootAtGuid;
    xStream << m_bIsTurret;
}
