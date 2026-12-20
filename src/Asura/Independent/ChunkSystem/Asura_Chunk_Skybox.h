#pragma once

#include "ChunkSystem/Asura_Chunk_Loaders.h"

#define ASURA_CHUNK_SKYBOX_VERSION 13

// guess: Asura_Chunk_SkyBox: out-of-line functions in Asura_Chunk_Skybox.cpp (1)
// pdbx: 0x21F9B, 28 bytes
class Asura_Chunk_SkyBox : public Asura_Chunk_Header {
public:
    bool Process(int iFileHandle);
    /* 0x0010 */ float m_fRed;
    /* 0x0014 */ float m_fGreen;
    /* 0x0018 */ float m_fBlue;
};

// guess: Asura_Chunk_SkyBox_Shader: out-of-line functions in Asura_Chunk_Skybox.cpp (1)
// pdbx: 0x21FA1, 28 bytes
class Asura_Chunk_SkyBox_Shader : public Asura_Chunk_Header {
public:
    bool Process(int iFileHandle);
    /* 0x0010 */ float m_fRed;
    /* 0x0014 */ float m_fGreen;
    /* 0x0018 */ float m_fBlue;
};
