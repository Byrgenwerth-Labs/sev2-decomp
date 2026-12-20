#include "Entity/StaticMessages/PhysicalObject/Vehicle/Sniper2_Message_StopAtNode.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"

// data: 0x01E661BC
Sniper2_Message_StopAtNode *Sniper2_Message_StopAtNode::s_pxCurrentMsgData = NULL;

// match: 0x01648B70
void Sniper2_Message_StopAtNode::Initialise(Asura_StaticMessage *pxMessage)
{
    m_uNodeGuid = 999;
}

// match: 0x01648BC0
void Sniper2_Message_StopAtNode::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion <= CURRENT_VERSION)
    {
        xStream >> m_uNodeGuid;
    }
}

// match: 0x01648C70
void Sniper2_Message_StopAtNode::WriteToChunkStream(Asura_Chunk_Stream &xStream, const Asura_StaticMessage *pxStaticMessage) const
{
    xStream << (unsigned int)CURRENT_VERSION;
    xStream << m_uNodeGuid;
}
