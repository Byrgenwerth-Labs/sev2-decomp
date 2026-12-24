#include "Sniper2_Behaviour_BTD_LockRescue.h"
#include "Behaviour/Sniper2_Behaviour_Types.h"
#include "Behaviour/Axon_BehaviourParams.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/BrainTypes/Axon_Project_Brain.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ServerEntity_Actor.h"
#include "Rendering/Asura_Font_System.h"
#include "Inventory/Items/Weapons/Sniper2_InventoryWeapon_RangedWeapon.h"

































// match: 0x014A8830
Sniper2_Behaviour_BTD_LockRescue::Sniper2_Behaviour_BTD_LockRescue(Axon_Brain &xBrain)
    : PARENT(SNIPER2_BEHAVIOUR_TYPE_BTD_LOCK_RESCUE, xBrain)
    , m_uActorToRescueGuid(999u)
{
}
// match: 0x014A8970
bool Sniper2_Behaviour_BTD_LockRescue::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{
    return (uBehaviourType == SNIPER2_BEHAVIOUR_TYPE_BTD_LOCK_RESCUE) ? true : PARENT::IsBaseOrDerivativeOf(uBehaviourType);
}
// match: 0x014A89F0
void Sniper2_Behaviour_BTD_LockRescue::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Sniper2_Behaviour_BTD_LockRescue::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    if (uVersion == 0) {
        xStream >> m_uActorToRescueGuid;
    }
}

// match: 0x014A8B40
void Sniper2_Behaviour_BTD_LockRescue::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);

    xStream << m_uActorToRescueGuid;
}
// match: 0x014A8BC0
bool Sniper2_Behaviour_BTD_LockRescue::Activate()
{
    if (!PARENT::Activate()) {
        SetInError(true);
        return false;
    }

    m_uActorToRescueGuid = GetProjectBrain().GetActorToRescueGuid();
    if (m_uActorToRescueGuid != 999u) {
        Sniper2_ServerEntity_Actor *pxActorToRescue = Sniper2_ServerEntity_Actor::FindEntity(m_uActorToRescueGuid);
        if (pxActorToRescue != NULL && !pxActorToRescue->IsDead()) {
            pxActorToRescue->SetIsBeingRescued(true);
            GetProjectBrain().TestAndSetRescuePositionAsLeftOrRight();
            GetProjectBrain().SetResuscitateOnTheSpotUsingProbability();
        } else {
            SetFinished(true);
            SetInError(true);
            return false;
        }
    } else {
        SetFinished(true);
        SetInError(true);
        return false;
    }

    if (!GetChild()) {
        SetFinished(true);
        SetInError(true);
        return true;
    } else {
        if (GetChild()->Activate()) {
            SetFinished(GetChild()->IsFinished());
            SetInError(GetChild()->IsFinished());
            return true;
        } else {
            SetFinished(true);
            SetInError(true);
            return false;
        }
    }
}













// match: 0x014A8DF0
void Sniper2_Behaviour_BTD_LockRescue::Deactivate()
{
    GetProjectBrain().SetActorToRescueGuid(999u);
    Sniper2_ServerEntity_Actor *pxActorToRescue = Sniper2_ServerEntity_Actor::FindEntity(m_uActorToRescueGuid);
    if (pxActorToRescue != NULL) {
        if (pxActorToRescue->IsBeingRescued()) {
            pxActorToRescue->SetIsBeingRescued(false);
            pxActorToRescue->ZeroIncapacitatedTimer();
        }
    }
    PARENT::Deactivate();
}



// match: 0x014A8F40
void Sniper2_Behaviour_BTD_LockRescue::RenderDebugInfo(Asura_Vector_2 &xTextPos)
{
    Axon_Behaviour::RenderDebugInfo(xTextPos);
    Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 4098, "D: %s (%d)", GetParams().GetName(), m_uActorToRescueGuid);
    xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
}













// match: 0x014A9040
void Sniper2_Behaviour_BTD_LockRescue::Update(const float fTimeslice)
{
    PARENT::Update(fTimeslice);
    if (IsFinished()) {
        return;
    }

    if (GetChild()->IsFinished()) {
        SetInError(GetChild()->IsInError());
        SetFinished(true);
    } else {

        bool bShouldFinish = false;
        bool bIsInError = false;
        Sniper2_ServerEntity_Actor *pxActorToRescue = Sniper2_ServerEntity_Actor::FindEntity(m_uActorToRescueGuid);

        if (pxActorToRescue == NULL || m_uActorToRescueGuid != GetProjectBrain().GetActorToRescueGuid()) {
            bShouldFinish = true;
            bIsInError = true;
        }

        if (pxActorToRescue != NULL && pxActorToRescue->IsDead()) {
            bShouldFinish = true;
        }

        if (bShouldFinish) {
            if (GetChild()->DoCanBeTerminated()) {
                SetInError(bIsInError);
                SetFinished(true);
            }
        }
    }
}








// match: 0x014A91D0
Axon_Project_Brain &Sniper2_Behaviour_BTD_LockRescue::GetProjectBrain()
{
    return static_cast<Axon_Project_Brain &>(GetBrain());
}
