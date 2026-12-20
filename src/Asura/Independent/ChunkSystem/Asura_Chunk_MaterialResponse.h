#pragma once

#include "ChunkSystem/Asura_Chunk_Loaders.h"

// guess: Asura_Chunk_MaterialResponse: out-of-line functions in Asura_Chunk_MaterialResponse.cpp (1)
// pdbx: 0x220E0, 16 bytes
class Asura_Chunk_MaterialResponse : public Asura_Chunk_Header {
public:
    bool Process(const int iFileHandle);
    static const int iCURRENT_VERSION;
};
