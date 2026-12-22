#include "Entity/StaticMessages/PFX/Asura_Message_PlayPFXOnEntity.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Animation/Asura_PlatformHierarchy.h"
#include "Animation/Asura_Hierarchy.h"
#include "Animation/Asura_AnimationBlend.h"
#include "Animation/Asura_AnimationController_Group.h"
#include "Entity/Container/Asura_ContainerState.h"

































// match: 0x00F54D80
// Asura_Message_PlayPFXOnEntity::Initialise
void Asura_Message_PlayPFXOnEntity::Initialise(Asura_StaticMessage *pxMessage)
{
    m_uPFXEffectHash = 0u;
    m_uMarkerHash = 0u;
    m_uPlayPFXFlags = 0u;
}


// match: 0x00F54DE0
// Asura_Message_PlayPFXOnEntity::ReadFromChunkStream
void Asura_Message_PlayPFXOnEntity::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion <= CURRENT_VERSION) {

        xStream >> m_uPFXEffectHash;
        xStream >> m_uMarkerHash;
        xStream >> m_uPlayPFXFlags;

        for (unsigned int u = 0; u < 16u; u++) {

            xStream >> m_xMarkerString[u];
        }
    }
}
