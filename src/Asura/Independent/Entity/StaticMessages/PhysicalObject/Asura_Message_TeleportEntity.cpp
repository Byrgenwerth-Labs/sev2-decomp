#include "Entity/StaticMessages/PhysicalObject/Asura_Message_TeleportEntity.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"

// data: 0x01BA62C0
Asura_StaticMessage *Asura_Message_TeleportEntity::s_pxSelectedStaticMessage = NULL;
// data: 0x01BA62C4
Asura_Dialog *Asura_Message_TeleportEntity::s_pxTeleportEntityDialog = NULL;




































// match: 0x00F55770
// Asura_Message_TeleportEntity::Initialise
void Asura_Message_TeleportEntity::Initialise(Asura_StaticMessage *pxMessage)
{
    m_uGuidToTeleport = 999u;
}


// match: 0x00F557C0
// Asura_Message_TeleportEntity::ReadFromChunkStream
void Asura_Message_TeleportEntity::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion <= 0u) {

        xStream >> m_uGuidToTeleport;
    }
}

// pdbx: globals the PDB places in Asura_Message_TeleportEntity.obj (their lines are not recorded):
//   0x01BA62C0  Asura_StaticMessage *Asura_Message_TeleportEntity::s_pxSelectedStaticMessage;
//   0x01BA62C4  Asura_Dialog *Asura_Message_TeleportEntity::s_pxTeleportEntityDialog;
