#include "Entity/HUDMarkers/Sniper2_ServerEntity_Coop_AmmoMarker.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_HashedList.h"
#include "Network/Asura_Message.h"
#include "Network/Asura_Network.h"

















// data: 0x01E6622C
Asura_Hashed_List<Sniper2_ServerEntity_AmmoMarker> Sniper2_ServerEntity_AmmoMarker::s_xList(4);

// match: 0x0164C1E0
Sniper2_ServerEntity_AmmoMarker::Sniper2_ServerEntity_AmmoMarker(const unsigned int uGuid)
    : Asura_Entity_Server(32799, uGuid), m_xPosition(0.0f, 0.0f, 0.0f)
{
    SetNeverUpdates(true);
    SetNeverUpdateClient();

    s_xList.AddToList(this, true);
}

// match: 0x0164C390
Sniper2_ServerEntity_AmmoMarker::~Sniper2_ServerEntity_AmmoMarker()
{
    s_xList.RemoveFromList(this);
}

// match: 0x0164C400
void Sniper2_ServerEntity_AmmoMarker::MakeCreateMessage(unsigned int uRequestingClient, bool bSendGuaranteed)
{
    Asura_Chunk_Memory_Stream &xStream = Asura_Entity_Server::AcquireCreateStream();
    WriteToClientCreateStream(xStream);
    unsigned int uSize = xStream.GetPosition();
    Asura_Message *pxMessage = Asura_Network::CreateMessage(153, uSize, GetClassification(), xStream.GetStartAddress());
    if (pxMessage != NULL) {
        pxMessage->SetToGuid(2u);
        pxMessage->SetFromGuid(GetGuid());
        if (bSendGuaranteed) {
            pxMessage->UseGuaranteedDelivery();
        }
        Asura_Network::SendToSpecificMachine(pxMessage, uRequestingClient, true);
    }
}

// match: 0x0164C520
void Sniper2_ServerEntity_AmmoMarker::WriteToClientCreateStream(Asura_Chunk_Memory_Stream &xStream) const
{
    xStream << m_xPosition;
}

// match: 0x0164C580
void Sniper2_ServerEntity_AmmoMarker::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << 0u;
    Asura_Entity_Server::WriteToChunkStream(xStream);
    xStream << m_xPosition;
}

// match: 0x0164C600
void Sniper2_ServerEntity_AmmoMarker::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_Chunk_Stream_ReadHelper<0> xHelper(xStream);
    if (!xHelper.ReadAndCheckVersion(0u, 0xFFFFFFFFu)) {
        return;
    }
    Asura_Entity_Server::ReadFromChunkStream(xStream);
    xHelper.Read<Asura_Vector_3>(0u, m_xPosition);
}
