#include "Entity/PhysicalObject/Actor/Sniper2_Actor_BrainInterface.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ServerEntity_Actor.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ClientEntity_Actor.h"
#include "Actor/Sniper2_Actor_AnimationHandler.h"
#include "Actor/Vertebrates/Sniper2_Vertebrate_AnimationHandler.h"
#include "Actor/Sniper2_Actor_PhysicsObjectHandler.h"
#include "Animation/Sniper2_Animation_BodyRig.h"
#include "Entity/Intangible/Squad/Sniper2_ServerEntity_Squad_Infantry.h"
#include "Network/Asura_Guid.h"
#include "Inventory/Items/Weapons/Sniper2_InventoryWeapon_RangedWeapon.h"



















// match: 0x01543120
Sniper2_Actor_BrainInterface::Sniper2_Actor_BrainInterface(Sniper2_ServerEntity_Actor &xActor)
    : PARENT(xActor)
    , m_xActor(xActor)
    , m_pxClientActor(NULL)
{
}
// match: 0x015432A0
void Sniper2_Actor_BrainInterface::GetLookDirection(Asura_Vector_3 &xDirection) const
{
    Sniper2_ClientEntity_Actor *pxClient = GetClientActor();
    if (pxClient != NULL && pxClient->GetAnimationHandler() != NULL && pxClient->GetAnimationHandler()->GetBodyRig() != NULL) {
        Asura_AVector3 xADirection;
        pxClient->GetAnimationHandler()->GetBodyRig()->GetCurrentAimDirection(xADirection);
        xDirection = xADirection;
    } else {
        xDirection = m_xActor.GetAimDirection();
    }
}






// match: 0x01543450
void Sniper2_Actor_BrainInterface::SetLookDirection(const Asura_Vector_3 &xDirection)
{
    m_xActor.SetAimDirection(xDirection);
}
// match: 0x015434B0
void Sniper2_Actor_BrainInterface::SetLookPosition(const Asura_Vector_3 &xPosition)
{
    Asura_Vector_3 xVecToTarget = xPosition - m_xActor.GetPosition();
    xVecToTarget.Normalise();
    m_xActor.SetAimDirection(xVecToTarget);
}
// match: 0x01543660
void Sniper2_Actor_BrainInterface::SetPhysicsObjectType(const int iType)
{
    ASURA_PHYSICS_OBJECT_TYPE eType = static_cast<ASURA_PHYSICS_OBJECT_TYPE>(iType);

    int iCurrentType;
    GetPhysicsObjectType(iCurrentType);
    ASURA_PHYSICS_OBJECT_TYPE eCurrentType = static_cast<ASURA_PHYSICS_OBJECT_TYPE>(iCurrentType);

    if (eType != eCurrentType && (eType == ASURA_PHYSICS_OBJECT_EXTERNALCONTROL || eCurrentType == ASURA_PHYSICS_OBJECT_EXTERNALCONTROL)) {
        Sniper2_Actor_PhysicsObjectHandler *pxPhysicsHandler = m_xActor.GetPhysicsObjectHandler();
        if (pxPhysicsHandler != NULL) {
            if (eType == ASURA_PHYSICS_OBJECT_EXTERNALCONTROL && eCurrentType != ASURA_PHYSICS_OBJECT_EXTERNALCONTROL) {
                pxPhysicsHandler->EnableExternalControlPhysics(Sniper2_Actor_PhysicsObjectHandler::ECREQ_GAMESCENE);
            } else if (eCurrentType == ASURA_PHYSICS_OBJECT_EXTERNALCONTROL && eType != ASURA_PHYSICS_OBJECT_EXTERNALCONTROL) {
                if (!m_xActor.IsDead()) {
                    pxPhysicsHandler->DisableExternalControlPhysics(Sniper2_Actor_PhysicsObjectHandler::ECREQ_GAMESCENE, false);
                }
            }
        }
    } else {
        PARENT::SetPhysicsObjectType(iType);
    }
}









// match: 0x01543820
void Sniper2_Actor_BrainInterface::UpdateClient() const
{
    m_pxClientActor = Sniper2_ClientEntity_Actor::FindEntity(GetServer().GetGuid());
    m_pxClient = m_pxClientActor;
}








// match: 0x01543910
Sniper2_ServerEntity_Squad_Infantry *Sniper2_Actor_BrainInterface::GetSquad() const
{
    unsigned int uSquadGuid = GetActor().GetSquadGuid();

    if (uSquadGuid != ASURA_GUID_UNREGISTERED) {
        Sniper2_ServerEntity_Squad_Infantry *pxDefaultSquad = Sniper2_ServerEntity_Squad_Infantry::GetDefaultSquad(GetActor().GetAllegianceBPHashID());
        if (pxDefaultSquad != NULL && uSquadGuid == pxDefaultSquad->GetGuid()) {
            return pxDefaultSquad;
        }
        return Sniper2_ServerEntity_Squad_Infantry::FindEntity(uSquadGuid, true);
    } else {
        Sniper2_ServerEntity_Squad_Infantry *pxDefaultSquad = Sniper2_ServerEntity_Squad_Infantry::GetDefaultSquad(GetActor().GetAllegianceBPHashID());
        if (pxDefaultSquad != NULL) {
            return pxDefaultSquad;
        }
    }

    return NULL;
}









// match: 0x01543A00
bool Sniper2_Actor_BrainInterface::IsFlinching() const
{
    Sniper2_ClientEntity_Actor *pxClient = GetClientActor();
    if (pxClient != NULL && pxClient->GetAnimationHandler() != NULL) {
        return pxClient->GetAnimationHandler()->AreAnyFlinchPlaying();
    }
    return false;
}
