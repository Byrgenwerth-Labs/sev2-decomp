#include "Entity/Locations/OrientedNode/Sniper2_ServerNode_OrientedNode.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_HashedList.h"

























// data: 0x01E65DA0
Asura_Hashed_List<Sniper2_ServerNode_OrientedNode> Sniper2_ServerNode_OrientedNode::s_xList(2);









// match: 0x01618340
Sniper2_ServerNode_OrientedNode::Sniper2_ServerNode_OrientedNode(unsigned int uGuid)
    : Asura_ServerNode_OrientedNode(32771, uGuid), m_uRandomWeighting(1u), m_uPatrolOrder(1u)
{
    m_fWaitTime = 10.0f;
    m_fWaitTimeRandomOffset = 5.0f;
    m_eNodeType = 0u;
    m_bWaitTimeRandomOffset = 0;
    s_xList.AddToList(this, true);
}

// match: 0x01618490
Sniper2_ServerNode_OrientedNode::~Sniper2_ServerNode_OrientedNode()
{
    s_xList.RemoveFromList(this);
}

// match: 0x01618500
void Sniper2_ServerNode_OrientedNode::CreateFromChunkStream(unsigned int uGUID, Asura_Chunk_Stream &xStream)
{
    Sniper2_ServerNode_OrientedNode *pxNode = new Sniper2_ServerNode_OrientedNode(uGUID);
    if (pxNode != NULL) {
        pxNode->ReadFromChunkStream(xStream);
    }
}

// match: 0x016185D0
void Sniper2_ServerNode_OrientedNode::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << 2u;
    Asura_ServerNode_OrientedNode::WriteToChunkStream(xStream);
    xStream << m_uRandomWeighting;
    xStream << m_uPatrolOrder;
    xStream << m_fWaitTime;
    xStream << m_fWaitTimeRandomOffset;
    xStream << m_uFlags;
    xStream << m_eNodeType;
}




// match: 0x016186B0
void Sniper2_ServerNode_OrientedNode::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion = 3u;
    xStream >> uVersion;
    Asura_ServerNode_OrientedNode::ReadFromChunkStream(xStream);
    if (uVersion == 2u) {
        xStream >> m_uRandomWeighting;
        xStream >> m_uPatrolOrder;
        xStream >> m_fWaitTime;
        xStream >> m_fWaitTimeRandomOffset;
        xStream >> m_uFlags;
        xStream >> m_eNodeType;
    } else if (uVersion == 1u) {
        xStream >> m_uRandomWeighting;
        xStream >> m_uPatrolOrder;
        xStream >> m_fWaitTime;
        xStream >> m_fWaitTimeRandomOffset;
        xStream >> m_uFlags;
        unsigned int uDummyGuid;
        xStream >> uDummyGuid;
        xStream >> m_eNodeType;
    } else {









        ASURA_ASSERTF(false, "Sniper2_ServerNode_OrientedNode::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
    }
}
