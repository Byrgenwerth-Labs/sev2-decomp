#pragma once

#include "ChunkSystem/Asura_Chunk_Loaders.h"

class Asura_Chunk_PFXOverrides : public Asura_Chunk_Header {
public:
    Asura_Chunk_PFXOverrides();
    bool Process(const int iFileHandle) const;
private:
    Asura_Chunk_PFXOverrides(const Asura_Chunk_PFXOverrides &);
    Asura_Chunk_PFXOverrides &operator=(const Asura_Chunk_PFXOverrides &);
};
