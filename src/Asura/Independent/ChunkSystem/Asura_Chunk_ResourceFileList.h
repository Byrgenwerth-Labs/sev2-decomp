#pragma once

#include "ChunkSystem/Asura_Chunk_Loaders.h"

class Asura_Chunk_ResourceFileList : public Asura_Chunk_Header {
public:
    bool Process(int) const;
    unsigned int uNumEntries;
};
