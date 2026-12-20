#include "ChunkSystem/Asura_Chunk_RenderSettings.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"


















// match: 0x00C55720
bool Asura_Chunk_RenderSettings::Process(Asura_Chunk_Stream &xStream) const
{


    if (Version > 0) {

        ASURA_ASSERTF(false, "Unknown chunk version %d for render settings", Version);
        return false;


    } else {

        Asura_String xReflectanceName;



        xStream >> xReflectanceName;

        return true;
    }
}
