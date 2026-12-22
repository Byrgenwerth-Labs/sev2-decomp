#include "Entity/PhysicalObject/Asura_ServerEntity_PickupObject.h"
#include "Entity/PhysicalObject/Asura_ServerEntity_PhysicalObject.h"
#include "Entity/Container/Asura_ContainerState.h"
#include "Entity/Container/Asura_ContainerWrapper.h"
#include "Entity/Asura_Entity.h"
#include "Entity/Asura_Entity_Classification.h"
#include "Entity/Asura_Entity_System.h"
#include "Entity/ASURA_ENTITY_EVENT.h"
#include "Core/Asura_DynamicBVH.h"
#include "Core/Asura_Maths.h"
#include "Core/Asura_Timers.h"
#include "Blueprint/Asura_Blueprint.h"
#include "Blueprint/Asura_Blueprint_HashIDs.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Physics/Asura_Physics_Object.h"

















// data: 0x01BA3250
Asura_Hashed_List<Asura_ServerEntity_PickupObject> Asura_ServerEntity_PickupObject::s_xList(4u);

// data: 0x01BA3264
Asura_DynamicBVH<Asura_ServerEntity_PickupObject> Asura_ServerEntity_PickupObject::s_xBVHTree;

// data: 0x01A2DAD0
bool Asura_ServerEntity_PickupObject::s_bListHasChanged = true;
// data: 0x01A2DACC
static float dbg_fDestructionTime = 5.0f;







// match: 0x00E411B0
Asura_ServerEntity_PickupObject::Asura_ServerEntity_PickupObject(unsigned short usClassification, unsigned int uGuid)
    : Asura_Entity_Server(usClassification, uGuid), Asura_ServerEntity_PhysicalObject(usClassification, uGuid), m_uContainerHash(0u), m_xRespawnPosition(Asura_Maths::ZeroVector3), m_xRespawnOrientation(Asura_Maths::IdentityMatrix3x3), m_fRemovalTimeWhenDropped(0.0f), m_fRespawnTime(0.0f), m_uPickupFlags(0u), m_fRespawnTimer(0.0f), m_fDropTimer(0.0f), m_iQuantity(0u), m_iMaxToSpawn(-1), m_iNumSpawned(1), m_fDestructTimer(0.0f)
{
    m_xContainer.SetParent(this);

    SetBlueprintTypeHashID(uASURA_BLUEPRINT_TYPE_PICKUPS);

    if ((m_pxDynamicObject = Asura_Physics_Object::Create(ASURA_PHYSICS_OBJECT_DYNAMIC)) != NULL) {

        m_pxDynamicObject->SetOnlyCollideWithEnvironmentAndStaticObjects(true);
        m_pxDynamicObject->SetAssociatedEntityGuid(GetGuid());
    }

    SetNeverUpdateClient();

    s_xList.AddToList(this, true);
    s_bListHasChanged = true;
}
// match: 0x00E41790
Asura_ServerEntity_PickupObject::~Asura_ServerEntity_PickupObject()
{
    s_xList.RemoveFromList(this);
    s_bListHasChanged = true;
}
// match: 0x00E41890
void Asura_ServerEntity_PickupObject::InitialiseFromBlueprint(const Asura_Blueprint &xBlueprint)
{
    m_uContainerHash = xBlueprint.GetParameterAsHash(uASURA_BLUEPRINT_PICKUPTYPE_CONTAINER, 0u);
    unsigned int uSkinHash = xBlueprint.GetParameterAsHash(uASURA_BLUEPRINT_PICKUPTYPE_SKIN, 0u);

    m_fRemovalTimeWhenDropped = xBlueprint.GetParameterAsFloat(uASURA_BLUEPRINT_PICKUPTYPE_REMOVAL_TIME_WHEN_DROPPED, 0.0f);
    m_fRespawnTime = xBlueprint.GetParameterAsFloat(uASURA_BLUEPRINT_PICKUPTYPE_RESPAWN_TIME, 0.0f);
    m_iQuantity = xBlueprint.GetParameterAsInt(uASURA_BLUEPRINT_PICKUPTYPE_QUANTITY, 0);
    m_iMaxToSpawn = xBlueprint.GetParameterAsInt(uASURA_BLUEPRINT_PICKUPTYPE_MAX_TO_SPAWN, -1);

    if (m_uContainerHash != 0u) {

        InitContainer();
    }
    else if (uSkinHash != 0u) {

        unsigned int uAnimHash = xBlueprint.GetParameterAsHash(uASURA_BLUEPRINT_PICKUPTYPE_ANIMATION, 0u);
        SetSkinAndAnimID(uSkinHash, uAnimHash);

        SetAnimTimer(Asura_Random::GetFloat());
    }
    else {

        ASURA_ASSERTF(false, "Pickup blueprint has no container or skin set!");
    }
}
// match: 0x00E41B50
void Asura_ServerEntity_PickupObject::InitContainer()
{
    if (m_uContainerHash != 0u) {

        Asura_Container_InputState xInputState;
        xInputState = Asura_Container_InputState::On();
        m_xContainer.Destroy();
        m_xContainer.Create(m_uContainerHash, xInputState, true);
    }
}
// match: 0x00E41C40
void Asura_ServerEntity_PickupObject::OnPickup()
{
    SendMessagesForEvent(ASURA_ENTITY_EVENT_PICKUP_ONPICKUP);

    SetHidden(true);

    RequestClientUpdate();


    if (m_pxDynamicObject != NULL) {


        m_pxDynamicObject->ZeroMomentum();

        m_pxDynamicObject->SetIgnore(true);
    }


    if (IsDropped() || m_fRespawnTime == 0.0f) {

        m_fDestructTimer = dbg_fDestructionTime;
    }
}
// match: 0x00E41D60
void Asura_ServerEntity_PickupObject::Update()
{
    if (IsDestructionRequested()) {

        m_fDestructTimer -= Asura_Timers::GetGameTimeSlice();
        if (m_fDestructTimer <= 0.0f) {

            SetThisAndClientsAsDestroyed();
        }
    }
    else if (IsDropped() && m_fRemovalTimeWhenDropped > 0.0f) {

        m_fDropTimer += Asura_Timers::GetGameTimeSlice();
        if (m_fDropTimer > m_fRemovalTimeWhenDropped) {

            SetThisAndClientsAsDestroyed();
        }
    }
    else if (IsHidden() && (m_iMaxToSpawn < 0 || m_iNumSpawned < m_iMaxToSpawn)) {

        m_fRespawnTimer += Asura_Timers::GetGameTimeSlice();

        if (m_fRespawnTimer >= m_fRespawnTime) {

            OnRespawn();
            m_fRespawnTimer = 0.0f;
            m_iNumSpawned++;
        }
    }
}
// match: 0x00E41FC0
void Asura_ServerEntity_PickupObject::WriteToClientCreateStream(Asura_Chunk_Memory_Stream &xStream) const
{
    xStream << m_uPickupFlags;
}
// match: 0x00E42020
void Asura_ServerEntity_PickupObject::OnRespawn()
{
    SendMessagesForEvent(ASURA_ENTITY_EVENT_PICKUP_ONRESPAWN);


    SetHidden(false);

    RequestClientUpdate();


    TeleportTo(m_xRespawnPosition, m_xRespawnOrientation, true);


    if (m_pxDynamicObject != NULL) {

        m_pxDynamicObject->SetIgnore(false);
    }
}
// match: 0x00E42130
void Asura_ServerEntity_PickupObject::OnDropped()
{
    RequestClientUpdate();
}

// match: 0x00E42190
Asura_ServerEntity_PickupObject *Asura_ServerEntity_PickupObject::Create(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation, const unsigned int uPickupHash, const bool bDropped)
{
    Asura_ServerEntity_PickupObject *pxPickup = new Asura_ServerEntity_PickupObject(AsuraEntityClass_PickupObject, Asura_Entity_System::GetCreatedByGameGuid());
    if (pxPickup != NULL) {

        pxPickup->SetBlueprintHashID(uPickupHash);
        if (pxPickup->GetBlueprint() != NULL) {

            pxPickup->InitialiseFromBlueprint(*pxPickup->GetBlueprint());
        }

        pxPickup->SetPosition(xPosition);
        pxPickup->SetOrientation(xOrientation);
    }

    return pxPickup;
}
// match: 0x00E42370
void Asura_ServerEntity_PickupObject::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << CURRENT_CHUNK_VERSION;

    xStream << m_xRespawnPosition;
    xStream << m_xRespawnOrientation;
    xStream << m_fRespawnTimer;
    xStream << m_fDropTimer;
    xStream << m_iQuantity;
    xStream << m_uPickupFlags;
    xStream << m_iNumSpawned;
    xStream << m_fDestructTimer;
}
// match: 0x00E42470
void Asura_ServerEntity_PickupObject::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    int iVersion = xStream.PeekInt();
    if (iVersion >= 1000) {


        xStream.Skip(4u);
    }
    if (iVersion < 1001) {


        Asura_ServerEntity_PhysicalObject::ReadFromChunkStream(xStream);
    }

    if (iVersion < 1000) {

        xStream >> iVersion;
    }

    Asura_Chunk_Stream_ReadHelper<1> xReadHelper(xStream);
    xReadHelper.SetAndCheckVersion(iVersion, CURRENT_CHUNK_VERSION);
    xReadHelper.Read(1u, m_xRespawnPosition);
    xReadHelper.Read(1u, m_xRespawnOrientation);
    xReadHelper.Read(0u, m_fRespawnTimer);
    xReadHelper.Read(0u, m_fDropTimer);
    xReadHelper.Read(0u, m_iQuantity);
    xReadHelper.Read(0u, m_uPickupFlags);
    xReadHelper.Read(1002u, m_iNumSpawned);
    xReadHelper.Read(1003u, m_fDestructTimer);
}
// match: 0x00E42680
Asura_Entity *Asura_ServerEntity_PickupObject::Create(unsigned int uGuid)
{
    return new Asura_ServerEntity_PickupObject(AsuraEntityClass_PickupObject, uGuid);
}

// match: 0x00E42780
void Asura_ServerEntity_PickupObject::Pickup()
{
    OnPickup();
}
// match: 0x00E427E0
bool Asura_ServerEntity_PickupObject::IsBaseOrDerivativeOf(unsigned short usClassification) const
{
    return usClassification == AsuraEntityClass_PickupObject;
}


































// match: 0x00E42950
PickupEntityBVH_Iterator::PickupEntityBVH_Iterator(const Asura_Hashed_List<Asura_ServerEntity_PickupObject> *pxList)
    : Asura_Hashed_List_It<Asura_ServerEntity_PickupObject>(pxList, true) {
}
// match: 0x00E45AC0
void PickupEntityBVH_Iterator::Next()
{
    do {

        Asura_Hashed_List_It<Asura_ServerEntity_PickupObject>::Next();

    } while (!Done() && GetCurrent()->IsDestroyed());
}




// match: 0x00E45B60
void PickupEntityBVH_BBRetrievalWrapper::GetAABB(Asura_ServerEntity_PickupObject &xEntity, Asura_Bounding_Box &xAABB)
{
    xEntity.GetWorldSpaceBB(xAABB);
}

// match: 0x00E42830
const Asura_DynamicBVH<Asura_ServerEntity_PickupObject> &Asura_ServerEntity_PickupObject::GetPickupObjectBVH()
{


    if (s_bListHasChanged) {

        s_xBVHTree.Reset();
        s_bListHasChanged = false;
    }


    PickupEntityBVH_Iterator xIt(GetList());
    s_xBVHTree.CreateOrRefit<PickupEntityBVH_BBRetrievalWrapper>(xIt);

    return s_xBVHTree;
}
// match: 0x00E42A00
void Asura_ServerEntity_PickupObject::Reset()
{
    s_xBVHTree.Reset();
}
// match: 0x00E42A50
bool Asura_ServerEntity_PickupObject::IsHidden() const
{
    return (m_uPickupFlags & ASURA_PICKUPFLAG_IS_HIDDEN) != 0;
}
// match: 0x00E42AA0
void Asura_ServerEntity_PickupObject::SetHidden(bool bSet)
{
    if (bSet) {

        m_uPickupFlags |= ASURA_PICKUPFLAG_IS_HIDDEN;
    }
    else {

        m_uPickupFlags &= ~ASURA_PICKUPFLAG_IS_HIDDEN;
    }
}
// match: 0x00E42B10
bool Asura_ServerEntity_PickupObject::IsDropped() const
{
    return (m_uPickupFlags & ASURA_PICKUPFLAG_IS_DROPPED) != 0;
}
// match: 0x00E42B60
void Asura_ServerEntity_PickupObject::SetDropped(bool bSet)
{
    if (bSet) {

        OnDropped();
        m_uPickupFlags |= ASURA_PICKUPFLAG_IS_DROPPED;
    }
    else {

        m_uPickupFlags &= ~ASURA_PICKUPFLAG_IS_DROPPED;
    }
}
// match: 0x00E42C00
void Asura_ServerEntity_PickupObject::GetWorldSpaceBB(Asura_Bounding_Box &xBB) const
{
    const Asura_Bounding_Box *pxAABB = GetBB();

    if (pxAABB != NULL) {


        xBB.FromOBB(*pxAABB, GetOrientation(), false);
        xBB.Displace(GetPosition());
    }
    else {

        xBB.Reset();

        xBB.Set(GetPosition());
    }
}
