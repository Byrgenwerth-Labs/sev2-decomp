#pragma once

#include "ChunkSystem/Asura_Chunk_Loaders.h"

class Asura_Chunk_Stream;
class Asura_Entity_Server;
class Asura_SaveBlock_Base;
struct Asura_StaticMessage;
struct Tools_Entity_Data;

// pdbx: 0x1696D, 20 bytes
class Asura_Chunk_StaticMessages : public Asura_Chunk_Header {
public:
    enum ChunkFlags {
        ChunkFlag_HasToolsData = 1,
    };
    bool Process(Asura_Chunk_Stream &xStream);
    static void ReadSingleMessageFromChunkStream(int iVersion, Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxMessage, bool bHasToolsData);
    static int GetCurrentMaskedVersion();
    /* 0x0010 */ int NumberOfMessageBlocks;
    static int s_iStaticMessageHeaderVersion;
    // match: 0x00F52550
    static int GetStaticMessageHeaderVersion() { return s_iStaticMessageHeaderVersion; }
};

// guess: Asura_Chunk_Entity: out-of-line functions in Asura_Chunk_Entity.cpp (4)
// pdbx: 0x1697F, 24 bytes
class Asura_Chunk_Entity : public Asura_Chunk_Header {
public:
    enum ChunkFlags {
        ChunkFlag_ClientOnly = 1,
        ChunkFlag_ServerOnly = 2,
    };
    enum {
        CURRENT_CHUNK_VERSION = 0,
    };
    bool Process(const char *pcChunkBuffer) const;
    bool Process(Asura_Chunk_Stream &xStream) const;
    bool Project_Process(const char *pcChunkBfr) const;
    bool Project_ProcessClientEntities(const char *pcChunkBfr) const;
    static unsigned int Create(Asura_Entity_Server *pxEntity, Asura_SaveBlock_Base &xSaveBlock);
    static bool Create(Asura_Entity_Server *pxEntity, Asura_Chunk_Stream &xStream);
    /* 0x0010 */ unsigned int Guid;
    /* 0x0014 */ unsigned short Classification;
    /* 0x0016 */ unsigned short m_usPadding;
};

// guess: Asura_Chunk_Entity_ToolsData: out-of-line functions in Asura_Chunk_Entity.cpp (1)
// pdbx: 0x2234C, 32 bytes
class Asura_Chunk_Entity_ToolsData : public Asura_Chunk_Header {
public:
    bool Process(Asura_Chunk_Stream &xStream, Tools_Entity_Data *pxToolsData = NULL) const;
    /* 0x0010 */ unsigned int Guid;
    /* 0x0014 */ Asura_Vector_3 Position;
};

// guess: Asura_Chunk_StaticMessages_InGame: out-of-line functions in Asura_Chunk_Entity.cpp (4)
// pdbx: 0x1D857, 16 bytes
class Asura_Chunk_StaticMessages_InGame : public Asura_Chunk_Header {
public:
    bool Process(Asura_Chunk_Stream &xStream) const;
    bool Process(const char *pcChunkBuffer) const;
    static void Create(Asura_Chunk_Stream &xStream);
    static void Create(Asura_SaveBlock_Base &xSaveBlock);
};
