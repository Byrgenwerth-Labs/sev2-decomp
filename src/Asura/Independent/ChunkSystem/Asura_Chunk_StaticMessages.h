#pragma once

#include "ChunkSystem/Asura_Chunk_Loaders.h"

class Asura_Chunk_Stream;
struct Asura_StaticMessage;

class Asura_Chunk_StaticMessages : public Asura_Chunk_Header {
public:
    enum ChunkFlags {
        ChunkFlag_HasToolsData = 1
    };

    bool Process(Asura_Chunk_Stream &xStream);
    static void ReadSingleMessageFromChunkStream(int iMessageVersion, Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxMessage, bool bHasToolsData);
    static int GetCurrentMaskedVersion();
    static int GetStaticMessageHeaderVersion();

    int NumberOfMessageBlocks;
    static int s_iStaticMessageHeaderVersion;
};
