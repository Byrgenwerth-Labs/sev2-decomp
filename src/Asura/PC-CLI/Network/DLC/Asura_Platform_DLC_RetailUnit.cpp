#include "Asura_Platform_DLC_RetailUnit.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"













// match: 0x013EAB60
void Asura_Platform_DLC_RetailUnit::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    PARENT::ReadFromChunkStream(xStream);
}
// match: 0x013EABC0
bool Asura_Platform_DLC_RetailUnit::Platform_IsOwned() const
{
    return false;
}
// match: 0x013EAC00
void Asura_Platform_DLC_RetailUnit::Platform_SetIDFromBlueprint(unsigned int uBPTypeHash) {}
