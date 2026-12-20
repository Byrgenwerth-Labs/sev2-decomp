#pragma once

#include "ChunkSystem/Asura_Chunk_Loaders.h"

// guess: Asura_Chunk_StartPosition: out-of-line functions in Asura_Chunk_StartPosition.cpp (1)
// pdbx: 0x21F5E, 64 bytes
class Asura_Chunk_StartPosition : public Asura_Chunk_Header {
public:
    bool Process(int fileHandle) const;
    /* 0x0010 */ Asura_Matrix_3x3 Orientation;
    /* 0x0034 */ Asura_Vector_3 Position;
};
