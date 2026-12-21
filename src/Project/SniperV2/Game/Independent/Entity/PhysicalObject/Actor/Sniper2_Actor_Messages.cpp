#include "Entity/PhysicalObject/Actor/Sniper2_Actor_Messages.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ServerEntity_Actor.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ClientEntity_Actor.h"
#include "Entity/PlayerInfo/Sniper2_ServerEntity_PlayerInfo.h"
#include "Network/Sniper2_Message_Compression.h"
#include "Knowledge/Sniper2_Knowledge_System.h"
#include "Knowledge/Sniper2_Knowledge.h"
#include "Core/BrainTypes/Axon_Project_Brain.h"
#include "Network/Asura_NetMsg.h"
#include "Knowledge/Sniper2_Knowledge_System_Actor.h"
#include "Knowledge/SenseTypes/Sniper2_Sense_Vision_Actor.h"
#include "Inventory/Items/Weapons/Sniper2_InventoryWeapon_RangedWeapon.h"
#include "Entity/StaticMessages/PhysicalObject/Sniper2_Message_SetTargetingPriority.h"

// RULE-EXCEPTION: R4, runtime member offset calculation from dummy instance (guess: the macro and its name are ours)
#define SNIPER2_NETMSG_OFFSET(xDummy, xMember) (reinterpret_cast<unsigned int>(&(xDummy).xMember) - reinterpret_cast<unsigned int>(&(xDummy)))


























// match: 0x01543AB0
// Sniper2_Message_Actor_ClientUpdate::FillActor
void Sniper2_Message_Actor_ClientUpdate::FillActor(const Sniper2_ServerEntity_Actor &xActor)
{
    FillPhysicalObject(&xActor);

    m_xAnimSequenceData = xActor.GetAnimSequenceData();
    m_uForcedFidgetTemplateOverride = xActor.GetForcedFidgetOverride();

    m_xAimDirection = xActor.GetAimDirection();

    m_bAimDirectionZPositive = m_xAimDirection.z >= 0.0f;

    m_xMovementDirection = xActor.GetMovementDirection();
    ASURA_ASSERT(Asura_Maths::Abs( 1.0f - m_xMovementDirection.MagnitudeSquared() ) < 1e-5f, "Fill actor: Movement direction is not normalized, it should be");
    m_bMovementDirectionZPositive = m_xMovementDirection.z >= 0.0f;

    m_eMovementSpeed = xActor.GetMovementSpeed();
    m_eCoverState = xActor.GetCoverState();

    m_bIsPlayer = xActor.IsPlayer();
    m_bAiming = xActor.IsAiming();
    m_bIsUsingBinoculars = xActor.IsLookingthroughBins();

    m_bCrouching = xActor.IsCrouching();
    m_bProne = xActor.IsProned();
    m_bIncapacitated = xActor.IsIncapacitated();
    m_bBeingResuscitated = xActor.IsBeingResuscitated();
    m_bResuscitating = xActor.IsResuscitating();
    m_bFalling = xActor.IsFalling();

    m_bIsIdleForFidget = xActor.IsIdleForFidget();

    m_bReady = xActor.GetReady();

    m_bPlayerOnGS2 = xActor.IsPlayerOnGS2();

    m_bCorpseSearched = xActor.GetCorpseSearched();

    m_eGroundType = static_cast<unsigned char>(xActor.GetGroundType());


    m_bClientPosAndOriTimeValid = xActor.IsClientPosAndOriTimeValid();
    m_fClientPosAndOriTime = xActor.GetClientPosAndOriTime();

    m_uPlayerInfoGuid = xActor.GetPlayerInfoGuid();

    m_bForceMovementDirection = xActor.GetShouldForceMovementDirection();

    m_bIsTankCommander = xActor.GetIsTankCommander();
    m_bIsTruckDriver = xActor.GetIsTruckDriver();
    m_bIsTruckFrontPassenger = xActor.GetIsTruckFrontPassenger();
    m_bIsTruckTrooper1 = xActor.GetIsTruckTrooper1();
    m_bIsTruckTrooper2 = xActor.GetIsTruckTrooper2();
    m_bIsTruckTrooper3 = xActor.GetIsTruckTrooper3();
    m_bIsTruckTrooper4 = xActor.GetIsTruckTrooper4();
    m_bIsTruckTrooper5 = xActor.GetIsTruckTrooper5();
    m_bIsTruckTrooper6 = xActor.GetIsTruckTrooper6();
    m_bIsCarDriver = xActor.GetIsCarDriver();
    m_bIsCarFrontPassenger = xActor.GetIsCarFrontPassenger();
    m_bIsCarBackPassenger1 = xActor.GetIsCarBackPassenger1();
    m_bIsCarBackPassenger2 = xActor.GetIsCarBackPassenger2();





    if (xActor.IsAIActor() && xActor.GetProjectBrain() && xActor.GetProjectBrain()->GetActorKnowledgeSystem() && xActor.GetProjectBrain()->GetActorKnowledgeSystem()->GetActorVisionSense()) {

        m_uCurrentAlertState = xActor.GetProjectBrain()->GetAlertState();
        m_uCurrentAITarget = xActor.GetProjectBrain()->GetBestTargetGuid();

        Asura_Hashed_List_ConstIt<Sniper2_ServerEntity_PlayerInfo> xIt(Sniper2_ServerEntity_PlayerInfo::GetList(), true);
        while (!xIt.Done()) {

            const Sniper2_ServerEntity_PlayerInfo *pxPlayer = xIt.GetCurrent();
            xIt.Next();

            float fVisionTimer = fSNIPER2_KNOWLEDGE_INVALID_TIMER;

            if (pxPlayer->GetPuppet()) {

                const Sniper2_Knowledge_System::TargetPriority &xTarget = xActor.GetProjectBrain()->GetActorKnowledgeSystem()->GetTargetPriority();
                const bool bIsSniper = pxPlayer->GetPlayerSlot() == SNIPER2_PLAYER_SNIPER;




                const bool bIgnoringPlayer = xTarget.m_iTargetingPriority == 1 && ((xTarget.m_uSpecificTargetGuid == pxPlayer->GetGuid() && xTarget.m_iTargetType == 1) || (xTarget.m_uTargetAllegiance == pxPlayer->GetPuppet()->GetAllegianceBPHashID() && xTarget.m_iTargetType == 0) || (bIsSniper && xTarget.m_iTargetType == 5) || (!bIsSniper && xTarget.m_iTargetType == 6));





                if (xActor.GetProjectBrain()->GetActorKnowledgeSystem()->IsPriorityTarget(pxPlayer->GetPuppetGuid()) || (xActor.GetProjectBrain()->GetCurrentTargetingInfo().m_uTargetGuid == pxPlayer->GetPuppetGuid() && !bIgnoringPlayer) || xTarget.m_iTargetingPriority == 2) {



                    const Sniper2_Knowledge *pxVisionKnowledge = xActor.GetProjectBrain()->GetActorKnowledgeSystem()->GetActorVisionSense()->GetVisionKnowledgeOfActor(pxPlayer->GetPuppetGuid());
                    if (pxVisionKnowledge != NULL) {

                        fVisionTimer = pxVisionKnowledge->m_fTimer;

                        switch (pxVisionKnowledge->m_uStateInformation) {
                        case Sniper2_Knowledge::STATE_INFO_NOT_SET:
                        case Sniper2_Knowledge::STATE_INFO_HISTORICAL: {







                            if (0.0f > fVisionTimer) {

                                fVisionTimer = fSNIPER2_KNOWLEDGE_INVALID_TIMER;
                            }

                            break;
                        }
                        case Sniper2_Knowledge::STATE_INFO_CURRENT: {


                            fVisionTimer = 0.0f;
                            break;
                        }
                        default: {




                            fVisionTimer = fSNIPER2_KNOWLEDGE_INVALID_TIMER;

                            break;
                        }


                        }
                    }
                }
            }

            if (fVisionTimer == fSNIPER2_KNOWLEDGE_INVALID_TIMER) {

                fVisionTimer = fMAX_VISION_TIMER;
            }

            SetPlayerVisionTimer(fVisionTimer, pxPlayer->GetGuid());


            const Sniper2_Knowledge *pxKnowledge = xActor.GetProjectBrain()->GetKnowledgeOfActor(pxPlayer->GetPuppetGuid());

            if (pxKnowledge != NULL && pxKnowledge->m_uStateInformation != Sniper2_Knowledge::STATE_INFO_NOT_SET && pxKnowledge->m_uStateInformation != Sniper2_Knowledge::STATE_INFO_DONT_CARE) {

                SetIsAwareOfPlayer(true, pxPlayer->GetGuid());

            } else {

                SetIsAwareOfPlayer(false, pxPlayer->GetGuid());
            }
        }
        m_bIsPlayerAtWindow = false;
        m_eStanceCoverTransition = SNIPER2_NUM_STANCES;
        m_bIsInitiallyAlerted = xActor.GetProjectBrain()->GetInitiallyAlerted();
    }
    else
    {
        SetPlayerVisionTimer(fMAX_VISION_TIMER, ASURA_GUID_UNREGISTERED);

        m_uCurrentAlertState = SNIPER2_ALERT_STATE_PASSIVE;




        m_bMaskSounds = !xActor.ShouldAllowSounds();
        m_bIsPlayerAtWindow = xActor.IsPlayerAtWindow();
        m_eStanceCoverTransition = xActor.GetStanceCoverTransitionPending();
        m_bIsInitiallyAlerted = false;
    }

    m_fIncapacitationEndTime = 0.0f;
    m_fResuscitationEndTime = 0.0f;
    if (m_bIncapacitated) {

        m_fIncapacitationEndTime = Asura_Timers::GetServerAbsoluteTime() + xActor.GetIncapacitatedTimer();
    }
    if (m_bBeingResuscitated) {

        m_fResuscitationEndTime = Asura_Timers::GetServerAbsoluteTime() + xActor.GetResuscitationTimer();
    }


    ASURA_ASSERT(m_fClientPosAndOriTime < 65535.0f, "GetClientPosAndOriTime too high");
    ASURA_ASSERT(m_fClientPosAndOriTime >= 0.f, "GetClientPosAndOriTime negative!");

}

// match: 0x015456E0
// Sniper2_Message_Actor_ClientUpdate::GetPlayerVisionTimer
float Sniper2_Message_Actor_ClientUpdate::GetPlayerVisionTimer(unsigned int uPlayer) const
{
    switch (uPlayer) {
    case 1000: {


        return m_fVisionTimer_Player1 * fMAX_VISION_TIMER;
    }
    case 1001: {

        return m_fVisionTimer_Player2 * fMAX_VISION_TIMER;
    }
    default: {




        return fMAX_VISION_TIMER;
    }
    }
}
// match: 0x01545780
void Sniper2_Message_Actor_ClientUpdate::SetPlayerVisionTimer(float fTimer, unsigned int uPlayer)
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
// match: 0x015458E0
void Sniper2_Message_Actor_ClientUpdate::SetIsAwareOfPlayer(bool bAware, unsigned int uPlayer)
{
    switch (uPlayer) {
    case 1000: {


        m_bIsAwareOfPlayer1 = bAware;
        break;
    }
    case 1001: {

        m_bIsAwareOfPlayer2 = bAware;
        break;
    }
    default: {


        ASURA_ASSERT(0, "Ai Awareness currently limited to 2 players.");
    }
    }

}
// match: 0x01545A10
// Sniper2_Message_Actor_ClientUpdate::RegisterFields
bool Sniper2_Message_Actor_ClientUpdate::RegisterFields(unsigned short usMsgID, unsigned short usEntityClassification)
{

    if (usMsgID == ASURA_MSG_CLIENTUPDATE) {

        ASURA_ASSERT(!Asura_NetMsg::FindNetMsgObject( usMsgID, usEntityClassification ), "already exists");

        unsigned char ucNumFields = GetNumFields();

        Asura_NetMsg *pxNetMsg = new Asura_NetMsg(usMsgID, usEntityClassification, ucNumFields, sizeof(Sniper2_Message_Actor_ClientUpdate));
        RegisterFields(pxNetMsg);
        pxNetMsg->EndRegistration();
        return true;
    }

    return false;
}
// match: 0x01545C40
void Sniper2_Message_Actor_ClientUpdate::RegisterFields(Asura_NetMsg *pxNetMsg)
{
    PARENT::RegisterFields(pxNetMsg);

    Sniper2_Message_Actor_ClientUpdate xDummy;

    Axon_Gamescene_AnimSequenceData::RegisterFields(pxNetMsg, SNIPER2_NETMSG_OFFSET(xDummy, m_xAnimSequenceData));

    pxNetMsg->RegisterFloatFieldBits("m_xAimDirection.x", Asura_FieldType_CompressedFloat, SNIPER2_NETMSG_OFFSET(xDummy, m_xAimDirection.x), 32u, 8u, -1.0f, 1.0f, 1, Asura_Threshold_AnyChange, 0.01f);
    pxNetMsg->RegisterFloatFieldBits("m_xAimDirection.y", Asura_FieldType_CompressedFloat, SNIPER2_NETMSG_OFFSET(xDummy, m_xAimDirection.y), 32u, 8u, -1.0f, 1.0f, 1, Asura_Threshold_AnyChange, 0.01f);
    pxNetMsg->RegisterFloatFieldBits("m_xAimDirection.z", Asura_FieldType_CompressedFloat, SNIPER2_NETMSG_OFFSET(xDummy, m_xAimDirection.z), 32u, 8u, -1.0f, 1.0f, 1, Asura_Threshold_AnyChange, 0.01f);

    pxNetMsg->RegisterFloatFieldBits("m_xMovementDirection.x", Asura_FieldType_CompressedFloat, SNIPER2_NETMSG_OFFSET(xDummy, m_xMovementDirection.x), 32u, 8u, -1.0f, 1.0f, 1, Asura_Threshold_AnyChange, 0.01f);
    pxNetMsg->RegisterFloatFieldBits("m_xMovementDirection.y", Asura_FieldType_CompressedFloat, SNIPER2_NETMSG_OFFSET(xDummy, m_xMovementDirection.y), 32u, 8u, -1.0f, 1.0f, 1, Asura_Threshold_AnyChange, 0.01f);
    pxNetMsg->RegisterFloatFieldBits("m_xMovementDirection.z", Asura_FieldType_CompressedFloat, SNIPER2_NETMSG_OFFSET(xDummy, m_xMovementDirection.z), 32u, 8u, -1.0f, 1.0f, 1, Asura_Threshold_AnyChange, 0.01f);

    pxNetMsg->RegisterIntFieldBits("m_eMovementSpeed", Asura_FieldType_uint_bits, SNIPER2_NETMSG_OFFSET(xDummy, m_eMovementSpeed), 32u, Asura_Maths::GetCeilLog2(SNIPER2_MOVESPEED_END), 1, Asura_Threshold_AnyChange);
    pxNetMsg->RegisterIntFieldBits("m_eCoverState", Asura_FieldType_uint_bits, SNIPER2_NETMSG_OFFSET(xDummy, m_eCoverState), 32u, Asura_Maths::GetCeilLog2(SNIPER2_NUM_COVER_STATES), 1, Asura_Threshold_AnyChange);

    pxNetMsg->RegisterBitfieldFieldBits("m_uActorFlags", Asura_FieldType_uint_Bitfield, SNIPER2_NETMSG_OFFSET(xDummy, m_uActorFlags), 32u, 25u, 0, Asura_Threshold_AnyChange, NULL);
    pxNetMsg->RegisterBitfieldFieldBits("m_uVehiclePassengerFlags", Asura_FieldType_uint_Bitfield, SNIPER2_NETMSG_OFFSET(xDummy, m_uVehiclePassengerFlags), 32u, 13u, 0, Asura_Threshold_AnyChange, NULL);

    pxNetMsg->RegisterIntFieldBits("m_eGroundType", Asura_FieldType_uint_bits, SNIPER2_NETMSG_OFFSET(xDummy, m_eGroundType), 8u, Asura_Maths::GetCeilLog2(Sniper2_Actor_PhysicsObjectHandler::GT_COUNT), 1, Asura_Threshold_AnyChange);

    pxNetMsg->RegisterFloatFieldBits("m_fClientPosAndOriTime", Asura_FieldType_CompressedFloat, SNIPER2_NETMSG_OFFSET(xDummy, m_fClientPosAndOriTime), 32u, 26u, 0.0f, 65535.0f, 1, Asura_Threshold_AnyChange, 0.001f);

    pxNetMsg->RegisterField("m_uPlayerInfoGuid", Asura_FieldType_Guid, SNIPER2_NETMSG_OFFSET(xDummy, m_uPlayerInfoGuid), 32u, 1, Asura_Threshold_AnyChange, 0.0f);

    pxNetMsg->RegisterIntFieldBits("m_uCurrentAlertState", Asura_FieldType_uint_bits, SNIPER2_NETMSG_OFFSET(xDummy, m_uCurrentAlertState), 32u, Asura_Maths::GetCeilLog2(SNIPER2_ALERT_STATE_NUM_ENTRIES), 1, Asura_Threshold_AnyChange);
    pxNetMsg->RegisterFloatFieldBits("m_fVisionTimer_Player1", Asura_FieldType_CompressedFloat, SNIPER2_NETMSG_OFFSET(xDummy, m_fVisionTimer_Player1), 32u, 8u, -1.0f, 1.0f, 1, Asura_Threshold_AnyChange, 0.01f);
    pxNetMsg->RegisterFloatFieldBits("m_fVisionTimer_Player2", Asura_FieldType_CompressedFloat, SNIPER2_NETMSG_OFFSET(xDummy, m_fVisionTimer_Player2), 32u, 8u, -1.0f, 1.0f, 1, Asura_Threshold_AnyChange, 0.01f);
    pxNetMsg->RegisterField("m_uForcedFidgetTemplateOverride", Asura_FieldType_uint, SNIPER2_NETMSG_OFFSET(xDummy, m_uForcedFidgetTemplateOverride), 32u, 1, Asura_Threshold_AnyChange, 0.0f);
    pxNetMsg->RegisterField("m_uCurrentAITarget", Asura_FieldType_Guid, SNIPER2_NETMSG_OFFSET(xDummy, m_uCurrentAITarget), 32u, 1, Asura_Threshold_AnyChange, 0.0f);



    pxNetMsg->RegisterFloatFieldBits("m_fIncapacitationEndTime", Asura_FieldType_CompressedFloat, SNIPER2_NETMSG_OFFSET(xDummy, m_fIncapacitationEndTime), 32u, 26u, 0.0f, 65535.0f, 1, Asura_Threshold_AnyChange, 0.001f);
    pxNetMsg->RegisterFloatFieldBits("m_fResuscitationEndTime", Asura_FieldType_CompressedFloat, SNIPER2_NETMSG_OFFSET(xDummy, m_fResuscitationEndTime), 32u, 26u, 0.0f, 65535.0f, 1, Asura_Threshold_AnyChange, 0.001f);
}







// match: 0x015463B0
// Sniper2_Message_ActorPlayerCommands::Sniper2_Message_ActorPlayerCommands
Sniper2_Message_ActorPlayerCommands::Sniper2_Message_ActorPlayerCommands(const Sniper2_ClientEntity_Actor &xActor)
{
    FillActor(xActor);
}
// match: 0x01546440
Sniper2_Message_ActorPlayerCommands::Sniper2_Message_ActorPlayerCommands(Asura_BitUnpacker &xUnpacker)
{
    Unpack(xUnpacker);
}
// match: 0x015464D0
void Sniper2_Message_ActorPlayerCommands::FillActor(const Sniper2_ClientEntity_Actor &xActor)
{

    Asura_AVector3 xAVector;

    xActor.GetAimDirection(xAVector);
    m_xAimDirection = xAVector;

    xActor.GetCurrentVelocity(m_xVelocity);
    m_xPosition = xActor.GetCurrentPosition();
    m_xOrientation.FromMatrix(xActor.GetCurrentOrientation());


    m_eMovementSpeed = xActor.GetMovementSpeed();
    m_eCoverState = xActor.GetActorCoverState();

    m_bCrouching = xActor.IsCrouching();
    m_bProne = xActor.IsProned();
    m_bIncapacitated = xActor.IsIncapacitated();

    m_bAiming = xActor.IsAiming();
    m_bFalling = xActor.IsFalling();
    m_bIsUsingBinoculars = xActor.IsLookingThroughBins();

    m_bIsIdleForFidget = xActor.IsIdleForFidget();
    m_bAtWindow = xActor.IsAtWindow();
    m_eStanceCoverTransition = xActor.GetStanceCoverTransitionPending();
}
// match: 0x01546980
void Sniper2_Message_ActorPlayerCommands::Pack(Asura_BitPacker &xPacker) const
{
    Sniper2_Compression::PackUnitVector(xPacker, m_xAimDirection);
    Sniper2_Compression::PackVector(xPacker, m_xVelocity);
    Sniper2_Compression::PackPositionVector(xPacker, m_xPosition);
    Sniper2_Compression::PackQuat(xPacker, m_xOrientation);

    Sniper2_Compression::PackUIntBits(xPacker, m_eMovementSpeed, 2u);
    Sniper2_Compression::PackUIntBits(xPacker, m_eCoverState, 4u);

    Sniper2_Compression::PackBool(xPacker, m_bCrouching);
    Sniper2_Compression::PackBool(xPacker, m_bProne);
    Sniper2_Compression::PackBool(xPacker, m_bIncapacitated);

    Sniper2_Compression::PackBool(xPacker, m_bAiming);
    Sniper2_Compression::PackBool(xPacker, m_bFalling);
    Sniper2_Compression::PackBool(xPacker, m_bIsUsingBinoculars);

    Sniper2_Compression::PackBool(xPacker, m_bIsIdleForFidget);
    Sniper2_Compression::PackBool(xPacker, m_bAtWindow);
    Sniper2_Compression::PackUIntBits(xPacker, m_eStanceCoverTransition, 3u);
}
// match: 0x01546B40
void Sniper2_Message_ActorPlayerCommands::Unpack(Asura_BitUnpacker &xUnpacker)
{
    Sniper2_Compression::UnpackUnitVector(xUnpacker, m_xAimDirection);
    Sniper2_Compression::UnpackVector(xUnpacker, m_xVelocity);
    Sniper2_Compression::UnpackPositionVector(xUnpacker, m_xPosition);
    Sniper2_Compression::UnpackQuat(xUnpacker, m_xOrientation);

    unsigned int uTemp;
    Sniper2_Compression::UnpackUIntBits(xUnpacker, uTemp, 2u);
    m_eMovementSpeed = static_cast<Sniper2_MovementSpeed>(uTemp);
    Sniper2_Compression::UnpackUIntBits(xUnpacker, uTemp, 4u);
    m_eCoverState = static_cast<Sniper2_CoverState>(uTemp);

    Sniper2_Compression::UnpackBool(xUnpacker, m_bCrouching);
    Sniper2_Compression::UnpackBool(xUnpacker, m_bProne);
    Sniper2_Compression::UnpackBool(xUnpacker, m_bIncapacitated);

    Sniper2_Compression::UnpackBool(xUnpacker, m_bAiming);
    Sniper2_Compression::UnpackBool(xUnpacker, m_bFalling);
    Sniper2_Compression::UnpackBool(xUnpacker, m_bIsUsingBinoculars);

    Sniper2_Compression::UnpackBool(xUnpacker, m_bIsIdleForFidget);
    Sniper2_Compression::UnpackBool(xUnpacker, m_bAtWindow);
    Sniper2_Compression::UnpackUIntBits(xUnpacker, uTemp, 3u);
    m_eStanceCoverTransition = static_cast<Sniper2_ActorStance>(uTemp);
}
