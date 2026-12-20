#include "Entity/Triggers/Asura_ServerEntity_CameraVolume.h"
#include "Entity/Triggers/Asura_ClientEntity_CameraVolume.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Network/Asura_Message.h"
#include "Network/Asura_Network.h"

// data: 0x01A2DCA0
int Asura_ServerEntity_CameraVolume::s_iCurrentChunkVersion = 1;
















// match: 0x00E796C0
Asura_ServerEntity_CameraVolume::Asura_ServerEntity_CameraVolume(unsigned short usClassification, bool bActive)
    : Asura_ServerEntity_Activatable(usClassification, bActive)
{
    SetNeverUpdates(true);
}

// match: 0x00E79870
Asura_ServerEntity_CameraVolume::Asura_ServerEntity_CameraVolume(unsigned short usClassification, unsigned int uGuid)
    : Asura_ServerEntity_Activatable(usClassification, uGuid)
{
    SetNeverUpdates(true);
}

// match: 0x00E798F0
Asura_ServerEntity_CameraVolume::~Asura_ServerEntity_CameraVolume()
{ }

// match: 0x00E79950
void Asura_ServerEntity_CameraVolume::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    int iChunkVersion = 0;
    xStream >> iChunkVersion;


    ASURA_ASSERTF(iChunkVersion <= s_iCurrentChunkVersion, "Chunk version '%i' not yet supported", iChunkVersion);
    Asura_ServerEntity_Activatable::ReadFromChunkStream(xStream);
    SetNeverUpdates(true);
    if (iChunkVersion > 0) {
        Asura_VolumeGroup xTemp;
        xTemp.ReadFromChunkStream(xStream);
        int iDummyInt;
        xStream >> iDummyInt;
    } else {
        Asura_CameraMultiVolume::SkipChunkStream(xStream);
    }
}








// match: 0x00E79B10
void Asura_ServerEntity_CameraVolume::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << s_iCurrentChunkVersion;
    Asura_ServerEntity_Activatable::WriteToChunkStream(xStream);
    Asura_ClientEntity_CameraVolume *pxClient = Asura_ClientEntity_CameraVolume::FindEntity(GetGuid());
    if (pxClient != NULL) {
        pxClient->m_xVolume.WriteToChunkStream(xStream, false, NULL);
        xStream << pxClient->GetPriority();
    } else {








        ASURA_ASSERT(false, "Error: Asura_ServerEntity_CameraVolume couldn't find client");
        xStream << 0;
    }
}





// match: 0x00E79C40
void Asura_ServerEntity_CameraVolume::Update()
{


    ASURA_ASSERT(0, "CameraVolume shouldn't be in update list");
}



// match: 0x00E79CF0
bool Asura_ServerEntity_CameraVolume::HandleMessage(const Asura_Message *pxMessage)
{
    if (pxMessage == NULL)
        return false;
    if (IsDestroyed()) {
        return true;
    }
    switch (pxMessage->GetMsgID()) {
    default:






        ASURA_ASSERT(0, "Unhandled message for server CameraVolume!");
        break;
    case 3:
        if (!IsActive()) {
            OnActivation();
        }
        return true;
    case 4:
        if (IsActive()) {
            OnDeactivation();
        }
        return true;
    }
    return false;
}

// match: 0x00E79E60
void Asura_ServerEntity_CameraVolume::SetActiveFlagAndUpdateClient(bool bActive)
{
    SetEntityActive(bActive);
    const unsigned short uMsgID = bActive ? 3 : 4;
    Asura_Message *pxMessage = Asura_Network::CreateMessage(uMsgID, 0u, 0, NULL);
    if (pxMessage != NULL) {
        pxMessage->To = 2u;
        pxMessage->From = GetGuid();
        pxMessage->UseGuaranteedDelivery();
        Asura_Network::Send(pxMessage, true, true);
    }
}
