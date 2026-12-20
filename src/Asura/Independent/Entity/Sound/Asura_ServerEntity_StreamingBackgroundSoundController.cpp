#include "Entity/Sound/Asura_ServerEntity_StreamingBackgroundSoundController.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Network/Asura_Message.h"
#include "Network/Asura_Network.h"
























// match: 0x00E66A10
Asura_ServerEntity_StreamingBackgroundSoundController::Asura_ServerEntity_StreamingBackgroundSoundController(unsigned short usClassification, unsigned int uGuid)
    : Asura_Entity_Server(usClassification, uGuid), m_uSoundID(0u)
{
    SetNeverUpdateClient();
    SetNeverUpdates(true);
}



// match: 0x00E66B90
Asura_ServerEntity_StreamingBackgroundSoundController::~Asura_ServerEntity_StreamingBackgroundSoundController()
{
}




// match: 0x00E66BF0
Asura_Entity *Asura_ServerEntity_StreamingBackgroundSoundController::Create(unsigned int uGuid)
{
    return new Asura_ServerEntity_StreamingBackgroundSoundController(76, uGuid);
}
// match: 0x00E66CA0
void Asura_ServerEntity_StreamingBackgroundSoundController::Create(unsigned int uGuid, Asura_Chunk_Stream &xStream)
{
    Asura_ServerEntity_StreamingBackgroundSoundController *pxEntity = new Asura_ServerEntity_StreamingBackgroundSoundController(76, uGuid);
    pxEntity->ReadFromChunkStream(xStream);
}

// match: 0x00E66D70
void Asura_ServerEntity_StreamingBackgroundSoundController::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    int iVersion;
    xStream >> iVersion;

    ASURA_ASSERTF(iVersion <= CHUNK_VERSION, "Unknown chunk version %d for streaming background sound controller", iVersion);
    Asura_Entity_Server::ReadFromChunkStream(xStream);
    xStream >> m_uSoundID;
}

// match: 0x00E66EA0
void Asura_ServerEntity_StreamingBackgroundSoundController::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << 0;
    Asura_Entity_Server::WriteToChunkStream(xStream);
    xStream << m_uSoundID;
}

// match: 0x00E66F20
void Asura_ServerEntity_StreamingBackgroundSoundController::OnEntityActivateMessage()
{
    SendFlagMessage(1u, 1u);
    Asura_Entity_Server::OnEntityActivateMessage();
}

// match: 0x00E66F80
void Asura_ServerEntity_StreamingBackgroundSoundController::OnEntityDeactivateMessage()
{
    SendFlagMessage(1u, 0u);
    Asura_Entity_Server::OnEntityDeactivateMessage();
}

// match: 0x00E66FE0
void Asura_ServerEntity_StreamingBackgroundSoundController::SendFlagMessage(unsigned int uFlagsToSet, unsigned int uFlags)
{
    unsigned int uMsgSize = 12u;
    Asura_Message *pxMsg = Asura_Network::CreateMessage(192, uMsgSize, 0, NULL);
    Asura_Message_StreamingBackgroundSoundFlags *pxMessageData = static_cast<Asura_Message_StreamingBackgroundSoundFlags *>(pxMsg->GetData());
    pxMessageData->m_uFlagsToSet = uFlagsToSet;
    pxMessageData->m_uFlags = uFlags;
    pxMessageData->m_uSoundID = m_uSoundID;
    pxMsg->To = 8u;
    pxMsg->From = GetGuid();
    Asura_Network::Send(pxMsg, true, true);
}
