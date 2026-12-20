#include "Entity/Triggers/Asura_ClientEntity_Activatable.h"
#include "Entity/Triggers/Asura_ServerEntity_Activatable.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Network/Asura_Message.h"

static const int ASURA_SERVERENTITY_ACTIVATABLEWITHPOSITION_VERSION_NUMBER = 0;













// match: 0x00E6C720
Asura_ClientEntity_Activatable::Asura_ClientEntity_Activatable(unsigned short usClassification, unsigned int uGuid)
    : Asura_Entity(usClassification, uGuid), Asura_Entity_Client(usClassification, uGuid)
{
}

// match: 0x00E6C910
void Asura_ClientEntity_Activatable::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_Entity_Server::SkippedServerData *pxSkippedData)
{
    Asura_Entity::Status xStatus(false, false);
    Asura_ServerEntity_Activatable::ParseChunkStream(xStream, xStatus, NULL, pxSkippedData);
    SetStatusFromLoad(xStatus);
}

// match: 0x00E6C9F0
bool Asura_ClientEntity_Activatable::HandleMessage(const Asura_Message *pxMessage)
{
    if (IsDestroyed()) {
        return true;
    }
    if (pxMessage != NULL) {
        switch (pxMessage->GetMsgID()) {
        case 2:
            OnDestruction();
            SetEntityActive(false);
            return true;
        case 5:
            if (IsActive()) {
                OnTrigger();
            }
            return true;
        case 10:
            if (IsActive()) {
                OnUnTrigger();
            }
            return true;
        }
    }
    return Asura_Entity::HandleMessage(pxMessage);
}

// match: 0x00E6CBF0
void Asura_ClientEntity_Activatable::OnEntityActivateMessage()
{
    Asura_Entity::OnEntityActivateMessage();
    OnActivation();
}

// match: 0x00E6CC70
void Asura_ClientEntity_Activatable::OnEntityDeactivateMessage()
{
    Asura_Entity::OnEntityDeactivateMessage();
    OnDeactivation();
}

// match: 0x00E6CCF0
void Asura_ClientEntity_Activatable::OnDestruction()
{
    SetAsDestroyed();
}

































// match: 0x00E6CD70
Asura_ClientEntity_ActivatableWithPosition::Asura_ClientEntity_ActivatableWithPosition(unsigned short usClassification, unsigned int uGuid)
    : Asura_Entity(usClassification, uGuid), Asura_ClientEntity_Activatable(usClassification, uGuid), m_xPosition(Asura_Maths::ZeroVector3), m_xOrientation(Asura_Maths::IdentityMatrix3x3)
{
}

// match: 0x00E6CE90
void Asura_ClientEntity_ActivatableWithPosition::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_ClientEntity_Activatable::ReadFromChunkStream(xStream);
    int iVersion;
    xStream >> iVersion;


    ASURA_ASSERTF(iVersion <= ASURA_SERVERENTITY_ACTIVATABLEWITHPOSITION_VERSION_NUMBER, "Unknown chunk version %d for Asura_ClientEntity_ActivatableWithPosition", iVersion);
    xStream >> m_xPosition;
    xStream >> m_xOrientation;
}

// match: 0x00E6D040
void Asura_ClientEntity_ActivatableWithPosition::SetPositionAndOrientation(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation)
{
    m_xPosition = xPosition;
    m_xOrientation = xOrientation;
}
