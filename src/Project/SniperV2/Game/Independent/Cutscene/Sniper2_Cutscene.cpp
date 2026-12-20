#include "Cutscene/Sniper2_Cutscene.h"
#include "ChunkSystem/Asura_Chunk_Cutscene.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"



















// match: 0x0150D840
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (4/4 functions MATCH, target Sniper2_Cutscene.obj has no .rtc contributions)
Sniper2_Cutscene::Sniper2_Cutscene(const Asura_String &xName)
    : PARENT(xName)
{
}
// match: 0x0150D970
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (4/4 functions MATCH, target Sniper2_Cutscene.obj has no .rtc contributions)
void Sniper2_Cutscene::ReadFromChunkStream(Asura_Chunk_Stream &xStream, const Asura_Chunk_Cutscene *pxChunk)
{
    PARENT::ReadFromChunkStream(xStream, pxChunk);

    if (pxChunk->Version > PRE_SNIPER2_VERSION)
    {
        unsigned int uVersion = 0;
        xStream >> uVersion;
    }
}
