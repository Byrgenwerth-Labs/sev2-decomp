#include "ChunkSystem/Sniper2_Chunk_Loaders.h"
#include "ChunkSystem/Sniper2_Chunk_AssetMetaData.h"
#include "ChunkSystem/Sniper2_Chunk_Navigation.h"
#include "ChunkSystem/Sniper2_Chunk_AnimStateData.h"
#include "ChunkSystem/Sniper2_Chunk_ObjectiveInfo.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"

















// match: 0x014E4BC0
bool Sniper2_ChunkLoading_System::ParseChunk(Asura_Chunk_Header *pxChunkHdr, Asura_Chunk_File_Stream &xFileStream)
{
    char *pcChunkData = (char *)pxChunkHdr;

    switch (static_cast<unsigned int>(pxChunkHdr->ID))
    {
    case SNIPER2_CHUNKID_ASSET_LEVEL:
        {
            xFileStream.ReadChunk_GetNextHeader(pcChunkData, sizeof(Sniper2_Chunk_Asset_MetaData_Level));
            Sniper2_Chunk_Asset_MetaData_Level *pxSpecificChunkHdr = (Sniper2_Chunk_Asset_MetaData_Level *)pcChunkData;
            pxSpecificChunkHdr->ReadFromChunkStream(xFileStream);
            return true;
        }
    case SNIPER2_CHUNKID_NAVIGATION:
        {
            xFileStream.ReadChunk_GetNextHeader(pcChunkData, sizeof(Sniper2_Chunk_Navigation));
            Sniper2_Chunk_Navigation *pxSpecificChunkHdr = (Sniper2_Chunk_Navigation *)pcChunkData;
            pxSpecificChunkHdr->ReadFromChunkStream(xFileStream);
            return true;
        }
    case SNIPER2_CHUNKID_PLAYERANIMSTATEDATA:
        {
            xFileStream.ReadChunk_GetNextHeader(pcChunkData, sizeof(Sniper2_Chunk_AnimStateData));
            Sniper2_Chunk_AnimStateData *pxSpecificChunkHdr = (Sniper2_Chunk_AnimStateData *)pcChunkData;
            pxSpecificChunkHdr->ReadFromChunkStream(xFileStream);
            return true;
        }
    case SNIPER2_CHUNKID_OBJECTIVEINFO:
        {
            xFileStream.ReadChunk_GetNextHeader(pcChunkData, sizeof(Sniper2_Chunk_ObjectiveInfo));
            Sniper2_Chunk_ObjectiveInfo *pxSpecificChunkHdr = (Sniper2_Chunk_ObjectiveInfo *)pcChunkData;
            pxSpecificChunkHdr->ReadFromChunkStream(xFileStream);
            return true;
        }
    default:
        return false;
    }
}
