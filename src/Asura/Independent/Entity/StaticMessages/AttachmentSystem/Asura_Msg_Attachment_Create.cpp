#include "Entity/StaticMessages/AttachmentSystem/Asura_Msg_Attachment_Create.h"
#include "ChunkSystem/Asura_Chunk_Entity.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Blueprint/Asura_Blueprint.h"
#include "Blueprint/Asura_Blueprint_HashIDs.h"
#include "Blueprint/Asura_Blueprint_System.h"
#include "Camera/Asura_Camera.h"
#include "Camera/Asura_Frustum_Planes.h"
#include "Collections/Asura_Collection.h"
#include "Collections/Asura_Collection_BinaryTree.h"
#include "Collections/Asura_Collection_HashTable.h"
#include "Collections/Asura_Collection_LinkedList.h"
#include "Collections/Asura_Collection_Vector.h"
#include "Collections/Asura_CollectionHelper_Algorithms.h"
#include "Collections/Asura_CollectionHelper_Allocation.h"
#include "Collections/Asura_CollectionHelper_Iteration.h"
#include "Collections/Asura_CollectionHelper_Serialisation.h"
#include "Collections/Asura_Iterator_BinaryTreeData.h"
#include "Collections/Asura_Iterator_HashTable.h"
#include "Collections/Asura_Iterator_ListData.h"
#include "Collections/Asura_Iterator_RandomAccessData.h"
#include "Collections/Asura_Pair.h"
#include "Collections/Deprecated/Asura_HashTree.h"
#include "Collections/Deprecated/Asura_LinkList.h"
#include "Collections/Deprecated/Asura_TemplateTree.h"
#include "Core/Asura_Any_Type.h"
#include "Core/Asura_Callback.h"
#include "Core/Asura_ClassFactory.h"
#include "Core/Asura_Classified_List.h"
#include "Core/Asura_ClassifiedList_System.h"
#include "Core/Asura_DynamicBVH.h"
#include "Core/Asura_FunctionSequencer.h"
#include "Core/Asura_GeneralpurposeFunctors.h"
#include "Core/Asura_Graph.h"
#include "Core/Asura_Graph_Store.h"
#include "Core/Asura_HashedList.h"
#include "Core/Asura_LOS.h"
#include "Core/Asura_MemoryManagement_DebugOff.h"
#include "Core/Asura_Mempool.h"
#include "Core/Asura_Multithread.h"
#include "Core/Asura_StringBuffer.h"
#include "Core/Asura_Timers.h"
#include "Debugging/Asura_CPUProfile.h"
#include "Debugging/Asura_CPUProfile_Renderer.h"
#include "Debugging/Asura_Logfile.h"
#include "Entity/Asura_Entity.h"
#include "Entity/Asura_Entity_PeriodicClientUpdateList.h"
#include "Entity/Asura_Entity_Renderable.h"
// match: 0x00F52590
// Asura_Msg_Attachment_Create::Initialise
void Asura_Msg_Attachment_Create::Initialise(Asura_StaticMessage *pxMessage)
{
    Asura_Msg_Attachment::Initialise(pxMessage);
    m_uMarkerID = 0u;
    m_uBlueprintID = 0u;



}

















// match: 0x00F52600
// Asura_Msg_Attachment_Create::ReadFromChunkStream
void Asura_Msg_Attachment_Create::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage)
{
    Asura_Msg_Attachment::ReadFromChunkStream(xStream, pxStaticMessage);
    if (Asura_Chunk_StaticMessages::GetStaticMessageHeaderVersion() >= 8) {



        xStream >> m_uMarkerID;
        xStream >> m_uBlueprintID;





    } else {
        unsigned int uOldVersion;

        xStream >> uOldVersion;
        switch (uOldVersion) {
        case 1: {


            xStream >> m_uMarkerID;
            xStream >> m_uBlueprintID;




            break;
        }
        default: {


            ASURA_ASSERTF(false, "Chunk error, invalid version %d for reading", uOldVersion);
            break;
        }
        }
    }
}
