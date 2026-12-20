#include "Behaviour/BehaviourTypes/BT/Actions/Sniper2_Behaviour_BTA_ReloadWeapon.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/BrainTypes/Axon_Project_Brain.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ServerEntity_Actor.h"
#include "Inventory/Items/Weapons/Sniper2_InventoryWeapon_RangedWeapon.h"
#include "Rendering/Asura_Font_System.h"

// data: 0x01A323A0
static const char *s_aszStateStrings[4] = {
    "UNSET",
    "RELOAD",
    "RELOADING",
    "RELOADED"
};
































// match: 0x01492A00
Sniper2_Behaviour_BTA_ReloadWeapon::Sniper2_Behaviour_BTA_ReloadWeapon(Axon_Brain &xBrain)
    : Axon_Behaviour_BTA_Base(1003u, xBrain), m_eUpdateState(RELOAD), m_bReloaded(false)
{
}

// match: 0x01492B40
bool Sniper2_Behaviour_BTA_ReloadWeapon::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{
    return (uBehaviourType == 1003u) ? true : PARENT::IsBaseOrDerivativeOf(uBehaviourType);
}
// match: 0x01492BC0
void Sniper2_Behaviour_BTA_ReloadWeapon::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION)
    {
        ASURA_ASSERTF(false, "Sniper2_Behaviour_BTA_ReloadWeapon::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);
}
// match: 0x01492CF0
void Sniper2_Behaviour_BTA_ReloadWeapon::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    PARENT::WriteToChunkStream(xStream);
}

// match: 0x01492D60
bool Sniper2_Behaviour_BTA_ReloadWeapon::Activate()
{
    bool bOk = PARENT::Activate();
    m_eUpdateState = RELOAD;

    if (bOk)
    {
        const Sniper2_InventoryWeapon_RangedWeapon *pxCurrentWeapon = GetProjectBrain().GetActor().GetCurrentWeapon();
        if (pxCurrentWeapon == NULL)
        {
            bOk = false;
            m_bReloaded = true;
        }
        else if (pxCurrentWeapon->IsFull())
        {
            bOk = true;
            m_bReloaded = true;
            SetFinished(true);
        }
        else
        {
            m_bReloaded = false;
        }
    }

    return bOk;
}


// match: 0x01492E80
bool Sniper2_Behaviour_BTA_ReloadWeapon::CanTerminate() const
{
    return m_bReloaded || GetProjectBrain().IsReactingToGrenade();
}
// match: 0x01492F20
void Sniper2_Behaviour_BTA_ReloadWeapon::PerFrameUpdate(const float fTimeslice)
{
    const Sniper2_InventoryWeapon_RangedWeapon *pxCurrentWeapon = GetProjectBrain().GetActor().GetCurrentWeapon();
    if (pxCurrentWeapon == NULL)
    {
        m_eUpdateState = UNSET;
    }

    switch (m_eUpdateState)
    {
    case RELOAD:
        RequestReload();
        GetProjectBrain().GetActor().PlayDialogue(Sniper2_ServerEntity_Actor::DIALOGUE_TYPE_OTHER_RELOAD);
        break;
    case RELOADING:
        if (pxCurrentWeapon != NULL && pxCurrentWeapon->IsIdling(true))
        {
            m_eUpdateState = RELOADED;
            m_bReloaded = true;
        }
        break;
    case RELOADED:
        SetFinished(true);
        SetInError(false);
        break;
    default:
        m_bReloaded = true;
        SetFinished(true);
        SetInError(true);
        break;
    }

    PARENT::PerFrameUpdate(fTimeslice);
}














// match: 0x014930A0
void Sniper2_Behaviour_BTA_ReloadWeapon::RequestReload()
{
    Sniper2_InventoryWeapon_RangedWeapon *pxCurrentWeapon = GetProjectBrain().GetActor().GetCurrentWeapon();
    if (pxCurrentWeapon != NULL && pxCurrentWeapon->IsIdling(true))
    {
        pxCurrentWeapon->RequestBeginUsage(1u, 0u);
        m_eUpdateState = RELOADING;
    }
}

// match: 0x01493160
Axon_Project_Brain &Sniper2_Behaviour_BTA_ReloadWeapon::GetProjectBrain()
{
    return static_cast<Axon_Project_Brain &>(GetBrain());
}
// match: 0x014931B0
const Axon_Project_Brain &Sniper2_Behaviour_BTA_ReloadWeapon::GetProjectBrain() const
{
    return static_cast<const Axon_Project_Brain &>(GetBrain());
}











// match: 0x01493200
void Sniper2_Behaviour_BTA_ReloadWeapon::RenderDebugInfo(Asura_Vector_2 &xTextPos)
{
    PARENT::RenderDebugInfo(xTextPos);
    Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 4098u, "A: Reload weapon state: %s ", s_aszStateStrings[m_eUpdateState]);
    xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
}
