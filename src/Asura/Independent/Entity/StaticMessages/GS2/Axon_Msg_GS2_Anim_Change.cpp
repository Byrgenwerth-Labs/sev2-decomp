#include "Entity/StaticMessages/GS2/Axon_Msg_GS2_Anim_Change.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "AnimTemplates/Axon_Gamescene_AnimTemplates.h"

// data: 0x01BA6240
Axon_Msg_GS2_Anim_Change *Axon_Msg_GS2_Anim_Change::s_pxGS2AnimChangeMessage = NULL;







































// match: 0x00F53460
void Axon_Msg_GS2_Anim_Change::Initialise(Asura_StaticMessage *pxMessage)
{
}



// match: 0x00F534A0
void Axon_Msg_GS2_Anim_Change::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion <= CURRENT_VERSION)
    {
        xStream >> m_uAnimSet;
    }
}
