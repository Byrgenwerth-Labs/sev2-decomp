#include "Asura_Message_SetNewFSFX.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"






































// match: 0x00F53340
// Asura_Message_SetNewFSFX::Initialise
void Asura_Message_SetNewFSFX::Initialise(Asura_StaticMessage *pxMessage)
{
    m_uFSFXHashID = 0u;
}


// match: 0x00F53390
// Asura_Message_SetNewFSFX::ReadFromChunkStream
void Asura_Message_SetNewFSFX::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion <= CURRENT_VERSION) {

        xStream >> m_uFSFXHashID;
        xStream >> m_fValue;
        xStream >> m_fTime;
    }
}
