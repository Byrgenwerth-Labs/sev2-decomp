#include "Sniper2_ClientEntity_Trap.h"
#include "Entity/PhysicalObject/Trap/Sniper2_Trap_Messages.h"
#include "Blueprint/Asura_Blueprint.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_HashedList.h"
#include "Core/Asura_LOS.h"
#include "Core/Asura_Maths.h"
#include "Core/Asura_MaterialResponse_System.h"
#include "Entity/Damage/Sniper2_EntityDamage_Apply.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ClientEntity_Actor.h"
#include "Entity/PhysicalObject/Projectile/Sniper2_ClientProjectile_GenericProjectile.h"
#include "Network/Asura_Message.h"
#include "Shakes/Asura_Shake_System.h"
#include "SpecialFX/Sniper2_CollisionFX_System.h"
#include "SpecialFX/PFX/Asura_PFX_Effect.h"
#include "SpecialFX/PFX/Asura_PFX_System.h"
#include "Knowledge/Sniper2_Knowledge.h"
#include "Inventory/Items/Weapons/Sniper2_InventoryWeapon_RangedWeapon.h"
#include "Core/Sniper2_TacticalNavigation.h"

// data: 0x01E64958
Asura_Hashed_List<Sniper2_ClientEntity_Trap> Sniper2_ClientEntity_Trap::s_xList(4, false);























// match: 0x015CDCC0
Sniper2_ClientEntity_Trap::Sniper2_ClientEntity_Trap(unsigned short usClassification)
    : Asura_Entity(usClassification, 999u)
    , Asura_ClientEntity_PhysicalObject(usClassification)
    , PARENT(usClassification)
    , m_uOwnerGuid(999u)
    , m_uFusePFXID(0u)
    , m_uShakeBP(0u)
    , m_pxIcon(NULL)
    , m_bVisible(false)
    , m_bWasShot(false)
    , m_uDestroyedBy(999u)
{
    m_fCreationTime = 0.0f;
    m_fTimeBeforeActive = 0.0f;
    m_uPlacementCFX = 0u;
    s_xList.AddToList(this, true);
}
// match: 0x015CDEE0
void Sniper2_ClientEntity_Trap::InitialiseFromBlueprint(const Asura_Blueprint &xBlueprint)
{
    Asura_Value xValue;
    if (xBlueprint.GetParameterValueByHashID(0x4728CC13, xValue)) {
        m_uPFXExplosion = xValue.GetHashIDValue();
    }
    if (xBlueprint.GetParameterValueByHashID(0x1BD1F072, xValue)) {
        m_bVisible = xValue.GetBoolValue();
    }
    if (xBlueprint.GetParameterValueByHashID(0x5CE659D4, xValue)) {
        m_fTimeBeforeActive = xValue.GetFloatValue();
    }
    m_uPlacementCFX = xBlueprint.GetParameterAsHash(0x48FA4770, 0);
    m_uShakeBP = xBlueprint.GetParameterAsHash(0xA8BABAC5, 0);
}








// match: 0x015CE040
void Sniper2_ClientEntity_Trap::CreatePlacementEffect() const
{
    if (m_uPlacementCFX != 0u) {
        unsigned int uSurfaceHash = 0u;
        const Asura_Vector_3 &xTrapPos = GetCurrentPosition();
        Asura_Matrix_3x3 xTrapOri(GetCurrentOrientation());
        Asura_Vector_3 xDirection(xTrapOri.e12, xTrapOri.e22, xTrapOri.e32);
        Asura_Vector_3 xStart = xTrapPos - xDirection * (fPLACEMENT_CFX_LOS_DISTANCE * 0.5f);
        Asura_LOS_InputData xInput(xStart, xDirection, GetGuid(), fPLACEMENT_CFX_LOS_DISTANCE);
        const Asura_LOS_OutputData *pxOutput = Asura_LOS::TestAgainstEnvironment(&xInput);
        if (pxOutput->m_uMaterialResponseHashID != 0u) {
            const Asura_MaterialResponse *pxMaterial = Asura_MaterialResponse_System::GetMaterialByHashID(pxOutput->m_uMaterialResponseHashID, true);
            if (pxMaterial != NULL && pxMaterial->GetSurfaceTypeHash()) {
                uSurfaceHash = pxMaterial->GetSurfaceTypeHash();
            }
        }
        if (uSurfaceHash != 0u) {
            Asura_Vector_3 xHitPos = xStart + xDirection * pxOutput->m_fDistanceToIntersection;
            Sniper2_CollisionFX_System::RegisterEffectFromLOSTest(xHitPos, xDirection, -xDirection, m_uPlacementCFX, uSurfaceHash, GetGuid(), -1);
        }
    }
}













// match: 0x015CE380
Sniper2_ClientEntity_Trap::~Sniper2_ClientEntity_Trap()
{
    if (m_uFusePFXID != 0u) {
        Asura_PFX_System::DestroyEffect(m_uFusePFXID);
    }
    s_xList.RemoveFromList(this);
}




// match: 0x015CE4C0
void Sniper2_ClientEntity_Trap::MakeExplosion()
{
    if (m_uPFXExplosion != 0u) {
        Asura_Vector_3 xPosition(GetCurrentPosition());
        Asura_Vector_3 xDirection(0.0f, -1.0f, 0.0f);
        Asura_Matrix_3x3 xOrientation;
        Asura_Maths::OrientationFromDirection(xOrientation, xDirection);
        Asura_PFX_Effect_PostCreateFunctor_Scale xScaleFunctor(1.0f);
        Asura_PFX_Effect::Create(xPosition, xOrientation, m_uPFXExplosion, NULL, 15, GetGuid(), &xScaleFunctor);
    }
    Asura_Shake_System::StartShake(m_uShakeBP, GetGuid());
}




// match: 0x015CE6D0
bool Sniper2_ClientEntity_Trap::HandleMessage(const Asura_Message *pxMessage)
{
    if (pxMessage == NULL) {
        return false;
    }

    switch (pxMessage->GetMsgID()) {
    case 2:
        {
            const Sniper2_Message_DestructTrap *pxData = static_cast<const Sniper2_Message_DestructTrap *>(pxMessage->GetData());
            if (pxData != NULL) {
                if (pxData->GetShouldClientMakeExplosion()) {
                    MakeExplosion();
                }
            }
            return PARENT::HandleMessage(pxMessage);
        }
    }

    return PARENT::HandleMessage(pxMessage);
}



// match: 0x015CE7F0
void Sniper2_ClientEntity_Trap::OnDeath(const Sniper2_EntityDamage_ApplyToEntity &xDamage)
{
    Sniper2_ClientEntity_Actor *pxAttacker = Sniper2_ClientEntity_Actor::FindEntity(xDamage.GetAttackerGuid());
    if (pxAttacker == NULL) {
        Sniper2_ClientProjectile_GenericProjectile *pxProjSource = Sniper2_ClientProjectile_GenericProjectile::FindEntity(xDamage.GetAttackerGuid());
        if (pxProjSource != NULL) {
            pxAttacker = Sniper2_ClientEntity_Actor::FindEntity(pxProjSource->GetOwnerGuid());
            if (pxAttacker != NULL) {
                m_uDestroyedBy = pxAttacker->GetPlayerInfoGuid();
            }
        }
        if (pxAttacker == NULL) {
            Sniper2_ClientEntity_Trap *pxTrapSource = Sniper2_ClientEntity_Trap::FindEntity(xDamage.GetAttackerGuid());
            if (pxTrapSource != NULL) {
                Sniper2_ClientEntity_Actor *pxOwner = Sniper2_ClientEntity_Actor::FindEntity(pxTrapSource->GetOwnerGuid());
                if (pxOwner != NULL) {
                    m_uDestroyedBy = pxOwner->GetPlayerInfoGuid();
                }
            }
        }
    } else {
        m_bWasShot = true;
        m_uDestroyedBy = pxAttacker->GetPlayerInfoGuid();
    }
    PARENT::OnDeath(xDamage);
}













// match: 0x015CE980
void Sniper2_ClientEntity_Trap::ReadFromClientCreateStream(Asura_Chunk_Memory_Stream &xStream, float fServerTime)
{
    PARENT::ReadFromClientCreateStream(xStream, fServerTime);
    unsigned int uGuid;
    xStream >> uGuid;
    SetOwnerGuid(uGuid);
    float fTimeStamp;
    xStream >> fTimeStamp;
    SetCreationTimeStamp(fTimeStamp);
}


// match: 0x015CEAD0
Asura_Entity *Sniper2_ClientEntity_Trap::Create(const Asura_Message *pxMsg)
{
    if (pxMsg != NULL) {
        if (pxMsg->GetMsgID() == 153) {
            Sniper2_ClientEntity_Trap *pxTrap = new Sniper2_ClientEntity_Trap(32781);
            if (pxTrap != NULL) {
                pxTrap->HandleMessage(pxMsg);
            }
            return pxTrap;
        }
    }
    return NULL;
}


// match: 0x015CEC30
void Sniper2_ClientEntity_Trap::SetOwnerGuid(unsigned int uGuid)
{
    m_uOwnerGuid = uGuid;
}
