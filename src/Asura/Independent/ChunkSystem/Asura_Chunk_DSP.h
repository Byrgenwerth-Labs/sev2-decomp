#pragma once

#include "ChunkSystem/Asura_Chunk_Loaders.h"

class Asura_Chunk_DSP : public Asura_Chunk_Header {
public:
    bool Process(const int iFileHandle);

private:
    static const int iCURRENT_VERSION;
};
