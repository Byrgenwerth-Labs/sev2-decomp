#pragma once

#include "ChunkSystem/Asura_Chunk_Loaders.h"

class Asura_Chunk_Stream;

// guess: Asura_Chunk_RagdollDescription: out-of-line functions in Asura_Chunk_RagdollDescription.cpp (1)
// pdbx: 0x21FC9, 16 bytes
class Asura_Chunk_RagdollDescription : public Asura_Chunk_Header {
public:
    bool Process(Asura_Chunk_Stream &xStream) const;
};
