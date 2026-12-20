#include "ChunkSystem/Asura_Chunk_DLC_RetailUnit.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Network/DLC/Asura_DLC_RetailUnit.h"
















// match: 0x00C23540
bool Asura_Chunk_DLC_RetailUnit::Process(Asura_Chunk_Stream &xStream) const
{
    Asura_DLC_RetailUnit *pxTemp = new Asura_DLC_RetailUnit();

    if (pxTemp)
    {
        pxTemp->ReadFromChunkStream(xStream);



        if (!Asura_DLC_RetailUnit::AddRetailUnitToList(pxTemp))
        {
            delete pxTemp;
        }

        return true;
    }

    return false;
}
