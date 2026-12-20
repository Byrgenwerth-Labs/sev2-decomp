#include "Entity/StaticMessages/AttachmentSystem/Asura_Msg_Attachment.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"











































// match: 0x00F521E0
// Asura_Msg_Attachment::Initialise
void Asura_Msg_Attachment::Initialise(Asura_StaticMessage *pxMessage)
{
    m_uAttachID = 0u;



}


// match: 0x00F52230
// Asura_Msg_Attachment::ReadFromChunkStream
void Asura_Msg_Attachment::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage)
{
    unsigned int uVersion;
    xStream >> uVersion;
    if (uVersion <= 1u) {
        xStream >> m_uAttachID;






    } else {



        ASURA_ASSERTF(false, "Chunk error, unhandled version %d for reading", uVersion);
    }
}
