#pragma once

#include "ChunkSystem/Asura_Chunk_Loaders.h"

#define ASURA_CHUNK_TEXTURENAMES_VERSION 3
#define ASURA_CHUNK_TEXTUREFLAGS_VERSION 1

class Asura_Chunk_Stream;

class Asura_Chunk_TextureNames : public Asura_Chunk_Header {
public:
    bool Process(Asura_Chunk_Stream &xStream) const;
    bool Process(Asura_Chunk_Stream &xStream, int iTextureResetGroup) const;
    int NumberOfTextures;
};

class Asura_Chunk_TextureFlags : public Asura_Chunk_Header {
public:
    bool Process(Asura_Chunk_Stream &xStream) const;
    int NumberOfTextures;
};
