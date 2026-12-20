#pragma once

#include "ChunkSystem/Asura_Chunk_Loaders.h"

class Asura_Chunk_Stream;

class Sniper2_Chunk_ObjectiveInfo : public Asura_Chunk_Header {
public:
    bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);

    enum {
        CURRENT_CHUNK_VERSION = 2
    };

    enum {
        CHUNK_CONTAINS_SETTINGS = 1
    };
};
