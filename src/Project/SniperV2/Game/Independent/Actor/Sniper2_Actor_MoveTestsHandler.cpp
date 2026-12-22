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
#include "Actor/Vertebrates/Sniper2_Vertebrate_AnimationHandler.h"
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
#pragma warning(disable : 4700 4702)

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
static float dbg_fPickupDeadBodyDistance = 2.0f;
// data: 0x01A39964
static float dbg_fDeadBodyCosAngle = 0.5f;
// data: 0x01A39968
static float dbg_fRagdollMaxDistanceToFloor = 1.0f;

// data: 0x01A3996C
static float dvs_fSniper2_ForwardMovementThreshold = 0.01f;
// data: 0x01A39970
static float dvs_fSniper2_MinDeflectionDPForThreshold = 0.7f;
// data: 0x01A39974
static float dvs_fSniper2_DeflectedMovementThreshold = 0.0001f;
// data: 0x01A39978
static float dvs_fSniper2_MinSprintDeflectionDP = 0.7f;
// data: 0x01A3997C
static float dvs_fSniper2_MaxDeflectionDP = 0.1f;
// data: 0x01A39980
static float dvs_fSniper2_MaxDeflectionDPSlow = 0.7f;
// data: 0x01E67E79
static bool dvs_bStealthKillUpperBodyTest = false;
// data: 0x01A39984
static float dvs_fTurretTestOffset = 0.5f;
// data: 0x01A39990
static float dbg_fEmergeRightBackwards = 0.234f;
// data: 0x01A39994
static float dbg_fEmergeLeftBackwards = 0.534f;
// data: 0x01A39998
static float dbg_fTrapPlacementMaxAllowedVerticalDisplacement = 0.25f;
// data: 0x01A3999C
static float dbg_fProneHeight = -0.5f;
// data: 0x01A399A0
static float fDistToIncrementIterations = 0.4f;
// data: 0x01A399A4
static float dbg_fProneTestwidth = 0.3f;
// data: 0x01A399A8
static int dbg_iLengthIterations = 5;
// data: 0x01A399AC
static int dbg_iSideIterations = 2;
// match: 0x0171CD30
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
Sniper2_Actor_MoveTestsHandler::~Sniper2_Actor_MoveTestsHandler()
{
}
// match: 0x0171DF40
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
void Sniper2_Actor_MoveTestsHandler::UpdateActorData()
{

    Asura_Matrix_3x3 xOri;
    m_xOwner.GetCameraPosAndOri(m_xPosForTests, xOri);
    m_xLookDir = Asura_Vector_3(xOri.e13, 0.0f, xOri.e33);
    m_xLookDir.Normalise();
    xOri = m_xOwner.GetCurrentOrientation();
    m_xFacingDir = Asura_Vector_3(xOri.e13, 0.0f, xOri.e33);
    m_xFacingDir.Normalise();

    if (m_xOwner.GetInputHandler())
    {
        m_xMovingDir = Asura_Vector_3(m_xOwner.GetInputHandler()->GetUnmodifiedInput());
        m_xMovingDir = m_xMovingDir * xOri;
    }
    else
    {
        m_xOwner.GetCurrentVelocity(m_xMovingDir);
    }
    m_xMovingDir.y = 0.0f;
    m_xMovingDir.Normalise();

    m_bOwnerIsInCover = m_xOwner.IsInCover(false);
    m_bProne = m_xOwner.IsProned();
    m_bCrouched = m_xOwner.IsCrouching();
    m_bStandUp = m_xOwner.IsStandUp();

    m_xPosForTests = m_xOwner.GetCurrentPosition();
    if (m_xOwner.GetInputHandler() && m_xOwner.GetInputHandler()->IsRunningAgainstWall())
    {
        m_eMoveSpeedForTests = m_xOwner.GetInputHandler()->GetInputSpeed();
    }
    else
    {
        m_eMoveSpeedForTests = m_xOwner.GetMovementSpeed();
    }
}

// match: 0x0171E790
void Sniper2_Actor_MoveTestsHandler::Update() {
    if (m_xOwner.IsAIActor())
    {

        return;
    }

    bool bDoUpdate = true;
    bool bJustExitedCover = false;

    if (!m_bOwnerIsInCover)
    {
        bJustExitedCover = m_eCoverMoveType == SNIPER2_EXIT_COVER;
        m_eCoverMoveType = SNIPER2_NONE;
    }



    if (!s_bContextMovePrompted && m_xOwner.GetInputHandler() && m_xOwner.GetInputHandler()->GetControlMapValue(Sniper2_Actor_InputHandler::CONTEXT_MOVES) == 0.0f)
    {
        bDoUpdate = false;
    }



    if (((m_xOwner.GetInputHandler() && m_xOwner.GetInputHandler()->GetControlMapValue(Sniper2_Actor_InputHandler::ENTER_EXIT_COVER) != 0.0f) || bDoUpdate) && !bJustExitedCover && !m_xOwner.IsMounted() && !m_xOwner.IsPlayerOnGS2())
    {
        m_xDirForTests = m_xFacingDir;
        Asura_Maths::OrientationFromDirection(m_xOriForTests, m_xDirForTests);
        m_uExtraFlagsToIgnore = 16384;
        bool bUsingItem = m_xOwner.GetCurrentItem() && m_xOwner.GetCurrentItem()->IsUsing(false);



        if (!m_bOwnerIsInCover && !m_xOwner.IsCarryingBody() && !bUsingItem && !m_xOwner.IsAiming() && m_xOwner.GetActorCamera() && m_xOwner.GetActorCamera()->GetCurrentMode() == Sniper2_Actor_Camera::THIRD_PERSON_CAM && CanEnterCover())
        {


            if ((m_xOwner.GetInputHandler() && m_xOwner.GetInputHandler()->GetControlMapValue(Sniper2_Actor_InputHandler::ENTER_EXIT_COVER) != 0.0f) || m_xOwner.GetStanceCoverTransitionPending() == SNIPER2_PRONE)
            {
                m_eCoverMoveType = SNIPER2_ENTER_COVER;

                if (m_xOwner.IsProned())
                {
                    m_xOwner.SetStanceCoverTransitionPending(SNIPER2_PRONE);
                    m_xOwner.SetStance(SNIPER2_CROUCH, false);
                }
                else if (!m_xOwner.IsStanceTransitioning() || !m_xOwner.WasProne())
                {
                    m_xOwner.SetStanceCoverTransitionPending(SNIPER2_NUM_STANCES);
                    RequestMoveStart(true);
                    bDoUpdate = false;
                }
            }
        }
    }

    if (bDoUpdate && (m_xOwner.IsProned() || m_xOwner.GetStanceCoverTransitionPending() != SNIPER2_NUM_STANCES))
    {
        bDoUpdate = false;
    }


    m_eMoveType = SNIPER2_NONE;
    m_bCanSkipClimbUpTest = false;
    m_bCanSkipVaultMantleTest = false;
    m_bCanSkipGrabBodyTest = false;
    m_bCanSkipStealthKillTest = false;
    m_bCanSkipTurretTest = false;
    const Sniper2_InventoryWeapon_RangedWeapon *pxCurrentWeapon = m_xOwner.GetCurrentWeapon();


    if ((pxCurrentWeapon && !pxCurrentWeapon->IsIdling(true) && pxCurrentWeapon->GetCurrentUsageType() != 1) || m_xOwner.IsCarryingBody())
    {
        m_bCanSkipClimbUpTest = true;
        m_bCanSkipVaultMantleTest = true;
        m_bCanSkipGrabBodyTest = true;
        m_bCanSkipStealthKillTest = true;
        m_bCanSkipTurretTest = true;
    }
    m_bUseOtherVersionOfMove = false;


    m_xDirForTests = m_xMovingDir;
    Asura_Maths::OrientationFromDirection(m_xOriForTests, m_xDirForTests);

    m_uExtraFlagsToIgnore = 0;


    if (bDoUpdate && !m_xOwner.IsMounted() && m_xOwner.GetActorCamera() && m_xOwner.GetActorCamera()->GetCurrentMode() == Sniper2_Actor_Camera::THIRD_PERSON_CAM)
    {
        if (m_bOwnerIsInCover)
        {

            m_xDirForTests = -m_xFacingDir;
            Asura_Maths::OrientationFromDirection(m_xOriForTests, m_xDirForTests);

            m_bCanSkipStealthKillTest = true;
            m_bCanSkipTurretTest = true;
            DoAllChecks();
        }
        else if (m_xOwner.IsCarryingBody())
        {
            m_xDirForTests = m_xFacingDir;
            Asura_Maths::OrientationFromDirection(m_xOriForTests, m_xDirForTests);
            CheckDropBody();
        }
        else
        {
            DoAllChecks();


            if (m_eMoveType == SNIPER2_NONE)
            {
                Asura_Vector_3 xPreviousTestDir(m_xDirForTests);
                m_xDirForTests = m_xLookDir;
                Asura_Maths::OrientationFromDirection(m_xOriForTests, m_xDirForTests);


                if (m_xDirForTests * xPreviousTestDir < Asura_Maths::Cosine(s_fNoRetestAngleLimit))
                {
                    DoAllChecks();
                }



                if (m_eMoveType == SNIPER2_NONE && m_eMoveSpeedForTests == SNIPER2_MOVESPEED_IDLE)
                {
                    xPreviousTestDir = m_xDirForTests;
                    m_xDirForTests = m_xFacingDir;
                    Asura_Maths::OrientationFromDirection(m_xOriForTests, m_xDirForTests);



                    if (m_xDirForTests * xPreviousTestDir < Asura_Maths::Cosine(s_fNoRetestAngleLimit))
                    {
                        DoAllChecks();
                    }
                }
            }
        }
    }

    if (m_xOwner.GetInputHandler() && !m_xOwner.GetInputHandler()->GetInteractControlConsumed())
    {

        bool bInputConsumed = false;
        if (m_xOwner.GetInputHandler()->GetControlMapValue(Sniper2_Actor_InputHandler::CONTEXT_MOVES) != 0.0f)
        {
            if (m_eMoveType != SNIPER2_NONE && m_eMoveType != SNIPER2_GRAB_BODY && m_eMoveType != SNIPER2_DROP_BODY)
            {
                RequestMoveStart(false);
                bInputConsumed = true;
            }
            else if (m_xOwner.IsMounted())
            {
                DismountTurret();
                bInputConsumed = true;
            }
        }


        if (!bInputConsumed && m_xOwner.GetInputHandler()->GetControlMapValue(Sniper2_Actor_InputHandler::CARRY_CORPSE) != 0.0f)
        {
            if (m_eMoveType == SNIPER2_GRAB_BODY || m_eMoveType == SNIPER2_DROP_BODY)
            {
                RequestMoveStart(false);
                bInputConsumed = true;
            }
        }

        if (!bInputConsumed)
        {
            Sniper2_Actor_HUDHandler::SetActionPromptIndex(m_eMoveType, m_eCoverMoveType);
        }
    }
}
// match: 0x0171F330
bool Sniper2_Actor_MoveTestsHandler::IsAtWindow()
{
    s_uCurrentColour = 0xFFFFFFFF;
    float fDistToObj = fINVALID_MEASUREMENT;
    float fHeight = fINVALID_MEASUREMENT;
    const Asura_Vector_3 xBackup(m_xPosForTests);
    float fHeightDetection = s_fMantleVaultHeight - s_fAllowanceFromMetric;
    m_xDirForTests = m_xLookDir;
    Asura_Maths::OrientationFromDirection(m_xOriForTests, m_xFacingDir);
    m_xPosForTests += m_xOriForTests.GetColumn0() * s_fAtWindowRightOffset;
    m_uExtraFlagsToIgnore = 0;


    if (HasObjectAhead(fHeightDetection, s_fLookAheadDistance + s_fAtWindowRightOffset, false))
    {
        Asura_Vector_3 xObjectNormal(0.0f, 0.0f, 0.0f);


        fDistToObj = DistanceToObject(m_xPosForTests - Asura_Vector_3(0.0f, fHeightDetection, 0.0f), s_fLookAheadDistance + s_fObjectDetectionBoxesDepth, m_xDirForTests, 0.2f, false, &xObjectNormal);


        if (fDistToObj == fINVALID_MEASUREMENT)
        {

            m_xPosForTests = xBackup;
            return false;
        }



        fHeight = ObjectHeight(2.0f * s_fAllowanceFromMetric + s_fMantleVaultHeight, fHeightDetection, m_xPosForTests + m_xDirForTests * fDistToObj - xObjectNormal * s_fAllowanceFromMetric, false);

        Asura_Matrix_3x3 xMat;
        Asura_Maths::OrientationFromDirection(xMat, -xObjectNormal);
        Asura_Vector_3 xLeftDir(-xMat.e11, 0.0f, -xMat.e31);
        xLeftDir.Normalise();

        if (fHeight > 2.0f * s_fAllowanceFromMetric + s_fMantleVaultHeight)
        {
            m_xPosForTests = xBackup;
            return false;
        }


        Asura_Bounding_Box xWindowTestBB;
        if (!SetBoxSizeFromBlueprint(xWindowTestBB, 0x3653FA97))
        {
            if (!SetBoxSizeFromBlueprint(xWindowTestBB, 0x4FB5DF88))
            {
                m_xPosForTests = xBackup;
                return false;
            }
        }

        Asura_Vector_3 xBoxPos = m_xPosForTests + m_xDirForTests * fDistToObj - xObjectNormal * (s_fMaxAtWindowThickness + fCODE_METRIC_SAFETY);

        if (IsVolumeFree(xWindowTestBB, xBoxPos, xMat, true, true, true))
        {
            xWindowTestBB.MinX = -s_fAllowanceFromMetric;
            xWindowTestBB.MaxX = s_fAllowanceFromMetric;
            xWindowTestBB.MinY = -2.0f * s_fAllowanceFromMetric;
            xWindowTestBB.MaxY = 0.0f;
            xWindowTestBB.MinZ = -s_fAllowanceFromMetric;
            xWindowTestBB.MaxZ = s_fMaxAtWindowThickness + s_fAllowanceFromMetric;

            xBoxPos = m_xPosForTests + m_xDirForTests * fDistToObj;
            xBoxPos.y -= 2.0f * fCODE_METRIC_SAFETY + fHeight;

            if (!IsVolumeFree(xWindowTestBB, xBoxPos, xMat, true, true, true))
            {

                m_xPosForTests = xBackup;
                return false;
            }
            else
            {
                m_xPosForTests = xBackup;
                return true;
            }
        }
    }

    m_xPosForTests = xBackup;
    return false;
}
// match: 0x0171FA40
void Sniper2_Actor_MoveTestsHandler::DoAllChecks()
{
    if (m_xDirForTests.Magnitude() == 0.0f)
    {
        return;
    }

    if (m_eMoveType == SNIPER2_NONE && !m_bCanSkipTurretTest)
    {
        CheckTurret();
    }

    m_uExtraFlagsToIgnore = 0x400;
    if (m_eMoveType == SNIPER2_NONE && !m_bCanSkipVaultMantleTest)
    {
        CheckVaultAndMantle();
    }

    if (m_eMoveType == SNIPER2_NONE && !m_bCanSkipClimbUpTest)
    {
        CheckClimbUp(false);
    }

    if (m_eMoveType == SNIPER2_NONE && !m_bCanSkipClimbUpTest)
    {
        CheckClimbUp(true);
    }
    m_uExtraFlagsToIgnore = 0;

    if (m_eMoveType == SNIPER2_NONE && !m_bCanSkipGrabBodyTest)
    {
        CheckPickUpBody();
    }

    if (m_eMoveType == SNIPER2_NONE && !m_bCanSkipStealthKillTest)
    {
        CheckStealthKill();
    }
}


















// match: 0x0171FBC0
void Sniper2_Actor_MoveTestsHandler::SendStartMoveRequest()
{
    Asura_Message *pxMessage = Asura_Network::CreateMessage(186, sizeof(Sniper2_Msg_MoveStart), 0, NULL);
    if (pxMessage)
    {
        Sniper2_Msg_MoveStart *pxData = (Sniper2_Msg_MoveStart *)pxMessage->GetData();


        pxData->Clear();
        pxData->SetTargetPosition(m_xMovePosition);
        pxData->SetTargetBaseDirection(m_xMoveDirection);
        pxData->SetTargetSecondaryDirection(m_xDirForTests);


        switch (m_eMoveType)
        {
        case SNIPER2_VAULT:
            {
                pxData->SetMoveID(Sniper2_Move_Vault::GetStaticHash());
                if (m_bOwnerIsInCover)
                {
                    pxData->SetMoveBPHashID(0x679A7B6A);
                }
                else if (m_bStandUp && m_eMoveSpeedForTests == SNIPER2_MOVESPEED_MEDIUM)
                {
                    pxData->SetMoveBPHashID(0x9FF132FE);
                }
                else
                {
                    pxData->SetMoveBPHashID(0x9E788B94);
                }

                if (m_bUseOtherVersionOfMove)
                {

                    pxData->SetAnimParamHashID(0xC7ADDD7C);
                    if (!m_bOwnerIsInCover && (!m_bStandUp || m_eMoveSpeedForTests != SNIPER2_MOVESPEED_MEDIUM))
                    {
                        pxData->SetAnimParamHashID(0xDFF8F904);
                    }
                }
                else
                {
                    pxData->SetAnimParamHashID(0x49A25A81);
                    if (!m_bOwnerIsInCover && (!m_bStandUp || m_eMoveSpeedForTests != SNIPER2_MOVESPEED_MEDIUM))
                    {
                        pxData->SetAnimParamHashID(0xCCD2D71F);
                    }
                }
                break;
            }

        case SNIPER2_MANTLEON:
            {
                pxData->SetMoveID(Sniper2_Move_MantleOn::GetStaticHash());
                pxData->SetAnimParamHashID(0xBF86F17D);
                if (m_bOwnerIsInCover)
                {
                    pxData->SetMoveBPHashID(0x317411CB);
                }
                else if (m_bStandUp && m_eMoveSpeedForTests == SNIPER2_MOVESPEED_MEDIUM)
                {
                    pxData->SetMoveBPHashID(0x8A4EED9F);
                    pxData->SetAnimParamHashID(0xE7D31E5E);
                }
                else
                {
                    pxData->SetMoveBPHashID(0x0FD1C153);
                }
                break;
            }

        case SNIPER2_CLIMB_UP:
            {
                pxData->SetTeleportWeaponOnStart(true);
                pxData->SetMoveID(Sniper2_Move_ClimbUp::GetStaticHash());
                pxData->SetAnimParamHashID(0xD34B9D5B);
                if (m_bOwnerIsInCover)
                {
                    pxData->SetMoveBPHashID(0x9644E1AD);
                }
                else if (m_bStandUp && m_eMoveSpeedForTests == SNIPER2_MOVESPEED_MEDIUM)
                {
                    pxData->SetMoveBPHashID(0x9B764E01);
                    pxData->SetAnimParamHashID(0x8A45D05A);
                }
                else
                {
                    pxData->SetMoveBPHashID(0x451AEDB1);
                }
                break;
            }

        case SNIPER2_BIG_CLIMB:
            {
                pxData->SetTeleportWeaponOnStart(true);
                pxData->SetMoveID(Sniper2_Move_ClimbUp::GetStaticHash());
                pxData->SetAnimParamHashID(0x3154DA5B);
                if (m_bOwnerIsInCover)
                {
                    pxData->SetMoveBPHashID(0xF96344AD);
                }
                else if (m_bStandUp && m_eMoveSpeedForTests == SNIPER2_MOVESPEED_MEDIUM)
                {
                    pxData->SetMoveBPHashID(0xE8D17101);
                    pxData->SetAnimParamHashID(0x774952FC);
                }
                else
                {
                    pxData->SetMoveBPHashID(0x45C8EAB1);
                }
                break;
            }

        case SNIPER2_RESUSCITATE:
            {
                pxData->SetMoveID(Sniper2_Move_ResuscitationStart::GetStaticHash());
                pxData->SetAnimParamHashID(0x2A6DE81B);
                break;
            }

        case SNIPER2_SEARCH_CORPSE:
            {
                pxData->SetMoveID(Sniper2_Move_SearchCorpse::GetStaticHash());
                pxData->SetAnimParamHashID(0x22330324);
                break;
            }

        case SNIPER2_USE_CRATE:
            {
                pxData->SetMoveID(Sniper2_Move_UseCrate::GetStaticHash());
                pxData->SetAnimParamHashID(0xEF57FA9C);
                break;
            }

        case SNIPER2_MOUNT:
            {
                if (!m_xOwner.IsStandUp())
                {
                    m_xOwner.SetStance(SNIPER2_STAND, true);
                }
                pxData->SetMoveID(Sniper2_Move_Mount::GetStaticHash());
                pxData->SetAnimParamHashID(0x892B4CE9);
                pxData->SetTargetGuidForMove(m_xOwner.GetTargetTurretGuid());
                break;
            }

        case SNIPER2_DISMOUNT:
            {
                pxData->SetMoveID(Sniper2_Move_Dismount::GetStaticHash());
                pxData->SetAnimParamHashID(0x9E22DD7B);
                break;
            }

        case SNIPER2_GRAB_BODY:
            {
                pxData->SetTargetGuidForMove(m_xOwner.GetCarryingBodyGuid());
                pxData->SetMoveID(Sniper2_Move_GrabBody::GetStaticHash());
                pxData->SetMoveBPHashID(m_uMoveBlueprint);




                Sniper2_Msg_MoveStart xCopyData;
                Asura_Mem::Copy(&xCopyData, pxData, sizeof(Sniper2_Msg_MoveStart));

                pxMessage->SetFromGuid(m_xOwner.GetGuid());
                pxMessage->SetToGuid(m_xOwner.GetGuid());
                m_xOwner.HandleMessage(pxMessage);
                Asura_Network::DestroyMessage(pxMessage);

                pxMessage = Asura_Network::CreateMessage(32899, sizeof(Sniper2_Msg_MoveStart), 0, &xCopyData);
                pxMessage->SetFromGuid(m_xOwner.GetGuid());
                pxMessage->SetToGuid(m_xOwner.GetGuid());
                pxMessage->UseGuaranteedDelivery();
                Asura_Network::Send(pxMessage, true, true);

                return;
            }

        case SNIPER2_DROP_BODY:
            {
                pxData->SetTargetGuidForMove(m_xOwner.GetCarryingBodyGuid());
                pxData->SetMoveID(Sniper2_Move_DropBody::GetStaticHash());
                if (m_bUseOtherVersionOfMove)
                {
                    pxData->SetAnimParamHashID(0x38E5BA12);
                }
                else
                {
                    pxData->SetAnimParamHashID(0x8E398EB5);
                }

                pxMessage->UseGuaranteedDelivery();
                break;
            }

        case SNIPER2_STEALTH_KILL:
            {
                pxData->SetTargetGuidForMove(m_xOwner.GetStealthKillTargetGuid());
                pxData->SetMoveID(Sniper2_Move_StealthKill::GetStaticHash());

                if (m_bUseOtherVersionOfMove)
                {
                    pxData->SetAnimParamHashID(0x81CA4C69);
                    pxData->SetMoveBPHashID(0x9B4A7182);
                }
                else
                {
                    pxData->SetMoveBPHashID(0x9356C105);
                    pxData->SetAnimParamHashID(0x5DBB8516);
                }


                pxMessage->UseGuaranteedDelivery();
                break;
            }

        case SNIPER2_TO_PRONE:
            {
                if (m_bForceNormalStandToProne)
                {
                    if (m_xOwner.WasCrouching())
                    {
                        pxData->SetAnimParamHashID(0x772AE7C1);
                    }
                    else
                    {
                        pxData->SetAnimParamHashID(0x209AEBDD);
                    }
                }
                else
                {
                    pxData->SetAnimParamHashID(0);
                }

                pxData->SetMoveID(Sniper2_Move_ToProne::GetStaticHash());
                break;
            }

        case SNIPER2_TO_STAND:
            {
                pxData->SetMoveID(Sniper2_Move_ToStand::GetStaticHash());
                break;
            }

        case SNIPER2_TO_CROUCH:
            {
                pxData->SetMoveID(Sniper2_Move_ToCrouch::GetStaticHash());
                break;
            }

        case SNIPER2_TO_INCAPACITATED:
            {
                pxData->SetRevertPhysicsObject(m_bForceNormalCollisionObject);
                pxData->SetMoveID(Sniper2_Move_ToIncapacitated::GetStaticHash());
                break;
            }

        case SNIPER2_ENTER_COVER:
            {
                if (m_xOwner.GetStanceCoverTransitionPending() == SNIPER2_PRONE)
                {
                    pxData->SetMoveID(Sniper2_Move_ToCrouch::GetStaticHash());
                }
                else
                {
                    pxData->SetMoveID(Sniper2_Move_EnterCover::GetStaticHash());
                }
                break;
            }

        case SNIPER2_EXIT_COVER:
            {
                pxData->SetMoveID(Sniper2_Move_ExitCover::GetStaticHash());
                if (m_xOwner.GetStanceCoverTransitionPending() == SNIPER2_NUM_STANCES)
                {
                    if (m_bAtEndOfCover && m_bIsSideEmergePossible && m_fExitCoverHoldTimer == 0.0f)
                    {
                        pxData->SetAnimParamHashID(0x92E9FC98);
                        if (m_xOwner.IsFacingLeftInCover())
                        {
                            pxData->SetAnimParamHashID(0x566E1C85);
                        }
                    }
                    else if (!HasSpaceToExitCover())
                    {
                        pxData->SetAnimParamHashID(0xFC836EEA);
                    }
                }


                m_xOwner.SetCoverState(SNIPER2_COVER_NONE);
                break;
            }

        case SNIPER2_COVER_CORNERING:
            {
                pxData->SetMoveID(Sniper2_Move_Cover_CornerTurn::GetStaticHash());
                break;
            }

        case SNIPER2_COVER_EMERGE:
            {
                pxData->SetMoveID(Sniper2_Move_CoverEmerge::GetStaticHash());
                if (m_bAtEndOfCover)
                {
                    if (!m_bIsSideEmergePossible)
                    {
                        pxData->SetTargetSecondaryDirection(Asura_Vector_3(0.0f, 0.0f, 1.0f));
                    }
                    else
                    {
                        pxData->SetTargetSecondaryDirection(Asura_Vector_3(1.0f, 0.0f, 0.0f));
                    }
                }
                break;
            }


        case SNIPER2_COVER_RETURN:
            {
                pxData->SetMoveID(Sniper2_Move_EnterCover::GetStaticHash());
                break;
            }

        case SNIPER2_COVER_END:
            {
                pxData->SetMoveID(Sniper2_Move_Cover_StopAtEnd::GetStaticHash());
                break;
            }

        case SNIPER2_PRONE_TURN:
            {
                pxData->SetMoveID(Sniper2_Move_Prone_EdgeTurn::GetStaticHash());
                pxData->SetTargetSecondaryDirection(m_xFacingDir);
                break;
            }

        default:
            {
                ASURA_ASSERT(false, "Requested start of unknown move");
                Asura_Network::DestroyMessage(pxMessage);
                return;
            }
        }

        pxMessage->SetFromGuid(m_xOwner.GetGuid());
        pxMessage->SetToGuid(m_xOwner.GetGuid());
        m_xOwner.HandleMessage(pxMessage);

        pxData->SetIgnoredByOwner(true);
        Asura_Network::Send(pxMessage, true, true);
    }
}
// match: 0x01720B20
bool Sniper2_Actor_MoveTestsHandler::RequestMoveStart(bool bCoverMove)
{

    if (m_eMoveType == SNIPER2_NONE && m_eCoverMoveType == SNIPER2_NONE)
    {
        return false;
    }

    else if (bCoverMove)
    {
        m_eMoveType = m_eCoverMoveType;
        m_xMovePosition = m_xCoverMovePosition;
        m_xMoveDirection = m_xCoverMoveDirection;
        if (m_eMoveType != SNIPER2_COVER_EMERGE)
        {
            m_xCoverMovePosition.Zero();
        }
        else
        {


            m_xCoverMoveDirection = m_xFacingDir;
            m_xCoverMovePosition = m_xPosForTests;
        }
    }

    if (m_eMoveType == SNIPER2_TO_PRONE || m_eMoveType == SNIPER2_TO_STAND || m_eMoveType == SNIPER2_TO_CROUCH || m_eMoveType == SNIPER2_TO_INCAPACITATED)
    {




        if (!IsMoveAnimationAvailable(m_eMoveType, &m_xOwner, Asura_Maths::ZeroVector3, NULL))
        {
            return false;
        }
    }
    else if (m_eMoveType == SNIPER2_EXIT_COVER)
    {


        if (!IsMoveAnimationAvailable(m_eMoveType, &m_xOwner, m_xMoveDirection, NULL) || IsInCoverExitInSituRegions())
        {
            m_xOwner.SetCoverState(SNIPER2_COVER_NONE);
            if (m_xOwner.GetStanceCoverTransitionPending() != SNIPER2_NUM_STANCES)
            {
                m_xOwner.SetStance(m_xOwner.GetStanceCoverTransitionPending(), false);
            }
            return false;
        }
    }
    else if (m_eMoveType == SNIPER2_COVER_EMERGE)
    {

        if (IsInCoverExitInSituRegions())
        {
            if (m_xOwner.GetActorCamera())
            {
                m_xOwner.GetActorCamera()->SetEmergedReturnPosAndOri(m_xOwner.GetCurrentPosition(), m_xOwner.GetCurrentOrientation());
            }
            m_xOwner.SetCoverState(SNIPER2_COVER_EMERGED_TOP);
            return false;
        }
    }
    else if (m_eMoveType == SNIPER2_COVER_RETURN && m_xOwner.IsEmergedTop())
    {

        if (m_xFacingDir * m_xCoverMoveDirection == 1.0f)
        {
            m_xOwner.SetCoverState(SNIPER2_COVER_FACE_MIDDLE);
            return false;
        }
    }
    else if (!bCoverMove)
    {


        m_xOwner.SetCoverState(SNIPER2_COVER_NONE);
    }


    if (m_eMoveType != SNIPER2_TO_PRONE)
    {
        m_xMoveDirection.y = 0.0f;
        m_xMoveDirection.Normalise();
    }

    SendStartMoveRequest();
    m_bStartMoveMessageSent = true;
    m_eMoveType = SNIPER2_NONE;
    m_eCoverMoveType = SNIPER2_NONE;
    m_xMovePosition.Zero();
    Sniper2_Actor_HUDHandler::SetActionPromptIndex(0, 0);

    return true;
}
// match: 0x01720FB0
// Sniper2_Actor_MoveTestsHandler::DistanceToObject
float Sniper2_Actor_MoveTestsHandler::DistanceToObject(const Asura_Vector_3 &xStartPos, float fmaxDist, const Asura_Vector_3 &xDir, float fStartDist, bool bEnvOnly, Asura_Vector_3 *pxOutputNormal)
{
    return Sniper2_Actor_MoveTestsHandler::DistanceToObject(xStartPos, fmaxDist, xDir, m_uExtraFlagsToIgnore, m_xOwnerPhysHandle, fStartDist, bEnvOnly, pxOutputNormal);
}



// match: 0x01721040
float Sniper2_Actor_MoveTestsHandler::DistanceToObject(const Asura_Vector_3 &xStartPos, float fmaxDist, const Asura_Vector_3 &xDir, unsigned short usFlagsToIgnore, int xHandle, float fStartDist, bool bEnvOnly, Asura_Vector_3 *pxOutputNormal)
{
    float fRet = fStartDist;

    Asura_OBB xOBB(fMQ_BS_RADIUS);
    Asura_AVector3 xStart(xStartPos + xDir * fStartDist);
    Asura_AVector3 xDisplacement(xDir * (fmaxDist - fStartDist));
    Asura_Physics_MovementQuery xMoveQuery(xStart, xDisplacement, xOBB, Asura_Physics_MovementQuery::ASURA_PMQCP_SPHERE, 4, true, false, false, false, true, false, 0xFFFFFFFF, 0xFFFFFFFF);
    xMoveQuery.SetHandleToIgnore(xHandle);
    xMoveQuery.SetCollideWithStaticObjects(true);
    xMoveQuery.SetFlagsToIgnore(s_usBaseFlagsIgnore);
    xMoveQuery.SetAllowCollisionsWithRenderMesh(false);
    xMoveQuery.SetCollideWithEnvironment(true);

    Asura_Physics_MovementQuery_Results xMoveResults(xMoveQuery);
    Asura_Vector_3 xNormal(xMoveResults.GetLastCollisionNormal());
    bool bIgnoreResult = false;

    if (xMoveResults.GetLastCollidedObjectHandle() != -1)
    {
        Asura_Physics_RigidBodyInstance *pxRigidBody = Asura_Physics_RigidBodyInstance::GetInstancePointer(xMoveResults.GetLastCollidedObjectHandle());
        Sniper2_ClientEntity_PhysicsObject *pxClient = pxRigidBody ? Sniper2_ClientEntity_PhysicsObject::FindEntity(pxRigidBody->GetAssociatedEntityGuid()) : NULL;
        bIgnoreResult = bEnvOnly;
        if (pxClient)
        {
            if (usFlagsToIgnore & 1024)
            {
                bIgnoreResult |= pxClient->IsIgnoredForMoves();
            }

            if (usFlagsToIgnore & 16384)
            {
                bIgnoreResult |= pxClient->IsIgnoredForCover();
            }

            if (usFlagsToIgnore & 8192)
            {
                bIgnoreResult |= pxClient->IsIgnoredForProne();
            }
        }
        else
        {

            Sniper2_ClientEntity_Container *pxContainer = pxRigidBody ? Sniper2_ClientEntity_Container::FindEntity(pxRigidBody->GetAssociatedEntityGuid()) : NULL;
            if (pxContainer)
            {
                if (usFlagsToIgnore & 1024)
                {
                    bIgnoreResult |= pxContainer->IsIgnoredForMoves();
                }

                if (usFlagsToIgnore & 16384)
                {
                    bIgnoreResult |= pxContainer->IsIgnoredForCover();
                }
            }
            else
            {

                bIgnoreResult = true;
            }
        }
    }
    else if (xMoveResults.GetLastCollisionNormal().Magnitude() != 0.0f)
    {
        bIgnoreResult = (xMoveResults.GetLastCollisonFaceFlags() & usFlagsToIgnore) != 0;
    }

    if (xNormal.Magnitude() != 0.0f && !bIgnoreResult)
    {
        if (pxOutputNormal)
        {
            *pxOutputNormal = xNormal;
        }

        fRet += xMoveResults.GetAllowedDisplacement().Magnitude();
    }
    else
    {
        fRet = fINVALID_MEASUREMENT;
    }



    ShowTestRay(Asura_Vector_3(xMoveQuery.GetStartPosition()), xDir);


    return fRet;
}
// match: 0x01721A90
bool Sniper2_Actor_MoveTestsHandler::IsVolumeFree(const Asura_Bounding_Box &xVolume, const Asura_Vector_3 &xPos, const Asura_Matrix_3x3 &xOri, bool bStatic, bool bDynamic, bool bEnv)
{
    return Sniper2_Actor_MoveTestsHandler::IsVolumeFree(xVolume, xPos, xOri, m_uExtraFlagsToIgnore, m_xOwnerPhysHandle, bStatic, bDynamic, bEnv);
}




// match: 0x01721B20
bool Sniper2_Actor_MoveTestsHandler::IsVolumeFree(const Asura_Bounding_Box &xVolume, const Asura_Vector_3 &xPos, const Asura_Matrix_3x3 &xOri, unsigned short usFlagsToIgnore, int xHandle, bool bStatic, bool bDynamic, bool bEnv)
{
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
    xMoveQuery.SetFlagsToIgnore(s_usBaseFlagsIgnore | usFlagsToIgnore);
    xMoveQuery.SetAllowCollisionsWithRenderMesh(false);
    xMoveQuery.SetCollideWithEnvironment(bEnv);

    Asura_Physics_MovementQuery_Results xMoveResults(xMoveQuery);



    ShowTestVolume(xVolume, xPos, xOri);


    bool bVolumeFree = xMoveResults.GetAllowedDisplacement().Magnitude() != 0.0f;

    if (bStatic && xMoveResults.GetLastCollidedObjectHandle() != -1)
    {
        bool bIgnoreResult = false;
        Asura_Physics_RigidBodyInstance *pxRigidBody = Asura_Physics_RigidBodyInstance::GetInstancePointer(xMoveResults.GetLastCollidedObjectHandle());
        Sniper2_ClientEntity_PhysicsObject *pxClient = pxRigidBody ? Sniper2_ClientEntity_PhysicsObject::FindEntity(pxRigidBody->GetAssociatedEntityGuid()) : NULL;
        if (pxClient)
        {
            if (usFlagsToIgnore & 1024)
            {
                bIgnoreResult |= pxClient->IsIgnoredForMoves();
            }

            if (usFlagsToIgnore & 16384)
            {
                bIgnoreResult |= pxClient->IsIgnoredForCover();
            }
        }
        else
        {

            Sniper2_ClientEntity_Container *pxContainer = pxRigidBody ? Sniper2_ClientEntity_Container::FindEntity(pxRigidBody->GetAssociatedEntityGuid()) : NULL;
            if (pxContainer)
            {
                if (usFlagsToIgnore & 1024)
                {
                    bIgnoreResult |= pxContainer->IsIgnoredForMoves();
                }

                if (usFlagsToIgnore & 16384)
                {
                    bIgnoreResult |= pxContainer->IsIgnoredForCover();
                }
            }
            else
            {
                if (bDynamic)
                {


                    return false;
                }
                else
                {

                    bIgnoreResult = true;
                }
            }
        }

        if (bIgnoreResult)
        {
            return true;
        }
    }

    return bVolumeFree;
}




// match: 0x017220C0
const Asura_Vector_3 Sniper2_Actor_MoveTestsHandler::AdjustmentForWidthRestriction(const Asura_Vector_3 &xStartPos, const Asura_Vector_3 &xLeftDir, float fLeftSpace, float fRightSpace, bool bDoLeftRightCheck)
{
    Asura_Vector_3 xAdjustedPos(0.0f, 0.0f, 0.0f);
    float fDistToLeft = DistanceToObject(xStartPos, fLeftSpace + fRightSpace, xLeftDir, 0.0f, false, NULL);
    float fDistToRight = DistanceToObject(xStartPos, fLeftSpace + fRightSpace, -xLeftDir, 0.0f, false, NULL);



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
float Sniper2_Actor_MoveTestsHandler::ObjectHeight(float fStartHeight, float fMinHeight, const Asura_Vector_3 &xStartPos, bool bEnvOnly)
{
    float fRet = fINVALID_MEASUREMENT;
    Asura_OBB xOBB(fMQ_BS_RADIUS);
    Asura_AVector3 xStart(xStartPos);
    xStart.SetY(xStart.GetY() - fStartHeight);
    Asura_AVector3 xDisplacement(0.0f, fStartHeight - fMinHeight, 0.0f);
    Asura_Physics_MovementQuery xMoveQuery(xStart, xDisplacement, xOBB, Asura_Physics_MovementQuery::ASURA_PMQCP_SPHERE, 4, true, false, false, false, true, false, 0xFFFFFFFF, 0xFFFFFFFF);
    xMoveQuery.SetHandleToIgnore(m_xOwnerPhysHandle);
    xMoveQuery.SetCollideWithStaticObjects(!bEnvOnly);
    xMoveQuery.SetFlagsToIgnore(s_usBaseFlagsIgnore);
    xMoveQuery.SetCollideWithEnvironment(true);

    Asura_Physics_MovementQuery_Results xMoveResults(xMoveQuery);
    Asura_Vector_3 xNormal(xMoveResults.GetLastCollisionNormal());
    bool bIgnoreResult = false;

    if (xMoveResults.GetLastCollidedObjectHandle() != -1)
    {
        Asura_Physics_RigidBodyInstance *pxRigidBody = Asura_Physics_RigidBodyInstance::GetInstancePointer(xMoveResults.GetLastCollidedObjectHandle());
        Sniper2_ClientEntity_PhysicsObject *pxClient = pxRigidBody ? Sniper2_ClientEntity_PhysicsObject::FindEntity(pxRigidBody->GetAssociatedEntityGuid()) : NULL;
        if (pxClient)
        {
            bIgnoreResult = bEnvOnly;
            if (m_uExtraFlagsToIgnore & 1024)
            {
                bIgnoreResult |= pxClient->IsIgnoredForMoves();
            }

            if (m_uExtraFlagsToIgnore & 16384)
            {
                bIgnoreResult |= pxClient->IsIgnoredForCover();
            }
        }
        else
        {

            Sniper2_ClientEntity_Container *pxContainer = pxRigidBody ? Sniper2_ClientEntity_Container::FindEntity(pxRigidBody->GetAssociatedEntityGuid()) : NULL;
            if (pxContainer)
            {
                if (m_uExtraFlagsToIgnore & 1024)
                {
                    bIgnoreResult |= pxContainer->IsIgnoredForMoves();
                }

                if (m_uExtraFlagsToIgnore & 16384)
                {
                    bIgnoreResult |= pxContainer->IsIgnoredForCover();
                }
            }
            else
            {

                bIgnoreResult = true;
            }
        }
    }
    else if (xMoveResults.GetLastCollisionNormal().Magnitude() != 0.0f)
    {
        bIgnoreResult = (xMoveResults.GetLastCollisonFaceFlags() & m_uExtraFlagsToIgnore) != 0;
    }

    if (xNormal.Magnitude() != 0.0f && !bIgnoreResult)
    {
        fRet = fStartHeight - xMoveResults.GetAllowedDisplacement().Magnitude();
    }


    ShowTestRay(Asura_Vector_3(xMoveQuery.GetStartPosition()), Asura_Vector_3(0.0f, 1.0f, 0.0f));


    return fRet;
}

// match: 0x01722A40
bool Sniper2_Actor_MoveTestsHandler::HasObjectAhead(float fMinHeight, float fDist, bool bEnvOnly)
{



    Asura_Matrix_3x3 xMat(m_xOriForTests);
    Asura_Vector_3 xNormal(0.0f, 0.0f, 0.0f);
    Asura_Vector_3 xBoxPos = m_xPosForTests + m_xDirForTests * fDist - Asura_Vector_3(0.0f, fMinHeight, 0.0f);

    float fDistToObj = DistanceToObject(m_xPosForTests - Asura_Vector_3(0.0f, fMinHeight, 0.0f), fDist + s_fObjectDetectionBoxesDepth, m_xDirForTests, 0.0f, bEnvOnly, &xNormal);
    if (fDist + s_fObjectDetectionBoxesDepth > fDistToObj && xNormal.Magnitude() != 0.0f)
    {
        Asura_Maths::OrientationFromDirection(xMat, -xNormal);
        xBoxPos = m_xPosForTests + m_xDirForTests * (fDistToObj - s_fObjectDetectionBoxesDepth / 2.0f) - Asura_Vector_3(0.0f, fMinHeight, 0.0f);
    }



    Asura_Bounding_Box xFirstTest1BB;
    Asura_Bounding_Box xFirstTest2BB;
    xFirstTest1BB.MaxX = s_fObjectDetectionBoxesGap / 2.0f + s_fObjectDetectionBoxesWidth;
    xFirstTest2BB.MinX = -xFirstTest1BB.MaxX;
    xFirstTest1BB.MinX = s_fObjectDetectionBoxesGap / 2.0f;
    xFirstTest2BB.MaxX = -xFirstTest1BB.MinX;

    xFirstTest1BB.MaxZ = s_fObjectDetectionBoxesDepth;
    xFirstTest1BB.MinZ = 0.0f;
    xFirstTest1BB.MinY = -2.0f * s_fAllowanceFromMetric;
    xFirstTest1BB.MaxY = 0.0f;

    xFirstTest2BB.MaxZ = s_fObjectDetectionBoxesDepth;
    xFirstTest2BB.MinZ = 0.0f;
    xFirstTest2BB.MinY = -2.0f * s_fAllowanceFromMetric;
    xFirstTest2BB.MaxY = 0.0f;

    if (!IsVolumeFree(xFirstTest1BB, xBoxPos, xMat, !bEnvOnly, false, true) && !IsVolumeFree(xFirstTest2BB, xBoxPos, xMat, !bEnvOnly, false, true))
    {
        return true;
    }
    else
    {
        return false;
    }
}
// match: 0x01722EF0
bool Sniper2_Actor_MoveTestsHandler::IsInCoverExitInSituRegions()
{
    Asura_Vector_3 xCP = m_xLookDir ^ m_xFacingDir;
    float fDP = m_xLookDir * m_xFacingDir;
    float fCosLimitLeft = Asura_Maths::Cosine(s_fCoverInSituAngleLimitLeft);
    float fCosLimitRight = Asura_Maths::Cosine(s_fCoverInSituAngleLimitRight);
    if (m_bIsSideEmergePossible)
    {
        fCosLimitLeft = Asura_Maths::Cosine(s_fCoverInSituAngleLimitPeekLeft);
        fCosLimitRight = Asura_Maths::Cosine(s_fCoverInSituAngleLimitPeekRight);
    }

    if (xCP.y > 0.0f)
    {
        return fDP > fCosLimitLeft;
    }
    else
    {
        return fDP > fCosLimitRight;
    }
}

// data: 0x01A39988
static float dbg_fHorizontalDeadzone = 0.3f;
// data: 0x01A3998C
static float dbg_fUseFormerCoverPosLimit = 0.5f;
// match: 0x017230B0
// stop: incomplete: lifted draft (SIZE 6833 vs 8316 bytes)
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



        bTowardsInput = xReversePlayerSpaceInputDir.z > fCosLimit && xReversePlayerSpaceInput.z > fSNIPER2_INPUT_MEDIUM_MOVEMENT_SPEED_THRESHOLD;



        bAwayInput = -fCosLimit > xReversePlayerSpaceInputDir.z && -fSNIPER2_INPUT_MEDIUM_MOVEMENT_SPEED_THRESHOLD > xReversePlayerSpaceInput.z;



        bLeftInput = !bTowardsInput && !bAwayInput && -dbg_fHorizontalDeadzone > xReversePlayerSpaceInput.x;



        bRightInput = !bTowardsInput && !bAwayInput && xReversePlayerSpaceInput.x > dbg_fHorizontalDeadzone;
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
Sniper2_CoverState Sniper2_Actor_MoveTestsHandler::GetNewCoverFaceState(bool bLeftInput, bool bRightInput, bool bStationary)
{
    Asura_Vector_3 xCP = m_xFacingDir ^ m_xLookDir;
    bool bIsDPMiddle = Asura_Maths::Abs(m_xFacingDir * m_xLookDir) > Asura_Maths::Cosine(s_fCoverFaceMiddleLimit);
    bool bShouldFaceLeft = bLeftInput || (bStationary && !m_xOwner.IsAtEndOfCover() && xCP.y > 0.0f && !bIsDPMiddle);
    bool bShouldFaceRight = bRightInput || (bStationary && !m_xOwner.IsAtEndOfCover() && xCP.y < 0.0f && !bIsDPMiddle);
    bool bShouldBeMiddle = bStationary && !m_xOwner.IsAtEndOfCover() && bIsDPMiddle;


    if ((bShouldFaceLeft && !m_xOwner.IsFacingLeftInCover()) || (bShouldFaceRight && !m_xOwner.IsFacingRightInCover()) || (bShouldBeMiddle && (m_xOwner.IsFacingRightInCover() || m_xOwner.IsFacingLeftInCover())))
    {
        if (bShouldFaceLeft)
        {
            return SNIPER2_COVER_FACE_LEFT;
        }
        else if (bShouldFaceRight)
        {
            return SNIPER2_COVER_FACE_RIGHT;
        }
        else
        {
            return SNIPER2_COVER_FACE_MIDDLE;
        }
    }

    return m_xOwner.GetCoverState(false);
}

// match: 0x01725E20
void Sniper2_Actor_MoveTestsHandler::CheckConcaveCorner(Asura_Vector_3 &xInput) {

    Asura_Vector_3 xStartPos = m_xPosForTests - m_xFacingDir * (s_fDistanceToCover * 0.95f) - Asura_Vector_3(0.0f, s_fCoverMinimumHeight / 2.0f, 0.0f);
    Asura_Vector_3 xObjectNormal(0.0f, 0.0f, 0.0f);

    float fDist = DistanceToObject(xStartPos, s_fCoverMinimumWidth, m_xDirForTests, 0.0f, false, &xObjectNormal);
    if (fDist < s_fCoverMinimumWidth)
    {

        if (m_bEmergedTop)
        {
            xInput.Zero();
            m_eCoverMoveType = SNIPER2_NONE;
            return;
        }


        Asura_Vector_3 xWallNormal(0.0f, 0.0f, 0.0f);
        DistanceToObject(xStartPos, s_fDistanceToCover * 0.1f, -m_xFacingDir, 0.0f, false, &xWallNormal);


        if (xObjectNormal * xWallNormal < Asura_Maths::Cosine(s_fConcaveCornerAngleLimit) || Asura_Maths::Abs(xObjectNormal.y) > Asura_Maths::Cosine(s_fVerticalityAngleLimit))
        {


            xInput.Zero();
            m_eCoverMoveType = SNIPER2_NONE;
        }
        else
        {

            Asura_Matrix_3x3 xMat;
            Asura_Maths::OrientationFromDirection(xMat, xObjectNormal);
            Asura_Vector_3 xDirForLastCheck(0.0f, 0.0f, 0.0f);
            float fAmount = s_xCoverPosture.MinX;
            if (xInput.x > 0.0f)
            {
                fAmount = s_xCoverPosture.MaxX;
                xDirForLastCheck = -Asura_Vector_3(xMat.e11, xMat.e21, xMat.e31);
            }
            else
            {
                xDirForLastCheck = Asura_Vector_3(xMat.e11, xMat.e21, xMat.e31);
            }
            xDirForLastCheck.Normalise();
            fAmount = Asura_Maths::Abs(fAmount);


            m_xCoverMovePosition = xStartPos + m_xDirForTests * fDist + xDirForLastCheck * fAmount;


            if (CoverSizeVerification(m_xCoverMovePosition, xObjectNormal, true))
            {




                Asura_Vector_3 xDiff = m_xCoverMovePosition - xStartPos;


                if (xDiff * xDirForLastCheck > s_fCoverMinimumWidth * 0.375f)
                {
                    m_xCoverMovePosition += Asura_Vector_3(0.0f, s_fCoverMinimumHeight / 2.0f, 0.0f);
                    m_xCoverMoveDirection = xObjectNormal;
                    m_xCoverMovePosition += m_xCoverMoveDirection * s_fDistanceToCover;
                    m_eCoverMoveType = SNIPER2_COVER_CORNERING;

                    m_uExtraFlagsToIgnore = 16384;
                    CoverFloorVerification(m_xCoverMovePosition, m_xCoverMoveDirection);
                }
                else
                {

                    m_eCoverMoveType = SNIPER2_NONE;
                }

                xInput.Zero();
            }
            else
            {

                xInput.Zero();
                m_eCoverMoveType = SNIPER2_NONE;
            }
        }
    }
    else
    {
        m_eCoverMoveType = SNIPER2_NONE;
    }
}
// match: 0x017264A0
void Sniper2_Actor_MoveTestsHandler::CheckConvexCorner(Asura_Vector_3 &xInput)
{


    Asura_Vector_3 xStartPos = m_xPosForTests - m_xFacingDir * (s_fDistanceToCover * 0.9f) + m_xDirForTests * (s_fCoverMinimumWidth * 0.7f);
    xStartPos.y -= s_fCoverMinimumHeight / 2.0f;
    Asura_Vector_3 xObjectNormal(0.0f, 0.0f, 0.0f);


    float fDist = DistanceToObject(xStartPos, s_fCoverMinimumWidth, -m_xFacingDir, 0.0f, false, &xObjectNormal);
    if (fDist < s_fCoverMinimumWidth)
    {

        Asura_Vector_3 xWallNormal(0.0f, 0.0f, 0.0f);



        DistanceToObject(m_xPosForTests - Asura_Vector_3(0.0f, s_fCoverMinimumHeight / 2.0f, 0.0f), s_fDistanceToCover + s_fAllowanceFromMetric, -m_xFacingDir, 0.0f, false, &xWallNormal);
        float fDP = xObjectNormal * xWallNormal;


        if (fDP >= Asura_Maths::Cosine(s_fConvexCornerAngleMin) && fDP < Asura_Maths::Cosine(s_fConvexCornerAngleMax) && Asura_Maths::Abs(xObjectNormal.y) < Asura_Maths::Cosine(s_fVerticalityAngleLimit))
        {
            Asura_Matrix_3x3 xMat;
            Asura_Maths::OrientationFromDirection(xMat, xObjectNormal);
            float fAmount = s_xCoverPosture.MinX;
            if (m_xOwner.IsFacingRightInCover())
            {
                fAmount = s_xCoverPosture.MaxX;
            }
            fAmount = Asura_Maths::Abs(fAmount);

            if (xInput.x > 0.0f)
            {

                m_xCoverMovePosition = xStartPos - m_xFacingDir * fDist - Asura_Vector_3(xMat.e11, xMat.e21, xMat.e31) * fAmount;
            }
            else
            {

                m_xCoverMovePosition = xStartPos - m_xFacingDir * fDist + Asura_Vector_3(xMat.e11, xMat.e21, xMat.e31) * fAmount;
            }


            if (CoverSizeVerification(m_xCoverMovePosition, xObjectNormal, true))
            {


                if (xInput.x > 0.0f)
                {
                    m_xRightSideCorner.m_xOriginNormal = xWallNormal;
                    m_xRightSideCorner.m_xTargetNormal = xObjectNormal;
                    m_xRightSideCorner.m_xTargetPosition = m_xCoverMovePosition;
                    m_bHasValidRightSideCorner = true;
                }
                else
                {
                    m_xLeftSideCorner.m_xOriginNormal = xWallNormal;
                    m_xLeftSideCorner.m_xTargetNormal = xObjectNormal;
                    m_xLeftSideCorner.m_xTargetPosition = m_xCoverMovePosition;
                    m_bHasValidLeftSideCorner = true;
                }
            }
            else
            {

                xInput.Zero();
                m_bCanSkipCoverAheadTest = false;
            }
        }
    }
}
// match: 0x01726B30
void Sniper2_Actor_MoveTestsHandler::RequestEndOfCoverMove(bool bFloorCheck, bool bTopCheck, bool bBottomCheck, bool bAtRightEnd)
{
    m_bAtEndOfCover = true;
    float fWorst = fINVALID_MEASUREMENT;
    Asura_Vector_3 xStartPos;
    if (bTopCheck)
    {
        xStartPos = m_xPosForTests + m_xDirForTests * (s_fCoverMinimumWidth + s_fAllowanceFromMetric) - m_xFacingDir * (s_fDistanceToCover + s_fAllowanceFromMetric);
        xStartPos.y -= s_fCoverMinimumHeight - s_fAllowanceFromMetric;
        fWorst = DistanceToObject(xStartPos, s_fCoverMinimumWidth, -m_xDirForTests, 0.0f, false, NULL);
    }

    if (bBottomCheck)
    {
        xStartPos = m_xPosForTests + m_xDirForTests * (s_fCoverMinimumWidth + s_fAllowanceFromMetric) - m_xFacingDir * (s_fDistanceToCover + s_fAllowanceFromMetric);
        xStartPos.y -= s_fCoverMinimumHeight / 4.0f;
        fWorst = Asura_Maths::Min(fWorst, DistanceToObject(xStartPos, s_fCoverMinimumWidth, -m_xDirForTests, 0.0f, false, NULL));
    }

    if (bFloorCheck)
    {
        xStartPos = m_xPosForTests + m_xDirForTests * (s_fCoverMinimumWidth + s_fAllowanceFromMetric);
        xStartPos.y += s_fAllowanceFromMetric;
        fWorst = Asura_Maths::Min(fWorst, DistanceToObject(xStartPos, s_fCoverMinimumWidth, -m_xDirForTests, 0.0f, false, NULL));
    }

    if (fWorst != fINVALID_MEASUREMENT)
    {
        m_xCoverMovePosition = m_xPosForTests + m_xDirForTests * (s_fCoverMinimumWidth + s_fAllowanceFromMetric - fWorst);
        if (bAtRightEnd)
        {
            m_xCoverMovePosition -= m_xDirForTests * Asura_Maths::Abs(s_xCoverPosture.MinX);
        }
        else
        {
            m_xCoverMovePosition -= m_xDirForTests * Asura_Maths::Abs(s_xCoverPosture.MaxX);
        }
        m_xCoverMoveDirection = m_xDirForTests;


        Asura_Vector_3 xOffset = m_xCoverMovePosition - m_xPosForTests;
        if (xOffset.Magnitude() >= s_fAllowanceFromMetric)
        {
            m_xPosForTests = m_xCoverMovePosition;
            m_eCoverMoveType = SNIPER2_COVER_END;
            CoverFloorVerification(m_xCoverMovePosition, m_xFacingDir);
            RequestMoveStart(true);
            CheckEmergeFromCover();
        }
    }
}

// match: 0x01727160
bool Sniper2_Actor_MoveTestsHandler::CanEmergeTop(bool bForceCheck)
{
    if (!m_bEmergedFromCover || bForceCheck)
    {
        Asura_Bounding_Box xEmergeTestBB;

        xEmergeTestBB.MinX = -s_fCoverMinimumWidth / 4.0f;
        xEmergeTestBB.MaxX = s_fCoverMinimumWidth / 4.0f;
        xEmergeTestBB.MinZ = s_fDistanceToCover - s_fAllowanceFromMetric;
        xEmergeTestBB.MaxZ = s_fDistanceToCover + s_fMaxVaultThickness;
        xEmergeTestBB.MinY = -s_fCoverMinimumHeight * 1.5f;
        xEmergeTestBB.MaxY = -s_fCoverMinimumHeight - s_fAllowanceFromMetric / 2.0f;
        Asura_Vector_3 xAddOn(0.0f, 0.0f, 0.0f);
        if (bForceCheck)
        {
            xAddOn = m_xDirForTests * s_fAllowanceFromMetric;
        }
        if (IsVolumeFree(xEmergeTestBB, m_xPosForTests + xAddOn, m_xOriForTests, true, false, true))
        {
            return true;
        }
    }

    return false;
}



// match: 0x017273A0
void Sniper2_Actor_MoveTestsHandler::CheckEmergeFromCover()
{
    m_bIsSideEmergePossible = false;
    s_uCurrentColour = s_uMoveColours[SNIPER2_COVER_EMERGE];

    if (m_bAtEndOfCover)
    {
        Asura_Vector_3 xDir(m_xOriForTests.e11, 0.0f, m_xOriForTests.e31);
        float fEmergeSideOffset = s_fEmergeRightOffset;
        float fEmergedSideBackMove = dbg_fEmergeRightBackwards;

        if (m_xOwner.IsFacingLeftInCover())
        {
            xDir = Asura_Vector_3(-m_xOriForTests.e11, 0.0f, -m_xOriForTests.e31);
            fEmergeSideOffset = s_fEmergeLeftOffset;
            fEmergedSideBackMove = dbg_fEmergeLeftBackwards;
        }

        xDir.Normalise();

        Asura_Vector_3 xMovementDir = xDir * fEmergeSideOffset + m_xFacingDir * fEmergedSideBackMove;
        float fMovementOffset = xMovementDir.Normalise();


        float fEdgeDistance = DistanceToObject(m_xPosForTests - Asura_Vector_3(0.0f, s_fCoverMinimumHeight / 2.0f, 0.0f), fMovementOffset, xMovementDir, 0, m_xOwnerPhysHandle, 0.0f, false, NULL);
        if (fEdgeDistance < fMovementOffset)
        {

            m_eCoverMoveType = SNIPER2_NONE;
        }
        else
        {



            Asura_Vector_3 xEdgeNormal(0.0f, 0.0f, 0.0f);

            Asura_Vector_3 xStartPos = m_xPosForTests - m_xFacingDir * s_fDistanceToCover * 1.1f + xDir * fEmergeSideOffset;
            xStartPos.y -= s_fCoverMinimumHeight - s_fAllowanceFromMetric;

            fEdgeDistance = DistanceToObject(xStartPos, fEmergeSideOffset, -xDir, 0.0f, false, &xEdgeNormal);
            if (fEdgeDistance < fEmergeSideOffset)
            {
                xEdgeNormal.y = 0.0f;
                xEdgeNormal.Normalise();
                m_xCoverMovePosition = m_xPosForTests + xDir * fEmergeSideOffset + m_xFacingDir * fEmergedSideBackMove;


                m_xCoverMoveDirection = -m_xFacingDir;

                Asura_Matrix_3x3 xMat;
                Asura_Maths::OrientationFromDirection(xMat, m_xCoverMoveDirection);

                Asura_Bounding_Box xEmergeTestBB(s_xCoverPosture);
                xEmergeTestBB.MaxY -= 2.0f * s_fAllowanceFromMetric;

                if (IsVolumeFree(xEmergeTestBB, m_xCoverMovePosition, xMat, true, true, true))
                {

                    xEmergeTestBB.MinY = -s_fAllowanceFromMetric * 2.0f;
                    xEmergeTestBB.MaxY = s_fAllowanceFromMetric * 2.0f;


                    xEmergeTestBB.MaxX -= s_fAllowanceFromMetric;
                    xEmergeTestBB.MinX += s_fAllowanceFromMetric;
                    xEmergeTestBB.MaxZ -= s_fAllowanceFromMetric;
                    xEmergeTestBB.MinZ += s_fAllowanceFromMetric;

                    if (!IsVolumeFree(xEmergeTestBB, m_xCoverMovePosition, xMat, true, false, true))
                    {


                        float fHeight = ObjectHeight(s_fCoverMinimumHeight / 2.0f, 0.0f, m_xCoverMovePosition + Asura_Vector_3(0.0f, s_fCoverMinimumHeight / 4.0f, 0.0f), false);
                        if (fHeight <= s_fCoverMinimumHeight / 2.0f)
                        {
                            m_xCoverMovePosition.y += fHeight - s_fCoverMinimumHeight / 4.0f;
                            m_eCoverMoveType = SNIPER2_COVER_EMERGE;
                            m_bIsSideEmergePossible = true;
                        }
                        else
                        {
                            m_eCoverMoveType = SNIPER2_NONE;
                        }
                    }
                    else
                    {

                        m_eCoverMoveType = SNIPER2_NONE;
                    }
                }
                else
                {

                    m_eCoverMoveType = SNIPER2_NONE;
                }
            }
            else
            {

                m_eCoverMoveType = SNIPER2_NONE;
            }
        }
    }

    if (m_eCoverMoveType != SNIPER2_COVER_EMERGE)
    {
        if (CanEmergeTop(false))
        {
            m_eCoverMoveType = SNIPER2_COVER_EMERGE;
            m_xCoverMoveDirection = -m_xFacingDir;
            m_xCoverMovePosition = m_xPosForTests + m_xFacingDir * s_fEmergeTopOffset;



            float fHeight = ObjectHeight(s_fCoverMinimumHeight / 2.0f, 0.0f, m_xCoverMovePosition + Asura_Vector_3(0.0f, s_fCoverMinimumHeight / 4.0f, 0.0f), false);
            if (fHeight <= s_fCoverMinimumHeight / 2.0f)
            {
                m_xCoverMovePosition.y += fHeight - s_fCoverMinimumHeight / 4.0f;
            }
        }
        else
        {
            m_eCoverMoveType = SNIPER2_NONE;
        }
    }
}



// match: 0x01727D80
void Sniper2_Actor_MoveTestsHandler::CheckLookInputLimitation(Asura_Vector_3 &xNewAim)
{
    Sniper2_Vertebrate_AnimationHandler *pxHandler = m_xOwner.GetAnimationHandler();
    Sniper2_Animation_BodyRig *pxBodyRig = pxHandler ? pxHandler->GetBodyRig() : NULL;
    if (!pxBodyRig) return;


    Asura_Euler_3 xFlatEuler(0.0f, m_xOwner.GetCurrentOrientation().Heading(), 0.0f);
    Asura_Matrix_3x3 xUAClientOri;
    xFlatEuler.ToMatrix(xUAClientOri);
    Asura_AMatrix3x3 xClientOri(xUAClientOri);

    Asura_AVector3 xCurrentAim;
    m_xOwner.GetAimDirection(xCurrentAim);
    if (m_xOwner.IsMounted())
    {

        Sniper2_ClientEntity_Turret *pxTurret = Sniper2_ClientEntity_Turret::FindEntity(m_xOwner.GetOccupiedTurretGuid());
        if (pxTurret && !pxTurret->IsDirectionInFieldOfFire(xNewAim))
        {
            Asura_Quat xRot;
            xRot.RotationFromAToB(pxTurret->GetCurrentOrientation().GetColumn2(), xNewAim);
            Asura_Euler_3 xEulerRot;
            xRot.ToEuler(xEulerRot);

            xEulerRot.x = Asura_Maths::ClampToRange(xEulerRot.x, -pxTurret->GetMaxVerticalAngle() / 2.0f, pxTurret->GetMaxVerticalAngle() / 2.0f);

            xEulerRot.y = Asura_Maths::ClampToRange(xEulerRot.y, -pxTurret->GetMaxHorizontalAngle() / 2.0f, pxTurret->GetMaxHorizontalAngle() / 2.0f);

            xRot.FromEuler(xEulerRot);
            xNewAim = xRot.RotateVector(pxTurret->GetCurrentOrientation().GetColumn2());
            xNewAim.Normalise();
        }
    }

    Asura_AVector3 xOSAim(xNewAim);
    xOSAim = xClientOri.ApplyTranspose(xOSAim);

    if (!m_xOwner.IsMoveInProgress())
    {
        float fOSAimPhi = Asura_Maths::ArcTangent(xOSAim.GetX(), xOSAim.GetZ());
        float fAbsPhi = Asura_Maths::Abs(fOSAimPhi);

        float fMaxAimRightLeft = pxBodyRig->GetMaxAimRightLeft();
        float fTurnAngle = 0.0f;

        float fTurnBig = m_xOwner.IsMounted() ? Sniper2_Animation_BodyRig::GetStartTurretBigTurnPercentage() : Sniper2_Animation_BodyRig::GetStartTurn90Percentage();

        float fTurnSmall = m_xOwner.IsMounted() ? Sniper2_Animation_BodyRig::GetStartTurretSmallTurnPercentage() : Sniper2_Animation_BodyRig::GetStartTurn45Percentage();

        float fTurnSettle = m_xOwner.IsMounted() ? Sniper2_Animation_BodyRig::GetStartTurretSettlePercentage() : 1.0f;

        if (fAbsPhi > fTurnBig * fMaxAimRightLeft)
        {
            float fAngleProportion = m_xOwner.IsMounted() ? 2.0f : 1.0f;


            if (fOSAimPhi < 0.0f)
            {
                fTurnAngle = -fMaxAimRightLeft * fAngleProportion;
            }
            else
            {
                fTurnAngle = fMaxAimRightLeft * fAngleProportion;
            }
        }
        else if (fAbsPhi > fTurnSmall * fMaxAimRightLeft)
        {
            float fAngleProportion = m_xOwner.IsMounted() ? 1.0f : 0.5f;

            if (fOSAimPhi < 0.0f && pxBodyRig->HasTurnLeft45Anim())
            {
                fTurnAngle = -fMaxAimRightLeft * fAngleProportion;
            }
            else if (pxBodyRig->HasTurnRight45Anim())
            {
                fTurnAngle = fMaxAimRightLeft * fAngleProportion;
            }
        }
        else if (m_xOwner.IsMounted() && fAbsPhi > fTurnSettle * fMaxAimRightLeft && pxBodyRig->IsTurretAboutToSettle())
        {
            if (fOSAimPhi < 0.0f)
            {
                fTurnAngle = -fMaxAimRightLeft / 3.0f;
            }
            else
            {
                fTurnAngle = fMaxAimRightLeft / 3.0f;
            }
        }


        if (fTurnAngle != 0.0f)
        {
            if (m_xOwner.IsProned() && !IsProneTargetOrientationValid(m_xOwner.GetCurrentOrientation(), fTurnAngle))
            {
                if (m_eMoveType != SNIPER2_NONE)
                {
                    RequestMoveStart(false);
                }
                else
                {
                    pxBodyRig->ResetTurnIdleTimer();
                }
                xNewAim = Asura_Vector_3(xCurrentAim);
            }
            else if (m_xOwner.IsMounted() && !IsTurretTurnTargetFree(fTurnAngle / fMaxAimRightLeft))
            {
                pxBodyRig->ResetTurnIdleTimer();
                xNewAim = Asura_Vector_3(xCurrentAim);
            }
        }
    }
}
// match: 0x01728C00
bool Sniper2_Actor_MoveTestsHandler::IsTurretTurnTargetFree(float fTurnAngleProportion)
{
    Sniper2_ClientEntity_Turret *pxTurret = Sniper2_ClientEntity_Turret::FindEntity(m_xOwner.GetOccupiedTurretGuid());
    if (pxTurret && m_xOwner.GetPhysicsObject() && m_xOwner.GetPhysicsObject()->GetCollisionObject())
    {
        Asura_AVector3 xTargetVector;
        float fAbsProportion = Asura_Maths::Abs(fTurnAngleProportion);
        if (fAbsProportion > 1.0f)
        {
            xTargetVector = s_xTurretBigTurn;
        }
        else if (fAbsProportion > 0.5f)
        {
            xTargetVector = s_xTurretSmallTurn;
        }
        else
        {
            xTargetVector = s_xTurretSettle;
        }

        if (fTurnAngleProportion > 0.0f)
        {
            xTargetVector.SetX(-xTargetVector.GetX());
        }



        Asura_AMatrix3x3 xOriA(m_xOwner.GetCurrentOrientation());
        xTargetVector = xTargetVector * xOriA;
        Asura_Bounding_Box xPostureBox = m_xOwner.GetPhysicsObject()->GetCollisionObject()->GetBoundingBox();
        xPostureBox.MaxY -= s_fAllowanceFromMetric;
        Asura_OBB xOBB(xPostureBox, xOriA);

        Asura_Physics_MovementQuery xMoveQuery(Asura_AVector3(m_xPosForTests), xTargetVector, xOBB, Asura_Physics_MovementQuery::ASURA_PMQCP_SPHERESTACK, 4, true, false, false, false, true, false, 0xFFFFFFFF, 0xFFFFFFFF);
        xMoveQuery.SetHandleToIgnore(m_xOwnerPhysHandle);
        xMoveQuery.SetSecondHandleToIgnore(pxTurret->GetPhysicsObjectHandle());
        xMoveQuery.SetFlagsToIgnore(s_usBaseFlagsIgnore);
        xMoveQuery.SetCollideWithStaticObjects(true);
        xMoveQuery.SetCollideWithDynamicObjects(true);
        xMoveQuery.SetCollideWithActorObjects(true);
        xMoveQuery.SetCollideWithExternalControlObjects(true);
        xMoveQuery.SetCollideWithEnvironment(true);
        xMoveQuery.SetAllowCollisionsWithRenderMesh(false);

        Asura_Physics_MovementQuery_Results xMoveResults(xMoveQuery);


        return xMoveResults.GetLastCollidedObjectHandle() == -1 && xMoveResults.GetLastCollisionNormal().Magnitude() == 0.0f;
    }

    return false;
}


// match: 0x017290F0
bool Sniper2_Actor_MoveTestsHandler::IsProneTargetOrientationValid(const Asura_Matrix_3x3 &xTargetOri)
{
    m_uExtraFlagsToIgnore = 8192;

    Asura_Vector_3 xNewFacing(xTargetOri.e13, xTargetOri.e23, xTargetOri.e33);
    Asura_Vector_3 xNewRight(xTargetOri.e11, xTargetOri.e21, xTargetOri.e31);
    xNewFacing.Normalise();

    bool bTurnedLeft = false;

    if ((xNewFacing ^ m_xFacingDir) * Asura_Vector_3(0.0f, 1.0f, 0.0f) > 0.0f)
    {
        bTurnedLeft = true;
    }

    Asura_Bounding_Box xPronePosture;
    xPronePosture.Zero();
    const Sniper2_Collision_Descriptor *pxDesc = Sniper2_Collision_Descriptor::GetDataByHash(0xF159DCE1);
    if (pxDesc && pxDesc->GetCollisionBox())
    {
        xPronePosture = pxDesc->GetCollisionBox()->GetBoundingBox();
    }
    else
    {
        ASURA_ASSERT(false, "could not get prone posture collision bounding box");
    }


    Asura_Vector_3 xTestPos = m_xPosForTests + xNewFacing * xPronePosture.MaxZ;
    if (bTurnedLeft)
    {
        xTestPos += xNewRight * xPronePosture.MinX;
    }
    else
    {
        xTestPos += xNewRight * xPronePosture.MaxX;
    }

    Asura_LOS_InputData xLOSStairs(xTestPos - Asura_Vector_3(0.0f, s_fProneHeightCheck, 0.0f), Asura_Vector_3(0.0f, 1.0f, 0.0f), m_xOwner.GetGuid(), 2.0f * s_fProneHeightCheck);
    xLOSStairs.m_uPolyFlagsToTestFor = 8192;
    xLOSStairs.m_uPolyFlagsToIgnore = 0;
    const Asura_LOS_OutputData *pxLOSOutput = Asura_LOS::TestAgainstEnvironment(&xLOSStairs);
    bool bFoundStairs = pxLOSOutput->m_bHitEnvironment;
    float fDist = fINVALID_MEASUREMENT;

    if (!bFoundStairs)
    {

        xTestPos = m_xPosForTests + xNewFacing * s_fProneElbowOffset;
        if (bTurnedLeft)
        {
            xTestPos += xNewRight * xPronePosture.MinX;
        }
        else
        {
            xTestPos += xNewRight * xPronePosture.MaxX;
        }

        xTestPos.y -= s_fAllowanceFromMetric;
        fDist = DistanceToObject(xTestPos, s_fProneHeightCheck, Asura_Vector_3(0.0f, 1.0f, 0.0f), 0.0f, false, NULL);
    }

    if (fDist != fINVALID_MEASUREMENT)
    {

        xTestPos = m_xPosForTests + xNewFacing * xPronePosture.MinZ;
        if (bTurnedLeft)
        {
            xTestPos += xNewRight * xPronePosture.MaxX;
        }
        else
        {
            xTestPos += xNewRight * xPronePosture.MinX;
        }

        xLOSStairs = Asura_LOS_InputData(xTestPos - Asura_Vector_3(0.0f, s_fProneHeightCheck, 0.0f), Asura_Vector_3(0.0f, 1.0f, 0.0f), m_xOwner.GetGuid(), 2.0f * s_fProneHeightCheck);
        xLOSStairs.m_uPolyFlagsToTestFor = 8192;
        xLOSStairs.m_uPolyFlagsToIgnore = 0;
        pxLOSOutput = Asura_LOS::TestAgainstEnvironment(&xLOSStairs);
        bFoundStairs = pxLOSOutput->m_bHitEnvironment;

        if (!bFoundStairs)
        {
            xTestPos = m_xPosForTests + xNewFacing * s_fProneAnkleOffset;
            if (bTurnedLeft)
            {
                xTestPos += xNewRight * xPronePosture.MaxX;
            }
            else
            {
                xTestPos += xNewRight * xPronePosture.MinX;
            }
            xTestPos.y -= s_fAllowanceFromMetric;
            fDist = DistanceToObject(xTestPos, s_fProneHeightCheck, Asura_Vector_3(0.0f, 1.0f, 0.0f), 0.0f, false, NULL);
        }
        else
        {
            fDist = fINVALID_MEASUREMENT;
        }

        if (fDist == fINVALID_MEASUREMENT)
        {
            float fPushOffset = bFoundStairs ? xPronePosture.MinZ - s_fAllowanceFromMetric : s_fProneAnkleOffset;
            if (bTurnedLeft)
            {
                fPushOffset += xPronePosture.MaxX;
            }
            else
            {
                fPushOffset -= xPronePosture.MinX;
            }


            m_xMovePosition = m_xPosForTests - xNewFacing * fPushOffset;
            m_eMoveType = SNIPER2_PRONE_TURN;
            xTestPos = m_xMovePosition + xNewFacing * s_fProneElbowOffset;
            if (bTurnedLeft)
            {
                xTestPos += xNewRight * xPronePosture.MinX;
            }
            else
            {
                xTestPos += xNewRight * xPronePosture.MaxX;
            }

            xTestPos.y -= s_fAllowanceFromMetric;
            fDist = DistanceToObject(xTestPos, s_fProneHeightCheck, Asura_Vector_3(0.0f, 1.0f, 0.0f), 0.0f, false, NULL);
            if (fDist == fINVALID_MEASUREMENT)
            {

                m_eMoveType = SNIPER2_NONE;
                return false;
            }
        }
    }
    else
    {

        float fPushOffset = bFoundStairs ? xPronePosture.MaxZ + s_fAllowanceFromMetric : s_fProneElbowOffset;
        if (bTurnedLeft)
        {
            fPushOffset += xPronePosture.MinX;
        }
        else
        {
            fPushOffset -= xPronePosture.MaxX;
        }

        m_xMovePosition = m_xPosForTests - xNewFacing * fPushOffset;
        m_eMoveType = SNIPER2_PRONE_TURN;
        xTestPos = m_xMovePosition + xNewFacing * s_fProneAnkleOffset;
        if (bTurnedLeft)
        {
            xTestPos += xNewRight * xPronePosture.MaxX;
        }
        else
        {
            xTestPos += xNewRight * xPronePosture.MinX;
        }

        xTestPos.y -= s_fAllowanceFromMetric;
        fDist = DistanceToObject(xTestPos, s_fProneHeightCheck, Asura_Vector_3(0.0f, 1.0f, 0.0f), 0.0f, false, NULL);
        if (fDist == fINVALID_MEASUREMENT)
        {

            m_eMoveType = SNIPER2_NONE;
            return false;
        }
    }

    if (m_eMoveType == SNIPER2_PRONE_TURN)
    {
        m_xMoveDirection = xNewFacing;
        xTestPos = m_xMovePosition;
        xTestPos.y -= s_fAllowanceFromMetric;

        if (!IsVolumeFree(xPronePosture, xTestPos, xTargetOri, true, true, true))
        {

            m_eMoveType = SNIPER2_NONE;
        }

        return false;
    }

    return true;
}
// match: 0x01729E40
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
void Sniper2_Actor_MoveTestsHandler::CheckMovementInputLimitation(Asura_Vector_3 &xInput)
{

    Asura_Matrix_3x3 xMat(m_xOwner.GetCurrentOrientation());
    Asura_Vector_3 xLocalDown(xMat.e12, xMat.e22, xMat.e32);
    if (xLocalDown.y < Asura_Maths::Cosine(s_fSlopeAngleLimit))
    {
        ASURA_ASSERT(false, "Prone orientation is beyong the slope angle limit, Verify object/collmesh setup in this area");
        if (CanDoProneToCrouchOrStand(false))
        {
            m_xOwner.SetStance(SNIPER2_CROUCH, false);
        }
    }

    if (xInput.Magnitude() == 0.0f) return;

    Asura_Vector_3 xModifiedInput;
    xModifiedInput.Zero();

    bool bIgnoreX = false;
    bool bIgnoreZ = false;


    if (m_xOwner.GetMovementSpeed() == SNIPER2_MOVESPEED_IDLE)
    {
        Asura_Maths::OrientationFromNormalAndDirection(xMat, -xLocalDown, m_xLookDir);
    }

    Asura_Vector_3 xLocalZ(xMat.e13, xMat.e23, xMat.e33);
    Asura_Vector_3 xLocalX(xMat.e11, xMat.e21, xMat.e31);

    Asura_Bounding_Box xCollBB = Sniper2_Collision_Descriptor::GetDataByHash(0xF159DCE1)->GetCollisionBox()->GetBoundingBox();

    Asura_Vector_3 xStartPos;
    float fDist = fINVALID_MEASUREMENT;
    const float fCosAngleLimit = Asura_Maths::Cosine(s_fSlopeAngleLimit);
    Asura_Vector_3 xNormal(0.0f, 0.0f, 0.0f);

    m_uExtraFlagsToIgnore = 8192;

    if (xInput.z != 0.0f)
    {

        float fAddon = xInput.z > 0.0f ? xCollBB.MaxZ + s_fAllowanceFromMetric : xCollBB.MinZ - s_fAllowanceFromMetric;
        xStartPos = m_xPosForTests + xLocalX * (xCollBB.MaxX - s_fAllowanceFromMetric) + xLocalZ * fAddon - xLocalDown * s_fAllowanceFromMetric;
        Asura_LOS_InputData xLOSStairs(xStartPos, xLocalDown, m_xOwner.GetGuid(), 3.0f * s_fAllowanceFromMetric);
        xLOSStairs.m_uPolyFlagsToTestFor = 8192;
        xLOSStairs.m_uPolyFlagsToIgnore = 0;
        const Asura_LOS_OutputData *pxLOSOutput = Asura_LOS::TestAgainstEnvironment(&xLOSStairs);
        if (pxLOSOutput->m_bHitEnvironment)
        {
            bIgnoreZ = true;
        }
        else
        {
            xLOSStairs.m_xOrigin = m_xPosForTests + xLocalX * (xCollBB.MinX + s_fAllowanceFromMetric) + xLocalZ * fAddon - xLocalDown * s_fAllowanceFromMetric;
            const Asura_LOS_OutputData *pxLOSOutput2 = Asura_LOS::TestAgainstEnvironment(&xLOSStairs);
            if (pxLOSOutput2->m_bHitEnvironment)
            {
                bIgnoreZ = true;
            }
        }


        if (!bIgnoreZ)
        {
            fAddon = xInput.z > 0.0f ? s_fProneElbowOffset + s_fAllowanceFromMetric : s_fProneAnkleOffset - s_fAllowanceFromMetric;
            xStartPos = m_xPosForTests + xLocalX * (xCollBB.MaxX - s_fAllowanceFromMetric) + xLocalZ * fAddon - xLocalDown * s_fAllowanceFromMetric;
            fDist = DistanceToObject(xStartPos, s_fProneHeightCheck, xLocalDown, 0.0f, false, &xNormal);
            if (fDist != fINVALID_MEASUREMENT && -xNormal.y >= fCosAngleLimit)
            {
                xStartPos = m_xPosForTests + xLocalX * (xCollBB.MinX + s_fAllowanceFromMetric) + xLocalZ * fAddon - xLocalDown * s_fAllowanceFromMetric;
                fDist = DistanceToObject(xStartPos, s_fProneHeightCheck, xLocalDown, 0.0f, false, &xNormal);
                if (fDist == fINVALID_MEASUREMENT || -xNormal.y < fCosAngleLimit)
                {
                    bIgnoreZ = true;
                }
            }
            else
            {
                bIgnoreZ = true;
            }
        }
    }

    xNormal.Zero();

    if (xInput.x != 0.0f)
    {

        float fAddon = xInput.x > 0.0f ? xCollBB.MaxX + s_fAllowanceFromMetric : xCollBB.MinX - s_fAllowanceFromMetric;
        xStartPos = m_xPosForTests + xLocalX * fAddon + xLocalZ * xCollBB.MaxZ - xLocalDown * s_fAllowanceFromMetric;
        Asura_LOS_InputData xLOSStairs(xStartPos, xLocalDown, m_xOwner.GetGuid(), 3.0f * s_fAllowanceFromMetric);
        xLOSStairs.m_uPolyFlagsToTestFor = 8192;
        xLOSStairs.m_uPolyFlagsToIgnore = 0;
        const Asura_LOS_OutputData *pxLOSOutput = Asura_LOS::TestAgainstEnvironment(&xLOSStairs);
        if (pxLOSOutput->m_bHitEnvironment)
        {
            bIgnoreX = true;
        }
        else
        {
            xLOSStairs.m_xOrigin = m_xPosForTests + xLocalX * fAddon + xLocalZ * xCollBB.MinZ - xLocalDown * s_fAllowanceFromMetric;
            const Asura_LOS_OutputData *pxLOSOutput2 = Asura_LOS::TestAgainstEnvironment(&xLOSStairs);
            if (pxLOSOutput2->m_bHitEnvironment)
            {
                bIgnoreX = true;
            }
        }


        if (!bIgnoreX)
        {
            xStartPos = m_xPosForTests + xLocalX * fAddon + xLocalZ * xCollBB.MaxZ - xLocalDown * s_fAllowanceFromMetric;
            fDist = DistanceToObject(xStartPos, s_fProneHeightCheck, xLocalDown, 0.0f, false, &xNormal);
            if (fDist != fINVALID_MEASUREMENT && -xNormal.y >= fCosAngleLimit)
            {
                xStartPos = m_xPosForTests + xLocalX * fAddon + xLocalZ * xCollBB.MinZ - xLocalDown * s_fAllowanceFromMetric;
                fDist = DistanceToObject(xStartPos, s_fProneHeightCheck, xLocalDown, 0.0f, false, &xNormal);
                if (fDist == fINVALID_MEASUREMENT || -xNormal.y < fCosAngleLimit)
                {
                    bIgnoreX = true;
                }
            }
            else
            {
                bIgnoreX = true;
            }
        }
    }

    if (!bIgnoreX)
    {
        xModifiedInput.x = xInput.x;
    }

    if (!bIgnoreZ)
    {
        xModifiedInput.z = xInput.z;
    }

    xInput = xModifiedInput;
}





// match: 0x0172B090
bool Sniper2_Actor_MoveTestsHandler::CanPlaceTrap(Asura_Vector_3 &xPos, Asura_Quat &xOri, Sniper2_InventoryItem_Trap::TrapType eType, const float fMaxWidth, float &fDepthOverride, float fPlacingDistance)
{
    s_uCurrentColour = 0xFFFFFFFF;

    fDepthOverride = 0.0f;
    Asura_Matrix_3x3 xOwnerOri;
    Asura_Maths::OrientationFromDirection(xOwnerOri, m_xLookDir);
    switch (eType)
    {
    case Sniper2_InventoryItem_Trap::SNIPER2_LANDMINE:
    case Sniper2_InventoryItem_Trap::SNIPER2_TRIPWIRE:
    case Sniper2_InventoryItem_Trap::SNIPER2_TNT:
    {

        Asura_Vector_3 xTargetPos = m_xPosForTests + m_xLookDir * fPlacingDistance;
        Asura_AVector3 xTestPos(xTargetPos);
        xTestPos.SetY(xTestPos.GetY() - dbg_fTrapPlacementMaxAllowedVerticalDisplacement);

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
        float fDist = fINVALID_MEASUREMENT;
        if (xNormal.Magnitude() != 0.0f)
        {
            fDist = xMoveResults.GetAllowedDisplacement().Magnitude();
        }




        if (dbg_fTrapPlacementMaxAllowedVerticalDisplacement * 2.0f > fDist)
        {
            xPos = xTargetPos;
            xPos.y += fDist - dbg_fTrapPlacementMaxAllowedVerticalDisplacement;

            Asura_Maths::OrientationFromNormalAndDirection(xOwnerOri, xNormal, m_xLookDir);
            xOri.FromMatrix(xOwnerOri);
            return true;
        }
        else
        {

            return false;
        }
    }
    default:
        break;
    }
    return false;


}


// match: 0x0172B530
bool Sniper2_Actor_MoveTestsHandler::CheckAlaHalfLifePlacement(Asura_Vector_3 &xPos, Asura_Quat &xOri, const float fMaxWidth, float &fDepthOverride, float fPlacingDistance)
{

    Asura_Vector_3 xCamPos;
    Asura_Matrix_3x3 xCamOri;
    Asura_Matrix_3x3 xOwnerOri;
    Asura_Maths::OrientationFromDirection(xOwnerOri, m_xFacingDir);
    Asura_Vector_3 xEnvNormal(0.0f, 0.0f, 0.0f);

    m_xOwner.GetCameraPosAndOri(xCamPos, xCamOri);

    const Asura_Vector_3 xCamDir(xCamOri.e13, xCamOri.e23, xCamOri.e33);
    Asura_Vector_3 xStartPos;

    const unsigned short uBackup = m_uExtraFlagsToIgnore;
    m_uExtraFlagsToIgnore = 2;


    float fDist = DistanceToObject(xCamPos, fTRIPE_MINE_LOOKAHEAD, xCamDir, 0.0f, false, &xEnvNormal);

    if (fDist <= fTRIPE_MINE_LOOKAHEAD)
    {
        Asura_Vector_3 xWireDir;
        Asura_Matrix_3x3 xMineOri;

        if (-xEnvNormal.y < 0.985f)
        {

            xWireDir = xEnvNormal;
            Asura_Maths::OrientationFromDirection(xMineOri, xEnvNormal);
            xStartPos = xCamPos + Asura_Vector_3(xCamOri.e13, xCamOri.e23, xCamOri.e33) * (fDist - s_fTripMineWidth);
        }
        else
        {

            xMineOri = xOwnerOri;
            xWireDir = Asura_Vector_3(xMineOri.e13, 0.0f, xMineOri.e33);
            xWireDir.Normalise();
            Asura_Maths::OrientationFromNormalAndDirection(xMineOri, xEnvNormal, xWireDir);
            xStartPos = xCamPos + Asura_Vector_3(xCamOri.e13, xCamOri.e23, xCamOri.e33) * fDist;
        }


        Asura_Vector_3 xWireOffset = Asura_Vector_3(xMineOri.e12, xMineOri.e22, xMineOri.e32) * -s_fTripMineHookHeight;
        xStartPos += xWireOffset;


        Asura_Vector_3 xDiff = xStartPos - m_xPosForTests;
        xDiff.y = 0.0f;

        if (xDiff.Magnitude() > fPlacingDistance)
        {

            return false;
        }
        else
        {
            float fHeight = m_xPosForTests.y - xStartPos.y;


            if ((m_bCrouched && fHeight > s_fCrouchHeight + fARM_RAISED_ADDON) || (m_bStandUp && fHeight > s_fStandingHeight + fARM_RAISED_ADDON) || fHeight < -2.0f * s_fAllowanceFromMetric)
            {

                return false;
            }
        }


        fDist = DistanceToObject(xStartPos, fMaxWidth, xWireDir, 0.0f, false, NULL);
        if (fDist <= fMaxWidth)
        {
            xPos = xStartPos - xWireOffset;
            fDepthOverride = fDist;
            xOri.FromMatrix(xMineOri);
            m_uExtraFlagsToIgnore = uBackup;
            return true;
        }
    }

    m_uExtraFlagsToIgnore = uBackup;
    return false;
}


// match: 0x0172BC00
bool Sniper2_Actor_MoveTestsHandler::CanDoProneToCrouchOrStand(bool bGoToStand)
{
    m_xDirForTests = m_xLookDir;
    Asura_Maths::OrientationFromDirection(m_xOriForTests, m_xDirForTests);
    m_uExtraFlagsToIgnore = 0;

    unsigned int uPostureID = 0;

    if (bGoToStand)
    {
        uPostureID = 0xD1FC336F;
    }
    else
    {
        uPostureID = 0x49FB7D25;
    }

    const Sniper2_Collision_Descriptor *pxDesc = Sniper2_Collision_Descriptor::GetDataByHash(uPostureID);
    const Asura_Collision_Box *pxCollBox = pxDesc ? pxDesc->GetCollisionBox() : NULL;
    if (!pxCollBox) return false;

    Asura_Bounding_Box xStanceTestBB = pxCollBox->GetBoundingBox();
    xStanceTestBB.MaxY = dbg_fProneHeight;

    if (!IsVolumeFree(xStanceTestBB, m_xPosForTests, m_xOriForTests, true, false, true))
    {

        return false;
    }
    else
    {

        m_xMovePosition = m_xPosForTests;
        if (bGoToStand)
        {
            m_eMoveType = SNIPER2_TO_STAND;
        }
        else
        {
            m_eMoveType = SNIPER2_TO_CROUCH;
        }

        m_xMoveDirection = m_xDirForTests;
        return true;
    }
}
// match: 0x0172BE20
bool Sniper2_Actor_MoveTestsHandler::CanDoCrouchToStand()
{
    m_xDirForTests = m_xLookDir;
    if (m_bOwnerIsInCover)
    {
        m_xDirForTests = m_xFacingDir;
    }

    Asura_Maths::OrientationFromDirection(m_xOriForTests, m_xDirForTests);
    m_uExtraFlagsToIgnore = 0;

    const Sniper2_Collision_Descriptor *pxDesc = Sniper2_Collision_Descriptor::GetDataByHash(0xD1FC336F);
    const Asura_Collision_Box *pxCollBox = pxDesc ? pxDesc->GetCollisionBox() : NULL;
    if (!pxCollBox) return false;

    Asura_Bounding_Box xStanceTestBB = pxCollBox->GetBoundingBox();
    xStanceTestBB.MaxY = -s_fCrouchHeight + s_fAllowanceFromMetric;

    if (IsVolumeFree(xStanceTestBB, m_xPosForTests, m_xOriForTests, true, false, true))
    {

        if (m_eMoveSpeedForTests == SNIPER2_MOVESPEED_MEDIUM)
        {
            m_xMoveDirection = m_xMovingDir;
            m_xMoveDirection.Normalise();
        }
        else
        {
            m_xMovePosition = m_xPosForTests;
            m_xMoveDirection = m_xDirForTests;
        }

        m_eMoveType = SNIPER2_TO_STAND;
        return true;
    }
    else
    {

        return false;
    }
}


// match: 0x0172C080
bool Sniper2_Actor_MoveTestsHandler::CanDoStandToCrouch()
{
    m_xDirForTests = m_xLookDir;
    Asura_Maths::OrientationFromDirection(m_xOriForTests, m_xDirForTests);

    if (m_eMoveSpeedForTests == SNIPER2_MOVESPEED_MEDIUM)
    {
        m_xMoveDirection = m_xMovingDir;
        m_xMoveDirection.Normalise();
    }
    else
    {
        m_xMovePosition = m_xPosForTests;
        m_xMoveDirection = m_xDirForTests;
    }

    m_eMoveType = SNIPER2_TO_CROUCH;
    return true;
}

// match: 0x0172C180
bool Sniper2_Actor_MoveTestsHandler::CanLieDown(Sniper2_ActorStance eStanceRequested)
{
    m_bForceNormalStandToProne = false;
    m_bForceNormalCollisionObject = false;
    m_uExtraFlagsToIgnore = 0;

    const Sniper2_Collision_Descriptor *pxDesc = Sniper2_Collision_Descriptor::GetDataByHash(0xF159DCE1);
    const Asura_Collision_Box *pxCollBox = pxDesc ? pxDesc->GetCollisionBox() : NULL;

    if (!pxCollBox) return false;

    Asura_Bounding_Box xPronePosture = pxCollBox->GetBoundingBox();
    float fAdjustment = 0.0f;

    Sniper2_InventoryWeapon_RangedWeapon *pxCurrentWeapon = m_xOwner.GetCurrentWeapon();
    if (pxCurrentWeapon && pxCurrentWeapon->GetWeaponType() == SNIPER2_WT_RPG)
    {

        return false;
    }

    if (eStanceRequested != SNIPER2_INCAPACITATED)
    {
        m_xDirForTests = m_xLookDir;
        if (m_xOwner.GetGroundType() == Sniper2_Actor_PhysicsObjectHandler::GT_ON_STAIRS)
        {
            return false;
        }


        if (m_xOwner.IsInCover(false) && !m_xOwner.IsEmergedFromCover())
        {
            m_xDirForTests = -m_xFacingDir;
            float fOffset = Asura_Maths::Max(Asura_Maths::Abs(xPronePosture.MinZ) - s_fDistanceToCover, 0.0f) + s_fAllowanceFromMetric;
            m_xPosForTests += m_xFacingDir * fOffset;
        }
    }
    else
    {

        m_xDirForTests = -m_xFacingDir;
    }

    float fFrontCheck;
    float fBackCheck;
    bool bIgnoreAdjustmentInMove = true;


    if (m_bStandUp && m_eMoveSpeedForTests == SNIPER2_MOVESPEED_MEDIUM && eStanceRequested != SNIPER2_INCAPACITATED)
    {
        if (m_xMovingDir * m_xDirForTests < 0.7f)
        {
            fFrontCheck = xPronePosture.MaxZ;
            fBackCheck = Asura_Maths::Abs(xPronePosture.MinZ);
        }
        else
        {


            fFrontCheck = s_fDiveToProneCheckDistance + xPronePosture.MaxZ;
            fBackCheck = 0.0f;
        }
    }
    else if (eStanceRequested == SNIPER2_INCAPACITATED)
    {

        fFrontCheck = xPronePosture.MaxZ - xPronePosture.MinZ;
        fBackCheck = 0.0f;
    }
    else
    {

        fFrontCheck = xPronePosture.MaxZ;
        fBackCheck = Asura_Maths::Abs(xPronePosture.MinZ);
    }

    if (eStanceRequested == SNIPER2_PRONE)
    {




        if (DistanceToObject(m_xPosForTests - Asura_Vector_3(0.0f, fCODE_METRIC_SAFETY, 0.0f), s_fProneHeightCheck, Asura_Vector_3(0.0f, 1.0f, 0.0f), 8192, m_xOwnerPhysHandle, 0.0f, false, NULL) == fINVALID_MEASUREMENT)
        {
            return false;
        }
    }

    fAdjustment = ProneCollisionTest(fFrontCheck, m_xDirForTests, eStanceRequested);

    if (fAdjustment < 2.0f * fCODE_METRIC_SAFETY)
    {
        fAdjustment = 0.0f;
    }




    if (fAdjustment > 0.0f)
    {
        m_bForceNormalStandToProne = true;
        if (fFrontCheck - fAdjustment < xPronePosture.MaxZ)
        {
            fFrontCheck -= fAdjustment;
            fAdjustment = xPronePosture.MaxZ - fFrontCheck;
            fBackCheck = Asura_Maths::Abs(xPronePosture.MinZ) + fAdjustment;
        }
        else
        {
            fFrontCheck = xPronePosture.MaxZ;
            fBackCheck = Asura_Maths::Abs(xPronePosture.MinZ);
            fAdjustment = 0.0f;
        }
    }

    float fMoreAdjustment = 0.0f;
    if (fBackCheck > 0.0f)
    {
        fMoreAdjustment = ProneCollisionTest(fBackCheck, -m_xDirForTests, eStanceRequested);
        if (fMoreAdjustment < 2.0f * fCODE_METRIC_SAFETY)
        {
            fMoreAdjustment = 0.0f;
        }

        if (fMoreAdjustment > 0.0f)
        {
            if (fAdjustment > 0.0f)
            {
                if (m_xOwner.IsPlayer() && eStanceRequested == SNIPER2_INCAPACITATED)
                {
                    m_bForceNormalCollisionObject = true;
                }
                else
                {
                    return false;
                }
            }
            else
            {
                fAdjustment = -fMoreAdjustment;
                fFrontCheck += fMoreAdjustment;
                fBackCheck -= fMoreAdjustment;
            }
        }
    }

    if (eStanceRequested == SNIPER2_PRONE)
    {
        m_uExtraFlagsToIgnore |= 8192;
    }

    Asura_Vector_3 xBoxNormal(0.0f, -1.0f, 0.0f);

    DistanceToObject(m_xPosForTests - Asura_Vector_3(0.0f, s_fAllowanceFromMetric, 0.0f), 2.0f * s_fAllowanceFromMetric, Asura_Vector_3(0.0f, 1.0f, 0.0f), 0.0f, false, &xBoxNormal);
    Asura_Matrix_3x3 xNewOri;
    Asura_Maths::OrientationFromNormalAndDirection(xNewOri, xBoxNormal, m_xDirForTests);
    Asura_Vector_3 xMovementDir(xNewOri.e13, xNewOri.e23, xNewOri.e33);

    if (!ProneFloorVerification(m_xPosForTests, xMovementDir, xBoxNormal, fFrontCheck, &fMoreAdjustment))
    {
        m_bForceNormalStandToProne = true;


        if (fFrontCheck - fMoreAdjustment < xPronePosture.MaxZ)
        {
            bIgnoreAdjustmentInMove = false;
            if (eStanceRequested != SNIPER2_INCAPACITATED)
            {
                fMoreAdjustment = xPronePosture.MaxZ - (fFrontCheck - fMoreAdjustment);
            }
            fAdjustment += fMoreAdjustment;
            fBackCheck += fMoreAdjustment;
        }
        else
        {

            fFrontCheck = xPronePosture.MaxZ;
            fBackCheck = Asura_Maths::Abs(xPronePosture.MinZ);
            fAdjustment = 0.0f;
        }
    }
    else
    {
        m_xMovePosition.Zero();
    }




    if (fBackCheck > 0.0f)
    {
        fMoreAdjustment = 0.0f;
        if (!ProneFloorVerification(m_xPosForTests, -xMovementDir, xBoxNormal, fBackCheck, &fMoreAdjustment))
        {
            bIgnoreAdjustmentInMove = false;

            if (!m_bForceNormalStandToProne)
            {
                if (!ProneFloorVerification(m_xPosForTests, xMovementDir, xBoxNormal, fFrontCheck + fMoreAdjustment, NULL))
                {
                    if (m_xOwner.IsPlayer() && eStanceRequested == SNIPER2_INCAPACITATED)
                    {
                        m_bForceNormalCollisionObject = true;
                    }
                    else
                    {
                        return false;
                    }
                }
                else
                {
                    fAdjustment -= fMoreAdjustment;
                }
            }
            else if (m_xOwner.IsPlayer() && eStanceRequested == SNIPER2_INCAPACITATED)
            {


                m_bForceNormalCollisionObject = true;
            }
            else
            {
                return false;
            }
        }


        if (!m_bForceNormalCollisionObject)
        {


            xBoxNormal.Normalise();
            Asura_Maths::OrientationFromNormalAndDirection(xNewOri, xBoxNormal, m_xDirForTests);
            xMovementDir = xNewOri.GetColumn2();
            Asura_Vector_3 xBoxPos = m_xPosForTests + xMovementDir * (fFrontCheck - fAdjustment) + xBoxNormal * s_fAllowanceFromMetric;
            if (eStanceRequested != SNIPER2_INCAPACITATED)
            {
                xBoxPos -= xMovementDir * xPronePosture.MaxZ;
            }

            m_uExtraFlagsToIgnore = 0;


            if (!IsVolumeFree(xPronePosture, xBoxPos, xNewOri, true, false, true))
            {

                if (m_xOwner.IsPlayer() && eStanceRequested == SNIPER2_INCAPACITATED)
                {
                    m_bForceNormalCollisionObject = true;
                }
                else
                {
                    return false;
                }
            }
        }
    }

    m_xMoveDirection = m_xDirForTests;
    m_xMovePosition = m_xPosForTests - xMovementDir * fAdjustment;
    if (m_bForceNormalCollisionObject)
    {
        m_xMovePosition = m_xPosForTests;
    }
    else if (bIgnoreAdjustmentInMove)
    {
        m_xMovePosition.Zero();
    }

    if (eStanceRequested == SNIPER2_INCAPACITATED)
    {
        m_eMoveType = SNIPER2_TO_INCAPACITATED;
    }
    else
    {
        if (m_xOwner.IsInCover(false))
        {
            m_xCoverMovePosition = m_xMovePosition;
            m_eCoverMoveType = SNIPER2_EXIT_COVER;
        }
        m_eMoveType = SNIPER2_TO_PRONE;
    }
    return true;
}
// match: 0x0172D080
float Sniper2_Actor_MoveTestsHandler::ProneCollisionTest(float fDistanceCheck, Asura_Vector_3 xTestDir, Sniper2_ActorStance eStance)
{
    float fDistAdjust = 0.0f;
    Asura_OBB xOBB(s_fAllowanceFromMetric);
    Asura_Matrix_3x3 xTestOri;
    Asura_Maths::OrientationFromDirection(xTestOri, xTestDir);
    xOBB.SetOrientation(Asura_AMatrix3x3(xTestOri));
    Asura_AVector3 xStart(m_xPosForTests);
    xStart.SetY(xStart.GetY() - 2.0f * s_fAllowanceFromMetric);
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


    if (xMovementVector.Magnitude() < fDistanceCheck)
    {
        fDistAdjust = fDistanceCheck - xMovementVector.Magnitude();
        Asura_Matrix_3x3 xOri;


        while (-xMoveResults.GetLastCollisionNormal().GetY() > Asura_Maths::Cosine(s_fSlopeAngleLimit) && fDistAdjust > 2.0f * fCODE_METRIC_SAFETY && (!(xMoveResults.GetLastCollisonFaceFlags() & 8192) || eStance == SNIPER2_INCAPACITATED))
        {
            Asura_AVector3 xNewStart(xEndPos);
            Asura_Vector_3 xNewDir(xMoveResults.GetLastCollisionNormal());
            Asura_Maths::OrientationFromNormalAndDirection(xOri, xNewDir, xTestDir);
            xNewDir = Asura_Vector_3(xOri.e13, xOri.e23, xOri.e33);
            xNewStart.SetY(xNewStart.GetY() - s_fAllowanceFromMetric);
            xMoveQuery.SetStartPosition(xNewStart);
            xMoveQuery.SetDisplacement(Asura_AVector3(xNewDir * fDistAdjust));
            Asura_Physics_MovementQuery_Results xSecondResults(xMoveQuery);
            xEndPos = Asura_Vector_3(xSecondResults.GetEndPosition());
            xMovementVector = Asura_Vector_3(xSecondResults.GetAllowedDisplacement());
            fDistAdjust -= xMovementVector.Magnitude();
        }
    }

    return fDistAdjust;
}

// match: 0x0172D6C0
bool Sniper2_Actor_MoveTestsHandler::ProneFloorVerification(const Asura_Vector_3 &xStartPos, const Asura_Vector_3 &xStartDir, Asura_Vector_3 &xInOutFloorNormal, float fDistCheck, float *pfAdjustment)
{
    return Sniper2_Actor_MoveTestsHandler::ProneFloorVerification(xStartPos, xStartDir, m_xDirForTests, m_uExtraFlagsToIgnore, m_xOwnerPhysHandle, xInOutFloorNormal, fDistCheck, pfAdjustment);
}






// match: 0x0172D750
bool Sniper2_Actor_MoveTestsHandler::ProneFloorVerification(const Asura_Vector_3 &xStartPos, const Asura_Vector_3 &xStartDir, const Asura_Vector_3 &xTestDir, unsigned short usFlagsToIgnore, int xHandle, Asura_Vector_3 &xInOutFloorNormal, float fDistCheck, float *pfAdjustment)
{
    int iNumIterations = 0;
    float fCheck = fDistCheck;
    while (fCheck > 0.0f)
    {
        fCheck -= fDistToIncrementIterations;
        iNumIterations++;
    }

    iNumIterations = Asura_Maths::ClampToRange(iNumIterations, 2, dbg_iLengthIterations);
    Asura_Vector_3 xTestPos(xStartPos);
    Asura_Vector_3 xMovementDir(xStartDir);
    Asura_Vector_3 xFloorNormal(0.0f, -1.0f, 0.0f);
    Asura_Matrix_3x3 xNewOri;
    Asura_Maths::OrientationFromDirection(xNewOri, xTestDir);
    Asura_Vector_3 xLookLeft(xNewOri.e11, xNewOri.e21, xNewOri.e31);
    float fLengthStepCheck = fDistCheck / static_cast<float>(iNumIterations);
    float fHeight = 0.0f;
    float fHeightCheckOffset = Asura_Maths::Max(dbg_fProneTestwidth, fLengthStepCheck);

    for (int i = 0; i < iNumIterations; i++)
    {
        Asura_Vector_3 xLocalNormal(0.0f, 0.0f, 0.0f);
        Asura_Vector_3 xSideVector(0.0f, 0.0f, 0.0f);
        xTestPos += xMovementDir * fLengthStepCheck;
        Asura_Vector_3 xLocalTestPos;
        for (int j = 0; j < 2; j++)
        {
            xLocalTestPos = xTestPos + xLookLeft * (static_cast<float>(j * 2) * dbg_fProneTestwidth - dbg_fProneTestwidth);
            xLocalTestPos.y -= fHeightCheckOffset;
            fHeight = DistanceToObject(xLocalTestPos, 2.0f * fHeightCheckOffset, Asura_Vector_3(0.0f, 1.0f, 0.0f), usFlagsToIgnore, xHandle, 0.0f, false, &xFloorNormal);
            if (fHeight > 2.0f * fHeightCheckOffset)
            {
                if (pfAdjustment)
                {
                    *pfAdjustment = static_cast<float>(iNumIterations - i) * fLengthStepCheck;
                }
                return false;
            }
            else
            {
                xLocalNormal += xFloorNormal;
                xLocalTestPos.y += fHeight;
                xSideVector += xLocalTestPos * (1.0f - static_cast<float>(j * 2));
            }
        }


        xTestPos.y = xSideVector.y / 2.0f + xLocalTestPos.y;

        xLocalNormal.Normalise();
        xSideVector.Normalise();
        float fRollAngle = Asura_Maths::ArcSine(-xSideVector.GetY());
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
void Sniper2_Actor_MoveTestsHandler::ForceStanceMove(Sniper2_ActorStance eStance)
{
    m_xMoveDirection = m_xFacingDir;
    m_xMovePosition = m_xPosForTests;
    m_eCoverMoveType = SNIPER2_NONE;
    switch (eStance)
    {
    case SNIPER2_CROUCH:
    {
        m_eMoveType = SNIPER2_TO_CROUCH;
        break;
    }

    case SNIPER2_PRONE:
    {
        m_eMoveType = SNIPER2_TO_PRONE;
        break;
    }

    case SNIPER2_STAND:
    {
        m_eMoveType = SNIPER2_TO_STAND;
        break;
    }

    case SNIPER2_INCAPACITATED:
    {
        m_eMoveType = SNIPER2_TO_INCAPACITATED;
        break;
    }

    default:
    {
        ASURA_ASSERT(false, "Forcing a move stance with invalid stance given as a parameter");
        m_eMoveType = SNIPER2_NONE;
    }
    }

}
// match: 0x0172DFB0
Sniper2_MovementSpeed Sniper2_Actor_MoveTestsHandler::CanMoveInDir(const Asura_Vector_3 &xDir, Sniper2_MovementSpeed eInputSpeed, Asura_Vector_3 *pxOutputDir)
{
    return CanMoveInDir(xDir, eInputSpeed, s_fLookAheadDistance, pxOutputDir);
}
// data: 0x01E67EFC
static float dbg_fNormalDirVsInputDirAngle = Asura_Maths::DegToRad(80.0f);
static float dbg_fSlopeDirVsInputDirAngle = Asura_Maths::DegToRad(15.0f);
// data: 0x01A399B0
static float dbg_fDropSprintThreshold = 0.8f;
// match: 0x0172E020
Sniper2_MovementSpeed Sniper2_Actor_MoveTestsHandler::CanMoveInDir(const Asura_Vector_3 &xDir, Sniper2_MovementSpeed eInputSpeed, float fLookDist, Asura_Vector_3 *pxOutputDir) {
    if (!m_xOwner.GetPhysicsObject()) return SNIPER2_MOVESPEED_IDLE;

    Asura_Physics_Object *pxPhys = m_xOwner.GetPhysicsObject();
    Asura_OBB xOBB(pxPhys->GetCollisionObject()->GetBoundingBox());
    xOBB.SetOrientation(Asura_AMatrix3x3(m_xOwner.GetCurrentOrientation()));
    Asura_AVector3 xDisplacement(xDir * fLookDist);
    Asura_AVector3 xStart(m_xPosForTests);

    xStart += xOBB.GetCentre() * xOBB.GetOrientation();
    xOBB.SetCentre(Asura_Maths::ZeroAVector3);

    Asura_Physics_MovementQuery xMoveQuery(xStart, xDisplacement, xOBB, Asura_Physics_MovementQuery::ASURA_PMQCP_SPHERESTACK, 4, true, false, false, false, true, false, 0xFFFFFFFF, 0xFFFFFFFF);
    xMoveQuery.SetHandleToIgnore(m_xOwnerPhysHandle);
    xMoveQuery.SetFlagsToIgnore(s_usBaseFlagsIgnore);


    xMoveQuery.SetCollideWithStaticObjects(true);
    xMoveQuery.SetCollideWithExternalControlObjects(true);

    xMoveQuery.SetCollideWithEnvironment(true);
    xMoveQuery.SetStopAtFirstCollision(false);


    xMoveQuery.SetIgnoreInitialOverlapIfMovingAway(true);

    xMoveQuery.SetCollisionGroupsToCollideWith(0xFFFFFFE7);

    Asura_Physics_MovementQuery_Results xMoveResults(xMoveQuery);
    Asura_Vector_3 xAllowedMovement(xMoveResults.GetAllowedDisplacement());
    float fHeightChange = -xAllowedMovement.GetY();
    Asura_Vector_3 xHorizontalMovement(xAllowedMovement.x, 0.0f, xAllowedMovement.z);
    xHorizontalMovement.Normalise();
    float fDist = xAllowedMovement.Normalise();


    if (xMoveResults.GetLastCollisionNormal().MagnitudeSquared() != 0.0f)
    {


        if ((xAllowedMovement * xDir >= dvs_fSniper2_MinDeflectionDPForThreshold && fDist < dvs_fSniper2_ForwardMovementThreshold) || fDist < dvs_fSniper2_DeflectedMovementThreshold)
        {
            return SNIPER2_MOVESPEED_IDLE;
        }
        if (xHorizontalMovement * xDir < dvs_fSniper2_MaxDeflectionDP)
        {
            return SNIPER2_MOVESPEED_IDLE;
        }
        else if (xHorizontalMovement * xDir < dvs_fSniper2_MaxDeflectionDPSlow)
        {
            return SNIPER2_MOVESPEED_SLOW;
        }

        if (pxOutputDir)
        {
            *pxOutputDir = xAllowedMovement;
        }

        float fSlopeAngle = Asura_Maths::ArcSine(fHeightChange / fDist);

        if (fSlopeAngle > s_fSlopeAngleLimit)
        {
            return SNIPER2_MOVESPEED_SLOW;
        }


        if (eInputSpeed == SNIPER2_MOVESPEED_FAST && xHorizontalMovement * xDir < dvs_fSniper2_MinSprintDeflectionDP)
        {
            return SNIPER2_MOVESPEED_SLOW;
        }
    }

    return eInputSpeed;
}


// match: 0x0172E710
bool Sniper2_Actor_MoveTestsHandler::CanSprint()
{
    Asura_Vector_3 xVelDir;

    if (m_eMoveSpeedForTests == SNIPER2_MOVESPEED_FAST)
    {
        return CanMoveInDir(m_xMovingDir, SNIPER2_MOVESPEED_FAST, s_fSprintLookDistance, NULL) == SNIPER2_MOVESPEED_FAST;
    }
    else
    {
        return CanMoveInDir(m_xFacingDir, SNIPER2_MOVESPEED_FAST, s_fSprintLookDistance, NULL) == SNIPER2_MOVESPEED_FAST;
    }
}

// data: 0x01A399C8
static float dbg_fPickUpBodyFallbackMaxDistanceSquared = 0.25f;
// data: 0x01A399CC
static float dbg_fChairHeight = 1.0f;

// data: 0x01A399B4
static float dbg_fResuscitateDistance_FloorPlane = 2.0f;
// data: 0x01A399B8
static float dbg_fResuscitateDistance_Height = 1.0f;
// data: 0x01A399BC
static float dbg_fResuscitateCosAngle = 0.5f;
// data: 0x01A399C0
static float dbg_fResuscitateLOSTestYOffset_Owner = 0.7f;
// data: 0x01A399C4
static float dbg_fResuscitateLOSTestYOffset_Buddy = 0.5f;

// match: 0x0172E820
bool Sniper2_Actor_MoveTestsHandler::CheckResuscitation(const Sniper2_ClientEntity_Actor &xTarget, const bool bAlreadyResuscitating)
{
    Asura_Vector_3 xOwnerPos(m_xOwner.GetCurrentPosition());
    Asura_Vector_3 xTeamMatePos(xTarget.GetCurrentPosition());

    Asura_Vector_3 xVectorToIncapacitatedTeamMate = xTeamMatePos - xOwnerPos;
    Asura_Vector_3 xFloorPlaneVector(xVectorToIncapacitatedTeamMate.x, 0.0f, xVectorToIncapacitatedTeamMate.z);


    const float fFlatOffsetSquared = xFloorPlaneVector.MagnitudeSquared();


    if (Asura_Maths::Abs(xVectorToIncapacitatedTeamMate.y) <= dbg_fResuscitateDistance_Height && fFlatOffsetSquared <= dbg_fResuscitateDistance_FloorPlane * dbg_fResuscitateDistance_FloorPlane)
    {

        bool bAnglePassed = bAlreadyResuscitating;
        if (!bAlreadyResuscitating)
        {

            if (fFlatOffsetSquared <= 9.99999975e-06f)
            {
                bAnglePassed = true;
            }
            else
            {

                xFloorPlaneVector.Normalise();
                float fTheta = m_xLookDir * xFloorPlaneVector;

                bAnglePassed = fTheta >= dbg_fResuscitateCosAngle;
            }
        }

        if (bAnglePassed)
        {






            Asura_Vector_3 xOwnerChest(xOwnerPos);
            xOwnerChest.y -= dbg_fResuscitateLOSTestYOffset_Owner;
            Asura_Vector_3 xBuddyChest(xTeamMatePos);
            xBuddyChest.y -= dbg_fResuscitateLOSTestYOffset_Buddy;
            Asura_Vector_3 xDirection = xBuddyChest - xOwnerChest;
            const float fDistance = xDirection.Normalise();

            Asura_LOS_InputData xInput(xOwnerChest, xDirection, m_xOwner.GetGuid(), fDistance, false);
            const Asura_LOS_OutputData *pxOutput = Asura_LOS::TestAgainstEverything(&xInput);


            if (!pxOutput->m_bHitEnvironment && (pxOutput->m_uHitEntity == xTarget.GetGuid() || pxOutput->m_uHitEntity == 0))
            {
                m_eMoveType = SNIPER2_RESUSCITATE;
                return true;
            }
        }
    }


    m_eMoveType = SNIPER2_NONE;
    return false;
}
// match: 0x0172ECE0
bool Sniper2_Actor_MoveTestsHandler::CheckSearchCorpse(const Asura_Vector_3 &xMoveDir)
{
    m_eMoveType = SNIPER2_SEARCH_CORPSE;
    m_xMoveDirection = xMoveDir;
    return true;
}
// match: 0x0172ED50
bool Sniper2_Actor_MoveTestsHandler::CheckUseCrate(const Asura_Vector_3 &xMoveDir)
{
    m_eMoveType = SNIPER2_USE_CRATE;
    m_xMoveDirection = xMoveDir;
    return true;
}

// match: 0x0172EDC0
void Sniper2_Actor_MoveTestsHandler::CheckTurret() {
    Asura_Hashed_List_It<Sniper2_ClientEntity_Turret> xTurretIt(Sniper2_ClientEntity_Turret::GetList(), true);
    while (!xTurretIt.Done())
    {
        Sniper2_ClientEntity_Turret *pxTurret = xTurretIt.GetCurrent();

        if (pxTurret && !pxTurret->IsDead() && !pxTurret->IsOccupied())
        {
            Asura_Vector_3 xOwnerPos(m_xOwner.GetCurrentPosition());
            Asura_Vector_3 xTurretPos(pxTurret->GetCurrentPosition());
            Asura_Matrix_3x3 xTurretOri(pxTurret->GetCurrentOrientation());
            Asura_Vector_3 xTurretFacing(xTurretOri.e13, xTurretOri.e23, xTurretOri.e33);
            xTurretPos += xTurretFacing * dvs_fTurretTestOffset;

            Asura_Vector_3 xDir = xTurretPos - xOwnerPos;
            float fDistance = xDir.Normalise();




            if (fDistance <= s_fTurretMaxDistance + dvs_fTurretTestOffset && xDir * xTurretFacing > Asura_Maths::Cosine(s_fTurretBehindAngle) && m_xLookDir * xDir > Asura_Maths::Cosine(s_fTurretFacingAngle))
            {

                Asura_OBB xOBB(2.0f * s_fAllowanceFromMetric);
                Asura_AVector3 xStart(xOwnerPos);
                xStart.SetY(xStart.GetY() - (xOBB.GetHalfExtentY() + s_fAllowanceFromMetric));
                Asura_AVector3 xDisplacement(xDir * (fDistance - dvs_fTurretTestOffset));
                Asura_Physics_MovementQuery xMoveQuery(xStart, xDisplacement, xOBB, Asura_Physics_MovementQuery::ASURA_PMQCP_SPHERE, 4, true, false, false, false, true, false, 0xFFFFFFFF, 0xFFFFFFFF);
                xMoveQuery.SetHandleToIgnore(m_xOwnerPhysHandle);
                xMoveQuery.SetSecondHandleToIgnore(pxTurret->GetPhysicsObjectHandle());
                xMoveQuery.SetCollideWithStaticObjects(true);
                xMoveQuery.SetCollideWithDynamicObjects(true);
                xMoveQuery.SetCollideWithActorObjects(true);
                xMoveQuery.SetCollideWithExternalControlObjects(true);
                xMoveQuery.SetCollideWithEnvironment(true);
                xMoveQuery.SetFlagsToIgnore(s_usBaseFlagsIgnore);
                Asura_Physics_MovementQuery_Results xMoveResults(xMoveQuery);

                if (xMoveResults.GetLastCollisionNormal().Magnitude() == 0.0f)
                {

                    const Sniper2_Collision_Descriptor *pxDesc = Sniper2_Collision_Descriptor::GetDataByHash(0xD1FC336F);
                    if (pxDesc && pxDesc->GetCollisionBox())
                    {
                        Asura_Bounding_Box xPostureBox = pxDesc->GetCollisionBox()->GetBoundingBox();
                        xPostureBox.MaxY -= s_fAllowanceFromMetric;
                        xOBB = Asura_OBB(xPostureBox, Asura_AMatrix3x3(pxTurret->GetCurrentOrientation()));
                        xMoveQuery.SetOBB(xOBB);
                        xMoveQuery.SetStartPosition(Asura_AVector3(pxTurret->GetCurrentPosition()));
                        xMoveQuery.SetDisplacement(Asura_AVector3(xTurretFacing * fCODE_METRIC_SAFETY));
                        xMoveQuery.SetFlagsToIgnore(s_usBaseFlagsIgnore);
                        xMoveQuery.SetCollisionProxy(Asura_Physics_MovementQuery::ASURA_PMQCP_OBB);
                        xMoveResults = Asura_Physics_MovementQuery_Results(xMoveQuery);


                        ShowTestVolume(pxDesc->GetCollisionBox()->GetBoundingBox(), pxTurret->GetCurrentPosition(), pxTurret->GetCurrentOrientation());


                        if (xMoveResults.GetAllowedDisplacement().Magnitude() == 0.0f)
                        {
                            return;
                        }
                    }

                    m_eMoveType = SNIPER2_MOUNT;
                    m_xMovePosition = pxTurret->GetCurrentPosition();
                    m_xMoveDirection = xTurretFacing;


                    m_bCanSkipTurretTest = true;
                    m_xOwner.SetTargetTurretGuid(pxTurret->GetGuid());
                    return;
                }
            }
        }
        xTurretIt.Next();
    }

    m_bCanSkipTurretTest = true;
    m_eMoveType = SNIPER2_NONE;
    m_xOwner.SetTargetTurretGuid(999);
}
// match: 0x0172F9D0
bool Sniper2_Actor_MoveTestsHandler::CanAIGoIncapacitated(Sniper2_ServerEntity_Actor *pxActor, Asura_Vector_3 &xTargetPos)
{
    if (!pxActor) return false;

    const Sniper2_Collision_Descriptor *pxDesc = Sniper2_Collision_Descriptor::GetDataByHash(0xF159DCE1);
    const Asura_Collision_Box *pxCollBox = pxDesc ? pxDesc->GetCollisionBox() : NULL;

    if (!pxCollBox) return false;

    Asura_Bounding_Box xPronePosture = pxCollBox->GetBoundingBox();
    float fAdjustment = 0.0f;

    Asura_OBB xOBB(s_fAllowanceFromMetric);
    Asura_Vector_3 xPosForTests(pxActor->GetPosition());
    Asura_Matrix_3x3 xOriForTests(pxActor->GetOrientation());
    Asura_Vector_3 xDirForTests(xOriForTests.e13, 0.0f, xOriForTests.e33);
    xDirForTests.Normalise();
    Asura_Maths::OrientationFromDirection(xOriForTests, xDirForTests);
    xOBB.SetOrientation(Asura_AMatrix3x3(xOriForTests));
    Asura_AVector3 xStart(xPosForTests);
    xStart.SetY(xStart.GetY() - 2.0f * s_fAllowanceFromMetric);


    float fBackCheck = xPronePosture.MaxZ - xPronePosture.MinZ;
    float fFrontCheck = 0.0f;

    Asura_AVector3 xDisplacement(-xDirForTests * fBackCheck);
    Asura_Physics_MovementQuery xMoveQuery(xStart, xDisplacement, xOBB, Asura_Physics_MovementQuery::ASURA_PMQCP_SPHERE, 4, true, false, false, false, true, false, 0xFFFFFFFF, 0xFFFFFFFF);
    xMoveQuery.SetHandleToIgnore(pxActor->GetPhysicsObjectHandle());
    xMoveQuery.SetCollideWithEnvironment(true);
    xMoveQuery.SetCollideWithActorObjects(true);
    xMoveQuery.SetCollideWithStaticObjects(true);
    xMoveQuery.SetCollideWithExternalControlObjects(true);

    Asura_Physics_MovementQuery_Results xMoveResults(xMoveQuery);
    Asura_Vector_3 xEndPos(xMoveResults.GetEndPosition());
    Asura_Vector_3 xMovementVector(xMoveResults.GetAllowedDisplacement());


    if (xMovementVector.Magnitude() < fBackCheck - fCODE_METRIC_SAFETY)
    {
        fAdjustment = fBackCheck - xMovementVector.Magnitude();
        Asura_Matrix_3x3 xOri;


        while (-xMoveResults.GetLastCollisionNormal().GetY() > Asura_Maths::Cosine(s_fSlopeAngleLimit) && fAdjustment > 2.0f * fCODE_METRIC_SAFETY)
        {
            Asura_AVector3 xNewStart(xEndPos);
            Asura_Vector_3 xNewDir(xMoveResults.GetLastCollisionNormal());
            Asura_Maths::OrientationFromNormalAndDirection(xOri, xNewDir, xDirForTests);
            xNewDir = Asura_Vector_3(xOri.e13, xOri.e23, xOri.e33);
            xNewStart.SetY(xNewStart.GetY() - s_fAllowanceFromMetric);
            xMoveQuery.SetStartPosition(xNewStart);
            xMoveQuery.SetDisplacement(Asura_AVector3(xNewDir * fAdjustment));
            Asura_Physics_MovementQuery_Results xSecondResults(xMoveQuery);
            xEndPos = Asura_Vector_3(xSecondResults.GetEndPosition());
            xMovementVector = Asura_Vector_3(xSecondResults.GetAllowedDisplacement());
            fAdjustment -= xMovementVector.Magnitude();
        }
    }

    if (fAdjustment < 2.0f * fCODE_METRIC_SAFETY)
    {
        fAdjustment = 0.0f;
    }

    Asura_Vector_3 xBoxNormal(0.0f, -1.0f, 0.0f);

    DistanceToObject(xPosForTests - Asura_Vector_3(0.0f, s_fAllowanceFromMetric, 0.0f), 2.0f * s_fAllowanceFromMetric, Asura_Vector_3(0.0f, 1.0f, 0.0f), 0, pxActor->GetPhysicsObjectHandle(), 0.0f, false, &xBoxNormal);
    Asura_Matrix_3x3 xNewOri;
    Asura_Maths::OrientationFromNormalAndDirection(xNewOri, xBoxNormal, -xDirForTests);
    Asura_Vector_3 xMovementDir(xNewOri.e13, xNewOri.e23, xNewOri.e33);
    float fMoreAdjustment = 0.0f;




    if (fAdjustment > 0.0f)
    {
        if (fBackCheck - fAdjustment < Asura_Maths::Abs(xPronePosture.MinZ))
        {
            fBackCheck -= fAdjustment;
            fAdjustment = Asura_Maths::Abs(xPronePosture.MinZ) - fBackCheck;
            fFrontCheck = xPronePosture.MaxZ + fAdjustment;
        }
        else
        {
            fBackCheck = Asura_Maths::Abs(xPronePosture.MinZ);
            fFrontCheck = xPronePosture.MaxZ;
            fAdjustment = 0.0f;
        }
    }

    bool bHasAlreadyFailed = false;

    if (!ProneFloorVerification(xPosForTests, xMovementDir, -xDirForTests, pxActor->GetFlagsToIgnore(), pxActor->GetPhysicsObjectHandle(), xBoxNormal, fBackCheck, &fMoreAdjustment))
    {
        if (fBackCheck - fMoreAdjustment < Asura_Maths::Abs(xPronePosture.MinZ))
        {
            if (fAdjustment == 0.0f)
            {
                fBackCheck -= fMoreAdjustment;
                fAdjustment = Asura_Maths::Abs(xPronePosture.MinZ) - fBackCheck;
                fFrontCheck = xPronePosture.MaxZ + fMoreAdjustment;
            }
            else
            {
                fAdjustment += fMoreAdjustment;
                fFrontCheck += fMoreAdjustment;
            }
            xTargetPos = xPosForTests - xMovementDir * fAdjustment;
        }
        else
        {

            fBackCheck = Asura_Maths::Abs(xPronePosture.MinZ);
            fFrontCheck = xPronePosture.MaxZ;
            fAdjustment = 0.0f;
        }
        bHasAlreadyFailed = true;
    }
    else
    {
        xTargetPos.Zero();
    }



    if (fFrontCheck > 0.0f)
    {
        fMoreAdjustment = 0.0f;

        if (!ProneFloorVerification(xPosForTests, -xMovementDir, xDirForTests, pxActor->GetFlagsToIgnore(), pxActor->GetPhysicsObjectHandle(), xBoxNormal, fFrontCheck, &fMoreAdjustment))
        {

            if (!bHasAlreadyFailed)
            {

                if (!ProneFloorVerification(xPosForTests, xMovementDir, xDirForTests, pxActor->GetFlagsToIgnore(), pxActor->GetPhysicsObjectHandle(), xBoxNormal, fBackCheck + fMoreAdjustment, NULL))
                {
                    return false;
                }
                else
                {
                    fAdjustment = -fMoreAdjustment;
                    xTargetPos = xPosForTests - xMovementDir * fAdjustment;
                }
            }
        }



        xBoxNormal.Normalise();
        Asura_Maths::OrientationFromNormalAndDirection(xNewOri, xBoxNormal, xDirForTests);
        Asura_Vector_3 xBoxPos = xPosForTests + xDirForTests * fAdjustment + xBoxNormal * s_fAllowanceFromMetric;


        if (!IsVolumeFree(xPronePosture, xBoxPos, xNewOri, 0, pxActor->GetPhysicsObjectHandle(), true, false, true))
        {
            return false;
        }
    }

    return true;
}
// match: 0x01730A20
bool Sniper2_Actor_MoveTestsHandler::AIMoveRequest(Sniper2_Actor_MoveTestsHandler::SNIPER2_ACTOR_MOVE eMoveType, Sniper2_ClientEntity_Actor *pxActor, unsigned int uMoveTarget, Asura_Vector_3 *pxPos, bool bRescueFromLeft)
{
    bool bMessageOK = false;
    if (pxActor && pxActor->IsAIActor())
    {
        Asura_Message *pxMessage = Asura_Network::CreateMessage(186, 60, 0, NULL);
        if (pxMessage)
        {
            Sniper2_Msg_MoveStart *pxData = static_cast<Sniper2_Msg_MoveStart *>(pxMessage->GetData());
            bMessageOK = true;


            pxData->Clear();

            switch (eMoveType)
            {
            case SNIPER2_MOUNT:
                {
                    Sniper2_ClientEntity_Turret *pxTurret = Sniper2_ClientEntity_Turret::FindEntity(uMoveTarget);
                    if (!pxActor->IsMounted() && pxTurret)
                    {
                        pxActor->SetTargetTurretGuid(uMoveTarget);
                        pxData->SetTargetPosition(pxTurret->GetCurrentPosition());
                        Asura_Matrix_3x3 xOri(pxTurret->GetCurrentOrientation());
                        pxData->SetTargetBaseDirection(Asura_Vector_3(xOri.e13, xOri.e23, xOri.e33));
                        pxData->SetMoveID(Sniper2_Move_Mount::GetStaticHash());
                        pxData->SetAnimParamHashID(0x892B4CE9);
                        pxData->SetTargetGuidForMove(uMoveTarget);
                    }
                    else
                    {
                        bMessageOK = false;
                    }
                    break;
                }

            case SNIPER2_DISMOUNT:
                {
                    pxData->SetTargetPosition(pxActor->GetCurrentPosition());
                    pxData->SetMoveID(Sniper2_Move_Dismount::GetStaticHash());
                    pxData->SetTargetGuidForMove(uMoveTarget);
                    break;
                }

            case SNIPER2_GRAB_BODY:
                {
                    Sniper2_ClientEntity_Actor *pxIncapacitatedAI = Sniper2_ClientEntity_Actor::FindEntity(uMoveTarget);
                    if (pxIncapacitatedAI)
                    {
                        Asura_Matrix_3x3 xIncapacitatedAIOri(pxIncapacitatedAI->GetCurrentOrientation());

                        Asura_Vector_3 xLyingDirection(xIncapacitatedAIOri.e13, 0.0f, xIncapacitatedAIOri.e33);
                        xLyingDirection.Normalise();

                        pxActor->SetCarryingBodyGuid(uMoveTarget);
                        pxData->SetTargetPosition(pxIncapacitatedAI->GetCurrentPosition());
                        pxData->SetTargetBaseDirection(xLyingDirection);
                        pxData->SetMoveID(Sniper2_Move_GrabBody::GetStaticHash());
                        pxData->SetMoveBPHashID(bRescueFromLeft ? s_uIncapacitatedPickupLeftBlueprint : s_uIncapacitatedPickupRightBlueprint);
                        pxData->SetTargetGuidForMove(uMoveTarget);
                    }
                    else
                    {
                        bMessageOK = false;
                    }
                    break;
                }

            case SNIPER2_DROP_BODY:
                {
                    if (pxActor->IsCarryingBody())
                    {
                        Asura_Matrix_3x3 xActorOri(pxActor->GetCurrentOrientation());
                        Asura_Vector_3 xDirection(xActorOri.e13, xActorOri.e23, xActorOri.e33);
                        xDirection.Normalise();
                        pxData->SetTargetBaseDirection(xDirection);
                        pxData->SetTargetPosition(pxActor->GetCurrentPosition());
                        pxData->SetMoveID(Sniper2_Move_DropBody::GetStaticHash());
                        pxData->SetAnimParamHashID(0x8E398EB5);
                        pxData->SetTargetGuidForMove(uMoveTarget);
                    }
                    else
                    {
                        bMessageOK = false;
                    }
                    break;
                }

            case SNIPER2_RESUSCITATE:
                {
                    if (!pxActor->IsCarryingBody())
                    {
                        Asura_Matrix_3x3 xActorOri(pxActor->GetCurrentOrientation());
                        Asura_Vector_3 xDirection(xActorOri.e13, xActorOri.e23, xActorOri.e33);
                        xDirection.Normalise();
                        pxData->SetTargetBaseDirection(xDirection);
                        pxData->SetTargetPosition(pxActor->GetCurrentPosition());
                        pxData->SetMoveID(Sniper2_Move_ResuscitationStart::GetStaticHash());
                        pxData->SetAnimParamHashID(0x2A6DE81B);
                    }
                    else
                    {
                        bMessageOK = false;
                    }
                    break;
                }

            case SNIPER2_TO_PRONE:
            case SNIPER2_TO_STAND:
            case SNIPER2_TO_CROUCH:
            case SNIPER2_TO_INCAPACITATED:
                {
                    unsigned int uParamHash = 0;
                    if (IsMoveAnimationAvailable(eMoveType, pxActor, Asura_Maths::ZeroVector3, &uParamHash))
                    {
                        Asura_Matrix_3x3 xActorOri(pxActor->GetCurrentOrientation());
                        Asura_Vector_3 xDirection(xActorOri.e13, xActorOri.e23, xActorOri.e33);
                        xDirection.Normalise();
                        pxData->SetTargetBaseDirection(xDirection);
                        pxData->SetTargetPosition(pxActor->GetCurrentPosition());
                        pxData->SetAnimParamHashID(uParamHash);
                        if (pxPos)
                        {
                            pxData->SetTargetPosition(*pxPos);
                        }
                        if (eMoveType == SNIPER2_TO_PRONE)
                        {
                            pxData->SetMoveID(Sniper2_Move_ToProne::GetStaticHash());
                        }
                        else if (eMoveType == SNIPER2_TO_STAND)
                        {
                            pxData->SetMoveID(Sniper2_Move_ToStand::GetStaticHash());
                        }
                        else if (eMoveType == SNIPER2_TO_CROUCH)
                        {
                            pxData->SetMoveID(Sniper2_Move_ToCrouch::GetStaticHash());
                        }
                        else
                        {
                            pxData->SetMoveID(Sniper2_Move_ToIncapacitated::GetStaticHash());
                        }
                    }
                    else
                    {
                        bMessageOK = false;
                    }
                    break;
                }

            default:
                {
                    bMessageOK = false;
                    ASURA_ASSERT(false, "AI requested a move it should not have access to!!");
                }
            }

            if (bMessageOK)
            {
                pxMessage->SetFromGuid(pxActor->GetGuid());
                pxMessage->SetToGuid(pxActor->GetGuid());
                pxActor->HandleMessage(pxMessage);

                pxData->SetIgnoredByOwner(true);
                Asura_Network::Send(pxMessage, true, true);
            }
            else
            {
                Asura_Network::DestroyMessage(pxMessage);
            }
        }
    }

    return bMessageOK;
}
// match: 0x017315B0
void Sniper2_Actor_MoveTestsHandler::DismountTurret()
{
    if (m_xOwner.IsMounted()) {
        m_eMoveType = SNIPER2_DISMOUNT;
        RequestMoveStart(false);
    }
}



// match: 0x01731630
void Sniper2_Actor_MoveTestsHandler::CheckVaultAndMantle()
{
    s_uCurrentColour = s_uMoveColours[SNIPER2_VAULT];
    float fDistToObj = fINVALID_MEASUREMENT;
    float fHeight = fINVALID_MEASUREMENT;
    float fThickness = fINVALID_MEASUREMENT;
    Asura_Vector_3 xAdjustment(0.0f, 0.0f, 0.0f);
    float fHeightDetection = s_fMantleVaultHeight - s_fAllowanceFromMetric;


    if (HasObjectAhead(fHeightDetection, s_fLookAheadDistance, false))
    {



        fDistToObj = DistanceToObject(m_xPosForTests - Asura_Vector_3(0.0f, fHeightDetection, 0.0f), s_fLookAheadDistance + s_fObjectDetectionBoxesDepth, m_xDirForTests, 0.2f, false, &m_xMoveDirection);



        if (fDistToObj > s_fLookAheadDistance + s_fObjectDetectionBoxesDepth || Asura_Maths::Abs(m_xMoveDirection.y) > Asura_Maths::Cosine(s_fVerticalityAngleLimit))
        {

            m_eMoveType = SNIPER2_NONE;
            return;
        }



        fHeight = ObjectHeight(2.0f * s_fAllowanceFromMetric + s_fMantleVaultHeight, fHeightDetection, m_xPosForTests + m_xDirForTests * fDistToObj - m_xMoveDirection * s_fAllowanceFromMetric, false);

        Asura_Matrix_3x3 xMat;
        Asura_Maths::OrientationFromDirection(xMat, -m_xMoveDirection);
        Asura_Vector_3 xLeftDir(-xMat.e11, 0.0f, -xMat.e31);
        xLeftDir.Normalise();

        if (fHeight < fHeightDetection || fHeight > 2.0f * s_fAllowanceFromMetric + s_fMantleVaultHeight)
        {

            m_eMoveType = SNIPER2_NONE;
            return;
        }



        Asura_Bounding_Box xVaultMantleBB;
        if (!SetBoxSizeFromBlueprint(xVaultMantleBB, 0x4FB5DF88))
        {
            m_eMoveType = SNIPER2_NONE;
            return;
        }

        Asura_Vector_3 xBoxPos = m_xPosForTests + m_xDirForTests * fDistToObj - m_xMoveDirection * (s_fMaxVaultThickness + fCODE_METRIC_SAFETY);

        if (IsVolumeFree(xVaultMantleBB, xBoxPos, xMat, true, true, true))
        {

            float fDistToObj2 = fINVALID_MEASUREMENT;

            fDistToObj2 = DistanceToObject(xBoxPos - Asura_Vector_3(0.0f, fHeightDetection, 0.0f), s_fMaxVaultThickness - s_fMinVaultThickness + s_fAllowanceFromMetric, m_xMoveDirection, 0.0f, false, NULL);

            if (fDistToObj2 > s_fMaxVaultThickness - s_fMinVaultThickness + 2.0f * fCODE_METRIC_SAFETY)
            {

                m_eMoveType = SNIPER2_NONE;
                return;
            }
            else
            {
                fThickness = s_fMaxVaultThickness + fCODE_METRIC_SAFETY - fDistToObj2;


                unsigned int uVolumeTestBPHAsh = 0;

                if ((m_bStandUp && m_eMoveSpeedForTests == SNIPER2_MOVESPEED_MEDIUM) || m_bOwnerIsInCover)
                {
                    uVolumeTestBPHAsh = 0xE45E0C42;
                }
                else
                {
                    uVolumeTestBPHAsh = 0x3F1A0F83;
                }

                if (!SetBoxSizeFromBlueprint(xVaultMantleBB, uVolumeTestBPHAsh))
                {
                    m_eMoveType = SNIPER2_NONE;
                    return;
                }

                xVaultMantleBB.MaxY = -fHeight - 2.0f * fCODE_METRIC_SAFETY;
                xBoxPos = m_xPosForTests + m_xDirForTests * fDistToObj;







                xAdjustment = AdjustmentForWidthRestriction(xBoxPos - m_xMoveDirection * s_fAllowanceFromMetric + Asura_Vector_3(0.0f, xVaultMantleBB.MaxY, 0.0f), xLeftDir, -xVaultMantleBB.MinX, xVaultMantleBB.MaxX, false);








                xBoxPos += xAdjustment;









                if (!IsVolumeFree(xVaultMantleBB, xBoxPos, xMat, true, true, true))
                {

                    m_eMoveType = SNIPER2_NONE;
                    return;
                }
                else
                {

                    m_eMoveType = SNIPER2_VAULT;
                }
            }
        }
        else
        {
            s_uCurrentColour = s_uMoveColours[SNIPER2_MANTLEON];



            xVaultMantleBB.MinY = -fHeight - s_fAllowanceFromMetric;
            xVaultMantleBB.MaxY = -fHeight + s_fAllowanceFromMetric;
            xVaultMantleBB.MinZ = s_fMinMantleDepth - s_fAllowanceFromMetric;
            xVaultMantleBB.MaxZ = s_fMinMantleDepth + s_fAllowanceFromMetric;

            xBoxPos = m_xPosForTests + m_xDirForTests * fDistToObj;


            for (int i = 0; i < 2; i++)
            {
                xVaultMantleBB.MinX = -(s_fMinMantleWidth / 2.0f) - s_fAllowanceFromMetric + static_cast<float>(i) * s_fMinMantleWidth;
                xVaultMantleBB.MaxX = -(s_fMinMantleWidth / 2.0f) + s_fAllowanceFromMetric + static_cast<float>(i) * s_fMinMantleWidth;


                if (IsVolumeFree(xVaultMantleBB, xBoxPos, xMat, true, false, true))
                {
                    m_eMoveType = SNIPER2_NONE;
                    return;
                }
            }



            if (!SetBoxSizeFromBlueprint(xVaultMantleBB, 0x6C8BD467))
            {
                m_eMoveType = SNIPER2_NONE;
                return;
            }


            xAdjustment = AdjustmentForWidthRestriction(xBoxPos - m_xMoveDirection * s_fAllowanceFromMetric + Asura_Vector_3(0.0f, xVaultMantleBB.MinY, 0.0f), xLeftDir, -xVaultMantleBB.MinX, xVaultMantleBB.MaxX, false);
            xBoxPos += xAdjustment;

            if (!IsVolumeFree(xVaultMantleBB, xBoxPos, xMat, true, true, true))
            {

                m_eMoveType = SNIPER2_NONE;
                return;
            }

            m_eMoveType = SNIPER2_MANTLEON;
        }

        if (m_eMoveType != SNIPER2_NONE)
        {
            if (m_eMoveType == SNIPER2_VAULT)
            {



                float fOffset = (s_fMaxVaultThickness - fThickness) / 2.0f;
                m_xMovePosition = m_xPosForTests + xAdjustment + m_xDirForTests * fDistToObj + m_xMoveDirection * fOffset;
                m_xMovePosition.y -= fHeight - s_fMantleVaultHeight;
            }
            else if (m_eMoveType == SNIPER2_MANTLEON)
            {

                m_xMovePosition = m_xPosForTests + xAdjustment + m_xDirForTests * fDistToObj;
                m_xMovePosition.y -= fHeight - s_fMantleVaultHeight;


                m_bCanSkipClimbUpTest = true;
            }
        }
    }
    else
    {
        m_eMoveType = SNIPER2_NONE;
    }
}



// match: 0x01732390
void Sniper2_Actor_MoveTestsHandler::CheckPickUpBody()
{



    const Asura_Blueprint *pxMovesBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(0x29B7D08B, m_xOwner.GetMovesBPHashID());
    Asura_Collection_Vector<unsigned int> xPickupBPs;

    const unsigned int uNumPickupBPs = !pxMovesBlueprint ? 0 : pxMovesBlueprint->EnumerateParamsIntoCollection<unsigned int>(0xFA0690C2, 2, xPickupBPs);

    m_xOwner.SetCarryingBodyGuid(999);

    if (uNumPickupBPs > 0)
    {
        Asura_Hashed_List_It<Sniper2_ClientEntity_Actor> xActorIt(Sniper2_ClientEntity_Actor::GetRagdolledList(), true);
        while (!xActorIt.Done())
        {
            Sniper2_ClientEntity_Actor *pxCurrent = xActorIt.GetCurrent();
            if (pxCurrent && pxCurrent->IsAIActor())
            {
                if (pxCurrent->GetGuid() != m_xOwner.GetGuid())
                {
                    Asura_Vector_3 xOwnerPos(m_xOwner.GetCurrentPosition());
                    Asura_Vector_3 xDeadBodyPos(pxCurrent->GetCurrentPosition());






                    Asura_LOS_InputData xInput(xDeadBodyPos, Asura_Physics_System::GetGravityDirection(), 0, dbg_fRagdollMaxDistanceToFloor, false, s_usBaseFlagsIgnore);

                    const Asura_LOS_OutputData *const pxOutput = Sniper2_LOS::TestAgainstEnvPlusPhysicsAndLiftsObj(&xInput, 0, NULL);
                    if (pxOutput->m_fDistanceToIntersection < dbg_fRagdollMaxDistanceToFloor)
                    {
                        xDeadBodyPos += xInput.m_xDirection * pxOutput->m_fDistanceToIntersection;
                    }

                    Asura_Vector_3 xVectorToDeadBody = xDeadBodyPos - xOwnerPos;

                    float fDistanceToDeadBody = xVectorToDeadBody.Normalise();


                    if (fDistanceToDeadBody <= dbg_fPickupDeadBodyDistance)
                    {

                        xVectorToDeadBody.y = 0.0f;
                        xVectorToDeadBody.Normalise();
                        float fTheta = m_xDirForTests * xVectorToDeadBody;


                        if (fTheta > dbg_fDeadBodyCosAngle)
                        {
                            const Asura_Physics_Object *pxOwnerPhys = m_xOwner.GetPhysicsObject();
                            if (pxOwnerPhys && pxOwnerPhys->GetCollisionObject())
                            {

                                Asura_OBB xPhysOBB(pxOwnerPhys->GetCollisionObject()->GetBoundingBox());




                                xPhysOBB.SetOrientation(Asura_AMatrix3x3(pxOwnerPhys->GetOrientation()));

                                Asura_AVector3 xStart(xOwnerPos);
                                xStart.SetY(xStart.GetY() - s_fAllowanceFromMetric);
                                Asura_AVector3 xOBBRecentre = xPhysOBB.GetCentre() * xPhysOBB.GetOrientation();

                                Asura_AVector3 xRecentredStart = xStart;
                                xRecentredStart += xOBBRecentre;
                                xPhysOBB.SetCentre(Asura_Maths::ZeroAVector3);

                                Asura_AVector3 xDisplacement = Asura_Maths::ZeroAVector3;
                                Asura_Physics_MovementQuery xMoveQuery(xRecentredStart, xDisplacement, xPhysOBB, Asura_Physics_MovementQuery::ASURA_PMQCP_SPHERESTACK, s_usBaseFlagsIgnore, false, false, false, false, true, false, 0xFFFFFFFF, 0xFFFFFFFF);
                                xMoveQuery.SetHandleToIgnore(m_xOwnerPhysHandle);
                                xMoveQuery.SetSecondHandleToIgnore(pxCurrent->GetPhysicsObjectHandle());
                                xMoveQuery.SetCollideWithStaticObjects(true);
                                xMoveQuery.SetCollideWithDynamicObjects(true);
                                xMoveQuery.SetCollideWithActorObjects(true);
                                xMoveQuery.SetCollideWithExternalControlObjects(true);
                                xMoveQuery.SetCollideWithEnvironment(true);

                                Asura_Matrix_3x3 xDeadBodyOri(pxCurrent->GetCurrentOrientation());


                                Asura_Vector_3 xLyingDirection(xDeadBodyOri.e12, 0.0f, xDeadBodyOri.e32);


                                if (xLyingDirection.ApproximatelyEquals(Asura_Maths::ZeroVector3, 0.000001f))
                                {
                                    xLyingDirection.x = xDeadBodyOri.e13;
                                    xLyingDirection.z = xDeadBodyOri.e33;
                                }

                                xLyingDirection.Normalise();
                                Asura_Maths::OrientationFromDirection(xDeadBodyOri, xLyingDirection);



                                unsigned int uBestPickup = uNumPickupBPs;
                                unsigned int uBestFallbackPickup = uNumPickupBPs;


                                float fLowestReachableDistanceSquared = LargeFloat;
                                float fLowestFallbackDistanceSquared = LargeFloat;
                                Asura_Vector_3 xFallbackOffsetWS(Asura_Maths::ZeroVector3);
                                Asura_Vector_3 xFallbackMQEndPos(Asura_Maths::ZeroVector3);

                                for (unsigned int u = 0; u < uNumPickupBPs; u++)
                                {



                                    const Asura_Blueprint *pxPickupBP = Asura_Blueprint_System::GetBlueprintByHashID(0x43563E73, xPickupBPs[u]);
                                    if (pxPickupBP)
                                    {







                                        Asura_Vector_3 xOffset(pxPickupBP->GetParameterAsFloat(0x4488FEC4, 0.0f), pxPickupBP->GetParameterAsFloat(0x4488FEC5, 0.0f), pxPickupBP->GetParameterAsFloat(0x4488FEC6, 0.0f));
                                        Asura_Vector_3 xWSOffset = xOffset * xDeadBodyOri;

                                        Asura_AVector3 xTarget(xDeadBodyPos + xWSOffset);
                                        xDisplacement = xTarget - xStart;
                                        const float fDistanceSquared = xDisplacement.MagnitudeSquared();
                                        if (fDistanceSquared < fLowestReachableDistanceSquared)
                                        {
                                            xMoveQuery.SetDisplacement(xDisplacement);
                                            Asura_Physics_MovementQuery_Results xNewResults(xMoveQuery);

                                            Asura_AVector3 xRecentredTarget = xTarget;
                                            xRecentredTarget += xOBBRecentre;

                                            float fAllowedDistance = (xRecentredTarget - xNewResults.GetEndPosition()).MagnitudeSquared();

                                            if (fAllowedDistance < s_fAllowanceFromMetric * s_fAllowanceFromMetric)
                                            {
                                                fLowestReachableDistanceSquared = fDistanceSquared;
                                                uBestPickup = u;
                                            }



                                            if (fDistanceSquared < fLowestFallbackDistanceSquared)
                                            {
                                                if (fAllowedDistance < dbg_fPickUpBodyFallbackMaxDistanceSquared)
                                                {
                                                    fLowestFallbackDistanceSquared = fDistanceSquared;
                                                    uBestFallbackPickup = u;
                                                    xFallbackOffsetWS = xWSOffset;
                                                    xFallbackMQEndPos = Asura_Vector_3(xNewResults.GetEndPosition() - xOBBRecentre);
                                                    xFallbackMQEndPos.SetY(xFallbackMQEndPos.GetY() + s_fAllowanceFromMetric);
                                                }
                                            }
                                        }
                                    }
                                }

                                if (uBestPickup < uNumPickupBPs)
                                {





                                    m_xMoveDirection = xLyingDirection;
                                    m_xMovePosition = xDeadBodyPos;
                                    m_uMoveBlueprint = xPickupBPs[uBestPickup];

                                    m_xOwner.SetCarryingBodyGuid(pxCurrent->GetGuid());

                                    m_eMoveType = SNIPER2_GRAB_BODY;

                                    return;
                                }
                                else if (uBestFallbackPickup < uNumPickupBPs)
                                {

                                    m_xMoveDirection = xLyingDirection;
                                    m_xMovePosition = xFallbackMQEndPos - xFallbackOffsetWS;
                                    m_uMoveBlueprint = xPickupBPs[uBestFallbackPickup];

                                    m_xOwner.SetCarryingBodyGuid(pxCurrent->GetGuid());

                                    m_eMoveType = SNIPER2_GRAB_BODY;

                                    return;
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


// match: 0x017332F0
void Sniper2_Actor_MoveTestsHandler::CheckStealthKill()
{
    Asura_Hashed_List_It<Sniper2_ClientEntity_Actor> xActorIt(Sniper2_ClientEntity_Actor::GetList(), true);
    while (!xActorIt.Done())
    {
        Sniper2_ClientEntity_Actor *pxCurrent = xActorIt.GetCurrent();

        if (pxCurrent && pxCurrent->IsAIActor() && m_xOwner.GetAllegianceBPHashID() != pxCurrent->GetAllegianceBPHashID() && !pxCurrent->IsDead() && !pxCurrent->GetIsVehiclePassenger() && pxCurrent->IsStandUp() && pxCurrent->GetGuid() != m_xOwner.GetGuid())
        {
            bool bSeated = false;
            if (pxCurrent->GetAnimation())
            {
                int iFlags = pxCurrent->GetAnimation()->GetFlagsForAllAnimsLastFrame();
                bSeated = (iFlags & 4096) != 0;
            }
            Asura_Vector_3 xVictimPos(pxCurrent->GetCurrentPosition());
            Asura_Vector_3 xVectorToVictim = xVictimPos - m_xPosForTests;
            float fDisToVictim = xVectorToVictim.Normalise();

            if (fDisToVictim < s_fStealthKillMaxDistance)
            {

                Asura_Matrix_3x3 xVictimOri(pxCurrent->GetCurrentOrientation());
                Asura_Vector_3 xVictimFacing(xVictimOri.e13, xVictimOri.e23, xVictimOri.e33);



                if (bSeated)
                {
                    xVictimFacing = -xVictimFacing;
                }

                Asura_Vector_3 xVectToVictimFlat(xVectorToVictim);
                xVectToVictimFlat.y = 0.0f;
                xVectToVictimFlat.Normalise();

                if (xVectToVictimFlat * xVictimFacing > Asura_Maths::Cosine(s_fStealthKillBehindAngle) && m_xLookDir * xVectToVictimFlat > Asura_Maths::Cosine(s_fStealthKillFacingAngle))
                {
                    bool bSpaceCheckOK = true;
                    if (!bSeated && dvs_bStealthKillUpperBodyTest)
                    {

                        Asura_Bounding_Box xCollBB = Sniper2_Collision_Descriptor::GetDataByHash(0x33E5E679)->GetCollisionBox()->GetBoundingBox();
                        xCollBB.MaxX += s_fAllowanceFromMetric;
                        xCollBB.MinX -= s_fAllowanceFromMetric;
                        xCollBB.MaxZ += s_fAllowanceFromMetric;
                        xCollBB.MinZ -= s_fAllowanceFromMetric;
                        xCollBB.MaxY = -s_fProneHeightCheck;
                        bSpaceCheckOK = IsVolumeFree(xCollBB, xVictimPos, xVictimOri, true, false, true);
                    }

                    if (pxCurrent->GetCurrentAITargetGuid() != m_xOwner.GetGuid() && bSpaceCheckOK)
                    {

                        Asura_OBB xOBB(2.0f * s_fAllowanceFromMetric);
                        Asura_AVector3 xStart(m_xPosForTests);
                        if (bSeated)
                        {
                            xStart.SetY(xStart.GetY() - dbg_fChairHeight);
                        }
                        else
                        {
                            xStart.SetY(xStart.GetY() - (xOBB.GetHalfExtentY() + s_fAllowanceFromMetric));
                        }
                        Asura_AVector3 xDisplacement(xVectorToVictim * fDisToVictim);
                        Asura_Physics_MovementQuery xMoveQuery(xStart, xDisplacement, xOBB, Asura_Physics_MovementQuery::ASURA_PMQCP_SPHERE, 4, true, false, false, false, true, false, 0xFFFFFFFF, 0xFFFFFFFF);
                        xMoveQuery.SetHandleToIgnore(m_xOwnerPhysHandle);
                        if (pxCurrent->GetPhysicsObject())
                        {
                            xMoveQuery.SetSecondHandleToIgnore(pxCurrent->GetPhysicsObjectHandle());
                        }
                        xMoveQuery.SetCollideWithStaticObjects(true);
                        xMoveQuery.SetCollideWithDynamicObjects(true);
                        xMoveQuery.SetCollideWithActorObjects(true);
                        xMoveQuery.SetCollideWithEnvironment(true);
                        xMoveQuery.SetFlagsToIgnore(s_usBaseFlagsIgnore);

                        Asura_Physics_MovementQuery_Results xMoveResults(xMoveQuery);
                        bool bNoHit = xMoveResults.GetLastCollisionNormal().Magnitude() == 0.0f;
                        if (!pxCurrent->GetPhysicsObject() && !bNoHit)
                        {
                            if (xMoveResults.GetLastCollidedObjectHandle() != -1)
                            {


                                Asura_Physics_RigidBodyInstance *pxRigidBody = Asura_Physics_RigidBodyInstance::GetInstancePointer(xMoveResults.GetLastCollidedObjectHandle());
                                unsigned int uGuid = pxRigidBody ? pxRigidBody->GetAssociatedEntityGuid() : 999;
                                if (uGuid == pxCurrent->GetGuid())
                                {
                                    bNoHit = true;
                                }
                            }
                        }

                        if (bNoHit)
                        {

                            m_eMoveType = SNIPER2_STEALTH_KILL;
                            m_xMoveDirection = -xVictimFacing;
                            m_xMovePosition = xVictimPos;

                            if (xVictimPos.y - m_xPosForTests.y < 0.0f)
                            {
                                unsigned int uBPHash = bSeated ? 0x9B4A7182 : 0x9356C105;

                                Asura_Blueprint *pxBlue = Asura_Blueprint_System::GetBlueprintByHashID(0x43563E73, uBPHash);
                                if (pxBlue)
                                {
                                    float fDistanceFromObject = pxBlue->GetParameterAsFloat(0x175B182A, 0.0f);
                                    float fLeftOffsetFromObject = pxBlue->GetParameterAsFloat(0xE0AE400F, 0.0f);
                                    Asura_Quat xRotate(Asura_Euler_3(0.0f, Asura_Maths::Deg90, 0.0f));
                                    Asura_Vector_3 xLeftDir = xRotate.RotateVector(m_xMoveDirection);
                                    Asura_Vector_3 xFinalPosition = xVictimPos + m_xMoveDirection * fDistanceFromObject + xLeftDir * fLeftOffsetFromObject;
                                    xFinalPosition.y -= s_fProneHeightCheck / 2.0f;
                                    float fHeight = DistanceToObject(xFinalPosition, s_fProneHeightCheck, Asura_Vector_3(0.0f, 1.0f, 0.0f), 0.0f, false, NULL);
                                    if (fHeight != fINVALID_MEASUREMENT)
                                    {
                                        m_xMovePosition.y += fHeight - s_fProneHeightCheck / 2.0f;
                                    }
                                }
                                else
                                {
                                    m_xMovePosition.y = m_xPosForTests.y;
                                }
                            }

                            m_xOwner.SetStealthKillTargetGuid(pxCurrent->GetGuid());

                            m_bCanSkipStealthKillTest = true;
                            if (bSeated)
                            {
                                m_bUseOtherVersionOfMove = true;
                            }

                            return;
                        }
                    }
                }
            }
        }

        xActorIt.Next();
    }

    m_eMoveType = SNIPER2_NONE;
    m_xOwner.SetStealthKillTargetGuid(999);

    m_bCanSkipStealthKillTest = true;
}
// match: 0x017341B0
void Sniper2_Actor_MoveTestsHandler::CheckDropBody()
{
    if (m_xOwner.IsCarryingBody())
    {
        s_uCurrentColour = s_uMoveColours[SNIPER2_BIG_CLIMB];
        Asura_Bounding_Box xDropTestBB;

        if (!SetBoxSizeFromBlueprint(xDropTestBB, 0xDD0103BF))
        {
            m_eMoveType = SNIPER2_NONE;
            return;
        }

        if (IsVolumeFree(xDropTestBB, m_xPosForTests, m_xOriForTests, true, true, true))
        {
            m_eMoveType = SNIPER2_DROP_BODY;
            return;
        }
        else
        {
            if (!SetBoxSizeFromBlueprint(xDropTestBB, 0xAB1016A8))
            {
                m_eMoveType = SNIPER2_NONE;
            }
            else
            {
                if (IsVolumeFree(xDropTestBB, m_xPosForTests, m_xOriForTests, true, true, true))
                {



                    if (!SetBoxSizeFromBlueprint(xDropTestBB, 0x770F52BC) || IsVolumeFree(xDropTestBB, m_xPosForTests, m_xOriForTests, false, true, false))
                    {
                        m_eMoveType = SNIPER2_DROP_BODY;
                        m_bUseOtherVersionOfMove = true;
                        return;
                    }
                }
            }
        }
    }

    m_eMoveType = SNIPER2_NONE;
}


// match: 0x017343D0
void Sniper2_Actor_MoveTestsHandler::CheckClimbUp(bool bIsBigClimb)
{
    float fDistToObj = 0.0f;
    float fHeight = 0.0f;
    float fTargetMinHeight;
    Asura_Vector_3 xAdjustment(0.0f, 0.0f, 0.0f);

    if (bIsBigClimb)
    {
        s_uCurrentColour = s_uMoveColours[SNIPER2_BIG_CLIMB];
        fTargetMinHeight = s_fBigClimbHeight - s_fAllowanceFromMetric;
    }
    else
    {
        s_uCurrentColour = s_uMoveColours[SNIPER2_CLIMB_UP];
        fTargetMinHeight = s_fClimbHeight - s_fAllowanceFromMetric;
    }

    if (HasObjectAhead(fTargetMinHeight, s_fLookAheadDistance, false))
    {



        fDistToObj = DistanceToObject(m_xPosForTests - Asura_Vector_3(0.0f, fTargetMinHeight, 0.0f), s_fLookAheadDistance + s_fObjectDetectionBoxesDepth, m_xDirForTests, 0.2f, false, &m_xMoveDirection);


        if (fDistToObj > s_fLookAheadDistance + s_fObjectDetectionBoxesDepth || Asura_Maths::Abs(m_xMoveDirection.y) > Asura_Maths::Cosine(s_fVerticalityAngleLimit))
        {

            m_eMoveType = SNIPER2_NONE;
            return;
        }

        Asura_Matrix_3x3 xMat;
        Asura_Maths::OrientationFromDirection(xMat, -m_xMoveDirection);
        Asura_Vector_3 xLeftDir(-xMat.e11, 0.0f, -xMat.e31);
        xLeftDir.Normalise();

        Asura_Vector_3 xBoxPos = m_xPosForTests + m_xDirForTests * fDistToObj;


        fHeight = ObjectHeight(2.0f * s_fAllowanceFromMetric + fTargetMinHeight, fTargetMinHeight, xBoxPos + m_xDirForTests * s_fAllowanceFromMetric, false);

        if (fHeight < fTargetMinHeight || fHeight > 2.0f * s_fAllowanceFromMetric + fTargetMinHeight)
        {

            m_eMoveType = SNIPER2_NONE;
            return;
        }
        else
        {
            m_bCanSkipClimbUpTest = true;


            Asura_Bounding_Box xClimbTestBB;

            if (!SetBoxSizeFromBlueprint(xClimbTestBB, 0x0ABD79D7))
            {
                m_eMoveType = SNIPER2_NONE;
                return;
            }

            xBoxPos.y -= fHeight;

            if (!IsVolumeFree(xClimbTestBB, xBoxPos, xMat, true, false, true))
            {

                m_eMoveType = SNIPER2_NONE;
                return;
            }
            else
            {

                unsigned int uVolumeTestBPHash = 0;

                if (bIsBigClimb)
                {
                    uVolumeTestBPHash = 0xC894CCBE;
                }
                else
                {
                    uVolumeTestBPHash = 0xF92D4FBE;
                }

                if (!SetBoxSizeFromBlueprint(xClimbTestBB, uVolumeTestBPHash))
                {
                    m_eMoveType = SNIPER2_NONE;
                    return;
                }

                xBoxPos = m_xPosForTests + m_xDirForTests * fDistToObj;


                xAdjustment = AdjustmentForWidthRestriction(xBoxPos - m_xMoveDirection * s_fAllowanceFromMetric + Asura_Vector_3(0.0f, xClimbTestBB.MaxY, 0.0f), xLeftDir, -xClimbTestBB.MinX, xClimbTestBB.MaxX, false);


                xBoxPos += xAdjustment;

                if (!IsVolumeFree(xClimbTestBB, xBoxPos, xMat, true, true, true))
                {

                    m_eMoveType = SNIPER2_NONE;
                    return;
                }
                else
                {


                    xClimbTestBB.MinX = -2.0f * fCODE_METRIC_SAFETY;
                    xClimbTestBB.MaxX = 2.0f * fCODE_METRIC_SAFETY;
                    xClimbTestBB.MinZ = -2.0f * fCODE_METRIC_SAFETY;
                    xClimbTestBB.MaxZ = 2.0f * fCODE_METRIC_SAFETY;
                    xClimbTestBB.MinY = -s_fAllowanceFromMetric / 2.0f;
                    xClimbTestBB.MaxY = s_fAllowanceFromMetric / 2.0f;


                    xBoxPos = m_xPosForTests + xAdjustment + m_xDirForTests * (s_fMinMantleDepth / 2.0f + fDistToObj) + xLeftDir * (s_fMinMantleWidth / 2.0f - s_fAllowanceFromMetric);
                    xBoxPos.y -= fHeight;

                    Asura_Vector_3 xLoopPos;
                    for (int i = 0; i < 2; i++)
                    {
                        xLoopPos = xBoxPos - xLeftDir * ((s_fMinMantleWidth - 2.0f * s_fAllowanceFromMetric) * static_cast<float>(i));


                        if (IsVolumeFree(xClimbTestBB, xLoopPos, xMat, true, false, true))
                        {
                            m_eMoveType = SNIPER2_NONE;
                            return;
                        }
                    }


                    if (bIsBigClimb)
                    {

                        m_eMoveType = SNIPER2_BIG_CLIMB;
                    }
                    else
                    {
                        m_eMoveType = SNIPER2_CLIMB_UP;
                    }

                    m_xMovePosition = m_xPosForTests + m_xDirForTests * fDistToObj + xAdjustment;

                    m_xMovePosition.y -= fHeight - (fTargetMinHeight + s_fAllowanceFromMetric);
                }
            }
        }
    }
    else
    {

        m_eMoveType = SNIPER2_NONE;
    }
}
// match: 0x01734DF0
bool Sniper2_Actor_MoveTestsHandler::HasSpaceToExitCover()
{
    if (m_xOwner.IsEmergedFromCover())
    {
        return true;
    }
    else
    {
        Asura_OBB xOBB(s_fAllowanceFromMetric);
        Asura_AVector3 xStart(m_xPosForTests);
        xStart.SetY(xStart.GetY() - s_fAllowanceFromMetric);
        Asura_AVector3 xDisplacement(m_xFacingDir * (s_fCoverExitDistance + s_fAllowanceFromMetric));
        Asura_Physics_MovementQuery xMoveQuery(xStart, xDisplacement, xOBB, Asura_Physics_MovementQuery::ASURA_PMQCP_SPHERE, 4, true, false, false, false, true, false, 0xFFFFFFFF, 0xFFFFFFFF);
        xMoveQuery.SetHandleToIgnore(m_xOwnerPhysHandle);
        xMoveQuery.SetCollideWithStaticObjects(true);
        xMoveQuery.SetCollideWithDynamicObjects(true);
        xMoveQuery.SetCollideWithActorObjects(true);
        xMoveQuery.SetCollideWithEnvironment(true);
        xMoveQuery.SetFlagsToIgnore(s_usBaseFlagsIgnore);
        Asura_Physics_MovementQuery_Results xMoveResults(xMoveQuery);

        return xMoveResults.GetAllowedDisplacement().Magnitude() > s_fCoverExitDistance;
    }
}
// match: 0x017350E0
// stop: incomplete: lifted draft (SIZE 4022 vs 4687 bytes)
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



            pxClient = NULL;
            if (pxClient != NULL) {
                bIgnoreResult = pxClient->IsIgnoredForCover();
            } else {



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
bool Sniper2_Actor_MoveTestsHandler::CoverSizeVerification(Asura_Vector_3 &xCenterPosition, const Asura_Vector_3 &xCoverNormal, bool bDoRetest)
{







    Asura_Matrix_3x3 xMat;
    Asura_Maths::OrientationFromDirection(xMat, xCoverNormal);


    Asura_Bounding_Box xCoverTestBB;
    xCoverTestBB.MinZ = -s_fAllowanceFromMetric;
    xCoverTestBB.MaxZ = s_fAllowanceFromMetric;
    Asura_Collision_Box xCollBoxForTest(xCoverTestBB);
    Asura_Vector_3 xDirToUseWhenFailed;
    Asura_Vector_3 xStartPosToUseWhenFailed;
    bool bNeedsReTesting = false;
    float fMinX = -s_fCoverMinimumWidth / 2.0f;
    unsigned int uCurrentColour = s_uCurrentColour;

    if (!bDoRetest)
    {
        s_uCurrentColour = 0xFF8800FF;
    }


    for (int i = 0; i < 2 && !bNeedsReTesting; i++)
    {
        for (int j = 0; j < 2 && !bNeedsReTesting; j++)
        {
            xCoverTestBB.MinY = s_fCoverMinimumHeight / 3.0f - static_cast<float>(i) * s_fCoverMinimumHeight * 0.8f;
            xCoverTestBB.MaxY = s_fCoverMinimumHeight / 3.0f + s_fAllowanceFromMetric - static_cast<float>(i) * s_fCoverMinimumHeight * 0.8f;
            xCoverTestBB.MinX = fMinX + static_cast<float>(j) * (s_fCoverMinimumWidth - s_fAllowanceFromMetric);
            xCoverTestBB.MaxX = fMinX + s_fAllowanceFromMetric + static_cast<float>(j) * (s_fCoverMinimumWidth - s_fAllowanceFromMetric);

            if (IsVolumeFree(xCoverTestBB, xCenterPosition, xMat, true, false, true))
            {

                if (j == 0)
                {
                    xDirToUseWhenFailed = Asura_Vector_3(xMat.e11, xMat.e21, xMat.e31);
                }
                else
                {
                    xDirToUseWhenFailed = Asura_Vector_3(-xMat.e11, -xMat.e21, -xMat.e31);
                }


                xStartPosToUseWhenFailed = xCenterPosition - xDirToUseWhenFailed * (s_fCoverMinimumWidth / 2.0f) - xCoverNormal * (s_fAllowanceFromMetric / 2.0f);
                xStartPosToUseWhenFailed.y = s_fCoverMinimumHeight / 3.0f + xCenterPosition.y + s_fAllowanceFromMetric;
                bNeedsReTesting = true;
            }
        }
    }


    if (bNeedsReTesting && bDoRetest)
    {

        float fDistOffsetLow = DistanceToObject(xStartPosToUseWhenFailed, s_fCoverMinimumWidth + s_fAllowanceFromMetric, xDirToUseWhenFailed, 0.0f, false, NULL);
        if (fDistOffsetLow == fINVALID_MEASUREMENT)
        {
            fDistOffsetLow = 0.0f;
        }


        xStartPosToUseWhenFailed.y -= s_fCoverMinimumHeight - s_fAllowanceFromMetric;
        float fDistOffsetHigh = DistanceToObject(xStartPosToUseWhenFailed, s_fCoverMinimumWidth + s_fAllowanceFromMetric, xDirToUseWhenFailed, 0.0f, false, NULL);
        if (fDistOffsetHigh == fINVALID_MEASUREMENT)
        {
            fDistOffsetHigh = 0.0f;
        }

        float fDistOffset = Asura_Maths::Max(fDistOffsetHigh, fDistOffsetLow);
        xCenterPosition += xDirToUseWhenFailed * fDistOffset;


        return CoverSizeVerification(xCenterPosition, xCoverNormal, false);
    }
    else if (bNeedsReTesting && !bDoRetest)
    {
        s_uCurrentColour = uCurrentColour;
        return false;
    }
    else
    {


        float fDistOffset = 0.0f;
        Asura_Vector_3 xDir(xMat.e11, xMat.e21, xMat.e31);



        Asura_Vector_3 xDiff = m_xPosForTests - (xCenterPosition + xDir * (s_fCoverMinimumWidth / 2.0f));
        Asura_Vector_3 xDiff2 = m_xPosForTests - (xCenterPosition - xDir * (s_fCoverMinimumWidth / 2.0f));
        if (xDiff.Magnitude() < xDiff2.Magnitude())
        {
            xDir = -xDir;
        }



        float fDist = DistanceToObject(xCenterPosition - xDir * s_fAllowanceFromMetric + xCoverNormal * fCODE_METRIC_SAFETY * 2.0f, s_fCoverMinimumWidth / 2.0f, xDir, 0.0f, false, NULL);
        s_uCurrentColour = uCurrentColour;

        if (fDist != fINVALID_MEASUREMENT)
        {
            if (bDoRetest)
            {

                fDistOffset = fDist - s_fAllowanceFromMetric;
                xCenterPosition -= xDir * fDistOffset;
                return CoverSizeVerification(xCenterPosition, xCoverNormal, false);
            }
        }
        else
        {

            return true;
        }
    }
    return false;
}


// match: 0x017372A0
void Sniper2_Actor_MoveTestsHandler::CoverFloorVerification(Asura_Vector_3 &xTargetPosition, const Asura_Vector_3 &xCoverNormal)
{
    Asura_Matrix_3x3 xCoverOri;
    Asura_Maths::OrientationFromDirection(xCoverOri, xCoverNormal);

    Asura_Bounding_Box xFloorTestBB;

    xFloorTestBB.MinX = -s_fAllowanceFromMetric;
    xFloorTestBB.MaxX = s_fAllowanceFromMetric;
    xFloorTestBB.MaxZ = s_fAllowanceFromMetric;
    xFloorTestBB.MinZ = -s_fAllowanceFromMetric;
    xFloorTestBB.MinY = -s_fAllowanceFromMetric;
    xFloorTestBB.MaxY = s_fAllowanceFromMetric;
    if (IsVolumeFree(xFloorTestBB, xTargetPosition, xCoverOri, true, false, true))
    {
        m_eCoverMoveType = SNIPER2_NONE;
        return;
    }



    Asura_OBB xOBB(s_xCoverPosture, Asura_AMatrix3x3(xCoverOri));
    Asura_AVector3 xStart(xTargetPosition);
    xStart.SetY(xStart.GetY() - s_fCoverMinimumHeight / 2.0f);
    Asura_AVector3 xDisplacement(0.0f, s_fCoverMinimumHeight, 0.0f);
    Asura_Physics_MovementQuery xMoveQuery(xStart, xDisplacement, xOBB, Asura_Physics_MovementQuery::ASURA_PMQCP_SPHERESTACK, 4, true, false, false, false, true, false, 0xFFFFFFFF, 0xFFFFFFFF);
    xMoveQuery.SetHandleToIgnore(m_xOwnerPhysHandle);
    xMoveQuery.SetCollideWithStaticObjects(true);
    xMoveQuery.SetFlagsToIgnore(s_usBaseFlagsIgnore);
    xMoveQuery.SetAllowCollisionsWithRenderMesh(false);
    xMoveQuery.SetCollideWithEnvironment(true);

    Asura_Physics_MovementQuery_Results xMoveResults(xMoveQuery);

    float fDisplacement = xMoveResults.GetAllowedDisplacement().Magnitude();

    if (fDisplacement != 0.0f && fDisplacement != xDisplacement.Magnitude() && !(xMoveResults.GetLastCollisonFaceFlags() & 0x2000))
    {
        xTargetPosition.y += fDisplacement - s_fCoverMinimumHeight / 2.0f;
    }
    else
    {

        m_eCoverMoveType = SNIPER2_NONE;
    }
}
// match: 0x017376D0
Asura_Vector_3 Sniper2_Actor_MoveTestsHandler::GetIncapacitatedPickupLeftOffsetVec()
{
    return Asura_Vector_3(Sniper2_Actor_MoveTestsHandler::s_fIncapacitatedPickupLeftOffsetX, 0.0f, Sniper2_Actor_MoveTestsHandler::s_fIncapacitatedPickupLeftOffsetZ);
}
// match: 0x01737740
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
bool Sniper2_Actor_MoveTestsHandler::SetBoxSizeFromBlueprint(Asura_Bounding_Box &xVolumeBox, unsigned int uBPHash)
{
    Asura_Blueprint *pxBlue = Asura_Blueprint_System::GetBlueprintByHashID(0x43563E73, uBPHash);
    if (pxBlue)
    {
        xVolumeBox.MinX = pxBlue->GetParameterAsFloat(0x47E96FB3, 0.0f);
        xVolumeBox.MaxX = pxBlue->GetParameterAsFloat(0x47E96EC5, 0.0f);
        xVolumeBox.MinY = pxBlue->GetParameterAsFloat(0x47E9E412, 0.0f);
        xVolumeBox.MaxY = pxBlue->GetParameterAsFloat(0x47E9E324, 0.0f);
        xVolumeBox.MinZ = pxBlue->GetParameterAsFloat(0x47EA5871, 0.0f);
        xVolumeBox.MaxZ = pxBlue->GetParameterAsFloat(0x47EA5783, 0.0f);



        if ((xVolumeBox.MinX == 0.0f && xVolumeBox.MaxX == 0.0f) || (xVolumeBox.MinY == 0.0f && xVolumeBox.MaxY == 0.0f) || (xVolumeBox.MinZ == 0.0f && xVolumeBox.MaxZ == 0.0f))
        {
            ASURA_ASSERT(false, "Width and/or height and/or depth of volume test is Zero!!, test will fail");
            return false;
        }


        ASURA_ASSERTF(xVolumeBox.MinX < xVolumeBox.MaxX && xVolumeBox.MinY < xVolumeBox.MaxY && xVolumeBox.MinZ < xVolumeBox.MaxZ, "Volume Box %08X, has its dimensions incorrectly set up, this is likely to cause volume tests errors", uBPHash);

        return true;
    }
    else
    {
        ASURA_ASSERT(false, "Could not load volume test params from blueprint, test will fail");
        return false;
    }
}
// match: 0x01737C10
bool Sniper2_Actor_MoveTestsHandler::IsMoveAnimationAvailable(Sniper2_Actor_MoveTestsHandler::SNIPER2_ACTOR_MOVE eMoveType, Sniper2_ClientEntity_Actor *pxActor, const Asura_Vector_3 &xCoverExit, unsigned int *puParamID)
{
    const Sniper2_Actor_AnimStateData *pxAnimData = pxActor ? pxActor->GetCurrentAnimStateData() : NULL;
    if (!pxAnimData) return false;



    const Asura_Blueprint *pxBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(0x29B7D08B, pxAnimData->GetMovesBPHashID());
    if (!pxBlueprint) return false;





    if (eMoveType == SNIPER2_TO_PRONE || eMoveType == SNIPER2_TO_STAND || eMoveType == SNIPER2_TO_CROUCH || eMoveType == SNIPER2_TO_INCAPACITATED)
    {
        Sniper2_MovementSpeed eMovementSpeed = pxActor->GetMovementSpeed();
        Asura_Matrix_3x3 xOri(pxActor->GetCurrentOrientation());
        Asura_Vector_3 xFacing(xOri.e13, 0.0f, xOri.e33);
        xFacing.Normalise();
        Asura_Vector_3 xVel;
        pxActor->GetCurrentVelocity(xVel);
        bool bMovingForwards = false;
        if (xVel.MagnitudeSquared() > 0.0001f)
        {
            xVel.Normalise();
            bMovingForwards = xVel * xFacing >= 0.7f;
        }

        unsigned int uParamID = 0;
        if (eMoveType == SNIPER2_TO_PRONE)
        {
            bool bWasCrouching = pxActor->IsProned() ? pxActor->WasCrouching() : pxActor->IsCrouching();
            bool bWasStandUp = pxActor->IsProned() ? pxActor->WasStandUp() : pxActor->IsStandUp();
            bool bWasIncapacitated = pxActor->IsProned() ? pxActor->WasIncapacitated() : pxActor->IsIncapacitated();
            if (bWasIncapacitated)
            {
                uParamID = 0x083A40F3;
            }
            else if (bWasCrouching)
            {
                if (eMovementSpeed == SNIPER2_MOVESPEED_MEDIUM)
                {

                    if (!bMovingForwards)
                    {
                        uParamID = 0x772AE7C1;
                    }
                    else
                    {
                        uParamID = 0x62CE588F;
                    }
                }
                else
                {
                    uParamID = 0x772AE7C1;
                }
            }
            else if (bWasStandUp)
            {
                if (eMovementSpeed != SNIPER2_MOVESPEED_IDLE)
                {

                    if (!bMovingForwards)
                    {
                        uParamID = 0x209AEBDD;
                    }
                    else if (eMovementSpeed >= SNIPER2_MOVESPEED_MEDIUM)
                    {


                        uParamID = 0x23F47B12;
                    }
                    else
                    {
                        uParamID = 0x4ADB6550;
                    }
                }

                else
                {
                    uParamID = 0x209AEBDD;
                }
            }
        }
        else if (eMoveType == SNIPER2_TO_STAND)
        {
            bool bWasCrouching = pxActor->IsStandUp() ? pxActor->WasCrouching() : pxActor->IsCrouching();
            bool bWasProne = pxActor->IsStandUp() ? pxActor->WasProne() : pxActor->IsProned();
            if (bWasProne)
            {
                if (eMovementSpeed == SNIPER2_MOVESPEED_MEDIUM)
                {

                    if (!bMovingForwards)
                    {
                        uParamID = 0x995C50B9;
                    }
                    else
                    {
                        uParamID = 0x87B1AEE4;
                    }
                }
                else
                {
                    uParamID = 0x995C50B9;
                }
            }
            else if (bWasCrouching)
            {
                if (eMovementSpeed == SNIPER2_MOVESPEED_MEDIUM)
                {

                    if (!bMovingForwards)
                    {
                        uParamID = 0xCC8ACC4F;
                    }
                    else
                    {
                        uParamID = 0xD25617FA;
                    }
                }
                else
                {
                    uParamID = 0xCC8ACC4F;
                }
            }
        }

        else if (eMoveType == SNIPER2_TO_INCAPACITATED)
        {
            bool bWasCrouching = pxActor->IsIncapacitated() ? pxActor->WasCrouching() : pxActor->IsCrouching();
            bool bWasProne = pxActor->IsIncapacitated() ? pxActor->WasProne() : pxActor->IsProned();
            if (bWasCrouching)
            {
                uParamID = 0x54A31EF9;
            }
            else if (bWasProne)
            {
                uParamID = 0x6E069963;
            }
            else
            {
                uParamID = 0xD74B4715;
            }
        }
        else if (eMoveType == SNIPER2_TO_CROUCH)
        {
            bool bWasStandUp = pxActor->IsCrouching() ? pxActor->WasStandUp() : pxActor->IsStandUp();
            bool bWasProne = pxActor->IsCrouching() ? pxActor->WasProne() : pxActor->IsProned();
            bool bWasIncapacitated = pxActor->IsCrouching() ? pxActor->WasIncapacitated() : pxActor->IsIncapacitated();
            if (bWasIncapacitated)
            {
                uParamID = 0xEC0625AF;
            }
            else if (bWasProne)
            {
                if (eMovementSpeed == SNIPER2_MOVESPEED_MEDIUM)
                {

                    if (!bMovingForwards)
                    {
                        uParamID = 0x28896177;
                    }
                    else
                    {
                        uParamID = 0x2247575E;
                    }
                }
                else
                {
                    uParamID = 0x28896177;
                }
            }
            else if (bWasStandUp)
            {
                if (eMovementSpeed != SNIPER2_MOVESPEED_IDLE)
                {

                    if (!bMovingForwards)
                    {
                        uParamID = 0xDFBAD805;
                    }
                    else
                    {
                        uParamID = 0xFD898CF2;
                    }
                }
                else
                {
                    uParamID = 0xDFBAD805;
                }
            }
        }

        if (puParamID)
        {
            *puParamID = uParamID;
        }

        return pxBlueprint->GetParameterAsHash(uParamID, 0) != 0;
    }
    else if (eMoveType == SNIPER2_EXIT_COVER)
    {
        unsigned int uParamID = 0;
        if (pxActor->IsEmergedFromCover())
        {
            if (!pxActor->IsCrouching())
            {
                uParamID = 0xCC8ACC4F;
            }
        }
        else
        {
            if (pxActor->GetMovementSpeed() != SNIPER2_MOVESPEED_IDLE || xCoverExit.GetZ() != 0.0f)
            {
                if (xCoverExit.GetZ() > 0.0f)
                {
                    uParamID = 0x5656A6FB;
                }
                else if (xCoverExit.GetZ() < 0.0f)
                {
                    uParamID = 0x4F83447F;
                }
                else
                {
                    uParamID = 0x960F1702;
                }
            }
            else
            {
                uParamID = 0x31A89E51;
            }
        }

        return pxBlueprint->GetParameterAsHash(uParamID, 0) != 0;
    }
    else
    {
        return true;
    }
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
