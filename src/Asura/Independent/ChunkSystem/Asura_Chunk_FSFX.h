#pragma once

#include "ChunkSystem/Asura_Chunk_Loaders.h"

class Asura_Chunk_FSFX : public Asura_Chunk_Header {
public:
    bool Process(int iFileHandle) const;

    enum {
        CHUNK_VERSION = 4
    };
};
