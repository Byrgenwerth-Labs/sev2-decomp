#pragma once

#include "ChunkSystem/Asura_Chunk_Loaders.h"

class Asura_Chunk_ResourceFile : public Asura_Chunk_Header {
public:
    bool Process(int);
    unsigned int Type;
    unsigned int SubType;
    unsigned int FileSize;
    enum TextureFlags {
        TF_XBOX360_TEXTURE_XPR = 1,
        TF_SRGB = 2,
        TF_XBOX360_TEXTURE_XBTEX = 4
    };
    enum SoundFlags {
        SF_LOOPING = 1,
        SF_DYNAMICLOAD = 2
    };
    enum FilenameResourceFlags {
        FRF_LOCALISE_FILENAME = 1
    };

protected:
    bool Platform_Process(int, const char *);
};
