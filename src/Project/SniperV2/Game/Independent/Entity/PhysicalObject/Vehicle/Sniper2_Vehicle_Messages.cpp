#include "Entity/PhysicalObject/Vehicle/Sniper2_Vehicle_Messages.h"
#include "Entity/PhysicalObject/Vehicle/Sniper2_ServerEntity_Vehicle.h"
#include "Entity/PhysicalObject/Vehicle/Sniper2_ClientEntity_Vehicle.h"
#include "Entity/PhysicalObject/Vehicle/Truck/Sniper2_ServerVehicle_Truck.h"
#include "Entity/PhysicalObject/Vehicle/PassengerCar/Sniper2_ServerVehicle_PassengerCar.h"
#include "Entity/PhysicalObject/Vehicle/ArmouredCar/Sniper2_ServerVehicle_ArmouredCar.h"
#include "Entity/PhysicalObject/Vehicle/Tank/Sniper2_ServerVehicle_Tank.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ServerEntity_Actor.h"
#include "Entity/PlayerInfo/Sniper2_ServerEntity_PlayerInfo.h"
#include "Knowledge/Sniper2_Knowledge.h"
#include "Knowledge/Sniper2_Knowledge_System.h"
#include "Knowledge/Sniper2_Knowledge_System_Vehicle.h"
#include "Knowledge/SenseTypes/Sniper2_Sense_Vision.h"
#include "Core/BrainTypes/Sniper2_Brain_Vehicle.h"
#include "Network/Asura_Message.h"
#include "Network/Asura_NetMsg.h"
#include "Core/Asura_HashedList.h"
#include "Inventory/Items/Weapons/Sniper2_InventoryWeapon_RangedWeapon.h"

// RULE-EXCEPTION: R4, runtime member offset calculation from dummy instance (guess: the macro and its name are ours)
#define SNIPER2_NETMSG_OFFSET(xDummy, xMember) (reinterpret_cast<unsigned int>(&(xDummy).xMember) - reinterpret_cast<unsigned int>(&(xDummy)))


// match: 0x015E1390
void Sniper2_Message_Vehicle_ClientUpdate::FillVehicle(const Sniper2_ServerEntity_Vehicle &xVehicle)
{
    FillPhysicalObject(&xVehicle);

    Sniper2_Brain_Vehicle *pxVehicleBrain = static_cast<Sniper2_Brain_Vehicle *>(xVehicle.GetBrain());

    if (pxVehicleBrain == NULL) {

        return;
    }

    Asura_Vector_3 xVelocity(Asura_Maths::ZeroVector3);
    pxVehicleBrain->GetVelocity(xVelocity);
    xVelocity.y = 0.0f;
    m_fVelocity = xVelocity.Normalise();
    m_fAngVelocity = pxVehicleBrain->GetAngVelocity();
    m_eMovementMode = xVehicle.GetMovementMode();
    if (!xVehicle.IsVehicleDestroyed()) {

        m_uIsVehicleDestroyed = 0u;
    }
    else {

        m_uIsVehicleDestroyed = 1u;
    }
    m_uWheelsDestroyedFlags = xVehicle.GetWheelsDestroyedFlags();
    m_uPassengerCount = xVehicle.CountPassengers();
}

// match: 0x015E1610
bool Sniper2_Message_Vehicle_ClientUpdate::RegisterFields(unsigned short usMsgID, unsigned short usEntityClassification)
{
    if (usMsgID == ASURA_MSG_CLIENTUPDATE) {

        ASURA_ASSERT(!Asura_NetMsg::FindNetMsgObject( usMsgID, usEntityClassification ), "already exists");

        unsigned char ucNumFields = Sniper2_Message_Vehicle_ClientUpdate::GetNumFields();

        Asura_NetMsg *pxNetMsg = new Asura_NetMsg(usMsgID, usEntityClassification, ucNumFields, sizeof(Sniper2_Message_Vehicle_ClientUpdate));
        Sniper2_Message_Vehicle_ClientUpdate::RegisterFields(pxNetMsg);
        pxNetMsg->EndRegistration();
        return true;
    }

    return false;
}
// match: 0x015E17D0
void Sniper2_Message_Vehicle_ClientUpdate::RegisterFields(Asura_NetMsg *pxNetMsg)
{
    Sniper2_Message_ActorPhysicalObject_ClientUpdate::RegisterFields(pxNetMsg);

    Sniper2_Message_Vehicle_ClientUpdate xDummy;

    pxNetMsg->RegisterFloatFieldBits("m_fVelocity", Asura_FieldType_CompressedFloat, SNIPER2_NETMSG_OFFSET(xDummy, m_fVelocity), 32u, 26u, 0.0f, 65535.0f, 1, Asura_Threshold_AnyChange, 0.001f);
    pxNetMsg->RegisterIntFieldBits("m_eMovementMode", Asura_FieldType_uint_bits, SNIPER2_NETMSG_OFFSET(xDummy, m_eMovementMode), 32u, Asura_Maths::GetCeilLog2(Sniper2_ClientEntity_Vehicle::MOVEMENT_MODE_MAX_MOVEMENT_MODES), 1, Asura_Threshold_AnyChange);
    pxNetMsg->RegisterFloatFieldBits("m_fAngVelocity", Asura_FieldType_CompressedFloat, SNIPER2_NETMSG_OFFSET(xDummy, m_fAngVelocity), 32u, 8u, -1.0f, 1.0f, 1, Asura_Threshold_AnyChange, 0.01f);
    pxNetMsg->RegisterField("m_uIsVehicleDestroyed", Asura_FieldType_uint, SNIPER2_NETMSG_OFFSET(xDummy, m_uIsVehicleDestroyed), 32u, 1, Asura_Threshold_AnyChange, 0.0f);
    pxNetMsg->RegisterField("m_uWheelsDestroyedFlags", Asura_FieldType_uint, SNIPER2_NETMSG_OFFSET(xDummy, m_uWheelsDestroyedFlags), 32u, 1, Asura_Threshold_AnyChange, 0.0f);
    pxNetMsg->RegisterField("m_uPassengerCount", Asura_FieldType_uint, SNIPER2_NETMSG_OFFSET(xDummy, m_uPassengerCount), 32u, 1, Asura_Threshold_AnyChange, 0.0f);
}

// match: 0x015E1A30
void Sniper2_Message_Truck_ClientUpdate::FillTruck(const Sniper2_ServerVehicle_Truck &xTruck)
{
    FillVehicle(xTruck);

    m_fMovementAngle = xTruck.GetMovementAngle();
    m_xTargetTurnDirection = xTruck.GetTargetTurnDirection();
    xTruck.GetVehicleBrain()->GetVelocity(m_xVelocity);
    if (!xTruck.GetDriverHasDismoutned()) {

        m_uDriverHasDismounted = 0u;
    }
    else {

        m_uDriverHasDismounted = 1u;
    }
}

// match: 0x015E1B80
bool Sniper2_Message_Truck_ClientUpdate::RegisterFields(unsigned short usMsgID, unsigned short usEntityClassification)
{
    if (usMsgID == ASURA_MSG_CLIENTUPDATE) {

        ASURA_ASSERT(!Asura_NetMsg::FindNetMsgObject( usMsgID, usEntityClassification ), "already exists");

        unsigned char ucNumFields = Sniper2_Message_Truck_ClientUpdate::GetNumFields();

        Asura_NetMsg *pxNetMsg = new Asura_NetMsg(usMsgID, usEntityClassification, ucNumFields, sizeof(Sniper2_Message_Truck_ClientUpdate));
        Sniper2_Message_Truck_ClientUpdate::RegisterFields(pxNetMsg);
        pxNetMsg->EndRegistration();
        return true;
    }

    return false;
}
// match: 0x015E1D40
void Sniper2_Message_Truck_ClientUpdate::RegisterFields(Asura_NetMsg *pxNetMsg)
{
    Sniper2_Message_Vehicle_ClientUpdate::RegisterFields(pxNetMsg);

    Sniper2_Message_Truck_ClientUpdate xDummy;
    pxNetMsg->RegisterFloatFieldBits("m_fMovementAngle", Asura_FieldType_CompressedFloat, SNIPER2_NETMSG_OFFSET(xDummy, m_fMovementAngle), 32u, 10u, -7.0f, 7.0f, 1, Asura_Threshold_AnyChange, 0.01f);
    pxNetMsg->RegisterField("m_xTargetTurnDirection", Asura_FieldType_CompressedPosition, SNIPER2_NETMSG_OFFSET(xDummy, m_xTargetTurnDirection), 96u, 1, Asura_Threshold_Magnitude, 0.0001f);
    pxNetMsg->RegisterField("m_xVelocity", Asura_FieldType_CompressedPosition, SNIPER2_NETMSG_OFFSET(xDummy, m_xVelocity), 96u, 1, Asura_Threshold_Magnitude, 0.0001f);
    pxNetMsg->RegisterField("m_uDriverHasDismounted", Asura_FieldType_uint, SNIPER2_NETMSG_OFFSET(xDummy, m_uDriverHasDismounted), 32u, 1, Asura_Threshold_AnyChange, 0.0f);
}

// match: 0x015E1F80
void Sniper2_Message_PassengerCar_ClientUpdate::FillPassengerCar(const Sniper2_ServerVehicle_PassengerCar &xCar)
{
    FillVehicle(xCar);

    m_fMovementAngle = xCar.GetMovementAngle();
    m_xTargetTurnDirection = xCar.GetTargetTurnDirection();
    xCar.GetVehicleBrain()->GetVelocity(m_xVelocity);
}

// match: 0x015E2070
bool Sniper2_Message_PassengerCar_ClientUpdate::RegisterFields(unsigned short usMsgID, unsigned short usEntityClassification)
{
    if (usMsgID == ASURA_MSG_CLIENTUPDATE) {

        ASURA_ASSERT(!Asura_NetMsg::FindNetMsgObject( usMsgID, usEntityClassification ), "already exists");

        unsigned char ucNumFields = Sniper2_Message_PassengerCar_ClientUpdate::GetNumFields();

        Asura_NetMsg *pxNetMsg = new Asura_NetMsg(usMsgID, usEntityClassification, ucNumFields, sizeof(Sniper2_Message_PassengerCar_ClientUpdate));
        Sniper2_Message_PassengerCar_ClientUpdate::RegisterFields(pxNetMsg);
        pxNetMsg->EndRegistration();
        return true;
    }

    return false;
}
// match: 0x015E2230
void Sniper2_Message_PassengerCar_ClientUpdate::RegisterFields(Asura_NetMsg *pxNetMsg)
{
    Sniper2_Message_Vehicle_ClientUpdate::RegisterFields(pxNetMsg);

    Sniper2_Message_PassengerCar_ClientUpdate xDummy;
    pxNetMsg->RegisterFloatFieldBits("m_fMovementAngle", Asura_FieldType_CompressedFloat, SNIPER2_NETMSG_OFFSET(xDummy, m_fMovementAngle), 32u, 10u, -7.0f, 7.0f, 1, Asura_Threshold_AnyChange, 0.01f);
    pxNetMsg->RegisterField("m_xTargetTurnDirection", Asura_FieldType_CompressedPosition, SNIPER2_NETMSG_OFFSET(xDummy, m_xTargetTurnDirection), 96u, 1, Asura_Threshold_Magnitude, 0.0001f);
    pxNetMsg->RegisterField("m_xVelocity", Asura_FieldType_CompressedPosition, SNIPER2_NETMSG_OFFSET(xDummy, m_xVelocity), 96u, 1, Asura_Threshold_Magnitude, 0.0001f);
}

// match: 0x015E2440
void Sniper2_Message_ArmouredCar_ClientUpdate::FillArmouredCar(const Sniper2_ServerVehicle_ArmouredCar &xCar)
{
    FillVehicle(xCar);

    m_fMovementAngle = xCar.GetMovementAngle();
    m_xTargetTurnDirection = xCar.GetTargetTurnDirection();
    xCar.GetVehicleBrain()->GetVelocity(m_xVelocity);

    m_fTimeToPlayTurretAnimUntil = xCar.GetTimeToPlayTurretAnimUntil();

    if (!xCar.GetTurretAnimDirectionIsLeft()) {

        m_uTurretAnimDirectionIsLeft = 0u;
    }
    else {

        m_uTurretAnimDirectionIsLeft = 1u;
    }

    m_xTurretAimDir = xCar.GetTurretAimDirection();
    SetPlayerVisionTimer(xCar);
}
// match: 0x015E2650
void Sniper2_Message_ArmouredCar_ClientUpdate::SetPlayerVisionTimer(const Sniper2_ServerEntity_Vehicle &xVehicle)
{
    Asura_Hashed_List_ConstIt<Sniper2_ServerEntity_PlayerInfo> xIt(Sniper2_ServerEntity_PlayerInfo::GetList(), true);

    while (!xIt.Done()) {

        const Sniper2_ServerEntity_PlayerInfo *pxInfo = xIt.GetCurrent();
        xIt.Next();

        if (xVehicle.GetVehicleBrain() == NULL || !xVehicle.GetVehicleBrain()->IsActive() || xVehicle.GetVehicleBrain()->GetKnowledgeSystem() == NULL) {

            m_eKnowledgeState = Sniper2_Knowledge::STATE_INFO_NOT_SET;
            SetPlayerVisionTimer(fMAX_VISION_TIMER, pxInfo->GetGuid());
            continue;
        }
        Sniper2_Knowledge_System_Vehicle *pxKnowledgeSystem = xVehicle.GetVehicleBrain()->GetKnowledgeSystem();

        if (pxKnowledgeSystem->GetVisionSense() == NULL) {

            m_eKnowledgeState = Sniper2_Knowledge::STATE_INFO_NOT_SET;
            SetPlayerVisionTimer(fMAX_VISION_TIMER, pxInfo->GetGuid());
            continue;
        }
        const Sniper2_Knowledge *pxKnowledge = pxKnowledgeSystem->GetVisionSense()->GetList()->FindObject(pxInfo->GetPuppetGuid(), true);

        if (pxKnowledge == NULL) {

            m_eKnowledgeState = Sniper2_Knowledge::STATE_INFO_NOT_SET;
            SetPlayerVisionTimer(fMAX_VISION_TIMER, pxInfo->GetGuid());
            continue;
        }

        float fVisionTimer = pxKnowledge->m_fTimer;

        m_eKnowledgeState = pxKnowledge->m_uStateInformation;

        switch (pxKnowledge->m_uStateInformation) {
        case Sniper2_Knowledge::STATE_INFO_NOT_SET:
        case Sniper2_Knowledge::STATE_INFO_HISTORICAL:



            if (0.0f > fVisionTimer) {

                fVisionTimer = fSNIPER2_KNOWLEDGE_INVALID_TIMER;
            }
            break;

        case Sniper2_Knowledge::STATE_INFO_CURRENT:

            fVisionTimer = 0.0f;
            break;


        default:

            fVisionTimer = fSNIPER2_KNOWLEDGE_INVALID_TIMER;
            break;
        }





        if (fVisionTimer == fSNIPER2_KNOWLEDGE_INVALID_TIMER) {

            fVisionTimer = fMAX_VISION_TIMER;
        }

        SetPlayerVisionTimer(fVisionTimer, pxInfo->GetGuid());
    }
}
// match: 0x015E29D0
void Sniper2_Message_ArmouredCar_ClientUpdate::SetPlayerVisionTimer(float fTimer, unsigned int uPlayer)
{
    switch (uPlayer) {
    case 1000: {


        m_fVisionTimer_Player1 = fTimer / fMAX_VISION_TIMER;
        break;
    }
    case 1001: {

        m_fVisionTimer_Player2 = fTimer / fMAX_VISION_TIMER;
        break;
    }
    case ASURA_GUID_UNREGISTERED: {


        m_fVisionTimer_Player1 = 1.0f;
        m_fVisionTimer_Player2 = 1.0f;
        break;
    }
    default: {

        ASURA_ASSERT(0, "Vision timers currently cannot be set for more than 2 players.");
    }
    }
}
// match: 0x015E2B30
float Sniper2_Message_ArmouredCar_ClientUpdate::GetPlayerVisionTimer(unsigned int uPlayer) const
{
    switch (uPlayer) {
    case 1000:


        return m_fVisionTimer_Player1 * fMAX_VISION_TIMER;
    case 1001:


        return m_fVisionTimer_Player2 * fMAX_VISION_TIMER;
    default:





        return fMAX_VISION_TIMER;
    }

}

// match: 0x015E2BD0
bool Sniper2_Message_ArmouredCar_ClientUpdate::RegisterFields(unsigned short usMsgID, unsigned short usEntityClassification)
{
    if (usMsgID == ASURA_MSG_CLIENTUPDATE) {

        ASURA_ASSERT(!Asura_NetMsg::FindNetMsgObject( usMsgID, usEntityClassification ), "already exists");

        unsigned char ucNumFields = Sniper2_Message_ArmouredCar_ClientUpdate::GetNumFields();

        Asura_NetMsg *pxNetMsg = new Asura_NetMsg(usMsgID, usEntityClassification, ucNumFields, sizeof(Sniper2_Message_ArmouredCar_ClientUpdate));
        Sniper2_Message_ArmouredCar_ClientUpdate::RegisterFields(pxNetMsg);
        pxNetMsg->EndRegistration();
        return true;
    }

    return false;
}
// match: 0x015E2D90
void Sniper2_Message_ArmouredCar_ClientUpdate::RegisterFields(Asura_NetMsg *pxNetMsg)
{
    Sniper2_Message_Vehicle_ClientUpdate::RegisterFields(pxNetMsg);

    Sniper2_Message_ArmouredCar_ClientUpdate xDummy;
    pxNetMsg->RegisterFloatFieldBits("m_fMovementAngle", Asura_FieldType_CompressedFloat, SNIPER2_NETMSG_OFFSET(xDummy, m_fMovementAngle), 32u, 10u, -7.0f, 7.0f, 1, Asura_Threshold_AnyChange, 0.01f);
    pxNetMsg->RegisterField("m_xTargetTurnDirection", Asura_FieldType_CompressedPosition, SNIPER2_NETMSG_OFFSET(xDummy, m_xTargetTurnDirection), 96u, 1, Asura_Threshold_Magnitude, 0.0001f);
    pxNetMsg->RegisterField("m_xVelocity", Asura_FieldType_CompressedPosition, SNIPER2_NETMSG_OFFSET(xDummy, m_xVelocity), 96u, 1, Asura_Threshold_Magnitude, 0.0001f);
    pxNetMsg->RegisterFloatFieldBits("m_fTimeToPlayTurretAnimUntil", Asura_FieldType_CompressedFloat, SNIPER2_NETMSG_OFFSET(xDummy, m_fTimeToPlayTurretAnimUntil), 32u, 8u, -1.0f, 1.0f, 1, Asura_Threshold_AnyChange, 0.01f);
    pxNetMsg->RegisterField("m_uTurretAnimDirectionIsLeft", Asura_FieldType_uint, SNIPER2_NETMSG_OFFSET(xDummy, m_uTurretAnimDirectionIsLeft), 32u, 1, Asura_Threshold_AnyChange, 0.0f);
    pxNetMsg->RegisterField("m_xTurretAimDir", Asura_FieldType_CompressedPosition, SNIPER2_NETMSG_OFFSET(xDummy, m_xTurretAimDir), 96u, 1, Asura_Threshold_Magnitude, 0.0001f);
    pxNetMsg->RegisterFloatFieldBits("m_fVisionTimer_Player1", Asura_FieldType_CompressedFloat, SNIPER2_NETMSG_OFFSET(xDummy, m_fVisionTimer_Player1), 32u, 8u, -1.0f, 1.0f, 1, Asura_Threshold_AnyChange, 0.01f);
    pxNetMsg->RegisterFloatFieldBits("m_fVisionTimer_Player2", Asura_FieldType_CompressedFloat, SNIPER2_NETMSG_OFFSET(xDummy, m_fVisionTimer_Player2), 32u, 8u, -1.0f, 1.0f, 1, Asura_Threshold_AnyChange, 0.01f);
    pxNetMsg->RegisterIntFieldBits("m_eKnowledgeState", Asura_FieldType_uint_bits, SNIPER2_NETMSG_OFFSET(xDummy, m_eKnowledgeState), 32u, Asura_Maths::GetCeilLog2(Sniper2_Knowledge::MAX_STATE_INFOS), 1, Asura_Threshold_AnyChange);
}

// match: 0x015E3150
void Sniper2_Message_Tank_ClientUpdate::FillTank(const Sniper2_ServerVehicle_Tank &xTank)
{
    FillVehicle(xTank);

    m_fTimeToPlayTurretAnimUntil = xTank.GetTimeToPlayTurretAnimUntil();
    if (!xTank.GetTurretAnimDirectionIsLeft()) {

        m_uTurretAnimDirectionIsLeft = 0u;
    }
    else {

        m_uTurretAnimDirectionIsLeft = 1u;
    }

    m_xMGAimDir = xTank.GetMGAimDirection();
    m_xTurretAimDir = xTank.GetTurretAimDirection();

    m_uDriverKilled = xTank.GetIsDriverKilled() ? 1u : 0u;

    SetPlayerVisionTimer(xTank);
}
// match: 0x015E3350
void Sniper2_Message_Tank_ClientUpdate::SetPlayerVisionTimer(const Sniper2_ServerEntity_Vehicle &xVehicle)
{
    Asura_Hashed_List_ConstIt<Sniper2_ServerEntity_PlayerInfo> xIt(Sniper2_ServerEntity_PlayerInfo::GetList(), true);

    while (!xIt.Done()) {

        const Sniper2_ServerEntity_PlayerInfo *pxInfo = xIt.GetCurrent();
        xIt.Next();

        if (xVehicle.GetVehicleBrain() == NULL || !xVehicle.GetVehicleBrain()->IsActive() || xVehicle.GetVehicleBrain()->GetKnowledgeSystem() == NULL) {

            m_eKnowledgeState = Sniper2_Knowledge::STATE_INFO_NOT_SET;
            SetPlayerVisionTimer(fMAX_VISION_TIMER, pxInfo->GetGuid());
            continue;
        }
        Sniper2_Knowledge_System_Vehicle *pxKnowledgeSystem = xVehicle.GetVehicleBrain()->GetKnowledgeSystem();

        if (pxKnowledgeSystem->GetVisionSense() == NULL) {

            m_eKnowledgeState = Sniper2_Knowledge::STATE_INFO_NOT_SET;
            SetPlayerVisionTimer(fMAX_VISION_TIMER, pxInfo->GetGuid());
            continue;
        }
        const Sniper2_Knowledge *pxKnowledge = pxKnowledgeSystem->GetVisionSense()->GetList()->FindObject(pxInfo->GetPuppetGuid(), true);

        if (pxKnowledge == NULL) {

            m_eKnowledgeState = Sniper2_Knowledge::STATE_INFO_NOT_SET;
            SetPlayerVisionTimer(fMAX_VISION_TIMER, pxInfo->GetGuid());
            continue;
        }

        float fVisionTimer = pxKnowledge->m_fTimer;

        m_eKnowledgeState = pxKnowledge->m_uStateInformation;

        switch (pxKnowledge->m_uStateInformation) {
        case Sniper2_Knowledge::STATE_INFO_NOT_SET:
        case Sniper2_Knowledge::STATE_INFO_HISTORICAL:



            if (0.0f > fVisionTimer) {

                fVisionTimer = fSNIPER2_KNOWLEDGE_INVALID_TIMER;
            }
            break;

        case Sniper2_Knowledge::STATE_INFO_CURRENT:

            fVisionTimer = 0.0f;
            break;


        default:

            fVisionTimer = fSNIPER2_KNOWLEDGE_INVALID_TIMER;
            break;
        }





        if (fVisionTimer == fSNIPER2_KNOWLEDGE_INVALID_TIMER) {

            fVisionTimer = fMAX_VISION_TIMER;
        }

        SetPlayerVisionTimer(fVisionTimer, pxInfo->GetGuid());
    }
}
// match: 0x015E3640
void Sniper2_Message_Tank_ClientUpdate::SetPlayerVisionTimer(float fTimer, unsigned int uPlayer)
{
    switch (uPlayer) {
    case 1000: {


        m_fVisionTimer_Player1 = fTimer / fMAX_VISION_TIMER;
        break;
    }
    case 1001: {

        m_fVisionTimer_Player2 = fTimer / fMAX_VISION_TIMER;
        break;
    }
    case ASURA_GUID_UNREGISTERED: {


        m_fVisionTimer_Player1 = 1.0f;
        m_fVisionTimer_Player2 = 1.0f;
        break;
    }
    default: {

        ASURA_ASSERT(0, "Vision timers currently cannot be set for more than 2 players.");
    }
    }
}
// match: 0x015E3790
float Sniper2_Message_Tank_ClientUpdate::GetPlayerVisionTimer(unsigned int uPlayer) const
{
    switch (uPlayer) {
    case 1000:


        return m_fVisionTimer_Player1 * fMAX_VISION_TIMER;
    case 1001:


        return m_fVisionTimer_Player2 * fMAX_VISION_TIMER;
    default:





        return fMAX_VISION_TIMER;
    }

}

// match: 0x015E3820
bool Sniper2_Message_Tank_ClientUpdate::RegisterFields(unsigned short usMsgID, unsigned short usEntityClassification)
{
    if (usMsgID == ASURA_MSG_CLIENTUPDATE) {

        ASURA_ASSERT(!Asura_NetMsg::FindNetMsgObject( usMsgID, usEntityClassification ), "already exists");

        unsigned char ucNumFields = Sniper2_Message_Tank_ClientUpdate::GetNumFields();

        Asura_NetMsg *pxNetMsg = new Asura_NetMsg(usMsgID, usEntityClassification, ucNumFields, sizeof(Sniper2_Message_Tank_ClientUpdate));
        Sniper2_Message_Tank_ClientUpdate::RegisterFields(pxNetMsg);
        pxNetMsg->EndRegistration();
        return true;
    }

    return false;
}
// match: 0x015E39E0
void Sniper2_Message_Tank_ClientUpdate::RegisterFields(Asura_NetMsg *pxNetMsg)
{
    Sniper2_Message_Vehicle_ClientUpdate::RegisterFields(pxNetMsg);

    Sniper2_Message_Tank_ClientUpdate xDummy;
    pxNetMsg->RegisterFloatFieldBits("m_fTimeToPlayTurretAnimUntil", Asura_FieldType_CompressedFloat, SNIPER2_NETMSG_OFFSET(xDummy, m_fTimeToPlayTurretAnimUntil), 32u, 8u, -1.0f, 1.0f, 1, Asura_Threshold_AnyChange, 0.01f);
    pxNetMsg->RegisterField("m_uTurretAnimDirectionIsLeft", Asura_FieldType_uint, SNIPER2_NETMSG_OFFSET(xDummy, m_uTurretAnimDirectionIsLeft), 32u, 1, Asura_Threshold_AnyChange, 0.0f);
    pxNetMsg->RegisterField("m_xMGAimDir", Asura_FieldType_CompressedPosition, SNIPER2_NETMSG_OFFSET(xDummy, m_xMGAimDir), 96u, 1, Asura_Threshold_Magnitude, 0.0001f);
    pxNetMsg->RegisterField("m_xTurretAimDir", Asura_FieldType_CompressedPosition, SNIPER2_NETMSG_OFFSET(xDummy, m_xTurretAimDir), 96u, 1, Asura_Threshold_Magnitude, 0.0001f);
    pxNetMsg->RegisterField("m_uDriverKilled", Asura_FieldType_uint, SNIPER2_NETMSG_OFFSET(xDummy, m_uDriverKilled), 32u, 1, Asura_Threshold_AnyChange, 0.0f);
    pxNetMsg->RegisterFloatFieldBits("m_fVisionTimer_Player1", Asura_FieldType_CompressedFloat, SNIPER2_NETMSG_OFFSET(xDummy, m_fVisionTimer_Player1), 32u, 8u, -1.0f, 1.0f, 1, Asura_Threshold_AnyChange, 0.01f);
    pxNetMsg->RegisterFloatFieldBits("m_fVisionTimer_Player2", Asura_FieldType_CompressedFloat, SNIPER2_NETMSG_OFFSET(xDummy, m_fVisionTimer_Player2), 32u, 8u, -1.0f, 1.0f, 1, Asura_Threshold_AnyChange, 0.01f);
    pxNetMsg->RegisterIntFieldBits("m_eKnowledgeState", Asura_FieldType_uint_bits, SNIPER2_NETMSG_OFFSET(xDummy, m_eKnowledgeState), 32u, Asura_Maths::GetCeilLog2(Sniper2_Knowledge::MAX_STATE_INFOS), 1, Asura_Threshold_AnyChange);
}
