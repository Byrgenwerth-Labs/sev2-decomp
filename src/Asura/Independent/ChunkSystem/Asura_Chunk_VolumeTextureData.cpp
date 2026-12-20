#include "ChunkSystem/Asura_Chunk_VolumeTextureData.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "FSFX/Asura_FSFX_VolumeTexture_System.h"












// match: 0x00C65B90
bool Asura_Chunk_VolumeTextureData::Process(Asura_Chunk_Stream &xStream) const
{
    if (Version > CHUNK_VERSION)
    {
        ASURA_ASSERT(false, "Chunk version is too new. You need a new executable.");
        return false;
    }

    return Asura_VolumeTexture_System::Load(xStream, Version);
}
