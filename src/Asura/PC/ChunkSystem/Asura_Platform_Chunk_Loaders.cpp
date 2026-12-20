#include "ChunkSystem/Asura_Chunk_Loaders.h"















// match: 0x013EAD50
char *Asura_ChunkLoading_System::Platform_GetTempChunkMemory(unsigned int uBytesReqd)
{
    return new (__FILE__, __LINE__, 0) char[uBytesReqd];
}
// match: 0x013EADC0
void Asura_ChunkLoading_System::Platform_ReturnTempChunkMemory(char *pcTempMem)
{
    delete[] pcTempMem;
}
