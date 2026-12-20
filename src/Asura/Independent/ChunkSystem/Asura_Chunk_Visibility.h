#pragma once

#include "ChunkSystem/Asura_Chunk_Loaders.h"

class Asura_Chunk_OcclusionMesh : public Asura_Chunk_Header {
public:
    bool Process(int iFileHandle) const;
    enum { CHUNK_VERSION = 1 };
};
