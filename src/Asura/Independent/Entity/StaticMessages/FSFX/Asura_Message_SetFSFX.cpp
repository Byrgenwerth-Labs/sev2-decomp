#include "Entity/StaticMessages/FSFX/Asura_Message_SetFSFX.h"
#include "Entity/StaticMessages/FSFX/Asura_Message_SetNewFSFX.h"
#include "Entity/Asura_StaticMessageBlock.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"





























// match: 0x00F53130
// Asura_Message_SetFSFX::Initialise
void Asura_Message_SetFSFX::Initialise(Asura_StaticMessage *pxMessage)
{
}


// match: 0x00F53170
// Asura_Message_SetFSFX::ReadFromChunkStream
void Asura_Message_SetFSFX::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage)
{
    unsigned int uVersion;
    unsigned int uFSFXHashID;
    Asura_Message_SetNewFSFX *pxMessage;
    xStream >> uVersion;
    uFSFXHashID = 0u;
    if (uVersion <= 0u) {
        xStream >> uFSFXHashID;
    }


    pxStaticMessage->DeallocateMessageData();
    pxStaticMessage->m_usMsgID = 39;
    pxStaticMessage->AllocateMessageData(12u, true);

    pxMessage = static_cast<Asura_Message_SetNewFSFX *>(pxStaticMessage->m_pData);
    pxMessage->SetFSFXHashID(uFSFXHashID);
    pxMessage->SetValue(1.0f);

}

// pdbx: functions the PDB places in Asura_Message_SetFSFX.obj whose lines are in other files (or that have none):
//   0x00F532A0  Asura_Message_SetNewFSFX::SetFSFXHashID  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\fsfx\asura_message_setnewfsfx.h:63
//   0x00F532F0  Asura_Message_SetNewFSFX::SetValue  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\fsfx\asura_message_setnewfsfx.h:65
