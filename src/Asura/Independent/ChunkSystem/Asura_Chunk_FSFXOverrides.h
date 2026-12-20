#pragma once

#include "ChunkSystem/Asura_Chunk_Loaders.h"

class Asura_Chunk_FSFXOverrides : public Asura_Chunk_Header {
public:
    Asura_Chunk_FSFXOverrides();
private:
    Asura_Chunk_FSFXOverrides(const Asura_Chunk_FSFXOverrides &);
public:
    bool Process(const int) const;
private:
    Asura_Chunk_FSFXOverrides &operator=(const Asura_Chunk_FSFXOverrides &);
};
