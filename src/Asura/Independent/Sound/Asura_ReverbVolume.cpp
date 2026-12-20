#include "Asura_ReverbVolume.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"

#define ASURA_REVERBVOLUME_CHUNK_VERSION 3





















// match: 0x011B2110
Asura_Zone *Asura_ReverbVolume_Controller::AllocateZone(const bool bCreateFromLoad)
{
    return new Asura_ReverbVolume(bCreateFromLoad);
}











// match: 0x011B21C0
Asura_ReverbVolume::Asura_ReverbVolume(const bool bCreateFromLoad) : Asura_Zone(bCreateFromLoad), m_uReverbType(0), m_fReverbAmount(1.0f)
{
}
// match: 0x011B2300
Asura_ReverbVolume::~Asura_ReverbVolume()
{
}
// match: 0x011B2360
void Asura_ReverbVolume::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    int iVersion;
    xStream >> iVersion;
    ASURA_ASSERTF(iVersion <= ASURA_REVERBVOLUME_CHUNK_VERSION, "Unknown chunk version %d for reverb volume", iVersion);
    Asura_Zone::ReadFromChunkStream(xStream);
    xStream >> m_uReverbType;
    if (iVersion >= 1) {
        xStream >> m_fReverbAmount;
    }
}






























// match: 0x011B24B0
float Asura_ReverbVolume::GetPriority(int iVolumeIndex) const
{
    return -GetVolumeSize(iVolumeIndex);
}
