#include "Entity/StaticMessages/BehaviourTrees/Axon_Msg_BT_Set_Behaviour_Tree.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Network/Asura_Network.h"
#include "Network/Asura_Message.h"
#include "Entity/Asura_Entity_System.h"
#include "Entity/Asura_StaticMessage_System.h"
#include "Camera/Asura_Camera.h"
#include "Collections/Asura_Iterator_BinaryTreeData.h"
#include "Camera/Asura_Frustum_Planes.h"
#include "Blueprint/Asura_Blueprint.h"
#include "Entity/Asura_Entity.h"
#include "ChunkSystem/Asura_Chunk_Entity.h"
#include "ChunkSystem/Asura_Chunk_Loaders.h"
#include "Entity/Asura_Entity_Renderable.h"
#include "Entity/Asura_StaticMessageBlock.h"
#include "Entity/Triggers/Asura_ServerEntity_LogicTrigger.h"
#include "BehaviourTrees/Axon_BehaviourTree_System.h"
#include "BehaviourTrees/Axon_BehaviourTree_Types.h"
















// match: 0x00F527A0
// Axon_Msg_BT_Set_Behaviour_Tree::Initialise
void Axon_Msg_BT_Set_Behaviour_Tree::Initialise(Asura_StaticMessage *pxMessage)
{
    m_uBTHashID = 0;
}





















// match: 0x00F527F0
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
