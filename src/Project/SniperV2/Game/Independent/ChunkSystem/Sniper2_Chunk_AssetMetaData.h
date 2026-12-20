#pragma once

#include "ChunkSystem/Asura_Chunk_Loaders.h"

class Asura_Chunk_Stream;

class Sniper2_Chunk_Asset_MetaData_Level : public Asura_Chunk_Header {
public:
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
};
