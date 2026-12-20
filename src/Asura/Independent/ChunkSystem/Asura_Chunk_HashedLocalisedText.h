#pragma once

#include "ChunkSystem/Asura_Chunk_Loaders.h"

#define ASURA_CHUNK_HASHEDLOCALISEDTEXT_VERSION 2

class Asura_Chunk_HashedLocalisedText : public Asura_Chunk_Header {
public:
    bool Process(int) const;
    int m_iNumberOfStrings;
};
