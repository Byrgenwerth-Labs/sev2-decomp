#include "Entity/StaticMessages/AttachmentSystem/Asura_Msg_Attachment_Create.h"
#include "ChunkSystem/Asura_Chunk_Entity.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"














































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
