#include "Entity/StaticMessages/AttachmentSystem/Asura_Msg_Attachment_Container_ChangeState.h"
#include "ChunkSystem/Asura_Chunk_Entity.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"











































// match: 0x00F52360
// Asura_Msg_Attachment_Container_ChangeState::Initialise
void Asura_Msg_Attachment_Container_ChangeState::Initialise(Asura_StaticMessage *pxMessage)
{
    Asura_Msg_Attachment::Initialise(pxMessage);
    m_uStateID = 0u;



}



// match: 0x00F523D0
// Asura_Msg_Attachment_Container_ChangeState::ReadFromChunkStream
void Asura_Msg_Attachment_Container_ChangeState::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage)
{
    Asura_Msg_Attachment::ReadFromChunkStream(xStream, pxStaticMessage);
    if (Asura_Chunk_StaticMessages::GetStaticMessageHeaderVersion() >= 8) {

        xStream >> m_uStateID;






    } else {
        unsigned int uOldVersion;
        xStream >> uOldVersion;
        switch (uOldVersion) {
        case 0: {

            xStream >> m_uStateID;





            break;
        }
        default: {







            ASURA_ASSERTF(false, "Chunk error, invalid version %d for reading", uOldVersion);
            break;
        }
        }
    }
}
