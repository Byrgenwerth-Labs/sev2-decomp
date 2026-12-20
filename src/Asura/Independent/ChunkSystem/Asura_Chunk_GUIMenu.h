#pragma once

#include "ChunkSystem/Asura_Chunk_Loaders.h"

class Asura_Chunk_Stream;

// guess: Asura_Chunk_GUIMenu: out-of-line functions in Asura_Chunk_GUIMenu.cpp (2)
// pdbx: 0x223DC, 16 bytes
class Asura_Chunk_GUIMenu : public Asura_Chunk_Header {
public:
    bool Process(Asura_Chunk_Stream &xStream) const;
    bool ReadChunkData(Asura_Chunk_Stream &xStream) const;
};

// guess: Asura_Chunk_GUIMenu_AnimatorSequences: out-of-line functions in Asura_Chunk_GUIMenu.cpp (1)
// pdbx: 0x223D4, 16 bytes
class Asura_Chunk_GUIMenu_AnimatorSequences : public Asura_Chunk_Header {
public:
    bool Process(Asura_Chunk_Stream &xStream) const;
};

// guess: Asura_Chunk_GUIMenu_Audio: out-of-line functions in Asura_Chunk_GUIMenu.cpp (1)
// pdbx: 0x223E4, 16 bytes
class Asura_Chunk_GUIMenu_Audio : public Asura_Chunk_Header {
public:
    bool Process(Asura_Chunk_Stream &xStream) const;
};

// guess: Asura_Chunk_GUIMenu_TextPage: out-of-line functions in Asura_Chunk_GUIMenu.cpp (1)
// pdbx: 0x223EC, 16 bytes
class Asura_Chunk_GUIMenu_TextPage : public Asura_Chunk_Header {
public:
    bool Process(Asura_Chunk_Stream &xStream) const;
};
