#pragma once

#include "ChunkSystem/Asura_Chunk_Loaders.h"

#define ASURA_CHUNK_CORONA_VERSION 4

class Asura_Chunk_Corona : public Asura_Chunk_Header {
public:
    bool Process(int iFileHandle) const;
    int m_iNumberOfCoronas;
};
