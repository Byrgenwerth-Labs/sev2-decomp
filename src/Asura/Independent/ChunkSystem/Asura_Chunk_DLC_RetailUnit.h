#pragma once

#include "ChunkSystem/Asura_Chunk_Loaders.h"

class Asura_Chunk_Stream;

class Asura_Chunk_DLC_RetailUnit : public Asura_Chunk_Header {
public:
    bool Process(Asura_Chunk_Stream &xStream) const;
};
