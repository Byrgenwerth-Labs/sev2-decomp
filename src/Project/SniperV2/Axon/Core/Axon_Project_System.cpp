#include "Core/Axon_Project_System.h"
#include "Core/Axon_Project_Move_Registry.h"
#include "Core/Axon_Sound_Registry.h"
#include "Core/Axon_System.h"
#include "Core/Axon_Brain.h"
#include "Knowledge/Axon_Knowledge.h"
#include "Knowledge/Axon_Knowledge_System.h"
#include "Knowledge/Sniper2_Knowledge.h"
#include "Behaviour/Axon_BehaviourParams.h"
#include "Core/BrainTypes/Axon_Project_Brain.h"
#include "Blueprint/Asura_Blueprint.h"
#include "Blueprint/Asura_Blueprint_System.h"
#include "Interface/Asura_CommandConsole.h"
#include "Entity/Asura_Entity_System.h"
#include "Core/Asura_Mempool.h"
#include "Core/Asura_Scheduler.h"
#include "Core/Asura_Timers.h"
#include "Core/Asura_HashedList.h"
#include "Entity/Asura_Entity.h"
#include "Entity/PhysicalObject/Sniper2_ServerEntity_PhysicalObject.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ServerEntity_Actor.h"
#include "Entity/PhysicalObject/Projectile/Sniper2_ServerProjectile_GenericProjectile.h"
#include "Entity/PhysicalObject/Turret/Sniper2_ServerEntity_Turret.h"
#include "Entity/PhysicalObject/Vehicle/Sniper2_ServerEntity_Vehicle.h"
#include "Entity/Intangible/Squad/Sniper2_ServerEntity_Squad_Infantry.h"
#include "Entity/Locations/Sniper2_ServerEntity_SoundMasker.h"
#include "Entity/Locations/OrientedNode/CoverpointNode/Sniper2_ServerNode_CoverpointNode.h"
#include "Actor/Sniper2_Actor_HUDHandler.h"
#include "Core/Sniper2_TacticalNavigation.h"
#include "Rendering/Asura_Font_System.h"
#include "Sound/Asura_Sound_Event_System.h"
#include "Collections/Asura_Collection_LinkedList.h"
#include "Collections/Deprecated/Asura_List.h"

// data: 0x01A31468
float dbg_fOverLoadTimeout = 3.0f;
// data: 0x01A3146C
float Axon_Project_System::s_fFootstepSoundRangeLow = 5.0f;
// data: 0x01A31470
float Axon_Project_System::s_fFootstepSoundRangeMed = 10.0f;
// data: 0x01A31474
float Axon_Project_System::s_fFootstepSoundRangeHigh = 20.0f;
// data: 0x01A31478
unsigned int Axon_Project_System::s_uRenderActorKnowledgeGuid = 999u;
// data: 0x01A3147C
float Axon_Project_System::s_fTimeSinceLastFullMaskSound = 60.0f;
// data: 0x01A31480
float Axon_Project_System::s_fFullMaskSoundTimeOut = 0.200000003f;
// data: 0x01A31484
float Axon_Project_System::s_fSoundTimeOutDiscrepancyForHUD = 0.100000001f;
// data: 0x01A31488
unsigned int Axon_Project_System::s_uNextUniqueSoundID = 1u;
// data: 0x01A314C4
template<> int Axon_Knowledge_System<Sniper2_Knowledge>::s_iMempoolPageSize = 128;
// data: 0x01E61D22
bool Axon_Project_System::s_bRenderCollisionAvoidance = false;
// data: 0x01E61D23
bool Axon_Project_System::s_bRenderAllVar = false;
// data: 0x01E61D24
bool Axon_Project_System::s_bRenderAnimationVar = false;

// data: 0x01E61D38
Asura_Scheduler Axon_Project_System::s_xCollisionUpdateScheduler;

























































// match: 0x01439F60
Axon_Project_Sound_Registry::Axon_Project_Sound_Registry()
    : m_xEntries(NULL)
{
}
// match: 0x0143A220
void Axon_Project_Sound_Registry::Initialise()
{

    m_pxEntryMempool = new Asura_ResizingMempool(Axon_Sound_Registry::s_iMempoolPageSize, 40u, __FILE__, __LINE__);
    ASURA_ASSERT(m_pxEntryMempool, "Axon_Project_Sound_Registry::Initialise - could not allocate entry mempool");
}
// match: 0x0143A350
void Axon_Project_Sound_Registry::Update()
{
    const float fTimeslice = Asura_Timers::GetGameTimeSlice();
    Asura_Iterator_List<Asura_Collection_LinkedList<Axon_Project_Sound_Registry::ProjectSoundEntry *>,Axon_Project_Sound_Registry::ProjectSoundEntry *,Asura_CollectionNode_DoublyLinkedList_Base<Axon_Project_Sound_Registry::ProjectSoundEntry *> > xIt = m_xEntries.BeginIteration();
    while (xIt.IsIterating()) {
        Axon_Project_Sound_Registry::ProjectSoundEntry *pxEntry = xIt.GetData();
        pxEntry->m_fLifeTime = pxEntry->m_fLifeTime - fTimeslice;
        if (0.0f > pxEntry->m_fLifeTime) {
            m_xEntries.Erase(xIt);
            m_pxEntryMempool->Deallocate(pxEntry);
        } else {
            xIt.Next();
        }
    }
}








// match: 0x0143A470
void Axon_Project_Sound_Registry::Shutdown()
{
    Clear();
    delete m_pxEntryMempool;
    m_pxEntryMempool = NULL;
}

// match: 0x0143A530
void Axon_Project_Sound_Registry::Clear()
{
    Asura_Iterator_List<Asura_Collection_LinkedList<Axon_Project_Sound_Registry::ProjectSoundEntry *>,Axon_Project_Sound_Registry::ProjectSoundEntry *,Asura_CollectionNode_DoublyLinkedList_Base<Axon_Project_Sound_Registry::ProjectSoundEntry *> > xIt = m_xEntries.BeginIteration();
    while (xIt.IsIterating()) {
        Axon_Project_Sound_Registry::ProjectSoundEntry *pxEntry = xIt.GetData();
        m_xEntries.Erase(xIt);
        m_pxEntryMempool->Deallocate(pxEntry);
    }
}









// match: 0x0143A610
void Axon_Project_Sound_Registry::RegisterProjectSound(const unsigned int uSourceGuid, const unsigned int uClassification, const Asura_Vector_3 &xPosition, const float fRange, const unsigned int uSoundType, const unsigned int uProjectData, const unsigned int uActualEntity)
{
    Axon_Project_Sound_Registry::ProjectSoundEntry *pxEntry;
    pxEntry = static_cast<Axon_Project_Sound_Registry::ProjectSoundEntry *>(m_pxEntryMempool->Allocate());
    if (pxEntry != NULL)
    {
        pxEntry->m_uSourceGuid = uSourceGuid;
        pxEntry->m_uClassification = uClassification;
        pxEntry->m_xPosition = xPosition;
        pxEntry->m_fRange = fRange;
        pxEntry->m_uSoundType = uSoundType;
        pxEntry->m_fLifeTime = Axon_Sound_Registry::s_fSoundDuration;
        pxEntry->m_uProjectData = uProjectData;
        pxEntry->m_uActualEntity = uActualEntity;

        m_xEntries.PushFront(pxEntry);
    } else {


        ASURA_ASSERT(false, "Axon_Project_Sound_Registry::RegisterSound - could not allocate memory");
    }
}





































// match: 0x0143A760
Axon_System *Axon_System::Project_CreateAxonSystem()
{
    return new Axon_Project_System;
}
// match: 0x0143AA30
void Axon_Project_System::InitialiseThis()
{
    Axon_System::InitialiseThis();
    Axon_Knowledge_System<Sniper2_Knowledge>::CreateStorage();
    Asura_Sound_Event_System::SetSoundRegistryFunction(Axon_Project_System::RegisterSound, true);
    Sniper2_ServerEntity_Squad_Infantry::InitialiseMempools();
    if (Asura_CommandConsole::CmdExists(L"AI.Actor.Render.All")) {
        Asura_CommandConsole::RemoveCmd(L"AI.Actor.Render.All");
        Asura_CommandConsole::AddVar(L"AI.Actor.Render.All", &Axon_Project_System::s_bRenderAllVar);
        Asura_CommandConsole::AddVar(L"AI.Actor.Render.Animation", &Axon_Project_System::s_bRenderAnimationVar);
        Asura_CommandConsole::AddVar(L"AI.System.RenderCollisionAvoidance", &Axon_Project_System::s_bRenderCollisionAvoidance);
    }
    Axon_Sound_Registry::SetSoundDuration(0.5f);
    InitFromBlueprints();
    Sniper2_ServerEntity_Vehicle::InitialisePassengerDismountShcemes();
}





















// match: 0x0143ABD0
void Axon_Project_System::PostLoadInitialiseThis()
{
    Axon_System::PostLoadInitialiseThis();
    Axon_Project_System::s_xCollisionUpdateScheduler.SetMaxPerFrameExecutionTime(0.000250000012f);
    Axon_System::GetBehaviourUpdateScheduler().SetMaxPerFrameExecutionTime(0.00150000001f);
    Axon_System::GetKnowledgeUpdateScheduler().SetMaxPerFrameExecutionTime(0.00150000001f);
    InitFromBlueprints();
}




// match: 0x0143AD50
void Axon_Project_System::InitFromBlueprints()
{
    Asura_Blueprint *pxLowCoverBlueprint;
    pxLowCoverBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(0x29B7D08B, 0x2B361DD2);
    Asura_Value xValue;
    Asura_Blueprint *pxHighCoverBlueprint;
    Asura_Blueprint *pxSoundMaskingBlueprint;
    if (pxLowCoverBlueprint != NULL) {
        if (pxLowCoverBlueprint->GetParameterValueByHashID(0x9D7F842D, xValue)) {
            uSNIPER2_COVER_LOW_POPOUT_LEFT = xValue.GetHashIDValue();
        }
        if (pxLowCoverBlueprint->GetParameterValueByHashID(0xB7FEF8EA, xValue)) {
            uSNIPER2_COVER_LOW_POPIN_LEFT = xValue.GetHashIDValue();
        }
        if (pxLowCoverBlueprint->GetParameterValueByHashID(0x12C762B6, xValue)) {
            uSNIPER2_COVER_LOW_POPOUT_RIGHT = xValue.GetHashIDValue();
        }
        if (pxLowCoverBlueprint->GetParameterValueByHashID(0x48368599, xValue)) {
            uSNIPER2_COVER_LOW_POPIN_RIGHT = xValue.GetHashIDValue();
        }
        if (pxLowCoverBlueprint->GetParameterValueByHashID(0x2A9F83E0, xValue)) {
            uSNIPER2_COVER_LOW_POPOUT_BEHIND = xValue.GetHashIDValue();
        }
        if (pxLowCoverBlueprint->GetParameterValueByHashID(0xA314BD5D, xValue)) {
            uSNIPER2_COVER_LOW_POPIN_BEHIND = xValue.GetHashIDValue();
        }
        if (pxLowCoverBlueprint->GetParameterValueByHashID(0x72386723, xValue)) {
            fSNIPER_LOW_COVER_LEFT_MOVE_AMOUNT_SIDE = xValue.GetFloatValue();
        }
        if (pxLowCoverBlueprint->GetParameterValueByHashID(0x72308EB3, xValue)) {
            fSNIPER_LOW_COVER_LEFT_MOVE_AMOUNT_BACK = xValue.GetFloatValue();
        }
        if (pxLowCoverBlueprint->GetParameterValueByHashID(0x834DC902, xValue)) {
            fSNIPER_LOW_COVER_RIGHT_MOVE_AMOUNT_SIDE = xValue.GetFloatValue();
        }
        if (pxLowCoverBlueprint->GetParameterValueByHashID(0x8345F092, xValue)) {
            fSNIPER_LOW_COVER_RIGHT_MOVE_AMOUNT_BACK = xValue.GetFloatValue();
        }
        if (pxLowCoverBlueprint->GetParameterValueByHashID(0x33721D66, xValue)) {
            fSNIPER_LOW_COVER_BEHIND_MOVE_AMOUNT_BACK = xValue.GetFloatValue();
        }
    }
    pxHighCoverBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(0x29B7D08B, 0x3B8BB2E4);
    if (pxHighCoverBlueprint != NULL) {
        if (pxHighCoverBlueprint->GetParameterValueByHashID(0xCF96DBBD, xValue)) {
            uSNIPER2_COVER_HIGH_POPOUT_LEFT = xValue.GetHashIDValue();
        }
        if (pxHighCoverBlueprint->GetParameterValueByHashID(0xA0D66F5A, xValue)) {
            uSNIPER2_COVER_HIGH_POPIN_LEFT = xValue.GetHashIDValue();
        }
        if (pxHighCoverBlueprint->GetParameterValueByHashID(0x239AFD26, xValue)) {
            uSNIPER2_COVER_HIGH_POPOUT_RIGHT = xValue.GetHashIDValue();
        }
        if (pxHighCoverBlueprint->GetParameterValueByHashID(0x7A4DDD29, xValue)) {
            uSNIPER2_COVER_HIGH_POPIN_RIGHT = xValue.GetHashIDValue();
        }
        if (pxHighCoverBlueprint->GetParameterValueByHashID(0x9C8F2593, xValue)) {
            fSNIPER_HIGH_COVER_LEFT_MOVE_AMOUNT_SIDE = xValue.GetFloatValue();
        }
        if (pxHighCoverBlueprint->GetParameterValueByHashID(0x9C874D23, xValue)) {
            fSNIPER_HIGH_COVER_LEFT_MOVE_AMOUNT_BACK = xValue.GetFloatValue();
        }
        if (pxHighCoverBlueprint->GetParameterValueByHashID(0xA3CED892, xValue)) {
            fSNIPER_HIGH_COVER_RIGHT_MOVE_AMOUNT_SIDE = xValue.GetFloatValue();
        }
        if (pxHighCoverBlueprint->GetParameterValueByHashID(0xA3C70022, xValue)) {
            fSNIPER_HIGH_COVER_RIGHT_MOVE_AMOUNT_BACK = xValue.GetFloatValue();
        }
    }
    pxSoundMaskingBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(3112u, 0x24F8D187);
    if (pxSoundMaskingBlueprint != NULL) {
        if (pxSoundMaskingBlueprint->GetParameterValueByHashID(0xCC1DA177, xValue)) {
            Axon_Project_System::s_fFullMaskSoundTimeOut = xValue.GetFloatValue();
        }
        if (pxSoundMaskingBlueprint->GetParameterValueByHashID(0x86C0482F, xValue)) {
            Axon_Project_System::s_fSoundTimeOutDiscrepancyForHUD = xValue.GetFloatValue();
        }
    }
    Axon_Project_System::UpdateCoverHeightValues();
}
// match: 0x0143B230
void Axon_Project_System::ShutdownThis()
{
    Axon_Knowledge_System<Sniper2_Knowledge>::DestroyStorage();
    Sniper2_ServerEntity_Squad_Infantry::ShutdownMempools();
    Axon_System::ShutdownThis();
    SniperV2_TacticalAStarSearch::Shutdown();
}





// match: 0x0143B2A0
void Axon_Project_System::UpdateThis()
{
    bool bIsRendering;
    bIsRendering = Asura_Entity_System::IsDebugRenderingCategory(0x4A170686);
    if (((Axon_Project_System::s_bRenderAllVar - 1) == 0) != bIsRendering) {
        Axon_System::ConsoleCmd_AIActorRenderAll(Axon_Project_System::s_bRenderAllVar == true, false, false);
    }
    Axon_System::UpdateThis();
    Axon_Project_System::s_xCollisionUpdateScheduler.Update();
    UpdateSoundMaskingTimer();
}









// match: 0x0143B360
void Axon_Project_System::UpdateCoverHeightValues()
{
    Asura_Blueprint *pxCoverHeightsBlueprint;
    float fHeight;
    pxCoverHeightsBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(3112u, 0x13D5F495);
    if (pxCoverHeightsBlueprint != NULL) {
        fHeight = 0.0f;
        fHeight = pxCoverHeightsBlueprint->GetParameterAsFloat(0xCFE2D0F3, Asura_ServerNode_Coverpoint::GetCharacterHeightForHighCover());
        Sniper2_ServerNode_Coverpoint::SetCharacterHeightHighCover(fHeight);
        fHeight = pxCoverHeightsBlueprint->GetParameterAsFloat(0xFDA5F2A5, Asura_ServerNode_Coverpoint::GetCharacterHeightForLowCover());
        Sniper2_ServerNode_Coverpoint::SetCharacterHeightLowCover(fHeight);
        fHeight = pxCoverHeightsBlueprint->GetParameterAsFloat(0x982DA51A, Asura_ServerNode_Coverpoint::GetEmergedCharacterHeightForLowCover());
        Sniper2_ServerNode_Coverpoint::SetEmergeCharacterHeightLowCover(fHeight);
    }
}

// match: 0x0143B530
void Axon_Project_System::UpdateSoundMaskingTimer()
{
    float fTimeSlice;
    fTimeSlice = Asura_Timers::GetGameTimeSlice() * Asura_Timers::GetGameTimeScale();
    if (Axon_Project_System::s_fFullMaskSoundTimeOut > Axon_Project_System::s_fTimeSinceLastFullMaskSound) {
        Axon_Project_System::s_fTimeSinceLastFullMaskSound = Axon_Project_System::s_fTimeSinceLastFullMaskSound + fTimeSlice;
    } else {
        if (Axon_Project_System::s_fTimeSinceLastFullMaskSound > Axon_Project_System::s_fFullMaskSoundTimeOut - Axon_Project_System::s_fSoundTimeOutDiscrepancyForHUD) {
            Sniper2_ServerEntity_Actor::AllowAllSounds(true);
        }
    }
    if (Axon_Project_System::s_fTimeSinceLastFullMaskSound > 60.0f) {
        Axon_Project_System::s_fTimeSinceLastFullMaskSound = 60.0f;
    }
}






// match: 0x0143B620
void Axon_Project_System::RenderScheduler()
{
    Axon_System::RenderScheduler();
    Asura_Vector_2 &xTextPosition = Axon_System::GetTextRenderPos();
    Asura_Font_System::Print(xTextPosition.x, xTextPosition.y, 1.0f, 0xFFFFFFFFu, 4098u, "Collision Scheduler:");
    xTextPosition.y = Asura_Font_System::GetFontHeight() + xTextPosition.y;
    Axon_Project_System::s_xCollisionUpdateScheduler.RenderDebugInfo(xTextPosition);
    xTextPosition.y = Asura_Font_System::GetFontHeight() + xTextPosition.y;
}




// match: 0x0143B6F0
void Axon_Project_System::ResetSchedulerStatistics()
{
    Axon_System::ResetSchedulerStatistics();
    Axon_Project_System::s_xCollisionUpdateScheduler.ResetUpdateStatistics();
}

// match: 0x0143B750
Axon_Sound_Registry *Axon_Project_System::CreateSoundRegistry()
{
    return new Axon_Project_Sound_Registry;
}
// match: 0x0143B800
Axon_Move_Registry *Axon_Project_System::CreateMoveRegistry()
{
    return new Axon_Project_Move_Registry;
}
// match: 0x0143B910
// stop: incomplete: Project_Create switch table
Axon_BehaviourParams *Axon_BehaviourParams::Project_Create(const unsigned int uParamType, const unsigned int uBehaviourType)
{
    return NULL;
}

































































// match: 0x0143CC70
// stop: incomplete: RegisterSound unrec
void Axon_Project_System::RegisterSound(const unsigned int uSourceGuid, const Asura_Vector_3 *pxPosition, const unsigned int uSoundType, const float fSoundRange)
{
    unsigned int uRelevantSourceGuid;
    unsigned int uActualEntity;
    Sniper2_ServerEntity_PhysicalObject *pxPhysicalObject;
    unsigned short usClassification;
    Sniper2_ServerEntity_Turret *pxTurret;
    Sniper2_ServerProjectile_GenericProjectile *pxProjectile;
    unsigned int uUniqueID;
    uRelevantSourceGuid = uSourceGuid;
    uActualEntity = uSourceGuid;
    pxPhysicalObject = Sniper2_ServerEntity_PhysicalObject::FindEntity(uSourceGuid);
    usClassification = 0;
    if (usClassification == 32792) {
        pxTurret = Sniper2_ServerEntity_Turret::FindEntity(uSourceGuid);
        if (pxTurret != NULL) {
            pxPhysicalObject = Sniper2_ServerEntity_PhysicalObject::FindEntity(pxTurret->GetOccupierGuid());
            if (pxPhysicalObject != NULL) {
                uRelevantSourceGuid = pxTurret->GetOccupierGuid();
            } else {
                return;
            }
        } else {
            return;
        }
    } else {
        if (usClassification == 32779) {
            pxProjectile = Sniper2_ServerProjectile_GenericProjectile::FindEntity(uSourceGuid);
            if (pxProjectile != NULL) {
                uRelevantSourceGuid = pxProjectile->GetOwnerGuid();
            }
        }
    }
    if (uSoundType == 0x10004) {
        Axon_Project_System::s_fTimeSinceLastFullMaskSound = 0.0f;
        Sniper2_ServerEntity_Actor::AllowAllSounds(false);
    }
    if (uSoundType != 1u) {
        if (uSoundType == 0x10000) {
            Sniper2_Actor_HUDHandler::AllowPulseOfCurrentNoise();
        }
        if (Axon_Project_System::s_fTimeSinceLastFullMaskSound > Axon_Project_System::s_fFullMaskSoundTimeOut && uSoundType != 0u) {
            Asura_Vector_3 xSoundPosition(pxPosition->x, pxPosition->y, pxPosition->z);
            if (!Sniper2_ServerEntity_SoundMasker::ShouldMaskSoundType(xSoundPosition, uSoundType)) {
                uUniqueID = 0u;
                if (uSoundType == 0x10002) {
                    uUniqueID = Axon_Project_System::GetNextUniqueSoundID();
                }
                Axon_Project_System::GetProjectSoundRegistry()->RegisterProjectSound(uRelevantSourceGuid, usClassification, xSoundPosition, fSoundRange, uSoundType, uUniqueID, uActualEntity);
            }
        }
    }
}




















































// match: 0x0143D240
Asura_Blackboard_System *Asura_Blackboard_System::Project_CreateBlackboardSystem()
{
    return new Asura_Blackboard_System;
}
