#pragma once

#include "ChunkSystem/Asura_Chunk_Loaders.h"

class Asura_Chunk_Stream;
class Asura_SaveBlock_Base;

// guess: Asura_Chunk_DynamicMusic: out-of-line functions in Asura_Chunk_DynamicMusic.cpp (1)
// pdbx: 0x2240D, 16 bytes
class Asura_Chunk_DynamicMusic : public Asura_Chunk_Header {
public:
    bool Process(Asura_Chunk_Stream &xStream);
};

// guess: Asura_Chunk_DynamicMusic_Common: out-of-line functions in Asura_Chunk_DynamicMusic.cpp (1)
// pdbx: 0x22413, 16 bytes
class Asura_Chunk_DynamicMusic_Common : public Asura_Chunk_Header {
public:
    bool Process(Asura_Chunk_Stream &xStream);
};

// guess: Asura_Chunk_DynamicMusic_Ingame_State: out-of-line functions in Asura_Chunk_DynamicMusic.cpp (3)
// pdbx: 0x1D860, 16 bytes
class Asura_Chunk_DynamicMusic_Ingame_State : public Asura_Chunk_Header {
public:
    bool Process(const char *pcChunkBuffer);
    bool Process(Asura_Chunk_Stream &xStream);
    static void Create(Asura_SaveBlock_Base &xSaveBlock);
};
