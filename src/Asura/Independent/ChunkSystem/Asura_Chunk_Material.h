#pragma once

#include "ChunkSystem/Asura_Chunk_Loaders.h"

#define ASURA_CHUNK_MATERIAL_VERSION 6

class Asura_Chunk_Material : public Asura_Chunk_Header {
public:
    bool Process(int) const;
    int m_iNumberOfMaterials;
};

class Asura_Chunk_MaterialNames : public Asura_Chunk_Header {
public:
    bool Process(int) const;
    int m_iNumberOfNamedMaterials;
};
