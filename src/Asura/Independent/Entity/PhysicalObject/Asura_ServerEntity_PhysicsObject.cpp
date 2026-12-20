#include "Entity/PhysicalObject/Asura_ServerEntity_PhysicsObject.h"
#include "Animation/Asura_PlatformHierarchy.h"
#include "Core/Asura_HashedList.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Network/Asura_Guid.h"
#include "Network/Asura_Message.h"
#include "Network/Asura_Network.h"
static const unsigned int uPHYSICS_OBJECT_CHUNK_VERSION = 5;

// data: 0x01BA3228
Asura_Hashed_List<Asura_ServerEntity_PhysicsObject> Asura_ServerEntity_PhysicsObject::s_xList(8, false);























// match: 0x00E3F090
Asura_ServerEntity_PhysicsObject::Asura_ServerEntity_PhysicsObject(unsigned short usClassification, bool bAllocateDynamicsBlock)
    : Asura_Entity_Server(usClassification, ASURA_GUID_UNREGISTERED)
    , Asura_ServerEntity_PhysicalObject(usClassification, ASURA_GUID_UNREGISTERED)
{
    s_xList.AddToList(this, true);
    m_bClientUpdated = false;
    m_uPhysicalObjectFlags |= 0x21;
    m_pxDynamicObject = NULL;
}





// match: 0x00E3F220
Asura_ServerEntity_PhysicsObject::~Asura_ServerEntity_PhysicsObject()
{
    s_xList.RemoveFromList(this);
}

// match: 0x00E3F300
void Asura_ServerEntity_PhysicsObject::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    unsigned int uPhysicsObjectType;
    if (m_pxDynamicObject != NULL) {
        uPhysicsObjectType = m_pxDynamicObject->GetType();
    } else {
        uPhysicsObjectType = IsStatic() ? ASURA_PHYSICS_OBJECT_STATIC : ASURA_PHYSICS_OBJECT_DYNAMIC;
    }

    const int iCollisionProxy = GetCollisionProxy();
    const float fGravityScale = GetGravityScale();
    const float fElasticity = GetElasticity();
    const float fFriction = GetFriction();
    const float fDrag = GetDrag();
    const float fInvMass = GetInvMass(false);
    const float fAngularDrag = GetAngularDrag();

    xStream << uPHYSICS_OBJECT_CHUNK_VERSION;
    xStream << uPhysicsObjectType;
    xStream << iCollisionProxy;
    xStream << fGravityScale;
    xStream << fElasticity;
    xStream << fFriction;
    xStream << fDrag;
    xStream << fInvMass;
    xStream << fAngularDrag;
}





// match: 0x00E3F8D0
void Asura_ServerEntity_PhysicsObject::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;
    ASURA_ASSERT(uVersion <= uPHYSICS_OBJECT_CHUNK_VERSION, "Unsupported chunk version");

    const bool bUpdateWaypointBlocking = (uVersion == 0);
    if (uVersion > 1) {
        ASURA_PHYSICS_OBJECT_TYPE ePhysicsObjectType;
        if (uVersion > 4) {
            unsigned int uPhysicsObjectType;
            xStream >> uPhysicsObjectType;
            ePhysicsObjectType = static_cast<ASURA_PHYSICS_OBJECT_TYPE>(uPhysicsObjectType);
        } else {
            unsigned int uIsStatic;
            xStream >> uIsStatic;
            ePhysicsObjectType = (uIsStatic != 0) ? ASURA_PHYSICS_OBJECT_STATIC : ASURA_PHYSICS_OBJECT_DYNAMIC;
        }
        SetupPhysicsObject(ePhysicsObjectType, bUpdateWaypointBlocking);

        if (uVersion > 2) {
            int iCollisionProxy;
            xStream >> iCollisionProxy;
            SetCollisionProxy(static_cast<Asura_Physics_Object::COLLISION_PROXY>(iCollisionProxy));

            float fGravityScale;
            float fElasticity;
            float fFriction;
            float fDrag;
            float fInvMass;
            xStream >> fGravityScale;
            xStream >> fElasticity;
            xStream >> fFriction;
            xStream >> fDrag;
            xStream >> fInvMass;





            ASURA_ASSERTF((fInvMass > 0.0f) || (ePhysicsObjectType == ASURA_PHYSICS_OBJECT_STATIC) || (ePhysicsObjectType == ASURA_PHYSICS_OBJECT_EXTERNALCONTROL), "Entity %d has infinite mass. This should no longer be necessary for any type of physics object. Fixing up the value to 1, but this may need changing in tools.", GetGuid());

            if (fInvMass <= 0.0f) {
                fInvMass = 1.0f;
            }

            SetGravityScale(fGravityScale);
            SetElasticity(fElasticity);
            SetFriction(fFriction);
            SetDrag(fDrag);
            SetInvMass(fInvMass);

            if (uVersion > 3) {
                float fAngularDrag;
                xStream >> fAngularDrag;
                SetAngularDrag(fAngularDrag);
            }
        }
    } else {
        SetupPhysicsObject(ASURA_PHYSICS_OBJECT_STATIC, bUpdateWaypointBlocking);
    }
}

// match: 0x00E40060
void Asura_ServerEntity_PhysicsObject::MakeClientUpdateMessage()
{
    if (IsStatic()) {
        bool bSendUpdate = (GetHealth() == 0.0f) || Asura_Network::IsExternalNetworkActive() || !m_bClientUpdated;
        if (!bSendUpdate) {
            return;
        }
    }

    Asura_Message *pxMsg = Asura_Network::CreateMessage(ASURA_MSG_CLIENTUPDATE, sizeof(Asura_MsgData_PhysicsObject_ClientUpdate), GetClassification(), NULL);
    if (!pxMsg) {
        return;
    }

    m_bClientUpdated = true;
    Asura_MsgData_PhysicsObject_ClientUpdate *pxMsgData = static_cast<Asura_MsgData_PhysicsObject_ClientUpdate *>(pxMsg->GetData());
    pxMsgData->FillPhysics(this);
    Send(pxMsg, 2);
}












// match: 0x00E40320
void Asura_ServerEntity_PhysicsObject::SetupPhysicsObject(ASURA_PHYSICS_OBJECT_TYPE ePhysicsObjectType, bool bUpdateWaypointBlocking)
{
    bool bChanging;
    if (m_pxDynamicObject != NULL) {
        bChanging = (ePhysicsObjectType != m_pxDynamicObject->GetType());
    } else {
        bChanging = true;
    }
    const bool bIsStatic = (ePhysicsObjectType == ASURA_PHYSICS_OBJECT_STATIC);

    if (bChanging) {
        if (m_pxDynamicObject != NULL) {
            m_pxDynamicObject->ChangeType(ePhysicsObjectType);
        } else {
            m_pxDynamicObject = Asura_Physics_Object::Create(ePhysicsObjectType);
        }

        m_pxDynamicObject->SetAssociatedEntityGuid(GetGuid());

        if (bIsStatic) {
            m_uPhysicalObjectFlags |= 2;
            m_bClientUpdated = false;
            SetBlockNavDataGenerationFlag(true);
        } else {
            m_uPhysicalObjectFlags &= ~2;
            SetBlockNavDataGenerationFlag(false);
        }
    }

    if (bUpdateWaypointBlocking) {
        SetBlockWaypointLinksFlag(bIsStatic);
    }
}
