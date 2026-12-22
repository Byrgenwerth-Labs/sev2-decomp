#pragma once

#include "ChunkSystem/Asura_Chunk_Loaders.h"

class Asura_Chunk_Stream;
class Asura_String;

// guess: Asura_Chunk_TiledTexture: out-of-line functions in Asura_Chunk_TiledTexture.cpp (2)
// pdbx: 0x21F17, 20 bytes
class Asura_Chunk_TiledTexture : public Asura_Chunk_Header {
public:
    bool Process(int xFileHandle) const;
    bool Process(Asura_Chunk_Stream &xStream, Asura_String *const pxTileNameBegin = NULL, Asura_String *const pxTileNameEnd = NULL) const;
    /* 0x0010 */ int m_iNTiles;
};

class Asura_TiledTextureInfo;
const Asura_TiledTextureInfo &operator>>(Asura_Chunk_Stream &xStream, Asura_TiledTextureInfo &xOut);
