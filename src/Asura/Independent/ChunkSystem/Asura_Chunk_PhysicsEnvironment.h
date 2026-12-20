#pragma once

#include "ChunkSystem/Asura_Chunk_Loaders.h"

// 0x21FD3: 16 bytes, unique name VAsura_Chunk_PhysicsEnvironment@@, property 0x0212
class Asura_Chunk_PhysicsEnvironment : public Asura_Chunk_Header {
public:
    bool Process(int) const;
    enum {
        CHUNK_VERSION = 8,
    };
};
