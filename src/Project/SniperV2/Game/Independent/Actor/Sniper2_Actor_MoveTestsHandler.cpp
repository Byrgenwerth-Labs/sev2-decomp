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
    : m_xOwner(*pxOwner), m_xMovePosition(0.0f, 0.0f, 0.0f), m_xMoveDirection(0.0f, 0.0f, 0.0f), m_uMoveBlueprint(0u), m_eMoveType(SNIPER2_NONE), m_eCoverMoveType(SNIPER2_NONE), m_xCoverMovePosition(0.0f, 0.0f, 0.0f), m_xCoverMoveDirection(0.0f, 0.0f, 0.0f), m_xCoverBoundMovement(0.0f, 0.0f, 0.0f), m_xPosForTests(0.0f, 0.0f, 0.0f), m_xDirForTests(0.0f, 0.0f, 0.0f), m_xOriForTests(Asura_Maths::IdentityMatrix3x3), m_xMovingDir(0.0f, 0.0f, 0.0f), m_xLookDir(0.0f, 0.0f, 0.0f), m_xFacingDir(0.0f, 0.0f, 0.0f), m_uMoveTestsBits(0u)
{
    // pdbx: partial lift (12 of 261 instructions unrecognised)
    Sniper2_ServerEntity_Actor *pxServerActor;
    m_fExitCoverHoldTimer = 0.0f;
    m_xRightSideCorner.m_xTargetNormal = Asura_Maths::ZeroVector3;
    m_xRightSideCorner.m_xOriginNormal = Asura_Maths::ZeroVector3;
    m_xRightSideCorner.m_xTargetPosition = Asura_Maths::ZeroVector3;
    m_xLeftSideCorner.m_xTargetNormal = Asura_Maths::ZeroVector3;
    m_xLeftSideCorner.m_xOriginNormal = Asura_Maths::ZeroVector3;
    m_xLeftSideCorner.m_xTargetPosition = Asura_Maths::ZeroVector3;
    if (pxOwner != NULL) {
        // unrec +0x027D: mov eax, dword ptr [edx + 4]
        // unrec +0x0280: mov ecx, dword ptr [eax + 4]
        // unrec +0x0289: lea ecx, [edx + ecx + 4]
        // unrec +0x028D: call 0xb249d4
        // unrec +0x0295: mov dword ptr [ecx + 0x58], eax
        m_uExtraFlagsToIgnore = 0;
        if (!m_xOwner.IsAIActor()) {
            if (m_xOwner.IsPlayerOnGS2()) {
                if (Sniper2_Settings::GetIsServer()) {
                    // unrec +0x02FA: mov eax, dword ptr [edx + 4]
                    // unrec +0x02FD: mov ecx, dword ptr [eax + 4]
                    // unrec +0x0306: lea ecx, [edx + ecx + 4]
                    // unrec +0x030A: call 0xb249d4
                    // unrec +0x030F: push eax
                    // unrec +0x0310: call 0xaff828
                    // unrec +0x0318: mov dword ptr [ebp - 0x14], eax
                    if (pxServerActor != NULL) {
                        if (pxServerActor->GetPhysicsObjectHandler()) {
                            if (pxServerActor->GetPhysicsObjectHandler()->GetPhysicsObject()) {
                                m_xOwnerPhysHandle = pxServerActor->GetPhysicsObjectHandler()->GetPhysicsObject()->GetHandle();
                            }
                        }
                    }
                    return;
                }
            }
            m_xOwnerPhysHandle = m_xOwner.GetPhysicsObjectHandler()->GetPhysicsObject()->GetHandle();
        }
    }
} // pdbx: the closing brace's line entry is line 228
// pdbx: overlap: the first line entry of Sniper2_Actor_MoveTestsHandler::Initialise is line 231, but line 235 is the first free one
// match: 0x0171D290
// Sniper2_Actor_MoveTestsHandler::Initialise
void Sniper2_Actor_MoveTestsHandler::Initialise(bool bForce)
{
    // pdbx: partial lift (72 of 623 instructions unrecognised)
    const Asura_Blueprint *pxBlue;
    const Sniper2_Collision_Descriptor *pxDesc;
    const Asura_Blueprint *pxIncapBP;
    static unsigned char ucIgnore;
    if (Sniper2_Actor_MoveTestsHandler::s_bContextParamInitialised) {
        if (bForce) {
            pxBlue = Asura_Blueprint_System::GetBlueprintByHashID(0x43563E73, 0x90A20D2);
            if (pxBlue != NULL) {
                Sniper2_Actor_MoveTestsHandler::s_fObjectDetectionBoxesGap = pxBlue->GetParameterAsFloat(0x832DE77, 0.0f);
                Sniper2_Actor_MoveTestsHandler::s_fObjectDetectionBoxesWidth = pxBlue->GetParameterAsFloat(0xC7DA1927, 0.0f);
                Sniper2_Actor_MoveTestsHandler::s_fObjectDetectionBoxesDepth = pxBlue->GetParameterAsFloat(0xC6CCB624, 0.0f);
                Sniper2_Actor_MoveTestsHandler::s_fLookAheadDistance = pxBlue->GetParameterAsFloat(0xA76A653, 0.0f);
                Sniper2_Actor_MoveTestsHandler::s_fClimbHeight = pxBlue->GetParameterAsFloat(0x2F215C99, 0.0f);
                Sniper2_Actor_MoveTestsHandler::s_fBigClimbHeight = pxBlue->GetParameterAsFloat(0xD1FDCED0, 0.0f);
                Sniper2_Actor_MoveTestsHandler::s_fMantleVaultHeight = pxBlue->GetParameterAsFloat(0xDCB95A46, 0.0f);
                Sniper2_Actor_MoveTestsHandler::s_fMinVaultThickness = pxBlue->GetParameterAsFloat(0xF2D41E7A, 0.0f);
                Sniper2_Actor_MoveTestsHandler::s_fMaxVaultThickness = pxBlue->GetParameterAsFloat(0x8635EF0C, 0.0f);
                Sniper2_Actor_MoveTestsHandler::s_fMaxAtWindowThickness = pxBlue->GetParameterAsFloat(0xC12D28FD, 0.0f);
                Sniper2_Actor_MoveTestsHandler::s_fAtWindowRightOffset = pxBlue->GetParameterAsFloat(0x30E87953, 0.0f);
                Sniper2_Actor_MoveTestsHandler::s_fMinMantleDepth = pxBlue->GetParameterAsFloat(0xFC9E45AD, 0.0f);
                Sniper2_Actor_MoveTestsHandler::s_fMinMantleWidth = pxBlue->GetParameterAsFloat(0xFB90E2AA, 0.0f);
                Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric = pxBlue->GetParameterAsFloat(0x7BCD6395, 0.0f);
                Sniper2_Actor_MoveTestsHandler::s_fCoverDetectionDistanceFront = pxBlue->GetParameterAsFloat(0xA1461D0, 0.0f);
                Sniper2_Actor_MoveTestsHandler::s_fCoverDetectionDistanceBack = pxBlue->GetParameterAsFloat(0x6E61FE9B, 0.0f);
                Sniper2_Actor_MoveTestsHandler::s_fCoverDirectionalExitHoldTimer = pxBlue->GetParameterAsFloat(0xDF3109C6, 0.0f);
                Sniper2_Actor_MoveTestsHandler::s_fCoverFaceSideOffset = pxBlue->GetParameterAsFloat(0xB4D1B25C, 0.0f);
                Sniper2_Actor_MoveTestsHandler::s_fCoverMinimumHeight = pxBlue->GetParameterAsFloat(0xB37DC800, 0.0f);
                Sniper2_Actor_MoveTestsHandler::s_fCoverMinimumWidth = pxBlue->GetParameterAsFloat(0x71FA37CD, 0.0f);
                Sniper2_Actor_MoveTestsHandler::s_fEmergeTopOffset = pxBlue->GetParameterAsFloat(0x2B1C0125, 0.0f);
                Sniper2_Actor_MoveTestsHandler::s_fEmergeRightOffset = pxBlue->GetParameterAsFloat(0x8B8138BE, 1.0f);
                Sniper2_Actor_MoveTestsHandler::s_fEmergeLeftOffset = pxBlue->GetParameterAsFloat(0x2709662D, 1.5f);
                Sniper2_Actor_MoveTestsHandler::s_fSprintLookDistance = pxBlue->GetParameterAsFloat(0x4009FF57, 0.0f);
                Sniper2_Actor_MoveTestsHandler::s_fDoorFrameSize = pxBlue->GetParameterAsFloat(0x118984C4, 0.0f);
                Sniper2_Actor_MoveTestsHandler::s_fTripMineHookHeight = pxBlue->GetParameterAsFloat(0x9DE4201D, 0.0f);
                Sniper2_Actor_MoveTestsHandler::s_fTripMineWidth = pxBlue->GetParameterAsFloat(0xD88B34BF, 0.0f);
                Sniper2_Actor_MoveTestsHandler::s_fStandingHeight = pxBlue->GetParameterAsFloat(0xB126C47F, 0.0f);
                Sniper2_Actor_MoveTestsHandler::s_fCrouchHeight = pxBlue->GetParameterAsFloat(0x81833C4D, 0.0f);
                Sniper2_Actor_MoveTestsHandler::s_fProneHeightCheck = pxBlue->GetParameterAsFloat(0x80B9BB2B, 0.0f);
                Sniper2_Actor_MoveTestsHandler::s_fProneElbowOffset = pxBlue->GetParameterAsFloat(0x4ACCEFCA, 0.0f);
                Sniper2_Actor_MoveTestsHandler::s_fProneAnkleOffset = pxBlue->GetParameterAsFloat(0xE1C24536, 0.0f);
                Sniper2_Actor_MoveTestsHandler::s_uIncapacitatedPickupLeftBlueprint = pxBlue->GetParameterAsHash(0x8318E217, 0u);
                Sniper2_Actor_MoveTestsHandler::s_uIncapacitatedPickupRightBlueprint = pxBlue->GetParameterAsHash(0xE059C20C, 0u);
                Sniper2_Actor_MoveTestsHandler::s_fStealthKillMaxDistance = pxBlue->GetParameterAsFloat(0xAB86DE0E, 0.0f);
                // unrec +0x03CC: push ecx
                // unrec +0x03CD: fstp dword ptr [esp]
                // unrec +0x03D0: call 0x171de60
                // unrec +0x03D8: fstp dword ptr [0x1e67ec8]
                // unrec +0x03F1: push ecx
                // unrec +0x03F2: fstp dword ptr [esp]
                // unrec +0x03F5: call 0x171de60
                // unrec +0x03FD: fstp dword ptr [0x1e67ecc]
                Sniper2_Actor_MoveTestsHandler::s_fDiveToProneCheckDistance = pxBlue->GetParameterAsFloat(0xFE9D1BB6, 0.0f);
                // unrec +0x042F: push ecx
                // unrec +0x0430: fstp dword ptr [esp]
                // unrec +0x0433: call 0x171de60
                // unrec +0x043B: fstp dword ptr [0x1a398a4]
                // unrec +0x0454: push ecx
                // unrec +0x0455: fstp dword ptr [esp]
                // unrec +0x0458: call 0x171de60
                // unrec +0x0460: fstp dword ptr [0x1e67ec4]
                // unrec +0x0479: push ecx
                // unrec +0x047A: fstp dword ptr [esp]
                // unrec +0x047D: call 0x171de60
                // unrec +0x0485: fstp dword ptr [0x1e67eb0]
                // unrec +0x049E: push ecx
                // unrec +0x049F: fstp dword ptr [esp]
                // unrec +0x04A2: call 0x171de60
                // unrec +0x04AA: fstp dword ptr [0x1e67eb8]
                // unrec +0x04C3: push ecx
                // unrec +0x04C4: fstp dword ptr [esp]
                // unrec +0x04C7: call 0x171de60
                // unrec +0x04CF: fstp dword ptr [0x1e67ebc]
                // unrec +0x04E8: push ecx
                // unrec +0x04E9: fstp dword ptr [esp]
                // unrec +0x04EC: call 0x171de60
                // unrec +0x04F4: fstp dword ptr [0x1e67ec0]
                // unrec +0x0511: push ecx
                // unrec +0x0512: fstp dword ptr [esp]
                // unrec +0x0515: call 0x171de60
                // unrec +0x051D: fstp dword ptr [0x1e67ed4]
                // unrec +0x0536: push ecx
                // unrec +0x0537: fstp dword ptr [esp]
                // unrec +0x053A: call 0x171de60
                // unrec +0x0542: fstp dword ptr [0x1e67ed8]
                Sniper2_Actor_MoveTestsHandler::s_iCoverTestNumSteps = pxBlue->GetParameterAsInt(0xDE718751, 0);
                // unrec +0x056F: push ecx
                // unrec +0x0570: fstp dword ptr [esp]
                // unrec +0x0573: call 0x171de60
                // unrec +0x057B: fstp dword ptr [0x1e67edc]
                // unrec +0x0598: push ecx
                // unrec +0x0599: fstp dword ptr [esp]
                // unrec +0x059C: call 0x171de60
                // unrec +0x05A4: fstp dword ptr [0x1e67ee0]
                // unrec +0x05C1: push ecx
                // unrec +0x05C2: fstp dword ptr [esp]
                // unrec +0x05C5: call 0x171de60
                // unrec +0x05CD: fstp dword ptr [0x1e67ee4]
                // unrec +0x05EA: push ecx
                // unrec +0x05EB: fstp dword ptr [esp]
                // unrec +0x05EE: call 0x171de60
                // unrec +0x05F6: fstp dword ptr [0x1e67ee8]
                // unrec +0x0613: push ecx
                // unrec +0x0614: fstp dword ptr [esp]
                // unrec +0x0617: call 0x171de60
                // unrec +0x061F: fstp dword ptr [0x1e67eec]
                // unrec +0x0638: push ecx
                // unrec +0x0639: fstp dword ptr [esp]
                // unrec +0x063C: call 0x171de60
                // unrec +0x0644: fstp dword ptr [0x1e67ef0]
                Sniper2_Actor_MoveTestsHandler::s_fTurretMaxDistance = pxBlue->GetParameterAsFloat(0xB63C5BC6, 0.0f);
                // unrec +0x0676: push ecx
                // unrec +0x0677: fstp dword ptr [esp]
                // unrec +0x067A: call 0x171de60
                // unrec +0x0682: fstp dword ptr [0x1e67ef4]
                // unrec +0x069B: push ecx
                // unrec +0x069C: fstp dword ptr [esp]
                // unrec +0x069F: call 0x171de60
                // unrec +0x06A7: fstp dword ptr [0x1e67ef8]
                Sniper2_Actor_MoveTestsHandler::s_fConvexCornerAngleMin = Asura_Maths::Deg180 - Sniper2_Actor_MoveTestsHandler::s_fConvexCornerAngleMin;
                Sniper2_Actor_MoveTestsHandler::s_fConvexCornerAngleMax = Asura_Maths::Deg180 - Sniper2_Actor_MoveTestsHandler::s_fConvexCornerAngleMax;
                Sniper2_Actor_MoveTestsHandler::s_fConcaveCornerAngleLimit = Asura_Maths::Deg180 - Sniper2_Actor_MoveTestsHandler::s_fConcaveCornerAngleLimit;
                Sniper2_Actor_MoveTestsHandler::s_fCoverWallFloorMaxAngle = Asura_Maths::Deg180 - Sniper2_Actor_MoveTestsHandler::s_fCoverWallFloorMaxAngle;
                Sniper2_Actor_MoveTestsHandler::s_fVerticalityAngleLimit = Asura_Maths::Deg90 - Sniper2_Actor_MoveTestsHandler::s_fVerticalityAngleLimit;
                pxDesc = Sniper2_Collision_Descriptor::GetDataByHash(0x49FB7D25);
                if (pxDesc != NULL) {
                    if (pxDesc->GetCollisionBox()) {
                        pxDesc->GetCollisionBox()->GetBoundingBox();
                        Sniper2_Actor_MoveTestsHandler::s_fDistanceToCover = Asura_Maths::Abs(pxDesc->GetCollisionBox()->GetBoundingBox().MinZ) + fCODE_METRIC_SAFETY;
                        Sniper2_Actor_MoveTestsHandler::s_xCoverPosture.MinX = pxDesc->GetCollisionBox()->GetBoundingBox().MinX;
                        Sniper2_Actor_MoveTestsHandler::s_xCoverPosture.MaxX = pxDesc->GetCollisionBox()->GetBoundingBox().MaxX;
                        Sniper2_Actor_MoveTestsHandler::s_xCoverPosture.MinY = pxDesc->GetCollisionBox()->GetBoundingBox().MinY;
                        Sniper2_Actor_MoveTestsHandler::s_xCoverPosture.MaxY = pxDesc->GetCollisionBox()->GetBoundingBox().MaxY;
                        Sniper2_Actor_MoveTestsHandler::s_xCoverPosture.MinZ = pxDesc->GetCollisionBox()->GetBoundingBox().MinZ;
                        Sniper2_Actor_MoveTestsHandler::s_xCoverPosture.MaxZ = pxDesc->GetCollisionBox()->GetBoundingBox().MaxZ;
                        pxDesc->GetCollisionBox()->GetBoundingBox();
                    } else {
                        Sniper2_Actor_MoveTestsHandler::s_xCoverPosture.MinX = -0.300000012f;
                        Sniper2_Actor_MoveTestsHandler::s_xCoverPosture.MaxX = 0.449999988f;
                        Sniper2_Actor_MoveTestsHandler::s_xCoverPosture.MinZ = -0.375f;
                        Sniper2_Actor_MoveTestsHandler::s_xCoverPosture.MaxZ = 0.5f;
                        Sniper2_Actor_MoveTestsHandler::s_xCoverPosture.MinY = -1.0f;
                        Sniper2_Actor_MoveTestsHandler::s_xCoverPosture.MaxY = 0.0f;
                        ASURA_ASSERT(false, "Sniper2_Actor_MoveTestsHandler: Unable to get Actor cover posture, default distance to cover will be used");
                    }
                    pxIncapBP = Asura_Blueprint_System::GetBlueprintByHashID(0x43563E73, Sniper2_Actor_MoveTestsHandler::s_uIncapacitatedPickupLeftBlueprint);
                    if (pxIncapBP != NULL) {
                        Sniper2_Actor_MoveTestsHandler::s_fIncapacitatedPickupLeftOffsetX = pxIncapBP->GetParameterAsFloat(0x4488FEC4, 0.0f);
                        Sniper2_Actor_MoveTestsHandler::s_fIncapacitatedPickupLeftOffsetZ = pxIncapBP->GetParameterAsFloat(0x4488FEC6, 0.0f);
                    }
                    pxIncapBP = Asura_Blueprint_System::GetBlueprintByHashID(0x43563E73, Sniper2_Actor_MoveTestsHandler::s_uIncapacitatedPickupRightBlueprint);
                    if (pxIncapBP != NULL) {
                        Sniper2_Actor_MoveTestsHandler::s_fIncapacitatedPickupRightOffsetX = pxIncapBP->GetParameterAsFloat(0x4488FEC4, 0.0f);
                        Sniper2_Actor_MoveTestsHandler::s_fIncapacitatedPickupRightOffsetZ = pxIncapBP->GetParameterAsFloat(0x4488FEC6, 0.0f);
                    }
                    Sniper2_Actor_MoveTestsHandler::s_bContextParamInitialised = true;
                    return;
                    AsuraAssert_CheckForInitialise();
                    if (ucIgnore != g_ucAssertIgnoreCounter && (1 & 1) != 0) {
                        if (Asura_AssertFired("c:\\sourcecode\\asura_root\\project\\sniperv2\\game\\independent\\actor\\sniper2_actor_movetestshandler.cpp", 231 + 122, "false", "Sniper2_Actor_MoveTestsHandler: Unable to get ContextMoves_Param blueprint, default hardcoded values will be used!", &ucIgnore)) {
                        }
                    }
                }
            }
        }
    }
} // pdbx: the closing brace's line entry is line 356
// pdbx: overlap: the first line entry of Sniper2_Actor_MoveTestsHandler::~Sniper2_Actor_MoveTestsHandler is line 359, but line 407 is the first free one
// match: 0x0171DF00
// Sniper2_Actor_MoveTestsHandler::~Sniper2_Actor_MoveTestsHandler
Sniper2_Actor_MoveTestsHandler::~Sniper2_Actor_MoveTestsHandler()
{
} // pdbx: the closing brace's line entry is line 360
// pdbx: overlap: the first line entry of Sniper2_Actor_MoveTestsHandler::AddConsoleVars is line 363, but line 413 is the first free one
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
} // pdbx: the closing brace's line entry is line 374
// pdbx: overlap: the first line entry of Sniper2_Actor_MoveTestsHandler::UpdateActorData is line 377, but line 427 is the first free one
// match: 0x0171E0C0
// Sniper2_Actor_MoveTestsHandler::UpdateActorData
void Sniper2_Actor_MoveTestsHandler::UpdateActorData()
{
    // pdbx: partial lift (30 of 275 instructions unrecognised)
    Asura_Matrix_3x3 xOri;
    m_xOwner.GetCameraPosAndOri(m_xPosForTests, xOri);
    m_xLookDir = Asura_Vector_3(xOri.e13, 0.0f, xOri.e33);
    // unrec +0x0091: mov eax, dword ptr [edx + 4]
    // unrec +0x0094: mov ecx, dword ptr [eax + 8]
    // unrec +0x009D: mov eax, dword ptr [edx + 4]
    // unrec +0x00A0: mov edx, dword ptr [eax + 8]
    // unrec +0x00A9: lea edx, [eax + edx + 4]
    // unrec +0x00B3: mov eax, dword ptr [eax + ecx + 4]
    // unrec +0x00B9: mov ecx, edx
    // unrec +0x00BB: mov edx, dword ptr [eax + 8]
    // unrec +0x00BE: call edx
    // unrec +0x00C7: push eax
    // unrec +0x00CB: call 0xae07bb
    m_xFacingDir = Asura_Vector_3(xOri.e13, 0.0f, xOri.e33);
    if (m_xOwner.GetInputHandler()) {
        m_xMovingDir = Asura_Vector_3(m_xOwner.GetInputHandler()->GetUnmodifiedInput());
        m_xMovingDir = m_xMovingDir * xOri;
    } else {
        // unrec +0x0192: mov ecx, dword ptr [eax + 4]
        // unrec +0x0195: mov edx, dword ptr [ecx + 8]
        // unrec +0x019E: lea ecx, [eax + edx + 4]
        // unrec +0x01A8: mov eax, dword ptr [edx + 4]
        // unrec +0x01AB: mov edx, dword ptr [eax + 8]
        // unrec +0x01B4: mov edx, dword ptr [eax + edx + 4]
        // unrec +0x01B8: mov eax, dword ptr [edx + 0xc]
        // unrec +0x01BB: call eax
    }
    m_xMovingDir.y = 0.0f;
    m_uActorSummaryBits = m_uActorSummaryBits & 0xFFFFFDFF | (m_xOwner.IsInCover(false) & 1) << 9;
    m_uActorSummaryBits = m_uActorSummaryBits & 0xFFFFFFDF | (m_xOwner.IsProned() & 1) << 5;
    m_uActorSummaryBits = m_uActorSummaryBits & 0xFFFFFFEF | (m_xOwner.IsCrouching() & 1) << 4;
    m_uActorSummaryBits = m_uActorSummaryBits & 0xFFFFFFF7 | (m_xOwner.IsStandUp() & 1) << 3;
    // unrec +0x0313: mov eax, dword ptr [edx + 4]
    // unrec +0x0316: mov ecx, dword ptr [eax + 8]
    // unrec +0x031F: mov eax, dword ptr [edx + 4]
    // unrec +0x0322: mov edx, dword ptr [eax + 8]
    // unrec +0x032B: lea edx, [eax + edx + 4]
    // unrec +0x0335: mov eax, dword ptr [eax + ecx + 4]
    // unrec +0x033B: mov ecx, edx
    // unrec +0x033D: mov edx, dword ptr [eax + 4]
    // unrec +0x0340: call edx
    // unrec +0x0349: push eax
    // unrec +0x0350: call 0xae681e
    if (m_xOwner.GetInputHandler()) {
        if (m_xOwner.GetInputHandler()->IsRunningAgainstWall()) {
            m_uActorSummaryBits = m_uActorSummaryBits & 0xFFFFFFF8 | m_xOwner.GetInputHandler()->GetInputSpeed() & 7;
            return;
        }
    }
    m_uActorSummaryBits = m_uActorSummaryBits & 0xFFFFFFF8 | m_xOwner.GetMovementSpeed() & 7;
} // pdbx: the closing brace's line entry is line 413
// pdbx: overlap: the first line entry of Sniper2_Actor_MoveTestsHandler::Update is line 416, but line 485 is the first free one
// match: 0x0171E790
// Sniper2_Actor_MoveTestsHandler::Update
void Sniper2_Actor_MoveTestsHandler::Update()
{
    // pdbx: partial lift (41 of 664 instructions unrecognised)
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
    // unrec +0x0064: jne 0x171e80f
    bJustExitedCover = m_eCoverMoveType == SNIPER2_EXIT_COVER;
    m_eCoverMoveType = SNIPER2_NONE;
    if (!Sniper2_Actor_MoveTestsHandler::s_bContextMovePrompted) {
        if (m_xOwner.GetInputHandler()) {
            // unrec +0x00AF: fxch st(1)
            // unrec +0x00B1: fucompi st(1)
            // unrec +0x00B3: fstp st(0)
            // unrec +0x00B5: lahf
            // unrec +0x00B6: test ah, 0x44
            // unrec +0x00B9: jp 0x171e84f
            bDoUpdate = false;
        }
    }
    if (m_xOwner.GetInputHandler()) {
        // unrec +0x00E4: fxch st(1)
        // unrec +0x00E6: fucompi st(1)
        // unrec +0x00E8: fstp st(0)
        // unrec +0x00EA: lahf
        // unrec +0x00EB: test ah, 0x44
        // unrec +0x00EE: jp 0x171e88c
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
                                                // unrec +0x02A7: fxch st(1)
                                                // unrec +0x02A9: fucompi st(1)
                                                // unrec +0x02AB: fstp st(0)
                                                // unrec +0x02AD: lahf
                                                // unrec +0x02AE: test ah, 0x44
                                                // unrec +0x02B1: jp 0x171ea57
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
                                                                                            // unrec +0x05D4: je 0x171edd7
                                                                                            m_xDirForTests = m_xFacingDir.operator-();
                                                                                            Asura_Maths::OrientationFromDirection(m_xOriForTests, m_xDirForTests);
                                                                                            m_uMoveTestsBits = m_uMoveTestsBits | 64;
                                                                                            m_uMoveTestsBits = m_uMoveTestsBits | 128;
                                                                                            DoAllChecks();
                                                                                            // unrec +0x0642: jmp 0x171ef3c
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
                                                                                                    // unrec +0x070B: fxch st(1)
                                                                                                    // unrec +0x070D: fcompi st(1)
                                                                                                    // unrec +0x070F: fstp st(0)
                                                                                                    // unrec +0x0711: jbe 0x171eeab
                                                                                                    DoAllChecks();
                                                                                                    if (m_eMoveType == SNIPER2_NONE && m_eMoveType == SNIPER2_NONE) {
                                                                                                        xPreviousTestDir = m_xDirForTests;
                                                                                                        m_xDirForTests = m_xFacingDir;
                                                                                                        Asura_Maths::OrientationFromDirection(m_xOriForTests, m_xDirForTests);
                                                                                                        // unrec +0x079C: fxch st(1)
                                                                                                        // unrec +0x079E: fcompi st(1)
                                                                                                        // unrec +0x07A0: fstp st(0)
                                                                                                        // unrec +0x07A2: jbe 0x171ef3c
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
                                                                                    // unrec +0x07F6: fxch st(1)
                                                                                    // unrec +0x07F8: fucompi st(1)
                                                                                    // unrec +0x07FA: fstp st(0)
                                                                                    // unrec +0x07FC: lahf
                                                                                    // unrec +0x07FD: test ah, 0x44
                                                                                    // unrec +0x0800: jnp 0x171efdb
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
                                                                                        // unrec +0x0869: fxch st(1)
                                                                                        // unrec +0x086B: fucompi st(1)
                                                                                        // unrec +0x086D: fstp st(0)
                                                                                        // unrec +0x086F: lahf
                                                                                        // unrec +0x0870: test ah, 0x44
                                                                                        // unrec +0x0873: jnp 0x171f025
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
} // pdbx: the closing brace's line entry is line 592
// pdbx: overlap: the first line entry of Sniper2_Actor_MoveTestsHandler::IsAtWindow is line 595, but line 681 is the first free one
// match: 0x0171F330
// Sniper2_Actor_MoveTestsHandler::IsAtWindow
bool Sniper2_Actor_MoveTestsHandler::IsAtWindow()
{
    // pdbx: partial lift (2 of 333 instructions unrecognised)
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
        // unrec +0x0184: call 0xb1375b
        // unrec +0x0189: fstp dword ptr [ebp - 0x14]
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
} // pdbx: the closing brace's line entry is line 678
// pdbx: overlap: the first line entry of Sniper2_Actor_MoveTestsHandler::DoAllChecks is line 681, but line 744 is the first free one
// match: 0x0171FA40
// Sniper2_Actor_MoveTestsHandler::DoAllChecks
void Sniper2_Actor_MoveTestsHandler::DoAllChecks()
{
    // pdbx: partial lift (6 of 77 instructions unrecognised)
    // unrec +0x0030: fxch st(1)
    // unrec +0x0032: fucompi st(1)
    // unrec +0x0034: fstp st(0)
    // unrec +0x0036: lahf
    // unrec +0x0037: test ah, 0x44
    // unrec +0x003A: jp 0x171fa81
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
} // pdbx: the closing brace's line entry is line 735
// pdbx: overlap: the first line entry of Sniper2_Actor_MoveTestsHandler::SendStartMoveRequest is line 739, but line 778 is the first free one
// match: 0x0171FBC0
// Sniper2_Actor_MoveTestsHandler::SendStartMoveRequest
void Sniper2_Actor_MoveTestsHandler::SendStartMoveRequest()
{
    // pdbx: partial lift (131 of 760 instructions unrecognised)
    Asura_Message *pxMessage;
    Sniper2_Msg_MoveStart *pxData;
    pxMessage = Asura_Network::CreateMessage(186, 60u, 0, NULL);
    if (pxMessage != NULL) {
        pxData = (Sniper2_Msg_MoveStart *)pxMessage->GetData();
        pxData->Clear();
        // unrec +0x005C: sub esp, 0xc
        // unrec +0x005F: mov ecx, esp
        // unrec +0x0061: push eax
        // unrec +0x0062: call 0xb0a4b2
        // unrec +0x006A: call 0xafce7a
        // unrec +0x0075: sub esp, 0xc
        // unrec +0x0078: mov ecx, esp
        // unrec +0x007A: push eax
        // unrec +0x007B: call 0xb0a4b2
        // unrec +0x0083: call 0xb031bc
        // unrec +0x008E: sub esp, 0xc
        // unrec +0x0091: mov ecx, esp
        // unrec +0x0093: push eax
        // unrec +0x0094: call 0xb0a4b2
        // unrec +0x009C: call 0xb1d503
        if (m_eMoveType - 1 <= SNIPER2_SEARCH_CORPSE) {
            // unrec +0x00CF: jmp dword ptr [eax*4 + 0x17206d0]
            pxData->SetMoveID(Sniper2_Move_Vault::GetStaticHash());
            // unrec +0x00F3: je 0x171fcc4
            pxData->SetMoveBPHashID(0x679A7B6A);
            // unrec +0x0102: jmp 0x171fd02
            // unrec +0x0113: je 0x171fcf5
            if ((m_uActorSummaryBits & 7) == 2u) {
                pxData->SetMoveBPHashID(0x9FF132FE);
            } else {
                pxData->SetMoveBPHashID(0x9E788B94);
            }
            // unrec +0x0151: je 0x171fd62
            pxData->SetAnimParamHashID(0xC7ADDD7C);
            // unrec +0x016F: jne 0x171fd60
            // unrec +0x0180: je 0x171fd53
            if ((m_uActorSummaryBits & 7) != 2u) {
                pxData->SetAnimParamHashID(0xDFF8F904);
            }
            // unrec +0x01A0: jmp 0x171fdaf
            pxData->SetAnimParamHashID(0x49A25A81);
            // unrec +0x01BE: jne 0x171fdaf
            // unrec +0x01CF: je 0x171fda2
            if ((m_uActorSummaryBits & 7) != 2u) {
                pxData->SetAnimParamHashID(0xCCD2D71F);
            }
            // unrec +0x01EF: jmp 0x17205c5
            pxData->SetMoveID(Sniper2_Move_MantleOn::GetStaticHash());
            pxData->SetAnimParamHashID(0xBF86F17D);
            // unrec +0x021E: je 0x171fdef
            pxData->SetMoveBPHashID(0x317411CB);
            // unrec +0x022D: jmp 0x171fe3a
            // unrec +0x023E: je 0x171fe2d
            if ((m_uActorSummaryBits & 7) == 2u) {
                pxData->SetMoveBPHashID(0x8A4EED9F);
                pxData->SetAnimParamHashID(0xE7D31E5E);
            } else {
                pxData->SetMoveBPHashID(0xFD1C153);
            }
            // unrec +0x027A: jmp 0x17205c5
            pxData->SetTeleportWeaponOnStart(true);
            pxData->SetMoveID(Sniper2_Move_ClimbUp::GetStaticHash());
            pxData->SetAnimParamHashID(0xD34B9D5B);
            // unrec +0x02B3: je 0x171fe84
            pxData->SetMoveBPHashID(0x9644E1AD);
            // unrec +0x02C2: jmp 0x171fecf
            // unrec +0x02D3: je 0x171fec2
            if ((m_uActorSummaryBits & 7) == 2u) {
                pxData->SetMoveBPHashID(0x9B764E01);
                pxData->SetAnimParamHashID(0x8A45D05A);
            } else {
                pxData->SetMoveBPHashID(0x451AEDB1);
            }
            // unrec +0x030F: jmp 0x17205c5
            pxData->SetTeleportWeaponOnStart(true);
            pxData->SetMoveID(Sniper2_Move_ClimbUp::GetStaticHash());
            pxData->SetAnimParamHashID(0x3154DA5B);
            // unrec +0x0348: je 0x171ff19
            pxData->SetMoveBPHashID(0xF96344AD);
            // unrec +0x0357: jmp 0x171ff64
            // unrec +0x0368: je 0x171ff57
            if ((m_uActorSummaryBits & 7) == 2u) {
                pxData->SetMoveBPHashID(0xE8D17101);
                pxData->SetAnimParamHashID(0x774952FC);
            } else {
                pxData->SetMoveBPHashID(0x45C8EAB1);
            }
            // unrec +0x03A4: jmp 0x17205c5
            pxData->SetMoveID(Sniper2_Move_ResuscitationStart::GetStaticHash());
            pxData->SetAnimParamHashID(0x2A6DE81B);
            // unrec +0x03C4: jmp 0x17205c5
            pxData->SetMoveID(Sniper2_Move_SearchCorpse::GetStaticHash());
            pxData->SetAnimParamHashID(0x22330324);
            // unrec +0x03E4: jmp 0x17205c5
            pxData->SetMoveID(Sniper2_Move_UseCrate::GetStaticHash());
            pxData->SetAnimParamHashID(0xEF57FA9C);
            // unrec +0x0404: jmp 0x17205c5
            if (!m_xOwner.IsStandUp()) {
                m_xOwner.SetStance(SNIPER2_STAND, true);
            }
            pxData->SetMoveID(Sniper2_Move_Mount::GetStaticHash());
            pxData->SetAnimParamHashID(0x892B4CE9);
            pxData->SetTargetGuidForMove(m_xOwner.GetTargetTurretGuid());
            // unrec +0x0485: jmp 0x17205c5
            pxData->SetMoveID(Sniper2_Move_Dismount::GetStaticHash());
            pxData->SetAnimParamHashID(0x9E22DD7B);
            // unrec +0x04A5: jmp 0x17205c5

            pxData->SetTargetGuidForMove(m_xOwner.GetCarryingBodyGuid());
            pxData->SetMoveID(Sniper2_Move_GrabBody::GetStaticHash());
            pxData->SetMoveBPHashID(m_uMoveBlueprint);




            Sniper2_Msg_MoveStart xCopyData;
            Asura_Mem::Copy(&xCopyData, pxData, 60u);

            // unrec +0x0507: mov eax, dword ptr [edx + 4]
            // unrec +0x050A: mov ecx, dword ptr [eax + 4]
            // unrec +0x0513: lea ecx, [edx + ecx + 4]
            // unrec +0x0517: call 0xb249d4
            // unrec +0x051C: push eax
            // unrec +0x0520: call 0xafd9ec
            // unrec +0x0537: mov eax, dword ptr [edx + 4]
            // unrec +0x053A: mov ecx, dword ptr [eax + 4]
            // unrec +0x0543: lea ecx, [edx + ecx + 4]
            // unrec +0x0547: call 0xb249d4
            // unrec +0x054C: push eax
            // unrec +0x0550: call 0xb19c23
            // unrec +0x056D: mov ecx, dword ptr [eax + 4]
            // unrec +0x0570: mov edx, dword ptr [ecx + 4]
            // unrec +0x0579: lea ecx, [eax + edx + 4]
            // unrec +0x0583: mov eax, dword ptr [edx + 4]
            // unrec +0x0586: mov edx, dword ptr [eax + 4]
            // unrec +0x058F: mov edx, dword ptr [eax + edx + 4]
            // unrec +0x0593: mov eax, dword ptr [edx + 0x10]
            // unrec +0x0596: call eax
            Asura_Network::DestroyMessage(pxMessage);
            pxMessage = Asura_Network::CreateMessage(32899, 60u, 0, &xCopyData);
            // unrec +0x05D5: mov eax, dword ptr [edx + 4]
            // unrec +0x05D8: mov ecx, dword ptr [eax + 4]
            // unrec +0x05E1: lea ecx, [edx + ecx + 4]
            // unrec +0x05E5: call 0xb249d4
            // unrec +0x05EA: push eax
            // unrec +0x05EE: call 0xafd9ec
            // unrec +0x0605: mov eax, dword ptr [edx + 4]
            // unrec +0x0608: mov ecx, dword ptr [eax + 4]
            // unrec +0x0611: lea ecx, [edx + ecx + 4]
            // unrec +0x0615: call 0xb249d4
            // unrec +0x061A: push eax
            // unrec +0x061E: call 0xb19c23
            pxMessage->UseGuaranteedDelivery();
            Asura_Network::Send(pxMessage, true, true);
            return;
            pxData->SetTargetGuidForMove(m_xOwner.GetCarryingBodyGuid());
            pxData->SetMoveID(Sniper2_Move_DropBody::GetStaticHash());
            // unrec +0x0671: je 0x1720242
            pxData->SetAnimParamHashID(0x38E5BA12);
            // unrec +0x0680: jmp 0x172024f
            pxData->SetAnimParamHashID(0x8E398EB5);
            pxMessage->UseGuaranteedDelivery();
            // unrec +0x0697: jmp 0x17205c5
            pxData->SetTargetGuidForMove(m_xOwner.GetStealthKillTargetGuid());
            pxData->SetMoveID(Sniper2_Move_StealthKill::GetStaticHash());
            // unrec +0x06CD: je 0x17202ab
            pxData->SetAnimParamHashID(0x81CA4C69);
            pxData->SetMoveBPHashID(0x9B4A7182);
            // unrec +0x06E9: jmp 0x17202c5
            pxData->SetMoveBPHashID(0x9356C105);
            pxData->SetAnimParamHashID(0x5DBB8516);
            pxMessage->UseGuaranteedDelivery();
            // unrec +0x070D: jmp 0x17205c5
            // unrec +0x0721: je 0x1720329
            if (m_xOwner.WasCrouching()) {

                pxData->SetAnimParamHashID(0x772AE7C1);

            } else {

                pxData->SetAnimParamHashID(0x209AEBDD);
            }

            // unrec +0x0767: jmp 0x1720333

            pxData->SetAnimParamHashID(0u);


            pxData->SetMoveID(Sniper2_Move_ToProne::GetStaticHash());
            // unrec +0x0781: jmp 0x17205c5




            pxData->SetMoveID(Sniper2_Move_ToStand::GetStaticHash());
            // unrec +0x0794: jmp 0x17205c5




            pxData->SetMoveID(Sniper2_Move_ToCrouch::GetStaticHash());
            // unrec +0x07A7: jmp 0x17205c5




            pxData->SetRevertPhysicsObject(m_uMoveTestsBits >> 14 & 1);
            pxData->SetMoveID(Sniper2_Move_ToIncapacitated::GetStaticHash());
            // unrec +0x07D2: jmp 0x17205c5




            if (m_xOwner.GetStanceCoverTransitionPending() == SNIPER2_PRONE) {

                pxData->SetMoveID(Sniper2_Move_ToCrouch::GetStaticHash());

            } else {

                pxData->SetMoveID(Sniper2_Move_EnterCover::GetStaticHash());
            }
            // unrec +0x0805: jmp 0x17205c5




            pxData->SetMoveID(Sniper2_Move_ExitCover::GetStaticHash());
            if (m_xOwner.GetStanceCoverTransitionPending() == SNIPER2_NUM_STANCES) {

                // unrec +0x083B: je 0x1720454
                // unrec +0x084C: je 0x1720454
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
            // unrec +0x08BD: jmp 0x17205c5




            pxData->SetMoveID(Sniper2_Move_Cover_CornerTurn::GetStaticHash());
            // unrec +0x08D0: jmp 0x17205c5




            pxData->SetMoveID(Sniper2_Move_CoverEmerge::GetStaticHash());
            // unrec +0x08F2: je 0x172050f

            // unrec +0x0903: jne 0x17204eb

            // unrec +0x0905: sub esp, 0xc
            // unrec +0x0908: mov ecx, esp
            // unrec +0x091C: call 0xae7bb5
            // unrec +0x0924: call 0xb1d503
            // unrec +0x0929: jmp 0x172050f
            // unrec +0x092B: sub esp, 0xc
            // unrec +0x092E: mov ecx, esp
            // unrec +0x0942: call 0xae7bb5
            // unrec +0x094A: call 0xb1d503
            // unrec +0x094F: jmp 0x17205c5



            pxData->SetMoveID(Sniper2_Move_EnterCover::GetStaticHash());
            // unrec +0x0962: jmp 0x17205c5




            pxData->SetMoveID(Sniper2_Move_Cover_StopAtEnd::GetStaticHash());
            // unrec +0x0975: jmp 0x17205c5




            pxData->SetMoveID(Sniper2_Move_Prone_EdgeTurn::GetStaticHash());
            // unrec +0x0990: sub esp, 0xc
            // unrec +0x0993: mov ecx, esp
            // unrec +0x0995: push eax
            // unrec +0x0996: call 0xb0a4b2
            // unrec +0x099E: call 0xb1d503
        } else {
            ASURA_ASSERT(false, "Requested start of unknown move");
            Asura_Network::DestroyMessage(pxMessage);
            return;
        }


        // unrec +0x0A17: mov eax, dword ptr [edx + 4]
        // unrec +0x0A1A: mov ecx, dword ptr [eax + 4]
        // unrec +0x0A23: lea ecx, [edx + ecx + 4]
        // unrec +0x0A27: call 0xb249d4
        // unrec +0x0A2C: push eax
        // unrec +0x0A30: call 0xafd9ec
        // unrec +0x0A47: mov eax, dword ptr [edx + 4]
        // unrec +0x0A4A: mov ecx, dword ptr [eax + 4]
        // unrec +0x0A53: lea ecx, [edx + ecx + 4]
        // unrec +0x0A57: call 0xb249d4
        // unrec +0x0A5C: push eax
        // unrec +0x0A60: call 0xb19c23
        // unrec +0x0A7D: mov ecx, dword ptr [eax + 4]
        // unrec +0x0A80: mov edx, dword ptr [ecx + 4]
        // unrec +0x0A89: lea ecx, [eax + edx + 4]
        // unrec +0x0A93: mov eax, dword ptr [edx + 4]
        // unrec +0x0A96: mov edx, dword ptr [eax + 4]
        // unrec +0x0A9F: mov edx, dword ptr [eax + edx + 4]
        // unrec +0x0AA3: mov eax, dword ptr [edx + 0x10]
        // unrec +0x0AA6: call eax
        pxData->SetIgnoredByOwner(true);
        Asura_Network::Send(pxMessage, true, true);
    }
} // pdbx: the closing brace's line entry is line 1092
// pdbx: overlap: the first line entry of Sniper2_Actor_MoveTestsHandler::RequestMoveStart is line 1095, but line 1108 is the first free one
// match: 0x01720B20
// Sniper2_Actor_MoveTestsHandler::RequestMoveStart
bool Sniper2_Actor_MoveTestsHandler::RequestMoveStart(bool bCoverMove)
{
    // pdbx: partial lift (26 of 268 instructions unrecognised)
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
                    // unrec +0x0199: jmp 0x1720e3a
                    if (m_eMoveType == SNIPER2_COVER_EMERGE) {

                        if (IsInCoverExitInSituRegions()) {

                            if (m_xOwner.GetActorCamera()) {

                                // unrec +0x0205: mov edx, dword ptr [ecx + 4]
                                // unrec +0x0208: mov eax, dword ptr [edx + 8]
                                // unrec +0x0211: lea ecx, [ecx + eax + 4]
                                // unrec +0x021D: mov eax, dword ptr [edx + 4]
                                // unrec +0x0220: mov edx, dword ptr [eax + 8]
                                // unrec +0x0229: mov edx, dword ptr [eax + edx + 4]
                                // unrec +0x022D: mov eax, dword ptr [edx + 8]
                                // unrec +0x0230: call eax
                                // unrec +0x0239: push eax
                                // unrec +0x0240: mov edx, dword ptr [ecx + 4]
                                // unrec +0x0243: mov eax, dword ptr [edx + 8]
                                // unrec +0x024C: lea ecx, [ecx + eax + 4]
                                // unrec +0x0258: mov eax, dword ptr [edx + 4]
                                // unrec +0x025B: mov edx, dword ptr [eax + 8]
                                // unrec +0x0264: mov edx, dword ptr [eax + edx + 4]
                                // unrec +0x0268: mov eax, dword ptr [edx + 4]
                                // unrec +0x026B: call eax
                                // unrec +0x0274: push eax
                                // unrec +0x0296: call 0xb1e304
                            }
                            m_xOwner.SetCoverState(SNIPER2_COVER_EMERGED_TOP);
                            return false;
                        }
                    } else {
                        if (m_eMoveType == SNIPER2_COVER_RETURN) {
                            if (m_xOwner.IsEmergedTop()) {
                                // unrec +0x02E3: fxch st(1)
                                // unrec +0x02E5: fucompi st(1)
                                // unrec +0x02E7: fstp st(0)
                                // unrec +0x02E9: lahf
                                // unrec +0x02EA: test ah, 0x44
                                // unrec +0x02ED: jp 0x1720e23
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
} // pdbx: the closing brace's line entry is line 1189
// pdbx: overlap: the first line entry of Sniper2_Actor_MoveTestsHandler::DistanceToObject is line 1193, but line 1207 is the first free one
// match: 0x01720FB0
// Sniper2_Actor_MoveTestsHandler::DistanceToObject
float Sniper2_Actor_MoveTestsHandler::DistanceToObject(const Asura_Vector_3 &xStartPos, float fmaxDist, const Asura_Vector_3 &xDir, float fStartDist, bool bEnvOnly, Asura_Vector_3 *pxOutputNormal)
{
    return Sniper2_Actor_MoveTestsHandler::DistanceToObject(xStartPos, fmaxDist, xDir, m_uExtraFlagsToIgnore, m_xOwnerPhysHandle, fStartDist, bEnvOnly, pxOutputNormal);
} // pdbx: the closing brace's line entry is line 1195
// pdbx: overlap: the first line entry of Sniper2_Actor_MoveTestsHandler::DistanceToObject is line 1201, but line 1214 is the first free one
// match: 0x01721040
// Sniper2_Actor_MoveTestsHandler::DistanceToObject
float Sniper2_Actor_MoveTestsHandler::DistanceToObject(const Asura_Vector_3 &xStartPos, float fmaxDist, const Asura_Vector_3 &xDir, unsigned short usFlagsToIgnore, int xHandle, float fStartDist, bool bEnvOnly, Asura_Vector_3 *pxOutputNormal)
{
    // pdbx: partial lift (17 of 240 instructions unrecognised)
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
            // unrec +0x01D5: je 0x1721240
            bIgnoreResult = bIgnoreResult | pxClient->IsIgnoredForMoves();
            // unrec +0x0209: je 0x1721274
            bIgnoreResult = bIgnoreResult | pxClient->IsIgnoredForCover();
            // unrec +0x023D: je 0x17212a8
            bIgnoreResult = bIgnoreResult | pxClient->IsIgnoredForProne();
        } else {
            if (pxRigidBody != NULL) {
            } else {
            }
            pxContainer = NULL;
            if (pxContainer != NULL) {
                // unrec +0x02BA: je 0x1721325
                bIgnoreResult = bIgnoreResult | pxContainer->IsIgnoredForMoves();
                // unrec +0x02EE: je 0x1721359
                bIgnoreResult = bIgnoreResult | pxContainer->IsIgnoredForCover();
            } else {
                bIgnoreResult = true;
            }
        }
    } else {
        // unrec +0x0338: fxch st(1)
        // unrec +0x033A: fucompi st(1)
        // unrec +0x033C: fstp st(0)
        // unrec +0x033E: lahf
        // unrec +0x033F: test ah, 0x44
        // unrec +0x0342: jnp 0x17213a1
        bIgnoreResult = (xMoveResults.GetLastCollisonFaceFlags() & usFlagsToIgnore) != 0;
    }
    // unrec +0x036E: fxch st(1)
    // unrec +0x0370: fucompi st(1)
    // unrec +0x0372: fstp st(0)
    // unrec +0x0374: lahf
    // unrec +0x0375: test ah, 0x44
    // unrec +0x0378: jnp 0x17213f4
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
} // pdbx: the closing brace's line entry is line 1288
// pdbx: overlap: the first line entry of Sniper2_Actor_MoveTestsHandler::IsVolumeFree is line 1291, but line 1292 is the first free one
// match: 0x01721A90
// Sniper2_Actor_MoveTestsHandler::IsVolumeFree
bool Sniper2_Actor_MoveTestsHandler::IsVolumeFree(const Asura_Bounding_Box &xVolume, const Asura_Vector_3 &xPos, const Asura_Matrix_3x3 &xOri, bool bStatic, bool bDynamic, bool bEnv)
{
    return Sniper2_Actor_MoveTestsHandler::IsVolumeFree(xVolume, xPos, xOri, m_uExtraFlagsToIgnore, m_xOwnerPhysHandle, bStatic, bDynamic, bEnv);
} // pdbx: the closing brace's line entry is line 1293
// pdbx: overlap: the first line entry of Sniper2_Actor_MoveTestsHandler::IsVolumeFree is line 1300, but line 1299 is the first free one
// match: 0x01721B20
// Sniper2_Actor_MoveTestsHandler::IsVolumeFree
bool Sniper2_Actor_MoveTestsHandler::IsVolumeFree(const Asura_Bounding_Box &xVolume, const Asura_Vector_3 &xPos, const Asura_Matrix_3x3 &xOri, unsigned short usFlagsToIgnore, int xHandle, bool bStatic, bool bDynamic, bool bEnv)
{
    // pdbx: partial lift (11 of 221 instructions unrecognised)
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
    // unrec +0x0178: fxch st(1)
    // unrec +0x017A: fucompi st(1)
    // unrec +0x017C: fstp st(0)
    // unrec +0x017E: lahf
    // unrec +0x017F: test ah, 0x44
    // unrec +0x0182: jnp 0x1721cb0
    // unrec +0x018E: jmp 0x1721cba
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
                // unrec +0x0234: je 0x1721d7f
                bIgnoreResult = bIgnoreResult | pxClient->IsIgnoredForMoves();
                // unrec +0x0268: je 0x1721db3
                bIgnoreResult = bIgnoreResult | pxClient->IsIgnoredForCover();
            } else {
                if (pxRigidBody != NULL) {
                } else {
                }
                pxContainer = NULL;
                if (pxContainer != NULL) {
                    // unrec +0x02E5: je 0x1721e30
                    bIgnoreResult = bIgnoreResult | pxContainer->IsIgnoredForMoves();
                    // unrec +0x0319: je 0x1721e64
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
    // pdbx: partial lift (19 of 234 instructions unrecognised)
    float fRet;
    bool bIgnoreResult;
    Asura_Physics_RigidBodyInstance *pxRigidBody;
    Sniper2_ClientEntity_PhysicsObject *pxClient;
    Sniper2_ClientEntity_Container *pxContainer;
    fRet = fINVALID_MEASUREMENT;
    Asura_OBB xOBB(fMQ_BS_RADIUS);
    Asura_AVector3 xStart(xStartPos);
    // unrec +0x0071: push ecx
    // unrec +0x0072: fstp dword ptr [esp]
    // unrec +0x007B: call 0xafdcad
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
            // unrec +0x01DA: je 0x1722695
            bIgnoreResult = bIgnoreResult | pxClient->IsIgnoredForMoves();
            // unrec +0x0212: je 0x17226cd
            bIgnoreResult = bIgnoreResult | pxClient->IsIgnoredForCover();
        } else {

            if (pxRigidBody != NULL) {
            } else {
            }
            pxContainer = NULL;
            if (pxContainer != NULL) {
                // unrec +0x0293: je 0x172274e
                bIgnoreResult = bIgnoreResult | pxContainer->IsIgnoredForMoves();

                // unrec +0x02CB: je 0x1722786

                bIgnoreResult = bIgnoreResult | pxContainer->IsIgnoredForCover();


            } else {


                bIgnoreResult = true;
            }
        }
    } else {
        // unrec +0x0315: fxch st(1)
        // unrec +0x0317: fucompi st(1)
        // unrec +0x0319: fstp st(0)
        // unrec +0x031B: lahf
        // unrec +0x031C: test ah, 0x44
        // unrec +0x031F: jnp 0x17227d1
        bIgnoreResult = (xMoveResults.GetLastCollisonFaceFlags() & m_uExtraFlagsToIgnore) != 0;
    }
    // unrec +0x034E: fxch st(1)
    // unrec +0x0350: fucompi st(1)
    // unrec +0x0352: fstp st(0)
    // unrec +0x0354: lahf
    // unrec +0x0355: test ah, 0x44
    // unrec +0x0358: jnp 0x172280d
    if (!bIgnoreResult) {
        fRet = fStartHeight - xMoveResults.GetAllowedDisplacement().Magnitude();
    }
    Sniper2_Actor_MoveTestsHandler::ShowTestRay(Asura_Vector_3(xMoveQuery.GetStartPosition()), Asura_Vector_3(0.0f, 1.0f, 0.0f));
    return fRet;
} // pdbx: the closing brace's line entry is line 1514
// pdbx: overlap: the first line entry of Sniper2_Actor_MoveTestsHandler::HasObjectAhead is line 1518, but line 1518 is the first free one
// match: 0x01722A40
// Sniper2_Actor_MoveTestsHandler::HasObjectAhead
bool Sniper2_Actor_MoveTestsHandler::HasObjectAhead(float fMinHeight, float fDist, bool bEnvOnly)
{
    // pdbx: partial lift (6 of 210 instructions unrecognised)
    Asura_Bounding_Box xFirstTest1BB;
    float fDistToObj;
    Asura_Bounding_Box xFirstTest2BB;
    Asura_Matrix_3x3 xMat(m_xOriForTests);
    Asura_Vector_3 xNormal(0.0f, 0.0f, 0.0f);
    Asura_Vector_3 xBoxPos = m_xPosForTests + m_xDirForTests * fDist - Asura_Vector_3(0.0f, fMinHeight, 0.0f);
    fDistToObj = DistanceToObject(m_xPosForTests - Asura_Vector_3(0.0f, fMinHeight, 0.0f), fDist + Sniper2_Actor_MoveTestsHandler::s_fObjectDetectionBoxesDepth, m_xDirForTests, 0.0f, bEnvOnly, &xNormal);
    if (fDist + Sniper2_Actor_MoveTestsHandler::s_fObjectDetectionBoxesDepth > fDistToObj) {
        // unrec +0x0129: fxch st(1)
        // unrec +0x012B: fucompi st(1)
        // unrec +0x012D: fstp st(0)
        // unrec +0x012F: lahf
        // unrec +0x0130: test ah, 0x44
        // unrec +0x0133: jnp 0x1722c0f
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
// pdbx: overlap: the first line entry of Sniper2_Actor_MoveTestsHandler::IsInCoverExitInSituRegions is line 1563, but line 1560 is the first free one
// match: 0x01722EF0
// Sniper2_Actor_MoveTestsHandler::IsInCoverExitInSituRegions
bool Sniper2_Actor_MoveTestsHandler::IsInCoverExitInSituRegions()
{
    // pdbx: partial lift (1 of 63 instructions unrecognised)
    float fCosLimitRight;
    float fDP;
    float fCosLimitLeft;
    Asura_Vector_3 xCP = m_xLookDir ^ m_xFacingDir;
    fDP = m_xLookDir * m_xFacingDir;
    fCosLimitLeft = Asura_Maths::Cosine(Sniper2_Actor_MoveTestsHandler::s_fCoverInSituAngleLimitLeft);
    fCosLimitRight = Asura_Maths::Cosine(Sniper2_Actor_MoveTestsHandler::s_fCoverInSituAngleLimitRight);
    // unrec +0x0091: je 0x1722fad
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
    // pdbx: partial lift (92 of 2002 instructions unrecognised)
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
    // unrec +0x0107: je 0x17231e9
    if (m_xOwner.IsEmergedTop()) {
        m_uActorSummaryBits = m_uActorSummaryBits & 0xFFFFFBFF | (!m_xOwner.IsPlayerThrowingGrenadeFromCover() & 1) << 10;
        m_xCoverBoundMovement.Zero();
        // unrec +0x0183: jne 0x172324d
        m_uMoveTestsBits = m_uMoveTestsBits & 0xFFFFEFFF;
        // unrec +0x01AC: je 0x1723273
        m_xFacingDir = m_xCoverMoveDirection;
        m_xDirForTests = m_xFacingDir.operator-();
        Asura_Maths::OrientationFromDirection(m_xOriForTests, m_xDirForTests);
        if (bStationary) {
            xReversePlayerSpaceInput.Zero();
            xReversePlayerSpaceInputDir.Zero();
        } else {
            Asura_Vector_3 xLookDir;
            m_xOwner.GetLookDirection(xLookDir);
            // unrec +0x0236: push ecx
            // unrec +0x0237: fstp dword ptr [esp]
            // unrec +0x0242: push ecx
            // unrec +0x0243: fstp dword ptr [esp]
            // unrec +0x0246: call 0x1725950
            // unrec +0x024E: fstp dword ptr [ebp - 0x5c]
            Asura_Euler_3 xEuler(0.0f, fHeading, 0.0f);
            Asura_Quat xRotation(xEuler);
            xReversePlayerSpaceInput = xRotation.RotateVector(xInput);
            // unrec +0x02A9: je 0x172337c
            xReversePlayerSpaceInput = m_xOriForTests.ApplyTranspose(xReversePlayerSpaceInput);
            // unrec +0x02CA: jmp 0x17233f5
            // unrec +0x02E9: mov edx, dword ptr [ecx + 4]
            // unrec +0x02EC: mov eax, dword ptr [edx + 8]
            // unrec +0x02F5: lea ecx, [ecx + eax + 4]
            // unrec +0x0301: mov eax, dword ptr [edx + 4]
            // unrec +0x0304: mov edx, dword ptr [eax + 8]
            // unrec +0x030D: mov edx, dword ptr [eax + edx + 4]
            // unrec +0x0311: mov eax, dword ptr [edx + 8]
            // unrec +0x0314: call eax
            // unrec +0x031D: mov ecx, eax
            // unrec +0x031F: call 0xb24a3d
            // unrec +0x0324: push eax
            // unrec +0x0328: call 0xae681e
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
                                            // unrec +0x0747: fxch st(1)
                                            // unrec +0x0749: fucompi st(1)
                                            // unrec +0x074B: fstp st(0)
                                            // unrec +0x074D: lahf
                                            // unrec +0x074E: test ah, 0x44
                                            // unrec +0x0751: jp 0x172380e
                                            if (Sniper2_Actor_MoveTestsHandler::s_bContextMovePrompted) {
                                                Update();
                                                if (Sniper2_Actor_MoveTestsHandler::s_bContextMovePrompted) {
                                                    if (IsMovePending()) {
                                                        // unrec +0x078F: jne 0x1723861
                                                        // unrec +0x07A0: jne 0x1723861
                                                        if (IsMovePending()) {
                                                            xInput.Zero();
                                                        }
                                                        return;
                                                    }
                                                    m_uExtraFlagsToIgnore = 16384;
                                                    // unrec +0x07D9: je 0x17238a0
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
                                                                    // unrec +0x0B3F: je 0x1723eb8
                                                                    if (bEmergeRequest) {
                                                                        if (bReloading) {
                                                                            m_eCoverMoveType = SNIPER2_COVER_RETURN;
                                                                            // unrec +0x0B78: je 0x1723d3a


                                                                            Asura_Vector_3 xDiff = m_xPosForTests - m_xCoverMovePosition;
                                                                            // unrec +0x0BA8: fxch st(1)
                                                                            // unrec +0x0BAA: fcompi st(1)
                                                                            // unrec +0x0BAC: fstp st(0)
                                                                            // unrec +0x0BAE: jb 0x1723cd2
                                                                            Asura_Vector_3 xBackup(m_xLookDir);
                                                                            m_xLookDir = m_xFacingDir.operator-();
                                                                            if (!CanEnterCover()) {

                                                                                m_eCoverMoveType = SNIPER2_EXIT_COVER;

                                                                            } else {

                                                                                m_eCoverMoveType = SNIPER2_COVER_RETURN;
                                                                            }

                                                                            m_xLookDir = xBackup;

                                                                            // unrec +0x0C3B: mov ecx, dword ptr [eax + 4]
                                                                            // unrec +0x0C3E: mov edx, dword ptr [ecx + 8]
                                                                            // unrec +0x0C47: lea ecx, [eax + edx + 4]
                                                                            // unrec +0x0C53: mov eax, dword ptr [edx + 4]
                                                                            // unrec +0x0C56: mov edx, dword ptr [eax + 8]
                                                                            // unrec +0x0C5F: mov edx, dword ptr [eax + edx + 4]
                                                                            // unrec +0x0C63: mov eax, dword ptr [edx + 8]
                                                                            // unrec +0x0C66: call eax
                                                                            // unrec +0x0C6F: mov ecx, eax
                                                                            // unrec +0x0C71: call 0xae358d
                                                                            // unrec +0x0C76: push eax
                                                                            // unrec +0x0C80: call 0xae681e
                                                                            // unrec +0x0C85: jmp 0x1723ea1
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
                                                                        // unrec +0x0E17: je 0x1723ee7
                                                                        // unrec +0x0E28: jne 0x1723ee7
                                                                        xInput.Zero();
                                                                        return;

                                                                        // unrec +0x0E46: jne 0x1723f6f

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
                                                                            // unrec +0x0F90: je 0x1724e97
                                                                        }

                                                                        // unrec +0x0FA5: je 0x1724124


                                                                        fRealDistance = DistanceToObject(m_xPosForTests - Asura_Vector_3(0.0f, Sniper2_Actor_MoveTestsHandler::s_fCoverMinimumHeight / 2.0f, 0.0f), Sniper2_Actor_MoveTestsHandler::s_fDistanceToCover * 1.5f, m_xCoverMoveDirection.operator-(), 0.0f, false, NULL);
                                                                        m_xPosForTests = m_xPosForTests - m_xCoverMoveDirection * (fRealDistance - Sniper2_Actor_MoveTestsHandler::s_fDistanceToCover);


                                                                        m_uActorSummaryBits = m_uActorSummaryBits & 0xFFFFFEFF;

                                                                        if (!bLeftInput) {
                                                                            if (bRightInput) {
                                                                                // unrec +0x10BE: je 0x17241b7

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
                                                                                            // unrec +0x1142: fxch st(1)
                                                                                            // unrec +0x1144: fucompi st(1)
                                                                                            // unrec +0x1146: fstp st(0)
                                                                                            // unrec +0x1148: lahf
                                                                                            // unrec +0x1149: test ah, 0x44
                                                                                            // unrec +0x114C: jnp 0x1724e2a
                                                                                            m_uExtraFlagsToIgnore = 24576;
                                                                                            Asura_Vector_3 xFloorNormal(0.0f, 0.0f, 0.0f);
                                                                                            Asura_Vector_3 xFloorPos = m_xPosForTests + m_xDirForTests * Sniper2_Actor_MoveTestsHandler::s_fCoverMinimumWidth;
                                                                                            fFloorProbe = Sniper2_Actor_MoveTestsHandler::s_fCoverMinimumHeight + Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric;
                                                                                            fDist = DistanceToObject(xFloorPos - Asura_Vector_3(0.0f, fFloorProbe, 0.0f), 2.0f * fFloorProbe, Asura_Vector_3(0.0f, 1.0f, 0.0f), 0.0f, false, &xFloorNormal);
                                                                                            if (fDist != fINVALID_MEASUREMENT) {
                                                                                                // unrec +0x1276: fstp dword ptr [esp]
                                                                                                // unrec +0x1279: fstp dword ptr [ebp - 0x8c0]
                                                                                                // unrec +0x127F: call 0x171f2d0
                                                                                                // unrec +0x128D: fcompi st(1)
                                                                                                // unrec +0x128F: fstp st(0)
                                                                                                // unrec +0x1291: jbe 0x1724412
                                                                                                Asura_Vector_3 xFloor(0.0f, 0.0f, 0.0f);
                                                                                                Asura_Maths::ResolveToPlane<Asura_Vector_3>(m_xOriForTests.GetColumn0(), xFloorNormal, xFloor);
                                                                                                // unrec +0x1329: fxch st(1)
                                                                                                // unrec +0x132B: fcompi st(1)
                                                                                                // unrec +0x132D: fstp st(0)
                                                                                                // unrec +0x132F: jbe 0x1724403
                                                                                                xFloorPos.y = fDist - Sniper2_Actor_MoveTestsHandler::s_fCoverMinimumWidth + xFloorPos.y;
                                                                                                // unrec +0x1351: jmp 0x1724410
                                                                                                xInput.Zero();
                                                                                                return;
                                                                                            } else {
                                                                                                xInput.Zero();
                                                                                                return;
                                                                                            }
                                                                                            m_uExtraFlagsToIgnore = 16384;



                                                                                            if (bRightInput) {
                                                                                                // unrec +0x1395: je 0x172446b
                                                                                            }
                                                                                            if (bLeftInput && !bLeftInput) {
                                                                                                bCanPlaceBox1 = false;
                                                                                                bCanPlaceBox2 = false;
                                                                                                // unrec +0x13D8: jne 0x17246a4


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


                                                                                                // unrec +0x15F2: jmp 0x17246b2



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

                                                                                                        // unrec +0x16DA: jne 0x172479a

                                                                                                        CheckConvexCorner(xReversePlayerSpaceInput);

                                                                                                        // unrec +0x16E8: jmp 0x17247b8


                                                                                                        if (!CanEmergeTop(true)) {

                                                                                                            xInput.Zero();
                                                                                                            return;
                                                                                                        }


                                                                                                    } else {

                                                                                                        // unrec +0x1719: jne 0x1724808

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
                                                                                                            // unrec +0x18C9: fstp dword ptr [esp]
                                                                                                            // unrec +0x18CC: fstp dword ptr [ebp - 0x8c0]
                                                                                                            // unrec +0x18D2: call 0x171f2d0
                                                                                                            // unrec +0x18E0: fxch st(1)
                                                                                                            // unrec +0x18E2: fcompi st(1)
                                                                                                            // unrec +0x18E4: fstp st(0)
                                                                                                            // unrec +0x18E6: jbe 0x1724b46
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

                                                                                                        // unrec +0x1AF1: jne 0x1724bec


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


                                                                                                // unrec +0x1D09: fxch st(1)
                                                                                                // unrec +0x1D0B: fcompi st(1)
                                                                                                // unrec +0x1D0D: fstp st(0)
                                                                                                // unrec +0x1D0F: jbe 0x1724e28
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
} // pdbx: the closing brace's line entry is line 2229
// pdbx: overlap: the first line entry of Sniper2_Actor_MoveTestsHandler::GetNewCoverFaceState is line 2232, but line 2252 is the first free one
// match: 0x01725B20
// Sniper2_Actor_MoveTestsHandler::GetNewCoverFaceState
Sniper2_CoverState Sniper2_Actor_MoveTestsHandler::GetNewCoverFaceState(bool bLeftInput, bool bRightInput, bool bStationary)
{
    // pdbx: partial lift (11 of 145 instructions unrecognised)
    bool bIsDPMiddle;
    bool bShouldFaceLeft;
    bool bShouldFaceRight;
    bool bShouldBeMiddle;
    Asura_Vector_3 xCP = m_xFacingDir ^ m_xLookDir;
    // unrec +0x0055: push ecx
    // unrec +0x0056: fstp dword ptr [esp]
    // unrec +0x0059: call 0x171dea0
    // unrec +0x0064: fstp dword ptr [esp]
    // unrec +0x0067: fstp dword ptr [ebp - 0x114]
    // unrec +0x006D: call 0x171f2d0
    // unrec +0x0075: fld dword ptr [ebp - 0x114]
    // unrec +0x007B: fcompi st(1)
    // unrec +0x007D: fstp st(0)
    // unrec +0x007F: jbe 0x1725bad
    // unrec +0x008B: jmp 0x1725bb7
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
} // pdbx: the closing brace's line entry is line 2257
// pdbx: overlap: the first line entry of Sniper2_Actor_MoveTestsHandler::CheckConcaveCorner is line 2260, but line 2321 is the first free one
// match: 0x01725E20
// Sniper2_Actor_MoveTestsHandler::CheckConcaveCorner
void Sniper2_Actor_MoveTestsHandler::CheckConcaveCorner(Asura_Vector_3 &xInput)
{
    // pdbx: partial lift (17 of 323 instructions unrecognised)
    float fDist;
    float fAmount;
    Asura_Vector_3 xStartPos = m_xPosForTests - m_xFacingDir * Sniper2_Actor_MoveTestsHandler::s_fDistanceToCover * 0.949999988f - Asura_Vector_3(0.0f, Sniper2_Actor_MoveTestsHandler::s_fCoverMinimumHeight / 2.0f, 0.0f);
    Asura_Vector_3 xObjectNormal(0.0f, 0.0f, 0.0f);
    fDist = DistanceToObject(xStartPos, Sniper2_Actor_MoveTestsHandler::s_fCoverMinimumWidth, m_xDirForTests, 0.0f, false, &xObjectNormal);
    if (Sniper2_Actor_MoveTestsHandler::s_fCoverMinimumWidth > fDist) {
        // unrec +0x0101: je 0x1725f3a
        xInput.Zero();
        m_eCoverMoveType = SNIPER2_NONE;
        return;
        Asura_Vector_3 xWallNormal(0.0f, 0.0f, 0.0f);
        // unrec +0x01A4: fxch st(1)
        // unrec +0x01A6: fcompi st(1)
        // unrec +0x01A8: fstp st(0)
        // unrec +0x01AA: ja 0x1725ffb
        // unrec +0x01BE: fstp dword ptr [esp]
        // unrec +0x01C1: fstp dword ptr [ebp - 0x27c]
        // unrec +0x01C7: call 0x171f2d0
        // unrec +0x01D5: fcompi st(1)
        // unrec +0x01D7: fstp st(0)
        // unrec +0x01D9: jbe 0x1726012
        xInput.Zero();
        m_eCoverMoveType = SNIPER2_NONE;
        // unrec +0x01ED: jmp 0x1726288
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
            // unrec +0x0398: fxch st(1)
            // unrec +0x039A: fcompi st(1)
            // unrec +0x039C: fstp st(0)
            // unrec +0x039E: jbe 0x1726262
            m_xCoverMovePosition += Asura_Vector_3(0.0f, Sniper2_Actor_MoveTestsHandler::s_fCoverMinimumHeight / 2.0f, 0.0f);
            m_xCoverMoveDirection = xObjectNormal;
            m_xCoverMovePosition += m_xCoverMoveDirection * Sniper2_Actor_MoveTestsHandler::s_fDistanceToCover;
            m_eCoverMoveType = SNIPER2_COVER_CORNERING;
            m_uExtraFlagsToIgnore = 16384;
            CoverFloorVerification(m_xCoverMovePosition, m_xCoverMoveDirection);
            // unrec +0x0440: jmp 0x172626c
            m_eCoverMoveType = SNIPER2_NONE;
            xInput.Zero();
        } else {
            xInput.Zero();
            m_eCoverMoveType = SNIPER2_NONE;
        }
        return;
    }
    m_eCoverMoveType = SNIPER2_NONE;
} // pdbx: the closing brace's line entry is line 2350
// pdbx: overlap: the first line entry of Sniper2_Actor_MoveTestsHandler::CheckConvexCorner is line 2353, but line 2386 is the first free one
// match: 0x017264A0
// Sniper2_Actor_MoveTestsHandler::CheckConvexCorner
void Sniper2_Actor_MoveTestsHandler::CheckConvexCorner(Asura_Vector_3 &xInput)
{
    // pdbx: partial lift (13 of 330 instructions unrecognised)
    float fDist;
    Asura_Vector_3 xStartPos;
    float fDP;
    float fAmount;
    // unrec +0x0090: call 0xaf58b9
    xStartPos.y = xStartPos.y - Sniper2_Actor_MoveTestsHandler::s_fCoverMinimumHeight / 2.0f;
    Asura_Vector_3 xObjectNormal(0.0f, 0.0f, 0.0f);
    fDist = DistanceToObject(xStartPos, Sniper2_Actor_MoveTestsHandler::s_fCoverMinimumWidth, m_xFacingDir.operator-(), 0.0f, false, &xObjectNormal);
    if (Sniper2_Actor_MoveTestsHandler::s_fCoverMinimumWidth > fDist) {
        Asura_Vector_3 xWallNormal(0.0f, 0.0f, 0.0f);
        fDP = xObjectNormal * xWallNormal;
        if (fDP >= Asura_Maths::Cosine(Sniper2_Actor_MoveTestsHandler::s_fConvexCornerAngleMin)) {
            // unrec +0x01FA: fxch st(1)
            // unrec +0x01FC: fcompi st(1)
            // unrec +0x01FE: fstp st(0)
            // unrec +0x0200: jbe 0x1726953
            // unrec +0x0218: fstp dword ptr [esp]
            // unrec +0x021B: fstp dword ptr [ebp - 0x2b0]
            // unrec +0x0221: call 0x171f2d0
            // unrec +0x0229: fld dword ptr [ebp - 0x2b0]
            // unrec +0x022F: fxch st(1)
            // unrec +0x0231: fcompi st(1)
            // unrec +0x0233: fstp st(0)
            // unrec +0x0235: jbe 0x1726953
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
} // pdbx: the closing brace's line entry is line 2423
// pdbx: overlap: the first line entry of Sniper2_Actor_MoveTestsHandler::RequestEndOfCoverMove is line 2426, but line 2447 is the first free one
// match: 0x01726B30
// Sniper2_Actor_MoveTestsHandler::RequestEndOfCoverMove
void Sniper2_Actor_MoveTestsHandler::RequestEndOfCoverMove(bool bFloorCheck, bool bTopCheck, bool bBottomCheck, bool bAtRightEnd)
{
    // pdbx: partial lift (18 of 283 instructions unrecognised)
    float fWorst;
    m_uActorSummaryBits = m_uActorSummaryBits | 64;
    fWorst = fINVALID_MEASUREMENT;
    Asura_Vector_3 xStartPos;
    if (bTopCheck) {
        // unrec +0x00C9: call 0xb18f08
        // unrec +0x00CE: push eax
        // unrec +0x00D2: call 0xae681e
        xStartPos.y = xStartPos.y - (Sniper2_Actor_MoveTestsHandler::s_fCoverMinimumHeight - Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric);
        fWorst = DistanceToObject(xStartPos, Sniper2_Actor_MoveTestsHandler::s_fCoverMinimumWidth, m_xDirForTests.operator-(), 0.0f, false, NULL);
    }
    if (bBottomCheck) {
        // unrec +0x01A7: call 0xb18f08
        // unrec +0x01AC: push eax
        // unrec +0x01B0: call 0xae681e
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
            // unrec +0x034C: fstp dword ptr [esp]
            // unrec +0x035C: call 0xaf94e1
            // unrec +0x0361: push eax
            // unrec +0x0368: call 0xb11203
        } else {
            // unrec +0x037E: fstp dword ptr [esp]
            // unrec +0x038E: call 0xaf94e1
            // unrec +0x0393: push eax
            // unrec +0x039A: call 0xb11203
        }
        m_xCoverMoveDirection = m_xDirForTests;
        Asura_Vector_3 xOffset = m_xCoverMovePosition - m_xPosForTests;
        // unrec +0x03D5: fxch st(1)
        // unrec +0x03D7: fcompi st(1)
        // unrec +0x03D9: fstp st(0)
        // unrec +0x03DB: jb 0x1726f53
        m_xPosForTests = m_xCoverMovePosition;
        m_eCoverMoveType = SNIPER2_COVER_END;
        CoverFloorVerification(m_xCoverMovePosition, m_xFacingDir);
        RequestMoveStart(true);
        CheckEmergeFromCover();
    }
} // pdbx: the closing brace's line entry is line 2475
// pdbx: overlap: the first line entry of Sniper2_Actor_MoveTestsHandler::CanEmergeTop is line 2479, but line 2502 is the first free one
// match: 0x01727160
// Sniper2_Actor_MoveTestsHandler::CanEmergeTop
bool Sniper2_Actor_MoveTestsHandler::CanEmergeTop(bool bForceCheck)
{
    // pdbx: partial lift (1 of 80 instructions unrecognised)
    Asura_Bounding_Box xEmergeTestBB;
    // unrec +0x0032: je 0x17271a0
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
} // pdbx: the closing brace's line entry is line 2502
// pdbx: overlap: the first line entry of Sniper2_Actor_MoveTestsHandler::CheckEmergeFromCover is line 2508, but line 2527 is the first free one
// data: 0x01A39990
float dbg_fEmergeRightBackwards = 0.234f;
// data: 0x01A39994
float dbg_fEmergeLeftBackwards = 0.534f;
// match: 0x017273A0
// Sniper2_Actor_MoveTestsHandler::CheckEmergeFromCover
void Sniper2_Actor_MoveTestsHandler::CheckEmergeFromCover()
{
    // pdbx: partial lift (1 of 459 instructions unrecognised)
    float fEmergeSideOffset;
    float fMovementOffset;
    float fEdgeDistance;
    float fEmergedSideBackMove;
    Asura_Bounding_Box xEmergeTestBB;
    float fHeight;
    m_uMoveTestsBits = m_uMoveTestsBits & 0xFFFFEFFF;
    Sniper2_Actor_MoveTestsHandler::s_uCurrentColour = Sniper2_Actor_MoveTestsHandler::s_uMoveColours[13];
    // unrec +0x0054: je 0x172798e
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
    // pdbx: partial lift (62 of 475 instructions unrecognised)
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
    // unrec +0x00A2: mov eax, dword ptr [edx + 4]
    // unrec +0x00A5: mov ecx, dword ptr [eax + 8]
    // unrec +0x00AE: lea ecx, [edx + ecx + 4]
    // unrec +0x00BA: mov edx, dword ptr [eax + 4]
    // unrec +0x00BD: mov eax, dword ptr [edx + 8]
    // unrec +0x00C6: mov eax, dword ptr [edx + eax + 4]
    // unrec +0x00CA: mov edx, dword ptr [eax + 8]
    // unrec +0x00CD: call edx
    // unrec +0x00D6: mov ecx, eax
    // unrec +0x00D8: call 0xaeef1e
    // unrec +0x00DD: push ecx
    // unrec +0x00DE: fstp dword ptr [esp]
    // unrec +0x00EA: call 0xadf302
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
                // unrec +0x01B3: mov eax, dword ptr [edx + 4]
                // unrec +0x01B6: mov ecx, dword ptr [eax + 8]
                // unrec +0x01BF: mov eax, dword ptr [edx + 4]
                // unrec +0x01C2: mov edx, dword ptr [eax + 8]
                // unrec +0x01CB: lea edx, [eax + edx + 4]
                // unrec +0x01D5: mov eax, dword ptr [eax + ecx + 4]
                // unrec +0x01DB: mov ecx, edx
                // unrec +0x01DD: mov edx, dword ptr [eax + 8]
                // unrec +0x01E0: call edx
                // unrec +0x01E9: mov ecx, eax
                // unrec +0x01EB: call 0xae358d
                // unrec +0x01F0: push eax
                // unrec +0x01F7: call 0xb23647
                Asura_Euler_3 xEulerRot;
                xRot.ToEuler(xEulerRot);
                xEulerRot.x = Asura_Maths::ClampToRange<float>(xEulerRot.x, -pxTurret->GetMaxVerticalAngle() / 2.0f, pxTurret->GetMaxVerticalAngle() / 2.0f);
                // unrec +0x02B1: call 0xb0ba74
                // unrec +0x02B9: fstp dword ptr [ebp - 0xf4]
                xRot.FromEuler(xEulerRot);
                // unrec +0x02DE: mov edx, dword ptr [ecx + 4]
                // unrec +0x02E1: mov eax, dword ptr [edx + 8]
                // unrec +0x02EA: mov edx, dword ptr [ecx + 4]
                // unrec +0x02ED: mov ecx, dword ptr [edx + 8]
                // unrec +0x02F6: lea ecx, [edx + ecx + 4]
                // unrec +0x0300: mov eax, dword ptr [edx + eax + 4]
                // unrec +0x0306: mov edx, dword ptr [eax + 8]
                // unrec +0x0309: call edx
                // unrec +0x0312: mov ecx, eax
                // unrec +0x0314: call 0xae358d
                // unrec +0x0319: push eax
                // unrec +0x0327: call 0xb214f5
                // unrec +0x032C: push eax
                // unrec +0x0330: call 0xae681e
            }
        }
    }
    Asura_AVector3 xOSAim(xNewAim);
    xOSAim = xClientOri.ApplyTranspose(xOSAim);
    if (!m_xOwner.IsMoveInProgress()) {
        // unrec +0x03AA: push ecx
        // unrec +0x03AB: fstp dword ptr [esp]
        // unrec +0x03B9: push ecx
        // unrec +0x03BA: fstp dword ptr [esp]
        // unrec +0x03BD: call 0x1725950
        // unrec +0x03C5: fstp dword ptr [ebp - 0x11c]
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
                    // unrec +0x0635: jmp 0x1728442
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
                            // unrec +0x0723: mov eax, dword ptr [edx + 4]
                            // unrec +0x0726: mov ecx, dword ptr [eax + 8]
                            // unrec +0x072F: lea ecx, [edx + ecx + 4]
                            // unrec +0x073B: mov edx, dword ptr [eax + 4]
                            // unrec +0x073E: mov eax, dword ptr [edx + 8]
                            // unrec +0x0747: mov eax, dword ptr [edx + eax + 4]
                            // unrec +0x074B: mov edx, dword ptr [eax + 8]
                            // unrec +0x074E: call edx
                            // unrec +0x0757: push eax
                            // unrec +0x075B: call 0xb1ecaa
                            // unrec +0x0760: movzx eax, al
                            // unrec +0x0763: test eax, eax
                            // unrec +0x0765: jne 0x1728521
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
} // pdbx: the closing brace's line entry is line 2750
// pdbx: overlap: the first line entry of Sniper2_Actor_MoveTestsHandler::IsTurretTurnTargetFree is line 2753, but line 2811 is the first free one
// match: 0x01728C00
// Sniper2_Actor_MoveTestsHandler::IsTurretTurnTargetFree
bool Sniper2_Actor_MoveTestsHandler::IsTurretTurnTargetFree(float fTurnAngleProportion)
{
    // pdbx: partial lift (20 of 206 instructions unrecognised)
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
                    // unrec +0x00FC: push ecx
                    // unrec +0x00FD: fstp dword ptr [esp]
                    // unrec +0x0103: call 0xb1d675
                }
                // unrec +0x011A: mov eax, dword ptr [edx + 4]
                // unrec +0x011D: mov ecx, dword ptr [eax + 8]
                // unrec +0x0126: mov eax, dword ptr [edx + 4]
                // unrec +0x0129: mov edx, dword ptr [eax + 8]
                // unrec +0x0132: lea edx, [eax + edx + 4]
                // unrec +0x013C: mov eax, dword ptr [eax + ecx + 4]
                // unrec +0x0142: mov ecx, edx
                // unrec +0x0144: mov edx, dword ptr [eax + 8]
                // unrec +0x0147: call edx
                // unrec +0x0150: push eax
                // unrec +0x0154: call 0xaf44aa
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
                    // unrec +0x02F9: fxch st(1)
                    // unrec +0x02FB: fucompi st(1)
                    // unrec +0x02FD: fstp st(0)
                    // unrec +0x02FF: lahf
                    // unrec +0x0300: test ah, 0x44
                    // unrec +0x0303: jp 0x1728f11
                } else {
                }
                return false;
            }
        }
    }
    return false;
} // pdbx: the closing brace's line entry is line 2803
// pdbx: overlap: the first line entry of Sniper2_Actor_MoveTestsHandler::IsProneTargetOrientationValid is line 2808, but line 2888 is the first free one
// match: 0x017290F0
// Sniper2_Actor_MoveTestsHandler::IsProneTargetOrientationValid
bool Sniper2_Actor_MoveTestsHandler::IsProneTargetOrientationValid(const Asura_Matrix_3x3 &xTargetOri)
{
    // pdbx: partial lift (18 of 729 instructions unrecognised)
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
    // unrec +0x00C7: fxch st(1)
    // unrec +0x00C9: fcompi st(1)
    // unrec +0x00CB: fstp st(0)
    // unrec +0x00CD: jbe 0x17291c3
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
        // unrec +0x0214: mov eax, dword ptr [edx + 4]
        // unrec +0x0217: mov ecx, dword ptr [eax + 4]
        // unrec +0x0220: lea ecx, [edx + ecx + 4]
        // unrec +0x0224: call 0xb249d4
        // unrec +0x0229: push eax
        // unrec +0x0280: call 0xaf40d6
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
            // unrec +0x046A: mov eax, dword ptr [edx + 4]
            // unrec +0x046D: mov ecx, dword ptr [eax + 4]
            // unrec +0x0476: lea ecx, [edx + ecx + 4]
            // unrec +0x047A: call 0xb249d4
            // unrec +0x047F: push eax
            // unrec +0x04D6: call 0xaf40d6
            // unrec +0x04DB: push eax
            // unrec +0x04E2: call 0xb03c20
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
} // pdbx: the closing brace's line entry is line 2993
// pdbx: overlap: the first line entry of Sniper2_Actor_MoveTestsHandler::IsProneTargetOrientationValid is line 2996, but line 3046 is the first free one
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
} // pdbx: the closing brace's line entry is line 3005
// pdbx: overlap: the first line entry of Sniper2_Actor_MoveTestsHandler::CheckMovementInputLimitation is line 3008, but line 3059 is the first free one
// match: 0x0172A070
// Sniper2_Actor_MoveTestsHandler::CheckMovementInputLimitation
void Sniper2_Actor_MoveTestsHandler::CheckMovementInputLimitation(Asura_Vector_3 &xInput)
{
    // pdbx: partial lift (35 of 782 instructions unrecognised)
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
    // unrec +0x0035: mov eax, dword ptr [edx + 4]
    // unrec +0x0038: mov ecx, dword ptr [eax + 8]
    // unrec +0x0041: mov eax, dword ptr [edx + 4]
    // unrec +0x0044: mov edx, dword ptr [eax + 8]
    // unrec +0x004D: lea edx, [eax + edx + 4]
    // unrec +0x0057: mov eax, dword ptr [eax + ecx + 4]
    // unrec +0x005D: mov ecx, edx
    // unrec +0x005F: mov edx, dword ptr [eax + 8]
    // unrec +0x0062: call edx
    // unrec +0x006B: push eax
    // unrec +0x006F: call 0xb0da77
    Asura_Vector_3 xLocalDown(xMat.e12, xMat.e22, xMat.e32);
    // unrec +0x00A6: fxch st(1)
    // unrec +0x00A8: fcompi st(1)
    // unrec +0x00AA: fstp st(0)
    // unrec +0x00AC: jbe 0x172a1a5
    ASURA_ASSERT(false, "Prone orientation is beyong the slope angle limit, Verify object/collmesh setup in this area");
    if (CanDoProneToCrouchOrStand(false)) {
        m_xOwner.SetStance(SNIPER2_CROUCH, false);
    }
    // unrec +0x013F: fxch st(1)
    // unrec +0x0141: fucompi st(1)
    // unrec +0x0143: fstp st(0)
    // unrec +0x0145: lahf
    // unrec +0x0146: test ah, 0x44
    // unrec +0x0149: jp 0x172a1c0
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
        // unrec +0x03CC: mov eax, dword ptr [edx + 4]
        // unrec +0x03CF: mov ecx, dword ptr [eax + 4]
        // unrec +0x03D8: lea ecx, [edx + ecx + 4]
        // unrec +0x03DC: call 0xb249d4
        // unrec +0x03E1: push eax
        // unrec +0x03F3: call 0xaf40d6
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
                    // unrec +0x075A: jmp 0x172a7d0
                    bIgnoreZ = true;
                    xNormal.Zero();
                    if (xInput.x != 0.0f) {
                        if (xInput.x > 0.0f) {
                        } else {
                        }
                        fAddon = xCollBB.MinX - Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric;
                        xStartPos = m_xPosForTests + xLocalX * fAddon + xLocalZ * xCollBB.MaxZ - xLocalDown * Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric;
                        // unrec +0x088B: mov eax, dword ptr [edx + 4]
                        // unrec +0x088E: mov ecx, dword ptr [eax + 4]
                        // unrec +0x0897: lea ecx, [edx + ecx + 4]
                        // unrec +0x089B: call 0xb249d4
                        // unrec +0x08A0: push eax
                        // unrec +0x08B2: call 0xaf40d6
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
                                    // unrec +0x0BA2: jmp 0x172ac18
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
} // pdbx: the closing brace's line entry is line 3149
// pdbx: overlap: the first line entry of Sniper2_Actor_MoveTestsHandler::CanPlaceTrap is line 3157, but line 3217 is the first free one
// data: 0x01A39998
float dbg_fTrapPlacementMaxAllowedVerticalDisplacement = 0.25f;
// match: 0x0172B090
// Sniper2_Actor_MoveTestsHandler::CanPlaceTrap
bool Sniper2_Actor_MoveTestsHandler::CanPlaceTrap(Asura_Vector_3 &xPos, Asura_Quat &xOri, Sniper2_InventoryItem_Trap::TrapType eType, const float fMaxWidth, float &fDepthOverride, float fPlacingDistance)
{
    // pdbx: partial lift (9 of 169 instructions unrecognised)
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
            // unrec +0x00D5: push ecx
            // unrec +0x00D6: fstp dword ptr [esp]
            // unrec +0x00DC: call 0xafdcad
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
            // unrec +0x01E0: fxch st(1)
            // unrec +0x01E2: fucompi st(1)
            // unrec +0x01E4: fstp st(0)
            // unrec +0x01E6: lahf
            // unrec +0x01E7: test ah, 0x44
            // unrec +0x01EA: jnp 0x172b294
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
} // pdbx: the closing brace's line entry is line 3215
// pdbx: overlap: the first line entry of Sniper2_Actor_MoveTestsHandler::CheckAlaHalfLifePlacement is line 3220, but line 3267 is the first free one
// match: 0x0172B530
// Sniper2_Actor_MoveTestsHandler::CheckAlaHalfLifePlacement
bool Sniper2_Actor_MoveTestsHandler::CheckAlaHalfLifePlacement(Asura_Vector_3 &xPos, Asura_Quat &xOri, const float fMaxWidth, float &fDepthOverride, float fPlacingDistance)
{
    // pdbx: partial lift (7 of 286 instructions unrecognised)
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
        // unrec +0x0322: fxch st(1)
        // unrec +0x0324: fcompi st(1)
        // unrec +0x0326: fstp st(0)
        // unrec +0x0328: jbe 0x172b866
        return false;
        // unrec +0x0331: jmp 0x172b8fa
        fHeight = m_xPosForTests.y - xStartPos.y;
        // unrec +0x035D: je 0x172b8ac
        if (fHeight <= Sniper2_Actor_MoveTestsHandler::s_fCrouchHeight + fARM_RAISED_ADDON) {
            // unrec +0x038B: je 0x172b8da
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
} // pdbx: the closing brace's line entry is line 3300
// pdbx: overlap: the first line entry of Sniper2_Actor_MoveTestsHandler::CanDoProneToCrouchOrStand is line 3305, but line 3332 is the first free one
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
} // pdbx: the closing brace's line entry is line 3348
// pdbx: overlap: the first line entry of Sniper2_Actor_MoveTestsHandler::CanDoCrouchToStand is line 3352, but line 3373 is the first free one
// match: 0x0172BE20
// Sniper2_Actor_MoveTestsHandler::CanDoCrouchToStand
bool Sniper2_Actor_MoveTestsHandler::CanDoCrouchToStand()
{
    // pdbx: partial lift (1 of 113 instructions unrecognised)
    Asura_Bounding_Box xStanceTestBB;
    const Sniper2_Collision_Descriptor *pxDesc;
    const Asura_Collision_Box *pxCollBox;
    m_xDirForTests = m_xLookDir;
    // unrec +0x0046: je 0x172be7c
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
} // pdbx: the closing brace's line entry is line 3391
// pdbx: overlap: the first line entry of Sniper2_Actor_MoveTestsHandler::CanDoStandToCrouch is line 3396, but line 3415 is the first free one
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
} // pdbx: the closing brace's line entry is line 3412
// pdbx: overlap: the first line entry of Sniper2_Actor_MoveTestsHandler::CanLieDown is line 3417, but line 3431 is the first free one
// match: 0x0172C180
// Sniper2_Actor_MoveTestsHandler::CanLieDown
bool Sniper2_Actor_MoveTestsHandler::CanLieDown(Sniper2_ActorStance eStanceRequested)
{
    // pdbx: partial lift (24 of 780 instructions unrecognised)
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
    // unrec +0x0244: je 0x172c43d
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
        // unrec +0x0388: fxch st(1)
        // unrec +0x038A: fucompi st(1)
        // unrec +0x038C: fstp st(0)
        // unrec +0x038E: lahf
        // unrec +0x038F: test ah, 0x44
        // unrec +0x0392: jp 0x172c51b
        return false;
    }
    // unrec +0x03A5: sub esp, 0xc
    // unrec +0x03A8: mov edx, esp
    // unrec +0x03AA: push ecx
    // unrec +0x03AB: mov ecx, edx
    // unrec +0x03AD: call 0xb0a4b2
    // unrec +0x03BC: call 0xb1aa1a
    // unrec +0x03C1: fstp dword ptr [ebp - 0x4c]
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
        // unrec +0x04A9: sub esp, 0xc
        // unrec +0x04AC: push esp
        // unrec +0x04C2: call 0xb1aa1a
        // unrec +0x04C7: fstp dword ptr [ebp - 0x94]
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

            // unrec +0x0813: jne 0x172ca34

            if (!ProneFloorVerification(m_xPosForTests, xMovementDir, xBoxNormal, fFrontCheck + fMoreAdjustment, NULL)) {

                if (m_xOwner.IsPlayer() && eStanceRequested == SNIPER2_INCAPACITATED) {

                    m_uMoveTestsBits = m_uMoveTestsBits | 16384;

                } else {

                    return false;
                }

            } else {

                fAdjustment = fAdjustment - fMoreAdjustment;
            }

            // unrec +0x08B2: jmp 0x172ca80

            if (m_xOwner.IsPlayer() && eStanceRequested == SNIPER2_INCAPACITATED) {

                m_uMoveTestsBits = m_uMoveTestsBits | 16384;

            } else {

                return false;
            }
        }


        // unrec +0x090F: jne 0x172cbe4




        Asura_Maths::OrientationFromNormalAndDirection(xNewOri, xBoxNormal, m_xDirForTests);
        xMovementDir = xNewOri.GetColumn2();
        // unrec +0x09B8: call 0xaf58b9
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
    // unrec +0x0ABD: je 0x172cc53

    m_xMovePosition = m_xPosForTests;
    // unrec +0x0AD1: jmp 0x172cc69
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
// pdbx: overlap: the first line entry of Sniper2_Actor_MoveTestsHandler::ProneCollisionTest is line 3702, but line 3699 is the first free one
// match: 0x0172D080
// Sniper2_Actor_MoveTestsHandler::ProneCollisionTest
float Sniper2_Actor_MoveTestsHandler::ProneCollisionTest(float fDistanceCheck, Asura_Vector_3 xTestDir, Sniper2_ActorStance eStance)
{
    // pdbx: partial lift (7 of 222 instructions unrecognised)
    float fDistAdjust;
    fDistAdjust = 0.0f;
    Asura_OBB xOBB(Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric);
    Asura_Matrix_3x3 xTestOri;
    Asura_Maths::OrientationFromDirection(xTestOri, xTestDir);
    xOBB.SetOrientation(Asura_AMatrix3x3(xTestOri));
    Asura_AVector3 xStart(m_xPosForTests);
    // unrec +0x00B8: push ecx
    // unrec +0x00B9: fstp dword ptr [esp]
    // unrec +0x00C2: call 0xafdcad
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
            // unrec +0x023E: je 0x172d2ca
            while (eStance == SNIPER2_INCAPACITATED) {
                Asura_AVector3 xNewStart(xEndPos);
                Asura_Vector_3 xNewDir(xMoveResults.GetLastCollisionNormal());
                Asura_Maths::OrientationFromNormalAndDirection(xOri, xNewDir, xTestDir);
                xNewDir = Asura_Vector_3(xOri.e13, xOri.e23, xOri.e33);
                // unrec +0x02D3: push ecx
                // unrec +0x02D4: fstp dword ptr [esp]
                // unrec +0x02DD: call 0xafdcad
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
} // pdbx: the closing brace's line entry is line 3746
// pdbx: overlap: the first line entry of Sniper2_Actor_MoveTestsHandler::ProneFloorVerification is line 3750, but line 3749 is the first free one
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
} // pdbx: the closing brace's line entry is line 3752

// match: 0x0172D750
// Sniper2_Actor_MoveTestsHandler::ProneFloorVerification
bool Sniper2_Actor_MoveTestsHandler::ProneFloorVerification(const Asura_Vector_3 &xStartPos, const Asura_Vector_3 &xStartDir, const Asura_Vector_3 &xTestDir, unsigned short usFlagsToIgnore, int xHandle, Asura_Vector_3 &xInOutFloorNormal, float fDistCheck, float *pfAdjustment)
{
    // pdbx: partial lift (4 of 276 instructions unrecognised)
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



        // unrec +0x03A0: push ecx
        // unrec +0x03A1: fstp dword ptr [esp]
        // unrec +0x03A4: call 0x1728870
        // unrec +0x03AC: fstp dword ptr [ebp - 0x114]
        Asura_Quat xRotate;
        xRotate.FromRotation(fRollAngle, xMovementDir);
        xLocalNormal = xRotate.RotateVector(xLocalNormal);
        Asura_Maths::OrientationFromNormalAndDirection(xNewOri, xLocalNormal, xStartDir);
        xMovementDir = Asura_Vector_3(xNewOri.e13, xNewOri.e23, xNewOri.e33);
        xInOutFloorNormal += xLocalNormal;
    }
    return true;
} // pdbx: the closing brace's line entry is line 3824
// pdbx: overlap: the first line entry of Sniper2_Actor_MoveTestsHandler::ForceStanceMove is line 3827, but line 3825 is the first free one
// match: 0x0172DE40
// Sniper2_Actor_MoveTestsHandler::ForceStanceMove
void Sniper2_Actor_MoveTestsHandler::ForceStanceMove(Sniper2_ActorStance eStance)
{
    // pdbx: partial lift (1 of 55 instructions unrecognised)
    m_xMoveDirection = m_xFacingDir;
    m_xMovePosition = m_xPosForTests;
    m_eCoverMoveType = SNIPER2_NONE;
    if (eStance <= SNIPER2_INCAPACITATED) {
        // unrec +0x006B: jmp dword ptr [ecx*4 + 0x172df50]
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
// pdbx: overlap: the first line entry of Sniper2_Actor_MoveTestsHandler::CanMoveInDir is line 3867, but line 3864 is the first free one
// match: 0x0172DFB0
// Sniper2_Actor_MoveTestsHandler::CanMoveInDir
Sniper2_MovementSpeed Sniper2_Actor_MoveTestsHandler::CanMoveInDir(const Asura_Vector_3 &xDir, Sniper2_MovementSpeed eInputSpeed, Asura_Vector_3 *pxOutputDir)
{
    return CanMoveInDir(xDir, eInputSpeed, Sniper2_Actor_MoveTestsHandler::s_fLookAheadDistance, pxOutputDir);
} // pdbx: the closing brace's line entry is line 3869
// data: 0x01E67EFC
float dbg_fNormalDirVsInputDirAngle; // dynamic initializer 0x018F3330
// data: 0x01E67F30
float dbg_fSlopeDirVsInputDirAngle; // dynamic initializer 0x018F3390
// pdbx: overlap: the first line entry of Sniper2_Actor_MoveTestsHandler::CanMoveInDir is line 3876, but line 3875 is the first free one
// match: 0x0172E020
// Sniper2_Actor_MoveTestsHandler::CanMoveInDir
Sniper2_MovementSpeed Sniper2_Actor_MoveTestsHandler::CanMoveInDir(const Asura_Vector_3 &xDir, Sniper2_MovementSpeed eInputSpeed, float fLookDist, Asura_Vector_3 *pxOutputDir)
{
    // pdbx: partial lift (23 of 259 instructions unrecognised)
    const Asura_Physics_Object *pxPhys;
    float fDist;
    float fHeightChange;
    float fSlopeAngle;
    if (!m_xOwner.GetPhysicsObject()) {
        return SNIPER2_MOVESPEED_BEGIN;
    }
    pxPhys = m_xOwner.GetPhysicsObject();
    Asura_OBB xOBB(pxPhys->GetCollisionObject()->GetBoundingBox());
    // unrec +0x0083: mov eax, dword ptr [edx + 4]
    // unrec +0x0086: mov ecx, dword ptr [eax + 8]
    // unrec +0x008F: mov eax, dword ptr [edx + 4]
    // unrec +0x0092: mov edx, dword ptr [eax + 8]
    // unrec +0x009B: lea edx, [eax + edx + 4]
    // unrec +0x00A5: mov eax, dword ptr [eax + ecx + 4]
    // unrec +0x00AB: mov ecx, edx
    // unrec +0x00AD: mov edx, dword ptr [eax + 8]
    // unrec +0x00B0: call edx
    // unrec +0x00B9: push eax
    // unrec +0x00C0: call 0xaf44aa
    // unrec +0x00C5: push eax
    // unrec +0x00C9: call 0xaedf51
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
    // unrec +0x0271: fxch st(1)
    // unrec +0x0273: fucompi st(1)
    // unrec +0x0275: fstp st(0)
    // unrec +0x0277: lahf
    // unrec +0x0278: test ah, 0x44
    // unrec +0x027B: jnp 0x172e454
    // unrec +0x0296: fxch st(1)
    // unrec +0x0298: fcompi st(1)
    // unrec +0x029A: fstp st(0)
    // unrec +0x029C: jb 0x172e2cf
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
} // pdbx: the closing brace's line entry is line 3949
// pdbx: overlap: the first line entry of Sniper2_Actor_MoveTestsHandler::CanSprint is line 3954, but line 3957 is the first free one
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
    // pdbx: partial lift (33 of 174 instructions unrecognised)
    Asura_Vector_3 xTeamMatePos;
    Asura_Vector_3 xOwnerPos;
    float fFlatOffsetSquared;
    bool bAnglePassed;
    float fTheta;
    const Asura_LOS_OutputData *pxOutput;
    Asura_LOS_InputData xInput(Asura_Maths::ZeroVector3, Asura_Maths::ZeroVector3, 0u);
    float fDistance;
    // unrec +0x0035: mov eax, dword ptr [edx + 4]
    // unrec +0x0038: mov ecx, dword ptr [eax + 8]
    // unrec +0x0041: mov eax, dword ptr [edx + 4]
    // unrec +0x0044: mov edx, dword ptr [eax + 8]
    // unrec +0x004D: lea edx, [eax + edx + 4]
    // unrec +0x0057: mov eax, dword ptr [eax + ecx + 4]
    // unrec +0x005D: mov ecx, edx
    // unrec +0x005F: mov edx, dword ptr [eax + 4]
    // unrec +0x0062: call edx
    // unrec +0x006B: push eax
    // unrec +0x006F: call 0xb0a4b2
    // unrec +0x0077: mov ecx, dword ptr [eax + 4]
    // unrec +0x007A: mov edx, dword ptr [ecx + 8]
    // unrec +0x0080: mov ecx, dword ptr [eax + 4]
    // unrec +0x0083: mov eax, dword ptr [ecx + 8]
    // unrec +0x0089: lea ecx, [ecx + eax + 4]
    // unrec +0x0090: mov edx, dword ptr [eax + edx + 4]
    // unrec +0x0096: mov eax, dword ptr [edx + 4]
    // unrec +0x0099: call eax
    // unrec +0x00A2: push eax
    // unrec +0x00A6: call 0xb0a4b2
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
            // unrec +0x022B: mov eax, dword ptr [edx + 4]
            // unrec +0x022E: mov ecx, dword ptr [eax + 4]
            // unrec +0x0237: lea ecx, [edx + ecx + 4]
            // unrec +0x023B: call 0xb249d4
            // unrec +0x0240: push eax
            // unrec +0x0255: call 0xb1168b
            pxOutput = Asura_LOS::TestAgainstEverything(&xInput);
            if (!pxOutput->m_bHitEnvironment) {
                // unrec +0x0280: mov ecx, dword ptr [eax + 4]
                // unrec +0x0283: mov edx, dword ptr [ecx + 4]
                // unrec +0x0289: lea ecx, [eax + edx + 4]
                // unrec +0x028D: call 0xb249d4
                // unrec +0x0298: cmp dword ptr [ecx + 4], eax
                // unrec +0x029B: je 0x172eac9
                if (pxOutput->m_uHitEntity == 0u) {
                    m_eMoveType = SNIPER2_RESUSCITATE;
                    return true;
                }
            }
        }
    }
    m_eMoveType = SNIPER2_NONE;
    return false;
} // pdbx: the closing brace's line entry is line 4047
// pdbx: overlap: the first line entry of Sniper2_Actor_MoveTestsHandler::CheckSearchCorpse is line 4050, but line 4059 is the first free one
// match: 0x0172ECE0
// Sniper2_Actor_MoveTestsHandler::CheckSearchCorpse
bool Sniper2_Actor_MoveTestsHandler::CheckSearchCorpse(const Asura_Vector_3 &xMoveDir)
{
    m_eMoveType = SNIPER2_SEARCH_CORPSE;
    m_xMoveDirection = xMoveDir;
    return true;
} // pdbx: the closing brace's line entry is line 4054
// pdbx: overlap: the first line entry of Sniper2_Actor_MoveTestsHandler::CheckUseCrate is line 4057, but line 4068 is the first free one
// match: 0x0172ED50
// Sniper2_Actor_MoveTestsHandler::CheckUseCrate
bool Sniper2_Actor_MoveTestsHandler::CheckUseCrate(const Asura_Vector_3 &xMoveDir)
{
    m_eMoveType = SNIPER2_USE_CRATE;
    m_xMoveDirection = xMoveDir;
    return true;
} // pdbx: the closing brace's line entry is line 4061
// pdbx: overlap: the first line entry of Sniper2_Actor_MoveTestsHandler::CheckTurret is line 4064, but line 4077 is the first free one
// match: 0x0172EDC0
// Sniper2_Actor_MoveTestsHandler::CheckTurret
void Sniper2_Actor_MoveTestsHandler::CheckTurret()
{
    // pdbx: partial lift (114 of 484 instructions unrecognised)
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
            // unrec +0x0070: mov ecx, dword ptr [eax + 4]
            // unrec +0x0073: mov edx, dword ptr [ecx + 8]
            // unrec +0x0079: lea ecx, [eax + edx + 4]
            // unrec +0x007D: call 0xb040d5
            // unrec +0x0082: movzx ecx, al
            // unrec +0x0085: test ecx, ecx
            // unrec +0x0087: jne 0x172f4ea
            if (!pxTurret->IsOccupied()) {
                // unrec +0x00B2: mov eax, dword ptr [edx + 4]
                // unrec +0x00B5: mov ecx, dword ptr [eax + 8]
                // unrec +0x00BE: mov eax, dword ptr [edx + 4]
                // unrec +0x00C1: mov edx, dword ptr [eax + 8]
                // unrec +0x00CA: lea edx, [eax + edx + 4]
                // unrec +0x00D4: mov eax, dword ptr [eax + ecx + 4]
                // unrec +0x00DA: mov ecx, edx
                // unrec +0x00DC: mov edx, dword ptr [eax + 4]
                // unrec +0x00DF: call edx
                // unrec +0x00E8: push eax
                // unrec +0x00EC: call 0xb0a4b2
                // unrec +0x00F4: mov ecx, dword ptr [eax + 4]
                // unrec +0x00F7: mov edx, dword ptr [ecx + 8]
                // unrec +0x00FD: mov ecx, dword ptr [eax + 4]
                // unrec +0x0100: mov eax, dword ptr [ecx + 8]
                // unrec +0x0106: lea ecx, [ecx + eax + 4]
                // unrec +0x010D: mov edx, dword ptr [eax + edx + 4]
                // unrec +0x0113: mov eax, dword ptr [edx + 4]
                // unrec +0x0116: call eax
                // unrec +0x011F: push eax
                // unrec +0x0123: call 0xb0a4b2
                // unrec +0x012B: mov ecx, dword ptr [eax + 4]
                // unrec +0x012E: mov edx, dword ptr [ecx + 8]
                // unrec +0x0134: mov ecx, dword ptr [eax + 4]
                // unrec +0x0137: mov eax, dword ptr [ecx + 8]
                // unrec +0x013D: lea ecx, [ecx + eax + 4]
                // unrec +0x0144: mov edx, dword ptr [eax + edx + 4]
                // unrec +0x014A: mov eax, dword ptr [edx + 8]
                // unrec +0x014D: call eax
                // unrec +0x0156: push eax
                // unrec +0x015A: call 0xb0da77
                Asura_Vector_3 xTurretFacing(xTurretOri.e13, xTurretOri.e23, xTurretOri.e33);
                xTurretPos += xTurretFacing * dvs_fTurretTestOffset;
                Asura_Vector_3 xDir = xTurretPos - xOwnerPos;
                fDistance = xDir.Normalise();
                if (Sniper2_Actor_MoveTestsHandler::s_fTurretMaxDistance + dvs_fTurretTestOffset >= fDistance) {
                    if (xDir * xTurretFacing > Asura_Maths::Cosine(Sniper2_Actor_MoveTestsHandler::s_fTurretBehindAngle)) {
                        if (m_xLookDir * xDir > Asura_Maths::Cosine(Sniper2_Actor_MoveTestsHandler::s_fTurretFacingAngle)) {
                            Asura_OBB xOBB(2.0f * Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric);
                            Asura_AVector3 xStart(xOwnerPos);
                            // unrec +0x02B4: push ecx
                            // unrec +0x02B5: fstp dword ptr [esp]
                            // unrec +0x02BE: call 0xafdcad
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
                            // unrec +0x03D9: fxch st(1)
                            // unrec +0x03DB: fucompi st(1)
                            // unrec +0x03DD: fstp st(0)
                            // unrec +0x03DF: lahf
                            // unrec +0x03E0: test ah, 0x44
                            // unrec +0x03E3: jp 0x172f4d4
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
                                    // unrec +0x047E: mov ecx, dword ptr [eax + 4]
                                    // unrec +0x0481: mov edx, dword ptr [ecx + 8]
                                    // unrec +0x0487: mov ecx, dword ptr [eax + 4]
                                    // unrec +0x048A: mov eax, dword ptr [ecx + 8]
                                    // unrec +0x0490: lea ecx, [ecx + eax + 4]
                                    // unrec +0x0497: mov edx, dword ptr [eax + edx + 4]
                                    // unrec +0x049D: mov eax, dword ptr [edx + 8]
                                    // unrec +0x04A0: call eax
                                    // unrec +0x04A9: push eax
                                    // unrec +0x04B0: call 0xaf44aa
                                    // unrec +0x04B5: push eax
                                    // unrec +0x04C3: call 0xb156be
                                    // unrec +0x04C8: push eax
                                    // unrec +0x04CF: call 0xae4fe6
                                    xMoveQuery.SetOBB(xOBB);
                                    // unrec +0x04E9: mov ecx, dword ptr [eax + 4]
                                    // unrec +0x04EC: mov edx, dword ptr [ecx + 8]
                                    // unrec +0x04F2: mov ecx, dword ptr [eax + 4]
                                    // unrec +0x04F5: mov eax, dword ptr [ecx + 8]
                                    // unrec +0x04FB: lea ecx, [ecx + eax + 4]
                                    // unrec +0x0502: mov edx, dword ptr [eax + edx + 4]
                                    // unrec +0x0508: mov eax, dword ptr [edx + 4]
                                    // unrec +0x050B: call eax
                                    // unrec +0x0514: push eax
                                    // unrec +0x051B: call 0xb1df1c
                                    // unrec +0x0520: push eax
                                    // unrec +0x0527: call 0xaeb1a2
                                    xMoveQuery.SetDisplacement(Asura_AVector3(xTurretFacing * fCODE_METRIC_SAFETY));
                                    xMoveQuery.SetFlagsToIgnore(Sniper2_Actor_MoveTestsHandler::s_usBaseFlagsIgnore);
                                    xMoveQuery.SetCollisionProxy(Asura_Physics_MovementQuery::ASURA_PMQCP_OBB);
                                    xMoveResults = Asura_Physics_MovementQuery_Results(xMoveQuery);
                                    // unrec +0x05AC: mov ecx, dword ptr [eax + 4]
                                    // unrec +0x05AF: mov edx, dword ptr [ecx + 8]
                                    // unrec +0x05B5: mov ecx, dword ptr [eax + 4]
                                    // unrec +0x05B8: mov eax, dword ptr [ecx + 8]
                                    // unrec +0x05BE: lea ecx, [ecx + eax + 4]
                                    // unrec +0x05C5: mov edx, dword ptr [eax + edx + 4]
                                    // unrec +0x05CB: mov eax, dword ptr [edx + 8]
                                    // unrec +0x05CE: call eax
                                    // unrec +0x05D7: push eax
                                    // unrec +0x05DB: mov edx, dword ptr [ecx + 4]
                                    // unrec +0x05DE: mov eax, dword ptr [edx + 8]
                                    // unrec +0x05E4: mov edx, dword ptr [ecx + 4]
                                    // unrec +0x05E7: mov ecx, dword ptr [edx + 8]
                                    // unrec +0x05ED: lea ecx, [edx + ecx + 4]
                                    // unrec +0x05F4: mov eax, dword ptr [edx + eax + 4]
                                    // unrec +0x05FA: mov edx, dword ptr [eax + 4]
                                    // unrec +0x05FD: call edx
                                    // unrec +0x0606: push eax
                                    // unrec +0x061A: call 0xb04bfc
                                    // unrec +0x0636: fxch st(1)
                                    // unrec +0x0638: fucompi st(1)
                                    // unrec +0x063A: fstp st(0)
                                    // unrec +0x063C: lahf
                                    // unrec +0x063D: test ah, 0x44
                                    // unrec +0x0640: jp 0x172f425
                                    return;
                                }
                            }
                            m_eMoveType = SNIPER2_MOUNT;
                            // unrec +0x0672: mov ecx, dword ptr [eax + 4]
                            // unrec +0x0675: mov edx, dword ptr [ecx + 8]
                            // unrec +0x067B: mov ecx, dword ptr [eax + 4]
                            // unrec +0x067E: mov eax, dword ptr [ecx + 8]
                            // unrec +0x0684: lea ecx, [ecx + eax + 4]
                            // unrec +0x068B: mov edx, dword ptr [eax + edx + 4]
                            // unrec +0x0691: mov eax, dword ptr [edx + 4]
                            // unrec +0x0694: call eax
                            // unrec +0x069D: push eax
                            // unrec +0x06A4: call 0xae681e
                            m_xMoveDirection = xTurretFacing;
                            m_uMoveTestsBits = m_uMoveTestsBits | 128;
                            // unrec +0x06D6: mov ecx, dword ptr [eax + 4]
                            // unrec +0x06D9: mov edx, dword ptr [ecx + 4]
                            // unrec +0x06DF: lea ecx, [eax + edx + 4]
                            // unrec +0x06E3: call 0xb249d4
                            // unrec +0x06E8: push eax
                            // unrec +0x06EF: call 0xb18535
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
} // pdbx: the closing brace's line entry is line 4145
// pdbx: overlap: the first line entry of Sniper2_Actor_MoveTestsHandler::CanAIGoIncapacitated is line 4148, but line 4263 is the first free one
// match: 0x0172F9D0
// Sniper2_Actor_MoveTestsHandler::CanAIGoIncapacitated
bool Sniper2_Actor_MoveTestsHandler::CanAIGoIncapacitated(Sniper2_ServerEntity_Actor *pxActor, Asura_Vector_3 &xTargetPos)
{
    // pdbx: partial lift (88 of 704 instructions unrecognised)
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
    // unrec +0x00D3: mov ecx, dword ptr [eax + 4]
    // unrec +0x00D6: mov edx, dword ptr [ecx + 8]
    // unrec +0x00DC: mov ecx, dword ptr [eax + 4]
    // unrec +0x00DF: mov eax, dword ptr [ecx + 8]
    // unrec +0x00E5: lea ecx, [ecx + eax + 4]
    // unrec +0x00EC: mov edx, dword ptr [eax + edx + 4]
    // unrec +0x00F2: mov eax, dword ptr [edx + 0xc]
    // unrec +0x00F5: call eax
    // unrec +0x00FE: push eax
    // unrec +0x0105: call 0xb0a4b2
    // unrec +0x010D: mov ecx, dword ptr [eax + 4]
    // unrec +0x0110: mov edx, dword ptr [ecx + 8]
    // unrec +0x0116: mov ecx, dword ptr [eax + 4]
    // unrec +0x0119: mov eax, dword ptr [ecx + 8]
    // unrec +0x011F: lea ecx, [ecx + eax + 4]
    // unrec +0x0126: mov edx, dword ptr [eax + edx + 4]
    // unrec +0x012C: mov eax, dword ptr [edx + 0x10]
    // unrec +0x012F: call eax
    // unrec +0x0138: push eax
    // unrec +0x013F: call 0xb0da77
    Asura_Vector_3 xDirForTests(xOriForTests.e13, 0.0f, xOriForTests.e33);
    Asura_Maths::OrientationFromDirection(xOriForTests, xDirForTests);
    xOBB.SetOrientation(Asura_AMatrix3x3(xOriForTests));
    Asura_AVector3 xStart(xPosForTests);
    // unrec +0x01D5: push ecx
    // unrec +0x01D6: fstp dword ptr [esp]
    // unrec +0x01DF: call 0xafdcad
    fBackCheck = xPronePosture.MaxZ - xPronePosture.MinZ;
    fFrontCheck = 0.0f;
    Asura_AVector3 xDisplacement(xDirForTests.operator-() * fBackCheck);
    Asura_Physics_MovementQuery xMoveQuery(xStart, xDisplacement, xOBB, Asura_Physics_MovementQuery::ASURA_PMQCP_SPHERE, 4, true, false, false, false, true, false, 0xFFFFFFFF, 0xFFFFFFFF);
    // unrec +0x0273: mov ecx, dword ptr [eax + 4]
    // unrec +0x0276: mov edx, dword ptr [ecx + 8]
    // unrec +0x027C: lea ecx, [eax + edx + 4]
    // unrec +0x0280: call 0xaede20
    // unrec +0x0285: push eax
    // unrec +0x028C: call 0xb09251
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
            // unrec +0x042B: push ecx
            // unrec +0x042C: fstp dword ptr [esp]
            // unrec +0x0435: call 0xafdcad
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
    // unrec +0x054C: mov edx, dword ptr [ecx + 4]
    // unrec +0x054F: mov eax, dword ptr [edx + 8]
    // unrec +0x0555: lea ecx, [ecx + eax + 4]
    // unrec +0x0559: call 0xaede20
    // unrec +0x055E: push eax
    // unrec +0x05CA: call 0xaf3677
    // unrec +0x05CF: fstp st(0)
    // unrec +0x05D1: add esp, 0x20
    Asura_Matrix_3x3 xNewOri;
    Asura_Maths::OrientationFromNormalAndDirection(xNewOri, xBoxNormal, xDirForTests.operator-());
    Asura_Vector_3 xMovementDir(xNewOri.e13, xNewOri.e23, xNewOri.e33);
    fMoreAdjustment = 0.0f;
    if (fAdjustment > 0.0f) {
        // unrec +0x0677: fxch st(1)
        // unrec +0x0679: fcompi st(1)
        // unrec +0x067B: fstp st(0)
        // unrec +0x067D: jbe 0x1730090
        fBackCheck = fBackCheck - fAdjustment;
        fAdjustment = Asura_Maths::Abs(xPronePosture.MinZ) - fBackCheck;
        fFrontCheck = xPronePosture.MaxZ + fAdjustment;
        // unrec +0x06BE: jmp 0x17300bf
        fBackCheck = Asura_Maths::Abs(xPronePosture.MinZ);
        fFrontCheck = xPronePosture.MaxZ;
        fAdjustment = 0.0f;
    }
    bHasAlreadyFailed = false;
    // unrec +0x0711: mov eax, dword ptr [edx + 4]
    // unrec +0x0714: mov ecx, dword ptr [eax + 8]
    // unrec +0x071A: lea ecx, [edx + ecx + 4]
    // unrec +0x071E: call 0xaede20
    // unrec +0x0723: push eax
    // unrec +0x0751: call 0xafcc8b
    // unrec +0x0759: movzx ecx, al
    // unrec +0x075C: test ecx, ecx
    // unrec +0x075E: jne 0x1730259
    // unrec +0x078B: fxch st(1)
    // unrec +0x078D: fcompi st(1)
    // unrec +0x078F: fstp st(0)
    // unrec +0x0791: jbe 0x1730221
    if (fAdjustment == 0.0f) {
        fBackCheck = fBackCheck - fMoreAdjustment;
        fAdjustment = Asura_Maths::Abs(xPronePosture.MinZ) - fBackCheck;
        fFrontCheck = xPronePosture.MaxZ + fMoreAdjustment;
    } else {
        fAdjustment = fAdjustment + fMoreAdjustment;
        fFrontCheck = fFrontCheck + fMoreAdjustment;
    }
    xTargetPos = xPosForTests - xMovementDir * fAdjustment;
    // unrec +0x084F: jmp 0x1730250
    fBackCheck = Asura_Maths::Abs(xPronePosture.MinZ);
    fFrontCheck = xPronePosture.MaxZ;
    fAdjustment = 0.0f;
    bHasAlreadyFailed = true;
    // unrec +0x0887: jmp 0x1730261
    xTargetPos.Zero();
    if (fFrontCheck > 0.0f) {
        fMoreAdjustment = 0.0f;
        // unrec +0x08D1: mov eax, dword ptr [edx + 4]
        // unrec +0x08D4: mov ecx, dword ptr [eax + 8]
        // unrec +0x08DA: lea ecx, [edx + ecx + 4]
        // unrec +0x08DE: call 0xaede20
        // unrec +0x08E3: push eax
        // unrec +0x0911: call 0xafcc8b
        // unrec +0x0919: movzx ecx, al
        // unrec +0x091C: test ecx, ecx
        // unrec +0x091E: jne 0x17303db
        if (!bHasAlreadyFailed) {
            // unrec +0x0955: mov edx, dword ptr [ecx + 4]
            // unrec +0x0958: mov eax, dword ptr [edx + 8]
            // unrec +0x095E: lea ecx, [ecx + eax + 4]
            // unrec +0x0962: call 0xaede20
            // unrec +0x0967: push eax
            // unrec +0x0989: call 0xafcc8b
            // unrec +0x0991: movzx eax, al
            // unrec +0x0994: test eax, eax
            // unrec +0x0996: jne 0x1730392
            return false;
            // unrec +0x09C0: jmp 0x17303db
            fAdjustment = -fMoreAdjustment;
            xTargetPos = xPosForTests - xMovementDir * fAdjustment;
        }
        Asura_Maths::OrientationFromNormalAndDirection(xNewOri, xBoxNormal, xDirForTests);
        Asura_Vector_3 xBoxPos = xPosForTests + xDirForTests * fAdjustment + xBoxNormal * Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric;
        // unrec +0x0A95: mov ecx, dword ptr [eax + 4]
        // unrec +0x0A98: mov edx, dword ptr [ecx + 8]
        // unrec +0x0A9E: lea ecx, [eax + edx + 4]
        // unrec +0x0AA2: call 0xaede20
        // unrec +0x0AA7: push eax
        // unrec +0x0ABC: call 0xb1d0f3
        // unrec +0x0AC4: movzx ecx, al
        // unrec +0x0AC7: test ecx, ecx
        // unrec +0x0AC9: jne 0x17304c0
        return false;
    }
    return true;
} // pdbx: the closing brace's line entry is line 4311
// pdbx: overlap: the first line entry of Sniper2_Actor_MoveTestsHandler::AIMoveRequest is line 4314, but line 4462 is the first free one
// match: 0x01730A20
// Sniper2_Actor_MoveTestsHandler::AIMoveRequest
bool Sniper2_Actor_MoveTestsHandler::AIMoveRequest(Sniper2_Actor_MoveTestsHandler::SNIPER2_ACTOR_MOVE eMoveType, Sniper2_ClientEntity_Actor *pxActor, unsigned int uMoveTarget, Asura_Vector_3 *pxPos, bool bRescueFromLeft)
{
    // pdbx: partial lift (179 of 589 instructions unrecognised)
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
                    // unrec +0x00AF: movzx eax, byte ptr [edx + 0x1731344]
                    // unrec +0x00B6: jmp dword ptr [eax*4 + 0x1731328]
                    pxTurret = Sniper2_ClientEntity_Turret::FindEntity(uMoveTarget);
                    if (!pxActor->IsMounted() && pxTurret != NULL) {
                        pxActor->SetTargetTurretGuid(uMoveTarget);
                        // unrec +0x00F8: mov ecx, dword ptr [eax + 4]
                        // unrec +0x00FB: mov edx, dword ptr [ecx + 8]
                        // unrec +0x0101: mov ecx, dword ptr [eax + 4]
                        // unrec +0x0104: mov eax, dword ptr [ecx + 8]
                        // unrec +0x010A: lea ecx, [ecx + eax + 4]
                        // unrec +0x0111: mov edx, dword ptr [eax + edx + 4]
                        // unrec +0x0117: mov eax, dword ptr [edx + 4]
                        // unrec +0x011A: call eax
                        // unrec +0x0123: sub esp, 0xc
                        // unrec +0x0126: mov ecx, esp
                        // unrec +0x0128: push eax
                        // unrec +0x0129: call 0xb0a4b2
                        // unrec +0x0131: call 0xafce7a
                        // unrec +0x0139: mov ecx, dword ptr [eax + 4]
                        // unrec +0x013C: mov edx, dword ptr [ecx + 8]
                        // unrec +0x0142: mov ecx, dword ptr [eax + 4]
                        // unrec +0x0145: mov eax, dword ptr [ecx + 8]
                        // unrec +0x014B: lea ecx, [ecx + eax + 4]
                        // unrec +0x0152: mov edx, dword ptr [eax + edx + 4]
                        // unrec +0x0158: mov eax, dword ptr [edx + 8]
                        // unrec +0x015B: call eax
                        // unrec +0x0164: push eax
                        // unrec +0x0168: call 0xb0da77
                        // unrec +0x016D: sub esp, 0xc
                        // unrec +0x0170: mov ecx, esp
                        // unrec +0x0187: call 0xae7bb5
                        // unrec +0x018F: call 0xb031bc
                        pxData->SetMoveID(Sniper2_Move_Mount::GetStaticHash());
                        pxData->SetAnimParamHashID(0x892B4CE9);
                        pxData->SetTargetGuidForMove(uMoveTarget);
                    } else {
                        bMessageOK = false;
                    }
                    // unrec +0x01C1: jmp 0x1731167
                    // unrec +0x01C9: mov ecx, dword ptr [eax + 4]
                    // unrec +0x01CC: mov edx, dword ptr [ecx + 8]
                    // unrec +0x01D2: mov ecx, dword ptr [eax + 4]
                    // unrec +0x01D5: mov eax, dword ptr [ecx + 8]
                    // unrec +0x01DB: lea ecx, [ecx + eax + 4]
                    // unrec +0x01E2: mov edx, dword ptr [eax + edx + 4]
                    // unrec +0x01E8: mov eax, dword ptr [edx + 4]
                    // unrec +0x01EB: call eax
                    // unrec +0x01F4: sub esp, 0xc
                    // unrec +0x01F7: mov ecx, esp
                    // unrec +0x01F9: push eax
                    // unrec +0x01FA: call 0xb0a4b2
                    // unrec +0x0202: call 0xafce7a
                    pxData->SetMoveID(Sniper2_Move_Dismount::GetStaticHash());
                    pxData->SetTargetGuidForMove(uMoveTarget);
                    // unrec +0x0221: jmp 0x1731167
                    pxIncapacitatedAI = Sniper2_ClientEntity_Actor::FindEntity(uMoveTarget);
                    if (pxIncapacitatedAI != NULL) {
                        // unrec +0x0242: mov ecx, dword ptr [eax + 4]
                        // unrec +0x0245: mov edx, dword ptr [ecx + 8]
                        // unrec +0x024B: mov ecx, dword ptr [eax + 4]
                        // unrec +0x024E: mov eax, dword ptr [ecx + 8]
                        // unrec +0x0254: lea ecx, [ecx + eax + 4]
                        // unrec +0x025B: mov edx, dword ptr [eax + edx + 4]
                        // unrec +0x0261: mov eax, dword ptr [edx + 8]
                        // unrec +0x0264: call eax
                        // unrec +0x026D: push eax
                        // unrec +0x0274: call 0xb0da77
                        Asura_Vector_3 xLyingDirection(xIncapacitatedAIOri.e13, 0.0f, xIncapacitatedAIOri.e33);
                        pxActor->SetCarryingBodyGuid(uMoveTarget);
                        // unrec +0x02B7: mov ecx, dword ptr [eax + 4]
                        // unrec +0x02BA: mov edx, dword ptr [ecx + 8]
                        // unrec +0x02C0: mov ecx, dword ptr [eax + 4]
                        // unrec +0x02C3: mov eax, dword ptr [ecx + 8]
                        // unrec +0x02C9: lea ecx, [ecx + eax + 4]
                        // unrec +0x02D0: mov edx, dword ptr [eax + edx + 4]
                        // unrec +0x02D6: mov eax, dword ptr [edx + 4]
                        // unrec +0x02D9: call eax
                        // unrec +0x02E2: sub esp, 0xc
                        // unrec +0x02E5: mov ecx, esp
                        // unrec +0x02E7: push eax
                        // unrec +0x02E8: call 0xb0a4b2
                        // unrec +0x02F0: call 0xafce7a
                        // unrec +0x02F5: sub esp, 0xc
                        // unrec +0x02F8: mov ecx, esp
                        // unrec +0x0301: call 0xb0a4b2
                        // unrec +0x0309: call 0xb031bc
                        pxData->SetMoveID(Sniper2_Move_GrabBody::GetStaticHash());
                        if (bRescueFromLeft) {
                        } else {
                        }
                        pxData->SetMoveBPHashID(Sniper2_Actor_MoveTestsHandler::s_uIncapacitatedPickupRightBlueprint);
                        pxData->SetTargetGuidForMove(uMoveTarget);
                    } else {
                        bMessageOK = false;
                    }
                    // unrec +0x035F: jmp 0x1731167
                    if (pxActor->IsCarryingBody()) {
                        // unrec +0x037A: mov ecx, dword ptr [eax + 4]
                        // unrec +0x037D: mov edx, dword ptr [ecx + 8]
                        // unrec +0x0383: mov ecx, dword ptr [eax + 4]
                        // unrec +0x0386: mov eax, dword ptr [ecx + 8]
                        // unrec +0x038C: lea ecx, [ecx + eax + 4]
                        // unrec +0x0393: mov edx, dword ptr [eax + edx + 4]
                        // unrec +0x0399: mov eax, dword ptr [edx + 8]
                        // unrec +0x039C: call eax
                        // unrec +0x03A5: push eax
                        // unrec +0x03AC: call 0xb0da77
                        Asura_Vector_3 xDirection(xActorOri.e13, xActorOri.e23, xActorOri.e33);
                        // unrec +0x03E7: sub esp, 0xc
                        // unrec +0x03EA: mov ecx, esp
                        // unrec +0x03F3: call 0xb0a4b2
                        // unrec +0x03FB: call 0xb031bc
                        // unrec +0x0403: mov ecx, dword ptr [eax + 4]
                        // unrec +0x0406: mov edx, dword ptr [ecx + 8]
                        // unrec +0x040C: mov ecx, dword ptr [eax + 4]
                        // unrec +0x040F: mov eax, dword ptr [ecx + 8]
                        // unrec +0x0415: lea ecx, [ecx + eax + 4]
                        // unrec +0x041C: mov edx, dword ptr [eax + edx + 4]
                        // unrec +0x0422: mov eax, dword ptr [edx + 4]
                        // unrec +0x0425: call eax
                        // unrec +0x042E: sub esp, 0xc
                        // unrec +0x0431: mov ecx, esp
                        // unrec +0x0433: push eax
                        // unrec +0x0434: call 0xb0a4b2
                        // unrec +0x043C: call 0xafce7a
                        pxData->SetMoveID(Sniper2_Move_DropBody::GetStaticHash());
                        pxData->SetAnimParamHashID(0x8E398EB5);
                        pxData->SetTargetGuidForMove(uMoveTarget);
                    } else {
                        bMessageOK = false;
                    }
                    // unrec +0x046E: jmp 0x1731167
                    if (!pxActor->IsCarryingBody()) {
                        // unrec +0x0489: mov ecx, dword ptr [eax + 4]
                        // unrec +0x048C: mov edx, dword ptr [ecx + 8]
                        // unrec +0x0492: mov ecx, dword ptr [eax + 4]
                        // unrec +0x0495: mov eax, dword ptr [ecx + 8]
                        // unrec +0x049B: lea ecx, [ecx + eax + 4]
                        // unrec +0x04A2: mov edx, dword ptr [eax + edx + 4]
                        // unrec +0x04A8: mov eax, dword ptr [edx + 8]
                        // unrec +0x04AB: call eax
                        // unrec +0x04B4: push eax
                        // unrec +0x04BB: call 0xb0da77
                        Asura_Vector_3 xDirection(xActorOri.e13, xActorOri.e23, xActorOri.e33);
                        // unrec +0x04F6: sub esp, 0xc
                        // unrec +0x04F9: mov ecx, esp
                        // unrec +0x0502: call 0xb0a4b2
                        // unrec +0x050A: call 0xb031bc
                        // unrec +0x0512: mov ecx, dword ptr [eax + 4]
                        // unrec +0x0515: mov edx, dword ptr [ecx + 8]
                        // unrec +0x051B: mov ecx, dword ptr [eax + 4]
                        // unrec +0x051E: mov eax, dword ptr [ecx + 8]
                        // unrec +0x0524: lea ecx, [ecx + eax + 4]
                        // unrec +0x052B: mov edx, dword ptr [eax + edx + 4]
                        // unrec +0x0531: mov eax, dword ptr [edx + 4]
                        // unrec +0x0534: call eax
                        // unrec +0x053D: sub esp, 0xc
                        // unrec +0x0540: mov ecx, esp
                        // unrec +0x0542: push eax
                        // unrec +0x0543: call 0xb0a4b2
                        // unrec +0x054B: call 0xafce7a
                        pxData->SetMoveID(Sniper2_Move_ResuscitationStart::GetStaticHash());
                        pxData->SetAnimParamHashID(0x2A6DE81B);
                    } else {
                        bMessageOK = false;
                    }
                    // unrec +0x0571: jmp 0x1731167
                    uParamHash = 0u;
                    if (Sniper2_Actor_MoveTestsHandler::IsMoveAnimationAvailable(eMoveType, pxActor, Asura_Maths::ZeroVector3, &uParamHash)) {
                        // unrec +0x05AA: mov ecx, dword ptr [eax + 4]
                        // unrec +0x05AD: mov edx, dword ptr [ecx + 8]
                        // unrec +0x05B3: mov ecx, dword ptr [eax + 4]
                        // unrec +0x05B6: mov eax, dword ptr [ecx + 8]
                        // unrec +0x05BC: lea ecx, [ecx + eax + 4]
                        // unrec +0x05C3: mov edx, dword ptr [eax + edx + 4]
                        // unrec +0x05C9: mov eax, dword ptr [edx + 8]
                        // unrec +0x05CC: call eax
                        // unrec +0x05D5: push eax
                        // unrec +0x05DC: call 0xb0da77
                        Asura_Vector_3 xDirection(xActorOri.e13, xActorOri.e23, xActorOri.e33);
                        // unrec +0x0617: sub esp, 0xc
                        // unrec +0x061A: mov ecx, esp
                        // unrec +0x0623: call 0xb0a4b2
                        // unrec +0x062B: call 0xb031bc
                        // unrec +0x0633: mov ecx, dword ptr [eax + 4]
                        // unrec +0x0636: mov edx, dword ptr [ecx + 8]
                        // unrec +0x063C: mov ecx, dword ptr [eax + 4]
                        // unrec +0x063F: mov eax, dword ptr [ecx + 8]
                        // unrec +0x0645: lea ecx, [ecx + eax + 4]
                        // unrec +0x064C: mov edx, dword ptr [eax + edx + 4]
                        // unrec +0x0652: mov eax, dword ptr [edx + 4]
                        // unrec +0x0655: call eax
                        // unrec +0x065E: sub esp, 0xc
                        // unrec +0x0661: mov ecx, esp
                        // unrec +0x0663: push eax
                        // unrec +0x0664: call 0xb0a4b2
                        // unrec +0x066C: call 0xafce7a
                        pxData->SetAnimParamHashID(uParamHash);
                        if (pxPos != NULL) {
                            // unrec +0x0686: sub esp, 0xc
                            // unrec +0x0689: mov ecx, esp
                            // unrec +0x068F: call 0xb0a4b2
                            // unrec +0x0697: call 0xafce7a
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
                    // unrec +0x0756: mov ecx, dword ptr [eax + 4]
                    // unrec +0x0759: mov edx, dword ptr [ecx + 4]
                    // unrec +0x075F: lea ecx, [eax + edx + 4]
                    // unrec +0x0763: call 0xb249d4
                    // unrec +0x0768: push eax
                    // unrec +0x076C: call 0xafd9ec
                    // unrec +0x0774: mov ecx, dword ptr [eax + 4]
                    // unrec +0x0777: mov edx, dword ptr [ecx + 4]
                    // unrec +0x077D: lea ecx, [eax + edx + 4]
                    // unrec +0x0781: call 0xb249d4
                    // unrec +0x0786: push eax
                    // unrec +0x078A: call 0xb19c23
                    // unrec +0x0798: mov edx, dword ptr [ecx + 4]
                    // unrec +0x079B: mov eax, dword ptr [edx + 4]
                    // unrec +0x07A1: mov edx, dword ptr [ecx + 4]
                    // unrec +0x07A4: mov ecx, dword ptr [edx + 4]
                    // unrec +0x07AA: lea ecx, [edx + ecx + 4]
                    // unrec +0x07B1: mov eax, dword ptr [edx + eax + 4]
                    // unrec +0x07B5: mov edx, dword ptr [eax + 0x10]
                    // unrec +0x07B8: call edx
                    pxData->SetIgnoredByOwner(true);
                    Asura_Network::Send(pxMessage, true, true);
                } else {
                    Asura_Network::DestroyMessage(pxMessage);
                }
            }
        }
    }
    return bMessageOK;
} // pdbx: the closing brace's line entry is line 4486
// pdbx: overlap: the first line entry of Sniper2_Actor_MoveTestsHandler::DismountTurret is line 4489, but line 4742 is the first free one
// match: 0x017315B0
// Sniper2_Actor_MoveTestsHandler::DismountTurret
void Sniper2_Actor_MoveTestsHandler::DismountTurret()
{
    if (m_xOwner.IsMounted()) {
        m_eMoveType = SNIPER2_DISMOUNT;
        RequestMoveStart(false);
    }
} // pdbx: the closing brace's line entry is line 4495
// pdbx: overlap: the first line entry of Sniper2_Actor_MoveTestsHandler::CheckVaultAndMantle is line 4500, but line 4752 is the first free one
// match: 0x01731630
// Sniper2_Actor_MoveTestsHandler::CheckVaultAndMantle
void Sniper2_Actor_MoveTestsHandler::CheckVaultAndMantle()
{
    // pdbx: partial lift (12 of 653 instructions unrecognised)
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
        // unrec +0x010E: call 0xb1375b
        // unrec +0x0113: fstp dword ptr [ebp - 0x14]
        if (fDistToObj <= Sniper2_Actor_MoveTestsHandler::s_fLookAheadDistance + Sniper2_Actor_MoveTestsHandler::s_fObjectDetectionBoxesDepth) {
            // unrec +0x0145: fstp dword ptr [esp]
            // unrec +0x0148: fstp dword ptr [ebp - 0x460]
            // unrec +0x014E: call 0x171f2d0
            // unrec +0x0156: fld dword ptr [ebp - 0x460]
            // unrec +0x015C: fcompi st(1)
            // unrec +0x015E: fstp st(0)
            // unrec +0x0160: jbe 0x17317a1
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
                    // unrec +0x0452: je 0x1731a95
                    if ((m_uActorSummaryBits & 7) != 2u) {
                        // unrec +0x0474: je 0x1731ab2
                    }
                    uVolumeTestBPHAsh = 0xE45E0C42;
                    // unrec +0x0480: jmp 0x1731abc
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
} // pdbx: the closing brace's line entry is line 4703
// pdbx: overlap: the first line entry of Sniper2_Actor_MoveTestsHandler::CheckPickUpBody is line 4709, but line 4878 is the first free one
// data: 0x01A399C8
float dbg_fPickUpBodyFallbackMaxDistanceSquared = 0.25f;
// match: 0x01732390
// Sniper2_Actor_MoveTestsHandler::CheckPickUpBody
void Sniper2_Actor_MoveTestsHandler::CheckPickUpBody()
{
    // pdbx: partial lift (67 of 609 instructions unrecognised)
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
                    // unrec +0x0114: mov eax, dword ptr [edx + 4]
                    // unrec +0x0117: mov ecx, dword ptr [eax + 4]
                    // unrec +0x0120: lea ecx, [edx + ecx + 4]
                    // unrec +0x0124: call 0xb249d4
                    // unrec +0x0129: mov esi, eax
                    // unrec +0x012E: mov ecx, dword ptr [eax + 4]
                    // unrec +0x0131: mov edx, dword ptr [ecx + 4]
                    // unrec +0x0137: lea ecx, [eax + edx + 4]
                    // unrec +0x013B: call 0xb249d4
                    // unrec +0x0140: cmp eax, esi
                    // unrec +0x0142: je 0x1732d8f
                    // unrec +0x015A: mov eax, dword ptr [edx + 4]
                    // unrec +0x015D: mov ecx, dword ptr [eax + 8]
                    // unrec +0x0166: mov eax, dword ptr [edx + 4]
                    // unrec +0x0169: mov edx, dword ptr [eax + 8]
                    // unrec +0x0172: lea edx, [eax + edx + 4]
                    // unrec +0x017C: mov eax, dword ptr [eax + ecx + 4]
                    // unrec +0x0182: mov ecx, edx
                    // unrec +0x0184: mov edx, dword ptr [eax + 4]
                    // unrec +0x0187: call edx
                    // unrec +0x0190: push eax
                    // unrec +0x0194: call 0xb0a4b2
                    // unrec +0x019C: mov ecx, dword ptr [eax + 4]
                    // unrec +0x019F: mov edx, dword ptr [ecx + 8]
                    // unrec +0x01A5: mov ecx, dword ptr [eax + 4]
                    // unrec +0x01A8: mov eax, dword ptr [ecx + 8]
                    // unrec +0x01AE: lea ecx, [ecx + eax + 4]
                    // unrec +0x01B5: mov edx, dword ptr [eax + edx + 4]
                    // unrec +0x01BB: mov eax, dword ptr [edx + 4]
                    // unrec +0x01BE: call eax
                    // unrec +0x01C7: push eax
                    // unrec +0x01CE: call 0xb0a4b2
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
                                    // unrec +0x037B: push ecx
                                    // unrec +0x037C: fstp dword ptr [esp]
                                    // unrec +0x0385: call 0xafdcad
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
                                    // unrec +0x04E1: mov ecx, dword ptr [eax + 4]
                                    // unrec +0x04E4: mov edx, dword ptr [ecx + 8]
                                    // unrec +0x04EA: mov ecx, dword ptr [eax + 4]
                                    // unrec +0x04ED: mov eax, dword ptr [ecx + 8]
                                    // unrec +0x04F3: lea ecx, [ecx + eax + 4]
                                    // unrec +0x04FA: mov edx, dword ptr [eax + edx + 4]
                                    // unrec +0x0500: mov eax, dword ptr [edx + 8]
                                    // unrec +0x0503: call eax
                                    // unrec +0x050C: push eax
                                    // unrec +0x0513: call 0xb0da77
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
                                            // unrec +0x0665: push ecx
                                            // unrec +0x0666: fstp dword ptr [esp]
                                            // unrec +0x067F: push ecx
                                            // unrec +0x0680: fstp dword ptr [esp]
                                            // unrec +0x0699: push ecx
                                            // unrec +0x069A: fstp dword ptr [esp]
                                            // unrec +0x06A3: call 0xae7bb5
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
                                                    // unrec +0x0888: push ecx
                                                    // unrec +0x0889: fstp dword ptr [esp]
                                                    // unrec +0x0892: call 0xb0b70e
                                                }
                                            }
                                        }
                                    }
                                    if (uBestPickup < uNumPickupBPs) {
                                        m_xMoveDirection = xLyingDirection;
                                        m_xMovePosition = xDeadBodyPos;
                                        m_uMoveBlueprint = xPickupBPs[uBestPickup];
                                        xPickupBPs[uBestPickup];
                                        // unrec +0x08F4: mov ecx, dword ptr [eax + 4]
                                        // unrec +0x08F7: mov edx, dword ptr [ecx + 4]
                                        // unrec +0x08FD: lea ecx, [eax + edx + 4]
                                        // unrec +0x0901: call 0xb249d4
                                        // unrec +0x0906: push eax
                                        // unrec +0x090D: call 0xafc4b6
                                        m_eMoveType = SNIPER2_GRAB_BODY;
                                        return;
                                    } else {
                                        if (uBestFallbackPickup < uNumPickupBPs) {
                                            m_xMoveDirection = xLyingDirection;
                                            m_xMovePosition = Asura_Vector_3(xFallbackMQEndPos) - xFallbackOffsetWS;
                                            m_uMoveBlueprint = xPickupBPs[uBestFallbackPickup];
                                            xPickupBPs[uBestFallbackPickup];
                                            // unrec +0x09AF: mov ecx, dword ptr [eax + 4]
                                            // unrec +0x09B2: mov edx, dword ptr [ecx + 4]
                                            // unrec +0x09B8: lea ecx, [eax + edx + 4]
                                            // unrec +0x09BC: call 0xb249d4
                                            // unrec +0x09C1: push eax
                                            // unrec +0x09C8: call 0xafc4b6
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
} // pdbx: the closing brace's line entry is line 4910
// pdbx: overlap: the first line entry of Sniper2_Actor_MoveTestsHandler::CheckStealthKill is line 4915, but line 5093 is the first free one
// data: 0x01A399CC
float dbg_fChairHeight = 1.0f;
// match: 0x017332F0
// Sniper2_Actor_MoveTestsHandler::CheckStealthKill
void Sniper2_Actor_MoveTestsHandler::CheckStealthKill()
{
    // pdbx: partial lift (94 of 645 instructions unrecognised)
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
                    // unrec +0x00AE: mov ecx, dword ptr [eax + 4]
                    // unrec +0x00B1: mov edx, dword ptr [ecx + 8]
                    // unrec +0x00B7: lea ecx, [eax + edx + 4]
                    // unrec +0x00BB: call 0xb040d5
                    // unrec +0x00C0: movzx ecx, al
                    // unrec +0x00C3: test ecx, ecx
                    // unrec +0x00C5: jne 0x1733cc3
                    if (!pxCurrent->GetIsVehiclePassenger()) {
                        if (pxCurrent->IsStandUp()) {
                            // unrec +0x0114: mov eax, dword ptr [edx + 4]
                            // unrec +0x0117: mov ecx, dword ptr [eax + 4]
                            // unrec +0x0120: lea ecx, [edx + ecx + 4]
                            // unrec +0x0124: call 0xb249d4
                            // unrec +0x0129: mov esi, eax
                            // unrec +0x012E: mov ecx, dword ptr [eax + 4]
                            // unrec +0x0131: mov edx, dword ptr [ecx + 4]
                            // unrec +0x0137: lea ecx, [eax + edx + 4]
                            // unrec +0x013B: call 0xb249d4
                            // unrec +0x0140: cmp eax, esi
                            // unrec +0x0142: je 0x1733cc3
                            bSeated = false;
                            // unrec +0x014F: mov ecx, dword ptr [eax + 4]
                            // unrec +0x0152: mov edx, dword ptr [ecx + 8]
                            // unrec +0x0158: mov ecx, dword ptr [eax + 4]
                            // unrec +0x015B: mov eax, dword ptr [ecx + 8]
                            // unrec +0x0161: lea ecx, [ecx + eax + 4]
                            // unrec +0x0168: mov edx, dword ptr [eax + edx + 4]
                            // unrec +0x016E: mov eax, dword ptr [edx + 0x48]
                            // unrec +0x0171: call eax
                            // unrec +0x017A: test eax, eax
                            // unrec +0x017C: je 0x17334b7
                            // unrec +0x0181: mov ecx, dword ptr [eax + 4]
                            // unrec +0x0184: mov edx, dword ptr [ecx + 8]
                            // unrec +0x018A: mov ecx, dword ptr [eax + 4]
                            // unrec +0x018D: mov eax, dword ptr [ecx + 8]
                            // unrec +0x0193: lea ecx, [ecx + eax + 4]
                            // unrec +0x019A: mov edx, dword ptr [eax + edx + 4]
                            // unrec +0x01A0: mov eax, dword ptr [edx + 0x48]
                            // unrec +0x01A3: call eax
                            // unrec +0x01AC: mov ecx, eax
                            // unrec +0x01AE: call 0xae17f1
                            // unrec +0x01B3: mov dword ptr [ebp - 0x44], eax
                            bSeated = (iFlags & 4096) != 0;
                            // unrec +0x01CA: mov ecx, dword ptr [eax + 4]
                            // unrec +0x01CD: mov edx, dword ptr [ecx + 8]
                            // unrec +0x01D3: mov ecx, dword ptr [eax + 4]
                            // unrec +0x01D6: mov eax, dword ptr [ecx + 8]
                            // unrec +0x01DC: lea ecx, [ecx + eax + 4]
                            // unrec +0x01E3: mov edx, dword ptr [eax + edx + 4]
                            // unrec +0x01E9: mov eax, dword ptr [edx + 4]
                            // unrec +0x01EC: call eax
                            // unrec +0x01F5: push eax
                            // unrec +0x01F9: call 0xb0a4b2
                            Asura_Vector_3 xVectorToVictim = xVictimPos - m_xPosForTests;
                            fDisToVictim = xVectorToVictim.Normalise();
                            if (Sniper2_Actor_MoveTestsHandler::s_fStealthKillMaxDistance > fDisToVictim) {
                                // unrec +0x0231: mov ecx, dword ptr [eax + 4]
                                // unrec +0x0234: mov edx, dword ptr [ecx + 8]
                                // unrec +0x023A: mov ecx, dword ptr [eax + 4]
                                // unrec +0x023D: mov eax, dword ptr [ecx + 8]
                                // unrec +0x0243: lea ecx, [ecx + eax + 4]
                                // unrec +0x024A: mov edx, dword ptr [eax + edx + 4]
                                // unrec +0x0250: mov eax, dword ptr [edx + 8]
                                // unrec +0x0253: call eax
                                // unrec +0x025C: push eax
                                // unrec +0x0263: call 0xb0da77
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
                                        // unrec +0x047B: mov eax, dword ptr [edx + 4]
                                        // unrec +0x047E: mov ecx, dword ptr [eax + 4]
                                        // unrec +0x0487: lea ecx, [edx + ecx + 4]
                                        // unrec +0x048B: call 0xb249d4
                                        // unrec +0x0490: mov esi, eax
                                        // unrec +0x049A: cmp eax, esi
                                        // unrec +0x049C: je 0x1733cc3
                                        if (bSpaceCheckOK) {
                                            Asura_OBB xOBB(2.0f * Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric);
                                            Asura_AVector3 xStart(m_xPosForTests);
                                            if (bSeated) {
                                                // unrec +0x04FD: push ecx
                                                // unrec +0x04FE: fstp dword ptr [esp]
                                                // unrec +0x0507: call 0xafdcad
                                            } else {
                                                // unrec +0x0536: push ecx
                                                // unrec +0x0537: fstp dword ptr [esp]
                                                // unrec +0x0540: call 0xafdcad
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
                                            // unrec +0x0648: fxch st(1)
                                            // unrec +0x064A: fucompi st(1)
                                            // unrec +0x064C: fstp st(0)
                                            // unrec +0x064E: lahf
                                            // unrec +0x064F: test ah, 0x44
                                            // unrec +0x0652: jp 0x1733950
                                            // unrec +0x065E: jmp 0x173395a
                                            bNoHit = false;
                                            if (!pxCurrent->GetPhysicsObject() && !bNoHit) {
                                                if (xMoveResults.GetLastCollidedObjectHandle() != -1) {
                                                    pxRigidBody = Asura_Physics_RigidBodyInstance::GetInstancePointer(xMoveResults.GetLastCollidedObjectHandle());
                                                    if (pxRigidBody != NULL) {
                                                    } else {
                                                    }
                                                    uGuid = 999u;
                                                    // unrec +0x06F4: mov ecx, dword ptr [eax + 4]
                                                    // unrec +0x06F7: mov edx, dword ptr [ecx + 4]
                                                    // unrec +0x06FD: lea ecx, [eax + edx + 4]
                                                    // unrec +0x0701: call 0xb249d4
                                                    // unrec +0x0706: cmp dword ptr [ebp - 0x2a4], eax
                                                    // unrec +0x070C: jne 0x1733a05
                                                    bNoHit = true;
                                                }
                                            }
                                            if (bNoHit) {
                                                m_eMoveType = SNIPER2_STEALTH_KILL;
                                                m_xMoveDirection = xVictimFacing.operator-();
                                                m_xMovePosition = xVictimPos;
                                                if (0.0f > xVictimPos.y - m_xPosForTests.y) {
                                                    // unrec +0x0781: and eax, 0x7f3b07d
                                                    // unrec +0x0786: add eax, 0x9356c105
                                                    // unrec +0x078B: mov dword ptr [ebp - 0x2b0], eax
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
                                                // unrec +0x094A: mov ecx, dword ptr [eax + 4]
                                                // unrec +0x094D: mov edx, dword ptr [ecx + 4]
                                                // unrec +0x0953: lea ecx, [eax + edx + 4]
                                                // unrec +0x0957: call 0xb249d4
                                                // unrec +0x095C: push eax
                                                // unrec +0x0963: call 0xae20f2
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
} // pdbx: the closing brace's line entry is line 5062
// pdbx: overlap: the first line entry of Sniper2_Actor_MoveTestsHandler::CheckDropBody is line 5065, but line 5317 is the first free one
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
} // pdbx: the closing brace's line entry is line 5107
// pdbx: overlap: the first line entry of Sniper2_Actor_MoveTestsHandler::CheckClimbUp is line 5112, but line 5350 is the first free one
// match: 0x017343D0
// Sniper2_Actor_MoveTestsHandler::CheckClimbUp
void Sniper2_Actor_MoveTestsHandler::CheckClimbUp(bool bIsBigClimb)
{
    // pdbx: partial lift (12 of 473 instructions unrecognised)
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
        // unrec +0x012A: call 0xb1375b
        // unrec +0x012F: fstp dword ptr [ebp - 0x14]
        if (fDistToObj <= Sniper2_Actor_MoveTestsHandler::s_fLookAheadDistance + Sniper2_Actor_MoveTestsHandler::s_fObjectDetectionBoxesDepth) {
            // unrec +0x0161: fstp dword ptr [esp]
            // unrec +0x0164: fstp dword ptr [ebp - 0x374]
            // unrec +0x016A: call 0x171f2d0
            // unrec +0x0172: fld dword ptr [ebp - 0x374]
            // unrec +0x0178: fcompi st(1)
            // unrec +0x017A: fstp st(0)
            // unrec +0x017C: jbe 0x173455d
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
                        // unrec +0x05DB: call 0xaf58b9
                        // unrec +0x05E0: push eax
                        // unrec +0x05E7: call 0xae681e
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
} // pdbx: the closing brace's line entry is line 5266
// pdbx: overlap: the first line entry of Sniper2_Actor_MoveTestsHandler::HasSpaceToExitCover is line 5269, but line 5452 is the first free one
// match: 0x01734DF0
// Sniper2_Actor_MoveTestsHandler::HasSpaceToExitCover
bool Sniper2_Actor_MoveTestsHandler::HasSpaceToExitCover()
{
    // pdbx: partial lift (8 of 100 instructions unrecognised)
    if (m_xOwner.IsEmergedFromCover()) {
        return true;
    }
    Asura_OBB xOBB(Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric);
    Asura_AVector3 xStart(m_xPosForTests);
    // unrec +0x0082: push ecx
    // unrec +0x0083: fstp dword ptr [esp]
    // unrec +0x0089: call 0xafdcad
    Asura_AVector3 xDisplacement(m_xFacingDir * (Sniper2_Actor_MoveTestsHandler::s_fCoverExitDistance + Sniper2_Actor_MoveTestsHandler::s_fAllowanceFromMetric));
    Asura_Physics_MovementQuery xMoveQuery(xStart, xDisplacement, xOBB, Asura_Physics_MovementQuery::ASURA_PMQCP_SPHERE, 4, true, false, false, false, true, false, 0xFFFFFFFF, 0xFFFFFFFF);
    xMoveQuery.SetHandleToIgnore(m_xOwnerPhysHandle);
    xMoveQuery.SetCollideWithStaticObjects(true);
    xMoveQuery.SetCollideWithDynamicObjects(true);
    xMoveQuery.SetCollideWithActorObjects(true);
    xMoveQuery.SetCollideWithEnvironment(true);
    xMoveQuery.SetFlagsToIgnore(Sniper2_Actor_MoveTestsHandler::s_usBaseFlagsIgnore);
    Asura_Physics_MovementQuery_Results xMoveResults(xMoveQuery);
    // unrec +0x0176: fxch st(1)
    // unrec +0x0178: fcompi st(1)
    // unrec +0x017A: fstp st(0)
    // unrec +0x017C: jbe 0x1734f7a
    // unrec +0x0188: jmp 0x1734f84
    return false;
} // pdbx: the closing brace's line entry is line 5291
// pdbx: overlap: the first line entry of Sniper2_Actor_MoveTestsHandler::CanEnterCover is line 5295, but line 5482 is the first free one
// match: 0x017350E0
// Sniper2_Actor_MoveTestsHandler::CanEnterCover
bool Sniper2_Actor_MoveTestsHandler::CanEnterCover()
{
    // pdbx: partial lift (58 of 989 instructions unrecognised)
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
    // unrec +0x0080: push ecx
    // unrec +0x0081: fstp dword ptr [esp]
    // unrec +0x0087: call 0xafdcad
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
                // unrec +0x024D: jns 0x1735334
                // unrec +0x024F: dec eax
                // unrec +0x0250: or eax, 0xfffffffe
                // unrec +0x0253: inc eax
                // unrec +0x0254: test eax, eax
                // unrec +0x0256: je 0x1735346
                // unrec +0x0264: jmp 0x1735354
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
            // unrec +0x0510: fxch st(1)
            // unrec +0x0512: fucompi st(1)
            // unrec +0x0514: fstp st(0)
            // unrec +0x0516: lahf
            // unrec +0x0517: test ah, 0x44
            // unrec +0x051A: jnp 0x1735618
            bIgnoreResult = (xLastResults.GetLastCollisonFaceFlags() & 16384) != 0;
        }
        Asura_Hashed_List_It<Sniper2_ClientEntity_Airlock> xAirlockIt(Sniper2_ClientEntity_Airlock::GetList(), true);
        while (!xAirlockIt.Done() && !bIgnoreResult) {
            // unrec +0x057D: fxch st(1)
            // unrec +0x057F: fucompi st(1)
            // unrec +0x0581: fstp st(0)
            // unrec +0x0583: lahf
            // unrec +0x0584: test ah, 0x44
            // unrec +0x0587: jnp 0x17357b1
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
                                    // unrec +0x06CC: jmp 0x173562b
                                    // unrec +0x06DE: fxch st(1)
                                    // unrec +0x06E0: fucompi st(1)
                                    // unrec +0x06E2: fstp st(0)
                                    // unrec +0x06E4: lahf
                                    // unrec +0x06E5: test ah, 0x44
                                    // unrec +0x06E8: jnp 0x173610d
                                    if (!bIgnoreResult) {
                                        // unrec +0x0712: fstp dword ptr [esp]
                                        // unrec +0x0715: fstp dword ptr [ebp - 0x838]
                                        // unrec +0x071B: call 0x171f2d0
                                        // unrec +0x0729: fxch st(1)
                                        // unrec +0x072B: fcompi st(1)
                                        // unrec +0x072D: fstp st(0)
                                        // unrec +0x072F: jbe 0x173610d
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
                                            // unrec +0x08AD: fxch st(1)
                                            // unrec +0x08AF: fcompi st(1)
                                            // unrec +0x08B1: fstp st(0)
                                            // unrec +0x08B3: jbe 0x1735f85
                                            // unrec +0x08C6: fxch st(1)
                                            // unrec +0x08C8: fucompi st(1)
                                            // unrec +0x08CA: fstp st(0)
                                            // unrec +0x08CC: lahf
                                            // unrec +0x08CD: test ah, 0x44
                                            // unrec +0x08D0: jnp 0x1735f85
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
                                                    // unrec +0x0B88: fxch st(1)
                                                    // unrec +0x0B8A: fcompi st(1)
                                                    // unrec +0x0B8C: fstp st(0)
                                                    // unrec +0x0B8E: jbe 0x1735c8a
                                                    fRotation = Asura_Maths::Deg90 / 4.0f;
                                                    // unrec +0x0BA8: jmp 0x1735ca9
                                                    fRotation = -Asura_Maths::Deg90 / 4.0f;
                                                    Asura_Quat xRotate(Asura_Euler_3(0.0f, fRotation, 0.0f));
                                                    xDirection = xRotate.RotateVector(xDirection);
                                                    xMoveQuery.SetDisplacement(xDirection * fDistanceCheck);
                                                    xLastResults = Asura_Physics_MovementQuery_Results(xMoveQuery);
                                                    Sniper2_Actor_MoveTestsHandler::ShowTestRay(Asura_Vector_3(xMoveQuery.GetStartPosition()), Asura_Vector_3(xDirection));
                                                    xNormal = Asura_Vector_3(xLastResults.GetLastCollisionNormal());
                                                    // unrec +0x0CCF: fxch st(1)
                                                    // unrec +0x0CD1: fucompi st(1)
                                                    // unrec +0x0CD3: fstp st(0)
                                                    // unrec +0x0CD5: lahf
                                                    // unrec +0x0CD6: test ah, 0x44
                                                    // unrec +0x0CD9: jnp 0x1735f73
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
                                            // unrec +0x1038: jmp 0x1735235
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
} // pdbx: the closing brace's line entry is line 5556
// pdbx: overlap: the first line entry of Sniper2_Actor_MoveTestsHandler::CoverSizeVerification is line 5560, but line 5736 is the first free one
// match: 0x017367D0
// Sniper2_Actor_MoveTestsHandler::CoverSizeVerification
bool Sniper2_Actor_MoveTestsHandler::CoverSizeVerification(Asura_Vector_3 &xCenterPosition, const Asura_Vector_3 &xCoverNormal, bool bDoRetest)
{
    // pdbx: partial lift (7 of 427 instructions unrecognised)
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
                // unrec +0x030A: call 0xb18f08
                // unrec +0x030F: push eax
                // unrec +0x0316: call 0xae681e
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
            // unrec +0x05F1: fxch st(1)
            // unrec +0x05F3: fcompi st(1)
            // unrec +0x05F5: fstp st(0)
            // unrec +0x05F7: jbe 0x1736de7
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
} // pdbx: the closing brace's line entry is line 5684
// pdbx: overlap: the first line entry of Sniper2_Actor_MoveTestsHandler::CoverFloorVerification is line 5689, but line 5829 is the first free one
// match: 0x017372A0
// Sniper2_Actor_MoveTestsHandler::CoverFloorVerification
void Sniper2_Actor_MoveTestsHandler::CoverFloorVerification(Asura_Vector_3 &xTargetPosition, const Asura_Vector_3 &xCoverNormal)
{
    // pdbx: partial lift (4 of 149 instructions unrecognised)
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
    // unrec +0x0128: push ecx
    // unrec +0x0129: fstp dword ptr [esp]
    // unrec +0x0132: call 0xafdcad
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
            // unrec +0x0242: jne 0x1737512
            xTargetPosition.y = fDisplacement - Sniper2_Actor_MoveTestsHandler::s_fCoverMinimumHeight / 2.0f + xTargetPosition.y;
        } else {
            m_eCoverMoveType = SNIPER2_NONE;
        }
    }
} // pdbx: the closing brace's line entry is line 5733
// pdbx: overlap: the first line entry of Sniper2_Actor_MoveTestsHandler::GetIncapacitatedPickupLeftOffsetVec is line 5736, but line 5872 is the first free one
// match: 0x017376D0
// Sniper2_Actor_MoveTestsHandler::GetIncapacitatedPickupLeftOffsetVec
Asura_Vector_3 Sniper2_Actor_MoveTestsHandler::GetIncapacitatedPickupLeftOffsetVec()
{
    return Asura_Vector_3(Sniper2_Actor_MoveTestsHandler::s_fIncapacitatedPickupLeftOffsetX, 0.0f, Sniper2_Actor_MoveTestsHandler::s_fIncapacitatedPickupLeftOffsetZ);
} // pdbx: the closing brace's line entry is line 5738
// pdbx: overlap: the first line entry of Sniper2_Actor_MoveTestsHandler::GetIncapacitatedPickupRightOffsetVec is line 5741, but line 5879 is the first free one
// match: 0x01737740
// Sniper2_Actor_MoveTestsHandler::GetIncapacitatedPickupRightOffsetVec
Asura_Vector_3 Sniper2_Actor_MoveTestsHandler::GetIncapacitatedPickupRightOffsetVec()
{
    return Asura_Vector_3(Sniper2_Actor_MoveTestsHandler::s_fIncapacitatedPickupRightOffsetX, 0.0f, Sniper2_Actor_MoveTestsHandler::s_fIncapacitatedPickupRightOffsetZ);
} // pdbx: the closing brace's line entry is line 5743
// pdbx: overlap: the first line entry of Sniper2_Actor_MoveTestsHandler::ShowTestVolume is line 5747, but line 5886 is the first free one
// match: 0x017377B0
// Sniper2_Actor_MoveTestsHandler::ShowTestVolume
void Sniper2_Actor_MoveTestsHandler::ShowTestVolume(const Asura_Bounding_Box &xBB, const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation)
{
    if (Sniper2_Settings::ShouldMoveTestsVolumesBeRendered()) {
        Asura_DebugLineRender::AddBoundingBox(xBB, xPosition, xOrientation, Sniper2_Actor_MoveTestsHandler::s_uCurrentColour);
    }
} // pdbx: the closing brace's line entry is line 5754
// pdbx: overlap: the first line entry of Sniper2_Actor_MoveTestsHandler::ShowTestRay is line 5758, but line 5895 is the first free one
// match: 0x01737820
// Sniper2_Actor_MoveTestsHandler::ShowTestRay
void Sniper2_Actor_MoveTestsHandler::ShowTestRay(const Asura_Vector_3 &xPosition, const Asura_Vector_3 &xDirection)
{
    if (Sniper2_Settings::ShouldMoveTestsVolumesBeRendered()) {
        Asura_DebugLineRender::AddArrow(xPosition, xPosition + xDirection, Sniper2_Actor_MoveTestsHandler::s_uCurrentColour, 0.125f, 0.0f);
    }
} // pdbx: the closing brace's line entry is line 5765
// pdbx: overlap: the first line entry of Sniper2_Actor_MoveTestsHandler::SetBoxSizeFromBlueprint is line 5768, but line 5904 is the first free one
// match: 0x017378C0
// Sniper2_Actor_MoveTestsHandler::SetBoxSizeFromBlueprint
bool Sniper2_Actor_MoveTestsHandler::SetBoxSizeFromBlueprint(Asura_Bounding_Box &xVolumeBox, unsigned int uBPHash)
{
    // pdbx: partial lift (1 of 181 instructions unrecognised)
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
                                            // unrec +0x0233: int3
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
} // pdbx: the closing brace's line entry is line 5797
// pdbx: overlap: the first line entry of Sniper2_Actor_MoveTestsHandler::IsMoveAnimationAvailable is line 5800, but line 5951 is the first free one
// match: 0x01737C10
// Sniper2_Actor_MoveTestsHandler::IsMoveAnimationAvailable
bool Sniper2_Actor_MoveTestsHandler::IsMoveAnimationAvailable(Sniper2_Actor_MoveTestsHandler::SNIPER2_ACTOR_MOVE eMoveType, Sniper2_ClientEntity_Actor *pxActor, const Asura_Vector_3 &xCoverExit, unsigned int *puParamID)
{
    // pdbx: partial lift (39 of 653 instructions unrecognised)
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
            // unrec +0x00D4: mov ecx, dword ptr [eax + 4]
            // unrec +0x00D7: mov edx, dword ptr [ecx + 8]
            // unrec +0x00DD: mov ecx, dword ptr [eax + 4]
            // unrec +0x00E0: mov eax, dword ptr [ecx + 8]
            // unrec +0x00E6: lea ecx, [ecx + eax + 4]
            // unrec +0x00ED: mov edx, dword ptr [eax + edx + 4]
            // unrec +0x00F3: mov eax, dword ptr [edx + 8]
            // unrec +0x00F6: call eax
            // unrec +0x00FF: push eax
            // unrec +0x0103: call 0xb0da77
            Asura_Vector_3 xFacing(xOri.e13, 0.0f, xOri.e33);
            Asura_Vector_3 xVel;
            // unrec +0x013F: mov edx, dword ptr [ecx + 4]
            // unrec +0x0142: mov eax, dword ptr [edx + 8]
            // unrec +0x0148: mov edx, dword ptr [ecx + 4]
            // unrec +0x014B: mov ecx, dword ptr [edx + 8]
            // unrec +0x0151: lea ecx, [edx + ecx + 4]
            // unrec +0x0158: mov eax, dword ptr [edx + eax + 4]
            // unrec +0x015C: mov edx, dword ptr [eax + 0xc]
            // unrec +0x015F: call edx
            bMovingForwards = false;
            // unrec +0x017A: fxch st(1)
            // unrec +0x017C: fcompi st(1)
            // unrec +0x017E: fstp st(0)
            // unrec +0x0180: jbe 0x1737dd5
            // unrec +0x019E: fxch st(1)
            // unrec +0x01A0: fcompi st(1)
            // unrec +0x01A2: fstp st(0)
            // unrec +0x01A4: jb 0x1737dc2
            // unrec +0x01B0: jmp 0x1737dcc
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
                    // unrec +0x08CC: fxch st(1)
                    // unrec +0x08CE: fucompi st(1)
                    // unrec +0x08D0: fstp st(0)
                    // unrec +0x08D2: lahf
                    // unrec +0x08D3: test ah, 0x44
                    // unrec +0x08D6: jnp 0x173852e
                }
                // unrec +0x08E2: fxch st(1)
                // unrec +0x08E4: fcompi st(1)
                // unrec +0x08E6: fstp st(0)
                // unrec +0x08E8: jbe 0x1738506
                uParamID = 0x5656A6FB;
                // unrec +0x08F4: jmp 0x173852c
                // unrec +0x091C: jmp 0x1738538
                uParamID = 0x31A89E51;
            }
            return pxBlueprint->GetParameterAsHash(uParamID, 0u) != 0;
        }
    }
    return true;
} // pdbx: the closing brace's line entry is line 6040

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
