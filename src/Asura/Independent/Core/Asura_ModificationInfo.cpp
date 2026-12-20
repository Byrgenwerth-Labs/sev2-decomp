#include "Core/Asura_ModificationInfo.h"
#include "Core/Asura_Time_System.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"













// match: 0x00CD2BF0
void Asura_ModificationInfo::WriteBlankDataToChunkStream(Asura_Chunk_Stream &xStream)
{
    xStream << 0u;
}
// match: 0x00CD2C40
void Asura_ModificationInfo::SkipInChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    ASURA_ASSERTF(uVersion <= CURRENT_CHUNK_VERSION, "Unexpected version %d in Asura_ModificationInfo::SkipDataInChunkStream", uVersion);

    if (uVersion == 0)
    {
        return;
    }

    xStream.SkipString();
    xStream.SkipString();
    xStream.Skip(sizeof(Asura_Time) * 2);
}
