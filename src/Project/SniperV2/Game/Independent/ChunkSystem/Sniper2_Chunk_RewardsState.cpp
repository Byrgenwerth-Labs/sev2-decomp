#include "ChunkSystem/Sniper2_Chunk_RewardsState.h"
#include "ChunkSystem/Sniper2_Chunk_Loaders.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Rewards/Sniper2_Rewards_System.h"























// match: 0x014E5260
void Sniper2_Chunk_RewardsState::WriteToChunkStream(Asura_Chunk_Stream &xChunkStream)
{
    xChunkStream.WriteChunk_Start(SNIPER2_CHUNKID_REWARDS_STATE, CURRENT_CHUNK_VERSION, 0);


    xChunkStream.WriteChunk_End();
}

// match: 0x014E52C0
bool Sniper2_Chunk_RewardsState::ReadFromChunkStream(Asura_Chunk_Stream &xChunkStream)
{
    if (Version == CURRENT_CHUNK_VERSION)
    {


        return true;
    }

    ASURA_ASSERT(0, "Old version of Sniper2_Chunk_RewardsState, ignoring");
    return false;
}
