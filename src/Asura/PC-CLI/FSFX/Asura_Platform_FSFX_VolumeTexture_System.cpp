#include "FSFX/Asura_FSFX_VolumeTexture_System.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"

// match: 0x013E72D0
void Asura_VolumeTexture_System::Platform_Initialise() {}

// match: 0x013E7300
void Asura_VolumeTexture_System::Platform_Reset() {}

// match: 0x013E7330
void Asura_VolumeTexture_System::Platform_Shutdown() {}

// match: 0x013E7360
bool Asura_VolumeTexture_System::Load(Asura_Chunk_Stream &xStream, int iVersion)
{
    int iNodeCount;
    xStream >> iNodeCount;

    for (int i = 0; i < iNodeCount; ++i)
    {
        unsigned int xHash;
        xStream >> xHash;

        unsigned int uWidth;
        xStream >> uWidth;

        unsigned int uHeight;
        xStream >> uHeight;

        unsigned int uDepth;
        xStream >> uDepth;

        unsigned int uSize = uWidth * uHeight * uDepth * 4;
        xStream.Skip(uSize);
    }

    return true;
}
