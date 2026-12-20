#pragma once

#include "ChunkSystem/Asura_Chunk_Loaders.h"

#define ASURA_CHUNK_TEXTUREANIMATION_VERSION 3

class Asura_Chunk_Stream;

class Asura_Chunk_TextureAnimation : public Asura_Chunk_Header {
public:
    bool Process(Asura_Chunk_Stream &) const;
};
