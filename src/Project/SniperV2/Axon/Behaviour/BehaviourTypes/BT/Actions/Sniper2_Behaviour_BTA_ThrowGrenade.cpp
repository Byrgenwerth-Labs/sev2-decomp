#include "Sniper2_Behaviour_BTA_ThrowGrenade.h"
#include "Behaviour/Axon_BehaviourParams.h"
#include "Behaviour/Sniper2_Behaviour_Types.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/BrainTypes/Axon_Project_Brain.h"
#include "Debugging/Asura_Assert.h"
#include "Entity/Intangible/Squad/Sniper2_ServerEntity_Squad_Infantry.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ServerEntity_Actor.h"
#include "Inventory/Sniper2_Inventory_System.h"
#include "Inventory/Sniper2_Inventory_Item.h"
#include "Inventory/Items/Weapons/Sniper2_InventoryWeapon_RangedWeapon.h"
#include "Rendering/Asura_Font_System.h"
#include "Inventory/Items/Sniper2_InventoryItem_Projectile.h"


// data: 0x01A326A0
static float dbg_fTime = 2.5f;


































// match: 0x014990D0
Sniper2_Behaviour_BTA_ThrowGrenade::Sniper2_Behaviour_BTA_ThrowGrenade(Axon_Brain &xBrain)
    : PARENT(SNIPER2_BEHAVIOUR_TYPE_BTA_THROWGRENADE, xBrain), m_pxGrenade(NULL), m_bCanTerminate(true), m_bGrenadeThrowRequested(false), m_fTimer(0.0f), m_bTimerSet(false)
{

}
// match: 0x01499240
bool Sniper2_Behaviour_BTA_ThrowGrenade::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{
    return (uBehaviourType == SNIPER2_BEHAVIOUR_TYPE_BTA_THROWGRENADE) ? true : PARENT::IsBaseOrDerivativeOf(uBehaviourType);
}

// match: 0x014992C0
void Sniper2_Behaviour_BTA_ThrowGrenade::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Sniper2_Behaviour_BTA_ThrowGrenade::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);
}

// match: 0x014993F0
void Sniper2_Behaviour_BTA_ThrowGrenade::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);

}
// match: 0x01499460
bool Sniper2_Behaviour_BTA_ThrowGrenade::Activate()
{
    bool bOk = Axon_Behaviour::Activate();

    m_bCanTerminate = true;

    m_bGrenadeThrowRequested = false;
    m_fTimer = 0.0f;
    m_bTimerSet = false;

    if (bOk) {

        bOk = false;
        Sniper2_Inventory_System *pxInventorySystem;
        pxInventorySystem = GetProjectBrain().GetActor().GetInventorySystem();
        if (pxInventorySystem != NULL) {
            Sniper2_InventoryWeapon_RangedWeapon *pxCurrentWeapon;
            pxCurrentWeapon = static_cast<Sniper2_InventoryWeapon_RangedWeapon *>(pxInventorySystem->GetCurrentItem(0xD0CDC21C));

            if (pxCurrentWeapon != NULL && pxCurrentWeapon->IsIdling(true)) {

                if (UpdatePointers()) {


                    if (GetCurrentGrenadeCount() > 0) {
                        Sniper2_ServerEntity_Squad_Infantry *pxSquad;
                        bOk = m_pxGrenade->RequestBeginUsage(1u, 0u);





                        pxSquad = GetProjectBrain().GetSquad();
                        if (pxSquad != NULL) {

                            pxSquad->ResetGrenadeThrowTimer();
                        }

                        m_bCanTerminate = false;
                    }
                }
            }
        }
    }





    if (!bOk) {

        SetFinished(true);
        SetInError(true);
    }

    return bOk;
}
// match: 0x01499600
bool Sniper2_Behaviour_BTA_ThrowGrenade::CanTerminate() const
{
    return m_bCanTerminate || GetProjectBrain().IsReactingToGrenade();
}


// match: 0x014996A0
void Sniper2_Behaviour_BTA_ThrowGrenade::PerFrameUpdate(const float fTimeslice)
{
    if (!UpdatePointers()) {

        SetFinished(true);
        SetInError(true);
    }
    else {

        if (!m_bCanTerminate) {

            if (m_pxGrenade->IsUsing(true) && !m_bGrenadeThrowRequested) {


                m_pxGrenade->RequestEndUsage(false, 1u);
                m_bGrenadeThrowRequested = true;
            }

            if (m_pxGrenade->IsIdling(true) && m_bGrenadeThrowRequested && !m_bTimerSet) {

                m_bTimerSet = true;
                m_fTimer = dbg_fTime;
            }

            if (m_fTimer > 0.0f) {

                m_fTimer -= fTimeslice;
            }
        }

        if (0.0f >= m_fTimer && m_bGrenadeThrowRequested && m_bTimerSet) {

            m_bCanTerminate = true;
            SetFinished(true);
            SetInError(false);
        }
    }

    Axon_Behaviour::PerFrameUpdate(fTimeslice);
}
// match: 0x014998E0
unsigned int Sniper2_Behaviour_BTA_ThrowGrenade::GetCurrentGrenadeCount()
{
    if (m_pxGrenade != NULL) {

        return m_pxGrenade->GetCurrentQuantity();
    }

    return 0u;
}
// match: 0x01499960
bool Sniper2_Behaviour_BTA_ThrowGrenade::UpdatePointers()
{
    Sniper2_Inventory_System *pxInventorySystem = GetProjectBrain().GetActor().GetInventorySystem();
    if (pxInventorySystem != NULL) {




        m_pxGrenade = static_cast<Sniper2_InventoryItem_Projectile *>(pxInventorySystem->GetItemByType(0x317B13, SNIPER2_INVENTORYITEMTYPE_PROJECTILE));
    }
    else {

        m_pxGrenade = NULL;
    }

    if (m_pxGrenade == NULL) {


        return false;
    }

    return true;
}
// match: 0x01499A30
Axon_Project_Brain &Sniper2_Behaviour_BTA_ThrowGrenade::GetProjectBrain()
{
    return static_cast<Axon_Project_Brain &>(GetBrain());
}
// match: 0x01499A80
const Axon_Project_Brain &Sniper2_Behaviour_BTA_ThrowGrenade::GetProjectBrain() const
{
    return static_cast<const Axon_Project_Brain &>(GetBrain());
}


// match: 0x01499AD0
void Sniper2_Behaviour_BTA_ThrowGrenade::RenderDebugInfo(Asura_Vector_2 &xTextPos)
{
    Axon_Behaviour::RenderDebugInfo(xTextPos);










    Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 4098u, "A: %s", GetParams().GetName());

    xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
}
