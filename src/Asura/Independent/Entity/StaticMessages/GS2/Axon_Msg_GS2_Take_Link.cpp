#include "Entity/StaticMessages/GS2/Axon_Msg_GS2_Take_Link.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"

// data: 0x01BA625C
Axon_Msg_GS2_Take_Link *Axon_Msg_GS2_Take_Link::s_pxTakeLinkMessage = NULL;
































// match: 0x00F53ED0
// Axon_Msg_GS2_Take_Link::Initialise
void Axon_Msg_GS2_Take_Link::Initialise(Asura_StaticMessage *pxMessage)
{
    m_uLinkGuid = 999u;
}
// pdbx: overlap: the first line entry of Axon_Msg_GS2_Take_Link::WriteToChunkStream is line 46, but line 43 is the first free one
// match: 0x00F53F20
// Axon_Msg_GS2_Take_Link::WriteToChunkStream
void Axon_Msg_GS2_Take_Link::WriteToChunkStream(Asura_Chunk_Stream &xStream, const Asura_StaticMessage *pxStaticMessage) const
{
    xStream << 0u;
    xStream << m_uLinkGuid;
} // pdbx: the closing brace's line entry is line 50
// pdbx: overlap: the first line entry of Axon_Msg_GS2_Take_Link::ReadFromChunkStream is line 53, but line 51 is the first free one
// match: 0x00F53F90
// Axon_Msg_GS2_Take_Link::ReadFromChunkStream
void Axon_Msg_GS2_Take_Link::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage)
{
    unsigned int uVersion;
    xStream >> uVersion;
    if (uVersion <= 0u) {
        xStream >> m_uLinkGuid;
    }
} // pdbx: the closing brace's line entry is line 61

// pdbx: globals the PDB places in Axon_Msg_GS2_Take_Link.obj (their lines are not recorded):
//   0x01BA625C  Axon_Msg_GS2_Take_Link *Axon_Msg_GS2_Take_Link::s_pxTakeLinkMessage;
