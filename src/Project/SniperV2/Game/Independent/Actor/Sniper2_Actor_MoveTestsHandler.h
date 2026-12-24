#pragma once

#include "Actor/Sniper2_Actor_AnimStateData.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ClientEntity_Actor.h"
#include "Inventory/Items/Sniper2_InventoryItem_Trap.h"

class Asura_AVector3;
class Asura_Bounding_Box;
class Asura_Matrix_3x3;
class Asura_Quat;
class Asura_Vector_3;
class Sniper2_ServerEntity_Actor;

// vtable: 0x01A084C4
class Sniper2_Actor_MoveTestsHandler {
public:
    enum SNIPER2_ACTOR_MOVE {
        SNIPER2_NONE = 0,
        SNIPER2_VAULT = 1,
        SNIPER2_MANTLEON = 2,
        SNIPER2_CLIMB_UP = 3,
        SNIPER2_ENTER_COVER = 4,
        SNIPER2_EXIT_COVER = 5,
        SNIPER2_UNUSED = 6,
        SNIPER2_BIG_CLIMB = 7,
        SNIPER2_TO_PRONE = 8,
        SNIPER2_TO_STAND = 9,
        SNIPER2_TO_CROUCH = 10,
        SNIPER2_COVER_SWAPDIR = 11,
        SNIPER2_COVER_CORNERING = 12,
        SNIPER2_COVER_EMERGE = 13,
        SNIPER2_COVER_RETURN = 14,
        SNIPER2_COVER_DOORSWITCH = 15,
        SNIPER2_COVER_ROLLOVER = 16,
        SNIPER2_FALL = 17,
        SNIPER2_TO_INCAPACITATED = 18,
        SNIPER2_RESUSCITATE = 19,
        SNIPER2_MOUNT = 20,
        SNIPER2_DISMOUNT = 21,
        SNIPER2_GRAB_BODY = 22,
        SNIPER2_PICKUP_BODY = 23,
        SNIPER2_GRABBED = 24,
        SNIPER2_PICKEDUP = 25,
        SNIPER2_DROP_BODY = 26,
        SNIPER2_DROPPED = 27,
        SNIPER2_STEALTH_KILL = 28,
        SNIPER2_COVER_END = 29,
        SNIPER2_PRONE_TURN = 30,
        SNIPER2_TURRET_TURN = 31,
        SNIPER2_SEARCH_CORPSE = 32,
        SNIPER2_USE_CRATE = 33,
        NUM_SNIPER2_MOVES = 34,
    };
    struct CoverConvexCorner {
        /* 0x0000 */ Asura_Vector_3 m_xTargetNormal;
        /* 0x000C */ Asura_Vector_3 m_xTargetPosition;
        /* 0x0018 */ Asura_Vector_3 m_xOriginNormal;
    };
    Sniper2_Actor_MoveTestsHandler(Sniper2_ClientEntity_Actor *pxOwner);
protected:
    Sniper2_Actor_MoveTestsHandler(const Sniper2_Actor_MoveTestsHandler &);
public:
    virtual ~Sniper2_Actor_MoveTestsHandler(); // vtable +0x00
    void Update();
    void UpdateActorData();
    bool RequestMoveStart(bool bCoverMove);
    void RequestCoverSwapDirection();
    void CheckLookInputLimitation(Asura_Vector_3 &xNewAim);
    bool IsTurretTurnTargetFree(float fTurnAngleProportion);
    bool IsProneTargetOrientationValid(const Asura_Matrix_3x3 &xTargetOri);
    bool IsProneTargetOrientationValid(const Asura_Matrix_3x3 &xCurrentOri, float fYAxiRotationAngle);
    void CheckMovementInputLimitation(Asura_Vector_3 &xInput);
    bool CanPlaceTrap(Asura_Vector_3 &xPos, Asura_Quat &xOri, Sniper2_InventoryItem_Trap::TrapType eType, const float fMaxWidth, float &fDepthOverride, float fPlacingDistance);
    void UpdateCoverMovement(Asura_Vector_3 &xInput, bool bFireKeyPressed, bool bCoverKeyPressed, bool bSprintKeyPressed);
    void FakeEmergePos(Asura_Vector_3 &);
    // match: 0x01565640
    Sniper2_Actor_MoveTestsHandler::SNIPER2_ACTOR_MOVE GetMoveType() { return m_eMoveType; }
    bool CanDoProneToCrouchOrStand(bool bGoToStand);
    bool CanDoCrouchToStand();
    bool CanDoStandToCrouch();
    bool CanLieDown(Sniper2_ActorStance eStanceRequested);
    void ForceStanceMove(Sniper2_ActorStance eStance);
    bool CanSprint();
    bool CanEmergeTop(bool bForceCheck);
    bool IsAtWindow();
    Sniper2_MovementSpeed CanMoveInDir(const Asura_Vector_3 &xDir, Sniper2_MovementSpeed eInputSpeed, Asura_Vector_3 *pxOutputDir);
    Sniper2_MovementSpeed CanMoveInDir(const Asura_Vector_3 &xDir, Sniper2_MovementSpeed eInputSpeed, float fLookDist, Asura_Vector_3 *pxOutputDir);
    bool CheckResuscitation(const Sniper2_ClientEntity_Actor &xTarget, const bool bAlreadyResuscitating);
    bool CheckSearchCorpse(const Asura_Vector_3 &xMoveDir);
    bool CheckUseCrate(const Asura_Vector_3 &xMoveDir);
    void CheckTurret();
    void DismountTurret();
    // match: 0x017699B0
    bool IsSideEmergePossible() const { return m_bIsSideEmergePossible; }
    // match: 0x0154FC00
    bool IsMovePending() { return m_bStartMoveMessageSent; }
    // match: 0x0154FC50
    void ClearMovePendingInfo() { m_bStartMoveMessageSent = false; }
    Sniper2_CoverState GetNewCoverFaceState(bool bLeftInput, bool bRightInput, bool bStationary);
    // match: 0x01570320
    const Asura_Vector_3 &GetCoverBoundMovementDirection() { return m_xCoverBoundMovement; }
    static bool CanAIGoIncapacitated(Sniper2_ServerEntity_Actor *pxActor, Asura_Vector_3 &xTargetPos);
    static bool AIMoveRequest(Sniper2_Actor_MoveTestsHandler::SNIPER2_ACTOR_MOVE eMoveType, Sniper2_ClientEntity_Actor *pxActor, unsigned int uMoveTarget, Asura_Vector_3 *pxPos, bool bRescueFromLeft);
    static float DistanceToObject(const Asura_Vector_3 &xStartPos, float fmaxDist, const Asura_Vector_3 &xDir, unsigned short usFlagsToIgnore, int xHandle, float fStartDist, bool bEnvOnly, Asura_Vector_3 *pxOutputNormal);
protected:
    float DistanceToObject(const Asura_Vector_3 &xStartPos, float fmaxDist, const Asura_Vector_3 &xDir, float fStartDist, bool bEnvOnly, Asura_Vector_3 *pxOutputNormal);
public:
    static void Initialise(bool bForce);
    // match: 0x014F5A10
    static void ShutDown() { s_bContextParamInitialised = false; }
    static bool AreContextMovePrompted();
    static unsigned int GetMoveColour(Sniper2_Actor_MoveTestsHandler::SNIPER2_ACTOR_MOVE);
    static Asura_Vector_3 GetIncapacitatedPickupLeftOffsetVec();
    static Asura_Vector_3 GetIncapacitatedPickupRightOffsetVec();
    static void AddConsoleVars();
    static bool s_bContextMovePrompted;
protected:
    void SendStartMoveRequest();
    void RequestEndOfCoverMove(bool bFloorCheck, bool bTopCheck, bool bBottomCheck, bool bAtRightEnd);
    void DoAllChecks();
    void CheckVaultAndMantle();
    void CheckMantleOrClimbDown();
    void CheckClimbUp(bool bIsBigClimb);
    bool CanEnterCover();
    void CheckConcaveCorner(Asura_Vector_3 &xInput);
    void CheckConvexCorner(Asura_Vector_3 &xInput);
    void CheckEmergeFromCover();
    bool IsInCoverExitInSituRegions();
    bool CoverSizeVerification(Asura_Vector_3 &xCenterPosition, const Asura_Vector_3 &xCoverNormal, bool bDoRetest);
    void CoverFloorVerification(Asura_Vector_3 &xTargetPosition, const Asura_Vector_3 &xCoverNormal);
    void CheckStealthKill();
    void CheckPickUpBody();
    void CheckDropBody();
    bool HasSpaceToExitCover();
    bool ProneFloorVerification(const Asura_Vector_3 &xStartPos, const Asura_Vector_3 &xStartDir, Asura_Vector_3 &xInOutFloorNormal, float fDistCheck, float *pfAdjustment);
    static bool ProneFloorVerification(const Asura_Vector_3 &xStartPos, const Asura_Vector_3 &xStartDir, const Asura_Vector_3 &xTestDir, unsigned short usFlagsToIgnore, int xHandle, Asura_Vector_3 &xInOutFloorNormal, float fDistCheck, float *pfAdjustment);
    float ProneCollisionTest(float fDistanceCheck, Asura_Vector_3 xTestDir, Sniper2_ActorStance eStance);
    bool CheckAlaHalfLifePlacement(Asura_Vector_3 &xPos, Asura_Quat &xOri, const float fMaxWidth, float &fDepthOverride, float fPlacingDistance);
    bool SetBoxSizeFromBlueprint(Asura_Bounding_Box &xVolumeBox, unsigned int uBPHash);
    bool HasObjectAhead(float fMinHeight, float fDist, bool bEnvOnly);
    bool IsVolumeFree(const Asura_Bounding_Box &xVolume, const Asura_Vector_3 &xPos, const Asura_Matrix_3x3 &xOri, bool bStatic, bool bDynamic, bool bEnv);
    static bool IsVolumeFree(const Asura_Bounding_Box &xVolume, const Asura_Vector_3 &xPos, const Asura_Matrix_3x3 &xOri, unsigned short usFlagsToIgnore, int xHandle, bool bStatic, bool bDynamic, bool bEnv);
    float ObjectHeight(float fStartHeight, float fMinHeight, const Asura_Vector_3 &xStartPos, bool bEnvOnly);
    const Asura_Vector_3 AdjustmentForWidthRestriction(const Asura_Vector_3 &xStartPos, const Asura_Vector_3 &xLeftDir, float fLeftSpace, float fRightSpace, bool bDoLeftRightCheck);
    Sniper2_Actor_MoveTestsHandler &operator=(const Sniper2_Actor_MoveTestsHandler &);
    static bool IsMoveAnimationAvailable(Sniper2_Actor_MoveTestsHandler::SNIPER2_ACTOR_MOVE eMoveType, Sniper2_ClientEntity_Actor *pxActor, const Asura_Vector_3 &xCoverExit, unsigned int *puParamID);
    static void ShowTestVolume(const Asura_Bounding_Box &xBB, const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation);
    static void ShowTestRay(const Asura_Vector_3 &xPosition, const Asura_Vector_3 &xDirection);
    /* 0x0004 */ Sniper2_ClientEntity_Actor &m_xOwner;
    /* 0x0008 */ Asura_Vector_3 m_xMovePosition;
    /* 0x0014 */ Asura_Vector_3 m_xMoveDirection;
    /* 0x0020 */ unsigned int m_uMoveBlueprint;
    /* 0x0024 */ Sniper2_Actor_MoveTestsHandler::SNIPER2_ACTOR_MOVE m_eMoveType;
    /* 0x0028 */ Sniper2_Actor_MoveTestsHandler::SNIPER2_ACTOR_MOVE m_eCoverMoveType;
    /* 0x002C */ Asura_Vector_3 m_xCoverMovePosition;
    /* 0x0038 */ Asura_Vector_3 m_xCoverMoveDirection;
    /* 0x0044 */ Asura_Vector_3 m_xCoverBoundMovement;
    /* 0x0050 */ int m_xOwnerPhysHandle;
    /* 0x0054 */ unsigned short m_uExtraFlagsToIgnore;
    /* 0x0058 */ unsigned int m_uEntityToIgnore;
    /* 0x005C */ Asura_Vector_3 m_xPosForTests;
    /* 0x0068 */ Asura_Vector_3 m_xDirForTests;
    /* 0x0074 */ Asura_Matrix_3x3 m_xOriForTests;
    /* 0x0098 */ Asura_Vector_3 m_xMovingDir;
    /* 0x00A4 */ Asura_Vector_3 m_xLookDir;
    /* 0x00B0 */ Asura_Vector_3 m_xFacingDir;
    union {
        /* 0x00BC */ unsigned int m_uActorSummaryBits;
        struct {
            /* 0x00BC:0 */ unsigned int m_eMoveSpeedForTests : 3;
            /* 0x00BC:3 */ unsigned int m_bStandUp : 1;
            /* 0x00BC:4 */ unsigned int m_bCrouched : 1;
            /* 0x00BC:5 */ unsigned int m_bProne : 1;
            /* 0x00BC:6 */ unsigned int m_bAtEndOfCover : 1;
            /* 0x00BC:7 */ unsigned int m_bEmergedFromCover : 1;
            /* 0x00BC:8 */ unsigned int m_bJustSwapDirInCover : 1;
            /* 0x00BC:9 */ unsigned int m_bOwnerIsInCover : 1;
            /* 0x00BC:10 */ unsigned int m_bEmergedTop : 1;
        };
    };
    union {
        /* 0x00C0 */ unsigned int m_uMoveTestsBits;
        struct {
            /* 0x00C0:0 */ unsigned int m_bCanSkipClimbUpTest : 1;
            /* 0x00C0:1 */ unsigned int m_bCanSkipVaultMantleTest : 1;
            /* 0x00C0:2 */ unsigned int m_bCanSkipCoverAheadTest : 1;
            /* 0x00C0:3 */ unsigned int m_bCanSkipDoorSwitchTest : 1;
            /* 0x00C0:4 */ unsigned int m_bCanSkipRollOverTest : 1;
            /* 0x00C0:5 */ unsigned int m_bCanSkipGrabBodyTest : 1;
            /* 0x00C0:6 */ unsigned int m_bCanSkipStealthKillTest : 1;
            /* 0x00C0:7 */ unsigned int m_bCanSkipTurretTest : 1;
            /* 0x00C0:8 */ unsigned int m_bStartMoveMessageSent : 1;
            /* 0x00C0:9 */ unsigned int m_bUseOtherVersionOfMove : 1;
            /* 0x00C0:10 */ unsigned int m_bHasValidRightSideCorner : 1;
            /* 0x00C0:11 */ unsigned int m_bHasValidLeftSideCorner : 1;
            /* 0x00C0:12 */ unsigned int m_bIsSideEmergePossible : 1;
            /* 0x00C0:13 */ unsigned int m_bForceNormalStandToProne : 1;
            /* 0x00C0:14 */ unsigned int m_bForceNormalCollisionObject : 1;
        };
    };
    /* 0x00C4 */ float m_fExitCoverHoldTimer;
    /* 0x00C8 */ Sniper2_Actor_MoveTestsHandler::CoverConvexCorner m_xRightSideCorner;
    /* 0x00EC */ Sniper2_Actor_MoveTestsHandler::CoverConvexCorner m_xLeftSideCorner;
    static bool s_bContextParamInitialised;
    static float s_fObjectDetectionBoxesGap;
    static float s_fObjectDetectionBoxesWidth;
    static float s_fObjectDetectionBoxesDepth;
    static float s_fLookAheadDistance;
    static float s_fClimbHeight;
    static float s_fBigClimbHeight;
    static float s_fMantleVaultHeight;
    static float s_fMinVaultThickness;
    static float s_fMaxVaultThickness;
    static float s_fMaxAtWindowThickness;
    static float s_fAtWindowRightOffset;
    static float s_fMinMantleDepth;
    static float s_fMinMantleWidth;
    static float s_fAllowanceFromMetric;
    static float s_fCoverDetectionDistanceFront;
    static float s_fCoverDetectionDistanceBack;
    static float s_fCoverDirectionalExitHoldTimer;
    static float s_fCoverExitDistance;
    static float s_fCoverFaceSideOffset;
    static float s_fDistanceToCover;
    static float s_fEmergeTopOffset;
    static float s_fEmergeRightOffset;
    static float s_fEmergeLeftOffset;
    static float s_fCoverMinimumHeight;
    static float s_fCoverMinimumWidth;
    static float s_fSprintLookDistance;
    static float s_fDoorFrameSize;
    static float s_fTripMineHookHeight;
    static float s_fTripMineWidth;
    static float s_fNoRetestAngleLimit;
    static float s_fVerticalityAngleLimit;
    static float s_fConvexCornerAngleMin;
    static float s_fConvexCornerAngleMax;
    static float s_fConcaveCornerAngleLimit;
    static float s_fSlopeAngleLimit;
    static float s_fStandingHeight;
    static float s_fCrouchHeight;
    static float s_fProneHeightCheck;
    static unsigned int s_uIncapacitatedPickupLeftBlueprint;
    static unsigned int s_uIncapacitatedPickupRightBlueprint;
    static float s_fIncapacitatedPickupLeftOffsetX;
    static float s_fIncapacitatedPickupLeftOffsetZ;
    static float s_fIncapacitatedPickupRightOffsetX;
    static float s_fIncapacitatedPickupRightOffsetZ;
    static Asura_Bounding_Box s_xCoverPosture;
    static float s_fStealthKillMaxDistance;
    static float s_fStealthKillBehindAngle;
    static float s_fStealthKillFacingAngle;
    static float s_fDiveToProneCheckDistance;
    static float s_fProneElbowOffset;
    static float s_fProneAnkleOffset;
    static float s_fCoverWallFloorMaxAngle;
    static float s_fCoverFrontAngleRange;
    static int s_iCoverTestNumSteps;
    static float s_fCoverDirExitAngleLimit;
    static float s_fCoverInSituAngleLimitLeft;
    static float s_fCoverInSituAngleLimitRight;
    static float s_fCoverInSituAngleLimitPeekLeft;
    static float s_fCoverInSituAngleLimitPeekRight;
    static float s_fCoverFaceMiddleLimit;
    static float s_fTurretMaxDistance;
    static float s_fTurretBehindAngle;
    static float s_fTurretFacingAngle;
    static unsigned int s_uCurrentColour;
    static unsigned short s_usBaseFlagsIgnore;
    static Asura_AVector3 s_xTurretSettle;
    static Asura_AVector3 s_xTurretSmallTurn;
    static Asura_AVector3 s_xTurretBigTurn;
    static unsigned int s_uMoveColours[34];
};
// pdbx: class templates owned here that were not generalised:
//   ASURA_STATIC_ASSERTION_FAILURE (1 instance: only 1 complete instance (cannot distinguish template parameter from fixed types))
