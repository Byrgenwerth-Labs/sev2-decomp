#include "Entity/StaticMessages/Cutscene/Asura_Message_Cutscene_SetCamera.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Cutscene/Asura_Cutscene.h"
#include "Animation/Asura_Hierarchy_Tween.h"
#include "Entity/Container/Asura_ContainerState.h"



















































































// match: 0x00F52F30
// Asura_Message_Cutscene_SetCamera::Initialise
void Asura_Message_Cutscene_SetCamera::Initialise(Asura_StaticMessage *pxMessage)
{
    m_uCameraHash = 0u;
}


// match: 0x00F52F80
// Asura_Message_Cutscene_SetCamera::ReadFromChunkStream
void Asura_Message_Cutscene_SetCamera::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion <= CURRENT_VERSION) {

        xStream >> m_uCameraHash;
    }
}
