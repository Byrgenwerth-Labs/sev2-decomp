#pragma once

#include "ChunkSystem/Asura_Chunk_Loaders.h"

class Asura_Chunk_Stream;
class Asura_SaveBlock_Base;

// guess: Asura_Chunk_StreamingBackgroundSound: out-of-line functions in Asura_Chunk_StreamingBackgroundSound.cpp (1)
// pdbx: 0x21F4C, 24 bytes
class Asura_Chunk_StreamingBackgroundSound : public Asura_Chunk_Header {
public:
    bool Process(Asura_Chunk_Stream &xStream) const;
    /* 0x0010 */ int m_iNumberOfSounds;
    /* 0x0014 */ int m_uSBSFlags;
};

// guess: Asura_Chunk_StreamingBackgroundSound_InGame: out-of-line functions in Asura_Chunk_StreamingBackgroundSound.cpp (4)
// pdbx: 0x1D86E, 16 bytes
class Asura_Chunk_StreamingBackgroundSound_InGame : public Asura_Chunk_Header {
public:
    enum {
        CHUNK_VERSION = 0,
    };
    bool Process(Asura_Chunk_Stream &xStream) const;
    bool Process(const char *pcChunkBuffer) const;
    static void Create(Asura_Chunk_Stream &xStream);
    static void Create(Asura_SaveBlock_Base *pxSaveBlock);
};
