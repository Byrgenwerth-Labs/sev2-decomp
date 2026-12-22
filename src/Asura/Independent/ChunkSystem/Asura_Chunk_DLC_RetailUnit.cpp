#include "ChunkSystem/Asura_Chunk_DLC_RetailUnit.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Network/DLC/Asura_DLC_RetailUnit.h"















// match: 0x00C23540
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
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
