#include "Actor/Sniper2_Actor_MoveTestsHandler.h"
#include "Actor/Sniper2_Actor_AnimationHandler.h"
#include "Actor/Sniper2_Actor_HUDHandler.h"
#include "Actor/Sniper2_Actor_InputHandler.h"
#include "Actor/Sniper2_Actor_PhysicsObjectHandler.h"
#include "Animation/Sniper2_Animation_BodyRig.h"
#include "Blueprint/Asura_Blueprint_System.h"
#include "Blueprint/Sniper2_Blueprint_HashIDs.h"
#include "Camera/Sniper2_Actor_Camera.h"
#include "Core/Asura_LOS.h"
#include "Core/Sniper2_LOS.h"
#include "Debugging/Asura_DebugLineRender.h"
#include "Core/Sniper2_Settings.h"
#include "Entity/Triggers/Sniper2_ClientEntity_Airlock.h"
#include "Entity/Container/Sniper2_ClientEntity_Container.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ServerEntity_Actor.h"
#include "Entity/PhysicalObject/Moves/Sniper2_Moves.h"
#include "Entity/PhysicalObject/PhysicsObject/Sniper2_ClientEntity_PhysicsObject.h"
#include "Entity/PhysicalObject/Turret/Sniper2_ClientEntity_Turret.h"
#include "Interface/Asura_CommandConsole.h"
#include "Inventory/Items/Weapons/Sniper2_InventoryWeapon_RangedWeapon.h"
#include "Physics/Asura_Physics.h"
#include "Physics/Asura_Physics_MovementQuery.h"
#include "Physics/Asura_Physics_RigidBody.h"
#include "Physics/Sniper2_Collision_Descriptor.h"
// data: 0x01A3982C
bool Sniper2_Actor_MoveTestsHandler::s_bContextMovePrompted = true;
// data: 0x01E67E78
bool Sniper2_Actor_MoveTestsHandler::s_bContextParamInitialised = false;
// data: 0x01A39830
float Sniper2_Actor_MoveTestsHandler::s_fObjectDetectionBoxesGap = 0.5f;
// data: 0x01A39834
float Sniper2_Actor_MoveTestsHandler::s_fObjectDetectionBoxesWidth = 0.1f;
// data: 0x01A39838
float Sniper2_Actor_MoveTestsHandler::s_fObjectDetectionBoxesDepth = 0.25f;
// data: 0x01A3983C
float Sniper2_Actor_MoveTestsHandler::s_fLookAheadDistance = 0.75f;
// data: 0x01A39840
float Sniper2_Actor_MoveTestsHandler::s_fClimbHeight = 2.0f;
// data: 0x01A39844
float Sniper2_Actor_MoveTestsHandler::s_fBigClimbHeight = 2.5f;
// data: 0x01A39848
float Sniper2_Actor_MoveTestsHandler::s_fMantleVaultHeight = 1.0f;
// data: 0x01A3984C
float Sniper2_Actor_MoveTestsHandler::s_fMinVaultThickness = 0.3f;
// data: 0x01A39850
float Sniper2_Actor_MoveTestsHandler::s_fMaxVaultThickness = 0.5f;
// data: 0x01A39854
float Sniper2_Actor_MoveTestsHandler::s_fMaxAtWindowThickness = 0.75f;
// data: 0x01A39858
float Sniper2_Actor_MoveTestsHandler::s_fAtWindowRightOffset = 0.25f;
// data: 0x01A3985C
float Sniper2_Actor_MoveTestsHandler::s_fMinMantleDepth = 1.0f;
// data: 0x01A39860
float Sniper2_Actor_MoveTestsHandler::s_fMinMantleWidth = 1.0f;
// data: 0x01A39864
float Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric = 0.1f;
// data: 0x01A39868
float Sniper2_Actor_MoveTestsHandler::s_fCoverDetectionDistanceFront = 1.5f;
// data: 0x01A3986C
float Sniper2_Actor_MoveTestsHandler::s_fCoverDetectionDistanceBack = 1.0f;
// data: 0x01A39870
float Sniper2_Actor_MoveTestsHandler::s_fCoverDirectionalExitHoldTimer = 0.5f;
// data: 0x01A39874
float Sniper2_Actor_MoveTestsHandler::s_fCoverExitDistance = 1.0f;
// data: 0x01A39878
float Sniper2_Actor_MoveTestsHandler::s_fCoverFaceSideOffset = 0.1f;
// data: 0x01A3987C
float Sniper2_Actor_MoveTestsHandler::s_fDistanceToCover = 0.56f;
// data: 0x01A39880
float Sniper2_Actor_MoveTestsHandler::s_fEmergeTopOffset = 0.34f;
// data: 0x01A39884
float Sniper2_Actor_MoveTestsHandler::s_fEmergeRightOffset = 0.3f;
// data: 0x01A39888
float Sniper2_Actor_MoveTestsHandler::s_fEmergeLeftOffset = 0.3f;
// data: 0x01A3988C
float Sniper2_Actor_MoveTestsHandler::s_fCoverMinimumHeight = 1.0f;
// data: 0x01A39890
float Sniper2_Actor_MoveTestsHandler::s_fCoverMinimumWidth = 1.0f;
// data: 0x01A39894
float Sniper2_Actor_MoveTestsHandler::s_fSprintLookDistance = 2.5f;
// data: 0x01A39898
float Sniper2_Actor_MoveTestsHandler::s_fDoorFrameSize = 1.5f;
// data: 0x01A3989C
float Sniper2_Actor_MoveTestsHandler::s_fTripMineHookHeight = 0.2f;
// data: 0x01A398A0
float Sniper2_Actor_MoveTestsHandler::s_fTripMineWidth = 0.05f;
// data: 0x01A398A4
float Sniper2_Actor_MoveTestsHandler::s_fNoRetestAngleLimit = 0.174533f;
float Sniper2_Actor_MoveTestsHandler::s_fVerticalityAngleLimit = Asura_Maths::Deg90 - 0.0872664601f;
float Sniper2_Actor_MoveTestsHandler::s_fConvexCornerAngleMin = Asura_Maths::Deg180 - 2.3567946f;
float Sniper2_Actor_MoveTestsHandler::s_fConvexCornerAngleMax = Asura_Maths::Deg180 - 3.10668612f;
float Sniper2_Actor_MoveTestsHandler::s_fConcaveCornerAngleLimit = Asura_Maths::Deg180 - 1.30899704f;
float Sniper2_Actor_MoveTestsHandler::s_fSlopeAngleLimit = Asura_Maths::Deg90 / 2.0f;
float Sniper2_Actor_MoveTestsHandler::s_fStandingHeight = 1.8f;
float Sniper2_Actor_MoveTestsHandler::s_fCrouchHeight = 1.4f;
float Sniper2_Actor_MoveTestsHandler::s_fProneHeightCheck = 1.0f;
unsigned int Sniper2_Actor_MoveTestsHandler::s_uIncapacitatedPickupLeftBlueprint = 0u;
unsigned int Sniper2_Actor_MoveTestsHandler::s_uIncapacitatedPickupRightBlueprint = 0u;
float Sniper2_Actor_MoveTestsHandler::s_fIncapacitatedPickupLeftOffsetX = 0.0f;
float Sniper2_Actor_MoveTestsHandler::s_fIncapacitatedPickupLeftOffsetZ = 0.0f;
float Sniper2_Actor_MoveTestsHandler::s_fIncapacitatedPickupRightOffsetX = 0.0f;
float Sniper2_Actor_MoveTestsHandler::s_fIncapacitatedPickupRightOffsetZ = 0.0f;
Asura_Bounding_Box Sniper2_Actor_MoveTestsHandler::s_xCoverPosture;
float Sniper2_Actor_MoveTestsHandler::s_fStealthKillMaxDistance = 1.5f;
float Sniper2_Actor_MoveTestsHandler::s_fStealthKillBehindAngle = Asura_Maths::Deg90 / 2.0f;
float Sniper2_Actor_MoveTestsHandler::s_fStealthKillFacingAngle = Asura_Maths::Deg90 / 2.0f;
float Sniper2_Actor_MoveTestsHandler::s_fDiveToProneCheckDistance = 2.1f;
float Sniper2_Actor_MoveTestsHandler::s_fProneElbowOffset = 0.9f;
float Sniper2_Actor_MoveTestsHandler::s_fProneAnkleOffset = 1.0f;
float Sniper2_Actor_MoveTestsHandler::s_fCoverWallFloorMaxAngle = Asura_Maths::DegToRad(105.0f);
float Sniper2_Actor_MoveTestsHandler::s_fCoverFrontAngleRange = Asura_Maths::Deg180;
int Sniper2_Actor_MoveTestsHandler::s_iCoverTestNumSteps = 8;
float Sniper2_Actor_MoveTestsHandler::s_fCoverDirExitAngleLimit = Asura_Maths::Deg180 / 6.0f;
float Sniper2_Actor_MoveTestsHandler::s_fCoverInSituAngleLimitLeft = Asura_Maths::Deg180 / 6.0f;
float Sniper2_Actor_MoveTestsHandler::s_fCoverInSituAngleLimitRight = Asura_Maths::Deg180 / 6.0f;
float Sniper2_Actor_MoveTestsHandler::s_fCoverInSituAngleLimitPeekLeft = Asura_Maths::Deg180 / 6.0f;
float Sniper2_Actor_MoveTestsHandler::s_fCoverInSituAngleLimitPeekRight = Asura_Maths::Deg180 / 6.0f;
float Sniper2_Actor_MoveTestsHandler::s_fCoverFaceMiddleLimit = Asura_Maths::DegToRad(10.0f);
float Sniper2_Actor_MoveTestsHandler::s_fTurretMaxDistance = 2.5f;
float Sniper2_Actor_MoveTestsHandler::s_fTurretBehindAngle = Asura_Maths::Deg90 / 3.0f;
float Sniper2_Actor_MoveTestsHandler::s_fTurretFacingAngle = Asura_Maths::Deg90 / 4.0f;
unsigned int Sniper2_Actor_MoveTestsHandler::s_uCurrentColour = 0xFFFFFFFFu;
unsigned short Sniper2_Actor_MoveTestsHandler::s_usBaseFlagsIgnore = 0x0904;
Asura_AVector3 Sniper2_Actor_MoveTestsHandler::s_xTurretSettle(0.103f, 0.0f, 0.009f);
Asura_AVector3 Sniper2_Actor_MoveTestsHandler::s_xTurretSmallTurn(0.296f, 0.0f, 0.079f);
Asura_AVector3 Sniper2_Actor_MoveTestsHandler::s_xTurretBigTurn(0.512f, 0.0f, 0.296f);

// data: 0x01A398D8
unsigned int Sniper2_Actor_MoveTestsHandler::s_uMoveColours[34] = {
    0, 0xFF00FF00, 0xFFFF00FF, 0xFF0000FF, 0xFF00FFFF, 0,
    0, 0xFF884400, 0, 0, 0, 0,
    0, 0xFF888888, 0, 0xFF0000FF, 0xFF00FF00, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0
};
#pragma warning(disable: 4702 4700 4189 4100 4101 4701 4127 4244)

static const float fSNIPER2_INPUT_DEADZONE = 0.1f;
static const float fSNIPER2_INPUT_MEDIUM_MOVEMENT_SPEED_THRESHOLD = 0.8f;
// data: 0x01A08498
const float fINVALID_MEASUREMENT = 999.0f;
// data: 0x01A0849C
const float fTRIPE_MINE_LOOKAHEAD = 25.0f;
// data: 0x01A084A0
const float fARM_RAISED_ADDON = 0.6f;
// data: 0x01A084A4
const float fCODE_METRIC_SAFETY = 0.01f;
// data: 0x01A084A8
const float fMQ_BS_RADIUS = 0.001f;

// data: 0x01A39960
float dbg_fPickupDeadBodyDistance = 2.0f;
// data: 0x01A39964
float dbg_fDeadBodyCosAngle = 0.5f;
// data: 0x01A39968
float dbg_fRagdollMaxDistanceToFloor = 1.0f;

// data: 0x01A3996C
float dvs_fSniper2_ForwardMovementThreshold = 0.01f;
// data: 0x01A39970
float dvs_fSniper2_MinDeflectionDPForThreshold = 0.7f;
// data: 0x01A39974
float dvs_fSniper2_DeflectedMovementThreshold = 0.0001f;
// data: 0x01A39978
float dvs_fSniper2_MinSprintDeflectionDP = 0.7f;
// data: 0x01A3997C
float dvs_fSniper2_MaxDeflectionDP = 0.1f;
// data: 0x01A39980
float dvs_fSniper2_MaxDeflectionDPSlow = 0.7f;
// data: 0x01E67E79
bool dvs_bStealthKillUpperBodyTest = false;
// data: 0x01A39984
float dvs_fTurretTestOffset = 0.5f;















// match: 0x0171CD30
// Sniper2_Actor_MoveTestsHandler::Sniper2_Actor_MoveTestsHandler
Sniper2_Actor_MoveTestsHandler::Sniper2_Actor_MoveTestsHandler(Sniper2_ClientEntity_Actor *pxOwner)
    : m_xOwner(*pxOwner), m_xMovePosition(0.0f, 0.0f, 0.0f), m_xMoveDirection(0.0f, 0.0f, 0.0f), m_uMoveBlueprint(0), m_eMoveType(SNIPER2_NONE), m_eCoverMoveType(SNIPER2_NONE), m_xCoverMovePosition(0.0f, 0.0f, 0.0f), m_xCoverMoveDirection(0.0f, 0.0f, 0.0f), m_xCoverBoundMovement(0.0f, 0.0f, 0.0f), m_xPosForTests(0.0f, 0.0f, 0.0f), m_xDirForTests(0.0f, 0.0f, 0.0f), m_xOriForTests(Asura_Maths::IdentityMatrix3x3), m_xMovingDir(0.0f, 0.0f, 0.0f), m_xLookDir(0.0f, 0.0f, 0.0f), m_xFacingDir(0.0f, 0.0f, 0.0f), m_uActorSummaryBits(0), m_eMoveSpeedForTests(SNIPER2_MOVESPEED_END), m_uMoveTestsBits(0), m_fExitCoverHoldTimer(0.0f)
{

    m_xRightSideCorner.m_xTargetNormal = Asura_Maths::ZeroVector3;
    m_xRightSideCorner.m_xOriginNormal = Asura_Maths::ZeroVector3;
    m_xRightSideCorner.m_xTargetPosition = Asura_Maths::ZeroVector3;
    m_xLeftSideCorner.m_xTargetNormal = Asura_Maths::ZeroVector3;
    m_xLeftSideCorner.m_xOriginNormal = Asura_Maths::ZeroVector3;
    m_xLeftSideCorner.m_xTargetPosition = Asura_Maths::ZeroVector3;

    if (pxOwner)
    {
        m_uEntityToIgnore = m_xOwner.GetGuid();
        m_uExtraFlagsToIgnore = 0;
        if (m_xOwner.IsAIActor() || (m_xOwner.IsPlayerOnGS2() && Sniper2_Settings::GetIsServer()))
        {
            Sniper2_ServerEntity_Actor *pxServerActor = Sniper2_ServerEntity_Actor::FindEntity(m_xOwner.GetGuid());

            if (pxServerActor)
            {
                if (pxServerActor->GetPhysicsObjectHandler())
                {
                    if (pxServerActor->GetPhysicsObjectHandler()->GetPhysicsObject())
                    {
                        m_xOwnerPhysHandle = pxServerActor->GetPhysicsObjectHandler()->GetPhysicsObject()->GetHandle();
                    }
                }
            }
        }
        else
        {
            m_xOwnerPhysHandle = m_xOwner.GetPhysicsObjectHandler()->GetPhysicsObject()->GetHandle();
        }
    }
}
// match: 0x0171D290
void Sniper2_Actor_MoveTestsHandler::Initialise(bool bForce)
{
    if (!s_bContextParamInitialised || bForce)
    {
        Asura_Blueprint *pxBlue = Asura_Blueprint_System::GetBlueprintByHashID(0x43563E73, 0x090A20D2);


        if (pxBlue)
        {
            s_fObjectDetectionBoxesGap = pxBlue->GetParameterAsFloat(0x832DE77, 0.0f);
            s_fObjectDetectionBoxesWidth = pxBlue->GetParameterAsFloat(0xC7DA1927, 0.0f);
            s_fObjectDetectionBoxesDepth = pxBlue->GetParameterAsFloat(0xC6CCB624, 0.0f);
            s_fLookAheadDistance = pxBlue->GetParameterAsFloat(0xA76A653, 0.0f);
            s_fClimbHeight = pxBlue->GetParameterAsFloat(0x2F215C99, 0.0f);
            s_fBigClimbHeight = pxBlue->GetParameterAsFloat(0xD1FDCED0, 0.0f);
            s_fMantleVaultHeight = pxBlue->GetParameterAsFloat(0xDCB95A46, 0.0f);
            s_fMinVaultThickness = pxBlue->GetParameterAsFloat(0xF2D41E7A, 0.0f);
            s_fMaxVaultThickness = pxBlue->GetParameterAsFloat(0x8635EF0C, 0.0f);
            s_fMaxAtWindowThickness = pxBlue->GetParameterAsFloat(0xC12D28FD, 0.0f);
            s_fAtWindowRightOffset = pxBlue->GetParameterAsFloat(0x30E87953, 0.0f);
            s_fMinMantleDepth = pxBlue->GetParameterAsFloat(0xFC9E45AD, 0.0f);
            s_fMinMantleWidth = pxBlue->GetParameterAsFloat(0xFB90E2AA, 0.0f);
            s_fAllowanceFromMetric = pxBlue->GetParameterAsFloat(0x7BCD6395, 0.0f);
            s_fCoverDetectionDistanceFront = pxBlue->GetParameterAsFloat(0xA1461D0, 0.0f);
            s_fCoverDetectionDistanceBack = pxBlue->GetParameterAsFloat(0x6E61FE9B, 0.0f);
            s_fCoverDirectionalExitHoldTimer = pxBlue->GetParameterAsFloat(0xDF3109C6, 0.0f);
            s_fCoverFaceSideOffset = pxBlue->GetParameterAsFloat(0xB4D1B25C, 0.0f);
            s_fCoverMinimumHeight = pxBlue->GetParameterAsFloat(0xB37DC800, 0.0f);
            s_fCoverMinimumWidth = pxBlue->GetParameterAsFloat(0x71FA37CD, 0.0f);
            s_fEmergeTopOffset = pxBlue->GetParameterAsFloat(0x2B1C0125, 0.0f);
            s_fEmergeRightOffset = pxBlue->GetParameterAsFloat(0x8B8138BE, 1.0f);
            s_fEmergeLeftOffset = pxBlue->GetParameterAsFloat(0x2709662D, 1.5f);
            s_fSprintLookDistance = pxBlue->GetParameterAsFloat(0x4009FF57, 0.0f);
            s_fDoorFrameSize = pxBlue->GetParameterAsFloat(0x118984C4, 0.0f);
            s_fTripMineHookHeight = pxBlue->GetParameterAsFloat(0x9DE4201D, 0.0f);
            s_fTripMineWidth = pxBlue->GetParameterAsFloat(0xD88B34BF, 0.0f);
            s_fStandingHeight = pxBlue->GetParameterAsFloat(0xB126C47F, 0.0f);
            s_fCrouchHeight = pxBlue->GetParameterAsFloat(0x81833C4D, 0.0f);
            s_fProneHeightCheck = pxBlue->GetParameterAsFloat(0x80B9BB2B, 0.0f);
            s_fProneElbowOffset = pxBlue->GetParameterAsFloat(0x4ACCEFCA, 0.0f);
            s_fProneAnkleOffset = pxBlue->GetParameterAsFloat(0xE1C24536, 0.0f);
            s_uIncapacitatedPickupLeftBlueprint = pxBlue->GetParameterAsHash(0x8318E217, 0u);
            s_uIncapacitatedPickupRightBlueprint = pxBlue->GetParameterAsHash(0xE059C20C, 0u);
            s_fStealthKillMaxDistance = pxBlue->GetParameterAsFloat(0xAB86DE0E, 0.0f);
            s_fStealthKillBehindAngle = Asura_Maths::DegToRad(pxBlue->GetParameterAsFloat(0x2A0EFA7B, 0.0f));
            s_fStealthKillFacingAngle = Asura_Maths::DegToRad(pxBlue->GetParameterAsFloat(0xCC445FDB, 0.0f));
            s_fDiveToProneCheckDistance = pxBlue->GetParameterAsFloat(0xFE9D1BB6, 0.0f);
            s_fNoRetestAngleLimit = Asura_Maths::DegToRad(pxBlue->GetParameterAsFloat(0x82CF1CD6, 0.0f));
            s_fSlopeAngleLimit = Asura_Maths::DegToRad(pxBlue->GetParameterAsFloat(0x857488BB, 0.0f));
            s_fVerticalityAngleLimit = Asura_Maths::DegToRad(pxBlue->GetParameterAsFloat(0x1E705D08, 0.0f));
            s_fConvexCornerAngleMin = Asura_Maths::DegToRad(pxBlue->GetParameterAsFloat(0x456F0463, 0.0f));
            s_fConvexCornerAngleMax = Asura_Maths::DegToRad(pxBlue->GetParameterAsFloat(0x456F0375, 0.0f));
            s_fConcaveCornerAngleLimit = Asura_Maths::DegToRad(pxBlue->GetParameterAsFloat(0x980F1CB4, 0.0f));
            s_fCoverWallFloorMaxAngle = Asura_Maths::DegToRad(pxBlue->GetParameterAsFloat(0x7E076694, 105.0f));
            s_fCoverFrontAngleRange = Asura_Maths::DegToRad(pxBlue->GetParameterAsFloat(0xFE4693A8, 0.0f));
            s_iCoverTestNumSteps = pxBlue->GetParameterAsInt(0xDE718751, 0);
            s_fCoverDirExitAngleLimit = Asura_Maths::DegToRad(pxBlue->GetParameterAsFloat(0x5BC7C4E7, 0.0f));
            s_fCoverInSituAngleLimitLeft = Asura_Maths::DegToRad(pxBlue->GetParameterAsFloat(0xAE93778E, 45.0f));
            s_fCoverInSituAngleLimitRight = Asura_Maths::DegToRad(pxBlue->GetParameterAsFloat(0x2431DB75, 45.0f));
            s_fCoverInSituAngleLimitPeekLeft = Asura_Maths::DegToRad(pxBlue->GetParameterAsFloat(0x5F54A7E9, 45.0f));
            s_fCoverInSituAngleLimitPeekRight = Asura_Maths::DegToRad(pxBlue->GetParameterAsFloat(0x8B96B67A, 45.0f));
            s_fCoverFaceMiddleLimit = Asura_Maths::DegToRad(pxBlue->GetParameterAsFloat(0x570F6C6D, 0.0f));
            s_fTurretMaxDistance = pxBlue->GetParameterAsFloat(0xB63C5BC6, 0.0f);
            s_fTurretBehindAngle = Asura_Maths::DegToRad(pxBlue->GetParameterAsFloat(0xE856E5C3, 0.0f));
            s_fTurretFacingAngle = Asura_Maths::DegToRad(pxBlue->GetParameterAsFloat(0x8A8C4B23, 0.0f));



            s_fConvexCornerAngleMin = Asura_Maths::Deg180 - s_fConvexCornerAngleMin;
            s_fConvexCornerAngleMax = Asura_Maths::Deg180 - s_fConvexCornerAngleMax;
            s_fConcaveCornerAngleLimit = Asura_Maths::Deg180 - s_fConcaveCornerAngleLimit;
            s_fCoverWallFloorMaxAngle = Asura_Maths::Deg180 - s_fCoverWallFloorMaxAngle;




            s_fVerticalityAngleLimit = Asura_Maths::Deg90 - s_fVerticalityAngleLimit;


            const Sniper2_Collision_Descriptor *pxDesc = Sniper2_Collision_Descriptor::GetDataByHash(0x49FB7D25);
            if (pxDesc && pxDesc->GetCollisionBox())
            {
                s_fDistanceToCover = Asura_Maths::Abs(pxDesc->GetCollisionBox()->GetBoundingBox().MinZ) + fCODE_METRIC_SAFETY;
                s_xCoverPosture = pxDesc->GetCollisionBox()->GetBoundingBox();
            }
            else
            {
                s_xCoverPosture.MinX = -0.3f;
                s_xCoverPosture.MaxX = 0.45f;
                s_xCoverPosture.MinZ = -0.375f;
                s_xCoverPosture.MaxZ = 0.5f;
                s_xCoverPosture.MinY = -1.0f;
                s_xCoverPosture.MaxY = 0.0f;
                ASURA_ASSERT(false, "Sniper2_Actor_MoveTestsHandler: Unable to get Actor cover posture, default distance to cover will be used");
            }




            const Asura_Blueprint *pxIncapBP = Asura_Blueprint_System::GetBlueprintByHashID(0x43563E73, s_uIncapacitatedPickupLeftBlueprint);
            if (pxIncapBP)
            {

                s_fIncapacitatedPickupLeftOffsetX = pxIncapBP->GetParameterAsFloat(0x4488FEC4, 0.0f);

                s_fIncapacitatedPickupLeftOffsetZ = pxIncapBP->GetParameterAsFloat(0x4488FEC6, 0.0f);
            }


            pxIncapBP = Asura_Blueprint_System::GetBlueprintByHashID(0x43563E73, s_uIncapacitatedPickupRightBlueprint);
            if (pxIncapBP)
            {

                s_fIncapacitatedPickupRightOffsetX = pxIncapBP->GetParameterAsFloat(0x4488FEC4, 0.0f);

                s_fIncapacitatedPickupRightOffsetZ = pxIncapBP->GetParameterAsFloat(0x4488FEC6, 0.0f);
            }

            s_bContextParamInitialised = true;

        }
        else
        {
            ASURA_ASSERT(false, "Sniper2_Actor_MoveTestsHandler: Unable to get ContextMoves_Param blueprint, default hardcoded values will be used!");
        }
    }
}
// match: 0x0171DF00
// Sniper2_Actor_MoveTestsHandler::~Sniper2_Actor_MoveTestsHandler
Sniper2_Actor_MoveTestsHandler::~Sniper2_Actor_MoveTestsHandler()
{
}
// match: 0x0171DF40
// Sniper2_Actor_MoveTestsHandler::AddConsoleVars
void Sniper2_Actor_MoveTestsHandler::AddConsoleVars()
{
    Asura_CommandConsole::AddVar(L"Sniper2.MoveTests.ForwardMovementThreshold", &dvs_fSniper2_ForwardMovementThreshold, 0.0f, 10.0f);
    Asura_CommandConsole::AddVar(L"Sniper2.MoveTests.MinDeflectionDPForThreshold", &dvs_fSniper2_MinDeflectionDPForThreshold, 0.0f, 10.0f);
    Asura_CommandConsole::AddVar(L"Sniper2.MoveTests.DeflectedMovementThreshold", &dvs_fSniper2_DeflectedMovementThreshold, 0.0f, 10.0f);
    Asura_CommandConsole::AddVar(L"Sniper2.MoveTests.MinSprintDeflectionDP", &dvs_fSniper2_MinSprintDeflectionDP, 0.0f, 10.0f);
    Asura_CommandConsole::AddVar(L"Sniper2.MoveTests.MaxDeflectionDP", &dvs_fSniper2_MaxDeflectionDP, 0.0f, 10.0f);
    Asura_CommandConsole::AddVar(L"Sniper2.MoveTests.MaxDeflectionDPSlow", &dvs_fSniper2_MaxDeflectionDPSlow, 0.0f, 10.0f);
    Asura_CommandConsole::AddVar(L"Sniper2.MoveTests.DoUpperBodySafetyForStealthKill", &dvs_bStealthKillUpperBodyTest);
    Asura_CommandConsole::AddVar(L"Sniper2.MoveTests.TurretTestOffset", &dvs_fTurretTestOffset, 0.0f, 1.0f);
}
// match: 0x0171E0C0
// Sniper2_Actor_MoveTestsHandler::UpdateActorData
void Sniper2_Actor_MoveTestsHandler::UpdateActorData()
{
    Asura_Matrix_3x3 xOri;
    m_xOwner.GetCameraPosAndOri(m_xPosForTests, xOri);
    m_xLookDir = Asura_Vector_3(xOri.e13, 0.0f, xOri.e33);
    m_xFacingDir = Asura_Vector_3(xOri.e13, 0.0f, xOri.e33);
    if (m_xOwner.GetInputHandler()) {
        m_xMovingDir = Asura_Vector_3(m_xOwner.GetInputHandler()->GetUnmodifiedInput());
        m_xMovingDir = m_xMovingDir * xOri;
    } else {
    }
    m_xMovingDir.y = 0.0f;
    m_uActorSummaryBits = m_uActorSummaryBits & 0xFFFFFDFF | (m_xOwner.IsInCover(false) & 1) << 9;
    m_uActorSummaryBits = m_uActorSummaryBits & 0xFFFFFFDF | (m_xOwner.IsProned() & 1) << 5;
    m_uActorSummaryBits = m_uActorSummaryBits & 0xFFFFFFEF | (m_xOwner.IsCrouching() & 1) << 4;
    m_uActorSummaryBits = m_uActorSummaryBits & 0xFFFFFFF7 | (m_xOwner.IsStandUp() & 1) << 3;
    if (m_xOwner.GetInputHandler()) {
        if (m_xOwner.GetInputHandler()->IsRunningAgainstWall()) {
            m_uActorSummaryBits = m_uActorSummaryBits & 0xFFFFFFF8 | m_xOwner.GetInputHandler()->GetInputSpeed() & 7;
            return;
        }
    }
    m_uActorSummaryBits = m_uActorSummaryBits & 0xFFFFFFF8 | m_xOwner.GetMovementSpeed() & 7;
}












// match: 0x0171E790
// Sniper2_Actor_MoveTestsHandler::Update
void Sniper2_Actor_MoveTestsHandler::Update()
{
    bool bDoUpdate;
    bool bJustExitedCover;
    const Sniper2_InventoryWeapon_RangedWeapon *pxCurrentWeapon;
    bool bUsingItem;
    bool bInputConsumed;
    if (m_xOwner.IsAIActor()) {
        return;
    }
    bDoUpdate = true;
    bJustExitedCover = false;
    bJustExitedCover = m_eCoverMoveType == SNIPER2_EXIT_COVER;
    m_eCoverMoveType = SNIPER2_NONE;
    if (!Sniper2_Actor_MoveTestsHandler::s_bContextMovePrompted) {
        if (m_xOwner.GetInputHandler()) {
            bDoUpdate = false;
        }
    }
    if (m_xOwner.GetInputHandler()) {
    }
    if (bDoUpdate && !bJustExitedCover) {
        if (!m_xOwner.IsMounted()) {
            if (!m_xOwner.IsPlayerOnGS2()) {
                m_xDirForTests = m_xFacingDir;
                Asura_Maths::OrientationFromDirection(m_xOriForTests, m_xDirForTests);
                m_uExtraFlagsToIgnore = 16384;
                if (m_xOwner.GetCurrentItem()) {
                    bUsingItem = m_xOwner.GetCurrentItem()->IsUsing(false);
                    if (!m_xOwner.GetCurrentItem()->IsUsing(false)) {
                        if (!m_xOwner.IsCarryingBody() && !bUsingItem) {
                            if (!m_xOwner.IsAiming()) {
                                if (m_xOwner.GetActorCamera()) {
                                    if (!m_xOwner.GetActorCamera()->GetCurrentMode()) {
                                        if (CanEnterCover()) {
                                            if (m_xOwner.GetInputHandler()) {
                                            }
                                            if (m_xOwner.GetStanceCoverTransitionPending() == SNIPER2_PRONE) {
                                                m_eCoverMoveType = SNIPER2_ENTER_COVER;
                                                if (m_xOwner.IsProned()) {
                                                    m_xOwner.SetStanceCoverTransitionPending(SNIPER2_PRONE);
                                                    m_xOwner.SetStance(SNIPER2_CROUCH, false);
                                                } else {
                                                    if (m_xOwner.IsStanceTransitioning()) {
                                                        if (!m_xOwner.WasProne()) {
                                                            m_xOwner.SetStanceCoverTransitionPending(SNIPER2_NUM_STANCES);
                                                            RequestMoveStart(true);
                                                            bDoUpdate = false;
                                                        }
                                                        if (bDoUpdate) {
                                                            if (!m_xOwner.IsProned()) {
                                                                if (m_xOwner.GetStanceCoverTransitionPending() != SNIPER2_NUM_STANCES) {
                                                                    bDoUpdate = false;
                                                                }
                                                                m_eMoveType = SNIPER2_NONE;
                                                                m_uMoveTestsBits = m_uMoveTestsBits & 0xFFFFFFFE;
                                                                m_uMoveTestsBits = m_uMoveTestsBits & 0xFFFFFFFD;
                                                                m_uMoveTestsBits = m_uMoveTestsBits & 0xFFFFFFDF;
                                                                m_uMoveTestsBits = m_uMoveTestsBits & 0xFFFFFFBF;
                                                                m_uMoveTestsBits = m_uMoveTestsBits & 0xFFFFFF7F;
                                                                pxCurrentWeapon = m_xOwner.GetCurrentWeapon();
                                                                if (pxCurrentWeapon != NULL) {
                                                                    if (!pxCurrentWeapon->IsIdling(true)) {
                                                                        if (pxCurrentWeapon->GetCurrentUsageType() == 1u) {
                                                                            if (m_xOwner.IsCarryingBody()) {
                                                                                m_uMoveTestsBits = m_uMoveTestsBits | 1;
                                                                                m_uMoveTestsBits = m_uMoveTestsBits | 2;
                                                                                m_uMoveTestsBits = m_uMoveTestsBits | 32;
                                                                                m_uMoveTestsBits = m_uMoveTestsBits | 64;
                                                                                m_uMoveTestsBits = m_uMoveTestsBits | 128;
                                                                            }
                                                                            m_uMoveTestsBits = m_uMoveTestsBits & 0xFFFFFDFF;
                                                                            m_xDirForTests = m_xMovingDir;
                                                                            Asura_Maths::OrientationFromDirection(m_xOriForTests, m_xDirForTests);
                                                                            m_uExtraFlagsToIgnore = 0;
                                                                            if (bDoUpdate) {
                                                                                if (!m_xOwner.IsMounted()) {
                                                                                    if (m_xOwner.GetActorCamera()) {
                                                                                        if (!m_xOwner.GetActorCamera()->GetCurrentMode()) {
                                                                                            m_xDirForTests = m_xFacingDir.operator-();
                                                                                            Asura_Maths::OrientationFromDirection(m_xOriForTests, m_xDirForTests);
                                                                                            m_uMoveTestsBits = m_uMoveTestsBits | 64;
                                                                                            m_uMoveTestsBits = m_uMoveTestsBits | 128;
                                                                                            DoAllChecks();
                                                                                            if (m_xOwner.IsCarryingBody()) {
                                                                                                m_xDirForTests = m_xFacingDir;
                                                                                                Asura_Maths::OrientationFromDirection(m_xOriForTests, m_xDirForTests);
                                                                                                CheckDropBody();
                                                                                            } else {
                                                                                                DoAllChecks();
                                                                                                if (m_eMoveType == SNIPER2_NONE) {
                                                                                                    Asura_Vector_3 xPreviousTestDir(m_xDirForTests);
                                                                                                    m_xDirForTests = m_xLookDir;
                                                                                                    Asura_Maths::OrientationFromDirection(m_xOriForTests, m_xDirForTests);
                                                                                                    DoAllChecks();
                                                                                                    if (m_eMoveType == SNIPER2_NONE && m_eMoveType == SNIPER2_NONE) {
                                                                                                        xPreviousTestDir = m_xDirForTests;
                                                                                                        m_xDirForTests = m_xFacingDir;
                                                                                                        Asura_Maths::OrientationFromDirection(m_xOriForTests, m_xDirForTests);
                                                                                                        DoAllChecks();
                                                                                                    }
                                                                                                }
                                                                                            }
                                                                                        }
                                                                                    }
                                                                                }
                                                                            }
                                                                            if (m_xOwner.GetInputHandler()) {
                                                                                if (!m_xOwner.GetInputHandler()->GetInteractControlConsumed()) {
                                                                                    bInputConsumed = false;
                                                                                    if (m_eMoveType != SNIPER2_NONE && m_eMoveType != SNIPER2_GRAB_BODY && m_eMoveType != SNIPER2_DROP_BODY) {
                                                                                        RequestMoveStart(false);
                                                                                        bInputConsumed = true;
                                                                                    } else {
                                                                                        if (m_xOwner.IsMounted()) {
                                                                                            DismountTurret();
                                                                                            bInputConsumed = true;
                                                                                        }
                                                                                    }
                                                                                    if (!bInputConsumed) {
                                                                                        if (m_eMoveType != SNIPER2_GRAB_BODY) {
                                                                                            if (m_eMoveType == SNIPER2_DROP_BODY) {
                                                                                                RequestMoveStart(false);
                                                                                                bInputConsumed = true;
                                                                                            }
                                                                                            if (!bInputConsumed) {
                                                                                                Sniper2_Actor_HUDHandler::SetActionPromptIndex(m_eMoveType, m_eCoverMoveType);
                                                                                            }
                                                                                        }
                                                                                    }
                                                                                }
                                                                            }
                                                                        }
                                                                    }
                                                                }
                                                            }
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}


























// match: 0x0171F330
// Sniper2_Actor_MoveTestsHandler::IsAtWindow
bool Sniper2_Actor_MoveTestsHandler::IsAtWindow()
{
    float fHeight;
    float fHeightDetection;
    float fDistToObj;
    Asura_Bounding_Box xWindowTestBB;
    Sniper2_Actor_MoveTestsHandler::s_uCurrentColour = 0xFFFFFFFF;
    fDistToObj = fINVALID_MEASUREMENT;
    fHeight = fINVALID_MEASUREMENT;
    Asura_Vector_3 xBackup(m_xPosForTests);
    fHeightDetection = Sniper2_Actor_MoveTestsHandler::s_fMantleVaultHeight - Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric;
    m_xDirForTests = m_xLookDir;
    Asura_Maths::OrientationFromDirection(m_xOriForTests, m_xFacingDir);
    m_xPosForTests += m_xOriForTests.GetColumn0() * Sniper2_Actor_MoveTestsHandler::s_fAtWindowRightOffset;
    m_uExtraFlagsToIgnore = 0;
    if (HasObjectAhead(fHeightDetection, Sniper2_Actor_MoveTestsHandler::s_fLookAheadDistance + Sniper2_Actor_MoveTestsHandler::s_fAtWindowRightOffset, false)) {
        Asura_Vector_3 xObjectNormal(0.0f, 0.0f, 0.0f);
        if (fDistToObj == fINVALID_MEASUREMENT) {
            m_xPosForTests = xBackup;
            return false;
        }
        fHeight = ObjectHeight(2.0f * Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric + Sniper2_Actor_MoveTestsHandler::s_fMantleVaultHeight, fHeightDetection, m_xPosForTests + m_xDirForTests * fDistToObj - xObjectNormal * Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric, false);
        Asura_Matrix_3x3 xMat;
        Asura_Maths::OrientationFromDirection(xMat, xObjectNormal.operator-());
        Asura_Vector_3 xLeftDir(-xMat.e11, 0.0f, -xMat.e31);
        if (fHeight > 2.0f * Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric + Sniper2_Actor_MoveTestsHandler::s_fMantleVaultHeight) {
            m_xPosForTests = xBackup;
            return false;
        }
        if (!SetBoxSizeFromBlueprint(xWindowTestBB, 0x3653FA97)) {
            if (!SetBoxSizeFromBlueprint(xWindowTestBB, 0x4FB5DF88)) {
                m_xPosForTests = xBackup;
                return false;
            }
        }
        Asura_Vector_3 xBoxPos = m_xPosForTests + m_xDirForTests * fDistToObj - xObjectNormal * (Sniper2_Actor_MoveTestsHandler::s_fMaxAtWindowThickness + fCODE_METRIC_SAFETY);
        if (IsVolumeFree(xWindowTestBB, xBoxPos, xMat, true, true, true)) {
            xWindowTestBB.MinX = -Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric;
            xWindowTestBB.MaxX = Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric;
            xWindowTestBB.MinY = -2.0f * Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric;
            xWindowTestBB.MaxY = 0.0f;
            xWindowTestBB.MinZ = -Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric;
            xWindowTestBB.MaxZ = Sniper2_Actor_MoveTestsHandler::s_fMaxAtWindowThickness + Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric;
            xBoxPos = m_xPosForTests + m_xDirForTests * fDistToObj;
            xBoxPos.y = xBoxPos.y - (2.0f * fCODE_METRIC_SAFETY + fHeight);
            if (!IsVolumeFree(xWindowTestBB, xBoxPos, xMat, true, true, true)) {
                m_xPosForTests = xBackup;
                return false;
            } else {
                m_xPosForTests = xBackup;
                return true;
            }
        }
    }
    m_xPosForTests = xBackup;
    return false;
}



























// match: 0x0171FA40
// Sniper2_Actor_MoveTestsHandler::DoAllChecks
void Sniper2_Actor_MoveTestsHandler::DoAllChecks()
{
    return;
    if (m_eMoveType == SNIPER2_NONE && m_eMoveType == SNIPER2_NONE) {
        CheckTurret();
    }
    m_uExtraFlagsToIgnore = 1024;
    if (m_eMoveType == SNIPER2_NONE && m_eMoveType == SNIPER2_NONE) {
        CheckVaultAndMantle();
    }
    if (m_eMoveType == SNIPER2_NONE && m_eMoveType == SNIPER2_NONE) {
        CheckClimbUp(false);
    }
    if (m_eMoveType == SNIPER2_NONE && m_eMoveType == SNIPER2_NONE) {
        CheckClimbUp(true);
    }
    m_uExtraFlagsToIgnore = 0;
    if (m_eMoveType == SNIPER2_NONE && m_eMoveType == SNIPER2_NONE) {
        CheckPickUpBody();
    }
    if (m_eMoveType == SNIPER2_NONE && m_eMoveType == SNIPER2_NONE) {
        CheckStealthKill();
    }
}
































// match: 0x0171FBC0
// Sniper2_Actor_MoveTestsHandler::SendStartMoveRequest
void Sniper2_Actor_MoveTestsHandler::SendStartMoveRequest()
{
    Asura_Message *pxMessage;
    Sniper2_Msg_MoveStart *pxData;
    pxMessage = Asura_Network::CreateMessage(186, 60u, 0, NULL);
    if (pxMessage != NULL) {
        pxData = (Sniper2_Msg_MoveStart *)pxMessage->GetData();
        pxData->Clear();
        if (m_eMoveType - 1 <= SNIPER2_SEARCH_CORPSE) {
            pxData->SetMoveID(Sniper2_Move_Vault::GetStaticHash());
            pxData->SetMoveBPHashID(0x679A7B6A);
            if ((m_uActorSummaryBits & 7) == 2u) {
                pxData->SetMoveBPHashID(0x9FF132FE);
            } else {
                pxData->SetMoveBPHashID(0x9E788B94);
            }
            pxData->SetAnimParamHashID(0xC7ADDD7C);
            if ((m_uActorSummaryBits & 7) != 2u) {
                pxData->SetAnimParamHashID(0xDFF8F904);
            }
            pxData->SetAnimParamHashID(0x49A25A81);
            if ((m_uActorSummaryBits & 7) != 2u) {
                pxData->SetAnimParamHashID(0xCCD2D71F);
            }
            pxData->SetMoveID(Sniper2_Move_MantleOn::GetStaticHash());
            pxData->SetAnimParamHashID(0xBF86F17D);
            pxData->SetMoveBPHashID(0x317411CB);
            if ((m_uActorSummaryBits & 7) == 2u) {
                pxData->SetMoveBPHashID(0x8A4EED9F);
                pxData->SetAnimParamHashID(0xE7D31E5E);
            } else {
                pxData->SetMoveBPHashID(0xFD1C153);
            }
            pxData->SetTeleportWeaponOnStart(true);
            pxData->SetMoveID(Sniper2_Move_ClimbUp::GetStaticHash());
            pxData->SetAnimParamHashID(0xD34B9D5B);
            pxData->SetMoveBPHashID(0x9644E1AD);
            if ((m_uActorSummaryBits & 7) == 2u) {
                pxData->SetMoveBPHashID(0x9B764E01);
                pxData->SetAnimParamHashID(0x8A45D05A);
            } else {
                pxData->SetMoveBPHashID(0x451AEDB1);
            }
            pxData->SetTeleportWeaponOnStart(true);
            pxData->SetMoveID(Sniper2_Move_ClimbUp::GetStaticHash());
            pxData->SetAnimParamHashID(0x3154DA5B);
            pxData->SetMoveBPHashID(0xF96344AD);
            if ((m_uActorSummaryBits & 7) == 2u) {
                pxData->SetMoveBPHashID(0xE8D17101);
                pxData->SetAnimParamHashID(0x774952FC);
            } else {
                pxData->SetMoveBPHashID(0x45C8EAB1);
            }
            pxData->SetMoveID(Sniper2_Move_ResuscitationStart::GetStaticHash());
            pxData->SetAnimParamHashID(0x2A6DE81B);
            pxData->SetMoveID(Sniper2_Move_SearchCorpse::GetStaticHash());
            pxData->SetAnimParamHashID(0x22330324);
            pxData->SetMoveID(Sniper2_Move_UseCrate::GetStaticHash());
            pxData->SetAnimParamHashID(0xEF57FA9C);
            if (!m_xOwner.IsStandUp()) {
                m_xOwner.SetStance(SNIPER2_STAND, true);
            }
            pxData->SetMoveID(Sniper2_Move_Mount::GetStaticHash());
            pxData->SetAnimParamHashID(0x892B4CE9);
            pxData->SetTargetGuidForMove(m_xOwner.GetTargetTurretGuid());
            pxData->SetMoveID(Sniper2_Move_Dismount::GetStaticHash());
            pxData->SetAnimParamHashID(0x9E22DD7B);

            pxData->SetTargetGuidForMove(m_xOwner.GetCarryingBodyGuid());
            pxData->SetMoveID(Sniper2_Move_GrabBody::GetStaticHash());
            pxData->SetMoveBPHashID(m_uMoveBlueprint);




            Sniper2_Msg_MoveStart xCopyData;
            Asura_Mem::Copy(&xCopyData, pxData, 60u);

            Asura_Network::DestroyMessage(pxMessage);
            pxMessage = Asura_Network::CreateMessage(32899, 60u, 0, &xCopyData);
            pxMessage->UseGuaranteedDelivery();
            Asura_Network::Send(pxMessage, true, true);
            return;
            pxData->SetTargetGuidForMove(m_xOwner.GetCarryingBodyGuid());
            pxData->SetMoveID(Sniper2_Move_DropBody::GetStaticHash());
            pxData->SetAnimParamHashID(0x38E5BA12);
            pxData->SetAnimParamHashID(0x8E398EB5);
            pxMessage->UseGuaranteedDelivery();
            pxData->SetTargetGuidForMove(m_xOwner.GetStealthKillTargetGuid());
            pxData->SetMoveID(Sniper2_Move_StealthKill::GetStaticHash());
            pxData->SetAnimParamHashID(0x81CA4C69);
            pxData->SetMoveBPHashID(0x9B4A7182);
            pxData->SetMoveBPHashID(0x9356C105);
            pxData->SetAnimParamHashID(0x5DBB8516);
            pxMessage->UseGuaranteedDelivery();
            if (m_xOwner.WasCrouching()) {

                pxData->SetAnimParamHashID(0x772AE7C1);

            } else {

                pxData->SetAnimParamHashID(0x209AEBDD);
            }


            pxData->SetAnimParamHashID(0u);


            pxData->SetMoveID(Sniper2_Move_ToProne::GetStaticHash());




            pxData->SetMoveID(Sniper2_Move_ToStand::GetStaticHash());




            pxData->SetMoveID(Sniper2_Move_ToCrouch::GetStaticHash());




            pxData->SetRevertPhysicsObject(m_uMoveTestsBits >> 14 & 1);
            pxData->SetMoveID(Sniper2_Move_ToIncapacitated::GetStaticHash());




            if (m_xOwner.GetStanceCoverTransitionPending() == SNIPER2_PRONE) {

                pxData->SetMoveID(Sniper2_Move_ToCrouch::GetStaticHash());

            } else {

                pxData->SetMoveID(Sniper2_Move_EnterCover::GetStaticHash());
            }




            pxData->SetMoveID(Sniper2_Move_ExitCover::GetStaticHash());
            if (m_xOwner.GetStanceCoverTransitionPending() == SNIPER2_NUM_STANCES) {

                if (m_fExitCoverHoldTimer == 0.0f) {
                    pxData->SetAnimParamHashID(0x92E9FC98);
                    if (m_xOwner.IsFacingLeftInCover()) {
                        pxData->SetAnimParamHashID(0x566E1C85);
                    }
                } else {
                    if (!HasSpaceToExitCover()) {

                        pxData->SetAnimParamHashID(0xFC836EEA);
                    }
                }
            }

            m_xOwner.SetCoverState(SNIPER2_COVER_NONE);




            pxData->SetMoveID(Sniper2_Move_Cover_CornerTurn::GetStaticHash());




            pxData->SetMoveID(Sniper2_Move_CoverEmerge::GetStaticHash());





            pxData->SetMoveID(Sniper2_Move_EnterCover::GetStaticHash());




            pxData->SetMoveID(Sniper2_Move_Cover_StopAtEnd::GetStaticHash());




            pxData->SetMoveID(Sniper2_Move_Prone_EdgeTurn::GetStaticHash());
        } else {
            ASURA_ASSERT(false, "Requested start of unknown move");
            Asura_Network::DestroyMessage(pxMessage);
            return;
        }


        pxData->SetIgnoredByOwner(true);
        Asura_Network::Send(pxMessage, true, true);
    }
}































































































































































// match: 0x01720B20
// Sniper2_Actor_MoveTestsHandler::RequestMoveStart
bool Sniper2_Actor_MoveTestsHandler::RequestMoveStart(bool bCoverMove)
{
    if (m_eMoveType == SNIPER2_NONE && m_eCoverMoveType == SNIPER2_NONE) {
        return false;
    } else {
        if (bCoverMove) {
            m_eMoveType = m_eCoverMoveType;
            m_xMovePosition = m_xCoverMovePosition;
            m_xMoveDirection = m_xCoverMoveDirection;
            if (m_eMoveType != SNIPER2_COVER_EMERGE) {
                m_xCoverMovePosition.Zero();
            } else {
                m_xCoverMoveDirection = m_xFacingDir;
                m_xCoverMovePosition = m_xPosForTests;
            }
        }
    }
    if (m_eMoveType != SNIPER2_TO_PRONE && m_eMoveType != SNIPER2_TO_STAND && m_eMoveType != SNIPER2_TO_CROUCH) {
        if (m_eMoveType == SNIPER2_TO_INCAPACITATED) {
            if (!Sniper2_Actor_MoveTestsHandler::IsMoveAnimationAvailable(m_eMoveType, &m_xOwner, Asura_Maths::ZeroVector3, NULL)) {
                return false;
            }
        } else {
            if (m_eMoveType == SNIPER2_EXIT_COVER) {
                if (Sniper2_Actor_MoveTestsHandler::IsMoveAnimationAvailable(m_eMoveType, &m_xOwner, m_xMoveDirection, NULL)) {
                    if (IsInCoverExitInSituRegions()) {
                        m_xOwner.SetCoverState(SNIPER2_COVER_NONE);
                        if (m_xOwner.GetStanceCoverTransitionPending() != SNIPER2_NUM_STANCES) {
                            m_xOwner.SetStance(m_xOwner.GetStanceCoverTransitionPending(), false);
                        }
                        return false;
                    }
                    if (m_eMoveType == SNIPER2_COVER_EMERGE) {

                        if (IsInCoverExitInSituRegions()) {

                            if (m_xOwner.GetActorCamera()) {

                            }
                            m_xOwner.SetCoverState(SNIPER2_COVER_EMERGED_TOP);
                            return false;
                        }
                    } else {
                        if (m_eMoveType == SNIPER2_COVER_RETURN) {
                            if (m_xOwner.IsEmergedTop()) {
                                m_xOwner.SetCoverState(SNIPER2_COVER_FACE_MIDDLE);
                                return false;
                            } else {
                                if (!bCoverMove) {
                                    m_xOwner.SetCoverState(SNIPER2_COVER_NONE);
                                }
                            }
                            if (m_eMoveType != SNIPER2_TO_PRONE) {
                                m_xMoveDirection.y = 0.0f;
                            }
                            SendStartMoveRequest();
                            m_uMoveTestsBits = m_uMoveTestsBits | 256;
                            m_eMoveType = SNIPER2_NONE;
                            m_eCoverMoveType = SNIPER2_NONE;
                            m_xMovePosition.Zero();
                            Sniper2_Actor_HUDHandler::SetActionPromptIndex(0u, 0u);
                        }
                    }
                }
            }
        }
    }
    return true;
}



























// match: 0x01720FB0
// Sniper2_Actor_MoveTestsHandler::DistanceToObject
float Sniper2_Actor_MoveTestsHandler::DistanceToObject(const Asura_Vector_3 &xStartPos, float fmaxDist, const Asura_Vector_3 &xDir, float fStartDist, bool bEnvOnly, Asura_Vector_3 *pxOutputNormal)
{
    return Sniper2_Actor_MoveTestsHandler::DistanceToObject(xStartPos, fmaxDist, xDir, m_uExtraFlagsToIgnore, m_xOwnerPhysHandle, fStartDist, bEnvOnly, pxOutputNormal);
}


// match: 0x01721040
// Sniper2_Actor_MoveTestsHandler::DistanceToObject
float Sniper2_Actor_MoveTestsHandler::DistanceToObject(const Asura_Vector_3 &xStartPos, float fmaxDist, const Asura_Vector_3 &xDir, unsigned short usFlagsToIgnore, int xHandle, float fStartDist, bool bEnvOnly, Asura_Vector_3 *pxOutputNormal)
{
    float fRet;
    bool bIgnoreResult;
    Asura_Physics_RigidBodyInstance *pxRigidBody;
    Sniper2_ClientEntity_PhysicsObject *pxClient;
    Sniper2_ClientEntity_Container *pxContainer;
    fRet = fStartDist;
    Asura_OBB xOBB(fMQ_BS_RADIUS);
    Asura_AVector3 xStart(xStartPos + xDir * fStartDist);
    Asura_AVector3 xDisplacement(xDir * (fmaxDist - fStartDist));
    Asura_Physics_MovementQuery xMoveQuery(xStart, xDisplacement, xOBB, Asura_Physics_MovementQuery::ASURA_PMQCP_SPHERE, 4, true, false, false, false, true, false, 0xFFFFFFFF, 0xFFFFFFFF);
    xMoveQuery.SetHandleToIgnore(xHandle);
    xMoveQuery.SetCollideWithStaticObjects(true);
    xMoveQuery.SetFlagsToIgnore(Sniper2_Actor_MoveTestsHandler::s_usBaseFlagsIgnore);
    xMoveQuery.SetAllowCollisionsWithRenderMesh(false);
    xMoveQuery.SetCollideWithEnvironment(true);
    Asura_Physics_MovementQuery_Results xMoveResults(xMoveQuery);
    Asura_Vector_3 xNormal(xMoveResults.GetLastCollisionNormal());
    bIgnoreResult = false;
    if (xMoveResults.GetLastCollidedObjectHandle() != -1) {
        pxRigidBody = Asura_Physics_RigidBodyInstance::GetInstancePointer(xMoveResults.GetLastCollidedObjectHandle());
        if (pxRigidBody != NULL) {
        } else {
        }
        pxClient = NULL;
        bIgnoreResult = bEnvOnly;
        if (pxClient != NULL) {
            bIgnoreResult = bIgnoreResult | pxClient->IsIgnoredForMoves();
            bIgnoreResult = bIgnoreResult | pxClient->IsIgnoredForCover();
            bIgnoreResult = bIgnoreResult | pxClient->IsIgnoredForProne();
        } else {
            if (pxRigidBody != NULL) {
            } else {
            }
            pxContainer = NULL;
            if (pxContainer != NULL) {
                bIgnoreResult = bIgnoreResult | pxContainer->IsIgnoredForMoves();
                bIgnoreResult = bIgnoreResult | pxContainer->IsIgnoredForCover();
            } else {
                bIgnoreResult = true;
            }
        }
    } else {
        bIgnoreResult = (xMoveResults.GetLastCollisonFaceFlags() & usFlagsToIgnore) != 0;
    }
    if (!bIgnoreResult) {
        if (pxOutputNormal != NULL) {
            pxOutputNormal->operator=(xNormal);
        }
        fRet = xMoveResults.GetAllowedDisplacement().Magnitude() + fRet;
    } else {
        fRet = fINVALID_MEASUREMENT;
    }
    Sniper2_Actor_MoveTestsHandler::ShowTestRay(Asura_Vector_3(xMoveQuery.GetStartPosition()), xDir);
    return fRet;
}































// match: 0x01721A90
// Sniper2_Actor_MoveTestsHandler::IsVolumeFree
bool Sniper2_Actor_MoveTestsHandler::IsVolumeFree(const Asura_Bounding_Box &xVolume, const Asura_Vector_3 &xPos, const Asura_Matrix_3x3 &xOri, bool bStatic, bool bDynamic, bool bEnv)
{
    return Sniper2_Actor_MoveTestsHandler::IsVolumeFree(xVolume, xPos, xOri, m_uExtraFlagsToIgnore, m_xOwnerPhysHandle, bStatic, bDynamic, bEnv);
}



// match: 0x01721B20
// Sniper2_Actor_MoveTestsHandler::IsVolumeFree
bool Sniper2_Actor_MoveTestsHandler::IsVolumeFree(const Asura_Bounding_Box &xVolume, const Asura_Vector_3 &xPos, const Asura_Matrix_3x3 &xOri, unsigned short usFlagsToIgnore, int xHandle, bool bStatic, bool bDynamic, bool bEnv)
{
    bool bVolumeFree;
    Asura_Physics_RigidBodyInstance *pxRigidBody;
    Sniper2_ClientEntity_PhysicsObject *pxClient;
    bool bIgnoreResult;
    Sniper2_ClientEntity_Container *pxContainer;
    Asura_AMatrix3x3 xOriA(xOri);
    Asura_OBB xOBB(xVolume, xOriA);
    Asura_AVector3 xStart(xPos);
    Asura_AVector3 xDisplacement = xOriA.GetColumn2() * fCODE_METRIC_SAFETY;
    Asura_Physics_MovementQuery xMoveQuery(xStart, xDisplacement, xOBB, Asura_Physics_MovementQuery::ASURA_PMQCP_OBB, 4, true, false, false, false, true, false, 0xFFFFFFFF, 0xFFFFFFFF);
    xMoveQuery.SetHandleToIgnore(xHandle);
    xMoveQuery.SetCollideWithStaticObjects(bStatic);
    xMoveQuery.SetCollideWithDynamicObjects(bDynamic);
    xMoveQuery.SetCollideWithActorObjects(bDynamic);
    xMoveQuery.SetCollideWithExternalControlObjects(bDynamic);
    xMoveQuery.SetFlagsToIgnore(Sniper2_Actor_MoveTestsHandler::s_usBaseFlagsIgnore | usFlagsToIgnore);
    xMoveQuery.SetAllowCollisionsWithRenderMesh(false);
    xMoveQuery.SetCollideWithEnvironment(bEnv);
    Asura_Physics_MovementQuery_Results xMoveResults(xMoveQuery);
    Sniper2_Actor_MoveTestsHandler::ShowTestVolume(xVolume, xPos, xOri);
    bVolumeFree = false;
    if (bStatic) {
        if (xMoveResults.GetLastCollidedObjectHandle() != -1) {
            bIgnoreResult = false;
            pxRigidBody = Asura_Physics_RigidBodyInstance::GetInstancePointer(xMoveResults.GetLastCollidedObjectHandle());
            if (pxRigidBody != NULL) {
            } else {
            }
            pxClient = NULL;
            if (pxClient != NULL) {
                bIgnoreResult = bIgnoreResult | pxClient->IsIgnoredForMoves();
                bIgnoreResult = bIgnoreResult | pxClient->IsIgnoredForCover();
            } else {
                if (pxRigidBody != NULL) {
                } else {
                }
                pxContainer = NULL;
                if (pxContainer != NULL) {
                    bIgnoreResult = bIgnoreResult | pxContainer->IsIgnoredForMoves();
                    bIgnoreResult = bIgnoreResult | pxContainer->IsIgnoredForCover();
                } else {

                    if (bDynamic) {



                        return false;

                    } else {


                        bIgnoreResult = true;
                    }
                }
            }

            if (bIgnoreResult) {

                return true;
            }
        }
    }
    return bVolumeFree;
}



















// match: 0x017220C0
// Sniper2_Actor_MoveTestsHandler::AdjustmentForWidthRestriction
const Asura_Vector_3 Sniper2_Actor_MoveTestsHandler::AdjustmentForWidthRestriction(const Asura_Vector_3 &xStartPos, const Asura_Vector_3 &xLeftDir, float fLeftSpace, float fRightSpace, bool bDoLeftRightCheck)
{
    float fDistToRight;
    float fDistToLeft;
    Asura_Vector_3 xAdjustedPos(0.0f, 0.0f, 0.0f);
    fDistToLeft = DistanceToObject(xStartPos, fLeftSpace + fRightSpace, xLeftDir, 0.0f, false, NULL);
    fDistToRight = DistanceToObject(xStartPos, fLeftSpace + fRightSpace, xLeftDir.operator-(), 0.0f, false, NULL);

    if (fDistToLeft + fDistToRight > fLeftSpace + fRightSpace) {


        if (fLeftSpace > fDistToLeft) {

            if (bDoLeftRightCheck) {

                if (fRightSpace > fDistToLeft) {


                    m_uMoveTestsBits = m_uMoveTestsBits & 0xFFFFFDFF;

                } else {


                    if (fLeftSpace - fDistToLeft > fRightSpace - fDistToLeft) {

                        m_uMoveTestsBits = m_uMoveTestsBits & 0xFFFFFDFF;
                        xAdjustedPos = -xLeftDir * (fRightSpace - fDistToLeft + fCODE_METRIC_SAFETY * 2.0f);

                    } else {

                        m_uMoveTestsBits = m_uMoveTestsBits | 512;
                        xAdjustedPos = -xLeftDir * (fLeftSpace - fDistToLeft + fCODE_METRIC_SAFETY * 2.0f);
                    }
                }

            } else {

                m_uMoveTestsBits = m_uMoveTestsBits & 0xFFFFFDFF;
                xAdjustedPos = -xLeftDir * (fLeftSpace - fDistToLeft + fCODE_METRIC_SAFETY * 2.0f);
            }
        } else {

            if (fRightSpace > fDistToRight) {



                m_uMoveTestsBits = m_uMoveTestsBits | 512;
                xAdjustedPos = xLeftDir * (fRightSpace - fDistToRight + fCODE_METRIC_SAFETY * 2.0f);
            }
        }
    }

    return xAdjustedPos;
}
// match: 0x01722490
// Sniper2_Actor_MoveTestsHandler::ObjectHeight
float Sniper2_Actor_MoveTestsHandler::ObjectHeight(float fStartHeight, float fMinHeight, const Asura_Vector_3 &xStartPos, bool bEnvOnly)
{
    float fRet;
    bool bIgnoreResult;
    Asura_Physics_RigidBodyInstance *pxRigidBody;
    Sniper2_ClientEntity_PhysicsObject *pxClient;
    Sniper2_ClientEntity_Container *pxContainer;
    fRet = fINVALID_MEASUREMENT;
    Asura_OBB xOBB(fMQ_BS_RADIUS);
    Asura_AVector3 xStart(xStartPos);
    Asura_AVector3 xDisplacement(0.0f, fStartHeight - fMinHeight, 0.0f);
    Asura_Physics_MovementQuery xMoveQuery(xStart, xDisplacement, xOBB, Asura_Physics_MovementQuery::ASURA_PMQCP_SPHERE, 4, true, false, false, false, true, false, 0xFFFFFFFF, 0xFFFFFFFF);
    xMoveQuery.SetHandleToIgnore(m_xOwnerPhysHandle);
    xMoveQuery.SetCollideWithStaticObjects(bEnvOnly == bEnvOnly);
    xMoveQuery.SetFlagsToIgnore(Sniper2_Actor_MoveTestsHandler::s_usBaseFlagsIgnore);
    xMoveQuery.SetCollideWithEnvironment(true);
    Asura_Physics_MovementQuery_Results xMoveResults(xMoveQuery);
    Asura_Vector_3 xNormal(xMoveResults.GetLastCollisionNormal());
    bIgnoreResult = false;
    if (xMoveResults.GetLastCollidedObjectHandle() != -1) {
        pxRigidBody = Asura_Physics_RigidBodyInstance::GetInstancePointer(xMoveResults.GetLastCollidedObjectHandle());
        if (pxRigidBody != NULL) {
        } else {
        }
        pxClient = NULL;
        if (pxClient != NULL) {
            bIgnoreResult = bEnvOnly;
            bIgnoreResult = bIgnoreResult | pxClient->IsIgnoredForMoves();
            bIgnoreResult = bIgnoreResult | pxClient->IsIgnoredForCover();
        } else {

            if (pxRigidBody != NULL) {
            } else {
            }
            pxContainer = NULL;
            if (pxContainer != NULL) {
                bIgnoreResult = bIgnoreResult | pxContainer->IsIgnoredForMoves();


                bIgnoreResult = bIgnoreResult | pxContainer->IsIgnoredForCover();


            } else {


                bIgnoreResult = true;
            }
        }
    } else {
        bIgnoreResult = (xMoveResults.GetLastCollisonFaceFlags() & m_uExtraFlagsToIgnore) != 0;
    }
    if (!bIgnoreResult) {
        fRet = fStartHeight - xMoveResults.GetAllowedDisplacement().Magnitude();
    }
    Sniper2_Actor_MoveTestsHandler::ShowTestRay(Asura_Vector_3(xMoveQuery.GetStartPosition()), Asura_Vector_3(0.0f, 1.0f, 0.0f));
    return fRet;
}
















// match: 0x01722A40
// Sniper2_Actor_MoveTestsHandler::HasObjectAhead
bool Sniper2_Actor_MoveTestsHandler::HasObjectAhead(float fMinHeight, float fDist, bool bEnvOnly)
{
    Asura_Bounding_Box xFirstTest1BB;
    float fDistToObj;
    Asura_Bounding_Box xFirstTest2BB;
    Asura_Matrix_3x3 xMat(m_xOriForTests);
    Asura_Vector_3 xNormal(0.0f, 0.0f, 0.0f);
    Asura_Vector_3 xBoxPos = m_xPosForTests + m_xDirForTests * fDist - Asura_Vector_3(0.0f, fMinHeight, 0.0f);
    fDistToObj = DistanceToObject(m_xPosForTests - Asura_Vector_3(0.0f, fMinHeight, 0.0f), fDist + Sniper2_Actor_MoveTestsHandler::s_fObjectDetectionBoxesDepth, m_xDirForTests, 0.0f, bEnvOnly, &xNormal);
    if (fDist + Sniper2_Actor_MoveTestsHandler::s_fObjectDetectionBoxesDepth > fDistToObj) {
        Asura_Maths::OrientationFromDirection(xMat, xNormal.operator-());
        xBoxPos = m_xPosForTests + m_xDirForTests * (fDistToObj - Sniper2_Actor_MoveTestsHandler::s_fObjectDetectionBoxesDepth / 2.0f) - Asura_Vector_3(0.0f, fMinHeight, 0.0f);
    }
    xFirstTest1BB.MaxX = Sniper2_Actor_MoveTestsHandler::s_fObjectDetectionBoxesGap / 2.0f + Sniper2_Actor_MoveTestsHandler::s_fObjectDetectionBoxesWidth;
    xFirstTest2BB.MinX = -xFirstTest1BB.MaxX;
    xFirstTest1BB.MinX = Sniper2_Actor_MoveTestsHandler::s_fObjectDetectionBoxesGap / 2.0f;
    xFirstTest2BB.MaxX = -xFirstTest1BB.MinX;
    xFirstTest1BB.MaxZ = Sniper2_Actor_MoveTestsHandler::s_fObjectDetectionBoxesDepth;
    xFirstTest1BB.MinZ = 0.0f;
    xFirstTest1BB.MinY = -2.0f * Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric;
    xFirstTest1BB.MaxY = 0.0f;
    xFirstTest2BB.MaxZ = Sniper2_Actor_MoveTestsHandler::s_fObjectDetectionBoxesDepth;
    xFirstTest2BB.MinZ = 0.0f;
    xFirstTest2BB.MinY = -2.0f * Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric;
    xFirstTest2BB.MaxY = 0.0f;
    if (!IsVolumeFree(xFirstTest1BB, xBoxPos, xMat, bEnvOnly == bEnvOnly, false, true)) {
        if (!IsVolumeFree(xFirstTest2BB, xBoxPos, xMat, bEnvOnly == bEnvOnly, false, true)) {
            return true;
        }
    }
    return false;
}











// match: 0x01722EF0
// Sniper2_Actor_MoveTestsHandler::IsInCoverExitInSituRegions
bool Sniper2_Actor_MoveTestsHandler::IsInCoverExitInSituRegions()
{
    float fCosLimitRight;
    float fDP;
    float fCosLimitLeft;
    Asura_Vector_3 xCP = m_xLookDir ^ m_xFacingDir;
    fDP = m_xLookDir * m_xFacingDir;
    fCosLimitLeft = Asura_Maths::Cosine(Sniper2_Actor_MoveTestsHandler::s_fCoverInSituAngleLimitLeft);
    fCosLimitRight = Asura_Maths::Cosine(Sniper2_Actor_MoveTestsHandler::s_fCoverInSituAngleLimitRight);
    fCosLimitLeft = Asura_Maths::Cosine(Sniper2_Actor_MoveTestsHandler::s_fCoverInSituAngleLimitPeekLeft);
    fCosLimitRight = Asura_Maths::Cosine(Sniper2_Actor_MoveTestsHandler::s_fCoverInSituAngleLimitPeekRight);
    if (xCP.y > 0.0f) {
        return fDP > fCosLimitLeft;
    }
    return fDP > fCosLimitRight;

}





// data: 0x01A39988
float dbg_fHorizontalDeadzone = 0.3f;
// data: 0x01A3998C
float dbg_fUseFormerCoverPosLimit = 0.5f;
// match: 0x017230B0
// Sniper2_Actor_MoveTestsHandler::UpdateCoverMovement
void Sniper2_Actor_MoveTestsHandler::UpdateCoverMovement(Asura_Vector_3 &xInput, bool bFireKeyPressed, bool bCoverKeyPressed, bool bSprintKeyPressed)
{
    Sniper2_Actor_InputHandler::AIMING_TYPE eRequestedAim;
    bool bTowardsInput;
    bool bEmergeRequest;
    bool bCoverKeyDisabled;
    const Sniper2_InventoryWeapon_RangedWeapon *pxRangedWeapon;
    float fCosLimit;
    bool bRightInput;
    const Sniper2_InventoryWeapon_RangedWeapon *pxCurrentWeapon;
    bool bStationary;
    bool bAwayInput;
    bool bReloading;
    bool bLeftInput;
    float fHeading;
    Sniper2_CoverState eCoverState;
    Sniper2_CoverState eState;
    float fRealDistance;
    float fFloorProbe;
    float fDist;
    bool bCanPlaceBox2;
    bool bCanPlaceBox1;
    Asura_Bounding_Box xCoverTest2BB;
    Asura_Bounding_Box xCoverTest1BB;
    Asura_Bounding_Box xFloorTestBB;
    float fDist2;
    float fDP;
    float fCosAngleMax;
    if (!m_xOwner.GetInputHandler()) {
        return;
    }
    bStationary = fSNIPER2_INPUT_DEADZONE * fSNIPER2_INPUT_DEADZONE > xInput.MagnitudeSquared();
    Asura_Vector_3 xReversePlayerSpaceInput;
    Asura_Vector_3 xReversePlayerSpaceInputDir;
    m_uActorSummaryBits = m_uActorSummaryBits & 0xFFFFFFBF | (m_xOwner.IsAtEndOfCover() & 1) << 6;
    m_uActorSummaryBits = m_uActorSummaryBits & 0xFFFFFF7F | (m_xOwner.IsEmergedFromCover() & 1) << 7;
    if (m_xOwner.IsEmergedTop()) {
        m_uActorSummaryBits = m_uActorSummaryBits & 0xFFFFFBFF | (!m_xOwner.IsPlayerThrowingGrenadeFromCover() & 1) << 10;
        m_xCoverBoundMovement.Zero();
        m_uMoveTestsBits = m_uMoveTestsBits & 0xFFFFEFFF;
        m_xFacingDir = m_xCoverMoveDirection;
        m_xDirForTests = m_xFacingDir.operator-();
        Asura_Maths::OrientationFromDirection(m_xOriForTests, m_xDirForTests);
        if (bStationary) {
            xReversePlayerSpaceInput.Zero();
            xReversePlayerSpaceInputDir.Zero();
        } else {
            Asura_Vector_3 xLookDir;
            m_xOwner.GetLookDirection(xLookDir);
            Asura_Euler_3 xEuler(0.0f, fHeading, 0.0f);
            Asura_Quat xRotation(xEuler);
            xReversePlayerSpaceInput = xRotation.RotateVector(xInput);
            xReversePlayerSpaceInput = m_xOriForTests.ApplyTranspose(xReversePlayerSpaceInput);
            xReversePlayerSpaceInput = xReversePlayerSpaceInput.operator-();
            xReversePlayerSpaceInputDir = xReversePlayerSpaceInput;
        }
        fCosLimit = Asura_Maths::Cosine(Sniper2_Actor_MoveTestsHandler::s_fCoverDirExitAngleLimit);
        if (xReversePlayerSpaceInputDir.z > fCosLimit && xReversePlayerSpaceInput.z > fSNIPER2_INPUT_MEDIUM_MOVEMENT_SPEED_THRESHOLD) {
        } else {
        }
        bTowardsInput = false;
        if (-fCosLimit > xReversePlayerSpaceInputDir.z && -fSNIPER2_INPUT_MEDIUM_MOVEMENT_SPEED_THRESHOLD > xReversePlayerSpaceInput.z) {
        } else {
        }
        bAwayInput = false;
        if (!bTowardsInput && !bAwayInput && -dbg_fHorizontalDeadzone > xReversePlayerSpaceInput.x) {
        } else {
        }
        bLeftInput = false;
        if (!bTowardsInput && !bAwayInput && xReversePlayerSpaceInput.x > dbg_fHorizontalDeadzone) {
        } else {
        }
        bRightInput = false;
        bCoverKeyDisabled = m_xOwner.GetInputHandler()->GetIsControlDisabled(46u);
        m_eCoverMoveType = SNIPER2_NONE;
        m_eMoveType = SNIPER2_NONE;
        Sniper2_Actor_MoveTestsHandler::s_uCurrentColour = 0xFF008888;
        if (m_xOwner.IsMoveInProgress()) {
            if (m_xOwner.DoesMoveAllowContextMoves()) {
                if (IsMovePending()) {
                    m_uMoveTestsBits = m_uMoveTestsBits & 0xFFFFFFFB;
                    if (m_xOwner.IsExitingCover()) {
                        m_uMoveTestsBits = m_uMoveTestsBits & 0xFFFFFFFB;
                        m_uMoveTestsBits = m_uMoveTestsBits & 0xFFFFFBFF;
                        m_uMoveTestsBits = m_uMoveTestsBits & 0xFFFFF7FF;
                    }
                    if (!m_xOwner.IsEmergingFromCover()) {
                        if (!m_xOwner.IsReturningToCover()) {
                            if (m_xOwner.IsEnteringCover() && bCoverKeyPressed) {
                                m_xOwner.SetCoverState(SNIPER2_COVER_NONE);
                            } else {
                                if (!m_xOwner.IsReturningToCover()) {
                                    if (m_xOwner.IsEnteringCover()) {
                                        if (!m_xOwner.IsBeginningEnterCover()) {
                                            m_xFacingDir = m_xCoverMoveDirection;
                                            eCoverState = GetNewCoverFaceState(bLeftInput, bRightInput, bStationary);
                                            if (eCoverState != m_xOwner.GetCoverState(false)) {
                                                m_xOwner.SetCoverState(eCoverState);
                                            }
                                        }
                                    }
                                    return;
                                    if (!bCoverKeyPressed) {
                                        if (m_xOwner.GetStanceCoverTransitionPending() == SNIPER2_NUM_STANCES && !bSprintKeyPressed) {
                                            if (bFireKeyPressed && !bFireKeyPressed && !bCoverKeyDisabled) {
                                                m_eCoverMoveType = SNIPER2_EXIT_COVER;
                                                m_xCoverMoveDirection = Asura_Vector_3(1.0f, 0.0f, 0.0f);
                                                if (m_xOwner.GetStanceCoverTransitionPending() != SNIPER2_PRONE) {
                                                    m_xCoverMovePosition.Zero();
                                                }
                                                if (bFireKeyPressed) {
                                                    if (!IsInCoverExitInSituRegions()) {
                                                        m_xOwner.GetInputHandler()->SetFireControlConsumed();
                                                    }
                                                }
                                                RequestMoveStart(true);
                                                xInput.Zero();
                                                return;
                                            }
                                            if (Sniper2_Actor_MoveTestsHandler::s_bContextMovePrompted) {
                                                Update();
                                                if (Sniper2_Actor_MoveTestsHandler::s_bContextMovePrompted) {
                                                    if (IsMovePending()) {
                                                        if (IsMovePending()) {
                                                            xInput.Zero();
                                                        }
                                                        return;
                                                    }
                                                    m_uExtraFlagsToIgnore = 16384;
                                                    m_xFacingDir = m_xCoverMoveDirection;
                                                    m_xDirForTests = m_xFacingDir.operator-();
                                                    Asura_Maths::OrientationFromDirection(m_xOriForTests, m_xDirForTests);
                                                    if (!bStationary && !bStationary && !bCoverKeyDisabled) {
                                                        if (bAwayInput) {
                                                            m_fExitCoverHoldTimer = Asura_Timers::GetGameTimeSlice() + m_fExitCoverHoldTimer;
                                                        } else {
                                                            m_fExitCoverHoldTimer = 0.0f;
                                                        }
                                                        if (m_fExitCoverHoldTimer > Sniper2_Actor_MoveTestsHandler::s_fCoverDirectionalExitHoldTimer) {
                                                            m_eCoverMoveType = SNIPER2_EXIT_COVER;
                                                            m_xCoverMoveDirection = xReversePlayerSpaceInput;
                                                            m_xCoverMovePosition.Zero();
                                                            RequestMoveStart(true);
                                                            m_fExitCoverHoldTimer = 0.0f;
                                                            xInput.Zero();
                                                            return;
                                                        }
                                                    } else {
                                                        m_fExitCoverHoldTimer = 0.0f;
                                                    }

                                                    eRequestedAim = m_xOwner.GetInputHandler()->GetRequestedAim();
                                                    bEmergeRequest = eRequestedAim != Sniper2_Actor_InputHandler::AT_NOT_AIMING;
                                                    bEmergeRequest = bEmergeRequest | m_xOwner.IsPlayerThrowingGrenadeFromCover();

                                                    pxCurrentWeapon = m_xOwner.GetCurrentWeapon();
                                                    pxRangedWeapon = NULL;
                                                    if (pxCurrentWeapon != NULL) {
                                                        if (!pxCurrentWeapon->GetItemType()) {
                                                            pxRangedWeapon = pxCurrentWeapon;
                                                        }
                                                    }
                                                    if (pxRangedWeapon != NULL) {
                                                        bReloading = pxRangedWeapon->IsReloading();
                                                        if (!pxRangedWeapon->IsReloading()) {
                                                            if (!bEmergeRequest) {
                                                                if (Sniper2_Actor_MoveTestsHandler::s_bContextMovePrompted) {
                                                                    CheckEmergeFromCover();
                                                                    if (IsInCoverExitInSituRegions() && bEmergeRequest && !bReloading) {
                                                                        m_eCoverMoveType = SNIPER2_COVER_EMERGE;
                                                                        m_xCoverMoveDirection = m_xFacingDir.operator-();
                                                                        RequestMoveStart(true);
                                                                        return;

                                                                    } else {

                                                                        if (m_eCoverMoveType != SNIPER2_NONE && bEmergeRequest && !bReloading) {


                                                                            RequestMoveStart(true);
                                                                            return;
                                                                        } else {
                                                                            if (m_eCoverMoveType == SNIPER2_NONE && eRequestedAim == Sniper2_Actor_InputHandler::AT_BINOCULARS && !bReloading) {


                                                                                m_eCoverMoveType = SNIPER2_EXIT_COVER;
                                                                                m_xCoverMoveDirection = Asura_Vector_3(1.0f, 0.0f, 0.0f);
                                                                                m_xCoverMovePosition.Zero();
                                                                                RequestMoveStart(true);
                                                                                xInput.Zero();
                                                                                return;
                                                                            }
                                                                        }
                                                                    }
                                                                } else {
                                                                    if (bEmergeRequest) {
                                                                        if (bReloading) {
                                                                            m_eCoverMoveType = SNIPER2_COVER_RETURN;


                                                                            Asura_Vector_3 xDiff = m_xPosForTests - m_xCoverMovePosition;
                                                                            Asura_Vector_3 xBackup(m_xLookDir);
                                                                            m_xLookDir = m_xFacingDir.operator-();
                                                                            if (!CanEnterCover()) {

                                                                                m_eCoverMoveType = SNIPER2_EXIT_COVER;

                                                                            } else {

                                                                                m_eCoverMoveType = SNIPER2_COVER_RETURN;
                                                                            }

                                                                            m_xLookDir = xBackup;

                                                                            Asura_Matrix_3x3 xReturnOri;
                                                                            Asura_Maths::OrientationFromDirection(xReturnOri, m_xCoverMoveDirection);
                                                                            Asura_OBB xOBB(Sniper2_Actor_MoveTestsHandler::s_xCoverPosture, Asura_AMatrix3x3(xReturnOri));
                                                                            Asura_AVector3 xStart(m_xCoverMovePosition);
                                                                            Asura_AVector3 xDisplacement(m_xCoverMoveDirection * fCODE_METRIC_SAFETY);
                                                                            Asura_Physics_MovementQuery xMoveQuery(xStart, xDisplacement, xOBB, Asura_Physics_MovementQuery::ASURA_PMQCP_SPHERESTACK, 4, true, false, false, false, true, false, 0xFFFFFFFF, 0xFFFFFFFF);
                                                                            xMoveQuery.SetHandleToIgnore(m_xOwnerPhysHandle);
                                                                            xMoveQuery.SetCollideWithEnvironment(false);
                                                                            xMoveQuery.SetAllowCollisionsWithRenderMesh(false);
                                                                            xMoveQuery.SetCollideWithStaticObjects(false);
                                                                            xMoveQuery.SetCollideWithDynamicObjects(true);
                                                                            xMoveQuery.SetCollideWithActorObjects(true);
                                                                            xMoveQuery.SetCollideWithExternalControlObjects(true);
                                                                            xMoveQuery.SetFlagsToIgnore(Sniper2_Actor_MoveTestsHandler::s_usBaseFlagsIgnore);
                                                                            Asura_Physics_MovementQuery_Results xMoveResults(xMoveQuery);
                                                                            if (xMoveResults.GetLastCollidedObjectHandle() != -1) {
                                                                                m_eCoverMoveType = SNIPER2_EXIT_COVER;
                                                                            }
                                                                            RequestMoveStart(true);
                                                                            xInput.Zero();
                                                                            return;
                                                                        }
                                                                        xInput.Zero();
                                                                        return;


                                                                        eState = GetNewCoverFaceState(bLeftInput, bRightInput, bStationary);
                                                                        if (eState != m_xOwner.GetCoverState(false)) {

                                                                            m_xOwner.SetCoverState(eState);
                                                                            m_uActorSummaryBits = m_uActorSummaryBits | 256;
                                                                            m_uMoveTestsBits = m_uMoveTestsBits & 0xFFFFFFFB;
                                                                        }



                                                                        if (bLeftInput) {

                                                                            m_xDirForTests = Asura_Vector_3(-m_xOriForTests.e11, 0.0f, -m_xOriForTests.e31);
                                                                        } else {
                                                                            if (bRightInput) {

                                                                                m_xDirForTests = Asura_Vector_3(m_xOriForTests.e11, 0.0f, m_xOriForTests.e31);
                                                                            }
                                                                        }


                                                                        Sniper2_Actor_HUDHandler::SetActionPromptIndex(m_eMoveType, m_eCoverMoveType);


                                                                        if (!bLeftInput && !bRightInput) {
                                                                        }



                                                                        fRealDistance = DistanceToObject(m_xPosForTests - Asura_Vector_3(0.0f, Sniper2_Actor_MoveTestsHandler::s_fCoverMinimumHeight / 2.0f, 0.0f), Sniper2_Actor_MoveTestsHandler::s_fDistanceToCover * 1.5f, m_xCoverMoveDirection.operator-(), 0.0f, false, NULL);
                                                                        m_xPosForTests = m_xPosForTests - m_xCoverMoveDirection * (fRealDistance - Sniper2_Actor_MoveTestsHandler::s_fDistanceToCover);


                                                                        m_uActorSummaryBits = m_uActorSummaryBits & 0xFFFFFEFF;

                                                                        if (!bLeftInput) {
                                                                            if (bRightInput) {

                                                                                if (bRightInput) {
                                                                                    if (!m_xOwner.IsFacingRightInCover()) {
                                                                                        if (bLeftInput) {
                                                                                            if (m_xOwner.IsFacingLeftInCover()) {
                                                                                                xInput.Zero();
                                                                                                return;
                                                                                            }
                                                                                        }

                                                                                        m_uExtraFlagsToIgnore = 16400;


                                                                                        CheckConcaveCorner(xReversePlayerSpaceInput);

                                                                                        m_uExtraFlagsToIgnore = 16384;


                                                                                        if (m_eCoverMoveType != SNIPER2_COVER_CORNERING) {
                                                                                            m_uExtraFlagsToIgnore = 24576;
                                                                                            Asura_Vector_3 xFloorNormal(0.0f, 0.0f, 0.0f);
                                                                                            Asura_Vector_3 xFloorPos = m_xPosForTests + m_xDirForTests * Sniper2_Actor_MoveTestsHandler::s_fCoverMinimumWidth;
                                                                                            fFloorProbe = Sniper2_Actor_MoveTestsHandler::s_fCoverMinimumHeight + Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric;
                                                                                            fDist = DistanceToObject(xFloorPos - Asura_Vector_3(0.0f, fFloorProbe, 0.0f), 2.0f * fFloorProbe, Asura_Vector_3(0.0f, 1.0f, 0.0f), 0.0f, false, &xFloorNormal);
                                                                                            if (fDist != fINVALID_MEASUREMENT) {
                                                                                                Asura_Vector_3 xFloor(0.0f, 0.0f, 0.0f);
                                                                                                Asura_Maths::ResolveToPlane<Asura_Vector_3>(m_xOriForTests.GetColumn0(), xFloorNormal, xFloor);
                                                                                                xFloorPos.y = fDist - Sniper2_Actor_MoveTestsHandler::s_fCoverMinimumWidth + xFloorPos.y;
                                                                                                xInput.Zero();
                                                                                                return;
                                                                                            } else {
                                                                                                xInput.Zero();
                                                                                                return;
                                                                                            }
                                                                                            m_uExtraFlagsToIgnore = 16384;



                                                                                            if (bRightInput) {
                                                                                            }
                                                                                            if (bLeftInput && !bLeftInput) {
                                                                                                bCanPlaceBox1 = false;
                                                                                                bCanPlaceBox2 = false;


                                                                                                if (xReversePlayerSpaceInput.x > 0.0f) {

                                                                                                    xCoverTest1BB.MinX = 0.0f;
                                                                                                    xCoverTest1BB.MaxX = Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric;
                                                                                                    xCoverTest2BB.MinX = 0.0f;
                                                                                                    xCoverTest2BB.MaxX = Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric;

                                                                                                } else {

                                                                                                    xCoverTest1BB.MinX = -Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric;
                                                                                                    xCoverTest1BB.MaxX = 0.0f;
                                                                                                    xCoverTest2BB.MinX = -Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric;
                                                                                                    xCoverTest2BB.MaxX = 0.0f;
                                                                                                }


                                                                                                xCoverTest1BB.MaxZ = Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric;
                                                                                                xCoverTest1BB.MinZ = -Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric;
                                                                                                xCoverTest1BB.MinY = -Sniper2_Actor_MoveTestsHandler::s_fCoverMinimumHeight - Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric;
                                                                                                xCoverTest1BB.MaxY = -Sniper2_Actor_MoveTestsHandler::s_fCoverMinimumHeight + Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric;

                                                                                                xCoverTest2BB.MaxZ = Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric;
                                                                                                xCoverTest2BB.MinZ = -Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric;
                                                                                                xCoverTest2BB.MinY = -(Sniper2_Actor_MoveTestsHandler::s_fCoverMinimumHeight / 4.0f) - Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric;
                                                                                                xCoverTest2BB.MaxY = -(Sniper2_Actor_MoveTestsHandler::s_fCoverMinimumHeight / 4.0f) + Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric;



                                                                                                Asura_Vector_3 xBoxPos = xFloorPos - m_xFacingDir * (Sniper2_Actor_MoveTestsHandler::s_fDistanceToCover - 2.0f * fCODE_METRIC_SAFETY);

                                                                                                bCanPlaceBox1 = IsVolumeFree(xCoverTest1BB, xBoxPos, m_xOriForTests, true, false, true);
                                                                                                bCanPlaceBox2 = IsVolumeFree(xCoverTest2BB, xBoxPos, m_xOriForTests, true, false, true);





                                                                                                bCanPlaceBox1 = false;
                                                                                                bCanPlaceBox2 = false;



                                                                                                if (!bCanPlaceBox1 && !bCanPlaceBox2) {

                                                                                                    m_uExtraFlagsToIgnore = 24576;



                                                                                                    xFloorTestBB.MinX = -Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric;
                                                                                                    xFloorTestBB.MaxX = Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric;
                                                                                                    xFloorTestBB.MaxZ = Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric;
                                                                                                    xFloorTestBB.MinZ = -Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric;
                                                                                                    xFloorTestBB.MinY = -Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric;
                                                                                                    xFloorTestBB.MaxY = Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric;

                                                                                                    if (!IsVolumeFree(xFloorTestBB, xFloorPos, m_xOriForTests, true, false, true)) {


                                                                                                        CheckConvexCorner(xReversePlayerSpaceInput);



                                                                                                        if (!CanEmergeTop(true)) {

                                                                                                            xInput.Zero();
                                                                                                            return;
                                                                                                        }


                                                                                                    } else {


                                                                                                        if (bRightInput) {

                                                                                                            m_xOwner.SetCoverState(SNIPER2_COVER_END_RIGHT);

                                                                                                        } else {

                                                                                                            m_xOwner.SetCoverState(SNIPER2_COVER_END_LEFT);
                                                                                                        }
                                                                                                        RequestEndOfCoverMove(true, false, false, bRightInput);

                                                                                                        xInput.Zero();
                                                                                                        return;
                                                                                                    }

                                                                                                    m_uExtraFlagsToIgnore = 16384;
                                                                                                } else {

                                                                                                    if (bCanPlaceBox1 && bCanPlaceBox2 && !bCanPlaceBox2) {


                                                                                                        Asura_Vector_3 xOtherWallNormal(0.0f, 0.0f, 0.0f);


                                                                                                        Asura_Vector_3 xStartPos = m_xPosForTests - m_xFacingDir * Sniper2_Actor_MoveTestsHandler::s_fDistanceToCover + m_xDirForTests * Sniper2_Actor_MoveTestsHandler::s_fCoverMinimumWidth;
                                                                                                        xStartPos.y = xStartPos.y - Sniper2_Actor_MoveTestsHandler::s_fCoverMinimumHeight / 2.0f;



                                                                                                        fDist2 = DistanceToObject(xStartPos, 2.0f * Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric, m_xFacingDir.operator-(), 0.0f, false, &xOtherWallNormal);

                                                                                                        if (2.0f * Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric >= fDist2) {
                                                                                                            Asura_Vector_3 xWallNormal(0.0f, 0.0f, 0.0f);
                                                                                                            xStartPos = m_xPosForTests - m_xFacingDir * (Sniper2_Actor_MoveTestsHandler::s_fDistanceToCover - Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric);
                                                                                                            xStartPos.y = xStartPos.y - Sniper2_Actor_MoveTestsHandler::s_fCoverMinimumHeight / 2.0f;
                                                                                                            fDP = xWallNormal * xOtherWallNormal;
                                                                                                            fCosAngleMax = Asura_Maths::Cosine(Sniper2_Actor_MoveTestsHandler::s_fConvexCornerAngleMax);
                                                                                                            if (fDP >= Asura_Maths::Cosine(Sniper2_Actor_MoveTestsHandler::s_fConvexCornerAngleMin) && fCosAngleMax > fDP) {

                                                                                                                m_uMoveTestsBits = m_uMoveTestsBits | 4;
                                                                                                            } else {
                                                                                                                if (fCosAngleMax > fDP) {


                                                                                                                    if (bRightInput) {

                                                                                                                        m_xOwner.SetCoverState(SNIPER2_COVER_END_RIGHT);

                                                                                                                    } else {

                                                                                                                        m_xOwner.SetCoverState(SNIPER2_COVER_END_LEFT);
                                                                                                                    }
                                                                                                                    RequestEndOfCoverMove(false, true, true, bRightInput);
                                                                                                                    xInput.Zero();
                                                                                                                    return;
                                                                                                                }
                                                                                                            }

                                                                                                        } else {


                                                                                                            if (bRightInput) {

                                                                                                                m_xOwner.SetCoverState(SNIPER2_COVER_END_RIGHT);

                                                                                                            } else {

                                                                                                                m_xOwner.SetCoverState(SNIPER2_COVER_END_LEFT);
                                                                                                            }
                                                                                                            RequestEndOfCoverMove(false, true, true, bRightInput);
                                                                                                            xInput.Zero();
                                                                                                            return;
                                                                                                        }

                                                                                                    } else {



                                                                                                        if (bRightInput) {

                                                                                                            m_xOwner.SetCoverState(SNIPER2_COVER_END_RIGHT);

                                                                                                        } else {

                                                                                                            m_xOwner.SetCoverState(SNIPER2_COVER_END_LEFT);
                                                                                                        }
                                                                                                        RequestEndOfCoverMove(false, bCanPlaceBox1, bCanPlaceBox2, bRightInput);

                                                                                                        xInput.Zero();
                                                                                                        return;
                                                                                                    }
                                                                                                }
                                                                                            } else {


                                                                                                Asura_Vector_3 xWallNormal(0.0f, 0.0f, 0.0f);



                                                                                                if (bRightInput && bRightInput) {

                                                                                                    m_xCoverMoveDirection = m_xRightSideCorner.m_xTargetNormal;
                                                                                                    m_xCoverMovePosition = m_xRightSideCorner.m_xTargetPosition + Asura_Vector_3(0.0f, Sniper2_Actor_MoveTestsHandler::s_fCoverMinimumHeight / 2.0f, 0.0f);

                                                                                                } else {

                                                                                                    m_xCoverMoveDirection = m_xLeftSideCorner.m_xTargetNormal;
                                                                                                    m_xCoverMovePosition = m_xLeftSideCorner.m_xTargetPosition + Asura_Vector_3(0.0f, Sniper2_Actor_MoveTestsHandler::s_fCoverMinimumHeight / 2.0f, 0.0f);
                                                                                                }

                                                                                                m_xCoverMovePosition += m_xCoverMoveDirection * Sniper2_Actor_MoveTestsHandler::s_fDistanceToCover;


                                                                                                m_eCoverMoveType = SNIPER2_COVER_CORNERING;
                                                                                                CoverFloorVerification(m_xCoverMovePosition, m_xCoverMoveDirection);
                                                                                                RequestMoveStart(true);
                                                                                                xInput.Zero();
                                                                                                m_uMoveTestsBits = m_uMoveTestsBits & 0xFFFFFBFF;
                                                                                                m_uMoveTestsBits = m_uMoveTestsBits & 0xFFFFF7FF;
                                                                                                return;
                                                                                            }
                                                                                        } else {

                                                                                            xInput.Zero();


                                                                                            if (m_eCoverMoveType == SNIPER2_COVER_CORNERING) {

                                                                                                RequestMoveStart(true);
                                                                                            } else {
                                                                                                if (!bLeftInput) {
                                                                                                    if (bRightInput && !bRightInput) {
                                                                                                        if (bRightInput) {

                                                                                                            m_xOwner.SetCoverState(SNIPER2_COVER_END_RIGHT);

                                                                                                        } else {

                                                                                                            m_xOwner.SetCoverState(SNIPER2_COVER_END_LEFT);
                                                                                                        }
                                                                                                    }
                                                                                                    return;



                                                                                                    if (!bLeftInput && !bRightInput) {

                                                                                                        xInput.Zero();

                                                                                                        return;
                                                                                                    }
                                                                                                    m_xCoverBoundMovement = m_xDirForTests;
                                                                                                }
                                                                                            }
                                                                                        }
                                                                                    }
                                                                                }
                                                                            }
                                                                        }
                                                                    }
                                                                }
                                                            }
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}





































































// match: 0x01725B20
// Sniper2_Actor_MoveTestsHandler::GetNewCoverFaceState
Sniper2_CoverState Sniper2_Actor_MoveTestsHandler::GetNewCoverFaceState(bool bLeftInput, bool bRightInput, bool bStationary)
{
    bool bIsDPMiddle;
    bool bShouldFaceLeft;
    bool bShouldFaceRight;
    bool bShouldBeMiddle;
    Asura_Vector_3 xCP = m_xFacingDir ^ m_xLookDir;
    bIsDPMiddle = false;
    if (!bLeftInput) {
        if (bStationary) {
            if (!m_xOwner.IsAtEndOfCover() && xCP.y > 0.0f) {
                bShouldFaceLeft = !bIsDPMiddle;
                if (!bRightInput) {
                    if (bStationary) {
                        if (!m_xOwner.IsAtEndOfCover() && 0.0f > xCP.y) {
                            bShouldFaceRight = !bIsDPMiddle;
                            if (bStationary) {
                                if (!m_xOwner.IsAtEndOfCover() && bIsDPMiddle) {
                                } else {
                                }
                                bShouldBeMiddle = false;
                                if (bShouldFaceLeft) {
                                    if (m_xOwner.IsFacingLeftInCover()) {
                                        if (bShouldFaceRight) {
                                            if (m_xOwner.IsFacingRightInCover()) {
                                                if (bShouldBeMiddle) {
                                                    if (!m_xOwner.IsFacingRightInCover()) {
                                                        if (m_xOwner.IsFacingLeftInCover()) {
                                                            if (bShouldFaceLeft) {
                                                                return SNIPER2_COVER_FACE_LEFT;
                                                            } else {
                                                                if (bShouldFaceRight) {
                                                                    return SNIPER2_COVER_FACE_RIGHT;
                                                                } else {
                                                                    return SNIPER2_COVER_FACE_MIDDLE;
                                                                }
                                                            }
                                                        }
                                                        m_xOwner.GetCoverState(false);
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return m_xOwner.GetCoverState(false);
}
// match: 0x01725E20
// Sniper2_Actor_MoveTestsHandler::CheckConcaveCorner
void Sniper2_Actor_MoveTestsHandler::CheckConcaveCorner(Asura_Vector_3 &xInput)
{
    float fDist;
    float fAmount;
    Asura_Vector_3 xStartPos = m_xPosForTests - m_xFacingDir * Sniper2_Actor_MoveTestsHandler::s_fDistanceToCover * 0.949999988f - Asura_Vector_3(0.0f, Sniper2_Actor_MoveTestsHandler::s_fCoverMinimumHeight / 2.0f, 0.0f);
    Asura_Vector_3 xObjectNormal(0.0f, 0.0f, 0.0f);
    fDist = DistanceToObject(xStartPos, Sniper2_Actor_MoveTestsHandler::s_fCoverMinimumWidth, m_xDirForTests, 0.0f, false, &xObjectNormal);
    if (Sniper2_Actor_MoveTestsHandler::s_fCoverMinimumWidth > fDist) {
        xInput.Zero();
        m_eCoverMoveType = SNIPER2_NONE;
        return;
        Asura_Vector_3 xWallNormal(0.0f, 0.0f, 0.0f);
        xInput.Zero();
        m_eCoverMoveType = SNIPER2_NONE;
        Asura_Matrix_3x3 xMat;
        Asura_Maths::OrientationFromDirection(xMat, xObjectNormal);
        Asura_Vector_3 xDirForLastCheck(0.0f, 0.0f, 0.0f);
        fAmount = Sniper2_Actor_MoveTestsHandler::s_xCoverPosture.MinX;
        if (xInput.x > 0.0f) {
            fAmount = Sniper2_Actor_MoveTestsHandler::s_xCoverPosture.MaxX;
            xDirForLastCheck = Asura_Vector_3(xMat.e11, xMat.e21, xMat.e31).operator-();
        } else {
            xDirForLastCheck = Asura_Vector_3(xMat.e11, xMat.e21, xMat.e31);
        }
        fAmount = Asura_Maths::Abs(fAmount);
        m_xCoverMovePosition = xStartPos + m_xDirForTests * fDist + xDirForLastCheck * fAmount;
        if (CoverSizeVerification(m_xCoverMovePosition, xObjectNormal, true)) {
            Asura_Vector_3 xDiff = m_xCoverMovePosition - xStartPos;
            m_xCoverMovePosition += Asura_Vector_3(0.0f, Sniper2_Actor_MoveTestsHandler::s_fCoverMinimumHeight / 2.0f, 0.0f);
            m_xCoverMoveDirection = xObjectNormal;
            m_xCoverMovePosition += m_xCoverMoveDirection * Sniper2_Actor_MoveTestsHandler::s_fDistanceToCover;
            m_eCoverMoveType = SNIPER2_COVER_CORNERING;
            m_uExtraFlagsToIgnore = 16384;
            CoverFloorVerification(m_xCoverMovePosition, m_xCoverMoveDirection);
            m_eCoverMoveType = SNIPER2_NONE;
            xInput.Zero();
        } else {
            xInput.Zero();
            m_eCoverMoveType = SNIPER2_NONE;
        }
        return;
    }
    m_eCoverMoveType = SNIPER2_NONE;
}



















// match: 0x017264A0
// Sniper2_Actor_MoveTestsHandler::CheckConvexCorner
void Sniper2_Actor_MoveTestsHandler::CheckConvexCorner(Asura_Vector_3 &xInput)
{
    float fDist;
    Asura_Vector_3 xStartPos;
    float fDP;
    float fAmount;
    xStartPos.y = xStartPos.y - Sniper2_Actor_MoveTestsHandler::s_fCoverMinimumHeight / 2.0f;
    Asura_Vector_3 xObjectNormal(0.0f, 0.0f, 0.0f);
    fDist = DistanceToObject(xStartPos, Sniper2_Actor_MoveTestsHandler::s_fCoverMinimumWidth, m_xFacingDir.operator-(), 0.0f, false, &xObjectNormal);
    if (Sniper2_Actor_MoveTestsHandler::s_fCoverMinimumWidth > fDist) {
        Asura_Vector_3 xWallNormal(0.0f, 0.0f, 0.0f);
        fDP = xObjectNormal * xWallNormal;
        if (fDP >= Asura_Maths::Cosine(Sniper2_Actor_MoveTestsHandler::s_fConvexCornerAngleMin)) {
            Asura_Matrix_3x3 xMat;
            Asura_Maths::OrientationFromDirection(xMat, xObjectNormal);
            fAmount = Sniper2_Actor_MoveTestsHandler::s_xCoverPosture.MinX;
            if (m_xOwner.IsFacingRightInCover()) {
                fAmount = Sniper2_Actor_MoveTestsHandler::s_xCoverPosture.MaxX;
            }
            fAmount = Asura_Maths::Abs(fAmount);
            if (xInput.x > 0.0f) {
                m_xCoverMovePosition = xStartPos - m_xFacingDir * fDist - Asura_Vector_3(xMat.e11, xMat.e21, xMat.e31) * fAmount;
            } else {
                m_xCoverMovePosition = xStartPos - m_xFacingDir * fDist + Asura_Vector_3(xMat.e11, xMat.e21, xMat.e31) * fAmount;
            }
            if (CoverSizeVerification(m_xCoverMovePosition, xObjectNormal, true)) {
                if (xInput.x > 0.0f) {
                    m_xRightSideCorner.m_xOriginNormal = xWallNormal;
                    m_xRightSideCorner.m_xTargetNormal = xObjectNormal;
                    m_xRightSideCorner.m_xTargetPosition = m_xCoverMovePosition;
                    m_uMoveTestsBits = m_uMoveTestsBits | 1024;
                } else {
                    m_xLeftSideCorner.m_xOriginNormal = xWallNormal;
                    m_xLeftSideCorner.m_xTargetNormal = xObjectNormal;
                    m_xLeftSideCorner.m_xTargetPosition = m_xCoverMovePosition;
                    m_uMoveTestsBits = m_uMoveTestsBits | 2048;
                }
                return;
            }
            xInput.Zero();
            m_uMoveTestsBits = m_uMoveTestsBits & 0xFFFFFFFB;
        }
    }
}



























// match: 0x01726B30
// Sniper2_Actor_MoveTestsHandler::RequestEndOfCoverMove
void Sniper2_Actor_MoveTestsHandler::RequestEndOfCoverMove(bool bFloorCheck, bool bTopCheck, bool bBottomCheck, bool bAtRightEnd)
{
    float fWorst;
    m_uActorSummaryBits = m_uActorSummaryBits | 64;
    fWorst = fINVALID_MEASUREMENT;
    Asura_Vector_3 xStartPos;
    if (bTopCheck) {
        xStartPos.y = xStartPos.y - (Sniper2_Actor_MoveTestsHandler::s_fCoverMinimumHeight - Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric);
        fWorst = DistanceToObject(xStartPos, Sniper2_Actor_MoveTestsHandler::s_fCoverMinimumWidth, m_xDirForTests.operator-(), 0.0f, false, NULL);
    }
    if (bBottomCheck) {
        xStartPos.y = xStartPos.y - Sniper2_Actor_MoveTestsHandler::s_fCoverMinimumHeight / 4.0f;
        fWorst = Asura_Maths::Min<float>(fWorst, DistanceToObject(xStartPos, Sniper2_Actor_MoveTestsHandler::s_fCoverMinimumWidth, m_xDirForTests.operator-(), 0.0f, false, NULL));
    }
    if (bFloorCheck) {
        xStartPos = m_xPosForTests + m_xDirForTests * (Sniper2_Actor_MoveTestsHandler::s_fCoverMinimumWidth + Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric);
        xStartPos.y = xStartPos.y + Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric;
        fWorst = Asura_Maths::Min<float>(fWorst, DistanceToObject(xStartPos, Sniper2_Actor_MoveTestsHandler::s_fCoverMinimumWidth, m_xDirForTests.operator-(), 0.0f, false, NULL));
    }
    if (fWorst != fINVALID_MEASUREMENT) {
        m_xCoverMovePosition = m_xPosForTests + m_xDirForTests * (Sniper2_Actor_MoveTestsHandler::s_fCoverMinimumWidth + Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric - fWorst);
        if (bAtRightEnd) {
        } else {
        }
        m_xCoverMoveDirection = m_xDirForTests;
        Asura_Vector_3 xOffset = m_xCoverMovePosition - m_xPosForTests;
        m_xPosForTests = m_xCoverMovePosition;
        m_eCoverMoveType = SNIPER2_COVER_END;
        CoverFloorVerification(m_xCoverMovePosition, m_xFacingDir);
        RequestMoveStart(true);
        CheckEmergeFromCover();
    }
}


















// match: 0x01727160
// Sniper2_Actor_MoveTestsHandler::CanEmergeTop
bool Sniper2_Actor_MoveTestsHandler::CanEmergeTop(bool bForceCheck)
{
    Asura_Bounding_Box xEmergeTestBB;
    if (bForceCheck) {
        xEmergeTestBB.MinX = -Sniper2_Actor_MoveTestsHandler::s_fCoverMinimumWidth / 4.0f;
        xEmergeTestBB.MaxX = Sniper2_Actor_MoveTestsHandler::s_fCoverMinimumWidth / 4.0f;
        xEmergeTestBB.MinZ = Sniper2_Actor_MoveTestsHandler::s_fDistanceToCover - Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric;
        xEmergeTestBB.MaxZ = Sniper2_Actor_MoveTestsHandler::s_fDistanceToCover + Sniper2_Actor_MoveTestsHandler::s_fMaxVaultThickness;
        xEmergeTestBB.MinY = -Sniper2_Actor_MoveTestsHandler::s_fCoverMinimumHeight * 1.5f;
        xEmergeTestBB.MaxY = -Sniper2_Actor_MoveTestsHandler::s_fCoverMinimumHeight - Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric / 2.0f;
        Asura_Vector_3 xAddOn(0.0f, 0.0f, 0.0f);
        if (bForceCheck) {
            xAddOn = m_xDirForTests * Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric;
        }
        if (IsVolumeFree(xEmergeTestBB, m_xPosForTests + xAddOn, m_xOriForTests, true, false, true)) {
            return true;
        }
    }
    return false;
}
// data: 0x01A39990
float dbg_fEmergeRightBackwards = 0.234f;
// data: 0x01A39994
float dbg_fEmergeLeftBackwards = 0.534f;



// match: 0x017273A0
// Sniper2_Actor_MoveTestsHandler::CheckEmergeFromCover
void Sniper2_Actor_MoveTestsHandler::CheckEmergeFromCover()
{
    float fEmergeSideOffset;
    float fMovementOffset;
    float fEdgeDistance;
    float fEmergedSideBackMove;
    Asura_Bounding_Box xEmergeTestBB;
    float fHeight;
    m_uMoveTestsBits = m_uMoveTestsBits & 0xFFFFEFFF;
    Sniper2_Actor_MoveTestsHandler::s_uCurrentColour = Sniper2_Actor_MoveTestsHandler::s_uMoveColours[13];
    Asura_Vector_3 xDir(m_xOriForTests.e11, 0.0f, m_xOriForTests.e31);
    fEmergeSideOffset = Sniper2_Actor_MoveTestsHandler::s_fEmergeRightOffset;
    fEmergedSideBackMove = dbg_fEmergeRightBackwards;
    if (m_xOwner.IsFacingLeftInCover()) {
        xDir = Asura_Vector_3(-m_xOriForTests.e11, 0.0f, -m_xOriForTests.e31);
        fEmergeSideOffset = Sniper2_Actor_MoveTestsHandler::s_fEmergeLeftOffset;
        fEmergedSideBackMove = dbg_fEmergeLeftBackwards;
    }
    Asura_Vector_3 xMovementDir = xDir * fEmergeSideOffset + m_xFacingDir * fEmergedSideBackMove;
    fMovementOffset = xMovementDir.Normalise();
    fEdgeDistance = Sniper2_Actor_MoveTestsHandler::DistanceToObject(m_xPosForTests - Asura_Vector_3(0.0f, Sniper2_Actor_MoveTestsHandler::s_fCoverMinimumHeight / 2.0f, 0.0f), fMovementOffset, xMovementDir, 0, m_xOwnerPhysHandle, 0.0f, false, NULL);
    if (fMovementOffset > fEdgeDistance) {
        m_eCoverMoveType = SNIPER2_NONE;
    } else {
        Asura_Vector_3 xEdgeNormal(0.0f, 0.0f, 0.0f);
        Asura_Vector_3 xStartPos = m_xPosForTests - m_xFacingDir * Sniper2_Actor_MoveTestsHandler::s_fDistanceToCover * 1.10000002f + xDir * fEmergeSideOffset;
        xStartPos.y = xStartPos.y - (Sniper2_Actor_MoveTestsHandler::s_fCoverMinimumHeight - Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric);
        fEdgeDistance = DistanceToObject(xStartPos, fEmergeSideOffset, xDir.operator-(), 0.0f, false, &xEdgeNormal);
        if (fEmergeSideOffset > fEdgeDistance) {
            xEdgeNormal.y = 0.0f;
            m_xCoverMovePosition = m_xPosForTests + xDir * fEmergeSideOffset + m_xFacingDir * fEmergedSideBackMove;
            m_xCoverMoveDirection = m_xFacingDir.operator-();
            Asura_Matrix_3x3 xMat;
            Asura_Maths::OrientationFromDirection(xMat, m_xCoverMoveDirection);
            xEmergeTestBB.MinX = Sniper2_Actor_MoveTestsHandler::s_xCoverPosture.MinX;
            xEmergeTestBB.MaxX = Sniper2_Actor_MoveTestsHandler::s_xCoverPosture.MaxX;
            xEmergeTestBB.MinY = Sniper2_Actor_MoveTestsHandler::s_xCoverPosture.MinY;
            xEmergeTestBB.MaxY = Sniper2_Actor_MoveTestsHandler::s_xCoverPosture.MaxY;
            xEmergeTestBB.MinZ = Sniper2_Actor_MoveTestsHandler::s_xCoverPosture.MinZ;
            xEmergeTestBB.MaxZ = Sniper2_Actor_MoveTestsHandler::s_xCoverPosture.MaxZ;
            xEmergeTestBB.MaxY = xEmergeTestBB.MaxY - 2.0f * Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric;
            if (IsVolumeFree(xEmergeTestBB, m_xCoverMovePosition, xMat, true, true, true)) {
                xEmergeTestBB.MinY = -Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric * 2.0f;
                xEmergeTestBB.MaxY = Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric * 2.0f;
                xEmergeTestBB.MaxX = xEmergeTestBB.MaxX - Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric;
                xEmergeTestBB.MinX = xEmergeTestBB.MinX + Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric;
                xEmergeTestBB.MaxZ = xEmergeTestBB.MaxZ - Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric;
                xEmergeTestBB.MinZ = xEmergeTestBB.MinZ + Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric;
                if (!IsVolumeFree(xEmergeTestBB, m_xCoverMovePosition, xMat, true, false, true)) {
                    fHeight = ObjectHeight(Sniper2_Actor_MoveTestsHandler::s_fCoverMinimumHeight / 2.0f, 0.0f, m_xCoverMovePosition + Asura_Vector_3(0.0f, Sniper2_Actor_MoveTestsHandler::s_fCoverMinimumHeight / 4.0f, 0.0f), false);
                    if (Sniper2_Actor_MoveTestsHandler::s_fCoverMinimumHeight / 2.0f >= fHeight) {
                        m_xCoverMovePosition.y = fHeight - Sniper2_Actor_MoveTestsHandler::s_fCoverMinimumHeight / 4.0f + m_xCoverMovePosition.y;
                        m_eCoverMoveType = SNIPER2_COVER_EMERGE;
                        m_uMoveTestsBits = m_uMoveTestsBits | 4096;
                    } else {
                        m_eCoverMoveType = SNIPER2_NONE;
                    }

                } else {


                    m_eCoverMoveType = SNIPER2_NONE;
                }

            } else {


                m_eCoverMoveType = SNIPER2_NONE;
            }

        } else {


            m_eCoverMoveType = SNIPER2_NONE;
        }
    }


    if (m_eCoverMoveType != SNIPER2_COVER_EMERGE) {

        if (CanEmergeTop(false)) {

            m_eCoverMoveType = SNIPER2_COVER_EMERGE;
            m_xCoverMoveDirection = m_xFacingDir.operator-();
            m_xCoverMovePosition = m_xPosForTests + m_xFacingDir * Sniper2_Actor_MoveTestsHandler::s_fEmergeTopOffset;



            fHeight = ObjectHeight(Sniper2_Actor_MoveTestsHandler::s_fCoverMinimumHeight / 2.0f, 0.0f, m_xCoverMovePosition + Asura_Vector_3(0.0f, Sniper2_Actor_MoveTestsHandler::s_fCoverMinimumHeight / 4.0f, 0.0f), false);
            if (Sniper2_Actor_MoveTestsHandler::s_fCoverMinimumHeight / 2.0f >= fHeight) {

                m_xCoverMovePosition.y = fHeight - Sniper2_Actor_MoveTestsHandler::s_fCoverMinimumHeight / 4.0f + m_xCoverMovePosition.y;
            }

            return;
        }
        m_eCoverMoveType = SNIPER2_NONE;

    }
}




























// match: 0x01727D80
// Sniper2_Actor_MoveTestsHandler::CheckLookInputLimitation
void Sniper2_Actor_MoveTestsHandler::CheckLookInputLimitation(Asura_Vector_3 &xNewAim)
{
    Sniper2_Animation_BodyRig *pxBodyRig;
    Asura_Euler_3 xFlatEuler;
    Sniper2_Vertebrate_AnimationHandler *pxHandler;
    Sniper2_ClientEntity_Turret *pxTurret;
    float fTurnSettle;
    float fAbsPhi;
    float fTurnBig;
    float fOSAimPhi;
    float fMaxAimRightLeft;
    float fTurnSmall;
    float fTurnAngle;
    float fAngleProportion;
    pxHandler = m_xOwner.GetAnimationHandler();
    if (pxHandler != NULL) {
    } else {
    }
    pxBodyRig = NULL;
    if (pxBodyRig == NULL) {
        return;
    }
    Asura_Matrix_3x3 xUAClientOri;
    xFlatEuler.ToMatrix(xUAClientOri);
    Asura_AMatrix3x3 xClientOri(xUAClientOri);
    Asura_AVector3 xCurrentAim;
    m_xOwner.GetAimDirection(xCurrentAim);
    if (m_xOwner.IsMounted()) {
        pxTurret = Sniper2_ClientEntity_Turret::FindEntity(m_xOwner.GetOccupiedTurretGuid());
        if (pxTurret != NULL) {
            if (!pxTurret->IsDirectionInFieldOfFire(xNewAim)) {
                Asura_Quat xRot;
                Asura_Euler_3 xEulerRot;
                xRot.ToEuler(xEulerRot);
                xEulerRot.x = Asura_Maths::ClampToRange<float>(xEulerRot.x, -pxTurret->GetMaxVerticalAngle() / 2.0f, pxTurret->GetMaxVerticalAngle() / 2.0f);
                xRot.FromEuler(xEulerRot);
            }
        }
    }
    Asura_AVector3 xOSAim(xNewAim);
    xOSAim = xClientOri.ApplyTranspose(xOSAim);
    if (!m_xOwner.IsMoveInProgress()) {
        fAbsPhi = Asura_Maths::Abs(fOSAimPhi);
        fMaxAimRightLeft = pxBodyRig->GetMaxAimRightLeft();
        fTurnAngle = 0.0f;
        if (m_xOwner.IsMounted()) {
        } else {
        }
        fTurnBig = Sniper2_Animation_BodyRig::GetStartTurn90Percentage();
        if (m_xOwner.IsMounted()) {
        } else {
        }
        fTurnSmall = Sniper2_Animation_BodyRig::GetStartTurn45Percentage();
        if (m_xOwner.IsMounted()) {
        } else {
        }
        fTurnSettle = 1.0f;
        if (fAbsPhi > fTurnBig * fMaxAimRightLeft) {
            if (m_xOwner.IsMounted()) {
            } else {
            }
            fAngleProportion = 1.0f;
            if (0.0f > fOSAimPhi) {
                fTurnAngle = -fMaxAimRightLeft * fAngleProportion;
            } else {
                fTurnAngle = fMaxAimRightLeft * fAngleProportion;
            }
        } else {
            if (fAbsPhi > fTurnSmall * fMaxAimRightLeft) {
                if (m_xOwner.IsMounted()) {
                } else {
                }
                fAngleProportion = 0.5f;
                if (0.0f > fOSAimPhi) {
                    if (pxBodyRig->HasTurnLeft45Anim()) {
                        fTurnAngle = -fMaxAimRightLeft * fAngleProportion;
                    } else {
                        if (pxBodyRig->HasTurnRight45Anim()) {
                            fTurnAngle = fMaxAimRightLeft * fAngleProportion;
                        }
                    }
                    if (m_xOwner.IsMounted() && fAbsPhi > fTurnSettle * fMaxAimRightLeft) {
                        if (pxBodyRig->IsTurretAboutToSettle()) {
                            if (0.0f > fOSAimPhi) {
                                fTurnAngle = -fMaxAimRightLeft / 3.0f;
                            } else {
                                fTurnAngle = fMaxAimRightLeft / 3.0f;
                            }
                        }
                    }
                    if (fTurnAngle != 0.0f) {
                        if (m_xOwner.IsProned()) {
                            if (m_eMoveType != SNIPER2_NONE) {
                                RequestMoveStart(false);
                            } else {
                                pxBodyRig->ResetTurnIdleTimer();
                            }
                            xNewAim = Asura_Vector_3(xCurrentAim);
                            return;
                        }
                        if (m_xOwner.IsMounted()) {
                            if (!IsTurretTurnTargetFree(fTurnAngle / fMaxAimRightLeft)) {
                                pxBodyRig->ResetTurnIdleTimer();
                                xNewAim = Asura_Vector_3(xCurrentAim);
                            }
                        }
                    }
                }
            }
        }
    }
}

// match: 0x01728C00
// Sniper2_Actor_MoveTestsHandler::IsTurretTurnTargetFree
bool Sniper2_Actor_MoveTestsHandler::IsTurretTurnTargetFree(float fTurnAngleProportion)
{
    Sniper2_ClientEntity_Turret *pxTurret;
    Asura_Bounding_Box xPostureBox;
    float fAbsProportion;
    Asura_AMatrix3x3 xOriA;
    pxTurret = Sniper2_ClientEntity_Turret::FindEntity(m_xOwner.GetOccupiedTurretGuid());
    if (pxTurret != NULL) {
        if (m_xOwner.GetPhysicsObject()) {
            if (m_xOwner.GetPhysicsObject()->GetCollisionObject()) {
                Asura_AVector3 xTargetVector;
                fAbsProportion = Asura_Maths::Abs(fTurnAngleProportion);
                if (fAbsProportion > 1.0f) {
                    xTargetVector = Sniper2_Actor_MoveTestsHandler::s_xTurretBigTurn;
                } else {
                    if (fAbsProportion > 0.5f) {
                        xTargetVector = Sniper2_Actor_MoveTestsHandler::s_xTurretSmallTurn;
                    } else {
                        xTargetVector = Sniper2_Actor_MoveTestsHandler::s_xTurretSettle;
                    }
                }
                if (fTurnAngleProportion > 0.0f) {
                }
                xTargetVector = xTargetVector * xOriA;
                xPostureBox.MinX = m_xOwner.GetPhysicsObject()->GetCollisionObject()->GetBoundingBox().MinX;
                xPostureBox.MaxX = m_xOwner.GetPhysicsObject()->GetCollisionObject()->GetBoundingBox().MaxX;
                xPostureBox.MinY = m_xOwner.GetPhysicsObject()->GetCollisionObject()->GetBoundingBox().MinY;
                xPostureBox.MaxY = m_xOwner.GetPhysicsObject()->GetCollisionObject()->GetBoundingBox().MaxY;
                xPostureBox.MinZ = m_xOwner.GetPhysicsObject()->GetCollisionObject()->GetBoundingBox().MinZ;
                xPostureBox.MaxZ = m_xOwner.GetPhysicsObject()->GetCollisionObject()->GetBoundingBox().MaxZ;
                m_xOwner.GetPhysicsObject()->GetCollisionObject()->GetBoundingBox();
                xPostureBox.MaxY = xPostureBox.MaxY - Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric;
                Asura_OBB xOBB(xPostureBox, xOriA);
                Asura_Physics_MovementQuery xMoveQuery(Asura_AVector3(m_xPosForTests), xTargetVector, xOBB, Asura_Physics_MovementQuery::ASURA_PMQCP_SPHERESTACK, 4, true, false, false, false, true, false, 0xFFFFFFFF, 0xFFFFFFFF);
                xMoveQuery.SetHandleToIgnore(m_xOwnerPhysHandle);
                xMoveQuery.SetSecondHandleToIgnore(pxTurret->GetPhysicsObjectHandle());
                xMoveQuery.SetFlagsToIgnore(Sniper2_Actor_MoveTestsHandler::s_usBaseFlagsIgnore);
                xMoveQuery.SetCollideWithStaticObjects(true);
                xMoveQuery.SetCollideWithDynamicObjects(true);
                xMoveQuery.SetCollideWithActorObjects(true);
                xMoveQuery.SetCollideWithExternalControlObjects(true);
                xMoveQuery.SetCollideWithEnvironment(true);
                xMoveQuery.SetAllowCollisionsWithRenderMesh(false);
                Asura_Physics_MovementQuery_Results xMoveResults(xMoveQuery);
                if (xMoveResults.GetLastCollidedObjectHandle() == -1) {
                } else {
                }
                return false;
            }
        }
    }
    return false;
}
// match: 0x017290F0
// Sniper2_Actor_MoveTestsHandler::IsProneTargetOrientationValid
bool Sniper2_Actor_MoveTestsHandler::IsProneTargetOrientationValid(const Asura_Matrix_3x3 &xTargetOri)
{
    const Sniper2_Collision_Descriptor *pxDesc;
    const Asura_LOS_OutputData *pxLOSOutput;
    Asura_Bounding_Box xPronePosture;
    float fDist;
    Asura_LOS_InputData xLOSStairs(Asura_Maths::ZeroVector3, Asura_Maths::ZeroVector3, 0u);
    bool bTurnedLeft;
    bool bFoundStairs;
    static unsigned char ucIgnore;
    float fPushOffset;
    m_uExtraFlagsToIgnore = 8192;
    Asura_Vector_3 xNewFacing(xTargetOri.e13, xTargetOri.e23, xTargetOri.e33);
    Asura_Vector_3 xNewRight(xTargetOri.e11, xTargetOri.e21, xTargetOri.e31);
    bTurnedLeft = false;
    bTurnedLeft = true;
    xPronePosture.Zero();
    pxDesc = Sniper2_Collision_Descriptor::GetDataByHash(0xF159DCE1);
    if (pxDesc != NULL) {
        if (pxDesc->GetCollisionBox()) {
            xPronePosture.MinX = pxDesc->GetCollisionBox()->GetBoundingBox().MinX;
            xPronePosture.MaxX = pxDesc->GetCollisionBox()->GetBoundingBox().MaxX;
            xPronePosture.MinY = pxDesc->GetCollisionBox()->GetBoundingBox().MinY;
            xPronePosture.MaxY = pxDesc->GetCollisionBox()->GetBoundingBox().MaxY;
            xPronePosture.MinZ = pxDesc->GetCollisionBox()->GetBoundingBox().MinZ;
            xPronePosture.MaxZ = pxDesc->GetCollisionBox()->GetBoundingBox().MaxZ;
            pxDesc->GetCollisionBox()->GetBoundingBox();
        } else {
            ASURA_ASSERT(false, "could not get prone posture collision bounding box");
        }
        Asura_Vector_3 xTestPos = m_xPosForTests + xNewFacing * xPronePosture.MaxZ;
        if (bTurnedLeft) {
            xTestPos += xNewRight * xPronePosture.MinX;
        } else {
            xTestPos += xNewRight * xPronePosture.MaxX;
        }
        xLOSStairs.m_uPolyFlagsToTestFor = 8192u;
        xLOSStairs.m_uPolyFlagsToIgnore = 0u;
        pxLOSOutput = Asura_LOS::TestAgainstEnvironment(&xLOSStairs);
        bFoundStairs = pxLOSOutput->m_bHitEnvironment;
        fDist = fINVALID_MEASUREMENT;
        if (!bFoundStairs) {
            xTestPos = m_xPosForTests + xNewFacing * Sniper2_Actor_MoveTestsHandler::s_fProneElbowOffset;
            if (bTurnedLeft) {
                xTestPos += xNewRight * xPronePosture.MinX;
            } else {
                xTestPos += xNewRight * xPronePosture.MaxX;
            }
            xTestPos.y = xTestPos.y - Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric;
            fDist = DistanceToObject(xTestPos, Sniper2_Actor_MoveTestsHandler::s_fProneHeightCheck, Asura_Vector_3(0.0f, 1.0f, 0.0f), 0.0f, false, NULL);
        }
        if (fDist != fINVALID_MEASUREMENT) {
            xTestPos = m_xPosForTests + xNewFacing * xPronePosture.MinZ;
            if (bTurnedLeft) {
                xTestPos += xNewRight * xPronePosture.MaxX;
            } else {
                xTestPos += xNewRight * xPronePosture.MinX;
            }
            xLOSStairs.m_uPolyFlagsToTestFor = 8192u;
            xLOSStairs.m_uPolyFlagsToIgnore = 0u;
            pxLOSOutput = Asura_LOS::TestAgainstEnvironment(&xLOSStairs);
            bFoundStairs = pxLOSOutput->m_bHitEnvironment;
            if (!bFoundStairs) {
                xTestPos = m_xPosForTests + xNewFacing * Sniper2_Actor_MoveTestsHandler::s_fProneAnkleOffset;
                if (bTurnedLeft) {
                    xTestPos += xNewRight * xPronePosture.MaxX;
                } else {
                    xTestPos += xNewRight * xPronePosture.MinX;
                }
                xTestPos.y = xTestPos.y - Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric;
                fDist = DistanceToObject(xTestPos, Sniper2_Actor_MoveTestsHandler::s_fProneHeightCheck, Asura_Vector_3(0.0f, 1.0f, 0.0f), 0.0f, false, NULL);
            } else {
                fDist = fINVALID_MEASUREMENT;
            }
            if (fDist == fINVALID_MEASUREMENT) {
                if (bFoundStairs) {
                } else {
                }
                fPushOffset = Sniper2_Actor_MoveTestsHandler::s_fProneAnkleOffset;
                if (bTurnedLeft) {
                    fPushOffset = fPushOffset + xPronePosture.MaxX;
                } else {
                    fPushOffset = fPushOffset - xPronePosture.MinX;
                }
                m_xMovePosition = m_xPosForTests - xNewFacing * fPushOffset;
                m_eMoveType = SNIPER2_PRONE_TURN;
                xTestPos = m_xMovePosition + xNewFacing * Sniper2_Actor_MoveTestsHandler::s_fProneElbowOffset;
                if (bTurnedLeft) {
                    xTestPos += xNewRight * xPronePosture.MinX;
                } else {
                    xTestPos += xNewRight * xPronePosture.MaxX;
                }
                xTestPos.y = xTestPos.y - Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric;
                fDist = DistanceToObject(xTestPos, Sniper2_Actor_MoveTestsHandler::s_fProneHeightCheck, Asura_Vector_3(0.0f, 1.0f, 0.0f), 0.0f, false, NULL);
                if (fDist == fINVALID_MEASUREMENT) {
                    m_eMoveType = SNIPER2_NONE;
                    return false;
                }
            }
        } else {
            if (bFoundStairs) {
            } else {
            }
            fPushOffset = Sniper2_Actor_MoveTestsHandler::s_fProneElbowOffset;
            if (bTurnedLeft) {
                fPushOffset = fPushOffset + xPronePosture.MinX;
            } else {
                fPushOffset = fPushOffset - xPronePosture.MaxX;
            }
            m_xMovePosition = m_xPosForTests - xNewFacing * fPushOffset;
            m_eMoveType = SNIPER2_PRONE_TURN;
            xTestPos = m_xMovePosition + xNewFacing * Sniper2_Actor_MoveTestsHandler::s_fProneAnkleOffset;
            if (bTurnedLeft) {
                xTestPos += xNewRight * xPronePosture.MaxX;
            } else {
                xTestPos += xNewRight * xPronePosture.MinX;
            }
            xTestPos.y = xTestPos.y - Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric;
            fDist = DistanceToObject(xTestPos, Sniper2_Actor_MoveTestsHandler::s_fProneHeightCheck, Asura_Vector_3(0.0f, 1.0f, 0.0f), 0.0f, false, NULL);
            if (fDist == fINVALID_MEASUREMENT) {
                m_eMoveType = SNIPER2_NONE;
                return false;
            }
        }
        if (m_eMoveType == SNIPER2_PRONE_TURN) {
            m_xMoveDirection = xNewFacing;
            xTestPos = m_xMovePosition;
            xTestPos.y = xTestPos.y - Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric;
            if (!IsVolumeFree(xPronePosture, xTestPos, xTargetOri, true, true, true)) {
                m_eMoveType = SNIPER2_NONE;
            }
            return false;
        }
    }
    return true;
}


















































// match: 0x01729E40
// Sniper2_Actor_MoveTestsHandler::IsProneTargetOrientationValid
bool Sniper2_Actor_MoveTestsHandler::IsProneTargetOrientationValid(const Asura_Matrix_3x3 &xCurrentOri, float fYAxiRotationAngle)
{
    Asura_Vector_3 xFacing(xCurrentOri.e13, xCurrentOri.e23, xCurrentOri.e33);
    Asura_Quat xRotate;
    xRotate.FromRotation(fYAxiRotationAngle, Asura_Vector_3(xCurrentOri.e12, xCurrentOri.e22, xCurrentOri.e32));
    xFacing = xRotate.RotateVector(xFacing);
    Asura_Matrix_3x3 xTargetOri;
    Asura_Maths::OrientationFromNormalAndDirection(xTargetOri, Asura_Vector_3(xCurrentOri.e12, xCurrentOri.e22, xCurrentOri.e32).operator-(), xFacing);
    return IsProneTargetOrientationValid(xTargetOri);
}
// match: 0x0172A070
// Sniper2_Actor_MoveTestsHandler::CheckMovementInputLimitation
void Sniper2_Actor_MoveTestsHandler::CheckMovementInputLimitation(Asura_Vector_3 &xInput)
{
    Asura_Matrix_3x3 xMat;
    bool bIgnoreZ;
    float fDist;
    float fCosAngleLimit;
    Asura_Bounding_Box xCollBB;
    bool bIgnoreX;
    static unsigned char ucIgnore;
    float fAddon;
    const Asura_LOS_OutputData *pxLOSOutput;
    Asura_LOS_InputData xLOSStairs(Asura_Maths::ZeroVector3, Asura_Maths::ZeroVector3, 0u);
    const Asura_LOS_OutputData *pxLOSOutput2;
    Asura_Vector_3 xLocalDown(xMat.e12, xMat.e22, xMat.e32);
    ASURA_ASSERT(false, "Prone orientation is beyong the slope angle limit, Verify object/collmesh setup in this area");
    if (CanDoProneToCrouchOrStand(false)) {
        m_xOwner.SetStance(SNIPER2_CROUCH, false);
    }
    return;
    Asura_Vector_3 xModifiedInput;
    xModifiedInput.Zero();
    bIgnoreX = false;
    bIgnoreZ = false;
    if (!m_xOwner.GetMovementSpeed()) {
        Asura_Maths::OrientationFromNormalAndDirection(xMat, xLocalDown.operator-(), m_xLookDir);
    }
    Asura_Vector_3 xLocalZ(xMat.e13, xMat.e23, xMat.e33);
    Asura_Vector_3 xLocalX(xMat.e11, xMat.e21, xMat.e31);
    xCollBB.MinX = Sniper2_Collision_Descriptor::GetDataByHash(0xF159DCE1)->GetCollisionBox()->GetBoundingBox().MinX;
    xCollBB.MaxX = Sniper2_Collision_Descriptor::GetDataByHash(0xF159DCE1)->GetCollisionBox()->GetBoundingBox().MaxX;
    xCollBB.MinY = Sniper2_Collision_Descriptor::GetDataByHash(0xF159DCE1)->GetCollisionBox()->GetBoundingBox().MinY;
    xCollBB.MaxY = Sniper2_Collision_Descriptor::GetDataByHash(0xF159DCE1)->GetCollisionBox()->GetBoundingBox().MaxY;
    xCollBB.MinZ = Sniper2_Collision_Descriptor::GetDataByHash(0xF159DCE1)->GetCollisionBox()->GetBoundingBox().MinZ;
    xCollBB.MaxZ = Sniper2_Collision_Descriptor::GetDataByHash(0xF159DCE1)->GetCollisionBox()->GetBoundingBox().MaxZ;
    Sniper2_Collision_Descriptor::GetDataByHash(0xF159DCE1)->GetCollisionBox()->GetBoundingBox();
    Asura_Vector_3 xStartPos;
    fDist = fINVALID_MEASUREMENT;
    fCosAngleLimit = Asura_Maths::Cosine(Sniper2_Actor_MoveTestsHandler::s_fSlopeAngleLimit);
    Asura_Vector_3 xNormal(0.0f, 0.0f, 0.0f);
    m_uExtraFlagsToIgnore = 8192;
    if (xInput.z != 0.0f) {
        if (xInput.z > 0.0f) {
        } else {
        }
        fAddon = xCollBB.MinZ - Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric;
        xStartPos = m_xPosForTests + xLocalX * (xCollBB.MaxX - Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric) + xLocalZ * fAddon - xLocalDown * Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric;
        xLOSStairs.m_uPolyFlagsToTestFor = 8192u;
        xLOSStairs.m_uPolyFlagsToIgnore = 0u;
        pxLOSOutput = Asura_LOS::TestAgainstEnvironment(&xLOSStairs);
        if (pxLOSOutput->m_bHitEnvironment) {
            bIgnoreZ = true;
        } else {
            xLOSStairs.m_xOrigin = m_xPosForTests + xLocalX * (xCollBB.MinX + Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric) + xLocalZ * fAddon - xLocalDown * Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric;
            pxLOSOutput2 = Asura_LOS::TestAgainstEnvironment(&xLOSStairs);
            if (pxLOSOutput2->m_bHitEnvironment) {
                bIgnoreZ = true;
            }
        }
        if (!bIgnoreZ) {
            if (xInput.z > 0.0f) {
            } else {
            }
            fAddon = Sniper2_Actor_MoveTestsHandler::s_fProneAnkleOffset - Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric;
            xStartPos = m_xPosForTests + xLocalX * (xCollBB.MaxX - Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric) + xLocalZ * fAddon - xLocalDown * Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric;
            fDist = DistanceToObject(xStartPos, Sniper2_Actor_MoveTestsHandler::s_fProneHeightCheck, xLocalDown, 0.0f, false, &xNormal);
            if (fDist != fINVALID_MEASUREMENT && -xNormal.y >= fCosAngleLimit) {
                xStartPos = m_xPosForTests + xLocalX * (xCollBB.MinX + Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric) + xLocalZ * fAddon - xLocalDown * Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric;
                fDist = DistanceToObject(xStartPos, Sniper2_Actor_MoveTestsHandler::s_fProneHeightCheck, xLocalDown, 0.0f, false, &xNormal);
                if (fDist != fINVALID_MEASUREMENT) {
                    if (fCosAngleLimit > -xNormal.y) {
                        bIgnoreZ = true;
                    }
                    bIgnoreZ = true;
                    xNormal.Zero();
                    if (xInput.x != 0.0f) {
                        if (xInput.x > 0.0f) {
                        } else {
                        }
                        fAddon = xCollBB.MinX - Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric;
                        xStartPos = m_xPosForTests + xLocalX * fAddon + xLocalZ * xCollBB.MaxZ - xLocalDown * Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric;
                        xLOSStairs.m_uPolyFlagsToTestFor = 8192u;
                        xLOSStairs.m_uPolyFlagsToIgnore = 0u;
                        pxLOSOutput = Asura_LOS::TestAgainstEnvironment(&xLOSStairs);
                        if (pxLOSOutput->m_bHitEnvironment) {
                            bIgnoreX = true;
                        } else {
                            xLOSStairs.m_xOrigin = m_xPosForTests + xLocalX * fAddon + xLocalZ * xCollBB.MinZ - xLocalDown * Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric;
                            pxLOSOutput2 = Asura_LOS::TestAgainstEnvironment(&xLOSStairs);
                            if (pxLOSOutput2->m_bHitEnvironment) {
                                bIgnoreX = true;
                            }
                        }
                        if (!bIgnoreX) {
                            xStartPos = m_xPosForTests + xLocalX * fAddon + xLocalZ * xCollBB.MaxZ - xLocalDown * Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric;
                            fDist = DistanceToObject(xStartPos, Sniper2_Actor_MoveTestsHandler::s_fProneHeightCheck, xLocalDown, 0.0f, false, &xNormal);
                            if (fDist != fINVALID_MEASUREMENT && -xNormal.y >= fCosAngleLimit) {
                                xStartPos = m_xPosForTests + xLocalX * fAddon + xLocalZ * xCollBB.MinZ - xLocalDown * Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric;
                                fDist = DistanceToObject(xStartPos, Sniper2_Actor_MoveTestsHandler::s_fProneHeightCheck, xLocalDown, 0.0f, false, &xNormal);
                                if (fDist != fINVALID_MEASUREMENT) {
                                    if (fCosAngleLimit > -xNormal.y) {
                                        bIgnoreX = true;
                                    }
                                    bIgnoreX = true;
                                    if (!bIgnoreX) {
                                        xModifiedInput.x = xInput.x;
                                    }
                                    if (!bIgnoreZ) {
                                        xModifiedInput.z = xInput.z;
                                    }
                                    xInput = xModifiedInput;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}
// data: 0x01A39998
float dbg_fTrapPlacementMaxAllowedVerticalDisplacement = 0.25f;


























// match: 0x0172B090
// Sniper2_Actor_MoveTestsHandler::CanPlaceTrap
bool Sniper2_Actor_MoveTestsHandler::CanPlaceTrap(Asura_Vector_3 &xPos, Asura_Quat &xOri, Sniper2_InventoryItem_Trap::TrapType eType, const float fMaxWidth, float &fDepthOverride, float fPlacingDistance)
{
    float fDist;
    Sniper2_Actor_MoveTestsHandler::s_uCurrentColour = 0xFFFFFFFF;
    fDepthOverride = 0.0f;
    Asura_Matrix_3x3 xOwnerOri;
    Asura_Maths::OrientationFromDirection(xOwnerOri, m_xLookDir);
    if (eType >= Sniper2_InventoryItem_Trap::SNIPER2_LANDMINE) {
        if (eType > Sniper2_InventoryItem_Trap::SNIPER2_TNT) {
        } else {
            Asura_Vector_3 xTargetPos = m_xPosForTests + m_xLookDir * fPlacingDistance;
            Asura_AVector3 xTestPos(xTargetPos);
            Asura_OBB xOBB(fMQ_BS_RADIUS);
            Asura_AVector3 xDisplacement(0.0f, dbg_fTrapPlacementMaxAllowedVerticalDisplacement * 2.0f, 0.0f);
            Asura_Physics_MovementQuery xMoveQuery(xTestPos, xDisplacement, xOBB, Asura_Physics_MovementQuery::ASURA_PMQCP_SPHERE, 4, true, false, false, false, true, false, 0xFFFFFFFF, 0xFFFFFFFF);
            xMoveQuery.SetHandleToIgnore(m_xOwnerPhysHandle);
            xMoveQuery.SetCollideWithStaticObjects(true);
            xMoveQuery.SetFlagsToIgnore(2);
            xMoveQuery.SetAllowCollisionsWithRenderMesh(true);
            xMoveQuery.SetCollideWithEnvironment(true);
            Asura_Physics_MovementQuery_Results xMoveResults(xMoveQuery);
            Asura_Vector_3 xNormal(xMoveResults.GetLastCollisionNormal());
            fDist = fINVALID_MEASUREMENT;
            fDist = xMoveResults.GetAllowedDisplacement().Magnitude();
            if (dbg_fTrapPlacementMaxAllowedVerticalDisplacement * 2.0f > fDist) {
                xPos = xTargetPos;
                xPos.y = fDist - dbg_fTrapPlacementMaxAllowedVerticalDisplacement + xPos.y;
                Asura_Maths::OrientationFromNormalAndDirection(xOwnerOri, xNormal, m_xLookDir);
                xOri.FromMatrix(xOwnerOri);
                return true;
            } else {
                return false;
            }
        }
    }
    return false;
}
























// match: 0x0172B530
// Sniper2_Actor_MoveTestsHandler::CheckAlaHalfLifePlacement
bool Sniper2_Actor_MoveTestsHandler::CheckAlaHalfLifePlacement(Asura_Vector_3 &xPos, Asura_Quat &xOri, const float fMaxWidth, float &fDepthOverride, float fPlacingDistance)
{
    unsigned short uBackup;
    float fDist;
    float fHeight;
    Asura_Vector_3 xCamPos;
    Asura_Matrix_3x3 xCamOri;
    Asura_Matrix_3x3 xOwnerOri;
    Asura_Maths::OrientationFromDirection(xOwnerOri, m_xFacingDir);
    Asura_Vector_3 xEnvNormal(0.0f, 0.0f, 0.0f);
    m_xOwner.GetCameraPosAndOri(xCamPos, xCamOri);
    Asura_Vector_3 xCamDir(xCamOri.e13, xCamOri.e23, xCamOri.e33);
    Asura_Vector_3 xStartPos;
    uBackup = m_uExtraFlagsToIgnore;
    m_uExtraFlagsToIgnore = 2;
    fDist = DistanceToObject(xCamPos, fTRIPE_MINE_LOOKAHEAD, xCamDir, 0.0f, false, &xEnvNormal);
    if (fTRIPE_MINE_LOOKAHEAD >= fDist) {
        Asura_Vector_3 xWireDir;
        Asura_Matrix_3x3 xMineOri;
        if (0.985000014f > -xEnvNormal.y) {
            xWireDir = xEnvNormal;
            Asura_Maths::OrientationFromDirection(xMineOri, xEnvNormal);
            xStartPos = xCamPos + Asura_Vector_3(xCamOri.e13, xCamOri.e23, xCamOri.e33) * (fDist - Sniper2_Actor_MoveTestsHandler::s_fTripMineWidth);
        } else {
            xMineOri = xOwnerOri;
            xWireDir = Asura_Vector_3(xMineOri.e13, 0.0f, xMineOri.e33);
            Asura_Maths::OrientationFromNormalAndDirection(xMineOri, xEnvNormal, xWireDir);
            xStartPos = xCamPos + Asura_Vector_3(xCamOri.e13, xCamOri.e23, xCamOri.e33) * fDist;
        }
        Asura_Vector_3 xWireOffset = Asura_Vector_3(xMineOri.e12, xMineOri.e22, xMineOri.e32) * -Sniper2_Actor_MoveTestsHandler::s_fTripMineHookHeight;
        xStartPos += xWireOffset;
        Asura_Vector_3 xDiff = xStartPos - m_xPosForTests;
        xDiff.y = 0.0f;
        return false;
        fHeight = m_xPosForTests.y - xStartPos.y;
        if (fHeight <= Sniper2_Actor_MoveTestsHandler::s_fCrouchHeight + fARM_RAISED_ADDON) {
            if (fHeight <= Sniper2_Actor_MoveTestsHandler::s_fStandingHeight + fARM_RAISED_ADDON) {
                if (-2.0f * Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric > fHeight) {
                    return false;
                }
                fDist = DistanceToObject(xStartPos, fMaxWidth, xWireDir, 0.0f, false, NULL);
                if (fMaxWidth >= fDist) {
                    xPos = xStartPos - xWireOffset;
                    fDepthOverride = fDist;
                    xOri.FromMatrix(xMineOri);
                    m_uExtraFlagsToIgnore = uBackup;
                    return true;
                }
                m_uExtraFlagsToIgnore = uBackup;
            }
        }
    }
    return false;
}
// data: 0x01A3999C
float dbg_fProneHeight = -0.5f;



























// match: 0x0172BC00
// Sniper2_Actor_MoveTestsHandler::CanDoProneToCrouchOrStand
bool Sniper2_Actor_MoveTestsHandler::CanDoProneToCrouchOrStand(bool bGoToStand)
{
    Asura_Bounding_Box xStanceTestBB;
    const Sniper2_Collision_Descriptor *pxDesc;
    unsigned int uPostureID;
    const Asura_Collision_Box *pxCollBox;
    m_xDirForTests = m_xLookDir;
    Asura_Maths::OrientationFromDirection(m_xOriForTests, m_xDirForTests);
    m_uExtraFlagsToIgnore = 0;
    uPostureID = 0u;
    pxDesc = Sniper2_Collision_Descriptor::GetDataByHash(uPostureID);
    if (pxDesc != NULL) {
    } else {
    }
    pxCollBox = NULL;
    if (pxCollBox == NULL) {
        return false;
    }
    xStanceTestBB.MinX = pxCollBox->GetBoundingBox().MinX;
    xStanceTestBB.MaxX = pxCollBox->GetBoundingBox().MaxX;
    xStanceTestBB.MinY = pxCollBox->GetBoundingBox().MinY;
    xStanceTestBB.MaxY = pxCollBox->GetBoundingBox().MaxY;
    xStanceTestBB.MinZ = pxCollBox->GetBoundingBox().MinZ;
    xStanceTestBB.MaxZ = pxCollBox->GetBoundingBox().MaxZ;
    pxCollBox->GetBoundingBox();
    xStanceTestBB.MaxY = dbg_fProneHeight;
    if (!IsVolumeFree(xStanceTestBB, m_xPosForTests, m_xOriForTests, true, false, true)) {
        return false;
    }
    m_xMovePosition = m_xPosForTests;
    if (bGoToStand) {
        m_eMoveType = SNIPER2_TO_STAND;
    } else {
        m_eMoveType = SNIPER2_TO_CROUCH;
    }
    m_xMoveDirection = m_xDirForTests;
    return true;
}







// match: 0x0172BE20
// Sniper2_Actor_MoveTestsHandler::CanDoCrouchToStand
bool Sniper2_Actor_MoveTestsHandler::CanDoCrouchToStand()
{
    Asura_Bounding_Box xStanceTestBB;
    const Sniper2_Collision_Descriptor *pxDesc;
    const Asura_Collision_Box *pxCollBox;
    m_xDirForTests = m_xLookDir;
    m_xDirForTests = m_xFacingDir;
    Asura_Maths::OrientationFromDirection(m_xOriForTests, m_xDirForTests);
    m_uExtraFlagsToIgnore = 0;
    pxDesc = Sniper2_Collision_Descriptor::GetDataByHash(0xD1FC336F);
    if (pxDesc != NULL) {
    } else {
    }
    pxCollBox = NULL;
    if (pxCollBox == NULL) {
        return false;
    }
    xStanceTestBB.MinX = pxCollBox->GetBoundingBox().MinX;
    xStanceTestBB.MaxX = pxCollBox->GetBoundingBox().MaxX;
    xStanceTestBB.MinY = pxCollBox->GetBoundingBox().MinY;
    xStanceTestBB.MaxY = pxCollBox->GetBoundingBox().MaxY;
    xStanceTestBB.MinZ = pxCollBox->GetBoundingBox().MinZ;
    xStanceTestBB.MaxZ = pxCollBox->GetBoundingBox().MaxZ;
    pxCollBox->GetBoundingBox();
    xStanceTestBB.MaxY = -Sniper2_Actor_MoveTestsHandler::s_fCrouchHeight + Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric;
    if (IsVolumeFree(xStanceTestBB, m_xPosForTests, m_xOriForTests, true, false, true)) {
        if ((m_uActorSummaryBits & 7) == 2u) {
            m_xMoveDirection = m_xMovingDir;
        } else {
            m_xMovePosition = m_xPosForTests;
            m_xMoveDirection = m_xDirForTests;
        }
        m_eMoveType = SNIPER2_TO_STAND;
        return true;
    }
    return false;
}





// match: 0x0172C080
// Sniper2_Actor_MoveTestsHandler::CanDoStandToCrouch
bool Sniper2_Actor_MoveTestsHandler::CanDoStandToCrouch()
{
    m_xDirForTests = m_xLookDir;
    Asura_Maths::OrientationFromDirection(m_xOriForTests, m_xDirForTests);
    if ((m_uActorSummaryBits & 7) == 2u) {
        m_xMoveDirection = m_xMovingDir;
    } else {
        m_xMovePosition = m_xPosForTests;
        m_xMoveDirection = m_xDirForTests;
    }
    m_eMoveType = SNIPER2_TO_CROUCH;
    return true;
}






// match: 0x0172C180
// Sniper2_Actor_MoveTestsHandler::CanLieDown
bool Sniper2_Actor_MoveTestsHandler::CanLieDown(Sniper2_ActorStance eStanceRequested)
{
    const Sniper2_Collision_Descriptor *pxDesc;
    float fMoreAdjustment;
    float fBackCheck;
    Asura_Bounding_Box xPronePosture;
    const Sniper2_InventoryWeapon_RangedWeapon *pxCurrentWeapon;
    float fAdjustment;
    float fFrontCheck;
    bool bIgnoreAdjustmentInMove;
    const Asura_Collision_Box *pxCollBox;
    float fOffset;
    Asura_Vector_3 xBoxPos;
    m_uMoveTestsBits = m_uMoveTestsBits & 0xFFFFDFFF;
    m_uMoveTestsBits = m_uMoveTestsBits & 0xFFFFBFFF;
    m_uExtraFlagsToIgnore = 0;
    pxDesc = Sniper2_Collision_Descriptor::GetDataByHash(0xF159DCE1);
    if (pxDesc != NULL) {
    } else {
    }
    pxCollBox = NULL;
    if (pxCollBox == NULL) {
        return false;
    }
    xPronePosture.MinX = pxCollBox->GetBoundingBox().MinX;
    xPronePosture.MaxX = pxCollBox->GetBoundingBox().MaxX;
    xPronePosture.MinY = pxCollBox->GetBoundingBox().MinY;
    xPronePosture.MaxY = pxCollBox->GetBoundingBox().MaxY;
    xPronePosture.MinZ = pxCollBox->GetBoundingBox().MinZ;
    xPronePosture.MaxZ = pxCollBox->GetBoundingBox().MaxZ;
    pxCollBox->GetBoundingBox();
    fAdjustment = 0.0f;
    pxCurrentWeapon = m_xOwner.GetCurrentWeapon();
    if (pxCurrentWeapon != NULL) {
        if (pxCurrentWeapon->GetWeaponType() == SNIPER2_WT_RPG) {
            return false;
        }
    }
    if (eStanceRequested != SNIPER2_INCAPACITATED) {
        m_xDirForTests = m_xLookDir;
        if (m_xOwner.GetGroundType() == Sniper2_Actor_PhysicsObjectHandler::GT_ON_STAIRS) {
            return false;
        }
        if (m_xOwner.IsInCover(false)) {
            if (!m_xOwner.IsEmergedFromCover()) {
                m_xDirForTests = m_xFacingDir.operator-();
                fOffset = Asura_Maths::Max<float>(Asura_Maths::Abs(xPronePosture.MinZ) - Sniper2_Actor_MoveTestsHandler::s_fDistanceToCover, 0.0f) + Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric;
                m_xPosForTests += m_xFacingDir * fOffset;
            }
        }
    } else {
        m_xDirForTests = m_xFacingDir.operator-();
    }
    bIgnoreAdjustmentInMove = true;
    if ((m_uActorSummaryBits & 7) == 2u && eStanceRequested != SNIPER2_INCAPACITATED) {
        if (0.699999988f > m_xMovingDir * m_xDirForTests) {
            fFrontCheck = xPronePosture.MaxZ;
            fBackCheck = Asura_Maths::Abs(xPronePosture.MinZ);
        } else {
            fFrontCheck = Sniper2_Actor_MoveTestsHandler::s_fDiveToProneCheckDistance + xPronePosture.MaxZ;
            fBackCheck = 0.0f;
        }
    } else {
        if (eStanceRequested == SNIPER2_INCAPACITATED) {
            fFrontCheck = xPronePosture.MaxZ - xPronePosture.MinZ;
            fBackCheck = 0.0f;
        } else {
            fFrontCheck = xPronePosture.MaxZ;
            fBackCheck = Asura_Maths::Abs(xPronePosture.MinZ);
        }
    }
    if (eStanceRequested == SNIPER2_PRONE) {
        return false;
    }
    if (2.0f * fCODE_METRIC_SAFETY > fAdjustment) {
        fAdjustment = 0.0f;
    }
    if (fAdjustment > 0.0f) {
        m_uMoveTestsBits = m_uMoveTestsBits | 8192;
        if (xPronePosture.MaxZ > fFrontCheck - fAdjustment) {
            fFrontCheck = fFrontCheck - fAdjustment;
            fAdjustment = xPronePosture.MaxZ - fFrontCheck;
            fBackCheck = Asura_Maths::Abs(xPronePosture.MinZ) + fAdjustment;
        } else {
            fFrontCheck = xPronePosture.MaxZ;
            fBackCheck = Asura_Maths::Abs(xPronePosture.MinZ);
            fAdjustment = 0.0f;
        }
    }
    fMoreAdjustment = 0.0f;
    if (fBackCheck > 0.0f) {
        if (2.0f * fCODE_METRIC_SAFETY > fMoreAdjustment) {
            fMoreAdjustment = 0.0f;
        }
        if (fMoreAdjustment > 0.0f) {
            if (fAdjustment > 0.0f) {
                if (m_xOwner.IsPlayer() && eStanceRequested == SNIPER2_INCAPACITATED) {
                    m_uMoveTestsBits = m_uMoveTestsBits | 16384;
                } else {
                    return false;
                }
            } else {
                fAdjustment = -fMoreAdjustment;
                fFrontCheck = fFrontCheck + fMoreAdjustment;
                fBackCheck = fBackCheck - fMoreAdjustment;
            }
        }
    }
    if (eStanceRequested == SNIPER2_PRONE) {

        m_uExtraFlagsToIgnore = static_cast<unsigned short>(m_uExtraFlagsToIgnore | 8192);
    }

    Asura_Vector_3 xBoxNormal(0.0f, -1.0f, 0.0f);


    Asura_Matrix_3x3 xNewOri;
    Asura_Maths::OrientationFromNormalAndDirection(xNewOri, xBoxNormal, m_xDirForTests);
    Asura_Vector_3 xMovementDir(xNewOri.e13, xNewOri.e23, xNewOri.e33);

    if (!ProneFloorVerification(m_xPosForTests, xMovementDir, xBoxNormal, fFrontCheck, &fMoreAdjustment)) {

        m_uMoveTestsBits = m_uMoveTestsBits | 8192;


        if (xPronePosture.MaxZ > fFrontCheck - fMoreAdjustment) {

            bIgnoreAdjustmentInMove = false;
            if (eStanceRequested != SNIPER2_INCAPACITATED) {

                fMoreAdjustment = xPronePosture.MaxZ - (fFrontCheck - fMoreAdjustment);
            }
            fAdjustment = fAdjustment + fMoreAdjustment;
            fBackCheck = fBackCheck + fMoreAdjustment;

        } else {


            fFrontCheck = xPronePosture.MaxZ;
            fBackCheck = Asura_Maths::Abs(xPronePosture.MinZ);
            fAdjustment = 0.0f;
        }

    } else {

        m_xMovePosition.Zero();
    }




    if (fBackCheck > 0.0f) {

        fMoreAdjustment = 0.0f;
        if (!ProneFloorVerification(m_xPosForTests, xMovementDir.operator-(), xBoxNormal, fBackCheck, &fMoreAdjustment)) {

            bIgnoreAdjustmentInMove = false;


            if (!ProneFloorVerification(m_xPosForTests, xMovementDir, xBoxNormal, fFrontCheck + fMoreAdjustment, NULL)) {

                if (m_xOwner.IsPlayer() && eStanceRequested == SNIPER2_INCAPACITATED) {

                    m_uMoveTestsBits = m_uMoveTestsBits | 16384;

                } else {

                    return false;
                }

            } else {

                fAdjustment = fAdjustment - fMoreAdjustment;
            }


            if (m_xOwner.IsPlayer() && eStanceRequested == SNIPER2_INCAPACITATED) {

                m_uMoveTestsBits = m_uMoveTestsBits | 16384;

            } else {

                return false;
            }
        }






        Asura_Maths::OrientationFromNormalAndDirection(xNewOri, xBoxNormal, m_xDirForTests);
        xMovementDir = xNewOri.GetColumn2();
        if (eStanceRequested != SNIPER2_INCAPACITATED) {

            xBoxPos -= xMovementDir * xPronePosture.MaxZ;
        }

        m_uExtraFlagsToIgnore = 0;


        if (!IsVolumeFree(xPronePosture, xBoxPos, xNewOri, true, false, true)) {


            if (m_xOwner.IsPlayer() && eStanceRequested == SNIPER2_INCAPACITATED) {

                m_uMoveTestsBits = m_uMoveTestsBits | 16384;

            } else {

                return false;
            }
        }
    }


    m_xMoveDirection = m_xDirForTests;
    m_xMovePosition = m_xPosForTests - xMovementDir * fAdjustment;

    m_xMovePosition = m_xPosForTests;
    if (bIgnoreAdjustmentInMove) {

        m_xMovePosition.Zero();
    }

    if (eStanceRequested == SNIPER2_INCAPACITATED) {

        m_eMoveType = SNIPER2_TO_INCAPACITATED;

    } else {

        if (m_xOwner.IsInCover(false)) {

            m_xCoverMovePosition = m_xMovePosition;
            m_eCoverMoveType = SNIPER2_EXIT_COVER;
        }
        m_eMoveType = SNIPER2_TO_PRONE;
    }
    return true;
}











































// match: 0x0172D080
// Sniper2_Actor_MoveTestsHandler::ProneCollisionTest
float Sniper2_Actor_MoveTestsHandler::ProneCollisionTest(float fDistanceCheck, Asura_Vector_3 xTestDir, Sniper2_ActorStance eStance)
{
    float fDistAdjust;
    fDistAdjust = 0.0f;
    Asura_OBB xOBB(Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric);
    Asura_Matrix_3x3 xTestOri;
    Asura_Maths::OrientationFromDirection(xTestOri, xTestDir);
    xOBB.SetOrientation(Asura_AMatrix3x3(xTestOri));
    Asura_AVector3 xStart(m_xPosForTests);
    Asura_AVector3 xDisplacement(xTestDir * fDistanceCheck);
    Asura_Physics_MovementQuery xMoveQuery(xStart, xDisplacement, xOBB, Asura_Physics_MovementQuery::ASURA_PMQCP_SPHERE, 4, true, false, false, false, true, false, 0xFFFFFFFF, 0xFFFFFFFF);
    xMoveQuery.SetHandleToIgnore(m_xOwnerPhysHandle);
    xMoveQuery.SetCollideWithEnvironment(true);
    xMoveQuery.SetCollideWithActorObjects(true);
    xMoveQuery.SetCollideWithStaticObjects(true);
    xMoveQuery.SetCollideWithExternalControlObjects(true);
    Asura_Physics_MovementQuery_Results xMoveResults(xMoveQuery);
    Asura_Vector_3 xEndPos(xMoveResults.GetEndPosition());
    Asura_Vector_3 xMovementVector(xMoveResults.GetAllowedDisplacement());
    if (fDistanceCheck > xMovementVector.Magnitude()) {
        fDistAdjust = fDistanceCheck - xMovementVector.Magnitude();
        Asura_Matrix_3x3 xOri;
        while (-xMoveResults.GetLastCollisionNormal().GetY() > Asura_Maths::Cosine(Sniper2_Actor_MoveTestsHandler::s_fSlopeAngleLimit) && fDistAdjust > 2.0f * fCODE_METRIC_SAFETY) {
            while (eStance == SNIPER2_INCAPACITATED) {
                Asura_AVector3 xNewStart(xEndPos);
                Asura_Vector_3 xNewDir(xMoveResults.GetLastCollisionNormal());
                Asura_Maths::OrientationFromNormalAndDirection(xOri, xNewDir, xTestDir);
                xNewDir = Asura_Vector_3(xOri.e13, xOri.e23, xOri.e33);
                xMoveQuery.SetStartPosition(xNewStart);
                xMoveQuery.SetDisplacement(Asura_AVector3(xNewDir * fDistAdjust));
                Asura_Physics_MovementQuery_Results xSecondResults(xMoveQuery);
                xEndPos = Asura_Vector_3(xSecondResults.GetEndPosition());
                xMovementVector = Asura_Vector_3(xSecondResults.GetAllowedDisplacement());
                fDistAdjust = fDistAdjust - xMovementVector.Magnitude();
            }
        }
    }
    return fDistAdjust;
}
// data: 0x01A399A0
float fDistToIncrementIterations = 0.4f;
// data: 0x01A399A4
float dbg_fProneTestwidth = 0.3f;
// data: 0x01A399A8
int dbg_iLengthIterations = 5;
// data: 0x01A399AC
int dbg_iSideIterations = 2;
// match: 0x0172D6C0
// Sniper2_Actor_MoveTestsHandler::ProneFloorVerification
bool Sniper2_Actor_MoveTestsHandler::ProneFloorVerification(const Asura_Vector_3 &xStartPos, const Asura_Vector_3 &xStartDir, Asura_Vector_3 &xInOutFloorNormal, float fDistCheck, float *pfAdjustment)
{
    return Sniper2_Actor_MoveTestsHandler::ProneFloorVerification(xStartPos, xStartDir, m_xDirForTests, m_uExtraFlagsToIgnore, m_xOwnerPhysHandle, xInOutFloorNormal, fDistCheck, pfAdjustment);
}




// match: 0x0172D750
// Sniper2_Actor_MoveTestsHandler::ProneFloorVerification
bool Sniper2_Actor_MoveTestsHandler::ProneFloorVerification(const Asura_Vector_3 &xStartPos, const Asura_Vector_3 &xStartDir, const Asura_Vector_3 &xTestDir, unsigned short usFlagsToIgnore, int xHandle, Asura_Vector_3 &xInOutFloorNormal, float fDistCheck, float *pfAdjustment)
{
    float fLengthStepCheck;
    int iNumIterations;
    float fHeight;
    float fHeightCheckOffset;
    float fCheck;
    int i;
    float fRollAngle;
    int j;
    iNumIterations = 0;
    fCheck = fDistCheck;
    while (fCheck > 0.0f) {
        fCheck = fCheck - fDistToIncrementIterations;
        iNumIterations = iNumIterations + 1;
    }
    iNumIterations = Asura_Maths::ClampToRange<int>(iNumIterations, 2, dbg_iLengthIterations);
    Asura_Vector_3 xTestPos(xStartPos);
    Asura_Vector_3 xMovementDir(xStartDir);
    Asura_Vector_3 xFloorNormal(0.0f, -1.0f, 0.0f);
    Asura_Matrix_3x3 xNewOri;
    Asura_Maths::OrientationFromDirection(xNewOri, xTestDir);
    Asura_Vector_3 xLookLeft(xNewOri.e11, xNewOri.e21, xNewOri.e31);
    fLengthStepCheck = fDistCheck / (float)iNumIterations;
    fHeight = 0.0f;
    fHeightCheckOffset = Asura_Maths::Max<float>(dbg_fProneTestwidth, fLengthStepCheck);
    i = 0;
    for (; i < iNumIterations; i = i + 1) {
        Asura_Vector_3 xLocalNormal(0.0f, 0.0f, 0.0f);
        Asura_Vector_3 xSideVector(0.0f, 0.0f, 0.0f);
        xTestPos += xMovementDir * fLengthStepCheck;
        Asura_Vector_3 xLocalTestPos;
        j = 0;
        for (; j < 2; j = j + 1) {
            xLocalTestPos = xTestPos + xLookLeft * ((float)(j << 1) * dbg_fProneTestwidth - dbg_fProneTestwidth);
            xLocalTestPos.y = xLocalTestPos.y - fHeightCheckOffset;
            fHeight = Sniper2_Actor_MoveTestsHandler::DistanceToObject(xLocalTestPos, 2.0f * fHeightCheckOffset, Asura_Vector_3(0.0f, 1.0f, 0.0f), usFlagsToIgnore, xHandle, 0.0f, false, &xFloorNormal);
            if (fHeight > 2.0f * fHeightCheckOffset) {
                if (pfAdjustment != NULL) {
                    *pfAdjustment = (float)(iNumIterations - i) * fLengthStepCheck;
                }
                return false;
            } else {
                xLocalNormal += xFloorNormal;
                xLocalTestPos.y = xLocalTestPos.y + fHeight;
                xSideVector += xLocalTestPos * (1.0f - (float)(j << 1));
            }
        }
        xTestPos.y = xSideVector.y / 2.0f + xLocalTestPos.y;



        Asura_Quat xRotate;
        xRotate.FromRotation(fRollAngle, xMovementDir);
        xLocalNormal = xRotate.RotateVector(xLocalNormal);
        Asura_Maths::OrientationFromNormalAndDirection(xNewOri, xLocalNormal, xStartDir);
        xMovementDir = Asura_Vector_3(xNewOri.e13, xNewOri.e23, xNewOri.e33);
        xInOutFloorNormal += xLocalNormal;
    }
    return true;
}



// match: 0x0172DE40
// Sniper2_Actor_MoveTestsHandler::ForceStanceMove
void Sniper2_Actor_MoveTestsHandler::ForceStanceMove(Sniper2_ActorStance eStance)
{
    m_xMoveDirection = m_xFacingDir;
    m_xMovePosition = m_xPosForTests;
    m_eCoverMoveType = SNIPER2_NONE;
    if (eStance <= SNIPER2_INCAPACITATED) {
        m_eMoveType = SNIPER2_TO_CROUCH;
        return;


        m_eMoveType = SNIPER2_TO_PRONE;
        return;




        m_eMoveType = SNIPER2_TO_STAND;
        return;




        m_eMoveType = SNIPER2_TO_INCAPACITATED;
        return;
    }



    ASURA_ASSERT(false, "Forcing a move stance with invalid stance given as a parameter");
    m_eMoveType = SNIPER2_NONE;



}




// match: 0x0172DFB0
// Sniper2_Actor_MoveTestsHandler::CanMoveInDir
Sniper2_MovementSpeed Sniper2_Actor_MoveTestsHandler::CanMoveInDir(const Asura_Vector_3 &xDir, Sniper2_MovementSpeed eInputSpeed, Asura_Vector_3 *pxOutputDir)
{
    return CanMoveInDir(xDir, eInputSpeed, Sniper2_Actor_MoveTestsHandler::s_fLookAheadDistance, pxOutputDir);
}
// data: 0x01E67EFC
float dbg_fNormalDirVsInputDirAngle; // dynamic initializer 0x018F3330
// data: 0x01E67F30
float dbg_fSlopeDirVsInputDirAngle; // dynamic initializer 0x018F3390
// match: 0x0172E020
// Sniper2_Actor_MoveTestsHandler::CanMoveInDir
Sniper2_MovementSpeed Sniper2_Actor_MoveTestsHandler::CanMoveInDir(const Asura_Vector_3 &xDir, Sniper2_MovementSpeed eInputSpeed, float fLookDist, Asura_Vector_3 *pxOutputDir)
{
    const Asura_Physics_Object *pxPhys;
    float fDist;
    float fHeightChange;
    float fSlopeAngle;
    if (!m_xOwner.GetPhysicsObject()) {
        return SNIPER2_MOVESPEED_BEGIN;
    }
    pxPhys = m_xOwner.GetPhysicsObject();
    Asura_OBB xOBB(pxPhys->GetCollisionObject()->GetBoundingBox());
    Asura_AVector3 xDisplacement(xDir * fLookDist);
    Asura_AVector3 xStart(m_xPosForTests);
    xStart += xOBB.GetCentre() * xOBB.GetOrientation();
    xOBB.SetCentre(Asura_Maths::ZeroAVector3);
    Asura_Physics_MovementQuery xMoveQuery(xStart, xDisplacement, xOBB, Asura_Physics_MovementQuery::ASURA_PMQCP_SPHERESTACK, 4, true, false, false, false, true, false, 0xFFFFFFFF, 0xFFFFFFFF);
    xMoveQuery.SetHandleToIgnore(m_xOwnerPhysHandle);
    xMoveQuery.SetFlagsToIgnore(Sniper2_Actor_MoveTestsHandler::s_usBaseFlagsIgnore);
    xMoveQuery.SetCollideWithStaticObjects(true);
    xMoveQuery.SetCollideWithExternalControlObjects(true);
    xMoveQuery.SetCollideWithEnvironment(true);
    xMoveQuery.SetStopAtFirstCollision(false);
    xMoveQuery.SetIgnoreInitialOverlapIfMovingAway(true);
    xMoveQuery.SetCollisionGroupsToCollideWith(0xFFFFFFE7);
    Asura_Physics_MovementQuery_Results xMoveResults(xMoveQuery);
    Asura_Vector_3 xAllowedMovement(xMoveResults.GetAllowedDisplacement());
    fHeightChange = -xAllowedMovement.GetY();
    Asura_Vector_3 xHorizontalMovement(xAllowedMovement.x, 0.0f, xAllowedMovement.z);
    fDist = xAllowedMovement.Normalise();
    if (dvs_fSniper2_ForwardMovementThreshold <= fDist) {
        if (dvs_fSniper2_DeflectedMovementThreshold > fDist) {
            return SNIPER2_MOVESPEED_BEGIN;
        }
        if (dvs_fSniper2_MaxDeflectionDP > xHorizontalMovement * xDir) {
            return SNIPER2_MOVESPEED_BEGIN;
        } else {
            if (dvs_fSniper2_MaxDeflectionDPSlow > xHorizontalMovement * xDir) {
                return SNIPER2_MOVESPEED_SLOW;
            }
        }
        if (pxOutputDir != NULL) {
            pxOutputDir->operator=(xAllowedMovement);
        }
        fSlopeAngle = Asura_Maths::ArcSine(fHeightChange / fDist);
        if (fSlopeAngle > Sniper2_Actor_MoveTestsHandler::s_fSlopeAngleLimit) {
            return SNIPER2_MOVESPEED_SLOW;
        }
        if (eInputSpeed == SNIPER2_MOVESPEED_FAST) {
            if (dvs_fSniper2_MinSprintDeflectionDP > xHorizontalMovement * xDir) {
                return SNIPER2_MOVESPEED_SLOW;
            }
        }
    }
    return eInputSpeed;
}
// data: 0x01A399B0
float dbg_fDropSprintThreshold = 0.8f;


















// match: 0x0172E710
// Sniper2_Actor_MoveTestsHandler::CanSprint
bool Sniper2_Actor_MoveTestsHandler::CanSprint()
{
    Asura_Vector_3 xVelDir;


    if ((m_uActorSummaryBits & 7) == 3u) {

        return CanMoveInDir(m_xMovingDir, SNIPER2_MOVESPEED_FAST, Sniper2_Actor_MoveTestsHandler::s_fSprintLookDistance, NULL) == SNIPER2_MOVESPEED_FAST;


    }

    return CanMoveInDir(m_xFacingDir, SNIPER2_MOVESPEED_FAST, Sniper2_Actor_MoveTestsHandler::s_fSprintLookDistance, NULL) == SNIPER2_MOVESPEED_FAST;

}




// data: 0x01A399B4
float dbg_fResuscitateDistance_FloorPlane = 2.0f;
// data: 0x01A399B8
float dbg_fResuscitateDistance_Height = 1.0f;
// data: 0x01A399BC
float dbg_fResuscitateCosAngle = 0.5f;
// data: 0x01A399C0
float dbg_fResuscitateLOSTestYOffset_Owner = 0.7f;
// data: 0x01A399C4
float dbg_fResuscitateLOSTestYOffset_Buddy = 0.5f;
// match: 0x0172E820
// Sniper2_Actor_MoveTestsHandler::CheckResuscitation
bool Sniper2_Actor_MoveTestsHandler::CheckResuscitation(const Sniper2_ClientEntity_Actor &xTarget, const bool bAlreadyResuscitating)
{
    Asura_Vector_3 xTeamMatePos;
    Asura_Vector_3 xOwnerPos;
    float fFlatOffsetSquared;
    bool bAnglePassed;
    float fTheta;
    const Asura_LOS_OutputData *pxOutput;
    Asura_LOS_InputData xInput(Asura_Maths::ZeroVector3, Asura_Maths::ZeroVector3, 0u);
    float fDistance;
    Asura_Vector_3 xVectorToIncapacitatedTeamMate = xTeamMatePos - xOwnerPos;
    Asura_Vector_3 xFloorPlaneVector(xVectorToIncapacitatedTeamMate.x, 0.0f, xVectorToIncapacitatedTeamMate.z);
    fFlatOffsetSquared = xFloorPlaneVector.MagnitudeSquared();
    if (dbg_fResuscitateDistance_Height >= Asura_Maths::Abs(xVectorToIncapacitatedTeamMate.y) && dbg_fResuscitateDistance_FloorPlane * dbg_fResuscitateDistance_FloorPlane >= fFlatOffsetSquared) {
        bAnglePassed = bAlreadyResuscitating;
        if (!bAlreadyResuscitating) {
            if (9.99999975e-06f >= fFlatOffsetSquared) {
                bAnglePassed = true;
            } else {
                fTheta = m_xLookDir * xFloorPlaneVector;
                bAnglePassed = fTheta >= dbg_fResuscitateCosAngle;
            }
        }
        if (bAnglePassed) {
            Asura_Vector_3 xOwnerChest(xOwnerPos);
            xOwnerChest.y = xOwnerChest.y - dbg_fResuscitateLOSTestYOffset_Owner;
            Asura_Vector_3 xBuddyChest(xTeamMatePos);
            xBuddyChest.y = xBuddyChest.y - dbg_fResuscitateLOSTestYOffset_Buddy;
            Asura_Vector_3 xDirection = xBuddyChest - xOwnerChest;
            fDistance = xDirection.Normalise();
            pxOutput = Asura_LOS::TestAgainstEverything(&xInput);
            if (!pxOutput->m_bHitEnvironment) {
                if (pxOutput->m_uHitEntity == 0u) {
                    m_eMoveType = SNIPER2_RESUSCITATE;
                    return true;
                }
            }
        }
    }
    m_eMoveType = SNIPER2_NONE;
    return false;
}





















// match: 0x0172ECE0
// Sniper2_Actor_MoveTestsHandler::CheckSearchCorpse
bool Sniper2_Actor_MoveTestsHandler::CheckSearchCorpse(const Asura_Vector_3 &xMoveDir)
{
    m_eMoveType = SNIPER2_SEARCH_CORPSE;
    m_xMoveDirection = xMoveDir;
    return true;
}
// match: 0x0172ED50
// Sniper2_Actor_MoveTestsHandler::CheckUseCrate
bool Sniper2_Actor_MoveTestsHandler::CheckUseCrate(const Asura_Vector_3 &xMoveDir)
{
    m_eMoveType = SNIPER2_USE_CRATE;
    m_xMoveDirection = xMoveDir;
    return true;
}
// match: 0x0172EDC0
// Sniper2_Actor_MoveTestsHandler::CheckTurret
void Sniper2_Actor_MoveTestsHandler::CheckTurret()
{
    Sniper2_ClientEntity_Turret *pxTurret;
    Asura_Vector_3 xOwnerPos;
    float fDistance;
    Asura_Matrix_3x3 xTurretOri;
    Asura_Vector_3 xTurretPos;
    const Sniper2_Collision_Descriptor *pxDesc;
    Asura_Bounding_Box xPostureBox;
    Asura_Hashed_List_It<Sniper2_ClientEntity_Turret> xTurretIt(Sniper2_ClientEntity_Turret::GetList(), true);
    while (!xTurretIt.Done()) {
        pxTurret = xTurretIt.GetCurrent();
        if (pxTurret != NULL) {
            if (!pxTurret->IsOccupied()) {
                Asura_Vector_3 xTurretFacing(xTurretOri.e13, xTurretOri.e23, xTurretOri.e33);
                xTurretPos += xTurretFacing * dvs_fTurretTestOffset;
                Asura_Vector_3 xDir = xTurretPos - xOwnerPos;
                fDistance = xDir.Normalise();
                if (Sniper2_Actor_MoveTestsHandler::s_fTurretMaxDistance + dvs_fTurretTestOffset >= fDistance) {
                    if (xDir * xTurretFacing > Asura_Maths::Cosine(Sniper2_Actor_MoveTestsHandler::s_fTurretBehindAngle)) {
                        if (m_xLookDir * xDir > Asura_Maths::Cosine(Sniper2_Actor_MoveTestsHandler::s_fTurretFacingAngle)) {
                            Asura_OBB xOBB(2.0f * Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric);
                            Asura_AVector3 xStart(xOwnerPos);
                            Asura_AVector3 xDisplacement(xDir * (fDistance - dvs_fTurretTestOffset));
                            Asura_Physics_MovementQuery xMoveQuery(xStart, xDisplacement, xOBB, Asura_Physics_MovementQuery::ASURA_PMQCP_SPHERE, 4, true, false, false, false, true, false, 0xFFFFFFFF, 0xFFFFFFFF);
                            xMoveQuery.SetHandleToIgnore(m_xOwnerPhysHandle);
                            xMoveQuery.SetSecondHandleToIgnore(pxTurret->GetPhysicsObjectHandle());
                            xMoveQuery.SetCollideWithStaticObjects(true);
                            xMoveQuery.SetCollideWithDynamicObjects(true);
                            xMoveQuery.SetCollideWithActorObjects(true);
                            xMoveQuery.SetCollideWithExternalControlObjects(true);
                            xMoveQuery.SetCollideWithEnvironment(true);
                            xMoveQuery.SetFlagsToIgnore(Sniper2_Actor_MoveTestsHandler::s_usBaseFlagsIgnore);
                            Asura_Physics_MovementQuery_Results xMoveResults(xMoveQuery);
                            pxDesc = Sniper2_Collision_Descriptor::GetDataByHash(0xD1FC336F);
                            if (pxDesc != NULL) {
                                if (pxDesc->GetCollisionBox()) {
                                    xPostureBox.MinX = pxDesc->GetCollisionBox()->GetBoundingBox().MinX;
                                    xPostureBox.MaxX = pxDesc->GetCollisionBox()->GetBoundingBox().MaxX;
                                    xPostureBox.MinY = pxDesc->GetCollisionBox()->GetBoundingBox().MinY;
                                    xPostureBox.MaxY = pxDesc->GetCollisionBox()->GetBoundingBox().MaxY;
                                    xPostureBox.MinZ = pxDesc->GetCollisionBox()->GetBoundingBox().MinZ;
                                    xPostureBox.MaxZ = pxDesc->GetCollisionBox()->GetBoundingBox().MaxZ;
                                    pxDesc->GetCollisionBox()->GetBoundingBox();
                                    xPostureBox.MaxY = xPostureBox.MaxY - Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric;
                                    xMoveQuery.SetOBB(xOBB);
                                    xMoveQuery.SetDisplacement(Asura_AVector3(xTurretFacing * fCODE_METRIC_SAFETY));
                                    xMoveQuery.SetFlagsToIgnore(Sniper2_Actor_MoveTestsHandler::s_usBaseFlagsIgnore);
                                    xMoveQuery.SetCollisionProxy(Asura_Physics_MovementQuery::ASURA_PMQCP_OBB);
                                    xMoveResults = Asura_Physics_MovementQuery_Results(xMoveQuery);
                                    return;
                                }
                            }
                            m_eMoveType = SNIPER2_MOUNT;
                            m_xMoveDirection = xTurretFacing;
                            m_uMoveTestsBits = m_uMoveTestsBits | 128;
                            return;
                        }
                    }
                }
            }
        }
        xTurretIt.Next();
    }
    m_uMoveTestsBits = m_uMoveTestsBits | 128;
    m_eMoveType = SNIPER2_NONE;
    m_xOwner.SetTargetTurretGuid(999u);
}












// match: 0x0172F9D0
// Sniper2_Actor_MoveTestsHandler::CanAIGoIncapacitated
bool Sniper2_Actor_MoveTestsHandler::CanAIGoIncapacitated(Sniper2_ServerEntity_Actor *pxActor, Asura_Vector_3 &xTargetPos)
{
    const Sniper2_Collision_Descriptor *pxDesc;
    float fMoreAdjustment;
    float fBackCheck;
    Asura_Bounding_Box xPronePosture;
    bool bHasAlreadyFailed;
    float fAdjustment;
    Asura_Vector_3 xPosForTests;
    float fFrontCheck;
    const Asura_Collision_Box *pxCollBox;
    Asura_Matrix_3x3 xOriForTests;
    if (pxActor == NULL) {
        return false;
    }
    pxDesc = Sniper2_Collision_Descriptor::GetDataByHash(0xF159DCE1);
    if (pxDesc != NULL) {
    } else {
    }
    pxCollBox = NULL;
    if (pxCollBox == NULL) {
        return false;
    }
    xPronePosture.MinX = pxCollBox->GetBoundingBox().MinX;
    xPronePosture.MaxX = pxCollBox->GetBoundingBox().MaxX;
    xPronePosture.MinY = pxCollBox->GetBoundingBox().MinY;
    xPronePosture.MaxY = pxCollBox->GetBoundingBox().MaxY;
    xPronePosture.MinZ = pxCollBox->GetBoundingBox().MinZ;
    xPronePosture.MaxZ = pxCollBox->GetBoundingBox().MaxZ;
    pxCollBox->GetBoundingBox();
    fAdjustment = 0.0f;
    Asura_OBB xOBB(Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric);
    Asura_Vector_3 xDirForTests(xOriForTests.e13, 0.0f, xOriForTests.e33);
    Asura_Maths::OrientationFromDirection(xOriForTests, xDirForTests);
    xOBB.SetOrientation(Asura_AMatrix3x3(xOriForTests));
    Asura_AVector3 xStart(xPosForTests);
    fBackCheck = xPronePosture.MaxZ - xPronePosture.MinZ;
    fFrontCheck = 0.0f;
    Asura_AVector3 xDisplacement(xDirForTests.operator-() * fBackCheck);
    Asura_Physics_MovementQuery xMoveQuery(xStart, xDisplacement, xOBB, Asura_Physics_MovementQuery::ASURA_PMQCP_SPHERE, 4, true, false, false, false, true, false, 0xFFFFFFFF, 0xFFFFFFFF);
    xMoveQuery.SetCollideWithEnvironment(true);
    xMoveQuery.SetCollideWithActorObjects(true);
    xMoveQuery.SetCollideWithStaticObjects(true);
    xMoveQuery.SetCollideWithExternalControlObjects(true);
    Asura_Physics_MovementQuery_Results xMoveResults(xMoveQuery);
    Asura_Vector_3 xEndPos(xMoveResults.GetEndPosition());
    Asura_Vector_3 xMovementVector(xMoveResults.GetAllowedDisplacement());
    if (fBackCheck - fCODE_METRIC_SAFETY > xMovementVector.Magnitude()) {
        fAdjustment = fBackCheck - xMovementVector.Magnitude();
        Asura_Matrix_3x3 xOri;
        while (-xMoveResults.GetLastCollisionNormal().GetY() > Asura_Maths::Cosine(Sniper2_Actor_MoveTestsHandler::s_fSlopeAngleLimit) && fAdjustment > 2.0f * fCODE_METRIC_SAFETY) {
            Asura_AVector3 xNewStart(xEndPos);
            Asura_Vector_3 xNewDir(xMoveResults.GetLastCollisionNormal());
            Asura_Maths::OrientationFromNormalAndDirection(xOri, xNewDir, xDirForTests);
            xNewDir = Asura_Vector_3(xOri.e13, xOri.e23, xOri.e33);
            xMoveQuery.SetStartPosition(xNewStart);
            xMoveQuery.SetDisplacement(Asura_AVector3(xNewDir * fAdjustment));
            Asura_Physics_MovementQuery_Results xSecondResults(xMoveQuery);
            xEndPos = Asura_Vector_3(xSecondResults.GetEndPosition());
            xMovementVector = Asura_Vector_3(xSecondResults.GetAllowedDisplacement());
            fAdjustment = fAdjustment - xMovementVector.Magnitude();
        }
    }
    if (2.0f * fCODE_METRIC_SAFETY > fAdjustment) {
        fAdjustment = 0.0f;
    }
    Asura_Vector_3 xBoxNormal(0.0f, -1.0f, 0.0f);
    Asura_Matrix_3x3 xNewOri;
    Asura_Maths::OrientationFromNormalAndDirection(xNewOri, xBoxNormal, xDirForTests.operator-());
    Asura_Vector_3 xMovementDir(xNewOri.e13, xNewOri.e23, xNewOri.e33);
    fMoreAdjustment = 0.0f;
    if (fAdjustment > 0.0f) {
        fBackCheck = fBackCheck - fAdjustment;
        fAdjustment = Asura_Maths::Abs(xPronePosture.MinZ) - fBackCheck;
        fFrontCheck = xPronePosture.MaxZ + fAdjustment;
        fBackCheck = Asura_Maths::Abs(xPronePosture.MinZ);
        fFrontCheck = xPronePosture.MaxZ;
        fAdjustment = 0.0f;
    }
    bHasAlreadyFailed = false;
    if (fAdjustment == 0.0f) {
        fBackCheck = fBackCheck - fMoreAdjustment;
        fAdjustment = Asura_Maths::Abs(xPronePosture.MinZ) - fBackCheck;
        fFrontCheck = xPronePosture.MaxZ + fMoreAdjustment;
    } else {
        fAdjustment = fAdjustment + fMoreAdjustment;
        fFrontCheck = fFrontCheck + fMoreAdjustment;
    }
    xTargetPos = xPosForTests - xMovementDir * fAdjustment;
    fBackCheck = Asura_Maths::Abs(xPronePosture.MinZ);
    fFrontCheck = xPronePosture.MaxZ;
    fAdjustment = 0.0f;
    bHasAlreadyFailed = true;
    xTargetPos.Zero();
    if (fFrontCheck > 0.0f) {
        fMoreAdjustment = 0.0f;
        if (!bHasAlreadyFailed) {
            return false;
            fAdjustment = -fMoreAdjustment;
            xTargetPos = xPosForTests - xMovementDir * fAdjustment;
        }
        Asura_Maths::OrientationFromNormalAndDirection(xNewOri, xBoxNormal, xDirForTests);
        Asura_Vector_3 xBoxPos = xPosForTests + xDirForTests * fAdjustment + xBoxNormal * Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric;
        return false;
    }
    return true;
}

























































// match: 0x01730A20
// Sniper2_Actor_MoveTestsHandler::AIMoveRequest
bool Sniper2_Actor_MoveTestsHandler::AIMoveRequest(Sniper2_Actor_MoveTestsHandler::SNIPER2_ACTOR_MOVE eMoveType, Sniper2_ClientEntity_Actor *pxActor, unsigned int uMoveTarget, Asura_Vector_3 *pxPos, bool bRescueFromLeft)
{
    bool bMessageOK;
    Asura_Message *pxMessage;
    Sniper2_Msg_MoveStart *pxData;
    Sniper2_ClientEntity_Turret *pxTurret;
    Asura_Matrix_3x3 xOri;
    Sniper2_ClientEntity_Actor *pxIncapacitatedAI;
    Asura_Matrix_3x3 xIncapacitatedAIOri;
    Asura_Matrix_3x3 xActorOri;
    unsigned int uParamHash;
    static unsigned char ucIgnore;
    bMessageOK = false;
    if (pxActor != NULL) {
        if (pxActor->IsAIActor()) {
            pxMessage = Asura_Network::CreateMessage(186, 60u, 0, NULL);
            if (pxMessage != NULL) {
                pxData = (Sniper2_Msg_MoveStart *)pxMessage->GetData();
                bMessageOK = true;
                pxData->Clear();
                if (eMoveType - 8 <= SNIPER2_TO_INCAPACITATED) {
                    pxTurret = Sniper2_ClientEntity_Turret::FindEntity(uMoveTarget);
                    if (!pxActor->IsMounted() && pxTurret != NULL) {
                        pxActor->SetTargetTurretGuid(uMoveTarget);
                        pxData->SetMoveID(Sniper2_Move_Mount::GetStaticHash());
                        pxData->SetAnimParamHashID(0x892B4CE9);
                        pxData->SetTargetGuidForMove(uMoveTarget);
                    } else {
                        bMessageOK = false;
                    }
                    pxData->SetMoveID(Sniper2_Move_Dismount::GetStaticHash());
                    pxData->SetTargetGuidForMove(uMoveTarget);
                    pxIncapacitatedAI = Sniper2_ClientEntity_Actor::FindEntity(uMoveTarget);
                    if (pxIncapacitatedAI != NULL) {
                        Asura_Vector_3 xLyingDirection(xIncapacitatedAIOri.e13, 0.0f, xIncapacitatedAIOri.e33);
                        pxActor->SetCarryingBodyGuid(uMoveTarget);
                        pxData->SetMoveID(Sniper2_Move_GrabBody::GetStaticHash());
                        if (bRescueFromLeft) {
                        } else {
                        }
                        pxData->SetMoveBPHashID(Sniper2_Actor_MoveTestsHandler::s_uIncapacitatedPickupRightBlueprint);
                        pxData->SetTargetGuidForMove(uMoveTarget);
                    } else {
                        bMessageOK = false;
                    }
                    if (pxActor->IsCarryingBody()) {
                        Asura_Vector_3 xDirection(xActorOri.e13, xActorOri.e23, xActorOri.e33);
                        pxData->SetMoveID(Sniper2_Move_DropBody::GetStaticHash());
                        pxData->SetAnimParamHashID(0x8E398EB5);
                        pxData->SetTargetGuidForMove(uMoveTarget);
                    } else {
                        bMessageOK = false;
                    }
                    if (!pxActor->IsCarryingBody()) {
                        Asura_Vector_3 xDirection(xActorOri.e13, xActorOri.e23, xActorOri.e33);
                        pxData->SetMoveID(Sniper2_Move_ResuscitationStart::GetStaticHash());
                        pxData->SetAnimParamHashID(0x2A6DE81B);
                    } else {
                        bMessageOK = false;
                    }
                    uParamHash = 0u;
                    if (Sniper2_Actor_MoveTestsHandler::IsMoveAnimationAvailable(eMoveType, pxActor, Asura_Maths::ZeroVector3, &uParamHash)) {
                        Asura_Vector_3 xDirection(xActorOri.e13, xActorOri.e23, xActorOri.e33);
                        pxData->SetAnimParamHashID(uParamHash);
                        if (pxPos != NULL) {
                        }
                        if (eMoveType == SNIPER2_TO_PRONE) {
                            pxData->SetMoveID(Sniper2_Move_ToProne::GetStaticHash());
                        } else {
                            if (eMoveType == SNIPER2_TO_STAND) {
                                pxData->SetMoveID(Sniper2_Move_ToStand::GetStaticHash());
                            } else {
                                if (eMoveType == SNIPER2_TO_CROUCH) {
                                    pxData->SetMoveID(Sniper2_Move_ToCrouch::GetStaticHash());
                                } else {
                                    pxData->SetMoveID(Sniper2_Move_ToIncapacitated::GetStaticHash());
                                }
                            }
                        }
                    } else {
                        bMessageOK = false;
                    }
                } else {
                    bMessageOK = false;
                    ASURA_ASSERT(false, "AI requested a move it should not have access to!!");
                }
                if (bMessageOK) {
                    pxData->SetIgnoredByOwner(true);
                    Asura_Network::Send(pxMessage, true, true);
                } else {
                    Asura_Network::DestroyMessage(pxMessage);
                }
            }
        }
    }
    return bMessageOK;
}












































































// match: 0x017315B0
// Sniper2_Actor_MoveTestsHandler::DismountTurret
void Sniper2_Actor_MoveTestsHandler::DismountTurret()
{
    if (m_xOwner.IsMounted()) {
        m_eMoveType = SNIPER2_DISMOUNT;
        RequestMoveStart(false);
    }
}


// match: 0x01731630
// Sniper2_Actor_MoveTestsHandler::CheckVaultAndMantle
void Sniper2_Actor_MoveTestsHandler::CheckVaultAndMantle()
{
    float fHeight;
    float fHeightDetection;
    float fDistToObj;
    float fThickness;
    Asura_Bounding_Box xVaultMantleBB;
    float fDistToObj2;
    unsigned int uVolumeTestBPHAsh;
    int i;
    float fOffset;
    Sniper2_Actor_MoveTestsHandler::s_uCurrentColour = Sniper2_Actor_MoveTestsHandler::s_uMoveColours[1];
    fDistToObj = fINVALID_MEASUREMENT;
    fHeight = fINVALID_MEASUREMENT;
    fThickness = fINVALID_MEASUREMENT;
    Asura_Vector_3 xAdjustment(0.0f, 0.0f, 0.0f);
    fHeightDetection = Sniper2_Actor_MoveTestsHandler::s_fMantleVaultHeight - Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric;
    if (HasObjectAhead(fHeightDetection, Sniper2_Actor_MoveTestsHandler::s_fLookAheadDistance, false)) {
        if (fDistToObj <= Sniper2_Actor_MoveTestsHandler::s_fLookAheadDistance + Sniper2_Actor_MoveTestsHandler::s_fObjectDetectionBoxesDepth) {
        }
        m_eMoveType = SNIPER2_NONE;
        return;
        fHeight = ObjectHeight(2.0f * Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric + Sniper2_Actor_MoveTestsHandler::s_fMantleVaultHeight, fHeightDetection, m_xPosForTests + m_xDirForTests * fDistToObj - m_xMoveDirection * Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric, false);
        Asura_Matrix_3x3 xMat;
        Asura_Maths::OrientationFromDirection(xMat, m_xMoveDirection.operator-());
        Asura_Vector_3 xLeftDir(-xMat.e11, 0.0f, -xMat.e31);
        if (fHeightDetection <= fHeight) {
            if (fHeight > 2.0f * Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric + Sniper2_Actor_MoveTestsHandler::s_fMantleVaultHeight) {
                m_eMoveType = SNIPER2_NONE;
                return;
            }
            if (!SetBoxSizeFromBlueprint(xVaultMantleBB, 0x4FB5DF88)) {
                m_eMoveType = SNIPER2_NONE;
                return;
            }
            Asura_Vector_3 xBoxPos = m_xPosForTests + m_xDirForTests * fDistToObj - m_xMoveDirection * (Sniper2_Actor_MoveTestsHandler::s_fMaxVaultThickness + fCODE_METRIC_SAFETY);
            if (IsVolumeFree(xVaultMantleBB, xBoxPos, xMat, true, true, true)) {
                fDistToObj2 = fINVALID_MEASUREMENT;
                fDistToObj2 = DistanceToObject(xBoxPos - Asura_Vector_3(0.0f, fHeightDetection, 0.0f), Sniper2_Actor_MoveTestsHandler::s_fMaxVaultThickness - Sniper2_Actor_MoveTestsHandler::s_fMinVaultThickness + Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric, m_xMoveDirection, 0.0f, false, NULL);
                if (fDistToObj2 > Sniper2_Actor_MoveTestsHandler::s_fMaxVaultThickness - Sniper2_Actor_MoveTestsHandler::s_fMinVaultThickness + 2.0f * fCODE_METRIC_SAFETY) {
                    m_eMoveType = SNIPER2_NONE;
                    return;
                } else {
                    fThickness = Sniper2_Actor_MoveTestsHandler::s_fMaxVaultThickness + fCODE_METRIC_SAFETY - fDistToObj2;
                    uVolumeTestBPHAsh = 0u;
                    if ((m_uActorSummaryBits & 7) != 2u) {
                    }
                    uVolumeTestBPHAsh = 0xE45E0C42;
                    uVolumeTestBPHAsh = 0x3F1A0F83;
                    if (!SetBoxSizeFromBlueprint(xVaultMantleBB, uVolumeTestBPHAsh)) {
                        m_eMoveType = SNIPER2_NONE;
                        return;
                    }
                    xVaultMantleBB.MaxY = -fHeight - 2.0f * fCODE_METRIC_SAFETY;
                    xBoxPos = m_xPosForTests + m_xDirForTests * fDistToObj;
                    xAdjustment = AdjustmentForWidthRestriction(xBoxPos - m_xMoveDirection * Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric + Asura_Vector_3(0.0f, xVaultMantleBB.MaxY, 0.0f), xLeftDir, -xVaultMantleBB.MinX, xVaultMantleBB.MaxX, false);
                    xBoxPos += xAdjustment;
                    if (!IsVolumeFree(xVaultMantleBB, xBoxPos, xMat, true, true, true)) {
                        m_eMoveType = SNIPER2_NONE;
                        return;
                    } else {
                        m_eMoveType = SNIPER2_VAULT;
                    }
                }
            } else {
                Sniper2_Actor_MoveTestsHandler::s_uCurrentColour = Sniper2_Actor_MoveTestsHandler::s_uMoveColours[2];
                xVaultMantleBB.MinY = -fHeight - Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric;
                xVaultMantleBB.MaxY = -fHeight + Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric;
                xVaultMantleBB.MinZ = Sniper2_Actor_MoveTestsHandler::s_fMinMantleDepth - Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric;
                xVaultMantleBB.MaxZ = Sniper2_Actor_MoveTestsHandler::s_fMinMantleDepth + Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric;
                xBoxPos = m_xPosForTests + m_xDirForTests * fDistToObj;
                i = 0;
                for (; i < 2; i = i + 1) {
                    xVaultMantleBB.MinX = -(Sniper2_Actor_MoveTestsHandler::s_fMinMantleWidth / 2.0f) - Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric + (float)i * Sniper2_Actor_MoveTestsHandler::s_fMinMantleWidth;
                    xVaultMantleBB.MaxX = -(Sniper2_Actor_MoveTestsHandler::s_fMinMantleWidth / 2.0f) + Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric + (float)i * Sniper2_Actor_MoveTestsHandler::s_fMinMantleWidth;
                    if (IsVolumeFree(xVaultMantleBB, xBoxPos, xMat, true, false, true)) {
                        m_eMoveType = SNIPER2_NONE;
                        return;
                    }
                }
                if (!SetBoxSizeFromBlueprint(xVaultMantleBB, 0x6C8BD467)) {
                    m_eMoveType = SNIPER2_NONE;
                    return;
                }
                xAdjustment = AdjustmentForWidthRestriction(xBoxPos - m_xMoveDirection * Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric + Asura_Vector_3(0.0f, xVaultMantleBB.MinY, 0.0f), xLeftDir, -xVaultMantleBB.MinX, xVaultMantleBB.MaxX, false);
                xBoxPos += xAdjustment;
                if (!IsVolumeFree(xVaultMantleBB, xBoxPos, xMat, true, true, true)) {
                    m_eMoveType = SNIPER2_NONE;
                    return;
                }
                m_eMoveType = SNIPER2_MANTLEON;
            }
            if (m_eMoveType != SNIPER2_NONE) {
                if (m_eMoveType == SNIPER2_VAULT) {
                    fOffset = (Sniper2_Actor_MoveTestsHandler::s_fMaxVaultThickness - fThickness) / 2.0f;
                    m_xMovePosition = m_xPosForTests + xAdjustment + m_xDirForTests * fDistToObj + m_xMoveDirection * fOffset;
                    m_xMovePosition.y = m_xMovePosition.y - (fHeight - Sniper2_Actor_MoveTestsHandler::s_fMantleVaultHeight);
                } else {
                    if (m_eMoveType == SNIPER2_MANTLEON) {
                        m_xMovePosition = m_xPosForTests + xAdjustment + m_xDirForTests * fDistToObj;
                        m_xMovePosition.y = m_xMovePosition.y - (fHeight - Sniper2_Actor_MoveTestsHandler::s_fMantleVaultHeight);
                        m_uMoveTestsBits = m_uMoveTestsBits | 1;
                    }
                }
            }
            return;
            m_eMoveType = SNIPER2_NONE;
        }
    }
}
// data: 0x01A399C8
float dbg_fPickUpBodyFallbackMaxDistanceSquared = 0.25f;































































































// match: 0x01732390
// Sniper2_Actor_MoveTestsHandler::CheckPickUpBody
void Sniper2_Actor_MoveTestsHandler::CheckPickUpBody()
{
    const Asura_Blueprint *pxMovesBlueprint;
    unsigned int uNumPickupBPs;
    Sniper2_ClientEntity_Actor *pxCurrent;
    const Asura_LOS_OutputData *pxOutput;
    Asura_Vector_3 xOwnerPos;
    Asura_Vector_3 xDeadBodyPos;
    float fDistanceToDeadBody;
    float fTheta;
    const Asura_Physics_Object *pxOwnerPhys;
    Asura_Matrix_3x3 xDeadBodyOri;
    float fLowestReachableDistanceSquared;
    float fLowestFallbackDistanceSquared;
    unsigned int uBestFallbackPickup;
    unsigned int uBestPickup;
    Asura_AVector3 xRecentredStart;
    Asura_AVector3 xDisplacement;
    unsigned int u;
    const Asura_Blueprint *pxPickupBP;
    float fDistanceSquared;
    Asura_Vector_3 xOffset;
    float fAllowedDistance;
    Asura_AVector3 xRecentredTarget;
    pxMovesBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(0x29B7D08B, m_xOwner.GetMovesBPHashID());
    Asura_Collection_Vector<unsigned int> xPickupBPs(0u);
    if (pxMovesBlueprint == NULL) {
    } else {
    }
    uNumPickupBPs = pxMovesBlueprint->EnumerateParamsIntoCollection<unsigned int>(0xFA0690C2, 2u, xPickupBPs);
    m_xOwner.SetCarryingBodyGuid(999u);
    if (uNumPickupBPs > 0u) {
        Asura_Hashed_List_It<Sniper2_ClientEntity_Actor> xActorIt(Sniper2_ClientEntity_Actor::GetRagdolledList(), true);
        while (!xActorIt.Done()) {
            pxCurrent = xActorIt.GetCurrent();
            if (pxCurrent != NULL) {
                if (pxCurrent->IsAIActor()) {
                    Asura_LOS_InputData xInput(xDeadBodyPos, Asura_Vector_3(Asura_Physics_System::GetGravityDirection()), 0u, dbg_fRagdollMaxDistanceToFloor, false, Sniper2_Actor_MoveTestsHandler::s_usBaseFlagsIgnore);
                    pxOutput = Sniper2_LOS::TestAgainstEnvPlusPhysicsAndLiftsObj(&xInput, 0u, NULL);
                    if (dbg_fRagdollMaxDistanceToFloor > pxOutput->m_fDistanceToIntersection) {
                        // TODO xDeadBodyPos += (null).operator*(pxOutput->m_fDistanceToIntersection);
                    }
                    Asura_Vector_3 xVectorToDeadBody = xDeadBodyPos - xOwnerPos;
                    fDistanceToDeadBody = xVectorToDeadBody.Normalise();
                    if (dbg_fPickupDeadBodyDistance >= fDistanceToDeadBody) {
                        xVectorToDeadBody.y = 0.0f;
                        fTheta = m_xDirForTests * xVectorToDeadBody;
                        if (fTheta > dbg_fDeadBodyCosAngle) {
                            pxOwnerPhys = m_xOwner.GetPhysicsObject();
                            if (pxOwnerPhys != NULL) {
                                if (pxOwnerPhys->GetCollisionObject()) {
                                    Asura_OBB xPhysOBB(pxOwnerPhys->GetCollisionObject()->GetBoundingBox());
                                    xPhysOBB.SetOrientation(Asura_AMatrix3x3(pxOwnerPhys->GetOrientation()));
                                    Asura_AVector3 xStart(xOwnerPos);
                                    Asura_AVector3 xOBBRecentre = xPhysOBB.GetCentre() * xPhysOBB.GetOrientation();
                                    xRecentredStart.m_fX = xStart.m_fX;
                                    xRecentredStart.m_fY = xStart.m_fY;
                                    xRecentredStart.m_fZ = xStart.m_fZ;
                                    xRecentredStart.m_fW = xStart.m_fW;
                                    xRecentredStart += xOBBRecentre;
                                    xPhysOBB.SetCentre(Asura_Maths::ZeroAVector3);
                                    xDisplacement.m_fX = Asura_Maths::ZeroAVector3.m_fX;
                                    xDisplacement.m_fY = Asura_Maths::ZeroAVector3.m_fY;
                                    xDisplacement.m_fZ = Asura_Maths::ZeroAVector3.m_fZ;
                                    xDisplacement.m_fW = Asura_Maths::ZeroAVector3.m_fW;
                                    Asura_Physics_MovementQuery xMoveQuery(xRecentredStart, xDisplacement, xPhysOBB, Asura_Physics_MovementQuery::ASURA_PMQCP_SPHERESTACK, Sniper2_Actor_MoveTestsHandler::s_usBaseFlagsIgnore, false, false, false, false, true, false, 0xFFFFFFFF, 0xFFFFFFFF);
                                    xMoveQuery.SetHandleToIgnore(m_xOwnerPhysHandle);
                                    xMoveQuery.SetSecondHandleToIgnore(pxCurrent->GetPhysicsObjectHandle());
                                    xMoveQuery.SetCollideWithStaticObjects(true);
                                    xMoveQuery.SetCollideWithDynamicObjects(true);
                                    xMoveQuery.SetCollideWithActorObjects(true);
                                    xMoveQuery.SetCollideWithExternalControlObjects(true);
                                    xMoveQuery.SetCollideWithEnvironment(true);
                                    Asura_Vector_3 xLyingDirection(xDeadBodyOri.e12, 0.0f, xDeadBodyOri.e32);
                                    if (xLyingDirection.ApproximatelyEquals(Asura_Maths::ZeroVector3, 9.99999997e-07f)) {
                                        xLyingDirection.x = xDeadBodyOri.e13;
                                        xLyingDirection.z = xDeadBodyOri.e33;
                                    }
                                    Asura_Maths::OrientationFromDirection(xDeadBodyOri, xLyingDirection);
                                    uBestPickup = uNumPickupBPs;
                                    uBestFallbackPickup = uNumPickupBPs;
                                    fLowestReachableDistanceSquared = LargeFloat;
                                    fLowestFallbackDistanceSquared = LargeFloat;
                                    Asura_Vector_3 xFallbackOffsetWS(Asura_Maths::ZeroVector3);
                                    Asura_Vector_3 xFallbackMQEndPos(Asura_Maths::ZeroVector3);
                                    u = 0u;
                                    for (; u < uNumPickupBPs; u = u + 1) {
                                        xPickupBPs[u];
                                        pxPickupBP = Asura_Blueprint_System::GetBlueprintByHashID(0x43563E73, xPickupBPs[u]);
                                        if (pxPickupBP != NULL) {
                                            Asura_Vector_3 xWSOffset = xOffset * xDeadBodyOri;
                                            Asura_AVector3 xTarget(xDeadBodyPos + xWSOffset);
                                            xDisplacement = xTarget - xStart;
                                            fDistanceSquared = xDisplacement.MagnitudeSquared();
                                            if (fLowestReachableDistanceSquared > fDistanceSquared) {
                                                xMoveQuery.SetDisplacement(xDisplacement);
                                                Asura_Physics_MovementQuery_Results xNewResults(xMoveQuery);
                                                xRecentredTarget.m_fX = xTarget.m_fX;
                                                xRecentredTarget.m_fY = xTarget.m_fY;
                                                xRecentredTarget.m_fZ = xTarget.m_fZ;
                                                xRecentredTarget.m_fW = xTarget.m_fW;
                                                xRecentredTarget += xOBBRecentre;
                                                fAllowedDistance = (xRecentredTarget - xNewResults.GetEndPosition()).MagnitudeSquared();
                                                if (Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric * Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric > fAllowedDistance) {
                                                    fLowestReachableDistanceSquared = fDistanceSquared;
                                                    uBestPickup = u;
                                                }
                                                if (fLowestFallbackDistanceSquared > fDistanceSquared && dbg_fPickUpBodyFallbackMaxDistanceSquared > fAllowedDistance) {
                                                    fLowestFallbackDistanceSquared = fDistanceSquared;
                                                    uBestFallbackPickup = u;
                                                    xFallbackOffsetWS = xWSOffset;
                                                    xFallbackMQEndPos = xNewResults.GetEndPosition() - xOBBRecentre;
                                                }
                                            }
                                        }
                                    }
                                    if (uBestPickup < uNumPickupBPs) {
                                        m_xMoveDirection = xLyingDirection;
                                        m_xMovePosition = xDeadBodyPos;
                                        m_uMoveBlueprint = xPickupBPs[uBestPickup];
                                        xPickupBPs[uBestPickup];
                                        m_eMoveType = SNIPER2_GRAB_BODY;
                                        return;
                                    } else {
                                        if (uBestFallbackPickup < uNumPickupBPs) {
                                            m_xMoveDirection = xLyingDirection;
                                            m_xMovePosition = Asura_Vector_3(xFallbackMQEndPos) - xFallbackOffsetWS;
                                            m_uMoveBlueprint = xPickupBPs[uBestFallbackPickup];
                                            xPickupBPs[uBestFallbackPickup];
                                            m_eMoveType = SNIPER2_GRAB_BODY;
                                            return;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            xActorIt.Next();
        }
    }
    m_eMoveType = SNIPER2_NONE;
}
// data: 0x01A399CC
float dbg_fChairHeight = 1.0f;


























































// match: 0x017332F0
// Sniper2_Actor_MoveTestsHandler::CheckStealthKill
void Sniper2_Actor_MoveTestsHandler::CheckStealthKill()
{
    Sniper2_ClientEntity_Actor *pxCurrent;
    Asura_Vector_3 xVictimPos;
    bool bSeated;
    float fDisToVictim;
    int iFlags;
    Asura_Matrix_3x3 xVictimOri;
    bool bSpaceCheckOK;
    Asura_Bounding_Box xCollBB;
    bool bNoHit;
    Asura_Physics_RigidBodyInstance *pxRigidBody;
    unsigned int uGuid;
    unsigned int uBPHash;
    const Asura_Blueprint *pxBlue;
    float fDistanceFromObject;
    float fLeftOffsetFromObject;
    float fHeight;
    Asura_Hashed_List_It<Sniper2_ClientEntity_Actor> xActorIt(Sniper2_ClientEntity_Actor::GetList(), true);
    while (!xActorIt.Done()) {
        pxCurrent = xActorIt.GetCurrent();
        if (pxCurrent != NULL) {
            if (pxCurrent->IsAIActor()) {
                if (pxCurrent->GetAllegianceBPHashID() != m_xOwner.GetAllegianceBPHashID()) {
                    if (!pxCurrent->GetIsVehiclePassenger()) {
                        if (pxCurrent->IsStandUp()) {
                            bSeated = false;
                            bSeated = (iFlags & 4096) != 0;
                            Asura_Vector_3 xVectorToVictim = xVictimPos - m_xPosForTests;
                            fDisToVictim = xVectorToVictim.Normalise();
                            if (Sniper2_Actor_MoveTestsHandler::s_fStealthKillMaxDistance > fDisToVictim) {
                                Asura_Vector_3 xVictimFacing(xVictimOri.e13, xVictimOri.e23, xVictimOri.e33);
                                if (bSeated) {
                                    xVictimFacing = xVictimFacing.operator-();
                                }
                                Asura_Vector_3 xVectToVictimFlat(xVectorToVictim);
                                xVectToVictimFlat.y = 0.0f;
                                if (xVectToVictimFlat * xVictimFacing > Asura_Maths::Cosine(Sniper2_Actor_MoveTestsHandler::s_fStealthKillBehindAngle)) {
                                    if (m_xLookDir * xVectToVictimFlat > Asura_Maths::Cosine(Sniper2_Actor_MoveTestsHandler::s_fStealthKillFacingAngle)) {
                                        bSpaceCheckOK = true;
                                        if (!bSeated && dvs_bStealthKillUpperBodyTest) {
                                            xCollBB.MinX = Sniper2_Collision_Descriptor::GetDataByHash(0x33E5E679)->GetCollisionBox()->GetBoundingBox().MinX;
                                            xCollBB.MaxX = Sniper2_Collision_Descriptor::GetDataByHash(0x33E5E679)->GetCollisionBox()->GetBoundingBox().MaxX;
                                            xCollBB.MinY = Sniper2_Collision_Descriptor::GetDataByHash(0x33E5E679)->GetCollisionBox()->GetBoundingBox().MinY;
                                            xCollBB.MaxY = Sniper2_Collision_Descriptor::GetDataByHash(0x33E5E679)->GetCollisionBox()->GetBoundingBox().MaxY;
                                            xCollBB.MinZ = Sniper2_Collision_Descriptor::GetDataByHash(0x33E5E679)->GetCollisionBox()->GetBoundingBox().MinZ;
                                            xCollBB.MaxZ = Sniper2_Collision_Descriptor::GetDataByHash(0x33E5E679)->GetCollisionBox()->GetBoundingBox().MaxZ;
                                            Sniper2_Collision_Descriptor::GetDataByHash(0x33E5E679)->GetCollisionBox()->GetBoundingBox();
                                            xCollBB.MaxX = xCollBB.MaxX + Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric;
                                            xCollBB.MinX = xCollBB.MinX - Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric;
                                            xCollBB.MaxZ = xCollBB.MaxZ + Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric;
                                            xCollBB.MinZ = xCollBB.MinZ - Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric;
                                            xCollBB.MaxY = -Sniper2_Actor_MoveTestsHandler::s_fProneHeightCheck;
                                            bSpaceCheckOK = IsVolumeFree(xCollBB, xVictimPos, xVictimOri, true, false, true);
                                        }
                                        if (bSpaceCheckOK) {
                                            Asura_OBB xOBB(2.0f * Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric);
                                            Asura_AVector3 xStart(m_xPosForTests);
                                            if (bSeated) {
                                            } else {
                                            }
                                            Asura_AVector3 xDisplacement(xVectorToVictim * fDisToVictim);
                                            Asura_Physics_MovementQuery xMoveQuery(xStart, xDisplacement, xOBB, Asura_Physics_MovementQuery::ASURA_PMQCP_SPHERE, 4, true, false, false, false, true, false, 0xFFFFFFFF, 0xFFFFFFFF);
                                            xMoveQuery.SetHandleToIgnore(m_xOwnerPhysHandle);
                                            if (pxCurrent->GetPhysicsObject()) {
                                                xMoveQuery.SetSecondHandleToIgnore(pxCurrent->GetPhysicsObjectHandle());
                                            }
                                            xMoveQuery.SetCollideWithStaticObjects(true);
                                            xMoveQuery.SetCollideWithDynamicObjects(true);
                                            xMoveQuery.SetCollideWithActorObjects(true);
                                            xMoveQuery.SetCollideWithEnvironment(true);
                                            xMoveQuery.SetFlagsToIgnore(Sniper2_Actor_MoveTestsHandler::s_usBaseFlagsIgnore);
                                            Asura_Physics_MovementQuery_Results xMoveResults(xMoveQuery);
                                            bNoHit = false;
                                            if (!pxCurrent->GetPhysicsObject() && !bNoHit) {
                                                if (xMoveResults.GetLastCollidedObjectHandle() != -1) {
                                                    pxRigidBody = Asura_Physics_RigidBodyInstance::GetInstancePointer(xMoveResults.GetLastCollidedObjectHandle());
                                                    if (pxRigidBody != NULL) {
                                                    } else {
                                                    }
                                                    uGuid = 999u;
                                                    bNoHit = true;
                                                }
                                            }
                                            if (bNoHit) {
                                                m_eMoveType = SNIPER2_STEALTH_KILL;
                                                m_xMoveDirection = xVictimFacing.operator-();
                                                m_xMovePosition = xVictimPos;
                                                if (0.0f > xVictimPos.y - m_xPosForTests.y) {
                                                    pxBlue = Asura_Blueprint_System::GetBlueprintByHashID(0x43563E73, uBPHash);
                                                    if (pxBlue != NULL) {
                                                        fDistanceFromObject = pxBlue->GetParameterAsFloat(0x175B182A, 0.0f);
                                                        fLeftOffsetFromObject = pxBlue->GetParameterAsFloat(0xE0AE400F, 0.0f);
                                                        Asura_Quat xRotate(Asura_Euler_3(0.0f, Asura_Maths::Deg90, 0.0f));
                                                        Asura_Vector_3 xLeftDir = xRotate.RotateVector(m_xMoveDirection);
                                                        Asura_Vector_3 xFinalPosition = xVictimPos + m_xMoveDirection * fDistanceFromObject + xLeftDir * fLeftOffsetFromObject;
                                                        xFinalPosition.y = xFinalPosition.y - Sniper2_Actor_MoveTestsHandler::s_fProneHeightCheck / 2.0f;
                                                        fHeight = DistanceToObject(xFinalPosition, Sniper2_Actor_MoveTestsHandler::s_fProneHeightCheck, Asura_Vector_3(0.0f, 1.0f, 0.0f), 0.0f, false, NULL);
                                                        if (fHeight != fINVALID_MEASUREMENT) {
                                                            m_xMovePosition.y = fHeight - Sniper2_Actor_MoveTestsHandler::s_fProneHeightCheck / 2.0f + m_xMovePosition.y;
                                                        }
                                                    } else {
                                                        m_xMovePosition.y = m_xPosForTests.y;
                                                    }
                                                }
                                                m_uMoveTestsBits = m_uMoveTestsBits | 64;
                                                if (bSeated) {
                                                    m_uMoveTestsBits = m_uMoveTestsBits | 512;
                                                }
                                                return;
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        xActorIt.Next();
    }
    m_eMoveType = SNIPER2_NONE;
    m_xOwner.SetStealthKillTargetGuid(999u);
    m_uMoveTestsBits = m_uMoveTestsBits | 64;
}






















// match: 0x017341B0
// Sniper2_Actor_MoveTestsHandler::CheckDropBody
void Sniper2_Actor_MoveTestsHandler::CheckDropBody()
{
    Asura_Bounding_Box xDropTestBB;
    if (m_xOwner.IsCarryingBody()) {
        Sniper2_Actor_MoveTestsHandler::s_uCurrentColour = Sniper2_Actor_MoveTestsHandler::s_uMoveColours[7];
        if (!SetBoxSizeFromBlueprint(xDropTestBB, 0xDD0103BF)) {
            m_eMoveType = SNIPER2_NONE;
            return;
        }
        if (IsVolumeFree(xDropTestBB, m_xPosForTests, m_xOriForTests, true, true, true)) {
            m_eMoveType = SNIPER2_DROP_BODY;
            return;
        } else {
            if (!SetBoxSizeFromBlueprint(xDropTestBB, 0xAB1016A8)) {
                m_eMoveType = SNIPER2_NONE;
            } else {
                if (IsVolumeFree(xDropTestBB, m_xPosForTests, m_xOriForTests, true, true, true)) {
                    if (SetBoxSizeFromBlueprint(xDropTestBB, 0x770F52BC)) {
                        if (IsVolumeFree(xDropTestBB, m_xPosForTests, m_xOriForTests, false, true, false)) {
                            m_eMoveType = SNIPER2_DROP_BODY;
                            m_uMoveTestsBits = m_uMoveTestsBits | 512;
                            return;
                        }
                        m_eMoveType = SNIPER2_NONE;
                    }
                }
            }
        }
    }
}















// match: 0x017343D0
// Sniper2_Actor_MoveTestsHandler::CheckClimbUp
void Sniper2_Actor_MoveTestsHandler::CheckClimbUp(bool bIsBigClimb)
{
    float fHeight;
    float fTargetMinHeight;
    float fDistToObj;
    Asura_Bounding_Box xClimbTestBB;
    unsigned int uVolumeTestBPHash;
    int i;
    fDistToObj = 0.0f;
    fHeight = 0.0f;
    Asura_Vector_3 xAdjustment(0.0f, 0.0f, 0.0f);
    if (bIsBigClimb) {
        Sniper2_Actor_MoveTestsHandler::s_uCurrentColour = Sniper2_Actor_MoveTestsHandler::s_uMoveColours[7];
        fTargetMinHeight = Sniper2_Actor_MoveTestsHandler::s_fBigClimbHeight - Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric;
    } else {
        Sniper2_Actor_MoveTestsHandler::s_uCurrentColour = Sniper2_Actor_MoveTestsHandler::s_uMoveColours[3];
        fTargetMinHeight = Sniper2_Actor_MoveTestsHandler::s_fClimbHeight - Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric;
    }
    if (HasObjectAhead(fTargetMinHeight, Sniper2_Actor_MoveTestsHandler::s_fLookAheadDistance, false)) {
        if (fDistToObj <= Sniper2_Actor_MoveTestsHandler::s_fLookAheadDistance + Sniper2_Actor_MoveTestsHandler::s_fObjectDetectionBoxesDepth) {
        }
        m_eMoveType = SNIPER2_NONE;
        return;
        Asura_Matrix_3x3 xMat;
        Asura_Maths::OrientationFromDirection(xMat, m_xMoveDirection.operator-());
        Asura_Vector_3 xLeftDir(-xMat.e11, 0.0f, -xMat.e31);
        Asura_Vector_3 xBoxPos = m_xPosForTests + m_xDirForTests * fDistToObj;
        fHeight = ObjectHeight(2.0f * Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric + fTargetMinHeight, fTargetMinHeight, xBoxPos + m_xDirForTests * Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric, false);
        if (fTargetMinHeight <= fHeight) {
            if (fHeight > 2.0f * Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric + fTargetMinHeight) {
                m_eMoveType = SNIPER2_NONE;
                return;
            } else {
                m_uMoveTestsBits = m_uMoveTestsBits | 1;
                if (!SetBoxSizeFromBlueprint(xClimbTestBB, 0xABD79D7)) {
                    m_eMoveType = SNIPER2_NONE;
                    return;
                }
                xBoxPos.y = xBoxPos.y - fHeight;
                if (!IsVolumeFree(xClimbTestBB, xBoxPos, xMat, true, false, true)) {
                    m_eMoveType = SNIPER2_NONE;
                    return;
                } else {
                    uVolumeTestBPHash = 0u;
                    if (!SetBoxSizeFromBlueprint(xClimbTestBB, uVolumeTestBPHash)) {
                        m_eMoveType = SNIPER2_NONE;
                        return;
                    }
                    xBoxPos = m_xPosForTests + m_xDirForTests * fDistToObj;
                    xAdjustment = AdjustmentForWidthRestriction(xBoxPos - m_xMoveDirection * Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric + Asura_Vector_3(0.0f, xClimbTestBB.MaxY, 0.0f), xLeftDir, -xClimbTestBB.MinX, xClimbTestBB.MaxX, false);
                    xBoxPos += xAdjustment;
                    if (!IsVolumeFree(xClimbTestBB, xBoxPos, xMat, true, true, true)) {
                        m_eMoveType = SNIPER2_NONE;
                        return;
                    } else {
                        xClimbTestBB.MinX = -2.0f * fCODE_METRIC_SAFETY;
                        xClimbTestBB.MaxX = 2.0f * fCODE_METRIC_SAFETY;
                        xClimbTestBB.MinZ = -2.0f * fCODE_METRIC_SAFETY;
                        xClimbTestBB.MaxZ = 2.0f * fCODE_METRIC_SAFETY;
                        xClimbTestBB.MinY = -Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric / 2.0f;
                        xClimbTestBB.MaxY = Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric / 2.0f;
                        xBoxPos.y = xBoxPos.y - fHeight;
                        Asura_Vector_3 xLoopPos;
                        i = 0;
                        for (; i < 2; i = i + 1) {
                            xLoopPos = xBoxPos - xLeftDir * (Sniper2_Actor_MoveTestsHandler::s_fMinMantleWidth - 2.0f * Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric) * (float)i;
                            if (IsVolumeFree(xClimbTestBB, xLoopPos, xMat, true, false, true)) {
                                m_eMoveType = SNIPER2_NONE;
                                return;
                            }
                        }
                        if (bIsBigClimb) {
                            m_eMoveType = SNIPER2_BIG_CLIMB;
                        } else {
                            m_eMoveType = SNIPER2_CLIMB_UP;
                        }
                        m_xMovePosition = m_xPosForTests + m_xDirForTests * fDistToObj + xAdjustment;
                        m_xMovePosition.y = m_xMovePosition.y - (fHeight - (fTargetMinHeight + Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric));
                    }
                }
            }
            return;
            m_eMoveType = SNIPER2_NONE;
        }
    }
}





































































// match: 0x01734DF0
// Sniper2_Actor_MoveTestsHandler::HasSpaceToExitCover
bool Sniper2_Actor_MoveTestsHandler::HasSpaceToExitCover()
{
    if (m_xOwner.IsEmergedFromCover()) {
        return true;
    }
    Asura_OBB xOBB(Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric);
    Asura_AVector3 xStart(m_xPosForTests);
    Asura_AVector3 xDisplacement(m_xFacingDir * (Sniper2_Actor_MoveTestsHandler::s_fCoverExitDistance + Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric));
    Asura_Physics_MovementQuery xMoveQuery(xStart, xDisplacement, xOBB, Asura_Physics_MovementQuery::ASURA_PMQCP_SPHERE, 4, true, false, false, false, true, false, 0xFFFFFFFF, 0xFFFFFFFF);
    xMoveQuery.SetHandleToIgnore(m_xOwnerPhysHandle);
    xMoveQuery.SetCollideWithStaticObjects(true);
    xMoveQuery.SetCollideWithDynamicObjects(true);
    xMoveQuery.SetCollideWithActorObjects(true);
    xMoveQuery.SetCollideWithEnvironment(true);
    xMoveQuery.SetFlagsToIgnore(Sniper2_Actor_MoveTestsHandler::s_usBaseFlagsIgnore);
    Asura_Physics_MovementQuery_Results xMoveResults(xMoveQuery);
    return false;
}






// match: 0x017350E0
// Sniper2_Actor_MoveTestsHandler::CanEnterCover
bool Sniper2_Actor_MoveTestsHandler::CanEnterCover()
{
    Asura_AVector3 xDirection;
    float fSmallestDistance;
    int i;
    float fDistanceCheck;
    bool bIgnoreResult;
    int iMultiplier;
    Asura_Physics_RigidBodyInstance *pxRigidBody;
    Sniper2_ClientEntity_PhysicsObject *pxClient;
    Sniper2_ClientEntity_Container *pxContainer;
    Sniper2_ClientEntity_Airlock *pxAirlock;
    float fFloorDist;
    Asura_Bounding_Box xCoverTestBB;
    Asura_AVector3 xOldDir;
    float fDP;
    float fRotation;
    Sniper2_Actor_MoveTestsHandler::s_uCurrentColour = Sniper2_Actor_MoveTestsHandler::s_uMoveColours[4];
    m_eCoverMoveType = SNIPER2_NONE;
    Asura_OBB xOBB(fMQ_BS_RADIUS);
    Asura_AVector3 xStart(m_xPosForTests);
    xDirection.m_fX = Asura_Maths::ZeroAVector3.m_fX;
    xDirection.m_fY = Asura_Maths::ZeroAVector3.m_fY;
    xDirection.m_fZ = Asura_Maths::ZeroAVector3.m_fZ;
    xDirection.m_fW = Asura_Maths::ZeroAVector3.m_fW;
    Asura_Physics_MovementQuery xMoveQuery(xStart, xDirection, xOBB, Asura_Physics_MovementQuery::ASURA_PMQCP_SPHERE, 4, true, false, false, false, true, false, 0xFFFFFFFF, 0xFFFFFFFF);
    xMoveQuery.SetHandleToIgnore(m_xOwnerPhysHandle);
    xMoveQuery.SetFlagsToIgnore(Sniper2_Actor_MoveTestsHandler::s_usBaseFlagsIgnore);
    xMoveQuery.SetCollideWithStaticObjects(true);
    xMoveQuery.SetCollideWithEnvironment(true);
    fSmallestDistance = fINVALID_MEASUREMENT;
    Asura_Physics_MovementQuery_Results xLastResults(xMoveQuery);
    i = -1;
    for (; i < Sniper2_Actor_MoveTestsHandler::s_iCoverTestNumSteps && m_eCoverMoveType != SNIPER2_ENTER_COVER; i = i + 1) {
        if (i == -1) {
            xDirection = Asura_AVector3(m_xLookDir);
        } else {
            if (i == 0) {
                Asura_Quat xRotate(Asura_Euler_3(0.0f, -Asura_Maths::Deg360 / ((float)Sniper2_Actor_MoveTestsHandler::s_iCoverTestNumSteps * 2.0f), 0.0f));
                xDirection = xRotate.RotateVector(Asura_AVector3(m_xLookDir));
            } else {
                iMultiplier = -i;
                Asura_Quat xRotate(Asura_Euler_3(0.0f, (float)iMultiplier * Asura_Maths::Deg360 / ((float)Sniper2_Actor_MoveTestsHandler::s_iCoverTestNumSteps * 1.0f), 0.0f));
                xDirection = xRotate.RotateVector(xDirection);
            }
        }
        fDistanceCheck = Sniper2_Actor_MoveTestsHandler::s_fCoverDetectionDistanceBack;
        if (Asura_Vector_3(xDirection) * m_xLookDir > Asura_Maths::Cosine(Sniper2_Actor_MoveTestsHandler::s_fCoverFrontAngleRange / 2.0f)) {
            fDistanceCheck = Sniper2_Actor_MoveTestsHandler::s_fCoverDetectionDistanceFront;
        }
        Sniper2_Actor_MoveTestsHandler::ShowTestRay(Asura_Vector_3(xMoveQuery.GetStartPosition()), Asura_Vector_3(xDirection) * fDistanceCheck);
        xMoveQuery.SetDisplacement(xDirection * fDistanceCheck);
        xLastResults = Asura_Physics_MovementQuery_Results(xMoveQuery);
        bIgnoreResult = false;
        Asura_Vector_3 xNormal(xLastResults.GetLastCollisionNormal());
        if (xLastResults.GetLastCollidedObjectHandle() != -1) {
            pxRigidBody = Asura_Physics_RigidBodyInstance::GetInstancePointer(xLastResults.GetLastCollidedObjectHandle());
            if (pxRigidBody != NULL) {
            } else {
            }
            pxClient = NULL;
            if (pxClient != NULL) {
                bIgnoreResult = pxClient->IsIgnoredForCover();
            } else {
                if (pxRigidBody != NULL) {
                } else {
                }
                pxContainer = NULL;
                if (pxContainer != NULL) {
                    bIgnoreResult = pxContainer->IsIgnoredForCover();
                } else {
                    bIgnoreResult = true;
                }
            }
        } else {
            bIgnoreResult = (xLastResults.GetLastCollisonFaceFlags() & 16384) != 0;
        }
        Asura_Hashed_List_It<Sniper2_ClientEntity_Airlock> xAirlockIt(Sniper2_ClientEntity_Airlock::GetList(), true);
        while (!xAirlockIt.Done() && !bIgnoreResult) {
            pxAirlock = xAirlockIt.GetCurrent();
            if (pxAirlock != NULL) {
                if (pxAirlock->IsActive()) {
                    if (pxAirlock->IsBlocker()) {
                        Asura_Vector_3 xTestPos(xLastResults.GetEndPosition());
                        if (!pxAirlock->IsReversed()) {
                            if (pxAirlock->Contains(xTestPos)) {
                                if (pxAirlock->Contains(m_xPosForTests)) {
                                    if (pxAirlock->IsReversed()) {
                                        if (!pxAirlock->Contains(xTestPos)) {
                                            if (pxAirlock->Contains(m_xPosForTests)) {
                                                bIgnoreResult = true;
                                            }
                                        }
                                    }
                                    xAirlockIt.Next();
                                    if (!bIgnoreResult) {
                                        Asura_Vector_3 xFloor(xLastResults.GetEndPosition());
                                        xFloor += xNormal * Sniper2_Actor_MoveTestsHandler::s_fDistanceToCover;
                                        Asura_Vector_3 xFloorNormal(0.0f, 0.0f, 0.0f);
                                        Asura_Matrix_3x3 xWallOri;
                                        fFloorDist = DistanceToObject(xFloor, Sniper2_Actor_MoveTestsHandler::s_fCoverMinimumHeight, Asura_Vector_3(0.0f, 1.0f, 0.0f), 0.0f, false, &xFloorNormal);
                                        if (Sniper2_Actor_MoveTestsHandler::s_fCoverMinimumHeight / 4.0f <= fFloorDist) {
                                            if (fFloorDist > 3.0f * Sniper2_Actor_MoveTestsHandler::s_fCoverMinimumHeight / 4.0f) {
                                                xFloor.Zero();
                                                xFloorNormal.Zero();
                                            } else {
                                                Asura_Maths::OrientationFromDirection(xWallOri, xNormal);
                                                Asura_Maths::ResolveToPlane<Asura_Vector_3>(xWallOri.GetColumn0(), xFloorNormal, xFloor);
                                            }
                                            Asura_Vector_3 xPosition(xLastResults.GetEndPosition());
                                            xPosition.y = fFloorDist - Sniper2_Actor_MoveTestsHandler::s_fCoverMinimumHeight / 2.0f + xPosition.y;
                                            if (CoverSizeVerification(xPosition, xNormal, true)) {
                                                if (fSmallestDistance > xLastResults.GetAllowedDisplacement().Magnitude()) {
                                                    xCoverTestBB.MinZ = Sniper2_Actor_MoveTestsHandler::s_xCoverPosture.MinZ - Sniper2_Actor_MoveTestsHandler::s_xCoverPosture.MaxZ;
                                                    xCoverTestBB.MaxZ = -fCODE_METRIC_SAFETY;
                                                    xCoverTestBB.MinX = -Sniper2_Actor_MoveTestsHandler::s_fCoverMinimumWidth / 2.0f;
                                                    xCoverTestBB.MaxX = Sniper2_Actor_MoveTestsHandler::s_fCoverMinimumWidth / 2.0f;
                                                    xCoverTestBB.MinY = Sniper2_Actor_MoveTestsHandler::s_fCoverMinimumHeight / 2.0f + Sniper2_Actor_MoveTestsHandler::s_xCoverPosture.MinY;
                                                    xCoverTestBB.MaxY = Sniper2_Actor_MoveTestsHandler::s_fCoverMinimumHeight / 2.0f - Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric;
                                                    Asura_Matrix_3x3 xMat;
                                                    Asura_Maths::OrientationFromDirection(xMat, xNormal.operator-());
                                                    if (Sniper2_Actor_MoveTestsHandler::IsVolumeFree(xCoverTestBB, xPosition, xMat, 0, m_xOwnerPhysHandle, true, true, true)) {
                                                        fSmallestDistance = xLastResults.GetAllowedDisplacement().Magnitude();
                                                        m_xCoverMovePosition = xPosition;
                                                        m_xCoverMoveDirection = xNormal;
                                                        m_eCoverMoveType = SNIPER2_ENTER_COVER;
                                                    }
                                                }
                                            } else {
                                                fDP = xDirection * xLastResults.GetLastCollisionNormal();
                                                xOldDir.m_fX = xDirection.m_fX;
                                                xOldDir.m_fY = xDirection.m_fY;
                                                xOldDir.m_fZ = xDirection.m_fZ;
                                                xOldDir.m_fW = xDirection.m_fW;
                                                if (fDP > -0.707105994f && 0.0f > fDP) {
                                                    fRotation = 0.0f;
                                                    fRotation = Asura_Maths::Deg90 / 4.0f;
                                                    fRotation = -Asura_Maths::Deg90 / 4.0f;
                                                    Asura_Quat xRotate(Asura_Euler_3(0.0f, fRotation, 0.0f));
                                                    xDirection = xRotate.RotateVector(xDirection);
                                                    xMoveQuery.SetDisplacement(xDirection * fDistanceCheck);
                                                    xLastResults = Asura_Physics_MovementQuery_Results(xMoveQuery);
                                                    Sniper2_Actor_MoveTestsHandler::ShowTestRay(Asura_Vector_3(xMoveQuery.GetStartPosition()), Asura_Vector_3(xDirection));
                                                    xNormal = Asura_Vector_3(xLastResults.GetLastCollisionNormal());
                                                    xPosition = Asura_Vector_3(xLastResults.GetEndPosition());
                                                    if (CoverSizeVerification(xPosition, xNormal, true)) {
                                                        if (fSmallestDistance > xLastResults.GetAllowedDisplacement().Magnitude()) {
                                                            xCoverTestBB.MinZ = Sniper2_Actor_MoveTestsHandler::s_xCoverPosture.MinZ - Sniper2_Actor_MoveTestsHandler::s_xCoverPosture.MaxZ;
                                                            xCoverTestBB.MaxZ = -fCODE_METRIC_SAFETY;
                                                            xCoverTestBB.MinX = -Sniper2_Actor_MoveTestsHandler::s_fCoverMinimumWidth / 2.0f;
                                                            xCoverTestBB.MaxX = Sniper2_Actor_MoveTestsHandler::s_fCoverMinimumWidth / 2.0f;
                                                            xCoverTestBB.MinY = Sniper2_Actor_MoveTestsHandler::s_fCoverMinimumHeight / 2.0f + Sniper2_Actor_MoveTestsHandler::s_xCoverPosture.MinY;
                                                            xCoverTestBB.MaxY = Sniper2_Actor_MoveTestsHandler::s_fCoverMinimumHeight / 2.0f - Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric;
                                                            Asura_Matrix_3x3 xMat;
                                                            Asura_Maths::OrientationFromDirection(xMat, xNormal.operator-());
                                                            if (Sniper2_Actor_MoveTestsHandler::IsVolumeFree(xCoverTestBB, xPosition, xMat, 0, m_xOwnerPhysHandle, true, true, true)) {
                                                                fSmallestDistance = xLastResults.GetAllowedDisplacement().Magnitude();
                                                                m_xCoverMovePosition = xPosition;
                                                                m_xCoverMoveDirection = xNormal;
                                                                m_eCoverMoveType = SNIPER2_ENTER_COVER;
                                                            }
                                                        }
                                                    }
                                                    xDirection = xOldDir;
                                                }
                                            }
                                            if (m_eCoverMoveType == SNIPER2_ENTER_COVER) {
                                                if (Sniper2_Settings::ShouldMoveTestsVolumesBeRendered()) {
                                                    Asura_DebugLineRender::AddSphere(m_xCoverMovePosition, 0.100000001f, 0xFFFF0000, 16u, 8u);
                                                }
                                                m_xCoverMovePosition += Asura_Vector_3(0.0f, Sniper2_Actor_MoveTestsHandler::s_fCoverMinimumHeight / 2.0f, 0.0f);
                                                m_xCoverMovePosition += m_xCoverMoveDirection * Sniper2_Actor_MoveTestsHandler::s_fDistanceToCover;
                                                Asura_Quat xRotate(Asura_Euler_3(0.0f, -Asura_Maths::Deg90, 0.0f));
                                                Asura_Vector_3 xDir = xRotate.RotateVector(m_xCoverMoveDirection);
                                                m_xCoverMovePosition += xDir * ((Sniper2_Actor_MoveTestsHandler::s_xCoverPosture.MaxX + Sniper2_Actor_MoveTestsHandler::s_xCoverPosture.MinX) * 0.5f);
                                                CoverFloorVerification(m_xCoverMovePosition, m_xCoverMoveDirection);
                                                if (m_eCoverMoveType == SNIPER2_ENTER_COVER) {
                                                    return true;
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return false;
}







































































// match: 0x017367D0
// Sniper2_Actor_MoveTestsHandler::CoverSizeVerification
bool Sniper2_Actor_MoveTestsHandler::CoverSizeVerification(Asura_Vector_3 &xCenterPosition, const Asura_Vector_3 &xCoverNormal, bool bDoRetest)
{
    float fMinX;
    bool bNeedsReTesting;
    Asura_Bounding_Box xCoverTestBB;
    unsigned int uCurrentColour;
    int i;
    int j;
    float fDistOffsetHigh;
    float fDistOffset;
    float fDistOffsetLow;
    float fDist;
    Asura_Matrix_3x3 xMat;
    Asura_Maths::OrientationFromDirection(xMat, xCoverNormal);
    xCoverTestBB.MinZ = -Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric;
    xCoverTestBB.MaxZ = Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric;
    Asura_Collision_Box xCollBoxForTest(xCoverTestBB);
    Asura_Vector_3 xDirToUseWhenFailed;
    Asura_Vector_3 xStartPosToUseWhenFailed;
    bNeedsReTesting = false;
    fMinX = -Sniper2_Actor_MoveTestsHandler::s_fCoverMinimumWidth / 2.0f;
    uCurrentColour = Sniper2_Actor_MoveTestsHandler::s_uCurrentColour;
    if (!bDoRetest) {
        Sniper2_Actor_MoveTestsHandler::s_uCurrentColour = 0xFF8800FF;
    }
    i = 0;
    for (; i < 2 && !bNeedsReTesting; i = i + 1) {
        j = 0;
        for (; j < 2 && !bNeedsReTesting; j = j + 1) {
            xCoverTestBB.MinY = Sniper2_Actor_MoveTestsHandler::s_fCoverMinimumHeight / 3.0f - (float)i * Sniper2_Actor_MoveTestsHandler::s_fCoverMinimumHeight * 0.800000012f;
            xCoverTestBB.MaxY = Sniper2_Actor_MoveTestsHandler::s_fCoverMinimumHeight / 3.0f + Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric - (float)i * Sniper2_Actor_MoveTestsHandler::s_fCoverMinimumHeight * 0.800000012f;
            xCoverTestBB.MinX = (float)j * (Sniper2_Actor_MoveTestsHandler::s_fCoverMinimumWidth - Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric) + fMinX;
            xCoverTestBB.MaxX = fMinX + Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric + (float)j * (Sniper2_Actor_MoveTestsHandler::s_fCoverMinimumWidth - Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric);
            if (IsVolumeFree(xCoverTestBB, xCenterPosition, xMat, true, false, true)) {
                if (j == 0) {
                    xDirToUseWhenFailed = Asura_Vector_3(xMat.e11, xMat.e21, xMat.e31);
                } else {
                    xDirToUseWhenFailed = Asura_Vector_3(-xMat.e11, -xMat.e21, -xMat.e31);
                }
                xStartPosToUseWhenFailed.y = Sniper2_Actor_MoveTestsHandler::s_fCoverMinimumHeight / 3.0f + xCenterPosition.y + Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric;
                bNeedsReTesting = true;
            }
        }
    }
    if (bNeedsReTesting && bDoRetest) {
        fDistOffsetLow = DistanceToObject(xStartPosToUseWhenFailed, Sniper2_Actor_MoveTestsHandler::s_fCoverMinimumWidth + Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric, xDirToUseWhenFailed, 0.0f, false, NULL);
        if (fDistOffsetLow == fINVALID_MEASUREMENT) {
            fDistOffsetLow = 0.0f;
        }
        xStartPosToUseWhenFailed.y = xStartPosToUseWhenFailed.y - (Sniper2_Actor_MoveTestsHandler::s_fCoverMinimumHeight - Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric);
        fDistOffsetHigh = DistanceToObject(xStartPosToUseWhenFailed, Sniper2_Actor_MoveTestsHandler::s_fCoverMinimumWidth + Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric, xDirToUseWhenFailed, 0.0f, false, NULL);
        if (fDistOffsetHigh == fINVALID_MEASUREMENT) {
            fDistOffsetHigh = 0.0f;
        }
        fDistOffset = Asura_Maths::Max<float>(fDistOffsetHigh, fDistOffsetLow);
        xCenterPosition += xDirToUseWhenFailed * fDistOffset;
        return CoverSizeVerification(xCenterPosition, xCoverNormal, false);
    } else {
        if (bNeedsReTesting && !bDoRetest) {
            Sniper2_Actor_MoveTestsHandler::s_uCurrentColour = uCurrentColour;
            return false;
        } else {
            fDistOffset = 0.0f;
            Asura_Vector_3 xDir(xMat.e11, xMat.e21, xMat.e31);
            Asura_Vector_3 xDiff = m_xPosForTests - xCenterPosition + xDir * Sniper2_Actor_MoveTestsHandler::s_fCoverMinimumWidth / 2.0f;
            Asura_Vector_3 xDiff2 = m_xPosForTests - xCenterPosition - xDir * Sniper2_Actor_MoveTestsHandler::s_fCoverMinimumWidth / 2.0f;
            xDir = xDir.operator-();
            fDist = DistanceToObject(xCenterPosition - xDir * Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric + xCoverNormal * fCODE_METRIC_SAFETY * 2.0f, Sniper2_Actor_MoveTestsHandler::s_fCoverMinimumWidth / 2.0f, xDir, 0.0f, false, NULL);
            Sniper2_Actor_MoveTestsHandler::s_uCurrentColour = uCurrentColour;
            if (fDist != fINVALID_MEASUREMENT) {
                if (bDoRetest) {
                    fDistOffset = fDist - Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric;
                    xCenterPosition -= xDir * fDistOffset;
                    return CoverSizeVerification(xCenterPosition, xCoverNormal, false);
                }
            } else {
                return true;
            }
        }
    }
    return false;
}













































// match: 0x017372A0
// Sniper2_Actor_MoveTestsHandler::CoverFloorVerification
void Sniper2_Actor_MoveTestsHandler::CoverFloorVerification(Asura_Vector_3 &xTargetPosition, const Asura_Vector_3 &xCoverNormal)
{
    Asura_Bounding_Box xFloorTestBB;
    float fDisplacement;
    Asura_Matrix_3x3 xCoverOri;
    Asura_Maths::OrientationFromDirection(xCoverOri, xCoverNormal);
    xFloorTestBB.MinX = -Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric;
    xFloorTestBB.MaxX = Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric;
    xFloorTestBB.MaxZ = Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric;
    xFloorTestBB.MinZ = -Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric;
    xFloorTestBB.MinY = -Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric;
    xFloorTestBB.MaxY = Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric;
    if (IsVolumeFree(xFloorTestBB, xTargetPosition, xCoverOri, true, false, true)) {
        m_eCoverMoveType = SNIPER2_NONE;
        return;
    }
    Asura_OBB xOBB(Sniper2_Actor_MoveTestsHandler::s_xCoverPosture, Asura_AMatrix3x3(xCoverOri));
    Asura_AVector3 xStart(xTargetPosition);
    Asura_AVector3 xDisplacement(0.0f, Sniper2_Actor_MoveTestsHandler::s_fCoverMinimumHeight, 0.0f);
    Asura_Physics_MovementQuery xMoveQuery(xStart, xDisplacement, xOBB, Asura_Physics_MovementQuery::ASURA_PMQCP_SPHERESTACK, 4, true, false, false, false, true, false, 0xFFFFFFFF, 0xFFFFFFFF);
    xMoveQuery.SetHandleToIgnore(m_xOwnerPhysHandle);
    xMoveQuery.SetCollideWithStaticObjects(true);
    xMoveQuery.SetFlagsToIgnore(Sniper2_Actor_MoveTestsHandler::s_usBaseFlagsIgnore);
    xMoveQuery.SetAllowCollisionsWithRenderMesh(false);
    xMoveQuery.SetCollideWithEnvironment(true);
    Asura_Physics_MovementQuery_Results xMoveResults(xMoveQuery);
    fDisplacement = xMoveResults.GetAllowedDisplacement().Magnitude();
    if (fDisplacement != 0.0f) {
        if (fDisplacement != xDisplacement.Magnitude()) {
            xTargetPosition.y = fDisplacement - Sniper2_Actor_MoveTestsHandler::s_fCoverMinimumHeight / 2.0f + xTargetPosition.y;
        } else {
            m_eCoverMoveType = SNIPER2_NONE;
        }
    }
}










// match: 0x017376D0
// Sniper2_Actor_MoveTestsHandler::GetIncapacitatedPickupLeftOffsetVec
Asura_Vector_3 Sniper2_Actor_MoveTestsHandler::GetIncapacitatedPickupLeftOffsetVec()
{
    return Asura_Vector_3(Sniper2_Actor_MoveTestsHandler::s_fIncapacitatedPickupLeftOffsetX, 0.0f, Sniper2_Actor_MoveTestsHandler::s_fIncapacitatedPickupLeftOffsetZ);
}
// match: 0x01737740
// Sniper2_Actor_MoveTestsHandler::GetIncapacitatedPickupRightOffsetVec
Asura_Vector_3 Sniper2_Actor_MoveTestsHandler::GetIncapacitatedPickupRightOffsetVec()
{
    return Asura_Vector_3(Sniper2_Actor_MoveTestsHandler::s_fIncapacitatedPickupRightOffsetX, 0.0f, Sniper2_Actor_MoveTestsHandler::s_fIncapacitatedPickupRightOffsetZ);
}
// match: 0x017377B0
// Sniper2_Actor_MoveTestsHandler::ShowTestVolume
void Sniper2_Actor_MoveTestsHandler::ShowTestVolume(const Asura_Bounding_Box &xBB, const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation)
{
    if (Sniper2_Settings::ShouldMoveTestsVolumesBeRendered()) {
        Asura_DebugLineRender::AddBoundingBox(xBB, xPosition, xOrientation, Sniper2_Actor_MoveTestsHandler::s_uCurrentColour);
    }
}


// match: 0x01737820
// Sniper2_Actor_MoveTestsHandler::ShowTestRay
void Sniper2_Actor_MoveTestsHandler::ShowTestRay(const Asura_Vector_3 &xPosition, const Asura_Vector_3 &xDirection)
{
    if (Sniper2_Settings::ShouldMoveTestsVolumesBeRendered()) {
        Asura_DebugLineRender::AddArrow(xPosition, xPosition + xDirection, Sniper2_Actor_MoveTestsHandler::s_uCurrentColour, 0.125f, 0.0f);
    }
}


// match: 0x017378C0
// Sniper2_Actor_MoveTestsHandler::SetBoxSizeFromBlueprint
bool Sniper2_Actor_MoveTestsHandler::SetBoxSizeFromBlueprint(Asura_Bounding_Box &xVolumeBox, unsigned int uBPHash)
{
    const Asura_Blueprint *pxBlue;
    static unsigned char ucIgnore;
    bool bSetupOK;
    pxBlue = Asura_Blueprint_System::GetBlueprintByHashID(0x43563E73, uBPHash);
    if (pxBlue != NULL) {
        xVolumeBox.MinX = pxBlue->GetParameterAsFloat(0x47E96FB3, 0.0f);
        xVolumeBox.MaxX = pxBlue->GetParameterAsFloat(0x47E96EC5, 0.0f);
        xVolumeBox.MinY = pxBlue->GetParameterAsFloat(0x47E9E412, 0.0f);
        xVolumeBox.MaxY = pxBlue->GetParameterAsFloat(0x47E9E324, 0.0f);
        xVolumeBox.MinZ = pxBlue->GetParameterAsFloat(0x47EA5871, 0.0f);
        xVolumeBox.MaxZ = pxBlue->GetParameterAsFloat(0x47EA5783, 0.0f);
        if (xVolumeBox.MinX == 0.0f) {
            if (xVolumeBox.MaxX != 0.0f) {
                if (xVolumeBox.MinY == 0.0f) {
                    if (xVolumeBox.MaxY != 0.0f) {
                        if (xVolumeBox.MinZ == 0.0f && xVolumeBox.MaxZ == 0.0f) {
                            ASURA_ASSERT(false, "Width and/or height and/or depth of volume test is Zero!!, test will fail");
                            return false;
                        }
                        AsuraAssert_CheckForInitialise();
                        if (ucIgnore != g_ucAssertIgnoreCounter) {
                            if (xVolumeBox.MaxX > xVolumeBox.MinX && xVolumeBox.MaxY > xVolumeBox.MinY) {
                                if (xVolumeBox.MaxZ <= xVolumeBox.MinZ) {
                                    bSetupOK = Asura_AssertfSetup("c:\\sourcecode\\asura_root\\project\\sniperv2\\game\\independent\\actor\\sniper2_actor_movetestshandler.cpp", 5768 + 20, "xVolumeBox.MinX < xVolumeBox.MaxX && xVolumeBox.MinY < xVolumeBox.MaxY && xVolumeBox.MinZ < xVolumeBox.MaxZ", &ucIgnore);
                                    if (bSetupOK) {
                                        if (Asura_AssertfFired("Volume Box %08X, has its dimensions incorrectly set up, this is likely to cause volume tests errors", uBPHash)) {
                                        }
                                    }
                                }
                                return true;
                                ASURA_ASSERT(false, "Could not load volume test params from blueprint, test will fail");
                            }
                        }
                    }
                }
            }
        }
    }
    return false;
}
// match: 0x01737C10
// Sniper2_Actor_MoveTestsHandler::IsMoveAnimationAvailable
bool Sniper2_Actor_MoveTestsHandler::IsMoveAnimationAvailable(Sniper2_Actor_MoveTestsHandler::SNIPER2_ACTOR_MOVE eMoveType, Sniper2_ClientEntity_Actor *pxActor, const Asura_Vector_3 &xCoverExit, unsigned int *puParamID)
{
    const Asura_Blueprint *pxBlueprint;
    const Sniper2_Actor_AnimStateData *pxAnimData;
    bool bMovingForwards;
    Sniper2_MovementSpeed eMovementSpeed;
    unsigned int uParamID;
    Asura_Matrix_3x3 xOri;
    bool bWasStandUp;
    bool bWasCrouching;
    bool bWasIncapacitated;
    bool bWasProne;
    if (pxActor != NULL) {
    } else {
    }
    pxAnimData = NULL;
    if (pxAnimData == NULL) {
        return false;
    }
    pxBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(0x29B7D08B, pxAnimData->GetMovesBPHashID());
    if (pxBlueprint == NULL) {
        return false;
    }
    if (eMoveType != SNIPER2_TO_PRONE && eMoveType != SNIPER2_TO_STAND && eMoveType != SNIPER2_TO_CROUCH) {
        if (eMoveType == SNIPER2_TO_INCAPACITATED) {
            eMovementSpeed = pxActor->GetMovementSpeed();
            Asura_Vector_3 xFacing(xOri.e13, 0.0f, xOri.e33);
            Asura_Vector_3 xVel;
            bMovingForwards = false;
            bMovingForwards = false;
            uParamID = 0u;
            if (eMoveType == SNIPER2_TO_PRONE) {
                if (pxActor->IsProned()) {
                } else {
                }
                bWasCrouching = pxActor->IsCrouching();
                if (pxActor->IsProned()) {
                } else {
                }
                bWasStandUp = pxActor->IsStandUp();
                if (pxActor->IsProned()) {
                } else {
                }
                bWasIncapacitated = pxActor->IsIncapacitated();
                if (bWasIncapacitated) {
                    uParamID = 0x83A40F3;
                } else {
                    if (bWasCrouching) {
                        if (eMovementSpeed == SNIPER2_MOVESPEED_MEDIUM) {
                        } else {
                            uParamID = 0x772AE7C1;
                        }
                    } else {
                        if (bWasStandUp) {
                            if (eMovementSpeed != SNIPER2_MOVESPEED_BEGIN) {
                                if (!bMovingForwards) {
                                    uParamID = 0x209AEBDD;
                                } else {
                                }
                            } else {
                                uParamID = 0x209AEBDD;
                            }
                        }
                    }
                }
            } else {
                if (eMoveType == SNIPER2_TO_STAND) {
                    if (pxActor->IsStandUp()) {
                    } else {
                    }
                    bWasCrouching = pxActor->IsCrouching();
                    if (pxActor->IsStandUp()) {
                    } else {
                    }
                    bWasProne = pxActor->IsProned();
                    if (bWasProne) {
                        if (eMovementSpeed == SNIPER2_MOVESPEED_MEDIUM) {
                        } else {
                            uParamID = 0x995C50B9;
                        }
                    } else {
                        if (bWasCrouching) {
                            if (eMovementSpeed == SNIPER2_MOVESPEED_MEDIUM) {
                            } else {
                                uParamID = 0xCC8ACC4F;
                            }
                        }
                    }
                } else {
                    if (eMoveType == SNIPER2_TO_INCAPACITATED) {
                        if (pxActor->IsIncapacitated()) {
                        } else {
                        }
                        bWasCrouching = pxActor->IsCrouching();
                        if (pxActor->IsIncapacitated()) {
                        } else {
                        }
                        bWasProne = pxActor->IsProned();
                        if (bWasCrouching) {
                            uParamID = 0x54A31EF9;
                        } else {
                        }
                    } else {
                        if (eMoveType == SNIPER2_TO_CROUCH) {
                            if (pxActor->IsCrouching()) {
                            } else {
                            }
                            bWasStandUp = pxActor->IsStandUp();
                            if (pxActor->IsCrouching()) {
                            } else {
                            }
                            bWasProne = pxActor->IsProned();
                            if (pxActor->IsCrouching()) {
                            } else {
                            }
                            bWasIncapacitated = pxActor->IsIncapacitated();
                            if (bWasIncapacitated) {
                                uParamID = 0xEC0625AF;
                            } else {
                                if (bWasProne) {
                                    if (eMovementSpeed == SNIPER2_MOVESPEED_MEDIUM) {
                                    } else {
                                        uParamID = 0x28896177;
                                    }
                                } else {
                                    if (bWasStandUp) {
                                        if (eMovementSpeed != SNIPER2_MOVESPEED_BEGIN) {
                                        } else {
                                            uParamID = 0xDFBAD805;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            if (puParamID != NULL) {
                *puParamID = uParamID;
            }
            return pxBlueprint->GetParameterAsHash(uParamID, 0u) != 0;
        }
        if (eMoveType == SNIPER2_EXIT_COVER) {
            uParamID = 0u;
            if (pxActor->IsEmergedFromCover()) {
                if (!pxActor->IsCrouching()) {
                    uParamID = 0xCC8ACC4F;
                }
            } else {
                if (!pxActor->GetMovementSpeed()) {
                }
                uParamID = 0x5656A6FB;
                uParamID = 0x31A89E51;
            }
            return pxBlueprint->GetParameterAsHash(uParamID, 0u) != 0;
        }
    }
    return true;
}

// pdbx: globals the PDB places in Sniper2_Actor_MoveTestsHandler.obj (their lines are not recorded):
//   0x01A08488  const float fSNIPER2_INPUT_DEADZONE;
//   0x01A0848C  const float fSNIPER2_INPUT_MEDIUM_MOVEMENT_SPEED_THRESHOLD;
//   0x01A08490  const unsigned int uASURA_MAX_NUM_CONTAINER_INPUTS;
//   0x01A08494  const float fASURA_PFX_PHYSICS_FRAMERATE;
//   0x01A08498  const float fINVALID_MEASUREMENT;
//   0x01A0849C  const float fTRIPE_MINE_LOOKAHEAD;
//   0x01A084A0  const float fARM_RAISED_ADDON;
//   0x01A084A4  const float fCODE_METRIC_SAFETY;
//   0x01A084A8  const float fMQ_BS_RADIUS;
//   0x01A084AC  const float LargeFloat;
//   0x01A084B0  const float Pi;
//   0x01A084B4  const float fSQRT_2;
//   0x01A397D8  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_ANGLE_INITIAL;
//   0x01A397DC  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_ANGLE_FINAL;
//   0x01A397E0  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_OFFSET_INITIAL;
//   0x01A397E4  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_OFFSET_FINAL;
//   0x01A397E8  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_FOV_INITIAL;
//   0x01A397EC  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_FOV_FINAL;
//   0x01A397F0  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_LOOKATBULLET;
//   0x01A397F4  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_TRACKBULLET;
//   0x01A397F8  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_TIMESCALE_PREHIT;
//   0x01A397FC  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_TIMESCALE_INTERNAL;
//   0x01A39800  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_TIMESCALE_POSTEXIT;
//   0x01A39804  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_DURATION;
//   0x01A39808  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_IMPACTTIME;
//   0x01A3980C  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_EXITTIME;
//   0x01A39810  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_INHERIT_CAMERA;
//   0x01A39814  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_INHERIT_TIMESCALE;
//   0x01A39818  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_INHERIT_DURATION;
//   0x01A3981C  const char *szSNIPER2_BP_PARAMEXT_BCSEQUENCE_MAXSCORE;
//   0x01A39820  const char *szSNIPER2_BP_PARAMEXT_BCSEQUENCE_MINSCORE;
//   0x01A39824  const char *szSNIPER2_BP_PARAMEXT_BCSEQUENCE_WEIGHT;
//   0x01A39828  float dbg_fOverLoadTimeout;
//   0x01A3982C  bool Sniper2_Actor_MoveTestsHandler::s_bContextMovePrompted;
//   0x01A39830  float Sniper2_Actor_MoveTestsHandler::s_fObjectDetectionBoxesGap;
//   0x01A39834  float Sniper2_Actor_MoveTestsHandler::s_fObjectDetectionBoxesWidth;
//   0x01A39838  float Sniper2_Actor_MoveTestsHandler::s_fObjectDetectionBoxesDepth;
//   0x01A3983C  float Sniper2_Actor_MoveTestsHandler::s_fLookAheadDistance;
//   0x01A39840  float Sniper2_Actor_MoveTestsHandler::s_fClimbHeight;
//   0x01A39844  float Sniper2_Actor_MoveTestsHandler::s_fBigClimbHeight;
//   0x01A39848  float Sniper2_Actor_MoveTestsHandler::s_fMantleVaultHeight;
//   0x01A3984C  float Sniper2_Actor_MoveTestsHandler::s_fMinVaultThickness;
//   0x01A39850  float Sniper2_Actor_MoveTestsHandler::s_fMaxVaultThickness;
//   0x01A39854  float Sniper2_Actor_MoveTestsHandler::s_fMaxAtWindowThickness;
//   0x01A39858  float Sniper2_Actor_MoveTestsHandler::s_fAtWindowRightOffset;
//   0x01A3985C  float Sniper2_Actor_MoveTestsHandler::s_fMinMantleDepth;
//   0x01A39860  float Sniper2_Actor_MoveTestsHandler::s_fMinMantleWidth;
//   0x01A39864  float Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric;
//   0x01A39868  float Sniper2_Actor_MoveTestsHandler::s_fCoverDetectionDistanceFront;
//   0x01A3986C  float Sniper2_Actor_MoveTestsHandler::s_fCoverDetectionDistanceBack;
//   0x01A39870  float Sniper2_Actor_MoveTestsHandler::s_fCoverDirectionalExitHoldTimer;
//   0x01A39874  float Sniper2_Actor_MoveTestsHandler::s_fCoverExitDistance;
//   0x01A39878  float Sniper2_Actor_MoveTestsHandler::s_fCoverFaceSideOffset;
//   0x01A3987C  float Sniper2_Actor_MoveTestsHandler::s_fDistanceToCover;
//   0x01A39880  float Sniper2_Actor_MoveTestsHandler::s_fEmergeTopOffset;
//   0x01A39884  float Sniper2_Actor_MoveTestsHandler::s_fEmergeRightOffset;
//   0x01A39888  float Sniper2_Actor_MoveTestsHandler::s_fEmergeLeftOffset;
//   0x01A3988C  float Sniper2_Actor_MoveTestsHandler::s_fCoverMinimumHeight;
//   0x01A39890  float Sniper2_Actor_MoveTestsHandler::s_fCoverMinimumWidth;
//   0x01A39894  float Sniper2_Actor_MoveTestsHandler::s_fSprintLookDistance;
//   0x01A39898  float Sniper2_Actor_MoveTestsHandler::s_fDoorFrameSize;
//   0x01A3989C  float Sniper2_Actor_MoveTestsHandler::s_fTripMineHookHeight;
//   0x01A398A0  float Sniper2_Actor_MoveTestsHandler::s_fTripMineWidth;
//   0x01A398A4  float Sniper2_Actor_MoveTestsHandler::s_fNoRetestAngleLimit;
//   0x01A398A8  float Sniper2_Actor_MoveTestsHandler::s_fStandingHeight;
//   0x01A398AC  float Sniper2_Actor_MoveTestsHandler::s_fCrouchHeight;
//   0x01A398B0  float Sniper2_Actor_MoveTestsHandler::s_fProneHeightCheck;
//   0x01A398B4  float Sniper2_Actor_MoveTestsHandler::s_fStealthKillMaxDistance;
//   0x01A398B8  float Sniper2_Actor_MoveTestsHandler::s_fDiveToProneCheckDistance;
//   0x01A398BC  float Sniper2_Actor_MoveTestsHandler::s_fProneElbowOffset;
//   0x01A398C0  float Sniper2_Actor_MoveTestsHandler::s_fProneAnkleOffset;
//   0x01A398C4  int Sniper2_Actor_MoveTestsHandler::s_iCoverTestNumSteps;
//   0x01A398C8  float Sniper2_Actor_MoveTestsHandler::s_fTurretMaxDistance;
//   0x01A398CC  unsigned int Sniper2_Actor_MoveTestsHandler::s_uCurrentColour;
//   0x01A398D0  unsigned short Sniper2_Actor_MoveTestsHandler::s_usBaseFlagsIgnore;
//   0x01A398D8  unsigned int Sniper2_Actor_MoveTestsHandler::s_uMoveColours[34];
//   0x01A39960  float dbg_fPickupDeadBodyDistance;
//   0x01A39964  float dbg_fDeadBodyCosAngle;
//   0x01A39968  float dbg_fRagdollMaxDistanceToFloor;
//   0x01A3996C  float dvs_fSniper2_ForwardMovementThreshold;
//   0x01A39970  float dvs_fSniper2_MinDeflectionDPForThreshold;
//   0x01A39974  float dvs_fSniper2_DeflectedMovementThreshold;
//   0x01A39978  float dvs_fSniper2_MinSprintDeflectionDP;
//   0x01A3997C  float dvs_fSniper2_MaxDeflectionDP;
//   0x01A39980  float dvs_fSniper2_MaxDeflectionDPSlow;
//   0x01A39984  float dvs_fTurretTestOffset;
//   0x01A39988  float dbg_fHorizontalDeadzone;
//   0x01A3998C  float dbg_fUseFormerCoverPosLimit;
//   0x01A39990  float dbg_fEmergeRightBackwards;
//   0x01A39994  float dbg_fEmergeLeftBackwards;
//   0x01A39998  float dbg_fTrapPlacementMaxAllowedVerticalDisplacement;
//   0x01A3999C  float dbg_fProneHeight;
//   0x01A399A0  float fDistToIncrementIterations;
//   0x01A399A4  float dbg_fProneTestwidth;
//   0x01A399A8  int dbg_iLengthIterations;
//   0x01A399AC  int dbg_iSideIterations;
//   0x01A399B0  float dbg_fDropSprintThreshold;
//   0x01A399B4  float dbg_fResuscitateDistance_FloorPlane;
//   0x01A399B8  float dbg_fResuscitateDistance_Height;
//   0x01A399BC  float dbg_fResuscitateCosAngle;
//   0x01A399C0  float dbg_fResuscitateLOSTestYOffset_Owner;
//   0x01A399C4  float dbg_fResuscitateLOSTestYOffset_Buddy;
//   0x01A399C8  float dbg_fPickUpBodyFallbackMaxDistanceSquared;
//   0x01A399CC  float dbg_fChairHeight;
//   0x01E67E60  Asura_Bounding_Box Sniper2_Actor_MoveTestsHandler::s_xCoverPosture;
//   0x01E67E78  bool Sniper2_Actor_MoveTestsHandler::s_bContextParamInitialised;
//   0x01E67E79  bool dvs_bStealthKillUpperBodyTest;
//   0x01E67E7C  unsigned int Sniper2_Actor_MoveTestsHandler::s_uIncapacitatedPickupLeftBlueprint;
//   0x01E67E80  unsigned int Sniper2_Actor_MoveTestsHandler::s_uIncapacitatedPickupRightBlueprint;
//   0x01E67E84  float Sniper2_Actor_MoveTestsHandler::s_fIncapacitatedPickupLeftOffsetX;
//   0x01E67E88  float Sniper2_Actor_MoveTestsHandler::s_fIncapacitatedPickupLeftOffsetZ;
//   0x01E67E8C  float Sniper2_Actor_MoveTestsHandler::s_fIncapacitatedPickupRightOffsetX;
//   0x01E67E90  float Sniper2_Actor_MoveTestsHandler::s_fIncapacitatedPickupRightOffsetZ;
//   0x01E67E9C  unsigned char ucIgnore;
//   0x01E67E9D  unsigned char ucIgnore;
//   0x01E67EA0  const float Asura_Maths::Deg90;
//   0x01E67EA4  const float fONE_OVER_SQRT_2;
//   0x01E67EA8  const float fSNIPER2_KNOWLEDGE_INVALID_TIMER;
//   0x01E67EAC  const float fASURA_PFX_PHYSICS_TIMESLICE;
//   0x01E67EB4  const float Asura_Maths::Deg180;
//   0x01E67ED0  const float DegToRadConstant;
//   0x01E67F34  const float Asura_Maths::Deg360;

// pdbx: functions the PDB places in Sniper2_Actor_MoveTestsHandler.obj whose lines are in other files (or that have none):
//   0x018F33F0  `dynamic initializer for 'Asura_AStarSearch<Sniper2_ServerEntity_TacticalNode,Sniper2_TacticalAStar_GenerateNodeHash>::s_xAStarNodeMempool''  c:\sourcecode\asura_root\asura\independent\collections\asura_pair.h:82
//   0x01738830  Asura_Hashed_List<Sniper2_ClientEntity_PhysicsObject>::FindEntity  c:\sourcecode\asura_root\asura\independent\core\asura_hashedlist.h:222
//   0x01738D80  Asura_Hashed_List<Sniper2_ClientEntity_Turret>::FlushDeletedNodes  c:\sourcecode\asura_root\asura\independent\core\asura_hashedlist.h:235
//   0x01738BF0  Asura_Hashed_List<Sniper2_ClientEntity_Turret>::StartIteration  c:\sourcecode\asura_root\asura\independent\core\asura_hashedlist.h:273
//   0x01738C40  Asura_Hashed_List<Sniper2_ClientEntity_Turret>::FinishIteration  c:\sourcecode\asura_root\asura\independent\core\asura_hashedlist.h:278
//   0x01738890  Asura_Hashed_List_It<Sniper2_ClientEntity_Turret>::Asura_Hashed_List_It<Sniper2_ClientEntity_Turret>  c:\sourcecode\asura_root\asura\independent\core\asura_hashedlist.h:310
//   0x01738960  Asura_Hashed_List_It<Sniper2_ClientEntity_Turret>::~Asura_Hashed_List_It<Sniper2_ClientEntity_Turret>  c:\sourcecode\asura_root\asura\independent\core\asura_hashedlist.h:332
//   0x017389C0  Asura_Hashed_List_It<Sniper2_ClientEntity_Turret>::GetCurrent  c:\sourcecode\asura_root\asura\independent\core\asura_hashedlist.h:338
//   0x01738A70  Asura_Hashed_List_It<Sniper2_ClientEntity_Turret>::Next  c:\sourcecode\asura_root\asura\independent\core\asura_hashedlist.h:347
//   0x01738BA0  Asura_Hashed_List_It<Sniper2_ClientEntity_Turret>::Done  c:\sourcecode\asura_root\asura\independent\core\asura_hashedlist.h:370
//   0x01738D10  Asura_Hashed_List_It<Sniper2_ClientEntity_Turret>::Restart  c:\sourcecode\asura_root\asura\independent\core\asura_hashedlist.h:374
//   0x018F2A40  Asura_Maths::`dynamic initializer for 'Asura_Maths::Deg90''  c:\sourcecode\asura_root\asura\independent\core\asura_maths.h:162
//   0x018F2A90  Asura_Maths::`dynamic initializer for 'Asura_Maths::Deg180''  c:\sourcecode\asura_root\asura\independent\core\asura_maths.h:163
//   0x018F2AE0  Asura_Maths::`dynamic initializer for 'Asura_Maths::Deg360''  c:\sourcecode\asura_root\asura\independent\core\asura_maths.h:165
//   0x018F2B30  Asura_Maths::`dynamic initializer for 'DegToRadConstant''  c:\sourcecode\asura_root\asura\independent\core\asura_maths.h:167
//   0x0172F890  Asura_Physics_MovementQuery::SetCollisionProxy  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_movementquery.h:74
//   0x0172E6A0  Asura_Physics_MovementQuery::SetIgnoreInitialOverlapIfMovingAway  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_movementquery.h:96
//   0x01721620  Asura_Physics_MovementQuery_Results::GetLastCollisonFaceFlags  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_movementquery.h:182
//   0x018F2C20  `dynamic initializer for 'fASURA_PFX_PHYSICS_TIMESLICE''  c:\sourcecode\asura_root\asura\independent\specialfx\pfx\asura_pfx_enums.h:74
//   0x01721770  _mm_asura_hadd3_ps  c:\sourcecode\asura_root\asura\pc\core\asura_pc_vectormaths.h:74
//   0x01721870  _mm_asura_zero_ps  c:\sourcecode\asura_root\asura\pc\core\asura_pc_vectormaths.h:92
//   0x01721660  _mm_asura_loadu3_ps  c:\sourcecode\asura_root\asura\pc\core\asura_pc_vectormaths.h:99
//   0x0171DE60  Asura_Maths::DegToRad  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:44
//   0x017288D0  Asura_Maths::Max<float>  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:57
//   0x01738F30  Asura_Maths::Max<int>  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:57
//   0x017270F0  Asura_Maths::Min<float>  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:63
//   0x01738EC0  Asura_Maths::Min<int>  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:63
//   0x0171DEA0  Asura_Maths::Abs  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:68
//   0x0172A010  Asura_Maths::Sine  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:189
//   0x0171F2D0  Asura_Maths::Cosine  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:194
//   0x01728870  Asura_Maths::ArcSine  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:204
//   0x01725950  Asura_Maths::ArcTangent  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:212
//   0x017259B0  Asura_Maths::SinCos  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:218
//   0x0171E610  Asura_Maths::Sqrt  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:249
//   0x018F2B80  `dynamic initializer for 'fONE_OVER_SQRT_2''  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:1347
//   0x018F2BD0  `dynamic initializer for 'fSNIPER2_KNOWLEDGE_INVALID_TIMER''  c:\sourcecode\asura_root\project\sniperv2\axon\knowledge\sniper2_knowledge.h:30
//   0x0171E6B0  Sniper2_Actor_InputHandler::GetUnmodifiedInput  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_inputhandler.h:188
//   0x01725A20  Sniper2_Actor_InputHandler::SetFireControlConsumed  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_inputhandler.h:194
//   0x0171E6F0  Sniper2_Actor_InputHandler::IsRunningAgainstWall  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_inputhandler.h:212
//   0x0171E740  Sniper2_Actor_InputHandler::GetInputSpeed  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_inputhandler.h:213
//   0x01725A80  Sniper2_Actor_InputHandler::GetRequestedAim  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_inputhandler.h:236
//   0x01728940  Sniper2_Animation_BodyRig::HasTurnLeft45Anim  c:\sourcecode\asura_root\project\sniperv2\game\independent\animation\sniper2_animation_bodyrig.h:162
//   0x01728990  Sniper2_Animation_BodyRig::HasTurnRight45Anim  c:\sourcecode\asura_root\project\sniperv2\game\independent\animation\sniper2_animation_bodyrig.h:163
//   0x017289E0  Sniper2_Animation_BodyRig::IsTurretAboutToSettle  c:\sourcecode\asura_root\project\sniperv2\game\independent\animation\sniper2_animation_bodyrig.h:168
//   0x01728A70  Sniper2_Animation_BodyRig::ResetTurnIdleTimer  c:\sourcecode\asura_root\project\sniperv2\game\independent\animation\sniper2_animation_bodyrig.h:169
//   0x01728AC0  Sniper2_Animation_BodyRig::GetStartTurn90Percentage  c:\sourcecode\asura_root\project\sniperv2\game\independent\animation\sniper2_animation_bodyrig.h:175
//   0x01728B00  Sniper2_Animation_BodyRig::GetStartTurn45Percentage  c:\sourcecode\asura_root\project\sniperv2\game\independent\animation\sniper2_animation_bodyrig.h:176
//   0x01728B40  Sniper2_Animation_BodyRig::GetStartTurretBigTurnPercentage  c:\sourcecode\asura_root\project\sniperv2\game\independent\animation\sniper2_animation_bodyrig.h:178
//   0x01728B80  Sniper2_Animation_BodyRig::GetStartTurretSmallTurnPercentage  c:\sourcecode\asura_root\project\sniperv2\game\independent\animation\sniper2_animation_bodyrig.h:179
//   0x01728BC0  Sniper2_Animation_BodyRig::GetStartTurretSettlePercentage  c:\sourcecode\asura_root\project\sniperv2\game\independent\animation\sniper2_animation_bodyrig.h:180
//   0x017218F0  Sniper2_ClientEntity_Container::IsIgnoredForMoves  c:\sourcecode\asura_root\project\sniperv2\game\independent\entity\container\sniper2_cliententity_container.h:43
//   0x01721930  Sniper2_ClientEntity_Container::IsIgnoredForCover  c:\sourcecode\asura_root\project\sniperv2\game\independent\entity\container\sniper2_cliententity_container.h:44
//   0x01720A40  Sniper2_ClientEntity_Actor::GetStealthKillTargetGuid  c:\sourcecode\asura_root\project\sniperv2\game\independent\entity\physicalobject\actor\sniper2_cliententity_actor.h:410
//   0x01725AC0  Sniper2_ClientEntity_Actor::IsBeginningEnterCover  c:\sourcecode\asura_root\project\sniperv2\game\independent\entity\physicalobject\actor\sniper2_cliententity_actor.h:435
//   0x01734170  Sniper2_ClientEntity_Actor::GetCurrentAITargetGuid  c:\sourcecode\asura_root\project\sniperv2\game\independent\entity\physicalobject\actor\sniper2_cliententity_actor.h:863
//   0x01720A80  Sniper2_Msg_MoveStart::SetTeleportWeaponOnStart  c:\sourcecode\asura_root\project\sniperv2\game\independent\entity\physicalobject\moves\sniper2_moves.h:1295
//   0x01720AD0  Sniper2_Msg_MoveStart::SetRevertPhysicsObject  c:\sourcecode\asura_root\project\sniperv2\game\independent\entity\physicalobject\moves\sniper2_moves.h:1296
//   0x01721970  Sniper2_ClientEntity_PhysicsObject::FindEntity  c:\sourcecode\asura_root\project\sniperv2\game\independent\entity\physicalobject\physicsobject\sniper2_cliententity_physicsobject.h:35
//   0x017219D0  Sniper2_ClientEntity_PhysicsObject::IsIgnoredForMoves  c:\sourcecode\asura_root\project\sniperv2\game\independent\entity\physicalobject\physicsobject\sniper2_cliententity_physicsobject.h:43
//   0x01721A10  Sniper2_ClientEntity_PhysicsObject::IsIgnoredForCover  c:\sourcecode\asura_root\project\sniperv2\game\independent\entity\physicalobject\physicsobject\sniper2_cliententity_physicsobject.h:46
//   0x01721A50  Sniper2_ClientEntity_PhysicsObject::IsIgnoredForProne  c:\sourcecode\asura_root\project\sniperv2\game\independent\entity\physicalobject\physicsobject\sniper2_cliententity_physicsobject.h:49
//   0x0172F8E0  Sniper2_ClientEntity_Turret::GetList  c:\sourcecode\asura_root\project\sniperv2\game\independent\entity\physicalobject\turret\sniper2_cliententity_turret.h:38
//   0x0171D1B0  Sniper2_Actor_MoveTestsHandler::`scalar deleting destructor'  (no line entries)
//   0x0171D220  Sniper2_Actor_MoveTestsHandler::CoverConvexCorner::CoverConvexCorner  (no line entries)
//   0x0172F920  Asura_Physics_MovementQuery_Results::operator=  (no line entries)
//   0x01910A70  `dynamic atexit destructor for 'Asura_AStarSearch<Sniper2_ServerEntity_TacticalNode,Sniper2_TacticalAStar_GenerateNodeHash>::s_xAStarNodeMempool''  (no line entries)
