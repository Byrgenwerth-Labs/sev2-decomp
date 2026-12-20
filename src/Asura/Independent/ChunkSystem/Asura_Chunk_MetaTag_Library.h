#pragma once

#include "ChunkSystem/Asura_Chunk_Loaders.h"

class Asura_Chunk_Stream;

// guess: Asura_Chunk_MetaTag_Library_Animation: out-of-line functions in Asura_Chunk_MetaTag_Library.cpp (1)
// pdbx: 0x220CA, 16 bytes
class Asura_Chunk_MetaTag_Library_Animation : public Asura_Chunk_Header {
public:
    bool Process(Asura_Chunk_Stream &xStream) const;
};
