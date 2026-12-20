#pragma once

#include "ChunkSystem/Asura_Chunk_Loaders.h"

// 0x21F2A: 16 bytes, unique name VAsura_Chunk_Texture_Streaming@@, property 0x0212
class Asura_Chunk_Texture_Streaming : public Asura_Chunk_Header {
public:
    bool Process(int) const;
    enum {
        CHUNK_VERSION = 1,
    };
};
