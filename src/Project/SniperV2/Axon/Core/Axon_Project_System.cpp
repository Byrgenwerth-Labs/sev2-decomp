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
#include "Knowledge/SenseTypes/Sniper2_Sense_Hearing.h"
#include "Entity/Sniper2_Entity_Classification.h"
#include "Inventory/Items/Weapons/Sniper2_InventoryWeapon_RangedWeapon.h"
#include "Behaviour/Sniper2_BehaviourParam_Types.h"
#include "Behaviour/BehaviourParamsTypes/BT/Actions/Sniper2_BehaviourParams_BTA_FireWeapon.h"
#include "Behaviour/BehaviourParamsTypes/BT/Actions/Sniper2_BehaviourParams_BTA_ReloadWeapon.h"
#include "Behaviour/BehaviourParamsTypes/BT/Actions/Sniper2_BehaviourParams_BTA_ChangeWeapon.h"
#include "Behaviour/BehaviourParamsTypes/BT/Actions/Sniper2_BehaviourParams_BTA_CreateTacticalRoute.h"
#include "Behaviour/BehaviourParamsTypes/BT/Actions/Sniper2_BehaviourParams_BTA_IncrementTacticalRouteIndex.h"
#include "Behaviour/BehaviourParamsTypes/BT/Actions/Sniper2_BehaviourParams_BTA_SetKnowledgeState.h"
#include "Behaviour/BehaviourParamsTypes/BT/Actions/Sniper2_BehaviourParams_BTA_ThrowGrenade.h"
#include "Behaviour/BehaviourParamsTypes/BT/Actions/Sniper2_BehaviourParams_BTA_FindPositionBehindNode.h"
#include "Behaviour/BehaviourParamsTypes/BT/Actions/Sniper2_BehaviourParams_BTA_SelectEmergePoint.h"
#include "Behaviour/BehaviourParamsTypes/BT/Actions/Sniper2_BehaviourParams_BTA_GetSquadTargetingData.h"
#include "Behaviour/BehaviourParamsTypes/BT/Actions/Sniper2_BehaviourParams_BTA_MountTurret.h"
#include "Behaviour/BehaviourParamsTypes/BT/Actions/Sniper2_BehaviourParams_BTA_DismountTurret.h"
#include "Behaviour/BehaviourParamsTypes/BT/Actions/Vehicle/Sniper2_BehaviourParams_BTA_VehicleMovement.h"
#include "Behaviour/BehaviourParamsTypes/BT/Actions/Sniper2_BehaviourParams_BTA_PickupIncapacitatedAI.h"
#include "Behaviour/BehaviourParamsTypes/BT/Actions/Sniper2_BehaviourParams_BTA_DropIncapacitatedAI.h"
#include "Behaviour/BehaviourParamsTypes/BT/Actions/Sniper2_BehaviourParams_BTA_ResuscitateIncapacitatedAI.h"
#include "Behaviour/BehaviourParamsTypes/BT/Actions/Vehicle/Sniper2_BehaviourParams_BTA_TankTurret.h"
#include "Behaviour/BehaviourParamsTypes/BT/Actions/Sniper2_BehaviourParams_BTA_PlayerPostGS2.h"
#include "Behaviour/BehaviourParamsTypes/BT/Actions/Vehicle/Sniper2_BehaviourParams_BTA_TankMachineGun.h"
#include "Behaviour/BehaviourParamsTypes/BT/Actions/Sniper2_BehaviourParams_BTA_SetAtSniperPoint.h"
#include "Behaviour/BehaviourParamsTypes/BT/Actions/Sniper2_BehaviourParams_BTA_LeaveSniperPoint.h"
#include "Behaviour/BehaviourParamsTypes/BT/Actions/Sniper2_BehaviourParams_BTA_PassiveSniping.h"
#include "Behaviour/BehaviourParamsTypes/BT/Actions/Sniper2_BehaviourParams_BTA_AlertSniping.h"
#include "Behaviour/BehaviourParamsTypes/BT/Actions/Sniper2_BehaviourParams_BTA_PlayDialogue.h"
#include "Behaviour/BehaviourParamsTypes/BT/Actions/Sniper2_BehaviourParams_BTA_Strafe.h"
#include "Behaviour/BehaviourParamsTypes/BT/Actions/Sniper2_BehaviourParams_BTA_ReactToGrenade.h"
#include "Behaviour/BehaviourParamsTypes/BT/Actions/Sniper2_BehaviourParams_BTA_SetFidgetOverride.h"
#include "Behaviour/BehaviourParamsTypes/BT/Actions/Vehicle/Sniper2_BehaviourParams_BTA_CarTurret.h"
#include "Behaviour/BehaviourParamsTypes/BT/Actions/Sniper2_BehaviourParams_BTA_ActiveAvoidance.h"
#include "Behaviour/BehaviourParamsTypes/BT/Actions/Sniper2_BehaviourParams_BTA_StopMove.h"
#include "Behaviour/BehaviourParamsTypes/BT/Actions/Sniper2_BehaviourParams_BTA_PlayMove.h"
#include "Behaviour/BehaviourParamsTypes/BT/Decorators/Sniper2_BehaviourParams_BTD_LockRescue.h"
#include "Behaviour/BehaviourParamsTypes/BT/Decorators/Sniper2_BehaviourParams_BTD_Attach.h"
#include "Behaviour/BehaviourParamsTypes/BT/Decorators/Sniper2_BehaviourParams_BTD_ModifyTraversal.h"
#include "Behaviour/BehaviourParamsTypes/BT/Decorators/Sniper2_BehaviourParams_BTD_SetFidgetOverride.h"
#include "Behaviour/BehaviourParamsTypes/BT/Conditions/Sniper2_BehaviourParams_BTC_LOSCheck.h"
#include "Behaviour/BehaviourParamsTypes/BT/Conditions/Sniper2_BehaviourParams_BTC_ShouldUseTacticalNode.h"
#include "Behaviour/BehaviourParamsTypes/BT/Conditions/Sniper2_BehaviourParams_BTC_IsAtEmergePoint.h"
#include "Behaviour/BehaviourParamsTypes/BT/Conditions/Sniper2_BehaviourParams_BTC_CanHear.h"
#include "Behaviour/BehaviourParamsTypes/BT/Conditions/Sniper2_BehaviourParams_BTC_CanChoosePosition.h"
#include "Behaviour/BehaviourParamsTypes/BT/Managers/Sniper2_BehaviourParams_BTM_Cover.h"
// data: 0x01A3146C
float Axon_Project_System::s_fFootstepSoundRangeLow = 5.0f;
// data: 0x01A31470
float Axon_Project_System::s_fFootstepSoundRangeMed = 10.0f;
// data: 0x01A31474
float Axon_Project_System::s_fFootstepSoundRangeHigh = 20.0f;
// data: 0x01A31478
unsigned int Axon_Project_System::s_uRenderActorKnowledgeGuid = 999;
// data: 0x01A3147C
float Axon_Project_System::s_fTimeSinceLastFullMaskSound = 60.0f;
// data: 0x01A31480
float Axon_Project_System::s_fFullMaskSoundTimeOut = 0.2f;
// data: 0x01A31484
float Axon_Project_System::s_fSoundTimeOutDiscrepancyForHUD = 0.1f;
// data: 0x01A31488
unsigned int Axon_Project_System::s_uNextUniqueSoundID = 1;
// data: 0x01A314C4
template<> int Axon_Knowledge_System<Sniper2_Knowledge>::s_iMempoolPageSize = 128;
// data: 0x01E61D22
bool Axon_Project_System::s_bRenderCollisionAvoidance = false;
// data: 0x01E61D23
bool Axon_Project_System::s_bRenderAllVar = false;
// data: 0x01E61D24
bool Axon_Project_System::s_bRenderAnimationVar = false;


















// match: 0x01439F60
Axon_Project_Sound_Registry::Axon_Project_Sound_Registry()
    : m_xEntries(NULL)
{
}
// match: 0x0143A220
void Axon_Project_Sound_Registry::Initialise()
{

    m_pxEntryMempool = new Asura_ResizingMempool(s_iMempoolPageSize, sizeof(ProjectSoundEntry), __FILE__, __LINE__);
    ASURA_ASSERT(m_pxEntryMempool, "Axon_Project_Sound_Registry::Initialise - could not allocate entry mempool");
}
// match: 0x0143A350
void Axon_Project_Sound_Registry::Update()
{


    const float fTimeslice = Asura_Timers::GetGameTimeSlice();

    EntryCollection::Iterator xIt = m_xEntries.BeginIteration();
    while (xIt.IsIterating()) {

        ProjectSoundEntry *pxEntry = xIt.GetData();

        pxEntry->m_fLifeTime -= fTimeslice;
        if (pxEntry->m_fLifeTime < 0.0f) {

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

    EntryCollection::Iterator xIt = m_xEntries.BeginIteration();
    while (xIt.IsIterating()) {

        ProjectSoundEntry *pxEntry = xIt.GetData();

        m_xEntries.Erase(xIt);
        m_pxEntryMempool->Deallocate(pxEntry);
    }
}






// match: 0x0143A610
void Axon_Project_Sound_Registry::RegisterProjectSound(const unsigned int uSourceGuid, const unsigned int uClassification, const Asura_Vector_3 &xPosition, const float fRange, const unsigned int uSoundType, const unsigned int uProjectData, const unsigned int uActualEntity)
{

    ProjectSoundEntry *pxEntry = static_cast<ProjectSoundEntry *>(m_pxEntryMempool->Allocate());
    if (pxEntry != NULL) {

        pxEntry->m_uSourceGuid = uSourceGuid;
        pxEntry->m_uClassification = uClassification;
        pxEntry->m_xPosition = xPosition;
        pxEntry->m_fRange = fRange;
        pxEntry->m_uSoundType = uSoundType;
        pxEntry->m_fLifeTime = s_fSoundDuration;
        pxEntry->m_uProjectData = uProjectData;
        pxEntry->m_uActualEntity = uActualEntity;

        m_xEntries.PushFront(pxEntry);

    } else {

        ASURA_ASSERT(false, "Axon_Project_Sound_Registry::RegisterSound - could not allocate memory");
    }
}


































// data: 0x01E61D38
Asura_Scheduler Axon_Project_System::s_xCollisionUpdateScheduler;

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
    Asura_Sound_Event_System::SetSoundRegistryFunction(RegisterSound, true);



    Sniper2_ServerEntity_Squad_Infantry::InitialiseMempools();











    if (Asura_CommandConsole::CmdExists(L"AI.Actor.Render.All")) {

        Asura_CommandConsole::RemoveCmd(L"AI.Actor.Render.All");
        Asura_CommandConsole::AddVar(L"AI.Actor.Render.All", &s_bRenderAllVar);
        Asura_CommandConsole::AddVar(L"AI.Actor.Render.Animation", &s_bRenderAnimationVar);
        Asura_CommandConsole::AddVar(L"AI.System.RenderCollisionAvoidance", &s_bRenderCollisionAvoidance);
    }



    Axon_Sound_Registry::SetSoundDuration(0.5f);

    InitFromBlueprints();

    Sniper2_ServerEntity_Vehicle::InitialisePassengerDismountShcemes();
}
// match: 0x0143ABD0
void Axon_Project_System::PostLoadInitialiseThis()
{
    Axon_System::PostLoadInitialiseThis();


    s_xCollisionUpdateScheduler.SetMaxPerFrameExecutionTime(0.00025f);
    GetBehaviourUpdateScheduler().SetMaxPerFrameExecutionTime(0.0015f);
    GetKnowledgeUpdateScheduler().SetMaxPerFrameExecutionTime(0.0015f);

    InitFromBlueprints();
}
// match: 0x0143AD50
void Axon_Project_System::InitFromBlueprints()

{
    Asura_Blueprint *pxLowCoverBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(0x29B7D08B, 0x2B361DD2);

    Asura_Value xValue;

    if (pxLowCoverBlueprint != NULL) {

        if (pxLowCoverBlueprint->GetParameterValueByHashID(0x9D7F842D, xValue))
            uSNIPER2_COVER_LOW_POPOUT_LEFT = xValue.GetHashIDValue();
        if (pxLowCoverBlueprint->GetParameterValueByHashID(0xB7FEF8EA, xValue))
            uSNIPER2_COVER_LOW_POPIN_LEFT = xValue.GetHashIDValue();
        if (pxLowCoverBlueprint->GetParameterValueByHashID(0x12C762B6, xValue))
            uSNIPER2_COVER_LOW_POPOUT_RIGHT = xValue.GetHashIDValue();
        if (pxLowCoverBlueprint->GetParameterValueByHashID(0x48368599, xValue))
            uSNIPER2_COVER_LOW_POPIN_RIGHT = xValue.GetHashIDValue();
        if (pxLowCoverBlueprint->GetParameterValueByHashID(0x2A9F83E0, xValue))
            uSNIPER2_COVER_LOW_POPOUT_BEHIND = xValue.GetHashIDValue();
        if (pxLowCoverBlueprint->GetParameterValueByHashID(0xA314BD5D, xValue))
            uSNIPER2_COVER_LOW_POPIN_BEHIND = xValue.GetHashIDValue();

        if (pxLowCoverBlueprint->GetParameterValueByHashID(0x72386723, xValue))
            fSNIPER_LOW_COVER_LEFT_MOVE_AMOUNT_SIDE = xValue.GetFloatValue();
        if (pxLowCoverBlueprint->GetParameterValueByHashID(0x72308EB3, xValue))
            fSNIPER_LOW_COVER_LEFT_MOVE_AMOUNT_BACK = xValue.GetFloatValue();
        if (pxLowCoverBlueprint->GetParameterValueByHashID(0x834DC902, xValue))
            fSNIPER_LOW_COVER_RIGHT_MOVE_AMOUNT_SIDE = xValue.GetFloatValue();
        if (pxLowCoverBlueprint->GetParameterValueByHashID(0x8345F092, xValue))
            fSNIPER_LOW_COVER_RIGHT_MOVE_AMOUNT_BACK = xValue.GetFloatValue();
        if (pxLowCoverBlueprint->GetParameterValueByHashID(0x33721D66, xValue))
            fSNIPER_LOW_COVER_BEHIND_MOVE_AMOUNT_BACK = xValue.GetFloatValue();
    }

    Asura_Blueprint *pxHighCoverBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(0x29B7D08B, 0x3B8BB2E4);

    if (pxHighCoverBlueprint != NULL) {

        if (pxHighCoverBlueprint->GetParameterValueByHashID(0xCF96DBBD, xValue))
            uSNIPER2_COVER_HIGH_POPOUT_LEFT = xValue.GetHashIDValue();
        if (pxHighCoverBlueprint->GetParameterValueByHashID(0xA0D66F5A, xValue))
            uSNIPER2_COVER_HIGH_POPIN_LEFT = xValue.GetHashIDValue();
        if (pxHighCoverBlueprint->GetParameterValueByHashID(0x239AFD26, xValue))
            uSNIPER2_COVER_HIGH_POPOUT_RIGHT = xValue.GetHashIDValue();
        if (pxHighCoverBlueprint->GetParameterValueByHashID(0x7A4DDD29, xValue))
            uSNIPER2_COVER_HIGH_POPIN_RIGHT = xValue.GetHashIDValue();

        if (pxHighCoverBlueprint->GetParameterValueByHashID(0x9C8F2593, xValue))
            fSNIPER_HIGH_COVER_LEFT_MOVE_AMOUNT_SIDE = xValue.GetFloatValue();
        if (pxHighCoverBlueprint->GetParameterValueByHashID(0x9C874D23, xValue))
            fSNIPER_HIGH_COVER_LEFT_MOVE_AMOUNT_BACK = xValue.GetFloatValue();
        if (pxHighCoverBlueprint->GetParameterValueByHashID(0xA3CED892, xValue))
            fSNIPER_HIGH_COVER_RIGHT_MOVE_AMOUNT_SIDE = xValue.GetFloatValue();
        if (pxHighCoverBlueprint->GetParameterValueByHashID(0xA3C70022, xValue))
            fSNIPER_HIGH_COVER_RIGHT_MOVE_AMOUNT_BACK = xValue.GetFloatValue();
    }

    Asura_Blueprint *pxSoundMaskingBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(3112u, 0x24F8D187);

    if (pxSoundMaskingBlueprint != NULL) {

        if (pxSoundMaskingBlueprint->GetParameterValueByHashID(0xCC1DA177, xValue)) {

            s_fFullMaskSoundTimeOut = xValue.GetFloatValue();
        }

        if (pxSoundMaskingBlueprint->GetParameterValueByHashID(0x86C0482F, xValue)) {

            s_fSoundTimeOutDiscrepancyForHUD = xValue.GetFloatValue();
        }
    }

    UpdateCoverHeightValues();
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


    bool bIsRendering = Asura_Entity_System::IsDebugRenderingCategory(0x4A170686);
    if ((s_bRenderAllVar == true) != bIsRendering) {

        ConsoleCmd_AIActorRenderAll(s_bRenderAllVar == true, false, false);
    }



    Axon_System::UpdateThis();



    s_xCollisionUpdateScheduler.Update();

    UpdateSoundMaskingTimer();
}
// match: 0x0143B360
void Axon_Project_System::UpdateCoverHeightValues()
{

    Asura_Blueprint *pxCoverHeightsBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(3112u, 0x13D5F495);

    if (pxCoverHeightsBlueprint != NULL) {

        float fHeight = 0.0f;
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
    float fTimeSlice = Asura_Timers::GetGameTimeSlice() * Asura_Timers::GetGameTimeScale();

    if (s_fTimeSinceLastFullMaskSound < s_fFullMaskSoundTimeOut) {

        s_fTimeSinceLastFullMaskSound += fTimeSlice;
    }

    else if (s_fTimeSinceLastFullMaskSound > s_fFullMaskSoundTimeOut - s_fSoundTimeOutDiscrepancyForHUD) {

        Sniper2_ServerEntity_Actor::AllowAllSounds(true);
    }

    if (s_fTimeSinceLastFullMaskSound > 60.0f) {

        s_fTimeSinceLastFullMaskSound = 60.0f;
    }
}


// match: 0x0143B620
void Axon_Project_System::RenderScheduler()
{
    Axon_System::RenderScheduler();

    Asura_Vector_2 &xTextPosition = GetTextRenderPos();

    Asura_Font_System::Print(xTextPosition.x, xTextPosition.y, 1.0f, 0xFFFFFFFF, 4098u, "Collision Scheduler:");
    xTextPosition.y += Asura_Font_System::GetFontHeight();
    s_xCollisionUpdateScheduler.RenderDebugInfo(xTextPosition);
    xTextPosition.y += Asura_Font_System::GetFontHeight();
}


// match: 0x0143B6F0
void Axon_Project_System::ResetSchedulerStatistics()
{
    Axon_System::ResetSchedulerStatistics();

    s_xCollisionUpdateScheduler.ResetUpdateStatistics();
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
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
Axon_BehaviourParams *Axon_BehaviourParams::Project_Create(const unsigned int uParamType, const unsigned int uBehaviourType) {
    switch (uParamType) {





        case SNIPER2_BP_TYPE_BTA_FIREWEAPON: return new Sniper2_BehaviourParams_BTA_FireWeapon(uBehaviourType);
        case SNIPER2_BP_TYPE_BTA_RELOADWEAPON: return new Sniper2_BehaviourParams_BTA_ReloadWeapon(uBehaviourType);


        case SNIPER2_BP_TYPE_BTA_CHANGEWEAPON: return new Sniper2_BehaviourParams_BTA_ChangeWeapon(uBehaviourType);


        case SNIPER2_BP_TYPE_BTA_CREATE_TACTICAL_ROUTE: return new Sniper2_BehaviourParams_BTA_CreateTacticalRoute(uBehaviourType);
        case SNIPER2_BP_TYPE_BTA_INCREMENT_TACTICAL_ROUTE_INDEX: return new Sniper2_BehaviourParams_BTA_IncrementTacticalRouteIndex(uBehaviourType);
        case SNIPER2_BP_TYPE_BTA_SETKNOWLEDGESTATE: return new Sniper2_BehaviourParams_BTA_SetKnowledgeState(uBehaviourType);
        case SNIPER2_BP_TYPE_BTA_THROWGRENADE: return new Sniper2_BehaviourParams_BTA_ThrowGrenade(uBehaviourType);
        case SNIPER2_BP_TYPE_BTA_FINDPOSITIONBEHINDNODE: return new Sniper2_BehaviourParams_BTA_FindPositionBehindNode(uBehaviourType);
        case SNIPER2_BP_TYPE_BTA_SELECTEMERGEPOINT: return new Sniper2_BehaviourParams_BTA_SelectEmergePoint(uBehaviourType);
        case SNIPER2_BP_TYPE_BTA_GETSQUADTARGETINGDATA: return new Sniper2_BehaviourParams_BTA_GetSquadTargetingData(uBehaviourType);
        case SNIPER2_BP_TYPE_BTA_MOUNTTURRET: return new Sniper2_BehaviourParams_BTA_MountTurret(uBehaviourType);
        case SNIPER2_BP_TYPE_BTA_DISMOUNTTURRET: return new Sniper2_BehaviourParams_BTA_DismountTurret(uBehaviourType);
        case SNIPER2_BP_TYPE_BTA_VEHICLEMOVEMENT: return new Sniper2_BehaviourParams_BTA_VehicleMovement(uBehaviourType);
        case SNIPER2_BP_TYPE_BTA_PICKUPINCAPACITATEDAI: return new Sniper2_BehaviourParams_BTA_PickupIncapacitatedAI(uBehaviourType);
        case SNIPER2_BP_TYPE_BTA_DROPINCAPACITATEDAI: return new Sniper2_BehaviourParams_BTA_DropIncapacitatedAI(uBehaviourType);
        case SNIPER2_BP_TYPE_BTA_RESUSCITATEINCAPACITATEDAI: return new Sniper2_BehaviourParams_BTA_ResuscitateIncapacitatedAI(uBehaviourType);
        case SNIPER2_BP_TYPE_BTA_TANKTURRET: return new Sniper2_BehaviourParams_BTA_TankTurret(uBehaviourType);
        case SNIPER2_BP_TYPE_BTA_PLAYERPOSTGS2: return new Sniper2_BehaviourParams_BTA_PlayerPostGS2(uBehaviourType);
        case SNIPER2_BP_TYPE_BTA_TANKMACHINEGUN: return new Sniper2_BehaviourParams_BTA_TankMachineGun(uBehaviourType);
        case SNIPER2_BP_TYPE_BTA_SETATSNIPERPOINT: return new Sniper2_BehaviourParams_BTA_SetAtSniperPoint(uBehaviourType);
        case SNIPER2_BP_TYPE_BTA_LEAVESNIPERPOINT: return new Sniper2_BehaviourParams_BTA_LeaveSniperPoint(uBehaviourType);
        case SNIPER2_BP_TYPE_BTA_PASSIVESNIPING: return new Sniper2_BehaviourParams_BTA_PassiveSniping(uBehaviourType);
        case SNIPER2_BP_TYPE_BTA_ALERTSNIPING: return new Sniper2_BehaviourParams_BTA_AlertSniping(uBehaviourType);
        case SNIPER2_BP_TYPE_BTA_PLAY_DIALOGUE: return new Sniper2_BehaviourParams_BTA_PlayDialogue(uBehaviourType);
        case SNIPER2_BP_TYPE_BTA_STRAFE: return new Sniper2_BehaviourParams_BTA_Strafe(uBehaviourType);
        case SNIPER2_BP_TYPE_BTA_REACTTOGRENADE: return new Sniper2_BehaviourParams_BTA_ReactToGrenade(uBehaviourType);
        case SNIPER2_BP_TYPE_BTA_SETFIDGETOVERRIDE: return new Sniper2_BehaviourParams_BTA_SetFidgetOverride(uBehaviourType);
        case SNIPER2_BP_TYPE_BTA_CARTURRET: return new Sniper2_BehaviourParams_BTA_CarTurret(uBehaviourType);
        case SNIPER2_BP_TYPE_BTA_ACTIVEAVOIDANCE: return new Sniper2_BehaviourParams_BTA_ActiveAvoidance(uBehaviourType);
        case SNIPER2_BP_TYPE_BTA_STOPMOVE: return new Sniper2_BehaviourParams_BTA_StopMove(uBehaviourType);

        case AXON_BP_TYPE_BTA_PLAY_MOVE: return new Sniper2_BehaviourParams_BTA_PlayMove(uBehaviourType);



        case SNIPER2_BP_TYPE_BTD_LOCK_RESCUE: return new Sniper2_BehaviourParams_BTD_LockRescue(uBehaviourType);
        case SNIPER2_BP_TYPE_BTD_ATTACH: return new Sniper2_BehaviourParams_BTD_Attach(uBehaviourType);
        case SNIPER2_BP_TYPE_BTD_MODIFYTRAVERSAL: return new Sniper2_BehaviourParams_BTD_ModifyTraversal(uBehaviourType);
        case SNIPER2_BP_TYPE_BTD_SETFIDGETOVERRIDE: return new Sniper2_BehaviourParams_BTD_SetFidgetOverride(uBehaviourType);


        case AXON_BP_TYPE_BTC_LOS_CHECK: return new Sniper2_BehaviourParams_BTC_LOSCheck(uBehaviourType);

        case SNIPER2_BP_TYPE_BTC_SHOULD_USE_TACTICAL_NODE: return new Sniper2_BehaviourParams_BTC_ShouldUseTacticalNode(uBehaviourType);
        case SNIPER2_BP_TYPE_BTC_IS_AT_EMERGE_POINT: return new Sniper2_BehaviourParams_BTC_IsAtEmergePoint(uBehaviourType);
        case SNIPER2_BP_TYPE_BTC_CAN_HEAR: return new Sniper2_BehaviourParams_BTC_CanHear(uBehaviourType);
        case SNIPER2_BP_TYPE_BTC_CAN_CHOOSE_POSITION: return new Sniper2_BehaviourParams_BTC_CanChoosePosition(uBehaviourType);


        case SNIPER2_BP_TYPE_BTM_COVER: return new Sniper2_BehaviourParams_BTM_Cover(uBehaviourType);

        default: break;
    }




    return NULL;
}
// match: 0x0143CC70
void Axon_Project_System::RegisterSound(const unsigned int uSourceGuid, const Asura_Vector_3 *pxPosition, const unsigned int uSoundType, const float fSoundRange)
{


    unsigned int uRelevantSourceGuid = uSourceGuid;
    unsigned int uActualEntity = uSourceGuid;
    Sniper2_ServerEntity_PhysicalObject *pxPhysicalObject = Sniper2_ServerEntity_PhysicalObject::FindEntity(uSourceGuid);
    unsigned short usClassification = pxPhysicalObject != NULL ? pxPhysicalObject->GetClassification() : 0;

    if (usClassification == SNIPER2_ENTITYCLASS_TURRET) {

        Sniper2_ServerEntity_Turret *pxTurret = Sniper2_ServerEntity_Turret::FindEntity(uSourceGuid);
        if (pxTurret != NULL) {

            pxPhysicalObject = Sniper2_ServerEntity_PhysicalObject::FindEntity(pxTurret->GetOccupierGuid());
            if (pxPhysicalObject != NULL) {

                uRelevantSourceGuid = pxTurret->GetOccupierGuid();
                usClassification = pxPhysicalObject->GetClassification();

            } else {




                return;
            }

        } else {

            ASURA_ASSERTF(0, "Unable to find turret with Guid %d, even though we've successfully found it as a physical object and its classification matches!\n", uSourceGuid);
            return;
        }
    }
    else if (usClassification == SNIPER2_ENTITYCLASS_GENERICPROJECTILE) {

        Sniper2_ServerProjectile_GenericProjectile *pxProjectile = Sniper2_ServerProjectile_GenericProjectile::FindEntity(uSourceGuid);
        if (pxProjectile != NULL) {

            uRelevantSourceGuid = pxProjectile->GetOwnerGuid();
        }
    }

    if (uSoundType == SNIPER2_SOUND_TYPE_ENVIRONMENTAL) {

        s_fTimeSinceLastFullMaskSound = 0.0f;
        Sniper2_ServerEntity_Actor::AllowAllSounds(false);
    }

    if (uSoundType == AXON_SOUND_TYPE_FOOTSTEP || uSoundType == SNIPER2_SOUND_TYPE_LOUD_FOOTSTEP) {

        Sniper2_Actor_HUDHandler::AllowPulseOfCurrentNoise();
    }

    if (s_fTimeSinceLastFullMaskSound > s_fFullMaskSoundTimeOut) {



        if (uSoundType != AXON_SOUND_TYPE_NO_TYPE) {

            Asura_Vector_3 xSoundPosition(pxPosition->x, pxPosition->y, pxPosition->z);

            if (!Sniper2_ServerEntity_SoundMasker::ShouldMaskSoundType(xSoundPosition, uSoundType)) {



                unsigned int uUniqueID = 0;
                if (uSoundType == SNIPER2_SOUND_TYPE_SNIPER_FIRE) {

                    uUniqueID = GetNextUniqueSoundID();
                }

                GetProjectSoundRegistry()->RegisterProjectSound(uRelevantSourceGuid, usClassification, xSoundPosition, fSoundRange, uSoundType, uUniqueID, uActualEntity);
            }
        }
    }
}




























// match: 0x0143D240
Asura_Blackboard_System *Asura_Blackboard_System::Project_CreateBlackboardSystem()
{
    return new Asura_Blackboard_System;
}
