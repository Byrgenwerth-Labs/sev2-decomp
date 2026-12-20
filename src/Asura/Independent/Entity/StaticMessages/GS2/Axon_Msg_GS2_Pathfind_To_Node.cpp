#include "Entity/StaticMessages/GS2/Axon_Msg_GS2_Pathfind_To_Node.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"

// data: 0x01BA6250
Axon_Msg_GS2_Pathfind_To_Node *Axon_Msg_GS2_Pathfind_To_Node::s_pxGS2PathfindToNodeMessage = NULL;
































// match: 0x00F53870
// Axon_Msg_GS2_Pathfind_To_Node::Initialise
void Axon_Msg_GS2_Pathfind_To_Node::Initialise(Asura_StaticMessage *pxMessage)
{
    m_uDestNodeGuid = 999u;
}
// pdbx: overlap: the first line entry of Axon_Msg_GS2_Pathfind_To_Node::WriteToChunkStream is line 46, but line 43 is the first free one
// match: 0x00F538C0
// Axon_Msg_GS2_Pathfind_To_Node::WriteToChunkStream
void Axon_Msg_GS2_Pathfind_To_Node::WriteToChunkStream(Asura_Chunk_Stream &xStream, const Asura_StaticMessage *pxStaticMessage) const
{
    xStream << 0u;
    xStream << m_uDestNodeGuid;
} // pdbx: the closing brace's line entry is line 50
// pdbx: overlap: the first line entry of Axon_Msg_GS2_Pathfind_To_Node::ReadFromChunkStream is line 53, but line 51 is the first free one
// match: 0x00F53930
// Axon_Msg_GS2_Pathfind_To_Node::ReadFromChunkStream
void Axon_Msg_GS2_Pathfind_To_Node::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage)
{
    unsigned int uVersion;
    xStream >> uVersion;
    if (uVersion <= 0u) {
        xStream >> m_uDestNodeGuid;
    }
} // pdbx: the closing brace's line entry is line 61

// pdbx: globals the PDB places in Axon_Msg_GS2_Pathfind_To_Node.obj (their lines are not recorded):
//   0x01BA6250  Axon_Msg_GS2_Pathfind_To_Node *Axon_Msg_GS2_Pathfind_To_Node::s_pxGS2PathfindToNodeMessage;
