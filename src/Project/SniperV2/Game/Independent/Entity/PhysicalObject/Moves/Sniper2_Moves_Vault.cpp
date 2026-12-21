#include "Entity/PhysicalObject/Moves/Sniper2_Moves.h"
#include "Blueprint/Asura_Blueprint.h"
#include "Blueprint/Asura_Blueprint_System.h"
#include "Blueprint/Sniper2_Blueprint_HashIDs.h"
#include "Core/BrainTypes/Axon_Project_Brain.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ClientEntity_Actor.h"
#include "Entity/PhysicalObject/Moves/Sniper2_Actor_Movement_System.h"
#include "Inventory/Items/Weapons/Sniper2_InventoryWeapon_RangedWeapon.h"



























// match: 0x015BCA40
Sniper2_Move_Vault::Sniper2_Move_Vault(Asura_Movement_System &xParentSystem)
    : PARENT(xParentSystem, GetStaticHash())
{
    m_eMoveType = Sniper2_Actor_MoveTestsHandler::SNIPER2_VAULT;
    SetGravityIgnored(true);
    m_bSupportCanTweenFlag = true;
}
// match: 0x015BCC20
bool Sniper2_Move_Vault::Start(const Asura_Msg_Move *pxStartMsg)
{
    SetGravityIgnored(true);
    SetLeaveAnimAtEnd(true);

    if (PARENT::Start(pxStartMsg, false))
    {
        const Sniper2_Msg_MoveStart *pxMsg = static_cast<const Sniper2_Msg_MoveStart *>(pxStartMsg);
        Asura_Blueprint *pxBlue = pxMsg ? Asura_Blueprint_System::GetBlueprintByHashID(0x43563E73, pxMsg->GetMoveBPHashID()) : NULL;
        if (pxBlue)
        {
            m_fLandingTimer = pxBlue->GetParameterAsFloat(0x54B0771D, 0.0f);
        }
        return true;
    }
    else
    {
        return false;
    }
}
// match: 0x015BCD20
Asura_Move *Sniper2_Move_Vault::Update()
{
    Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();


    if (GetParametricTimer() >= m_fLandingTimer && IsGravityIgnored())
    {
        SetGravityIgnored(false);
    }


    if (xActor.IsFalling())
    {
        m_bRequestFinishEarly = true;
    }

    return PARENT::Update();
}
// match: 0x015BCE00
void Sniper2_Move_Vault::Abort()
{
    PARENT::Abort();
    Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();
    const Sniper2_InventoryWeapon_RangedWeapon *pxWeapon = xActor.GetCurrentWeapon();

    if (pxWeapon && pxWeapon->GetItemCurrentLocation() != pxWeapon->GetLocationID(Sniper2_InventoryItem_Weapon::LT_RIGHTHAND))
    {
        DrawWeaponFromMarkerPoint();
    }
}
// match: 0x015BCEC0
void Sniper2_Move_Vault::Finish()
{
    PARENT::Finish();
    DeactivateExternalControlPhysics();
}
