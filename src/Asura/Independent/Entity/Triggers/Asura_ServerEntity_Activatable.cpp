#include "Entity/Triggers/Asura_ServerEntity_Activatable.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Network/Asura_Message.h"
#include "Core/Asura_Any_Type.h"
#include "Entity/Asura_Entity_Property.h"

static const int iASURA_SERVERENTITY_ACTIVATABLE_VERSION_NUMBER = 4;
static const int iASURA_SERVERENTITY_ACTIVATABLEWITHPOSITION_VERSION_NUMBER = 0;





























// match: 0x00E779E0
Asura_ServerEntity_Activatable::Asura_ServerEntity_Activatable(unsigned short usClassification, bool bActive)
    : Asura_Entity_Server(usClassification, 999)
{
    SetStatusFromLoad(Asura_Entity::Status(bActive, false));
    SetNeverUpdateClient();
}

// match: 0x00E77A80
Asura_ServerEntity_Activatable::Asura_ServerEntity_Activatable(unsigned short usClassification, unsigned int uGuid)
    : Asura_Entity_Server(usClassification, uGuid)
{
    SetNeverUpdateClient();
}

// match: 0x00E77B00
void Asura_ServerEntity_Activatable::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << iASURA_SERVERENTITY_ACTIVATABLE_VERSION_NUMBER;
    Asura_Entity_Server::WriteToChunkStream(xStream);
}


// match: 0x00E77B70
void Asura_ServerEntity_Activatable::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    int iVersion;
    xStream >> iVersion;

    ASURA_ASSERTF(iVersion <= iASURA_SERVERENTITY_ACTIVATABLE_VERSION_NUMBER, "Unknown chunk version %d for Asura_ServerEntity_Activatable", iVersion);
    if (iVersion >= 3) {
        Asura_Entity_Server::ReadFromChunkStream(xStream);
    }
    if (iVersion < 4) {
        unsigned int uActive;
        xStream >> uActive;
        SetStatusFromLoad(Asura_Entity::Status(uActive != 0, false));
    }
}







// match: 0x00E77CF0
void Asura_ServerEntity_Activatable::ParseChunkStream(Asura_Chunk_Stream &xStream, Asura_Entity::Status &xStatus, Asura_ServerEntity_Activatable *pxServerEntity, Asura_Entity_Server::SkippedServerData *pxSkippedData)
{
    int iVersion;
    xStream >> iVersion;
    if (iVersion == 1) {








        ASURA_ASSERT(0, "Ancient activatable entity.... loading will be screwed up.");
        return;
    }
    ASURA_ASSERT(iVersion >= 2 && iVersion <= iASURA_SERVERENTITY_ACTIVATABLE_VERSION_NUMBER, "");
    if (iVersion >= 3) {
        if (pxServerEntity != NULL) {
            pxServerEntity->Asura_Entity_Server::ReadFromChunkStream(xStream);
            xStatus = pxServerEntity->GetStatus();
        } else {
            Asura_Entity_Server::SkippedServerData xSkippedData;
            if (pxSkippedData == NULL) {
                pxSkippedData = &xSkippedData;
            }
            Asura_Entity_Server::SkipDataInChunkStream(xStream, pxSkippedData);
            xStatus.Merge(pxSkippedData->m_xStatus, pxSkippedData->m_xTemplateStatus);
        }
    }
    if (iVersion < 4) {
        unsigned int uActive;
        xStream >> uActive;
        xStatus.SetActive(uActive != 0);
        if (pxServerEntity != NULL) {
            pxServerEntity->SetStatusFromLoad(xStatus);
        }
    }
}










// match: 0x00E78050
bool Asura_ServerEntity_Activatable::HandleMessage(const Asura_Message *pxMessage)
{
    if (IsDestroyed()) {
        return true;
    }
    if (pxMessage != NULL) {
        switch (pxMessage->GetMsgID()) {
        default:
            {
                break;
            }
        case ASURA_MSG_DESTRUCT:
            {
                OnDestruction();
                SetEntityActive(false);



                ASURA_ASSERT(IsDestroyed(), "Destroy message hasn't destroyed this activatable object. Check the OnDestruction function calls the parent or consider changing the message handling to always set as destroyed.");
                return true;
            }
        case ASURA_MSG_TRIGGER:
            if (IsActive()) {
                OnTrigger();
            }
            return true;
        case ASURA_MSG_UNTRIGGER:
            if (IsActive()) {
                OnUnTrigger();
            }
            return true;
        }
    }
    return Asura_Entity_Server::HandleMessage(pxMessage);
}

// match: 0x00E78220
void Asura_ServerEntity_Activatable::OnEntityActivateMessage()
{
    Asura_Entity_Server::OnEntityActivateMessage();
    OnActivation();
}

// match: 0x00E78290
void Asura_ServerEntity_Activatable::OnEntityDeactivateMessage()
{
    Asura_Entity_Server::OnEntityDeactivateMessage();
    OnDeactivation();
}

// match: 0x00E78300
void Asura_ServerEntity_Activatable::OnDestruction()
{
    SetAsDestroyed();
    SetEntityActive(false);
}

// data: 0x01BA35E0
Asura_Hashed_List<Asura_ServerEntity_ActivatableWithPosition> Asura_ServerEntity_ActivatableWithPosition::s_xList(4);

// match: 0x00E78370
Asura_ServerEntity_ActivatableWithPosition::Asura_ServerEntity_ActivatableWithPosition(unsigned short usClassification, unsigned int uGuid)
    : Asura_ServerEntity_Activatable(usClassification, uGuid)
{
    m_xPosition.Zero();
    m_xOrientation.Identity();
    s_xList.AddToList(this, true);
}

// match: 0x00E784A0
Asura_ServerEntity_ActivatableWithPosition::~Asura_ServerEntity_ActivatableWithPosition()
{
    s_xList.RemoveFromList(this);
}

// match: 0x00E78510
void Asura_ServerEntity_ActivatableWithPosition::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    Asura_ServerEntity_Activatable::WriteToChunkStream(xStream);
    xStream << iASURA_SERVERENTITY_ACTIVATABLEWITHPOSITION_VERSION_NUMBER;
    xStream << m_xPosition;
    xStream << m_xOrientation;
}




















// match: 0x00E785A0
void Asura_ServerEntity_ActivatableWithPosition::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_ServerEntity_Activatable::ReadFromChunkStream(xStream);
    int iVersion;
    xStream >> iVersion;


    ASURA_ASSERTF(iVersion <= iASURA_SERVERENTITY_ACTIVATABLEWITHPOSITION_VERSION_NUMBER, "Unknown chunk version %d for Asura_ServerEntity_Activatable", iVersion);
    xStream >> m_xPosition;
    xStream >> m_xOrientation;
}

// match: 0x00E786F0
bool Asura_ServerEntity_ActivatableWithPosition::GetProperty(const unsigned int uProperty, Asura_Any_Type &xValue, const Asura_Any_Type &xAdditionalData) const
{
    switch (uProperty) {
    case 0x2A6AF24:
        xValue = GetPosition();
        return true;
    case 0x359CD9F5:
    {
        Asura_Quat xOrientQ(GetOrientation());
        xValue = xOrientQ;
        return true;
    }
    case 0xEDF9833F:
        xValue = GetOrientation().GetColumn2();
        return true;
    case 0x288598AB:
        xValue = -GetOrientation().GetColumn1();
        return true;
    case 0x8EECF456:
        xValue = GetOrientation().GetColumn0();
        return true;
    default:
        return Asura_Entity::GetProperty(uProperty, xValue, xAdditionalData);
    }
}
// match: 0x00E789D0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Asura_ServerEntity_ActivatableWithPosition::EnumerateProperties(Asura_Ent_Prop_Enumerator &xEnumerator) const
{
    Asura_Entity::EnumerateProperties(xEnumerator);
    xEnumerator.Enumerate(0x2A6AF24, GetPosition(), 3, 1, "Position", "The position of this object.");
    Asura_Quat xOrientQ(GetOrientation());
    xEnumerator.Enumerate(0x359CD9F5, xOrientQ, 3, 1, "Orientation", "The orientation of this object.");
    xEnumerator.Enumerate(0xEDF9833F, GetOrientation().GetColumn2(), 3, 1, "Forward Vector", "The forward vector of this object.");
    xEnumerator.Enumerate(0x288598AB, GetOrientation().GetColumn1(), 3, 1, "Up Vector", "The up vector of this object.");
    xEnumerator.Enumerate(0x8EECF456, GetOrientation().GetColumn0(), 3, 1, "Right Vector", "The right vector of this object.");
}
