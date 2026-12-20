#pragma once

#include "ChunkSystem/Asura_Chunk_Loaders.h"

class Asura_Chunk_MaterialResponseOverrides : public Asura_Chunk_Header {
public:
    Asura_Chunk_MaterialResponseOverrides();
private:
    Asura_Chunk_MaterialResponseOverrides(const Asura_Chunk_MaterialResponseOverrides &);
public:
    bool Process(const int iFileHandle) const;
private:
    Asura_Chunk_MaterialResponseOverrides &operator=(const Asura_Chunk_MaterialResponseOverrides &);
};
