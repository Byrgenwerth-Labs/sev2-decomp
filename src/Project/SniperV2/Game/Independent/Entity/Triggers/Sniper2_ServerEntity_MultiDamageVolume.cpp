#include "Entity/Triggers/Sniper2_ServerEntity_MultiDamageVolume.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_DynamicBVH.h"
#include "Core/Asura_Timers.h"
#include "Dynamics/Asura_Collision_Object.h"
#include "Entity/Damage/Sniper2_EntityDamage_RequestVictim.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ServerEntity_Actor.h"
#include "Entity/PhysicalObject/Sniper2_ClientEntity_PhysicalObject.h"
#include "Entity/PhysicalObject/Sniper2_ServerEntity_PhysicalObject.h"
#include "Entity/Damage/Sniper2_EntityDamage_Message_RequestVictim.h"
#include "Network/Asura_Guid.h"
#include "Network/Sniper2_Message_Compression.h"
#include "Physics/Asura_Physics_Object.h"
#include "Inventory/Items/Weapons/Sniper2_InventoryWeapon_RangedWeapon.h"



















// data: 0x01E64088
Asura_Hashed_List<Sniper2_ServerEntity_MultiDamageVolume> Sniper2_ServerEntity_MultiDamageVolume::s_xList(4u, false);



// match: 0x01526920
Sniper2_ServerEntity_MultiDamageVolume::Sniper2_ServerEntity_MultiDamageVolume(unsigned int uGuid)
    : Asura_ServerEntity_MultiDamageVolume(32, uGuid)
{
    Initialise();
}


// match: 0x01526A10
Sniper2_ServerEntity_MultiDamageVolume::Sniper2_ServerEntity_MultiDamageVolume(Asura_Bounding_Box &xBox, bool bInitiallyActive)
    : Asura_ServerEntity_MultiDamageVolume(32, xBox, bInitiallyActive)
{
    Initialise();
}


// match: 0x01526A90
void Sniper2_ServerEntity_MultiDamageVolume::Initialise()
{
    m_iListFlags |= 2;
    m_fTimeToNextCheck = 0.0f;
    m_fDamageFrequency = 1.0f;
    m_bInverted = false;
    m_uDamageType = 0x2E06D1;
    s_xList.AddToList(this, true);
}


// match: 0x01526B40
Sniper2_ServerEntity_MultiDamageVolume::~Sniper2_ServerEntity_MultiDamageVolume()
{
    s_xList.RemoveFromList(this);
}


// match: 0x01526BB0
void Sniper2_ServerEntity_MultiDamageVolume::ApplyDamage()
{
    if (Asura_Timers::GetGameTimeScale() > 0.0f) {
        m_fTimeToNextCheck -= Asura_Timers::GetGameTimeSlice();
        if (m_bInstantDeath || m_fTimeToNextCheck <= 0.0f) {
            if ((m_iListFlags & 2) != 0) {
                if (!IsInverted()) {
                    Asura_Bounding_Box xVolumeGroupAABB;
                    GetVolumeGroup()->GetEncompassingAABB(xVolumeGroupAABB);
                    Sniper2_ActorBVH_Damage_Callback xActorCallback(this);
                    Sniper2_ServerEntity_Actor::GetBVH().TestAABB(xVolumeGroupAABB, xActorCallback);
                } else {
                    Asura_Hashed_List_ConstIt<Sniper2_ServerEntity_Actor> xIt(Sniper2_ServerEntity_Actor::GetList(), true);
                    while (!xIt.Done()) {
                        if (!ContainsEntity(xIt.GetCurrent())) {
                            ApplyDamageToActor(xIt.GetCurrent());
                        }
                        xIt.Next();
                    }
                }
            }
            m_fTimeToNextCheck = m_fDamageFrequency;
        }
    }
}









// match: 0x01526E80
bool Sniper2_ServerEntity_MultiDamageVolume::ContainsEntity(const Sniper2_ServerEntity_PhysicalObject *pxPhysical) const
{
    if (pxPhysical == NULL || !pxPhysical->IsEntityActive() || !pxPhysical->IsDamageable())
        return false;


    Asura_Physics_Object *pxPhys = NULL;
    pxPhys = pxPhysical->GetPhysicsObject();
    if (pxPhys == NULL) {
        Sniper2_ClientEntity_PhysicalObject *pxClient = Sniper2_ClientEntity_PhysicalObject::FindEntity(pxPhysical->GetGuid(), true);
        if (pxClient != NULL) {
            pxPhys = pxClient->GetPhysicsObject();
        }
    }

    if (pxPhys != NULL && pxPhys->GetCollisionObject() != NULL) {
        Asura_OBB xActorOBB(pxPhys->GetCollisionObject()->GetBoundingBox(), Asura_AVector3(pxPhysical->GetPosition()), Asura_AMatrix3x3(pxPhysical->GetOrientation()));
        return IntersectsOBB(xActorOBB);
    } else {




        ASURA_ASSERT(false, "Could not get a collision object from the physics object from server or client\nPosition test will be used as a fallback");
        return Contains(pxPhysical->GetPosition());
    }
}


// match: 0x01527310
void Sniper2_ServerEntity_MultiDamageVolume::ApplyDamageToActor(const Sniper2_ServerEntity_Actor *pxActor)
{
    ASURA_ASSERT(pxActor, "NULL Actor pointer passed in!");
    if (pxActor != NULL) {
        float fDamage = m_fDamageRate;
        if (m_bInstantDeath) {
            fDamage = Sniper2_Compression::GetMaxDamage();
        }
        float fTimeStamp = Asura_Timers::GetServerAbsoluteTime();
        Sniper2_EntityDamage_RequestVictim xDamage(
            m_uDamageType,
            0u,
            fDamage,
            GetGuid(),
            0u,
            fTimeStamp,
            pxActor->GetGuid(),
            pxActor->GetPosition(),
            Asura_Vector_3(0.0f, 1.0f, 0.0f),
            Asura_Vector_3(0.0f, -1.0f, 0.0f),
            pxActor->GetSurfaceTypeHash(),
            0u,
            false,
            1.0f,
            -1,
            ASURA_GUID_UNREGISTERED,
            -1,
            false,
            -1,
            false,
            false,
            false,
            false,
            0u);
        Sniper2_Message_EntityDamage_RequestVictim::Send(xDamage, GetGuid(), pxActor->GetGuid(), 0.0f, true, 0u);
    }
}

// match: 0x01527BA0
void Sniper2_ServerEntity_MultiDamageVolume::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    int iParentVersion = xStream.PeekInt();
    Asura_ServerEntity_MultiDamageVolume::ReadFromChunkStream(xStream);
    if (iParentVersion > PRE_SNIPER2_VERSION) {
        int iVersion;
        xStream >> iVersion;
        xStream >> m_fDamageFrequency;
        if (iVersion >= 5) {
            xStream >> m_bInverted;
        }
        if (iVersion >= CURRENT_CHUNK_VERSION) {
            xStream >> m_uDamageType;
        }
    } else if (iParentVersion <= 1) {
        if ((m_iListFlags & 2) == 0) {
            m_iListFlags += 2;
        }
    }
}

// match: 0x01527CE0
void Sniper2_ServerEntity_MultiDamageVolume::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    Asura_ServerEntity_MultiDamageVolume::WriteToChunkStream(xStream);
    xStream << static_cast<int>(CURRENT_CHUNK_VERSION);
    xStream << m_fDamageFrequency;
    xStream << m_bInverted;
    xStream << m_uDamageType;
}

// match: 0x01527D80
Sniper2_ActorBVH_Damage_Callback::Sniper2_ActorBVH_Damage_Callback(Sniper2_ServerEntity_MultiDamageVolume *pxTrigger)
    : m_pxOriginatingDamageVol(pxTrigger)
{ }

// match: 0x01527DD0
void Sniper2_ActorBVH_Damage_Callback::operator()(const Sniper2_ServerEntity_Actor &xActor)
{
    if (m_pxOriginatingDamageVol != NULL && !m_pxOriginatingDamageVol->IsInverted()) {
        if (m_pxOriginatingDamageVol->ContainsEntity(&xActor)) {
            m_pxOriginatingDamageVol->ApplyDamageToActor(&xActor);
        }
    }
}
