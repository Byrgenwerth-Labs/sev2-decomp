#pragma once

#include "ChunkSystem/Asura_Chunk_Loaders.h"

class Asura_Chunk_ModuleReverb : public Asura_Chunk_Header {
public:
    bool Process(int iFileHandle) const;
};
