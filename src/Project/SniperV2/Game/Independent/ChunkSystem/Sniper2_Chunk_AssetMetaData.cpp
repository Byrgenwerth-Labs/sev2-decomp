#include "ChunkSystem/Sniper2_Chunk_AssetMetaData.h"
#include "DLC/DLC_Assets/Sniper2_Asset_MetaData_Level.h"
#include "Blueprint/Asura_Blueprint.h"
#include "Camera/Asura_Camera.h"
#include "Core/Sniper2_Settings.h"
#include "Blueprint/Asura_Blueprint_System.h"
#include "Core/Asura_Graph.h"
#include "Core/Asura_Graph_Store.h"






















// match: 0x014E2CB0
void Sniper2_Chunk_Asset_MetaData_Level::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Sniper2_Asset_MetaData_Level::CreateAsset(xStream);
}
