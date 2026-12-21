#include "Entity/PhysicalObject/Turret/Sniper2_ServerEntity_Turret.h"
#include "Blueprint/Asura_Blueprint.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_Timers.h"
#include "Core/BrainTypes/Axon_Project_Brain.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ClientEntity_Actor.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ServerEntity_Actor.h"
#include "Entity/PhysicalObject/Turret/Sniper2_ClientEntity_Turret.h"
#include "Inventory/Items/Weapons/Sniper2_InventoryWeapon_RangedWeapon.h"
#include "Inventory/Sniper2_AmmoStore.h"
#include "Inventory/Groups/Sniper2_InventoryGroup_Weapons.h"
#include "Inventory/Sniper2_Inventory_System.h"
#include "Network/Asura_Guid.h"
#include "Network/Asura_Message.h"
#include "Physics/Asura_Physics_Object.h"
#include "Physics/Sniper2_Collision_Descriptor.h"





































// data: 0x01E64E3C
Asura_Hashed_List<Sniper2_ServerEntity_Turret> Sniper2_ServerEntity_Turret::s_xList(3u, false);




// match: 0x015FD730
Sniper2_ServerEntity_Turret::Sniper2_ServerEntity_Turret(unsigned int uGUID)
    : Asura_Entity_Server(32792, uGUID),
      Asura_ServerEntity_PhysicalObject(32792, uGUID),
      Sniper2_ServerEntity_PhysicalObject(32792, uGUID),
      m_pxInventorySystem(NULL),
      m_fHorizLimit(Asura_Maths::Deg90),
      m_fVertLimit(Asura_Maths::Deg90),
      m_uOccupier(ASURA_GUID_UNREGISTERED),
      m_fDelayForRemanning(0.0f),
      m_fTimeForNextOccupancy(0.0f)
{
    SetBlueprintTypeHashID(0xCC9870F0);
    SetBlueprintHashID(0x4BA8FDD0);
    s_xList.AddToList(this, true);
    SetDestructible(false);
    SetNeverUpdateClient();

    if (m_pxDynamicObject == NULL) {
        m_pxDynamicObject = Asura_Physics_Object::Create(static_cast<ASURA_PHYSICS_OBJECT_TYPE>(0));
    }
    if (m_pxDynamicObject != NULL) {
        m_pxDynamicObject->SetCollisionGroups(2u);
        m_pxDynamicObject->SetCollisionGroupsToCollideWith(0xFFFFFFFDu);
        m_pxDynamicObject->SetCollisionGroupsToCollideWith(0xFFFFFFFFu);
        m_pxDynamicObject->SetActorsDontPushMe(true);
        m_pxDynamicObject->SetAssociatedEntityGuid(GetGuid());
        const Sniper2_Collision_Descriptor *pxDesc = Sniper2_Collision_Descriptor::GetDataByHash(0xCC9870F0);
        if (pxDesc != NULL) {
            m_pxDynamicObject->SetCollisionObject(pxDesc->GetCollisionBox());
            m_pxDynamicObject->SetCollisionProxy(static_cast<Asura_Physics_Object::COLLISION_PROXY>(0));
        } else {





            ASURA_ASSERT(false, "unable to get turret collision box details");
        }
    }
}

// match: 0x015FDBB0
Sniper2_ServerEntity_Turret::~Sniper2_ServerEntity_Turret()
{
    if (m_pxInventorySystem != NULL) {
        m_pxInventorySystem->Shutdown();
        delete m_pxInventorySystem;
    }
    s_xList.RemoveFromList(this);
}

// match: 0x015FDD40
void Sniper2_ServerEntity_Turret::PostLoadInitialise()
{
    Asura_ServerEntity_PhysicalObject::PostLoadInitialise();
    m_xSeatPosition = GetPosition();
    SetupInventory();
    m_uPhysicalObjectFlags |= 0x10000;
}

// match: 0x015FDE50
void Sniper2_ServerEntity_Turret::InitialiseFromBlueprint(const Asura_Blueprint &xBlueprint)
{
    m_uWeaponBP = xBlueprint.GetParameterAsHash(0xD0CDC21C, 0u);
    m_fHorizLimit = Asura_Maths::DegToRad(xBlueprint.GetParameterAsFloat(0x6AAD2D56, 90.0f));
    m_fVertLimit = Asura_Maths::DegToRad(xBlueprint.GetParameterAsFloat(0xB52EAD28, 30.0f));
    unsigned int uHash = xBlueprint.GetParameterAsHash(0x35E57D, 0u);
    SetSkinID(uHash, 0u);
}
// match: 0x015FDFA0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Sniper2_ServerEntity_Turret::SetupInventory() {
    if (m_pxInventorySystem == NULL) {

        m_pxInventorySystem = new Sniper2_Inventory_System(*this);
    }
    if (m_pxInventorySystem == NULL) {


        ASURA_ASSERT(false, "Unable to create turret inventory system");
        return;
    } else {



        m_pxInventorySystem->Reset();

        Sniper2_InventoryGroup_Weapons *pxWeaponGroup = new Sniper2_InventoryGroup_Weapons(*m_pxInventorySystem, 0xD0CDC21C);
        if (pxWeaponGroup != NULL) {
            if (m_uWeaponBP != 0u) {
                Sniper2_InventoryWeapon_RangedWeapon::CreateWeaponFromBlueprint(m_uWeaponBP, *pxWeaponGroup);
            }
            pxWeaponGroup->AutoSetDefaultWeapon();
            pxWeaponGroup->SetCurrentItemToDefaultItem(true);
        }

        Sniper2_InventoryWeapon_RangedWeapon *pxWeapon = static_cast<Sniper2_InventoryWeapon_RangedWeapon *>(pxWeaponGroup->GetCurrentInventoryItem());
        Sniper2_AmmoStore *pxAmmoStore = m_pxInventorySystem->GetAmmoStore();


        ASURA_ASSERT(pxAmmoStore, "Can't find Ammo Store");
        if (pxAmmoStore != NULL && pxWeapon != NULL) {
            pxAmmoStore->AddUnlimitedAmmo(pxWeapon->GetAmmoType());
        }
    }
}

// match: 0x015FE250
void Sniper2_ServerEntity_Turret::WriteToClientCreateStream(Asura_Chunk_Memory_Stream &xStream) const
{
    Sniper2_ServerEntity_PhysicalObject::WriteToClientCreateStream(xStream);
    xStream << m_fHorizLimit;
    xStream << m_fVertLimit;
    xStream << m_xSeatPosition;
    const Sniper2_Inventory_System *pxInventorySystem = GetInventorySystem();
    if (pxInventorySystem != NULL) {
        pxInventorySystem->WriteToClientCreateStream(xStream);
    }
    if (m_pxDynamicObject != NULL) {
        xStream << m_pxDynamicObject->GetHandle();
    } else {
        xStream << -1;
    }
}

// match: 0x015FE380
void Sniper2_ServerEntity_Turret::GetMountPosition(Asura_Vector_3 &xPosition)
{
    xPosition = m_xSeatPosition;
}

// match: 0x015FE3E0
bool Sniper2_ServerEntity_Turret::IsPositionInFieldOfFire(const Asura_Vector_3 &xPosition) const
{
    Asura_Vector_3 xTestPosition = GetOrientation().ApplyTranspose(xPosition - GetPosition());
    float fTestDist = xTestPosition.Magnitude();
    if (xTestPosition.z < 0.0f) {
        return false;
    }
    if (Asura_Maths::Abs(xTestPosition.x) / fTestDist >= Asura_Maths::Sine(m_fHorizLimit / 2.0f)) {
        return false;
    }
    if (Asura_Maths::Abs(xTestPosition.y) / fTestDist >= Asura_Maths::Sine(m_fVertLimit / 2.0f)) {
        return false;
    }
    return true;
}





















// match: 0x015FE740
Asura_Entity *Sniper2_ServerEntity_Turret::Create(unsigned int uGUID)
{
    Sniper2_ServerEntity_Turret *pxActor = new Sniper2_ServerEntity_Turret(uGUID);
    return pxActor;
}

// match: 0x015FE830
unsigned int Sniper2_ServerEntity_Turret::GetTurretInUseRange(const Sniper2_ServerEntity_Actor *pxActor)
{
    if (pxActor == NULL) {
        return ASURA_GUID_UNREGISTERED;
    }

    Sniper2_ServerEntity_Turret *pxTurret;
    Asura_Hashed_List_It<Sniper2_ServerEntity_Turret> xIterator(GetList(), true);
    while (!xIterator.Done()) {
        pxTurret = xIterator.GetCurrent();
        Asura_Vector_3 xDelta = pxTurret->GetPosition() - pxActor->GetPosition();
        if (xDelta.Magnitude() < 2.0f) {
            return pxTurret->GetGuid();
        }
        xIterator.Next();
    }

    return ASURA_GUID_UNREGISTERED;
}

// match: 0x015FEA60
Sniper2_InventoryWeapon_RangedWeapon *Sniper2_ServerEntity_Turret::GetCurrentWeapon() const
{
    if (m_pxInventorySystem != NULL) {
        Sniper2_Inventory_Group *pxGroup = m_pxInventorySystem->GetGroup(0xD0CDC21C);
        if (pxGroup != NULL) {
            return static_cast<Sniper2_InventoryWeapon_RangedWeapon *>(pxGroup->GetCurrentInventoryItem());
        }
    }
    return NULL;
}

// match: 0x015FEAE0
bool Sniper2_ServerEntity_Turret::HandleMessage(const Asura_Message *pxMessage)
{
    switch (pxMessage->GetMsgID()) {
    case 32786:
        ForceDismount();
        return true;
    case 32835:
    case 32836:
    case 32837:
    case 32838:
        if (m_pxInventorySystem != NULL) {
            m_pxInventorySystem->HandleMessage(pxMessage);
        }
        return true;
    default:
        return Sniper2_ServerEntity_PhysicalObject::HandleMessage(pxMessage);
    }
}

// match: 0x015FEBC0
void Sniper2_ServerEntity_Turret::UpdateIgnorePhysics()
{
    if (m_uOccupier != ASURA_GUID_UNREGISTERED) {
        int iHandle = -1;
        const Sniper2_ClientEntity_Actor *pxClient = Sniper2_ClientEntity_Actor::FindEntity(m_uOccupier);
        if (pxClient != NULL && pxClient->IsPlayer()) {
            iHandle = pxClient->GetPhysicsObjectHandle();
        } else if (pxClient != NULL && pxClient->IsAIActor()) {
            const Sniper2_ServerEntity_Actor *pxAIServer = Sniper2_ServerEntity_Actor::FindEntity(m_uOccupier);
            if (pxAIServer != NULL) {
                iHandle = pxAIServer->GetPhysicsObjectHandle();
            }
        }
        SetPhysicsObjectHandleToIgnore(iHandle);
    } else {
        SetPhysicsObjectHandleToIgnore(-1);
    }
}

// match: 0x015FED40
void Sniper2_ServerEntity_Turret::Update()
{
    SetGravityScale(0.0f);
    UpdateIgnorePhysics();
    if (m_pxInventorySystem != NULL) {
        m_pxInventorySystem->Update();
    }
    if (GetOccupierGuid() != ASURA_GUID_UNREGISTERED) {
        Sniper2_ServerEntity_Actor *pxOccupier = Sniper2_ServerEntity_Actor::FindEntity(GetOccupierGuid());
        if (pxOccupier == NULL || pxOccupier->IsDead()) {
            m_fTimeForNextOccupancy = Asura_Timers::GetLocalScaledTime() + GetDelayForRemanning();
        }
    }
    Sniper2_ClientEntity_Turret *pxMyClient = Sniper2_ClientEntity_Turret::FindEntity(GetGuid());
    if (pxMyClient != NULL && pxMyClient->GetOccupierGuid() != GetOccupierGuid()) {
        SetOccupierGuid(pxMyClient->GetOccupierGuid());
        if (GetOccupierGuid() != ASURA_GUID_UNREGISTERED) {
            SendMessagesForEvent(0x2713);
        } else {
            SendMessagesForEvent(0x2714);
        }
    }
    Sniper2_ServerEntity_PhysicalObject::Update();
}

// match: 0x015FF000
void Sniper2_ServerEntity_Turret::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_Chunk_Stream_ReadHelper<0> xReadHelper(xStream);
    if (!xReadHelper.ReadAndCheckVersion(CURRENT_CHUNK_VERSION)) {
        return;
    }
    Sniper2_ServerEntity_PhysicalObject::ReadFromChunkStream(xStream);
    xReadHelper.Read<float>(1u, m_fDelayForRemanning);
    xReadHelper.Read<float>(1u, m_fTimeForNextOccupancy);
}

// match: 0x015FF0F0
void Sniper2_ServerEntity_Turret::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << static_cast<unsigned int>(CURRENT_CHUNK_VERSION);
    Sniper2_ServerEntity_PhysicalObject::WriteToChunkStream(xStream);
    xStream << m_fDelayForRemanning;
    xStream << m_fTimeForNextOccupancy;
}

// match: 0x015FF190
void Sniper2_ServerEntity_Turret::OnEntityDeactivateMessage()
{
    ForceDismount();
    Asura_Entity_Server::OnEntityDeactivateMessage();
}

// match: 0x015FF210
void Sniper2_ServerEntity_Turret::ForceDismount()
{
    if (m_uOccupier != ASURA_GUID_UNREGISTERED) {
        Sniper2_ServerEntity_Actor *pxServerActorOperator = Sniper2_ServerEntity_Actor::FindEntity(GetOccupierGuid());
        if (pxServerActorOperator != NULL && pxServerActorOperator->GetProjectBrain() != NULL) {
            pxServerActorOperator->GetProjectBrain()->RequestDismountTurret();
            m_uOccupier = ASURA_GUID_UNREGISTERED;
        }
    }
}
