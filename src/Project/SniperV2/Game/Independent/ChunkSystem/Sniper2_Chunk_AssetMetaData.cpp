#include "ChunkSystem/Sniper2_Chunk_AssetMetaData.h"
#include "DLC/DLC_Assets/Sniper2_Asset_MetaData_Level.h"




























// match: 0x014E2CB0
void Sniper2_Chunk_Asset_MetaData_Level::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Sniper2_Asset_MetaData_Level::CreateAsset(xStream);
}
