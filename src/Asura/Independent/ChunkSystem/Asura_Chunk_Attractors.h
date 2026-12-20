#pragma once

#include "ChunkSystem/Asura_Chunk_Loaders.h"

class Asura_Chunk_Stream;
class Asura_SaveBlock_Base;

class Asura_Chunk_Attractors : public Asura_Chunk_Header {
public:
    bool Process(int) const;
    enum {
        CHUNK_VERSION = 6
    };
};

class Asura_Chunk_Attractors_InGame : public Asura_Chunk_Header {
public:
    bool Process(Asura_Chunk_Stream &) const;
    bool Process(const char *) const;
    static void Create(Asura_Chunk_Stream &);
    static void Create(Asura_SaveBlock_Base *);
    enum {
        CHUNK_VERSION = 0
    };
};
