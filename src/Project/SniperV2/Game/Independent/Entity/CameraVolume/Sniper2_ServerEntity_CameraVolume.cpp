#include "Entity/CameraVolume/Sniper2_ServerEntity_CameraVolume.h"
#include "Entity/CameraVolume/Sniper2_ClientEntity_CameraVolume.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"






















// match: 0x01604D60
// Sniper2_ServerEntity_CameraVolume::Create
Asura_Entity *Sniper2_ServerEntity_CameraVolume::Create(unsigned int uGUID)
{
    return new Sniper2_ServerEntity_CameraVolume(51, uGUID);
}

// match: 0x01604E10
// Sniper2_ServerEntity_CameraVolume::Sniper2_ServerEntity_CameraVolume
Sniper2_ServerEntity_CameraVolume::Sniper2_ServerEntity_CameraVolume(unsigned short usClassification, bool bActive)
    : Asura_ServerEntity_CameraVolume(usClassification, bActive)
{
}

// match: 0x01604EF0
// Sniper2_ServerEntity_CameraVolume::Sniper2_ServerEntity_CameraVolume
Sniper2_ServerEntity_CameraVolume::Sniper2_ServerEntity_CameraVolume(unsigned short usClassification, unsigned int uGuid)
    : Asura_ServerEntity_CameraVolume(usClassification, uGuid)
{
}

// match: 0x01604F60
// Sniper2_ServerEntity_CameraVolume::~Sniper2_ServerEntity_CameraVolume
Sniper2_ServerEntity_CameraVolume::~Sniper2_ServerEntity_CameraVolume()
{
}

// match: 0x01604FC0
// Sniper2_ServerEntity_CameraVolume::WriteToChunkStream
void Sniper2_ServerEntity_CameraVolume::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    Asura_ServerEntity_CameraVolume::WriteToChunkStream(xStream);
    Sniper2_ClientEntity_CameraVolume *pxClient = Sniper2_ClientEntity_CameraVolume::FindEntity(GetGuid());
    if (pxClient != NULL) {
        pxClient->m_xProperties.WriteToChunkStream(xStream);
    }
}






// match: 0x016050B0
void Sniper2_ServerEntity_CameraVolume::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    if (xStream.PeekUInt() < 1000u) {
        Asura_ServerEntity_CameraVolume::ReadFromChunkStream(xStream);
        Sniper2_CameraVolumeData::SkipStream(xStream);
        return;
    }
    unsigned int uVersion;
    xStream >> uVersion;


    ASURA_ASSERT(uVersion <= uCHUNK_VERSION, "Unsupported chunk version");
    Asura_ServerEntity_CameraVolume::ReadFromChunkStream(xStream);
    Sniper2_CameraVolumeData::SkipStream(xStream);
}
