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

// guess: Asura_Environment_StartPosition: read by 1 modules; narrowest common header (2 readers)
// pdbx: 0x14109, 52 bytes
class Asura_Environment_StartPosition {
public:
    /* 0x0000 */ Asura_Vector_3 Position;
    /* 0x000C */ Asura_Matrix_3x3 Orientation;
    /* 0x0030 */ int TeamNumber;
};
