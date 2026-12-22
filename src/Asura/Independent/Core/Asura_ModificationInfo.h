#pragma once
#include "Core/Asura_Time_System.h"
class Asura_Chunk_Stream;

class Asura_ModificationInfo {
public:
    static void WriteBlankDataToChunkStream(Asura_Chunk_Stream &xStream);
    static void SkipInChunkStream(Asura_Chunk_Stream &xStream);

    enum {
        CURRENT_CHUNK_VERSION = 1
    };
};
