#include "Entity/StaticMessages/PhysicalObject/Actor/Sniper2_Message_AddAnchor.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"

// data: 0x01E661B4
Sniper2_Message_AddAnchor *Sniper2_Message_AddAnchor::s_pxCurrentMsgData = NULL;

// match: 0x01647E00
void Sniper2_Message_AddAnchor::Initialise(Asura_StaticMessage *pxMessage)
{
    m_uAnchorGuid = 999;
}

// match: 0x01647E50
void Sniper2_Message_AddAnchor::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion <= CURRENT_VERSION)
    {
        xStream >> m_uAnchorGuid;
    }
}

// match: 0x01647F00
void Sniper2_Message_AddAnchor::WriteToChunkStream(Asura_Chunk_Stream &xStream, const Asura_StaticMessage *pxStaticMessage) const
{
    xStream << (unsigned int)CURRENT_VERSION;
    xStream << m_uAnchorGuid;
}
