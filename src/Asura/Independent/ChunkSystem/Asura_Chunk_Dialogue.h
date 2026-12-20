#pragma once

#include "ChunkSystem/Asura_Chunk_Loaders.h"

class Asura_Chunk_Stream;
class Asura_SaveBlock_Base;

class Asura_Chunk_Dialogue_Event : public Asura_Chunk_Header {
public:
    bool Process(Asura_Chunk_Stream &xStream) const;
};

class Asura_Chunk_Dialogue_Event_Template : public Asura_Chunk_Header {
public:
    bool Process(Asura_Chunk_Stream &xStream) const;
};

class Asura_Chunk_Dialogue_Line_Template : public Asura_Chunk_Header {
public:
    bool Process(Asura_Chunk_Stream &xStream) const;
};

class Asura_Chunk_Dialogue_Line : public Asura_Chunk_Header {
public:
    bool Process(Asura_Chunk_Stream &xStream) const;
};

class Asura_Chunk_Dialogue_InGame : public Asura_Chunk_Header {
public:
    bool Process(Asura_Chunk_Stream &xStream) const;
    bool Process(const char *szFilename) const;
    static void Create(Asura_Chunk_Stream &xStream);
    static void Create(Asura_SaveBlock_Base *pxSaveBlock);
};
