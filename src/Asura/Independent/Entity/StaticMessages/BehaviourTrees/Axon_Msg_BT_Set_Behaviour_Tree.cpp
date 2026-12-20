#include "Entity/StaticMessages/BehaviourTrees/Axon_Msg_BT_Set_Behaviour_Tree.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"































// match: 0x00F527A0
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
// Axon_Msg_BT_Set_Behaviour_Tree::Initialise
void Axon_Msg_BT_Set_Behaviour_Tree::Initialise(Asura_StaticMessage *pxMessage)
{
    m_uBTHashID = 0;
}




















// match: 0x00F527F0
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
// Axon_Msg_BT_Set_Behaviour_Tree::ReadFromChunkStream
void Axon_Msg_BT_Set_Behaviour_Tree::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion <= CURRENT_VERSION) {

        xStream >> m_iAction;
        xStream >> m_uBTHashID;
    }
}
