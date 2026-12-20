#include "ChunkSystem/Asura_Chunk_Texture_Streaming.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_Texture_Streaming.h"




































































// match: 0x00C64890
// Asura_Chunk_Texture_Streaming::Process
bool Asura_Chunk_Texture_Streaming::Process(int iFileHandle) const
{
    Asura_Chunk_File_Stream xStream(iFileHandle);
    unsigned int uNumberOfTextures;
    xStream >> uNumberOfTextures;
    xStream >> Asura_Texture_Streaming_System::s_xTextureStreamingFilename;
    Asura_ChunkLoading_System::FixUpDirectoryPathInReferencedFile(iFileHandle, Asura_Texture_Streaming_System::s_xTextureStreamingFilename.GetString());
    Asura_Texture_Streaming_System::s_uNumberOfStreamingTextures = uNumberOfTextures;
    for (unsigned int u = 0; u < uNumberOfTextures; ++u) {
        Asura_Streaming_Texture *const pxTexture = Asura_Texture_Streaming_System::GetStreamingTexture(u);
        unsigned int uHashID;
        unsigned int uFilePosition;
        unsigned int uFileSize;
        unsigned int uChunkFlags;
        xStream >> uHashID;
        xStream >> uFilePosition;
        xStream >> uFileSize;
        if (Version > 0) {
            xStream >> uChunkFlags;
        } else {
            uChunkFlags = 0;
        }
        pxTexture->Initialise(uHashID, uFilePosition, uFileSize, uChunkFlags);
    }
    return true;
}
