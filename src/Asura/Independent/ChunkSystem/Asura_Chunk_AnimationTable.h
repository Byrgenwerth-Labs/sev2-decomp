#pragma once

#include "ChunkSystem/Asura_Chunk_Loaders.h"

class Asura_Chunk_Stream;

class Asura_Chunk_AnimationTable : public Asura_Chunk_Header {
    enum {
        CURRENT_VERSION = 5
    };
public:
    bool Process(int);
    int NumberOfPrimaryStates;
    int NumberOfSecondaryStates;
};

class Asura_Chunk_ExportedAnimationTable : public Asura_Chunk_Header {
public:
    bool Process(Asura_Chunk_Stream &) const;
};
