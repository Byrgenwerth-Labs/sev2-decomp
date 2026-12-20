#include "ChunkSystem/Asura_Chunk_ReverbVolumes.h"
#include "Sound/Asura_ReverbVolume_System.h"

















// match: 0x00C563D0
// Asura_Chunk_ReverbVolumes::Process
bool Asura_Chunk_ReverbVolumes::Process(Asura_Chunk_Stream &xStream) const
{


    if (Version > 0) {

        ASURA_ASSERTF(false, "Unknown chunk version %d for reverb volumes", Version);
        return false;
    }

    Asura_ReverbVolume_Controller *pxController = Asura_ReverbVolume_System::GetReverbVolumeController();
    ASURA_ASSERT(pxController, "");

    pxController->ReadFromChunkStream(xStream);

    return true;
}
