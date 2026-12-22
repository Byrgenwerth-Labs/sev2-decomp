#include "Entity/StaticMessages/GS2/Axon_Msg_GS2_Set_Node_Params.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "AnimTemplates/Axon_Gamescene_AnimTemplates.h"

// data: 0x01BA6258
bool Axon_Msg_GS2_Set_Node_Params::s_bRequestRefreshMessageOverlay = false;





































// match: 0x00F53D60
// Axon_Msg_GS2_Set_Node_Params::Initialise
void Axon_Msg_GS2_Set_Node_Params::Initialise(Asura_StaticMessage *pxMessage)
{
}


// match: 0x00F53DA0
// Axon_Msg_GS2_Set_Node_Params::ReadFromChunkStream
void Axon_Msg_GS2_Set_Node_Params::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion <= CURRENT_VERSION) {

        xStream >> m_iDataValidFlags;
        xStream >> m_bStopAtNode;
        xStream >> m_uAnimSet;
        xStream >> m_iExitCondition;
        xStream >> m_fMinExitWaitTime;
        xStream >> m_fMaxExitWaitTime;
        if (uVersion == 0u) {


            xStream.Skip(3u);

        }
    }
}
