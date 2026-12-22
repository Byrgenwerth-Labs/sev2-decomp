#include "Entity/PhysicalObject/PhysicsObject/Sniper2_ClientEntity_PhysicsObject.h"
#include "Animation/Asura_Animation_System.h"
#include "Animation/Asura_Hierarchy.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_HashedList.h"
#include "Core/Sniper2_Settings.h"
#include "Entity/Asura_Entity_Classification.h"
#include "Entity/Asura_PosAndOriInterpolator.h"
#include "Entity/PhysicalObject/PhysicsObject/Sniper2_PhysicsObject_Messages.h"
#include "Network/Asura_Message.h"
#include "Network/Asura_Network.h"
#include "Physics/Asura_Physics_Object.h"
#include "Knowledge/Sniper2_Knowledge.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ClientEntity_Actor.h"
#include "Blueprint/Sniper2_Blueprint_HashIDs.h"
#include "Core/Sniper2_TacticalNavigation.h"



















// data: 0x01E64598
Asura_Hashed_List<Sniper2_ClientEntity_PhysicsObject> Sniper2_ClientEntity_PhysicsObject::s_xList(5, false);

// match: 0x01592E10
// Sniper2_ClientEntity_PhysicsObject::Sniper2_ClientEntity_PhysicsObject
Sniper2_ClientEntity_PhysicsObject::Sniper2_ClientEntity_PhysicsObject(unsigned short usClassification)
    : Asura_Entity(usClassification, ASURA_GUID_UNREGISTERED)
    , Asura_ClientEntity_PhysicalObject(usClassification)
    , Asura_ClientEntity_PhysicsObject(usClassification)
    , Sniper2_ClientEntity_PhysicalObject(usClassification)
    , m_bIgnoreForMoves(false)
    , m_bIgnoreForCover(false)
    , m_bIgnoreForProne(true)
{
    s_xList.AddToList(this, true);
}
// match: 0x01592FE0
// Sniper2_ClientEntity_PhysicsObject::~Sniper2_ClientEntity_PhysicsObject
Sniper2_ClientEntity_PhysicsObject::~Sniper2_ClientEntity_PhysicsObject()
{
    Asura_Physics_Object::Destroy(m_pxDynamicObject);
    m_pxDynamicObject = NULL;
    s_xList.RemoveFromList(this);
}

// match: 0x01593100
// Sniper2_ClientEntity_PhysicsObject::PostCreateInitialise
void Sniper2_ClientEntity_PhysicsObject::PostCreateInitialise()
{
    if (m_pxDynamicObject != NULL && m_pxDynamicObject->GetType() == ASURA_PHYSICS_OBJECT_STATIC) {
        delete m_pxPosAndOriInterpolator;
        m_pxPosAndOriInterpolator = NULL;
    }

    Sniper2_ClientEntity_PhysicalObject::PostCreateInitialise();
}




// match: 0x015931F0
// Sniper2_ClientEntity_PhysicsObject::SetupDynamicObject
void Sniper2_ClientEntity_PhysicsObject::SetupDynamicObject(unsigned int uPhysicalObjectFlags)
{
    if (Sniper2_Settings::IsSinglePlayer() || Asura_Network::IsServer()) {
        return;
    }

    ASURA_PHYSICS_OBJECT_TYPE eReqdType = (uPhysicalObjectFlags & 2) ? ASURA_PHYSICS_OBJECT_STATIC : ASURA_PHYSICS_OBJECT_EXTERNALCONTROL;
    bool bHasMovementSystem = GetMovementSystem() != NULL;
    if (eReqdType == ASURA_PHYSICS_OBJECT_EXTERNALCONTROL && !bHasMovementSystem) {
        return;
    }

    if (m_pxDynamicObject != NULL) {












        ASURA_ASSERT(m_pxDynamicObject->GetType() == eReqdType, "");
        return;
    }

    if ((uPhysicalObjectFlags & 0x14) != 0) {
        return;
    }

    const Asura_Vector_3 &xPosition = GetCurrentPosition();
    const Asura_Matrix_3x3 &xOrientation = GetCurrentOrientation();

    m_pxDynamicObject = Asura_Physics_Object::Create(eReqdType);
    if (m_pxDynamicObject == NULL) {
        return;
    }

    TeleportTo(xPosition, xOrientation);
    m_pxDynamicObject->SetAssociatedEntityGuid(GetGuid());

    const unsigned int uSkinHash = GetSkinInstance().GetSkinHashID();
    const Asura_Collision_Object *pxCollObj = NULL;
    if (uSkinHash != 0) {
        Asura_Hierarchy_Skin *pxSkin = Asura_Animation_System::GetSkinByHash(uSkinHash);
        if (pxSkin != NULL) {
            pxCollObj = pxSkin->GetCollisionObject();
        }
    }



















    ASURA_ASSERT(pxCollObj, "No collision objects available?");
    if (pxCollObj != NULL) {
        m_pxDynamicObject->SetCollisionObject(pxCollObj);
    }
}
// match: 0x01593530
// Sniper2_ClientEntity_PhysicsObject::Create
Asura_Entity *Sniper2_ClientEntity_PhysicsObject::Create(const Asura_Message *pxMsg)
{
    ASURA_ASSERT(pxMsg->GetMsgID() == ASURA_MSG_CLIENTCREATE, "");
    ASURA_ASSERT(pxMsg->GetEntityClassification() == AsuraEntityClass_PhysicsObject, "");

    Sniper2_ClientEntity_PhysicsObject *pxPhysicsObj = new Sniper2_ClientEntity_PhysicsObject(AsuraEntityClass_PhysicsObject);
    pxPhysicsObj->HandleMessage(pxMsg);
    pxPhysicsObj->InitialiseInstancePositionAndOrientation();
    return pxPhysicsObj;
}

// match: 0x01593740
// Sniper2_ClientEntity_PhysicsObject::HandleMessage
bool Sniper2_ClientEntity_PhysicsObject::HandleMessage(const Asura_Message *pxMsg)
{
    switch (pxMsg->GetMsgID()) {
    case 152: {
        const Sniper2_Message_PhysicsObject_ClientUpdate *pxData = static_cast<const Sniper2_Message_PhysicsObject_ClientUpdate *>(pxMsg->GetData());
        ProcessClientUpdate(pxData, pxMsg->GetSentTime(), true);
        return true;
    }
    case 153: {
        Sniper2_ClientEntity_PhysicalObject::HandleMessage(pxMsg);
        return true;
    }
    default:
        break;
    }

    return Asura_ClientEntity_PhysicsObject::HandleMessage(pxMsg) || Sniper2_ClientEntity_PhysicalObject::HandleMessage(pxMsg);
}






// match: 0x01593880
// Sniper2_ClientEntity_PhysicsObject::ReadFromClientCreateStream
void Sniper2_ClientEntity_PhysicsObject::ReadFromClientCreateStream(Asura_Chunk_Memory_Stream &xStream, float fServerTime)
{
    Sniper2_ClientEntity_PhysicalObject::ReadFromClientCreateStream(xStream, fServerTime);

    unsigned char ucCollisionProxy;
    xStream >> ucCollisionProxy;
    if (m_pxDynamicObject != NULL) {
        m_pxDynamicObject->SetCollisionProxy(static_cast<Asura_Physics_Object::COLLISION_PROXY>(ucCollisionProxy));
    }

    xStream >> m_bIgnoreForMoves;
    xStream >> m_bIgnoreForCover;
    xStream >> m_bIgnoreForProne;
}

// match: 0x01593990
// Sniper2_ClientEntity_PhysicsObject::MakeDead
void Sniper2_ClientEntity_PhysicsObject::MakeDead()
{
    Asura_ClientEntity_PhysicalObject::MakeDead();
    SetAsDestroyed();
}

// match: 0x01593A40
// Sniper2_ClientEntity_PhysicsObject::ProcessClientUpdate
void Sniper2_ClientEntity_PhysicsObject::ProcessClientUpdate(const Sniper2_Message_PhysicsObject_ClientUpdate *pxData, float fServerTime, bool bProcessPosAndOri)
{
    Sniper2_ClientEntity_PhysicalObject::ProcessClientUpdate(pxData, fServerTime, bProcessPosAndOri);

    if (m_pxDynamicObject != NULL && m_pxDynamicObject->GetType() == ASURA_PHYSICS_OBJECT_EXTERNALCONTROL) {
        m_pxDynamicObject->SetPosition(GetCurrentPosition());
        m_pxDynamicObject->SetOrientation(GetCurrentOrientation(), false);
    }

    SetIgnoredForMoves(pxData->IsIgnoredForMoves());
    SetIgnoredForCover(pxData->IsIgnoredForCover());
    SetIgnoredForProne(pxData->IsIgnoredForProne());
}
