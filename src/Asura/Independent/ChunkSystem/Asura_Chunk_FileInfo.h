#pragma once

#include "ChunkSystem/Asura_Chunk_Loaders.h"

#define ASURA_CHUNK_FILEINFO_VERSION 1

class Asura_Chunk_FileInfo : public Asura_Chunk_Header {
public:
    enum ChunkFlags {
        ChunkFlag_HasLocalisedFile = 1
    };

    bool Process(int iFileHandle) const;
    static int GetChunkSize();
};
