#pragma once

#include "ChunkSystem/Asura_Chunk_Loaders.h"

class Asura_Chunk_Stream;

// guess: Sniper2_Chunk_InputState: out-of-line functions in Sniper2_Chunk_InputState.cpp (2)
// pdbx: 0x24CEE, 16 bytes
class Sniper2_Chunk_InputState : public Asura_Chunk_Header {
public:
    enum {
        CURRENT_CHUNK_VERSION = 0,
    };
    static void WriteToChunkStream(Asura_Chunk_Stream &xChunkStream);
    bool ReadFromChunkStream(Asura_Chunk_Stream &xChunkStream);
};
