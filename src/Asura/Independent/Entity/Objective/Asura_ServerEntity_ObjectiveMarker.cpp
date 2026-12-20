#include "Entity/Objective/Asura_ServerEntity_ObjectiveMarker.h"
#include "Entity/PhysicalObject/Asura_ServerEntity_PhysicalObject.h"
#include "Entity/StaticMessages/Objective/Asura_Message_Objective_AttachMarkerToEntity.h"
#include "Volume/Asura_VolumeGroup.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Network/Asura_Message.h"
#include "Network/Asura_Network.h"
#include "Animation/Asura_Hierarchy.h"























// data: 0x01BA2F98
Asura_Hashed_List<Asura_ServerEntity_ObjectiveMarker> Asura_ServerEntity_ObjectiveMarker::s_xList(2, false);

// match: 0x00E0A710
Asura_ServerEntity_ObjectiveMarker::Asura_ServerEntity_ObjectiveMarker(unsigned short usClassification, unsigned int uGuid)
    : Asura_Entity_Server(usClassification, uGuid)
    , m_xPosition(Asura_Maths::ZeroVector3)
    , m_uAttachToGuid(999u)
    , m_fRange(0.0f)
    , m_pxVolumeGroup(NULL)
    , m_bIsBreadcrumb(false)
{
    m_pxVolumeGroup = new Asura_VolumeGroup;
    SetNeverUpdates(true);
    SetNeverUpdateClient();
    s_xList.AddToList(this, true);
}



// match: 0x00E0A950
Asura_ServerEntity_ObjectiveMarker::~Asura_ServerEntity_ObjectiveMarker()
{
    if (m_pxVolumeGroup != NULL) {
        delete m_pxVolumeGroup;
        m_pxVolumeGroup = NULL;
    }
    s_xList.RemoveFromList(this);
}

// match: 0x00E0AA40
Asura_Entity *Asura_ServerEntity_ObjectiveMarker::Create(unsigned int uGuid)
{
    return new Asura_ServerEntity_ObjectiveMarker(9, uGuid);
}
// match: 0x00E0AAF0
void Asura_ServerEntity_ObjectiveMarker::Create(unsigned int uGuid, Asura_Chunk_Stream &xStream)
{
    Asura_ServerEntity_ObjectiveMarker *pxObjectiveMarker = new Asura_ServerEntity_ObjectiveMarker(9, uGuid);
    if (pxObjectiveMarker != NULL) {
        pxObjectiveMarker->ReadFromChunkStream(xStream);
    }
}

// match: 0x00E0ABC0
void Asura_ServerEntity_ObjectiveMarker::MakeCreateMessage(unsigned int uRequestingClient, bool bSendGuaranteed)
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









// match: 0x00E0ACE0
// stop: unsigned > 0 emits xor/cmp/sbb/neg instead of target's test eax, eax / seta cl (4-byte codegen diff)
void Asura_ServerEntity_ObjectiveMarker::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_Chunk_Stream_ReadHelper<uMIN_SUPPORTED_CHUNK_VERSION> xHelper(xStream);
    if (!xHelper.ReadAndCheckVersion(uCURRENT_CHUNK_VERSION)) {
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    xHelper.Read(0u, m_xPosition);
    xHelper.Read(0u, m_uAttachToGuid);
    xHelper.Read(0u, m_fRange);
    xHelper.Read(2u, m_bIsBreadcrumb);

    if (xHelper.GetVersion() > 0) {
        m_pxVolumeGroup->ReadFromChunkStream(xStream);
        if (xHelper.GetVersion() < 2u) {
            m_bIsBreadcrumb = (m_pxVolumeGroup->GetNumberOfVolumes() > 0u);
        }
    }
}






// match: 0x00E0AE40
void Asura_ServerEntity_ObjectiveMarker::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    PARENT::WriteToChunkStream(xStream);
    xStream << m_xPosition;
    xStream << m_uAttachToGuid;
    xStream << m_fRange;
    xStream << m_bIsBreadcrumb;
    m_pxVolumeGroup->WriteToChunkStream(xStream, false, NULL);
}



// match: 0x00E0AF10
void Asura_ServerEntity_ObjectiveMarker::WriteToClientCreateStream(Asura_Chunk_Memory_Stream &xStream) const
{
    xStream << m_xPosition;
    xStream << m_uAttachToGuid;
    xStream << m_fRange;
    xStream << m_bIsBreadcrumb;
    if (m_bIsBreadcrumb) {
        m_pxVolumeGroup->WriteToChunkStream(xStream, false, NULL);
    }
}



// match: 0x00E0AFD0
bool Asura_ServerEntity_ObjectiveMarker::HandleMessage(const Asura_Message *pxMessage)
{
    if (pxMessage != NULL) {
        switch (pxMessage->GetMsgID()) {
        case 149: {
            const Asura_Message_Objective_AttachMarkerToEntity *pxMessageData = static_cast<const Asura_Message_Objective_AttachMarkerToEntity *>(pxMessage->GetData());
            if (pxMessageData != NULL) {
                const Asura_ServerEntity_PhysicalObject *pxEntity = Asura_ServerEntity_PhysicalObject::FindEntity(pxMessageData->GetEntityToAttachTo());
                if (pxEntity != NULL) {
                    m_uAttachToGuid = pxEntity->GetGuid();
                }
                Asura_Network::Forward(pxMessage, 2u, GetGuid(), false, true);
            }
            return true;
        }
        }
    }

    return PARENT::HandleMessage(pxMessage);
}
