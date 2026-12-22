#include "Core/BrainTypes/Sniper2_Brain_Vehicle.h"
#include "AI/Asura_AI_Navigation.h"
#include "Core/Axon_Brain_OwnerInterface.h"
#include "Cheat/Sniper2_Cheat_System.h"
#include "Behaviour/Axon_Behaviour.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_Types.h"
#include "Behaviour/Sniper2_Behaviour_Types.h"
#include "Behaviour/BehaviourTypes/Sniper2_Behaviour_Tank_Movement.h"
#include "Behaviour/BehaviourTypes/Sniper2_Behaviour_Truck_Movement.h"
#include "Behaviour/BehaviourTypes/BT/Actions/Vehicle/Sniper2_Behaviour_BTA_VehicleMovement.h"
#include "Behaviour/BehaviourTypes/BT/Actions/Vehicle/Sniper2_Behaviour_BTA_TankTurret.h"
#include "Behaviour/BehaviourTypes/BT/Actions/Vehicle/Sniper2_Behaviour_BTA_TankMachineGun.h"
#include "Behaviour/BehaviourTypes/BT/Actions/Vehicle/Sniper2_Behaviour_BTA_CarTurret.h"
#include "Blackboard/Asura_Blackboard.h"
#include "Blackboard/Asura_Blackboard_System.h"
#include "Blueprint/Asura_Blueprint.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_Any_Type.h"
#include "Core/Asura_Callback.h"
#include "Core/Asura_Scheduler.h"
#include "Core/Asura_String.h"
#include "Core/Axon_System.h"
#include "Core/Axon_Project_System.h"
#include "Entity/Asura_Entity_Property.h"
#include "Entity/Sniper2_Entity_Classification.h"
#include "Entity/Sniper2_Messages.h"
#include "Entity/Locations/ShootAt/Sniper2_ServerEntity_ShootAt.h"
#include "Entity/StaticMessages/PhysicalObject/Sniper2_Message_ShootAtTarget.h"
#include "Entity/PhysicalObject/Vehicle/Sniper2_ServerEntity_Vehicle.h"
#include "Knowledge/Sniper2_Knowledge.h"
#include "Knowledge/Sniper2_Knowledge_System_Vehicle.h"
#include "Network/Asura_Message.h"
#include "SpecialFX/Pfx/Asura_PFX_Enums.h"
#include "Inventory/Items/Weapons/Sniper2_InventoryWeapon_RangedWeapon.h"














// match: 0x01462D20
Sniper2_Brain_Vehicle::Sniper2_Brain_Vehicle(Axon_Brain_OwnerInterface &xOwnerInterface)
    : Axon_Brain(xOwnerInterface), m_iCollisionUpdateHandle(-1), m_iKnowledgeUpdateHandle(-1), m_uVehicleStartGS2Guid(ASURA_GUID_UNREGISTERED), m_fAngVelocity(0.0f), m_uTurretShootAtGuid(ASURA_GUID_UNREGISTERED), m_uMGBodyShootAtGuid(ASURA_GUID_UNREGISTERED), m_fBurstFireMinPause(1.0f), m_fBurstFireMaxPause(2.0f)
{
    m_xCollisionAvoider.SetBrain(this);
}
// match: 0x01463020
Sniper2_Brain_Vehicle::~Sniper2_Brain_Vehicle()
{
    if (m_pxKnowledgeSystem != NULL) {

        delete m_pxKnowledgeSystem;
    }
}
// match: 0x01463120
void Sniper2_Brain_Vehicle::DoPerFrameUpdate(const float fTimeslice)
{
    Axon_Brain::DoPerFrameUpdate(fTimeslice);
}
// match: 0x01463180
void Sniper2_Brain_Vehicle::Shutdown()
{
    Axon_Brain::Shutdown();

    if (m_pxKnowledgeSystem != NULL) {

        m_pxKnowledgeSystem->Shutdown();
    }
}
// match: 0x01463210
void Sniper2_Brain_Vehicle::Initialise()
{
    Axon_Brain::Initialise();

    m_pxKnowledgeSystem = CreateKnowledgeSystem();

    if (m_pxKnowledgeSystem != NULL) {

        m_pxKnowledgeSystem->Initialise();
    }
}
// match: 0x014632D0
void Sniper2_Brain_Vehicle::PostLoadInitialise()
{
    Axon_Brain::PostLoadInitialise();

}
// match: 0x01463320
void Sniper2_Brain_Vehicle::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << 3u;

    Axon_Brain::WriteToChunkStream(xStream);

    xStream << m_uVehicleStartGS2Guid;
    xStream << m_uTurretShootAtGuid;
}
// match: 0x014633B0
void Sniper2_Brain_Vehicle::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;

    xStream >> uVersion;

    Axon_Brain::ReadFromChunkStream(xStream);

    if (uVersion == 2u) {

        xStream >> m_uVehicleStartGS2Guid;
    }

    if (uVersion == 3u) {

        xStream >> m_uVehicleStartGS2Guid;
        xStream >> m_uTurretShootAtGuid;
    }
}
// match: 0x014634B0
void Sniper2_Brain_Vehicle::InitialiseFromBlueprint(const Asura_Blueprint &xBlueprint)
{
    Axon_Brain::InitialiseFromBlueprint(xBlueprint);

    if (m_pxKnowledgeSystem != NULL) {

        m_pxKnowledgeSystem->InitialiseFromBlueprint(xBlueprint);
    }

    m_fBurstFireMinPause = xBlueprint.GetParameterAsFloat(0x34FDAA02, 1.0f);
    m_fBurstFireMaxPause = xBlueprint.GetParameterAsFloat(0x9EDC4630, 2.0f);
}
// match: 0x01463590
bool Sniper2_Brain_Vehicle::IsInRangeOfFinalDestination(const float fRange)
{
    return false;
}
// match: 0x014635D0
Asura_Blackboard *Sniper2_Brain_Vehicle::GetBlackboard(const unsigned int uBlackboardTemplateHashID) const
{
    return Axon_Brain::GetBlackboard(uBlackboardTemplateHashID);
}
// match: 0x01463670
bool Sniper2_Brain_Vehicle::GetBlackboardVar(const Asura_Blackboard_Var_Ref &xBlackboardVarRef, Asura_Any_Type &xAnyType) const
{
    return Axon_Brain::GetBlackboardVar(xBlackboardVarRef, xAnyType);
}
// match: 0x01463710
bool Sniper2_Brain_Vehicle::SetBlackboardVar(const Asura_Blackboard_Var_Ref &xBlackboardVarRef, const Asura_Any_Type &xAnyType)
{
    return Axon_Brain::SetBlackboardVar(xBlackboardVarRef, xAnyType);
}
// match: 0x014637B0
bool Sniper2_Brain_Vehicle::GetBlackboardVarName(const Asura_Blackboard_Var_Ref &xBlackboardVarRef, Asura_String &xName) const
{
    return Axon_Brain::GetBlackboardVarName(xBlackboardVarRef, xName);
}

// match: 0x01463850
Asura_Navigation::NavigationFunctor *Sniper2_Brain_Vehicle::CreateNavigationFunctor(const int iNavigationFunctorType)
{
    return NULL;
}
// match: 0x01463890
Sniper2_Knowledge_System_Vehicle *Sniper2_Brain_Vehicle::CreateKnowledgeSystem()
{
    return new Sniper2_Knowledge_System_Vehicle(*this);
}
// match: 0x01463940
const Sniper2_Knowledge *Sniper2_Brain_Vehicle::GetBestMGKnowledge() const
{
    return m_pxKnowledgeSystem->GetBestMGKnowledge();
}
// match: 0x014639C0
const Sniper2_Knowledge *Sniper2_Brain_Vehicle::GetBestTurretKnowledge() const
{
    return m_pxKnowledgeSystem->GetBestTurretKnowledge();
}
// match: 0x01463A40
Sniper2_Knowledge *Sniper2_Brain_Vehicle::GetBestTruckKnowledge() const
{
    return m_pxKnowledgeSystem->GetBestTruckKnowledge();
}

// match: 0x01463AC0
void Sniper2_Brain_Vehicle::DoRenderDebugInfo()
{
    Axon_Brain::DoRenderDebugInfo();

}

// match: 0x01463B10
bool Sniper2_Brain_Vehicle::GetProperty(const unsigned int uProperty, Asura_Any_Type &xValue, const Asura_Any_Type &xAdditionalData) const
{
    return Axon_Brain::GetProperty(uProperty, xValue, xAdditionalData);
}
// match: 0x01463B70
bool Sniper2_Brain_Vehicle::SetProperty(const unsigned int uProperty, const Asura_Any_Type &xValueToSet, const Asura_Any_Type &xAdditionalData)
{
    return Axon_Brain::SetProperty(uProperty, xValueToSet, xAdditionalData);
}

// match: 0x01463BD0
void Sniper2_Brain_Vehicle::EnumerateProperties(Asura_Ent_Prop_Enumerator &xEnumerator) const
{
    Axon_Brain::EnumerateProperties(xEnumerator);
}









// match: 0x01463C30
void Sniper2_Brain_Vehicle::RegisterCallbacks()
{
    Axon_Brain::RegisterCallbacks();

    if (m_iKnowledgeUpdateHandle == -1) {

        Asura_Scheduler &xKnowledgeUpdateScheduler = Axon_System::GetKnowledgeUpdateScheduler();
        Asura_Callback_MemberFunction_1Arg<void,float,Sniper2_Brain_Vehicle> xKnowledgeCallback(this, &Sniper2_Brain_Vehicle::DoKnowledgeUpdate);
        m_iKnowledgeUpdateHandle = xKnowledgeUpdateScheduler.RegisterCallback(0.5f, &xKnowledgeCallback);
    }

    if (m_iCollisionUpdateHandle == -1) {

        Asura_Scheduler &xCollisionUpdateScheduler = Axon_Project_System::GetCollisionUpdateScheduler();
        Asura_Callback_MemberFunction_1Arg<void,float,Sniper2_CollisionAvoider_Vehicle> xCollisionCallback(&m_xCollisionAvoider, &Sniper2_CollisionAvoider_Vehicle::Update);
        m_iCollisionUpdateHandle = xCollisionUpdateScheduler.RegisterCallback(1.0f, &xCollisionCallback);
    }
}
// match: 0x01463EC0
void Sniper2_Brain_Vehicle::UnregisterCallbacks()
{
    if (m_iKnowledgeUpdateHandle != -1) {

        Axon_System::GetKnowledgeUpdateScheduler().UnregisterCallback(m_iKnowledgeUpdateHandle);
        m_iKnowledgeUpdateHandle = -1;
    }

    if (m_iCollisionUpdateHandle != -1) {

        Axon_Project_System::GetCollisionUpdateScheduler().UnregisterCallback(m_iCollisionUpdateHandle);
        m_iCollisionUpdateHandle = -1;
    }

    Axon_Brain::UnregisterCallbacks();
}
// match: 0x01463F90
bool Sniper2_Brain_Vehicle::HandleMessage(const Asura_Message *pxMessage)
{
    switch (pxMessage->GetMsgID()) {

    case SNIPER2_MSGID_SET_TARGETING_PRIORITY: {

        if (m_pxKnowledgeSystem != NULL) {

            m_pxKnowledgeSystem->HandleMessage(pxMessage);
        }

        return true;
        break;
    }

    case SNIPER2_MSGID_SHOOTATTARGET: {
        const Sniper2_Message_ShootAtTarget *pxMsgData = static_cast<const Sniper2_Message_ShootAtTarget *>(pxMessage->GetData());

        if (pxMsgData != NULL) {

            if (pxMsgData->GetIsTurret()) {

                m_uTurretShootAtGuid = pxMsgData->GetShootAtGuid();

            } else {

                m_uMGBodyShootAtGuid = pxMsgData->GetShootAtGuid();
            }
        }
        return true;
    }


    default:
        return Axon_Brain::HandleMessage(pxMessage);
    }

}
// match: 0x01464140
void Sniper2_Brain_Vehicle::UpdateKnowledge(const float fTimeslice)
{
    if (m_pxKnowledgeSystem != NULL) {

        m_pxKnowledgeSystem->Update(fTimeslice);
    }
}
// match: 0x014641D0
void Sniper2_Brain_Vehicle::DoKnowledgePerFrameUpdate(const float fTimeslice)
{
    if (m_pxKnowledgeSystem != NULL) {

        m_pxKnowledgeSystem->PerFrameUpdate(fTimeslice);
    }
}
// match: 0x01464260
void Sniper2_Brain_Vehicle::OnActivate()
{
    Axon_Brain::OnActivate();
}
// match: 0x014642B0
void Sniper2_Brain_Vehicle::OnDeactivate()
{
    Axon_Brain::OnDeactivate();
}
// match: 0x01464300
unsigned int Sniper2_Brain_Vehicle::GetBehaviourSize(const unsigned int uBehaviourType) const
{
    switch (uBehaviourType) {
    case AXON_BEHAVIOUR_TYPE_MOVEMENT: {


        return sizeof(Sniper2_Behaviour_Tank_Movement);
        break;
    }
    case SNIPER2_BEHAVIOUR_TYPE_BTA_VEHICLEMOVEMENT: {

        return sizeof(Sniper2_Behaviour_BTA_VehicleMovement);
        break;
    }
    case SNIPER2_BEHAVIOUR_TYPE_BTA_TANKTURRET: {

        return sizeof(Sniper2_Behaviour_BTA_TankTurret);
        break;
    }
    case SNIPER2_BEHAVIOUR_TYPE_BTA_TANKMACHINEGUN: {

        return sizeof(Sniper2_Behaviour_BTA_TankMachineGun);
        break;
    }
    case SNIPER2_BEHAVIOUR_TYPE_BTA_CARTURRET: {

        return sizeof(Sniper2_Behaviour_BTA_CarTurret);
        break;
    }
    default:

        return Axon_Brain::GetBehaviourSize(uBehaviourType);
    }

}

// match: 0x01464400
Asura_String Sniper2_Brain_Vehicle::GetBehaviourName(const unsigned int uBehaviourType) const
{
    switch (uBehaviourType) {
    case AXON_BEHAVIOUR_TYPE_MOVEMENT:


        return Asura_String("Sniper2_Behaviour_Tank_Movement");
    case SNIPER2_BEHAVIOUR_TYPE_BTA_VEHICLEMOVEMENT:



        return Asura_String("Sniper2_Behaviour_BTA_VehicleMovement");
    case SNIPER2_BEHAVIOUR_TYPE_BTA_TANKTURRET:



        return Asura_String("Sniper2_Behaviour_BTA_TankTurret");
    case SNIPER2_BEHAVIOUR_TYPE_BTA_TANKMACHINEGUN:



        return Asura_String("Sniper2_Behaviour_BTA_TankMachineGun");
    case SNIPER2_BEHAVIOUR_TYPE_BTA_CARTURRET:



        return Asura_String("Sniper2_Behaviour_BTA_CarTurret");
    }



    return Axon_Brain::GetBehaviourName(uBehaviourType);


}

#include "Core/Asura_MemoryManagement_DebugOff.h"
// match: 0x01464540
Axon_Behaviour *Sniper2_Brain_Vehicle::CreateBehaviourHere(const unsigned int uBehaviourType, void *pMemory)
{
    switch (uBehaviourType) {
    case AXON_BEHAVIOUR_TYPE_MOVEMENT: {


        if (GetOwnerVehicle()->GetClassification() == SNIPER2_ENTITYCLASS_TANK) {

            return new (pMemory) Sniper2_Behaviour_Tank_Movement(*this);

        } else {

            return new (pMemory) Sniper2_Behaviour_Truck_Movement(*this);
        }
    }
    case SNIPER2_BEHAVIOUR_TYPE_BTA_VEHICLEMOVEMENT: return new (pMemory) Sniper2_Behaviour_BTA_VehicleMovement(*this);
    case SNIPER2_BEHAVIOUR_TYPE_BTA_TANKTURRET: return new (pMemory) Sniper2_Behaviour_BTA_TankTurret(*this);
    case SNIPER2_BEHAVIOUR_TYPE_BTA_TANKMACHINEGUN: return new (pMemory) Sniper2_Behaviour_BTA_TankMachineGun(*this);
    case SNIPER2_BEHAVIOUR_TYPE_BTA_CARTURRET: return new (pMemory) Sniper2_Behaviour_BTA_CarTurret(*this);
    case AXON_BEHAVIOUR_TYPE_GS2_ACTOR:
    case AXON_BEHAVIOUR_TYPE_GS2_NODE:
    case AXON_BEHAVIOUR_TYPE_GS2_SPLINE:
    case AXON_BEHAVIOUR_TYPE_GS2_ATTRACTOR_EN_ROUTE: {

        ASURA_ASSERT(false, " Sniper2_Brain_Vehicle::CreateBehaviourHere tanks don't use GS2, did you set GS2 node to use rather than vehicle start node?");
        return NULL;
    }
    default: return Axon_Brain::CreateBehaviourHere(uBehaviourType, pMemory);
    }
}
#include "Core/Asura_MemoryManagement_DebugOn.h"
// match: 0x01464920
Axon_Behaviour *Sniper2_Brain_Vehicle::GetBehaviour(const unsigned int uBehaviourID)
{
    if (m_pxFirstBehaviour == NULL) { return NULL; }

    if (m_pxFirstBehaviour->GetType() == uBehaviourID) { return m_pxFirstBehaviour; }

    Axon_Behaviour *pxBehaviour = Axon_Behaviour::GetChildWithType(m_pxFirstBehaviour, uBehaviourID, true);
    return pxBehaviour;
}
// match: 0x014649C0
void Sniper2_Brain_Vehicle::InitialiseTestParams(const Asura_Blueprint &xBlueprint)
{
    Axon_Brain::InitialiseTestParams(xBlueprint);
}
// match: 0x01464A60
bool Sniper2_Brain_Vehicle::UpdateClientActorPointer()
{
    return false;
}
// match: 0x01464AA0
Sniper2_ServerEntity_Vehicle *Sniper2_Brain_Vehicle::GetOwnerVehicle()
{
    unsigned int uGuid = ASURA_GUID_UNREGISTERED;

    m_xOwnerInterface.GetGuid(uGuid);

    Sniper2_ServerEntity_Vehicle *pxOurVehicle = Sniper2_ServerEntity_Vehicle::FindEntity(uGuid);

    if (pxOurVehicle != NULL) {

        return pxOurVehicle;
    }

    ASURA_ASSERTF(false, " Sniper2_Brain_Vehicle::GetOwnerVehicle - Vehicle entity not found this shouldn't be possible! ");

    return NULL;
}

// match: 0x01464BF0
unsigned int Sniper2_Brain_Vehicle::GetTurretShootAtGuid() const
{

    if (m_uTurretShootAtGuid != ASURA_GUID_UNREGISTERED) {

        const Sniper2_ServerEntity_ShootAt *pxShootAt = Sniper2_ServerEntity_ShootAt::FindEntity(m_uTurretShootAtGuid);
        if (pxShootAt != NULL && pxShootAt->GetShootAtPlayer() && Sniper2_Cheat_System::IsCheatActive(0xB902289B)) {

            return ASURA_GUID_UNREGISTERED;
        }
    }


    return m_uTurretShootAtGuid;
}

// match: 0x01464D50
unsigned int Sniper2_Brain_Vehicle::GetMGBodyShootAtGuid() const
{

    if (m_uMGBodyShootAtGuid != ASURA_GUID_UNREGISTERED) {

        const Sniper2_ServerEntity_ShootAt *pxShootAt = Sniper2_ServerEntity_ShootAt::FindEntity(m_uMGBodyShootAtGuid);
        if (pxShootAt != NULL && pxShootAt->GetShootAtPlayer() && Sniper2_Cheat_System::IsCheatActive(0xB902289B)) {

            return ASURA_GUID_UNREGISTERED;
        }
    }


    return m_uMGBodyShootAtGuid;
}
