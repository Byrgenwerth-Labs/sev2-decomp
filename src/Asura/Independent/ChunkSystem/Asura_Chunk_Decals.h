#pragma once

#include "ChunkSystem/Asura_Chunk_Loaders.h"

class Asura_Chunk_Decals : public Asura_Chunk_Header {
public:
    bool Process(int iFileHandle) const;
    static bool Save(const char *const);
    enum { CURRENT_VERSION = 5 };
};
