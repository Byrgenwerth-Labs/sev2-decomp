#include "Entity/StaticMessages/GS2/Axon_Msg_GS2_Dont_Stop_At_Node.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"

// data: 0x01BA6244
bool Axon_Msg_GS2_Dont_Stop_At_Node::s_bRequestRefreshMessageOverlay = false;
// data: 0x01BA6248
Axon_Msg_GS2_Dont_Stop_At_Node *Axon_Msg_GS2_Dont_Stop_At_Node::s_pxThis = NULL;































// match: 0x00F53550
// Axon_Msg_GS2_Dont_Stop_At_Node::Initialise
void Axon_Msg_GS2_Dont_Stop_At_Node::Initialise(Asura_StaticMessage *pxMessage)
{
    m_uNodeGuid = 999u;
}
// pdbx: overlap: the first line entry of Axon_Msg_GS2_Dont_Stop_At_Node::WriteToChunkStream is line 47, but line 44 is the first free one
// match: 0x00F535A0
// Axon_Msg_GS2_Dont_Stop_At_Node::WriteToChunkStream
void Axon_Msg_GS2_Dont_Stop_At_Node::WriteToChunkStream(Asura_Chunk_Stream &xStream, const Asura_StaticMessage *pxStaticMessage) const
{
    xStream << 0u;
    xStream << m_iNodeType;
    xStream << m_uNodeGuid;
} // pdbx: the closing brace's line entry is line 52
// pdbx: overlap: the first line entry of Axon_Msg_GS2_Dont_Stop_At_Node::ReadFromChunkStream is line 55, but line 53 is the first free one
// match: 0x00F53620
// Axon_Msg_GS2_Dont_Stop_At_Node::ReadFromChunkStream
void Axon_Msg_GS2_Dont_Stop_At_Node::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage)
{
    unsigned int uVersion;
    xStream >> uVersion;
    if (uVersion <= 0u) {
        xStream >> m_iNodeType;
        xStream >> m_uNodeGuid;
    }
} // pdbx: the closing brace's line entry is line 64

// pdbx: globals the PDB places in Axon_Msg_GS2_Dont_Stop_At_Node.obj (their lines are not recorded):
//   0x01BA6244  bool Axon_Msg_GS2_Dont_Stop_At_Node::s_bRequestRefreshMessageOverlay;
//   0x01BA6248  Axon_Msg_GS2_Dont_Stop_At_Node *Axon_Msg_GS2_Dont_Stop_At_Node::s_pxThis;
