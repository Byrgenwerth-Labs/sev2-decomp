#include "Asura_Message_GUIMenu_Activate.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "GUIMenu/Asura_GUIMenu_Includes.h"
#include "Entity/Asura_Entity_System.h"

// data: 0x01A2E24C
int Asura_Message_GUIMenu_Activate::s_iSelectedMenuIndex = -1;

// data: 0x01BA6270
Asura_Message_GUIMenu_Activate *Asura_Message_GUIMenu_Activate::s_pxSelectedMenuMsgData = NULL;
#include "ChunkSystem/Asura_Chunk_Entity.h"
#include "ChunkSystem/Asura_Chunk_Loaders.h"
#include "Collections/Asura_Collection_Vector.h"
#include "Collections/Asura_CollectionHelper_Algorithms.h"
#include "Collections/Asura_CollectionHelper_Serialisation.h"
#include "Collections/Asura_Iterator_RandomAccessData.h"
#include "Collections/Deprecated/Asura_HashTree.h"
#include "Collections/Deprecated/Asura_List.h"
#include "Collections/Deprecated/Asura_TemplateTree.h"
#include "Core/Asura_Any_Type.h"
#include "Core/Asura_Graph.h"
#include "Core/Asura_TextureFlags.h"
#include "Entity/Asura_Entity.h"
#include "Entity/Asura_Entity_Renderable.h"
#include "Entity/Asura_StaticMessageBlock.h"
#include "Entity/Asura_StaticMessage_System.h"
#include "GUIMenu/Asura_GUIMenu_Animator.h"
#include "GUIMenu/Asura_GUIMenu_CommandConsole.h"
#include "GUIMenu/Asura_GUIMenu_Menu_Page.h"
#include "GUIMenu/Asura_GUIMenu_Modifier.h"
#include "GUIMenu/Asura_GUIMenu_Root.h"
#include "Network/Asura_Message.h"
#include "Rendering/Asura_Colour.h"
#include "Rendering/Asura_RenderStates.h"
#include "Debugging/Asura_Platform_CPUProfile.h"









// match: 0x00F54460
// Asura_Message_GUIMenu_Activate::Initialise
void Asura_Message_GUIMenu_Activate::Initialise(Asura_StaticMessage *pxMessage)
{
    m_uHashMenuPageID = 0u;
}


// match: 0x00F544B0
// Asura_Message_GUIMenu_Activate::ReadFromChunkStream
void Asura_Message_GUIMenu_Activate::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion <= CURRENT_VERSION) {

        xStream >> m_uHashMenuPageID;
    }
}
