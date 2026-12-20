#pragma once

#include "ChunkSystem/Asura_Chunk_Loaders.h"

class Asura_Chunk_Stream;

class Sniper2_Chunk_RewardsState : public Asura_Chunk_Header {
public:
    static void WriteToChunkStream(Asura_Chunk_Stream &xChunkStream);
    bool ReadFromChunkStream(Asura_Chunk_Stream &xChunkStream);

    enum {
        CURRENT_CHUNK_VERSION = 0
    };
};
