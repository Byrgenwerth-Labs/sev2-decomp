#include "Entity/StaticMessages/GS2/Axon_Msg_GS2_Use_Node.h"
#include "ChunkSystem/Asura_Chunk_Entity.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Entity/Locations/OrientedNode/GameSceneNode/Asura_ServerNode_GS2Node.h"
// data: 0x01BA6260
Axon_Msg_GS2_Use_Node *Axon_Msg_GS2_Use_Node::s_pxGS2UseNodeMessage = NULL;





























// match: 0x00F54040
// Axon_Msg_GS2_Use_Node::Initialise
void Axon_Msg_GS2_Use_Node::Initialise(Asura_StaticMessage *pxMessage)
{
    m_uNodeGuid = 999u;
    m_bTeleportToNode = false;
    m_bMustCreateNewGS2Behaviour = false;
}
// match: 0x00F540A0
void Axon_Msg_GS2_Use_Node::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage)
{
    unsigned int uVersion;
    xStream >> uVersion;
    if (Asura_Chunk_StaticMessages::GetStaticMessageHeaderVersion() >= 8) {
        switch (uVersion) {
        case 3: {
            xStream >> m_uNodeGuid;
            xStream >> m_bTeleportToNode;
            xStream >> m_bMustCreateNewGS2Behaviour;
            break;
        }
        case 2: {
            xStream >> m_uNodeGuid;
            xStream >> m_bTeleportToNode;
            xStream >> m_bMustCreateNewGS2Behaviour;
            xStream.SkipPadding(2u);
            break;
        }
        case 1: {
            xStream >> m_uNodeGuid;
            xStream >> m_bTeleportToNode;
            xStream.SkipPadding(3u);
            break;
        }
        default: {










            ASURA_ASSERTF(false, "Chunk error, invalid version %d for reading", uVersion);
            break;
        }
        }
    } else {
        switch (uVersion) {
        case 0: {
            xStream >> m_uNodeGuid;
            m_bTeleportToNode = true;
            break;
        }
        case 1: {
            xStream >> m_uNodeGuid;
            unsigned int uTeleportToNode;
            xStream >> uTeleportToNode;
            m_bTeleportToNode = (uTeleportToNode != 0u);
            break;
        }
        default: {









            ASURA_ASSERTF(false, "Chunk error, invalid old version %d for reading", uVersion);
            break;
        }
        }
    }
}

// match: 0x00F543D0
// Axon_Msg_GS2_Use_Node::WriteToChunkStream
void Axon_Msg_GS2_Use_Node::WriteToChunkStream(Asura_Chunk_Stream &xStream, const Asura_StaticMessage *pxStaticMessage) const
{
    xStream << 3u;
    xStream << m_uNodeGuid;
    xStream << m_bTeleportToNode;
    xStream << m_bMustCreateNewGS2Behaviour;
}
