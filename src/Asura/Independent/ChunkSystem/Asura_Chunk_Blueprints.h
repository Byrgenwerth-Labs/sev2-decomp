#pragma once

#include "ChunkSystem/Asura_Chunk_Loaders.h"

class Asura_Chunk_File_Stream;

// guess: Asura_Chunk_Blueprints: out-of-line functions in Asura_Chunk_Blueprints.cpp (1)
// pdbx: 0x223C2, 16 bytes
class Asura_Chunk_Blueprints : public Asura_Chunk_Header {
public:
    enum {
        CHUNKFLAG_HAS_TOOLS_DATA = 1,
    };
private:
    enum {
        CURRENT_CHUNK_VERSION = 0,
    };
public:
    bool Process(Asura_Chunk_File_Stream &xStream) const;
private:
    static int s_iCurrentFileHandle;
};
