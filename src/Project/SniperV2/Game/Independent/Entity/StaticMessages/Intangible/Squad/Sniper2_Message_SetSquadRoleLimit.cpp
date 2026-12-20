#include "Entity/StaticMessages/Intangible/Squad/Sniper2_Message_SetSquadRoleLimit.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
































// match: 0x01649520
// Sniper2_Message_SetSquadRoleLimit::Initialise
void Sniper2_Message_SetSquadRoleLimit::Initialise(Asura_StaticMessage *pxMessage)
{
    m_iSquadRole = 0;
    m_iLimit = 1;
}
// pdbx: overlap: the first line entry of Sniper2_Message_SetSquadRoleLimit::ReadFromChunkStream is line 44, but line 41 is the first free one
// match: 0x01649570
// Sniper2_Message_SetSquadRoleLimit::ReadFromChunkStream
void Sniper2_Message_SetSquadRoleLimit::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage)
{
    unsigned int uVersion;
    xStream >> uVersion;
    if (uVersion <= 0u) {
        xStream >> m_iSquadRole;
        xStream >> m_iLimit;
    }
}
// pdbx: overlap: the first line entry of Sniper2_Message_SetSquadRoleLimit::WriteToChunkStream is line 56, but line 53 is the first free one
// match: 0x01649630
// Sniper2_Message_SetSquadRoleLimit::WriteToChunkStream
void Sniper2_Message_SetSquadRoleLimit::WriteToChunkStream(Asura_Chunk_Stream &xStream, const Asura_StaticMessage *pxStaticMessage) const
{
    xStream << 0u;
    xStream << m_iSquadRole;
    xStream << m_iLimit;
} // pdbx: the closing brace's line entry is line 61
