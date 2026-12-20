#include "ChunkSystem/Asura_Chunk_Blueprints.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Blueprint/Asura_Blueprint_System.h"




























// data: 0x01A2C62C
int Asura_Chunk_Blueprints::s_iCurrentFileHandle = -1;






// match: 0x00C170B0
bool Asura_Chunk_Blueprints::Process(Asura_Chunk_File_Stream &xStream) const
{
    if (Version == CURRENT_CHUNK_VERSION) {

        s_iCurrentFileHandle = xStream.GetFileHandle();
        Asura_Blueprint_System::ReadFromChunkStream(xStream, (Flags & CHUNKFLAG_HAS_TOOLS_DATA) != 0);
        s_iCurrentFileHandle = -1;
        return true;

    } else {

        ASURA_ASSERTF(false, "Asura_Chunk_Blueprints::Process - unhandled chunk version (%d)", Version);
        return false;
    }
}
