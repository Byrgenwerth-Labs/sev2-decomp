#pragma once

#include "ChunkSystem/Asura_Chunk_Loaders.h"

class Asura_Chunk_Stream;
class Asura_CompoundAnimation;
class Asura_SaveBlock;

// guess: Asura_Chunk_CompoundAnimation: out-of-line functions in Asura_Chunk_CompoundAnimation.cpp (3)
// pdbx: 0x22296, 16 bytes
class Asura_Chunk_CompoundAnimation : public Asura_Chunk_Header {
public:
    bool Process(Asura_Chunk_Stream &xStream) const;
    static void Create(const unsigned int uHash, Asura_Chunk_Stream &xStream);
    static void Create(const unsigned int uHash, Asura_SaveBlock *pxSaveBlock);
};

// guess: Asura_Chunk_MetaTaggedResource_QueryCache_CompoundAnimation: out-of-line functions in Asura_Chunk_CompoundAnimation.cpp (2)
// pdbx: 0x222AD, 16 bytes
class Asura_Chunk_MetaTaggedResource_QueryCache_CompoundAnimation : public Asura_Chunk_Header {
public:
    class ResourceFindFunctor {
    public:
        const Asura_CompoundAnimation *FindResourceA(const unsigned int uResourceHash) const;
    };
    bool Process(Asura_Chunk_Stream &xStream) const;
private:
    static const int s_iChunkVersion;
public:
    typedef Asura_Chunk_Header PARENT;
};
