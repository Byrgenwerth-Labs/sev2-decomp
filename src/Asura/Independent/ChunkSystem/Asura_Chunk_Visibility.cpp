#include "ChunkSystem/Asura_Chunk_Visibility.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Visibility/Asura_Visibility_System.h"











// match: 0x00C65AB0
bool Asura_Chunk_OcclusionMesh::Process(int iFileHandle) const
{
    Asura_Chunk_File_Stream xStream(iFileHandle);

    return Asura_Visibility_System::LoadOcclusionMesh(xStream, Version);
}
