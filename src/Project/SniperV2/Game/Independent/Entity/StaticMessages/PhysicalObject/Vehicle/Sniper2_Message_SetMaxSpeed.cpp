#include "Entity/StaticMessages/PhysicalObject/Vehicle/Sniper2_Message_SetMaxSpeed.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"

// data: 0x01E661B8
Sniper2_Message_SetMaxSpeed *Sniper2_Message_SetMaxSpeed::s_pxCurrentMsgData = NULL;

// match: 0x01648860
void Sniper2_Message_SetMaxSpeed::Initialise(Asura_StaticMessage *pxMessage)
{
    m_fMaxSpeed = 5.0f;
    m_bInstant = false;
}

// match: 0x016488C0
void Sniper2_Message_SetMaxSpeed::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage)
{
    unsigned int uVersion;
    xStream >> uVersion;
    xStream >> m_fMaxSpeed;

    if (uVersion >= 1)
    {
        xStream >> m_bInstant;
    }

    if (uVersion == 1)
    {
        xStream.Skip(3);
    }
}

// match: 0x016489B0
void Sniper2_Message_SetMaxSpeed::WriteToChunkStream(Asura_Chunk_Stream &xStream, const Asura_StaticMessage *pxStaticMessage) const
{
    xStream << (unsigned int)CURRENT_VERSION;
    xStream << m_fMaxSpeed;
    xStream << m_bInstant;
}
