#include "Asura_Message_GUIMenu_Activate.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "GUIMenu/Asura_GUIMenu_Includes.h"
#include "Entity/Asura_Entity_System.h"

// data: 0x01A2E24C
int Asura_Message_GUIMenu_Activate::s_iSelectedMenuIndex = -1;

// data: 0x01BA6270
Asura_Message_GUIMenu_Activate *Asura_Message_GUIMenu_Activate::s_pxSelectedMenuMsgData = NULL;


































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
