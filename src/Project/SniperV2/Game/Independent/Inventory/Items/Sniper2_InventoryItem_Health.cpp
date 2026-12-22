#include "Inventory/Items/Sniper2_InventoryItem_Health.h"
#include "Animation/Asura_Animation.h"
#include "Blueprint/Asura_Blueprint.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ClientEntity_Actor.h"
#include "Inventory/Sniper2_Inventory_System.h"
#include "Network/Asura_Message.h"
#include "Network/Asura_Network.h"
#include "Sound/Asura_Sound_Event_Storage.h"
#include "Sound/Asura_Sound_Event_System.h"
#include "SpecialFX/Pfx/Asura_PFX_Enums.h"
#include "Inventory/Items/Weapons/Sniper2_InventoryWeapon_RangedWeapon.h"










































// match: 0x016B4C40
Sniper2_InventoryItem_Health::Sniper2_InventoryItem_Health(Sniper2_Inventory_Group &xParentGroup, const unsigned int uBlueprintHash)
    : Sniper2_Inventory_Item(SNIPER2_INVENTORYITEMTYPE_HEALTH, xParentGroup, uBlueprintHash), m_pxAnimation(NULL), m_uSkinHash(0), m_uActorAACAHash(0), m_eHealthType(SNIPER2_HEALTH_RESTORE), m_fHealthRestoreAmount(0.0f), m_fTimeToRestoreHealth(0.0f)
{

    GetStaticDataFromBlueprint();


    SetStateAsValid(Sniper2_Inventory_Item::BEGIN_USING);
    SetStateAsValid(Sniper2_Inventory_Item::USING);
    SetStateAsValid(Sniper2_Inventory_Item::END_USING);
}
// match: 0x016B4DF0
Sniper2_InventoryItem_Health::~Sniper2_InventoryItem_Health()
{
    delete m_pxAnimation;
}
// match: 0x016B4EB0
void Sniper2_InventoryItem_Health::PostLoadInitialise()
{
    PARENT::PostLoadInitialise();
}

// match: 0x016B4F00
void Sniper2_InventoryItem_Health::InitialiseFromBlueprint()
{
    PARENT::InitialiseFromBlueprint();

    const Asura_Blueprint *pxBlueprint = GetBlueprint();
    if (pxBlueprint != NULL)
    {
        m_eHealthType = static_cast<SNIPER2_HEALTH_ITEM_TYPE>(pxBlueprint->GetParameterAsInt(0x8A93967E, 0));
        m_fHealthRestoreAmount = pxBlueprint->GetParameterAsFloat(0x7D2106EC, 0.0f);
        m_fTimeToRestoreHealth = pxBlueprint->GetParameterAsFloat(0xBB35737F, 0.0f);
    }
    else
    {
        ASURA_ASSERTF(false, "Sniper2_InventoryItem_Health::InitialiseFromBlueprint - cannot find blueprint %u to initialise from.", GetItemBlueprintHash());
    }
}
// match: 0x016B5060
void Sniper2_InventoryItem_Health::OnStateChange(const unsigned int uOldState, const unsigned int uNewState)
{
    Sniper2_Inventory_System &xParentSystem = GetParentSystem();


    PARENT::OnStateChange(uOldState, uNewState);

    switch (uOldState) {
    case Sniper2_Inventory_Item::USING:
        break;
    }
























    switch (uNewState) {
    case Sniper2_Inventory_Item::BEGIN_USING:
        {

            if (xParentSystem.IsClientSide())
            {
                const Asura_Sound_Event *pxEvent = Asura_Sound_Event_Storage::FindEvent(0x97A1D36E);
                if (pxEvent != NULL)
                {
                    Asura_Sound_Event_System::PlayEvent(pxEvent, NULL, NULL, 1.0f, 999, 1.0f);
                }
            }
        }

























































        break;


    case Sniper2_Inventory_Item::USING:
        if (xParentSystem.IsMaster())
        {
            SendRegenHealthMessage();
        }
        break;
    }







}


// match: 0x016B5170
bool Sniper2_InventoryItem_Health::CanUse() const
{
    if (!PARENT::CanUse())
    {
        return false;
    }
    Sniper2_ClientEntity_Actor *pxActor = GetParentSystem().GetParentClientActor();
    if (pxActor != NULL && pxActor->GetHealth() < pxActor->GetMaxHealth())
    {
        return true;
    }
    return false;
}
// match: 0x016B5250
void Sniper2_InventoryItem_Health::SendRegenHealthMessage()
{
    Asura_Message *pxMessage = Asura_Network::CreateMessage(32840, sizeof(Sniper2_Message_RestoreHealth), 0, NULL);
    if (pxMessage != NULL)
    {
        Sniper2_Message_RestoreHealth *pxData = static_cast<Sniper2_Message_RestoreHealth *>(pxMessage->GetData());
        pxData->m_eHealthType = m_eHealthType;
        pxData->m_fHealth = m_fHealthRestoreAmount;
        pxData->m_fHealthRestoreTime = m_fTimeToRestoreHealth;

        pxMessage->SetToGuid(GetParentSystem().GetOwnerGuid());
        pxMessage->SetFromGuid(GetParentSystem().GetOwnerGuid());
        pxMessage->UseGuaranteedDelivery();
        Asura_Network::Send(pxMessage, true, true);
    }
}
// match: 0x016B5350
void Sniper2_InventoryItem_Health::UpdateClientState() {
    Sniper2_Inventory_Item::State eCurrentState = GetCurrentState();

    if (GetParentSystem().IsMaster() && GetParentSystem().InfiniteAmmo() && IsEmpty())
    {
        SetCurrentQuantity(GetMaxQuantity());
    }


    switch (eCurrentState) {




    case Sniper2_Inventory_Item::INACTIVE: {
        break;
    }

    case Sniper2_Inventory_Item::USING: {
        if (GetTimeInState() > 0.0f && GetParentSystem().IsMaster())
        {
            RequestIdling(false, 0);
        }

        break;
    }



    case Sniper2_Inventory_Item::IDLING: {
        break;
    }




















    case Sniper2_Inventory_Item::BEGIN_USING: {
        if (GetTimeInState() > 0.0f)
        {

            DecreaseQuantity(1);

            RequestNextUsingState();
        }

        break;
    }
























    case Sniper2_Inventory_Item::END_USING: {
        if (GetTimeInState() > 0.0f)
        {

            RequestNextIdlingState();
        }

        break;
    }

    default: {
        ASURA_ASSERT(false, "Unexpected state found when updating client-state of Health.");
        break;
    }
    }
}
// match: 0x016B55F0
void Sniper2_InventoryItem_Health::UpdateServerState()
{
    Sniper2_Inventory_Item::State eCurrentState = GetCurrentState();


    switch (eCurrentState) {




    case Sniper2_Inventory_Item::INACTIVE:
    case Sniper2_Inventory_Item::IDLING: {
        break;
    }

    case Sniper2_Inventory_Item::BEGIN_USING: {
        if (GetTimeInState() > 0.0f)
        {
            const Sniper2_ClientEntity_Actor *pxClient = Sniper2_ClientEntity_Actor::FindEntity(GetParentSystem().GetOwnerGuid());
            const Sniper2_Inventory_System *pxInvSys = pxClient != NULL ? pxClient->GetInventorySystem() : NULL;
            const Sniper2_InventoryItem_Health *pxClientItem = pxInvSys != NULL ? static_cast<const Sniper2_InventoryItem_Health *>(pxInvSys->GetItem(GetItemBlueprintHash())) : NULL;
            if (pxClientItem == NULL || pxClientItem->IsUsing(true) || pxClientItem->GetDestinationState() != Sniper2_Inventory_Item::USING)
            {
                DecreaseQuantity(1);

                RequestNextUsingState();
            }
        }

        break;
    }


    case Sniper2_Inventory_Item::USING: {
        break;
    }

    case Sniper2_Inventory_Item::END_USING: {
        if (GetTimeInState() > 0.0f)
        {
            const Sniper2_ClientEntity_Actor *pxClient = Sniper2_ClientEntity_Actor::FindEntity(GetParentSystem().GetOwnerGuid());
            const Sniper2_Inventory_System *pxInvSys = pxClient != NULL ? pxClient->GetInventorySystem() : NULL;
            const Sniper2_InventoryItem_Health *pxClientItem = pxInvSys != NULL ? static_cast<const Sniper2_InventoryItem_Health *>(pxInvSys->GetItem(GetItemBlueprintHash())) : NULL;
            if (pxClientItem == NULL || !pxClientItem->IsUsing(false) || pxClientItem->GetDestinationState() != Sniper2_Inventory_Item::IDLING)
            {
                RequestNextIdlingState();
            }
        }

        break;
    }

    default: {
        ASURA_ASSERT(false, "Unexpected state found when updating server-state of Health.");
        break;
    }
    }
}
// match: 0x016B5920
bool Sniper2_InventoryItem_Health::GetCanUseUsageType(const unsigned int uUsageType, const unsigned int uTransitionType) const
{

    const Sniper2_Inventory_System &xParentSystem = GetParentSystem();

    const Sniper2_Inventory_Item *pxCurrentWeapon = xParentSystem.GetCurrentItem(0xD0CDC21C);
    if (pxCurrentWeapon != NULL && !pxCurrentWeapon->IsIdling(true))
    {
        return false;
    }

    return PARENT::GetCanUseUsageType(uUsageType, uTransitionType);
}
// match: 0x016B59C0
Asura_Animation *Sniper2_InventoryItem_Health::CreateAnimation()
{
    ASURA_ASSERT(GetParentSystem().IsClientSide(), "Should be client side");
    if (m_uSkinHash != 0)
    {
        ASURA_ASSERT(m_pxAnimation == NULL, "Already got an animation");
        m_pxAnimation = new Asura_Animation(m_uSkinHash);
        return m_pxAnimation;
    }
    else
    {
        return NULL;
    }
}
// match: 0x016B5B70
void Sniper2_InventoryItem_Health::DestroyAnimation()
{
    ASURA_ASSERT(GetParentSystem().IsClientSide(), "Should be client side");
    delete m_pxAnimation;
    m_pxAnimation = NULL;
}
// match: 0x016B5CA0
Asura_Animation *Sniper2_InventoryItem_Health::GetAnimation(bool bCreateIfNecessary)
{
    ASURA_ASSERT(GetParentSystem().IsClientSide(), "Should be client side");
    if (m_pxAnimation == NULL && bCreateIfNecessary)
    {
        m_pxAnimation = CreateAnimation();
    }
    return m_pxAnimation;
}
// match: 0x016B5DA0
const Asura_Animation *Sniper2_InventoryItem_Health::GetAnimation() const
{
    ASURA_ASSERT(GetParentSystem().IsClientSide(), "Should be client side");
    return m_pxAnimation;
}
// match: 0x016B5E60
void Sniper2_InventoryItem_Health::GetStaticDataFromBlueprint()
{
















}
