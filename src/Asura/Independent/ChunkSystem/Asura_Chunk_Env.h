#pragma once

#include "ChunkSystem/Asura_Chunk_Loaders.h"

#define ASURA_CHUNK_ENVIRONMENT_MODULELIST_VERSION 7

// guess: Asura_Chunk_Environment_ModuleList: out-of-line functions in Asura_Chunk_Env.cpp (1)
// pdbx: 0x2225A, 20 bytes
class Asura_Chunk_Environment_ModuleList : public Asura_Chunk_Header {
public:
    bool Process(int fileHandle);
    /* 0x0010 */ int m_iNumberOfModules;
};
