#pragma once

#include "ChunkSystem/Asura_Chunk_Loaders.h"

#define ASURA_CHUNK_DEATHANIMFILENAMES_VERSION 0
#define ASURA_CHUNK_HIERARCHYBODYPART_VERSION 0

class Asura_SaveBlock;

class Asura_Chunk_DeathAnimFilenames : public Asura_Chunk_Header {
public:
    bool Process(int) const;
    static void Create(Asura_SaveBlock &);
    int m_iNumberOfAnims;
};

class Asura_Chunk_HierarchyBodyPart : public Asura_Chunk_Header {
public:
    bool Process(int);
    static void Create(Asura_SaveBlock &);
};
