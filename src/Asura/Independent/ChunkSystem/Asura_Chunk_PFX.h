#pragma once

#include "ChunkSystem/Asura_Chunk_Loaders.h"

class Asura_Chunk_Stream;

extern const char *szASURA_CHUNK_PFX_PFXTEMPS_ROOT;

class Asura_Chunk_PFX_ParticleTemp : public Asura_Chunk_Header {
public:
    enum {
        CHUNK_VERSION = 19,
        CHUNK_VERSION_SUPPORTED_BY_RETAIL = 18,
    };
    bool Process(Asura_Chunk_Stream &xStream) const;
    unsigned int m_uNameHash;
};

class Asura_Chunk_PFX_SourceTemp : public Asura_Chunk_Header {
public:
    enum {
        CHUNK_VERSION = 8,
        CHUNK_VERSION_SUPPORTED_BY_RETAIL = 8,
    };
    bool Process(Asura_Chunk_Stream &xStream) const;
    unsigned int m_uNameHash;
};

class Asura_Chunk_PFX_EffectTemp : public Asura_Chunk_Header {
public:
    enum {
        CHUNK_VERSION = 20,
        CHUNK_VERSION_SUPPORTED_BY_RETAIL = 19,
    };
    bool Process(Asura_Chunk_Stream &xStream) const;
    static void SetDesaturateLighting(float fValue);
    static float GetDesaturateLighting();
    static float s_fDesaturateLighting;
    unsigned int m_uNameHash;
};

class Asura_Chunk_PFX_TrailTemp : public Asura_Chunk_Header {
public:
    enum {
        CHUNK_VERSION = 8,
        CHUNK_VERSION_SUPPORTED_BY_RETAIL = 8,
    };
    bool Process(Asura_Chunk_Stream &xStream) const;
    unsigned int m_uNameHash;
};
