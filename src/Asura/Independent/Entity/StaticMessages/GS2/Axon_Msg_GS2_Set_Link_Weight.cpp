#include "Entity/StaticMessages/GS2/Axon_Msg_GS2_Set_Link_Weight.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Entity/Locations/OrientedNode/GameSceneNode/Asura_ServerNode_GS2Node.h"












































// match: 0x00F539E0
// Axon_Msg_GS2_Set_Link_Weight::Initialise
void Axon_Msg_GS2_Set_Link_Weight::Initialise(Asura_StaticMessage *pxMessage)
{
    m_uNumEntries = 0u;
}
// pdbx: overlap: the first line entry of Axon_Msg_GS2_Set_Link_Weight::WriteToChunkStream is line 56, but line 53 is the first free one
// match: 0x00F53A30
// Axon_Msg_GS2_Set_Link_Weight::WriteToChunkStream
void Axon_Msg_GS2_Set_Link_Weight::WriteToChunkStream(Asura_Chunk_Stream &xStream, const Asura_StaticMessage *pxStaticMessage) const
{
    xStream << 1u;
    xStream << m_uNumEntries;
    const Axon_Msg_GS2_Set_Link_Weight::BoolGuidWeight *pxBGWArray = GetBGWArray();
    for (unsigned int u = 0u; u < m_uNumEntries; u++) {
        xStream << pxBGWArray[u].m_uLinkGuid;
        xStream << pxBGWArray[u].m_bInUse;
        xStream.WritePadding(3u);
        xStream << pxBGWArray[u].m_fWeight;
    }
}

// match: 0x00F53B30
// Axon_Msg_GS2_Set_Link_Weight::ReadFromChunkStream
void Axon_Msg_GS2_Set_Link_Weight::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage)
{
    unsigned int uVersion;
    xStream >> uVersion;
    if (uVersion == 1u) {
        xStream >> m_uNumEntries;
        Axon_Msg_GS2_Set_Link_Weight::BoolGuidWeight *pxBGWArray = GetBGWArray();
        for (unsigned int u = 0u; u < m_uNumEntries; u++) {
            xStream >> pxBGWArray[u].m_uLinkGuid;
            xStream >> pxBGWArray[u].m_bInUse;
            xStream.SkipPadding(3u);
            xStream >> pxBGWArray[u].m_fWeight;
        }
    } else if (uVersion == 0u) {
        xStream >> m_uNumEntries;
        xStream >> m_uNumEntries;
        Axon_Msg_GS2_Set_Link_Weight::BoolGuidWeight *pxBGWArray = GetBGWArray();
        for (unsigned int u = 0u; u < m_uNumEntries; u++) {
            xStream >> pxBGWArray[u].m_uLinkGuid;
            xStream >> pxBGWArray[u].m_bInUse;
            xStream >> pxBGWArray[u].m_fWeight;
        }
    }
}
