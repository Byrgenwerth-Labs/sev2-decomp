#pragma once

#include "ChunkSystem/Asura_Chunk_Loaders.h"

// guess: Axon_Chunk_BehaviourTrees: out-of-line functions in Axon_Chunk_BehaviourTrees.cpp (1)
// pdbx: 0x5576, 16 bytes
class Axon_Chunk_BehaviourTrees : public Asura_Chunk_Header {
public:
    bool Process(int iFileHandle) const;
private:
    static const int iCURRENT_VERSION = 0;
    static const unsigned int uEXPORTED_CHUNK_FLAG = 1;
};

// guess: Axon_Chunk_Blackboards: out-of-line functions in Axon_Chunk_BehaviourTrees.cpp (1)
// pdbx: 0x557E, 16 bytes
class Axon_Chunk_Blackboards : public Asura_Chunk_Header {
public:
    bool Process(int iFileHandle) const;
private:
    static const int iCURRENT_VERSION = 0;
    static const unsigned int uEXPORTED_CHUNK_FLAG = 1;
};
