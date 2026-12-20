#include "Entity/CameraVolume/Sniper2_ClientEntity_CameraVolume.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
























// match: 0x01604850
Sniper2_ClientEntity_CameraVolume::Sniper2_ClientEntity_CameraVolume(unsigned short usClassification, unsigned int uGuid)
    : Asura_Entity(usClassification, uGuid), Asura_ClientEntity_CameraVolume(usClassification, uGuid)
{
}

// match: 0x01604950
Sniper2_ClientEntity_CameraVolume::~Sniper2_ClientEntity_CameraVolume()
{
}

// match: 0x01604A20
Asura_Entity *Sniper2_ClientEntity_CameraVolume::Create(unsigned int uGuid, Asura_Chunk_Stream &xStream)
{
    Sniper2_ClientEntity_CameraVolume *pxTempCamVolume = new Sniper2_ClientEntity_CameraVolume(51, uGuid);
    pxTempCamVolume->ReadFromChunkStream(xStream);
    return pxTempCamVolume;
}
