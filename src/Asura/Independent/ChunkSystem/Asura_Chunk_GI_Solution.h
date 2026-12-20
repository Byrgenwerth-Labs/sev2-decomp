#pragma once

#include "ChunkSystem/Asura_Chunk_Loaders.h"

class Asura_Chunk_Stream;
class Asura_SaveBlock;

class Asura_Chunk_GI_Solution : public Asura_Chunk_Header {
public:
    bool Process(int hFile) const;
    static bool Create(Asura_SaveBlock &xSaveBlock);
    static bool Create(Asura_Chunk_Stream &xStream);

    enum { CHUNK_VERSION = 3 };
    enum ChunkFlags {
        ChunkFlag_SamplesValid = 0x01,
        ChunkFlag_SamplesUncompressed = 0x02
    };

private:
    unsigned int m_uNumberOfSamples;
};
