#pragma once

#include "ChunkSystem/Asura_Chunk_Loaders.h"

class Asura_Chunk_LocalText : public Asura_Chunk_Header {
public:
    bool Process(int) const;
    int NumEntries;
};

class Asura_Chunk_LocalText_Page : public Asura_Chunk_Header {
public:
    bool Process(int) const;
    unsigned int m_uHashID;
    unsigned int m_uNumEntries;
};
