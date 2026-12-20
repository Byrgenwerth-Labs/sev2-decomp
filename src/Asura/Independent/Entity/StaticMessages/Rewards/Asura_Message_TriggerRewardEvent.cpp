#include "Entity/StaticMessages/Rewards/Asura_Message_TriggerRewardEvent.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "ChunkSystem/Asura_Chunk_Entity.h"
#include "Entity/Asura_StaticMessageBlock.h"
#include "Entity/Asura_Entity_System.h"

// data: 0x01BA62E8
Asura_Message_TriggerRewardEvent *Asura_Message_TriggerRewardEvent::s_pxTriggerRewardEventMessage = NULL;
#include "Blueprint/Asura_Blueprint.h"
#include "Blueprint/Asura_Blueprint_HashIDs.h"
#include "Blueprint/Asura_Blueprint_System.h"
#include "Collections/Asura_Collection_Vector.h"
#include "Collections/Asura_CollectionHelper_Algorithms.h"
#include "Collections/Asura_CollectionHelper_Serialisation.h"
#include "Collections/Asura_Iterator_RandomAccessData.h"
#include "Collections/Deprecated/Asura_HashTree.h"
#include "Collections/Deprecated/Asura_TemplateTree.h"
#include "Core/Asura_Any_Type.h"
#include "Core/Asura_Graph.h"
#include "Core/Asura_Graph_Store.h"
#include "Entity/Asura_Entity.h"
#include "Entity/Asura_Entity_Renderable.h"
#include "Entity/Asura_StaticMessage_System.h"
#include "Network/Asura_Message.h"
#include "Rendering/Asura_Colour.h"
#include "rewards/Asura_Rewards_System.h"
#include "Debugging/Asura_Platform_CPUProfile.h"
























// match: 0x00F57A10
// Asura_Message_TriggerRewardEvent::Initialise
void Asura_Message_TriggerRewardEvent::Initialise(Asura_StaticMessage *pxMessage)
{
    m_uEventHash = 0u;
    m_iEventData = 0;
}


// match: 0x00F57A60
// Asura_Message_TriggerRewardEvent::ReadFromChunkStream
void Asura_Message_TriggerRewardEvent::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion == CURRENT_VERSION) {

        xStream >> m_uEventHash;
        xStream >> m_iEventData;
    }
    if (uVersion == 0u) {

        xStream >> m_uEventHash;
        unsigned int uDummy;
        xStream >> uDummy;
        m_iEventData = uDummy;
    }
}
