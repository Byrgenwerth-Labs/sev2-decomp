#include "Entity/Objective/Asura_ClientEntity_ObjectiveMarker.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_HashedList.h"
#include "Core/Asura_Maths.h"
#include "Entity/Asura_PosAndOriInterpolator.h"
#include "Entity/PhysicalObject/Asura_ClientEntity_PhysicalObject.h"
#include "Entity/StaticMessages/Objective/Asura_Message_Objective_AttachMarkerToEntity.h"
#include "Network/Asura_Message.h"
#include "Volume/Asura_VolumeGroup.h"
#include "Entity/Objective/Asura_ServerEntity_Objective.h"
#include "Entity/Objective/Asura_ServerEntity_ObjectiveMarker.h"
#include "Entity/Container/Asura_ContainerState.h"
#include "Animation/Asura_Hierarchy.h"
#include "Core/MetaElements/Asura_MetaTag_Query.h"
#include "Collections/Asura_Collection_ArrayWrapper.h"
#include "Core/Asura_StaticBVH.h"













// data: 0x01BA2F40
Asura_Hashed_List<Asura_ClientEntity_ObjectiveMarker> Asura_ClientEntity_ObjectiveMarker::s_xList(4, false);

// data: 0x01BA2F30
void (__cdecl *Asura_ClientEntity_ObjectiveMarker::s_pfnPositionUpdateCallback)(Asura_ClientEntity_ObjectiveMarker &) = NULL;

// match: 0x00E05900
Asura_ClientEntity_ObjectiveMarker::Asura_ClientEntity_ObjectiveMarker(unsigned short usClassification)
    : Asura_Entity(usClassification, 999u), Asura_Entity_Renderable(usClassification), m_bInitialised(false), m_pxVolumeGroup(NULL)
{


    delete m_pxPosAndOriInterpolator;
    m_pxPosAndOriInterpolator = NULL;


    s_xList.AddToList(this, true);
}
// match: 0x00E05B10
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
Asura_ClientEntity_ObjectiveMarker::~Asura_ClientEntity_ObjectiveMarker() {
    s_xList.RemoveFromList(this);

    if (m_pxVolumeGroup != NULL) {

        delete m_pxVolumeGroup;
        m_pxVolumeGroup = NULL;
    }
}
// match: 0x00E05C40
Asura_Entity *Asura_ClientEntity_ObjectiveMarker::CreateFromCreateMessage(const Asura_Message *pxMessage)
{
    ASURA_ASSERT(pxMessage, "No message to create from!");
    if (pxMessage == NULL) {

        return NULL;
    }
    ASURA_ASSERT(pxMessage->GetMsgID() == ASURA_MSG_CLIENTCREATE, "can only create from create message");
    if (pxMessage->GetMsgID() != ASURA_MSG_CLIENTCREATE) {

        return NULL;
    }
    Asura_ClientEntity_ObjectiveMarker *pxObjectiveMarker = new Asura_ClientEntity_ObjectiveMarker(9);

    if (pxObjectiveMarker != NULL) {




        pxObjectiveMarker->SetInvisibleFlag(true);

        pxObjectiveMarker->HandleMessage(pxMessage);

        pxObjectiveMarker->OnCreate();
    }

    return pxObjectiveMarker;
}
// match: 0x00E05E90
bool Asura_ClientEntity_ObjectiveMarker::HandleMessage(const Asura_Message *pxMessage)
{
    if (pxMessage != NULL) {

        switch (pxMessage->GetMsgID()) {
        case ASURA_MSG_CLIENTCREATE:
            {

                Asura_Chunk_Memory_Stream xStream(pxMessage->GetDataSize(), pxMessage->GetData());
                ReadFromClientCreateStream(xStream, pxMessage->GetSentTime());


                const int iBytesRemaining = xStream.GetMemorySize() - xStream.GetPosition();


                ASURA_ASSERTF(!iBytesRemaining, "Failed to read all data in client creation chunk for entity %d, %d bytes unread, this is bad, call a coder", GetGuid(), iBytesRemaining);

                return true;
            }
        case ASURA_MSG_OBJECTIVE_ATTACH_MARKER_TO_ENTITY:
            {

                const Asura_Message_Objective_AttachMarkerToEntity *pxMessageData = static_cast<const Asura_Message_Objective_AttachMarkerToEntity *>(pxMessage->GetData());
                if (pxMessageData != NULL) {

                    const Asura_ClientEntity_PhysicalObject *pxEntity = Asura_ClientEntity_PhysicalObject::FindEntity(pxMessageData->GetEntityToAttachTo());
                    if (pxEntity != NULL) {

                        SetAttachToGuid(pxEntity->GetGuid());
                    }
                }

                return true;
            }
        default:
            break;
        }
    }



    return PARENT::HandleMessage(pxMessage);
}
// match: 0x00E06150
void Asura_ClientEntity_ObjectiveMarker::ReadFromClientCreateStream(Asura_Chunk_Memory_Stream &xStream, float fServerTime)
{
    xStream >> m_xCurrentPosition;

    unsigned int uAttachToGuid = 999u;
    xStream >> uAttachToGuid;
    SetAttachToGuid(uAttachToGuid);

    xStream >> m_fRange;

    bool bIsBreadcrumb = false;
    xStream >> bIsBreadcrumb;

    if (bIsBreadcrumb) {

        if (m_pxVolumeGroup != NULL) {

            delete m_pxVolumeGroup;
        }

        m_pxVolumeGroup = new Asura_VolumeGroup;

        m_pxVolumeGroup->ReadFromChunkStream(xStream);
    }
}

// match: 0x00E06360
void Asura_ClientEntity_ObjectiveMarker::Update()
{
    if (s_pfnPositionUpdateCallback != NULL) {

        s_pfnPositionUpdateCallback(*this);

    } else {

        Asura_ClientEntity_PhysicalObject *pxAttachedTo = Asura_ClientEntity_PhysicalObject::FindEntity(m_uAttachToGuid);
        if (pxAttachedTo != NULL) {

            Asura_Bounding_Box xAABB;
            pxAttachedTo->GetLineOfSightAABB(xAABB);

            SetPosition(xAABB.CalculateCentre());
        }
    }

    PARENT::Update();
}

// match: 0x00E06490
void Asura_ClientEntity_ObjectiveMarker::OnCreate()
{

    m_bInitialised = true;
}
// match: 0x00E064D0
void Asura_ClientEntity_ObjectiveMarker::SetPosition(const Asura_Vector_3 &xPosition)
{
    m_xCurrentPosition = xPosition;
}
// match: 0x00E06530
void Asura_ClientEntity_ObjectiveMarker::SetRange(float fRange)
{
    m_fRange = fRange;
}
// match: 0x00E06580
bool Asura_ClientEntity_ObjectiveMarker::IsBreadcrumb() const
{
    return m_pxVolumeGroup != NULL && m_pxVolumeGroup->GetNumberOfVolumes() > 0;
}
// match: 0x00E06650
bool Asura_ClientEntity_ObjectiveMarker::CanActivateFromVolume(const Asura_Vector_3 &xPosition)
{
    if (m_pxVolumeGroup != NULL) {

        ASURA_ASSERT(m_pxVolumeGroup->GetNumberOfVolumes() > 0, "Checking activation by volumes on an objective marker that doesn't contain volumes");

        if (m_pxVolumeGroup != NULL) {

            return m_pxVolumeGroup->Contains(xPosition);
        }
    }

    return false;
}
// match: 0x00E06730
void Asura_ClientEntity_ObjectiveMarker::SetAttachToGuid(unsigned int uAttachToGuid)
{
    m_uAttachToGuid = uAttachToGuid;
    if (m_uAttachToGuid == 999u) {

        if (IsUpdateable()) {

            Asura_Entity_Client::RemoveFromUpdateableClientList(this);
        }

    } else {

        if (!IsUpdateable()) {

            Asura_Entity_Client::AddToUpdateableClientList(this);
        }
    }

}
