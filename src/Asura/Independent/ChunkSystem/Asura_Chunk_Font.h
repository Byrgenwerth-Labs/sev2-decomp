#pragma once

#include "ChunkSystem/Asura_Chunk_Loaders.h"

class Asura_Chunk_Font : public Asura_Chunk_Header {
    enum {
        VERSION = 4,
    };
public:
    bool Process(int fileHandle) const;
};

class Asura_Chunk_Font_Kerning : public Asura_Chunk_Header {
    enum {
        VERSION = 0,
    };
public:
    bool Process(int iFileHandle) const;
};
