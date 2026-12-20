#pragma once

#include "ChunkSystem/Asura_Chunk_Loaders.h"

class Asura_Chunk_Stream;
class Asura_Container;
class Asura_SaveBlock;

// guess: Asura_Chunk_Container: out-of-line functions in Asura_Chunk_Container.cpp (3)
// pdbx: 0x223F9, 16 bytes
class Asura_Chunk_Container : public Asura_Chunk_Header {
public:
    bool Process(Asura_Chunk_Stream &xStream) const;
    static void Create(const Asura_Container *pxContainer, Asura_Chunk_Stream &xStream, unsigned short usVersionNumber);
    static void Create(const Asura_Container *pxContainer, Asura_SaveBlock *pxSaveBlock, unsigned short usVersionNumber);
};
