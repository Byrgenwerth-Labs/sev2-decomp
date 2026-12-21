#include "Camera/Sniper2_Actor_Camera.h"

#include "Blueprint/Asura_Blueprint.h"
#include "Blueprint/Asura_Blueprint_System.h"
#include "Camera/Asura_Camera.h"
#include "Core/Asura_Graph.h"
#include "Core/Asura_Maths.h"
#include "Core/Asura_Timers.h"
#include "Debugging/Asura_DebugLineRender.h"
#include "Entity/PhysicalObject/Moves/Asura_Movement_System.h"
#include "Interface/Asura_CommandConsole.h"
#include "Physics/Asura_Physics_MovementQuery.h"
#include "Physics/Asura_Physics_Object.h"
#include "Physics/Asura_Physics.h"
#include "Actor/Sniper2_Actor_HeartRateHandler.h"
#include "Actor/Sniper2_Actor_MoveTestsHandler.h"
#include "Actor/Sniper2_Actor_PhysicsObjectHandler.h"
#include "Core/Sniper2_Game_Core.h"
#include "Core/Sniper2_Settings.h"
#include "Entity/Locations/TacticalNode/Sniper2_ServerEntity_TacticalNode.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ClientEntity_Actor.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ServerEntity_Actor.h"
#include "Entity/PlayerInfo/Sniper2_ClientEntity_PlayerInfo.h"
#include "Inventory/Items/Sniper2_InventoryItem_Weapon.h"
#include "Inventory/Items/Weapons/Sniper2_InventoryWeapon_RangedWeapon.h"
#include "Inventory/Sniper2_Inventory_System.h"



static float dbg_fPivotHeightLerpRateCrouchToStand = 10.0f; // data: 0x01A3A0A4
static float dbg_fPivotHeightLerpRateStandToCrouch = 10.0f; // data: 0x01A3A0A8
static float dbg_fCoverInterpRate = 2.5f; // data: 0x01A3A0AC
static float dvs_fCameraCollisionRadius = 0.1f; // data: 0x01A3A0B0
static float dvs_fCameraCollisionFloor = 0.3f; // data: 0x01A3A0B4
static float dvs_fCameraCollisionFloorMinRadius = 0.7f; // data: 0x01A3A0B8
static float dbg_fNearClipAtMinZoom = 0.1f; // data: 0x01A3A0BC
static float dbg_fNearClipAtMaxZoom = 0.5f; // data: 0x01A3A0C0
static bool dvs_bSniper2_AdjustAimForOffset = true; // data: 0x01A3A0C4
static bool dvs_bSniper2_UseEmergedForPeek = true; // data: 0x01A3A0C5
static float dvs_fSniper2_AdjustAimMinRange = 2.0f; // data: 0x01A3A0C8
static float dvs_fSniper2_NearClipSafety_HalfWidth = 0.1f; // data: 0x01A3A0CC
static float dvs_fSniper2_NearClipSafety_HalfHeight = 0.1f; // data: 0x01A3A0D0
static float dvs_fSniper2_NearClipSafety_Depth = 0.5f; // data: 0x01A3A0D4
static float dbg_fDistanceFromHeadToStopAt = 0.3f; // data: 0x01A3A0D8
static bool dvs_bSniper2_CameraDebug = false; // data: 0x01E681CC









// data: 0x01E681E4
Asura_Vector_3 g_xOffsetScaleADS(0.1f, 0.0f, 0.1f);
Asura_Vector_3 g_xOffsetScaleThirdPerson(0.5f, 0.0f, 0.5f); // data: 0x01E681F0









































































































































// match: 0x01762AB0
// Sniper2_Actor_Camera::Sniper2_Actor_Camera
Sniper2_Actor_Camera::Sniper2_Actor_Camera(unsigned int uOwnerGuid)
    : m_uOwnerGuid(uOwnerGuid), m_bFirstUpdate(true), m_bInTransition(false), m_bTransitionFirstUpdate(false), m_bXOffsetSwapped(false), m_bEmergedRight(false), m_bEmergedTop(false), m_bJustReturnedToCover(false), m_eCurrentMode(THIRD_PERSON_CAM), m_ePreviousMode(THIRD_PERSON_CAM), m_xCameraDirection(0.0f, 0.0f, 1.0f), m_xPreviousCameraDirection(0.0f, 0.0f, 1.0f), m_xPivotOffset(0.0f, -2.0f, 0.0f), m_xPivotOffsetCrouching(0.0f, -1.60000002f, 0.0f), m_xPivotOffsetStanding(0.0f, -2.0f, 0.0f), m_xPivotOffsetFalling(0.0f, -2.0f, 0.0f), m_xPivotOffsetProne(0.0f, -0.5f, 0.0f), m_xPivotOffsetCover(0.0f, -1.0f, 0.0f), m_xPivotOffsetPeeking(0.0f, -2.5999999f, 0.0f), m_xPivotOffsetMounted(0.0f, -2.0f, 0.0f), m_xPivotOffsetADS(0.0f, -1.70000005f, 0.0f), m_xPivotOffsetADSCrouching(0.0f, -1.0f, 0.0f), m_xPivotOffsetADSStanding(0.0f, -1.70000005f, 0.0f), m_xPivotOffsetADSProne(0.0f, -0.5f, 0.0f), m_xPivotOffsetIncapacitated(0.0f, -1.0f, 0.0f), m_xPivotOffsetThrow(0.0f, -2.0f, 0.0f), m_xPivotOffsetThrowCrouch(0.0f, -1.60000002f, 0.0f), m_xPivotOffsetThrowProne(0.0f, -0.5f, 0.0f), m_xLastCameraOffset(0.0f, 0.0f, 0.0f), m_xCameraOffset(0.5f, -1.70000005f, -2.5f), m_xCameraOffsetCrouching(0.5f, -1.29999995f, -2.5f), m_xCameraOffsetCrouchMoving(0.5f, -1.29999995f, -2.5f), m_xCameraOffsetStanding(0.5f, -1.70000005f, -2.5f), m_xCameraOffsetFalling(0.0f, -1.70000005f, -2.5f), m_xCameraOffsetProne(0.5f, -0.75f, -2.5f), m_xCameraOffsetCover(0.0f, -1.70000005f, -3.0f), m_xCameraOffsetPeeking(0.0f, -2.5999999f, 0.0f), m_xCameraOffsetMounted(0.0f, -2.0f, 0.0f), m_xCameraOffsetADS(0.0f, -1.70000005f, 0.0f), m_xCameraOffsetADSCrouching(Asura_Maths::ZeroVector3), m_xCameraOffsetADSEmergedLeft(Asura_Maths::ZeroVector3), m_xCameraOffsetADSCrouchMoving(Asura_Maths::ZeroVector3), m_xCameraOffsetADSStanding(Asura_Maths::ZeroVector3), m_xCameraOffsetADSProne(Asura_Maths::ZeroVector3), m_xCameraOffsetFP(Asura_Maths::ZeroVector3), m_xCameraOffsetFPCrouching(Asura_Maths::ZeroVector3), m_xCameraOffsetFPStanding(Asura_Maths::ZeroVector3), m_xCameraOffsetFPProne(Asura_Maths::ZeroVector3), m_xCameraOffsetIncapacitated(0.5f, -1.29999995f, -2.5f), m_xCameraOffsetWindow(Asura_Maths::ZeroVector3), m_xCameraOffsetThrow(0.5f, -1.70000005f, -2.5f), m_xCameraOffsetThrowCrouch(0.5f, -1.29999995f, -2.5f), m_xCameraOffsetThrowProne(0.5f, -0.75f, -2.5f), m_xCameraPosition(Asura_Maths::ZeroVector3), m_xTransitionStartPos(Asura_Maths::ZeroVector3), m_xCurrentOffset(Asura_Maths::ZeroVector3), m_xPreviousOffset(Asura_Maths::ZeroVector3), m_xOffsetDelta(Asura_Maths::ZeroVector3), m_xCollisionPoint(0.0f, -2.0f, 0.0f), m_xCollisionPointCrouching(0.0f, -1.60000002f, 0.0f), m_xCollisionPointCrouchMoving(0.0f, -1.60000002f, 0.0f), m_xCollisionPointStanding(0.0f, -2.0f, 0.0f), m_xCollisionPointFalling(0.0f, -2.0f, 0.0f), m_xCollisionPointProne(0.0f, -0.5f, 0.0f), m_xCollisionPointMounted(0.0f, -2.0f, 0.0f), m_xCollisionPointIncapacitated(0.0f, -1.60000002f, 0.0f), m_xOffsetPeekingRight(-1.0f, 0.0f, 0.233999997f), m_xOffsetPeekingLeft(1.5f, 0.0f, 0.533999979f), m_xMoveNormal(Asura_Maths::ZeroVector3), m_xMoveDirection(Asura_Maths::ZeroVector3), m_xEmergedCoverReturnPoint(Asura_Maths::ZeroVector3), m_xEmergedCoverReturnOrientation(Asura_Maths::IdentityMatrix3x3), m_xMoveCamEuler(0.0f, 0.0f, 0.0f), m_xCameraEuler(0.0f, 0.0f, 0.0f), m_xNewCameraEuler(0.0f, 0.0f, 0.0f), m_xCameraOrientation(Asura_Maths::IdentityMatrix3x3), m_xSprintCameraOffset(Asura_Maths::ZeroVector3)
{
    // pdbx: partial lift (4 of 2034 instructions unrecognised)
    Asura_Blueprint *pxCameraFSFXBlueprint;
    Asura_Blueprint *pxCameraBlueprint;
    unsigned int uGraphHash;
    m_fHeightInterpRate = 5.0f;
    m_fCollisionInterpInRate = 9.0f;
    m_fCollisionInterpOutRate = 1.0f;
    m_fDefaultCameraFOV = Asura_Maths::DegToRad(46.7000008f);
    m_fCameraFOV = Asura_Maths::DegToRad(46.7000008f);
    m_fCamDistToCollPoint = 0.0f;
    m_fMaxCamHeightIncrease = 0.200000003f;
    m_fPeekAngleLimit = Asura_Maths::DegToRad(45.0f);
    m_fZoomScale = 1.0f;
    m_fTransitionTimer = 0.0f;
    m_fADSProgression = 0.0f;
    m_fMinZoom = 75.0f;
    m_fMaxZoom = 75.0f;
    m_fADSZoom = 75.0f;
    m_fCurrentZoom = 60.0f;
    m_pxScopeZoomCurve = NULL;
    m_pxBinocularsZoomCurve = NULL;
    m_fFallHeightOffset = -2.0f;
    m_fPreviousCameraFOV = 0.0f;
    m_bOffsetEmerged = false;
    m_bOffsetWasEmerged = false;
    m_bIsFollowCam = false;
    m_bIsRemoteCam = false;
    m_fPinchFOVAngle = 0.0f;
    m_fPinchFOVTime = 0.0f;
    m_fPinchFOVTimer = 0.0f;
    m_fPinchFOVStoredOldFOV = 0.0f;
    m_fMaxRunSpeed = 9.0f;
    m_fMinRunSpeed = 5.0f;
    m_fLastSprintBOBFOVAdjust = 0.0f;
    m_fSprintBOBAmountX = 0.200000003f;
    m_fSprintBOBAmountY = 0.200000003f;
    m_fSprintBOBAmountZ = 1.0f;
    m_fSprintBOBFOVPinch = 0.5f;
    m_fSprintBOBFOVDelay = 0.5f;
    m_fSprintBOBFOVDelayTimer = 0.0f;
    m_fSprintBOBFOVTimeIn = 1.0f;
    m_fSprintBOBFOVTimer = 0.0f;
    m_fZoomLerpRate = 8.0f;
    m_fCameraTransitionTime = 0.0f;
    m_fADS_CameraTransitionTimeStationary = 0.180000007f;
    m_fFP_CameraTransitionTimeStationary = 0.180000007f;
    m_fFP_CameraTransitionTimeMoving = 0.25f;
    pxCameraBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(0xC53E9AE1, 0xAE79C325);
    if (pxCameraBlueprint != NULL) {
        m_fHeightInterpRate = pxCameraBlueprint->GetParameterAsFloat(0x4C59DCE, 5.0f);
        m_fCollisionInterpInRate = pxCameraBlueprint->GetParameterAsFloat(0xF5DED538, 9.0f);
        m_fCollisionInterpOutRate = pxCameraBlueprint->GetParameterAsFloat(0x32697FD5, 1.0f);
        m_xCollisionPointCrouching.x = pxCameraBlueprint->GetParameterAsFloat(0x290F8A42, 0.0f);
        m_xCollisionPointCrouching.y = pxCameraBlueprint->GetParameterAsFloat(0xBDF43D03, -1.60000002f);
        m_xCollisionPointCrouching.z = pxCameraBlueprint->GetParameterAsFloat(0x52D8EFC4, 0.0f);
        m_xCollisionPointCrouchMoving.x = pxCameraBlueprint->GetParameterAsFloat(0x8F28D2CE, m_xCollisionPointCrouching.x);
        m_xCollisionPointCrouchMoving.y = pxCameraBlueprint->GetParameterAsFloat(0xE9043D0F, m_xCollisionPointCrouching.y);
        m_xCollisionPointCrouchMoving.z = pxCameraBlueprint->GetParameterAsFloat(0x42DFA750, m_xCollisionPointCrouching.z);
        m_xCollisionPointStanding.x = pxCameraBlueprint->GetParameterAsFloat(0x6DD38EB2, 0.0f);
        m_xCollisionPointStanding.y = pxCameraBlueprint->GetParameterAsFloat(0x621CFFD1, -2.0f);
        m_xCollisionPointStanding.z = pxCameraBlueprint->GetParameterAsFloat(0x566670F0, 0.0f);
        m_xCollisionPointProne.x = pxCameraBlueprint->GetParameterAsFloat(0x834D0FA6, 0.0f);
        m_xCollisionPointProne.y = pxCameraBlueprint->GetParameterAsFloat(0xEB2E3C85, -0.5f);
        m_xCollisionPointProne.z = pxCameraBlueprint->GetParameterAsFloat(0x530F6964, 0.0f);
        m_xCollisionPointIncapacitated.x = pxCameraBlueprint->GetParameterAsFloat(0x78FBC746, 0.0f);
        m_xCollisionPointIncapacitated.y = pxCameraBlueprint->GetParameterAsFloat(0xD2D73187, -1.60000002f);
        m_xCollisionPointIncapacitated.z = pxCameraBlueprint->GetParameterAsFloat(0x2CB29BC8, 0.0f);
        m_xCollisionPointMounted.x = pxCameraBlueprint->GetParameterAsFloat(0x42D86F52, 0.0f);
        m_xCollisionPointMounted.y = pxCameraBlueprint->GetParameterAsFloat(0xD71CDE53, -1.60000002f);
        m_xCollisionPointMounted.z = pxCameraBlueprint->GetParameterAsFloat(0x6B614D54, 0.0f);
        m_xPivotOffsetCrouching.x = pxCameraBlueprint->GetParameterAsFloat(0xDD43A362, 0.0f);
        m_xPivotOffsetCrouching.y = pxCameraBlueprint->GetParameterAsFloat(0x72285623, 0.0f);
        m_xPivotOffsetCrouching.z = pxCameraBlueprint->GetParameterAsFloat(0x70D08E4, 0.0f);
        m_xPivotOffsetStanding.x = pxCameraBlueprint->GetParameterAsFloat(0x8427D192, 0.0f);
        m_xPivotOffsetStanding.y = pxCameraBlueprint->GetParameterAsFloat(0x787142B1, 0.0f);
        m_xPivotOffsetStanding.z = pxCameraBlueprint->GetParameterAsFloat(0x6CBAB3D0, 0.0f);
        m_xPivotOffsetProne.x = pxCameraBlueprint->GetParameterAsFloat(0xD948A86, 0.0f);
        m_xPivotOffsetProne.y = pxCameraBlueprint->GetParameterAsFloat(0x7575B765, -0.5f);
        m_xPivotOffsetProne.z = pxCameraBlueprint->GetParameterAsFloat(0xDD56E444, 0.0f);
        m_xPivotOffsetCover.x = pxCameraBlueprint->GetParameterAsFloat(0x41C83431, 0.0f);
        m_xPivotOffsetCover.y = pxCameraBlueprint->GetParameterAsFloat(0x76AE6F72, -1.60000002f);
        m_xPivotOffsetCover.z = pxCameraBlueprint->GetParameterAsFloat(0xAB94AAB3, 0.0f);
        m_xPivotOffsetPeeking.x = pxCameraBlueprint->GetParameterAsFloat(0x8E3F8EA1, 0.0f);
        m_xPivotOffsetPeeking.y = pxCameraBlueprint->GetParameterAsFloat(0x2283FDA2, -2.5999999f);
        m_xPivotOffsetPeeking.z = pxCameraBlueprint->GetParameterAsFloat(0xB6C86CA3, 0.0f);
        m_xPivotOffsetMounted.x = pxCameraBlueprint->GetParameterAsFloat(0x1805072, 0.0f);
        m_xPivotOffsetMounted.y = pxCameraBlueprint->GetParameterAsFloat(0x95C4BF73, -2.5999999f);
        m_xPivotOffsetMounted.z = pxCameraBlueprint->GetParameterAsFloat(0x2A092E74, 0.0f);
        m_xPivotOffsetADSCrouching.x = pxCameraBlueprint->GetParameterAsFloat(0xC8ADD6F2, 0.0f);
        m_xPivotOffsetADSCrouching.y = pxCameraBlueprint->GetParameterAsFloat(0x22894133, -1.70000005f);
        m_xPivotOffsetADSCrouching.z = pxCameraBlueprint->GetParameterAsFloat(0x7C64AB74, 0.0f);
        m_xPivotOffsetADSStanding.x = pxCameraBlueprint->GetParameterAsFloat(0xFE0EC02, 0.0f);
        m_xPivotOffsetADSStanding.y = pxCameraBlueprint->GetParameterAsFloat(0xF1BEB5A1, -1.70000005f);
        m_xPivotOffsetADSStanding.z = pxCameraBlueprint->GetParameterAsFloat(0xD39C7F40, 0.0f);
        m_xPivotOffsetADSProne.x = pxCameraBlueprint->GetParameterAsFloat(0x49B3252E, 0.0f);
        m_xPivotOffsetADSProne.y = pxCameraBlueprint->GetParameterAsFloat(0xDE97D7EF, -1.70000005f);
        m_xPivotOffsetADSProne.z = pxCameraBlueprint->GetParameterAsFloat(0x737C8AB0, 0.0f);
        m_xPivotOffsetIncapacitated.x = pxCameraBlueprint->GetParameterAsFloat(0x553E5066, 0.0f);
        m_xPivotOffsetIncapacitated.y = pxCameraBlueprint->GetParameterAsFloat(0xAF19BAA7, -1.0f);
        m_xPivotOffsetIncapacitated.z = pxCameraBlueprint->GetParameterAsFloat(0x8F524E8, 0.0f);
        m_xPivotOffsetThrow.x = pxCameraBlueprint->GetParameterAsFloat(0x42B48760, m_xPivotOffsetThrow.x);
        m_xPivotOffsetThrow.y = pxCameraBlueprint->GetParameterAsFloat(0x779AC2A1, m_xPivotOffsetThrow.y);
        m_xPivotOffsetThrow.z = pxCameraBlueprint->GetParameterAsFloat(0xAC80FDE2, m_xPivotOffsetThrow.z);
        m_xPivotOffsetThrowCrouch.x = pxCameraBlueprint->GetParameterAsFloat(0xA184A7A, m_xPivotOffsetThrowCrouch.x);
        m_xPivotOffsetThrowCrouch.y = pxCameraBlueprint->GetParameterAsFloat(0xEBF61419, m_xPivotOffsetThrowCrouch.y);
        m_xPivotOffsetThrowCrouch.z = pxCameraBlueprint->GetParameterAsFloat(0xCDD3DDB8, m_xPivotOffsetThrowCrouch.z);
        m_xPivotOffsetThrowProne.x = pxCameraBlueprint->GetParameterAsFloat(0xE8445C64, m_xPivotOffsetThrowProne.x);
        m_xPivotOffsetThrowProne.y = pxCameraBlueprint->GetParameterAsFloat(0xD6C762E5, m_xPivotOffsetThrowProne.y);
        m_xPivotOffsetThrowProne.z = pxCameraBlueprint->GetParameterAsFloat(0xC54A6966, m_xPivotOffsetThrowProne.z);
        m_xCameraOffsetCrouching.x = pxCameraBlueprint->GetParameterAsFloat(0x66E242BE, 0.5f);
        m_xCameraOffsetCrouching.y = pxCameraBlueprint->GetParameterAsFloat(0x4874209D, -1.29999995f);
        m_xCameraOffsetCrouching.z = pxCameraBlueprint->GetParameterAsFloat(0x2A05FE7C, -2.5f);
        m_xCameraOffsetCrouchMoving.x = pxCameraBlueprint->GetParameterAsFloat(0xBBB2ED4A, 0.5f);
        m_xCameraOffsetCrouchMoving.y = pxCameraBlueprint->GetParameterAsFloat(0xA354C3A9, -1.29999995f);
        m_xCameraOffsetCrouchMoving.z = pxCameraBlueprint->GetParameterAsFloat(0x8AF69A08, -2.5f);
        m_xCameraOffsetStanding.x = pxCameraBlueprint->GetParameterAsFloat(0x4EC9D6B6, 0.5f);
        m_xCameraOffsetStanding.y = pxCameraBlueprint->GetParameterAsFloat(0xA8A540F7, -1.70000005f);
        m_xCameraOffsetStanding.z = pxCameraBlueprint->GetParameterAsFloat(0x280AB38, -2.5f);
        m_xCameraOffsetProne.x = pxCameraBlueprint->GetParameterAsFloat(0x6E7D88AA, 0.5f);
        m_xCameraOffsetProne.y = pxCameraBlueprint->GetParameterAsFloat(0x5D008F2B, -0.75f);
        m_xCameraOffsetProne.z = pxCameraBlueprint->GetParameterAsFloat(0x4B8395AC, -2.5f);
        m_xCameraOffsetCover.x = pxCameraBlueprint->GetParameterAsFloat(0x7674E18D, 0.0f);
        m_xCameraOffsetCover.y = pxCameraBlueprint->GetParameterAsFloat(0x7E2686EC, -1.70000005f);
        m_xCameraOffsetCover.z = pxCameraBlueprint->GetParameterAsFloat(0x85D82C4B, -3.0f);
        m_xCameraOffsetPeeking.x = pxCameraBlueprint->GetParameterAsFloat(0x4A7654FD, 0.0f);
        m_xCameraOffsetPeeking.y = pxCameraBlueprint->GetParameterAsFloat(0x2C541E9C, -2.5999999f);
        m_xCameraOffsetPeeking.z = pxCameraBlueprint->GetParameterAsFloat(0xE31E83B, 0.0f);
        m_xCameraOffsetMounted.x = pxCameraBlueprint->GetParameterAsFloat(0xBDB716CE, 0.0f);
        m_xCameraOffsetMounted.y = pxCameraBlueprint->GetParameterAsFloat(0x9F94E06D, -2.5999999f);
        m_xCameraOffsetMounted.z = pxCameraBlueprint->GetParameterAsFloat(0x8172AA0C, 0.0f);
        m_xCameraOffsetADSCrouching.x = pxCameraBlueprint->GetParameterAsFloat(0x18F5684E, 0.0f);
        m_xCameraOffsetADSCrouching.y = pxCameraBlueprint->GetParameterAsFloat(0x973EAD, -1.70000005f);
        m_xCameraOffsetADSCrouching.z = pxCameraBlueprint->GetParameterAsFloat(0xE839150C, 0.0f);
        m_xCameraOffsetADSEmergedLeft.x = pxCameraBlueprint->GetParameterAsFloat(0x49978CD0, -m_xCameraOffsetADSCrouching.x);
        m_xCameraOffsetADSEmergedLeft.y = pxCameraBlueprint->GetParameterAsFloat(0x93C92611, m_xCameraOffsetADSCrouching.y);
        m_xCameraOffsetADSEmergedLeft.z = pxCameraBlueprint->GetParameterAsFloat(0xDDFABF52, m_xCameraOffsetADSCrouching.z);
        m_xCameraOffsetADSCrouchMoving.x = pxCameraBlueprint->GetParameterAsFloat(0x3D98CADA, 0.0f);
        m_xCameraOffsetADSCrouchMoving.y = pxCameraBlueprint->GetParameterAsFloat(0x399A59B9, -1.70000005f);
        m_xCameraOffsetADSCrouchMoving.z = pxCameraBlueprint->GetParameterAsFloat(0x359BE898, 0.0f);
        m_xCameraOffsetADSStanding.x = pxCameraBlueprint->GetParameterAsFloat(0x1F3BF26, 0.0f);
        m_xCameraOffsetADSStanding.y = pxCameraBlueprint->GetParameterAsFloat(0xCF9E20E7, -1.70000005f);
        m_xCameraOffsetADSStanding.z = pxCameraBlueprint->GetParameterAsFloat(0x9D4882A8, 0.0f);
        m_xCameraOffsetADSProne.x = pxCameraBlueprint->GetParameterAsFloat(0xD351C48A, 0.0f);
        m_xCameraOffsetADSProne.y = pxCameraBlueprint->GetParameterAsFloat(0xB4E3A269, -1.70000005f);
        m_xCameraOffsetADSProne.z = pxCameraBlueprint->GetParameterAsFloat(0x96758048, 0.0f);
        m_xCameraOffsetFPCrouching.x = pxCameraBlueprint->GetParameterAsFloat(0x6E65217C, 0.0f);
        m_xCameraOffsetFPCrouching.y = pxCameraBlueprint->GetParameterAsFloat(0x3C0F833D, -1.70000005f);
        m_xCameraOffsetFPCrouching.z = pxCameraBlueprint->GetParameterAsFloat(0x9B9E4FE, 0.0f);
        m_xCameraOffsetFPStanding.x = pxCameraBlueprint->GetParameterAsFloat(0xF4312838, 0.0f);
        m_xCameraOffsetFPStanding.y = pxCameraBlueprint->GetParameterAsFloat(0xB8C30A57, -1.70000005f);
        m_xCameraOffsetFPStanding.z = pxCameraBlueprint->GetParameterAsFloat(0x7D54EC76, 0.0f);
        m_xCameraOffsetFPProne.x = pxCameraBlueprint->GetParameterAsFloat(0xC5F944B8, 0.0f);
        m_xCameraOffsetFPProne.y = pxCameraBlueprint->GetParameterAsFloat(0x1FD4AEF9, -1.70000005f);
        m_xCameraOffsetFPProne.z = pxCameraBlueprint->GetParameterAsFloat(0x79B0193A, 0.0f);
        m_xCameraOffsetIncapacitated.x = pxCameraBlueprint->GetParameterAsFloat(0xA585E1C2, 0.5f);
        m_xCameraOffsetIncapacitated.y = pxCameraBlueprint->GetParameterAsFloat(0x8D27B821, -1.29999995f);
        m_xCameraOffsetIncapacitated.z = pxCameraBlueprint->GetParameterAsFloat(0x74C98E80, -2.5f);
        m_xCameraOffsetWindow.x = pxCameraBlueprint->GetParameterAsFloat(0x79F008DA, 0.0f);
        m_xCameraOffsetWindow.y = pxCameraBlueprint->GetParameterAsFloat(0x68730F5B, -0.25f);
        m_xCameraOffsetWindow.z = pxCameraBlueprint->GetParameterAsFloat(0x56F615DC, 0.5f);
        m_xCameraOffsetThrow.x = pxCameraBlueprint->GetParameterAsFloat(0x776134BC, m_xCameraOffsetThrow.x);
        m_xCameraOffsetThrow.y = pxCameraBlueprint->GetParameterAsFloat(0x7F12DA1B, m_xCameraOffsetThrow.y);
        m_xCameraOffsetThrow.z = pxCameraBlueprint->GetParameterAsFloat(0x86C47F7A, m_xCameraOffsetThrow.z);
        m_xCameraOffsetThrowCrouch.x = pxCameraBlueprint->GetParameterAsFloat(0xFC2B1D9E, m_xCameraOffsetThrowCrouch.x);
        m_xCameraOffsetThrowCrouch.y = pxCameraBlueprint->GetParameterAsFloat(0xC9D57F5F, m_xCameraOffsetThrowCrouch.y);
        m_xCameraOffsetThrowCrouch.z = pxCameraBlueprint->GetParameterAsFloat(0x977FE120, m_xCameraOffsetThrowCrouch.z);
        m_xCameraOffsetThrowProne.x = pxCameraBlueprint->GetParameterAsFloat(0x84B894C0, m_xCameraOffsetThrowProne.x);
        m_xCameraOffsetThrowProne.y = pxCameraBlueprint->GetParameterAsFloat(0x494A76DF, m_xCameraOffsetThrowProne.y);
        m_xCameraOffsetThrowProne.z = pxCameraBlueprint->GetParameterAsFloat(0xDDC58FE, m_xCameraOffsetThrowProne.z);
        // unrec +0x1A55: push ecx
        // unrec +0x1A56: fstp dword ptr [esp]
        // unrec +0x1A59: call 0x1765050
        // unrec +0x1A64: fstp dword ptr [eax + 0x24]
        m_fCameraFOV = m_fDefaultCameraFOV;
        m_xOffsetPeekingRight.x = pxCameraBlueprint->GetParameterAsFloat(0xB93C31AF, -1.0f);
        m_xOffsetPeekingRight.y = pxCameraBlueprint->GetParameterAsFloat(0xB93C31B0, 0.0f);
        m_xOffsetPeekingRight.z = pxCameraBlueprint->GetParameterAsFloat(0xB93C31B1, 0.233999997f);
        m_xOffsetPeekingLeft.x = pxCameraBlueprint->GetParameterAsFloat(0xC9F78904, 1.5f);
        m_xOffsetPeekingLeft.y = pxCameraBlueprint->GetParameterAsFloat(0xC9F78905, 0.0f);
        m_xOffsetPeekingLeft.z = pxCameraBlueprint->GetParameterAsFloat(0xC9F78906, 0.533999979f);
        m_fSprintBOBAmountX = pxCameraBlueprint->GetParameterAsFloat(0xCD3B2501, 0.200000003f);
        m_fSprintBOBAmountY = pxCameraBlueprint->GetParameterAsFloat(0xCD3B2502, 0.200000003f);
        m_fSprintBOBAmountZ = pxCameraBlueprint->GetParameterAsFloat(0xCD3B2503, 1.0f);
        m_fSprintBOBFOVPinch = pxCameraBlueprint->GetParameterAsFloat(0x709A0376, 0.5f);
        m_xSprintCameraOffset.x = pxCameraBlueprint->GetParameterAsFloat(0xF6765355, 1.0f);
        m_xSprintCameraOffset.y = pxCameraBlueprint->GetParameterAsFloat(0xF6765356, -1.0f);
        m_xSprintCameraOffset.z = pxCameraBlueprint->GetParameterAsFloat(0xF6765357, -1.0f);
        m_fSprintBOBFOVDelayTimer = pxCameraBlueprint->GetParameterAsFloat(0xE875820E, 0.5f);
        m_fSprintBOBFOVTimeIn = pxCameraBlueprint->GetParameterAsFloat(0x44203CA4, 1.0f);
        m_fSprintBOBAmountX = m_fSprintBOBAmountX * 0.00999999978f;
        m_fSprintBOBAmountY = m_fSprintBOBAmountY * 0.00999999978f;
        m_fSprintBOBAmountZ = m_fSprintBOBAmountZ * 0.00999999978f;
        m_fSprintBOBFOVPinch = m_fSprintBOBFOVPinch * 0.00999999978f;
        m_fZoomLerpRate = pxCameraBlueprint->GetParameterAsFloat(0xC189FBAA, 8.0f);
        m_fADS_CameraTransitionTimeStationary = pxCameraBlueprint->GetParameterAsFloat(0x584E474C, m_fADS_CameraTransitionTimeStationary);
        m_fFP_CameraTransitionTimeStationary = pxCameraBlueprint->GetParameterAsFloat(0x8B3163BA, m_fFP_CameraTransitionTimeStationary);
        m_fFP_CameraTransitionTimeMoving = pxCameraBlueprint->GetParameterAsFloat(0x468B2F7F, m_fFP_CameraTransitionTimeMoving);
    }


    m_xPivotOffset = m_xPivotOffsetStanding;
    m_xCameraOffset = m_xCameraOffsetStanding;

    pxCameraFSFXBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(0xC53E9AE1, 0xA4A1F279);
    if (pxCameraFSFXBlueprint != NULL) {

        uGraphHash = pxCameraFSFXBlueprint->GetParameterAsHash(0x62BD48FC, 0u);
        if (uGraphHash != 0u) {

            m_pxScopeZoomCurve = Asura_Blueprint_System::GetGraph<float>(0xC53E9AE1, uGraphHash);
        }
    }

    pxCameraFSFXBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(0xC53E9AE1, 0xA440C355);
    if (pxCameraFSFXBlueprint != NULL) {

        uGraphHash = pxCameraFSFXBlueprint->GetParameterAsHash(0x62BD48FC, 0u);
        if (uGraphHash != 0u) {

            m_pxBinocularsZoomCurve = Asura_Blueprint_System::GetGraph<float>(0xC53E9AE1, uGraphHash);

        }
    }
} // pdbx: the closing brace's line entry is line 422
// pdbx: overlap: the first line entry of Sniper2_Actor_Camera::Sniper2_Actor_Camera is line 425, but line 423 is the first free one
// match: 0x01765100
// Sniper2_Actor_Camera::Sniper2_Actor_Camera
Sniper2_Actor_Camera::Sniper2_Actor_Camera(const Sniper2_Actor_Camera &xOther)
{
    m_uOwnerGuid = xOther.m_uOwnerGuid;
    m_bFirstUpdate = xOther.m_bFirstUpdate;
    m_bInTransition = xOther.m_bInTransition;
    m_bTransitionFirstUpdate = xOther.m_bTransitionFirstUpdate;
    m_eCurrentMode = xOther.m_eCurrentMode;
    m_ePreviousMode = xOther.m_ePreviousMode;
    m_fHeightInterpRate = xOther.m_fHeightInterpRate;
    m_fCollisionInterpInRate = xOther.m_fCollisionInterpInRate;
    m_fCollisionInterpOutRate = xOther.m_fCollisionInterpOutRate;
    m_fDefaultCameraFOV = xOther.m_fDefaultCameraFOV;
    m_fCameraFOV = xOther.m_fCameraFOV;
    m_fCamDistToCollPoint = xOther.m_fCamDistToCollPoint;
    m_fMaxCamHeightIncrease = xOther.m_fMaxCamHeightIncrease;
    m_fPeekAngleLimit = xOther.m_fPeekAngleLimit;
    m_fZoomScale = xOther.m_fZoomScale;
    m_fTransitionTimer = xOther.m_fTransitionTimer;
    m_fMinZoom = xOther.m_fMinZoom;
    m_fMaxZoom = xOther.m_fMaxZoom;
    m_fADSZoom = xOther.m_fADSZoom;
    m_fCurrentZoom = xOther.m_fCurrentZoom;
    m_pxScopeZoomCurve = xOther.m_pxScopeZoomCurve;
    m_pxBinocularsZoomCurve = xOther.m_pxBinocularsZoomCurve;
    m_xCameraDirection = xOther.m_xCameraDirection;
    m_xPreviousCameraDirection = xOther.m_xPreviousCameraDirection;
    m_xPivotOffset = xOther.m_xPivotOffset;
    m_xPivotOffsetCrouching = xOther.m_xPivotOffsetCrouching;
    m_xPivotOffsetStanding = xOther.m_xPivotOffsetStanding;
    m_xPivotOffsetFalling = xOther.m_xPivotOffsetFalling;
    m_xPivotOffsetProne = xOther.m_xPivotOffsetProne;
    m_xPivotOffsetCover = xOther.m_xPivotOffsetCover;
    m_xPivotOffsetPeeking = xOther.m_xPivotOffsetPeeking;
    m_xPivotOffsetMounted = xOther.m_xPivotOffsetMounted;
    m_xPivotOffsetADS = xOther.m_xPivotOffsetADS;
    m_xPivotOffsetADSCrouching = xOther.m_xPivotOffsetADSCrouching;
    m_xPivotOffsetADSStanding = xOther.m_xPivotOffsetADSStanding;
    m_xPivotOffsetADSProne = xOther.m_xPivotOffsetADSProne;
    m_xPivotOffsetIncapacitated = xOther.m_xPivotOffsetIncapacitated;
    m_xCameraOffset = xOther.m_xCameraOffset;
    m_xCameraOffsetCrouching = xOther.m_xCameraOffsetCrouching;
    m_xCameraOffsetCrouchMoving = xOther.m_xCameraOffsetCrouchMoving;
    m_xCameraOffsetStanding = xOther.m_xCameraOffsetStanding;
    m_xCameraOffsetFalling = xOther.m_xCameraOffsetFalling;
    m_xCameraOffsetProne = xOther.m_xCameraOffsetProne;
    m_xCameraOffsetCover = xOther.m_xCameraOffsetCover;
    m_xCameraOffsetPeeking = xOther.m_xCameraOffsetPeeking;
    m_xCameraOffsetMounted = xOther.m_xCameraOffsetMounted;
    m_xCameraOffsetADS = xOther.m_xCameraOffsetADS;
    m_xCameraOffsetADSCrouching = xOther.m_xCameraOffsetADSCrouching;
    m_xCameraOffsetADSEmergedLeft = xOther.m_xCameraOffsetADSEmergedLeft;
    m_xCameraOffsetADSCrouchMoving = xOther.m_xCameraOffsetADSCrouchMoving;
    m_xCameraOffsetADSStanding = xOther.m_xCameraOffsetADSStanding;
    m_xCameraOffsetADSProne = xOther.m_xCameraOffsetADSProne;
    m_xCameraOffsetIncapacitated = xOther.m_xCameraOffsetIncapacitated;
    m_xCameraOffsetWindow = xOther.m_xCameraOffsetWindow;
    m_xCameraPosition = xOther.m_xCameraPosition;
    m_xTransitionStartPos = xOther.m_xTransitionStartPos;
    m_xCurrentOffset = xOther.m_xCurrentOffset;
    m_xPreviousOffset = xOther.m_xPreviousOffset;
    m_xOffsetDelta = xOther.m_xOffsetDelta;
    m_xCollisionPoint = xOther.m_xCollisionPoint;
    m_xCollisionPointCrouching = xOther.m_xCollisionPointCrouching;
    m_xCollisionPointCrouchMoving = xOther.m_xCollisionPointCrouchMoving;
    m_xCollisionPointStanding = xOther.m_xCollisionPointStanding;
    m_xCollisionPointFalling = xOther.m_xCollisionPointFalling;
    m_xCollisionPointProne = xOther.m_xCollisionPointProne;
    m_xCollisionPointIncapacitated = xOther.m_xCollisionPointIncapacitated;
    m_xCollisionPointMounted = xOther.m_xCollisionPointMounted;
    m_xOffsetPeekingRight = xOther.m_xOffsetPeekingRight;
    m_xOffsetPeekingLeft = xOther.m_xOffsetPeekingLeft;
    m_xMoveNormal = xOther.m_xMoveNormal;
    m_xMoveDirection = xOther.m_xMoveDirection;
    m_xEmergedCoverReturnPoint = xOther.m_xEmergedCoverReturnPoint;
    m_xEmergedCoverReturnOrientation = xOther.m_xEmergedCoverReturnOrientation;
    m_xMoveCamEuler = xOther.m_xMoveCamEuler;
    m_xCameraEuler = xOther.m_xCameraEuler;
    m_xNewCameraEuler = xOther.m_xNewCameraEuler;
    m_xCameraOrientation = xOther.m_xCameraOrientation;
} // pdbx: the closing brace's line entry is line 503
// pdbx: overlap: the first line entry of Sniper2_Actor_Camera::Initialise is line 506, but line 506 is the first free one
// match: 0x01765D80
// Sniper2_Actor_Camera::Initialise
void Sniper2_Actor_Camera::Initialise(const Sniper2_Actor_Camera &xOther)
{
    m_uOwnerGuid = xOther.m_uOwnerGuid;
    m_bFirstUpdate = xOther.m_bFirstUpdate;
    m_bInTransition = xOther.m_bInTransition;
    m_bTransitionFirstUpdate = xOther.m_bTransitionFirstUpdate;
    m_eCurrentMode = xOther.m_eCurrentMode;
    m_ePreviousMode = xOther.m_ePreviousMode;
    m_fHeightInterpRate = xOther.m_fHeightInterpRate;
    m_fCollisionInterpInRate = xOther.m_fCollisionInterpInRate;
    m_fCollisionInterpOutRate = xOther.m_fCollisionInterpOutRate;
    m_fDefaultCameraFOV = xOther.m_fDefaultCameraFOV;
    m_fCameraFOV = xOther.m_fCameraFOV;
    m_fCamDistToCollPoint = xOther.m_fCamDistToCollPoint;
    m_fMaxCamHeightIncrease = xOther.m_fMaxCamHeightIncrease;
    m_fPeekAngleLimit = xOther.m_fPeekAngleLimit;
    m_fZoomScale = xOther.m_fZoomScale;
    m_fTransitionTimer = xOther.m_fTransitionTimer;
    m_fMinZoom = xOther.m_fMinZoom;
    m_fMaxZoom = xOther.m_fMaxZoom;
    m_fADSZoom = xOther.m_fADSZoom;
    m_fCurrentZoom = xOther.m_fCurrentZoom;
    m_pxScopeZoomCurve = xOther.m_pxScopeZoomCurve;
    m_pxBinocularsZoomCurve = xOther.m_pxBinocularsZoomCurve;
    m_xCameraDirection = xOther.m_xCameraDirection;
    m_xPreviousCameraDirection = xOther.m_xPreviousCameraDirection;
    m_xPivotOffset = xOther.m_xPivotOffset;
    m_xPivotOffsetCrouching = xOther.m_xPivotOffsetCrouching;
    m_xPivotOffsetStanding = xOther.m_xPivotOffsetStanding;
    m_xPivotOffsetFalling = xOther.m_xPivotOffsetFalling;
    m_xPivotOffsetProne = xOther.m_xPivotOffsetProne;
    m_xPivotOffsetCover = xOther.m_xPivotOffsetCover;
    m_xPivotOffsetPeeking = xOther.m_xPivotOffsetPeeking;
    m_xPivotOffsetMounted = xOther.m_xPivotOffsetMounted;
    m_xPivotOffsetADS = xOther.m_xPivotOffsetADS;
    m_xPivotOffsetADSCrouching = xOther.m_xPivotOffsetADSCrouching;
    m_xPivotOffsetADSStanding = xOther.m_xPivotOffsetADSStanding;
    m_xPivotOffsetADSProne = xOther.m_xPivotOffsetADSProne;
    m_xPivotOffsetIncapacitated = xOther.m_xPivotOffsetIncapacitated;
    m_xCameraOffsetWindow = xOther.m_xCameraOffsetWindow;
    m_xCameraOffset = xOther.m_xCameraOffset;
    m_xCameraOffsetCrouching = xOther.m_xCameraOffsetCrouching;
    m_xCameraOffsetCrouchMoving = xOther.m_xCameraOffsetCrouchMoving;
    m_xCameraOffsetStanding = xOther.m_xCameraOffsetStanding;
    m_xCameraOffsetFalling = xOther.m_xCameraOffsetFalling;
    m_xCameraOffsetProne = xOther.m_xCameraOffsetProne;
    m_xCameraOffsetCover = xOther.m_xCameraOffsetCover;
    m_xCameraOffsetPeeking = xOther.m_xCameraOffsetPeeking;
    m_xCameraOffsetMounted = xOther.m_xCameraOffsetMounted;
    m_xCameraOffsetADS = xOther.m_xCameraOffsetADS;
    m_xCameraOffsetADSCrouching = xOther.m_xCameraOffsetADSCrouching;
    m_xCameraOffsetADSEmergedLeft = xOther.m_xCameraOffsetADSEmergedLeft;
    m_xCameraOffsetADSCrouchMoving = xOther.m_xCameraOffsetADSCrouchMoving;
    m_xCameraOffsetADSStanding = xOther.m_xCameraOffsetADSStanding;
    m_xCameraOffsetADSProne = xOther.m_xCameraOffsetADSProne;
    m_xCameraOffsetIncapacitated = xOther.m_xCameraOffsetIncapacitated;
    m_xCameraPosition = xOther.m_xCameraPosition;
    m_xTransitionStartPos = xOther.m_xTransitionStartPos;
    m_xCollisionPoint = xOther.m_xCollisionPoint;
    m_xCollisionPointCrouching = xOther.m_xCollisionPointCrouching;
    m_xCollisionPointCrouchMoving = xOther.m_xCollisionPointCrouchMoving;
    m_xCollisionPointStanding = xOther.m_xCollisionPointStanding;
    m_xCollisionPointFalling = xOther.m_xCollisionPointFalling;
    m_xCollisionPointProne = xOther.m_xCollisionPointProne;
    m_xCollisionPointIncapacitated = xOther.m_xCollisionPointIncapacitated;
    m_xCollisionPointMounted = xOther.m_xCollisionPointMounted;
    m_xOffsetPeekingRight = xOther.m_xOffsetPeekingRight;
    m_xOffsetPeekingLeft = xOther.m_xOffsetPeekingLeft;
    m_xMoveNormal = xOther.m_xMoveNormal;
    m_xMoveDirection = xOther.m_xMoveDirection;
    m_xEmergedCoverReturnPoint = xOther.m_xEmergedCoverReturnPoint;
    m_xEmergedCoverReturnOrientation = xOther.m_xEmergedCoverReturnOrientation;
    m_xMoveCamEuler = xOther.m_xMoveCamEuler;
    m_xCameraEuler = xOther.m_xCameraEuler;
    m_xNewCameraEuler = xOther.m_xNewCameraEuler;
    m_xCameraOrientation = xOther.m_xCameraOrientation;
} // pdbx: the closing brace's line entry is line 581
// pdbx: overlap: the first line entry of Sniper2_Actor_Camera::~Sniper2_Actor_Camera is line 584, but line 586 is the first free one
// match: 0x01766500
// Sniper2_Actor_Camera::~Sniper2_Actor_Camera
Sniper2_Actor_Camera::~Sniper2_Actor_Camera()
{
} // pdbx: the closing brace's line entry is line 585
// pdbx: overlap: the first line entry of Sniper2_Actor_Camera::SetCurrentMode is line 588, but line 592 is the first free one
// match: 0x01766540
// Sniper2_Actor_Camera::SetCurrentMode
void Sniper2_Actor_Camera::SetCurrentMode(Sniper2_Actor_Camera::Camera_Mode eMode, bool bUseTransition)
{
    Sniper2_ClientEntity_Actor *pxOwnerActor;
    if (m_eCurrentMode != eMode) {
        m_ePreviousMode = m_eCurrentMode;
        m_eCurrentMode = eMode;
        pxOwnerActor = Sniper2_ClientEntity_Actor::FindEntity(m_uOwnerGuid);
        if (m_ePreviousMode == THIRD_PERSON_CAM) {
            if (m_eCurrentMode != THROW_CAM) {
                if (m_ePreviousMode == THROW_CAM && m_eCurrentMode == THIRD_PERSON_CAM) {
                    if (pxOwnerActor != NULL) {
                        if (pxOwnerActor->IsPlayerThrowingGrenadeFromCover()) {
                            InitialiseTransition(bUseTransition);
                        }
                    }
                }
            }
        }
    }
} // pdbx: the closing brace's line entry is line 602
// pdbx: overlap: the first line entry of Sniper2_Actor_Camera::SetCameraEuler is line 605, but line 615 is the first free one
// match: 0x01766620
// Sniper2_Actor_Camera::SetCameraEuler
void Sniper2_Actor_Camera::SetCameraEuler(const Asura_Euler_3 &xEuler)
{
    m_xNewCameraEuler = xEuler;
} // pdbx: the closing brace's line entry is line 607
// pdbx: overlap: the first line entry of Sniper2_Actor_Camera::SetDirectionToOrientTo is line 610, but line 622 is the first free one
// match: 0x01766680
// Sniper2_Actor_Camera::SetDirectionToOrientTo
void Sniper2_Actor_Camera::SetDirectionToOrientTo(const Asura_Vector_3 &xDirection)
{
    m_xMoveDirection = xDirection;
    Asura_Matrix_3x3 xOri;
    Asura_Maths::OrientationFromDirection(xOri, xDirection);
    Asura_Euler_3 xOriEuler;
    xOriEuler.FromMatrix(xOri);
    m_xMoveCamEuler.x = xOriEuler.x;
    m_xMoveCamEuler.y = xOriEuler.y;
    m_xMoveCamEuler.z = xOriEuler.z;
} // pdbx: the closing brace's line entry is line 617
// pdbx: overlap: the first line entry of Sniper2_Actor_Camera::SetZoomScale is line 620, but line 636 is the first free one
// match: 0x01766850
// Sniper2_Actor_Camera::SetZoomScale
void Sniper2_Actor_Camera::SetZoomScale(const float fZoomScale, bool bInstant)
{
    m_fZoomScale = fZoomScale;
    if (bInstant) {
        m_fCurrentZoom = GetZoomFromScale();
    }
} // pdbx: the closing brace's line entry is line 626
// pdbx: overlap: the first line entry of Sniper2_Actor_Camera::GetCurrentZoom is line 629, but line 646 is the first free one
// match: 0x017668D0
// Sniper2_Actor_Camera::GetCurrentZoom
float Sniper2_Actor_Camera::GetCurrentZoom() const
{
    return m_fCurrentZoom;
} // pdbx: the closing brace's line entry is line 631
// pdbx: overlap: the first line entry of Sniper2_Actor_Camera::GetCamHeightFactor is line 634, but line 653 is the first free one
// match: 0x01766910
// Sniper2_Actor_Camera::GetCamHeightFactor
float Sniper2_Actor_Camera::GetCamHeightFactor() const
{
    float fHeightFactor;
    fHeightFactor = Asura_Maths::Sine(m_xCameraEuler.x);
    return fHeightFactor;
} // pdbx: the closing brace's line entry is line 638
// pdbx: overlap: the first line entry of Sniper2_Actor_Camera::SetCameraDirection is line 642, but line 662 is the first free one
// match: 0x017669E0
// Sniper2_Actor_Camera::SetCameraDirection
void Sniper2_Actor_Camera::SetCameraDirection(const Asura_Vector_3 &xDirection)
{
    if (m_bFirstUpdate) {
        InitialiseCameraDirection(xDirection);
        return;
    }
    m_xCameraDirection = xDirection;
} // pdbx: the closing brace's line entry is line 652
// pdbx: overlap: the first line entry of Sniper2_Actor_Camera::InitialiseCameraDirection is line 655, but line 673 is the first free one
// match: 0x01766A60
// Sniper2_Actor_Camera::InitialiseCameraDirection
void Sniper2_Actor_Camera::InitialiseCameraDirection(const Asura_Vector_3 &xDirection)
{
    m_xCameraDirection = xDirection;
    m_xPreviousCameraDirection = xDirection;
} // pdbx: the closing brace's line entry is line 658
// pdbx: overlap: the first line entry of Sniper2_Actor_Camera::PostSetCamera is line 661, but line 681 is the first free one
// match: 0x01766AD0
// Sniper2_Actor_Camera::PostSetCamera
void Sniper2_Actor_Camera::PostSetCamera()
{
    m_xPreviousCameraDirection = m_xCameraDirection;
} // pdbx: the closing brace's line entry is line 663
// pdbx: overlap: the first line entry of Sniper2_Actor_Camera::AddConsoleCmdsAndVars is line 666, but line 688 is the first free one
// match: 0x01766B30
// Sniper2_Actor_Camera::AddConsoleCmdsAndVars
void Sniper2_Actor_Camera::AddConsoleCmdsAndVars()
{
    Asura_CommandConsole::AddCmd(L"Player.SetCameraGuid", Sniper2_Actor_Camera::Cmd_SetCameraGuid);
    Asura_CommandConsole::AddCmd(L"Player.UseRemoteCamera", Sniper2_Actor_Camera::Cmd_UseRemoteCamera);
    Asura_CommandConsole::AddVar(L"Player.AdjustAimForOffset", &dvs_bSniper2_AdjustAimForOffset);
    Asura_CommandConsole::AddVar(L"Player.UsedEmergedCamForPeek", &dvs_bSniper2_UseEmergedForPeek);
    Asura_CommandConsole::AddVar(L"Player.AdjustAimMinRange", &dvs_fSniper2_AdjustAimMinRange, 0.0f, 100.0f);
    Asura_CommandConsole::AddVar(L"Player.NearClipSafety.HalfWidth", &dvs_fSniper2_NearClipSafety_HalfWidth, 0.0f, 100.0f);
    Asura_CommandConsole::AddVar(L"Player.NearClipSafety.HalfHeight", &dvs_fSniper2_NearClipSafety_HalfHeight, 0.0f, 100.0f);
    Asura_CommandConsole::AddVar(L"Player.NearClipSafety.Depth", &dvs_fSniper2_NearClipSafety_Depth, 0.0f, 100.0f);
    Asura_CommandConsole::AddVar(L"Player.CameraDebug", &dvs_bSniper2_CameraDebug);
    Asura_CommandConsole::AddVar(L"Player.Camera.CollisionRadius", &dvs_fCameraCollisionRadius, 0.0f, 100.0f);
    Asura_CommandConsole::AddVar(L"Player.Camera.CollisionFloor", &dvs_fCameraCollisionFloor, 0.0f, 100.0f);
    Asura_CommandConsole::AddVar(L"Player.Camera.CollisionFloorMinRadius", &dvs_fCameraCollisionFloorMinRadius, 0.0f, 100.0f);
} // pdbx: the closing brace's line entry is line 681
// pdbx: overlap: the first line entry of Sniper2_Actor_Camera::Update is line 684, but line 706 is the first free one
// match: 0x01766D10
// Sniper2_Actor_Camera::Update
void Sniper2_Actor_Camera::Update()
{
    // pdbx: partial lift (68 of 550 instructions unrecognised)
    Sniper2_ClientEntity_Actor *pxOwnerActor;
    float fADSZoom;
    Asura_Vector_3 xOwnerPos;
    float fMaxZoom;
    float fMinZoom;
    const Sniper2_Inventory_System *pxInvSys;
    const Sniper2_InventoryWeapon_RangedWeapon *pxWeapon;
    Asura_Euler_3 xFlattenedEuler;
    static unsigned char ucIgnore;
    float fDist;
    pxOwnerActor = Sniper2_ClientEntity_Actor::FindEntity(m_uOwnerGuid);
    if (pxOwnerActor == NULL) {
        return;
    }
    if (m_bFirstUpdate) {
        // unrec +0x0058: mov ecx, dword ptr [eax + 4]
        // unrec +0x005B: mov edx, dword ptr [ecx + 8]
        // unrec +0x0061: mov ecx, dword ptr [eax + 4]
        // unrec +0x0064: mov eax, dword ptr [ecx + 8]
        // unrec +0x006A: lea ecx, [ecx + eax + 4]
        // unrec +0x0071: mov edx, dword ptr [eax + edx + 4]
        // unrec +0x0077: mov eax, dword ptr [edx + 8]
        // unrec +0x007A: call eax
        // unrec +0x0083: mov ecx, eax
        // unrec +0x0085: call 0xaeef1e
        // unrec +0x008A: push ecx
        // unrec +0x008B: fstp dword ptr [esp]
        // unrec +0x0097: call 0xadf302
        Asura_Matrix_3x3 xActorOri;
        xFlattenedEuler.ToMatrix(xActorOri);
        InitialiseCameraDirection(Asura_Vector_3(xActorOri.e13, xActorOri.e23, xActorOri.e33));
    }
    Asura_Matrix_3x3 xAimOri;
    Asura_Maths::OrientationFromDirection(xAimOri, m_xCameraDirection);
    Asura_Euler_3 xCamEuler;
    xCamEuler.FromMatrix(xAimOri);
    m_xNewCameraEuler.x = xCamEuler.x;
    m_xNewCameraEuler.y = xCamEuler.y;
    m_xNewCameraEuler.z = xCamEuler.z;
    fMaxZoom = m_fDefaultCameraFOV;
    fMinZoom = m_fDefaultCameraFOV;
    fADSZoom = m_fDefaultCameraFOV;
    pxInvSys = pxOwnerActor->GetInventorySystem();
    if (pxInvSys != NULL) {
    } else {
    }
    pxWeapon = NULL;
    if (pxWeapon != NULL) {
        fMinZoom = pxWeapon->GetWeaponZoomMin();
        fMaxZoom = pxWeapon->GetWeaponZoomMax();
        fADSZoom = pxWeapon->GetWeaponZoomADS();
    }
    if (fMaxZoom != m_fMaxZoom) {
        m_fMaxZoom = fMaxZoom;
        m_fMinZoom = fMinZoom;
        m_fADSZoom = fADSZoom;
        m_fCurrentZoom = fMinZoom;
    }
    if (m_bInTransition) {
        TransitionCameraModes(*pxOwnerActor);
    }
    if (!m_bInTransition) {
        if (GetCurrentMode() <= THROW_CAM) {
            // unrec +0x0287: jmp dword ptr [eax*4 + 0x17675c0]
            UpdateThirdPerson(*pxOwnerActor);
            // unrec +0x029A: jmp 0x1767015
            UpdateFirstPerson(*pxOwnerActor);
            // unrec +0x02A8: jmp 0x1767015
            UpdateADSCam(*pxOwnerActor);
        } else {
            ASURA_ASSERT(false, "Sniper2_Actor_Camera::Update() - Unhandled Camera mode");
        }
        m_bFirstUpdate = false;
    }
    if (pxOwnerActor->GetCoverState(false) != SNIPER2_COVER_END_RIGHT) {
        if (pxOwnerActor->GetCoverState(false) != SNIPER2_COVER_END_LEFT) {
            if (pxOwnerActor->GetCoverState(false) != SNIPER2_COVER_FACE_MIDDLE) {
                if (pxOwnerActor->GetCoverState(false) != SNIPER2_COVER_FACE_LEFT) {
                    if (pxOwnerActor->GetCoverState(false) == SNIPER2_COVER_FACE_RIGHT) {
                        // unrec +0x035A: mov ecx, dword ptr [eax + 4]
                        // unrec +0x035D: mov edx, dword ptr [ecx + 8]
                        // unrec +0x0363: mov ecx, dword ptr [eax + 4]
                        // unrec +0x0366: mov eax, dword ptr [ecx + 8]
                        // unrec +0x036C: lea ecx, [ecx + eax + 4]
                        // unrec +0x0373: mov edx, dword ptr [eax + edx + 4]
                        // unrec +0x0379: mov eax, dword ptr [edx + 4]
                        // unrec +0x037C: call eax
                        // unrec +0x0385: push eax
                        // unrec +0x038F: call 0xae681e
                    }
                    m_bOffsetWasEmerged = m_bOffsetEmerged;
                    m_bOffsetEmerged = false;
                    // unrec +0x03B3: mov ecx, dword ptr [eax + 4]
                    // unrec +0x03B6: mov edx, dword ptr [ecx + 8]
                    // unrec +0x03BC: mov ecx, dword ptr [eax + 4]
                    // unrec +0x03BF: mov eax, dword ptr [ecx + 8]
                    // unrec +0x03C5: lea ecx, [ecx + eax + 4]
                    // unrec +0x03CC: mov edx, dword ptr [eax + edx + 4]
                    // unrec +0x03D2: mov eax, dword ptr [edx + 4]
                    // unrec +0x03D5: call eax
                    // unrec +0x03DE: push eax
                    // unrec +0x03E5: call 0xb0a4b2
                    if (!pxOwnerActor->IsReturningToCover()) {
                        if (!pxOwnerActor->IsEmergedFromCover()) {
                            if (pxOwnerActor->IsEmergingFromCover()) {
                                xOwnerPos = m_xCoverRestPoint;
                                m_bOffsetEmerged = true;
                            }
                            m_xPreviousOffset = m_xCurrentOffset;
                            m_xCurrentOffset = m_xCameraOrientation.ApplyTranspose(m_xCameraPosition - xOwnerPos);
                            // unrec +0x049D: fxch st(1)
                            // unrec +0x049F: fucompi st(1)
                            // unrec +0x04A1: fstp st(0)
                            // unrec +0x04A3: lahf
                            // unrec +0x04A4: test ah, 0x44
                            // unrec +0x04A7: jnp 0x17671e8
                            m_xOffsetDelta = m_xCurrentOffset - m_xPreviousOffset;
                            // unrec +0x04D6: jmp 0x17671f6
                            m_xOffsetDelta.Zero();
                            if (dvs_bSniper2_AdjustAimForOffset) {
                                if (pxOwnerActor->GetCurrentWeapon() && !m_bIsFollowCam && !m_bIsRemoteCam) {
                                    // unrec +0x0547: fxch st(1)
                                    // unrec +0x0549: fcompi st(1)
                                    // unrec +0x054B: fstp st(0)
                                    // unrec +0x054D: jbe 0x1767449
                                    if (!m_bOffsetEmerged) {
                                        if (!m_bOffsetWasEmerged) {
                                            if (m_fPreviousCameraFOV != m_fCameraFOV) {
                                                Asura_Vector_3 xTargetPos(pxOwnerActor->GetCurrentWeapon()->GetTargetPosition());
                                                if (dvs_bSniper2_CameraDebug) {
                                                    Asura_DebugLineRender::AddSphere(xTargetPos, 0.25f, 0xFFFFFFFF, 16u, 8u);
                                                }
                                                xTargetPos -= GetCameraPosition();
                                                xTargetPos = GetCameraOrientation().ApplyTranspose(xTargetPos);
                                                fDist = Asura_Maths::Max<float>(xTargetPos.z, dvs_fSniper2_AdjustAimMinRange);

                                                if (0.699999988f > Asura_Maths::Abs(m_xOffsetDelta.y / fDist)) {
                                                    if (0.699999988f > Asura_Maths::Abs(m_xOffsetDelta.x / fDist)) {
                                                        m_xCameraEuler.x = Asura_Maths::ArcSine(m_xOffsetDelta.y / fDist) + m_xCameraEuler.x;
                                                        m_xCameraEuler.y = m_xCameraEuler.y - Asura_Maths::ArcSine(m_xOffsetDelta.x / fDist);
                                                        m_xCameraEuler.ToMatrix(m_xCameraOrientation);
                                                        m_xCameraDirection = m_xCameraOrientation.GetColumn2();
                                                    }
                                                }
                                            }
                                        }
                                        m_fPreviousCameraFOV = m_fCameraFOV;
                                        UpdateScopePinchFOV();
                                        if (dvs_bSniper2_CameraDebug) {
                                            Asura_DebugLineRender::AddAxis(GetCameraPosition(), GetCameraOrientation(), 1.0f, 1.0f);
                                            // unrec +0x0794: mov ecx, dword ptr [eax + 4]
                                            // unrec +0x0797: mov edx, dword ptr [ecx + 8]
                                            // unrec +0x079D: mov ecx, dword ptr [eax + 4]
                                            // unrec +0x07A0: mov eax, dword ptr [ecx + 8]
                                            // unrec +0x07A6: lea ecx, [ecx + eax + 4]
                                            // unrec +0x07AD: mov edx, dword ptr [eax + edx + 4]
                                            // unrec +0x07B3: mov eax, dword ptr [edx + 8]
                                            // unrec +0x07B6: call eax
                                            // unrec +0x07BF: push eax
                                            // unrec +0x07C3: mov edx, dword ptr [ecx + 4]
                                            // unrec +0x07C6: mov eax, dword ptr [edx + 8]
                                            // unrec +0x07CC: mov edx, dword ptr [ecx + 4]
                                            // unrec +0x07CF: mov ecx, dword ptr [edx + 8]
                                            // unrec +0x07D5: lea ecx, [edx + ecx + 4]
                                            // unrec +0x07DC: mov eax, dword ptr [edx + eax + 4]
                                            // unrec +0x07E2: mov edx, dword ptr [eax + 4]
                                            // unrec +0x07E5: call edx
                                            // unrec +0x07EE: push eax
                                            // unrec +0x07EF: call 0xaf3a91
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
} // pdbx: the closing brace's line entry is line 830
// pdbx: overlap: the first line entry of Sniper2_Actor_Camera::UpdateCameraOri is line 833, but line 892 is the first free one
// match: 0x01767A00
// Sniper2_Actor_Camera::UpdateCameraOri
void Sniper2_Actor_Camera::UpdateCameraOri(Asura_Euler_3 &xNewEuler, float fInterpRate)
{
    float fDiffYAxis;
    m_xCameraEuler.x = Asura_Maths::Lerp(m_xCameraEuler.x, xNewEuler.x, fInterpRate);
    fDiffYAxis = xNewEuler.y - m_xCameraEuler.y;
    if (fDiffYAxis > Pi) {
        fDiffYAxis = fDiffYAxis - Pi * 2.0f;
    } else {
        if (-Pi > fDiffYAxis) {
            fDiffYAxis = Pi * 2.0f + fDiffYAxis;
        }
    }
    m_xCameraEuler.y = Asura_Maths::Lerp(0.0f, fDiffYAxis, fInterpRate) + m_xCameraEuler.y;
    if (m_xCameraEuler.y > Pi) {
        m_xCameraEuler.y = m_xCameraEuler.y - Pi * 2.0f;
    } else {
        if (-Pi > m_xCameraEuler.y) {
            m_xCameraEuler.y = Pi * 2.0f + m_xCameraEuler.y;
        }
    }
    m_xCameraEuler.ToMatrix(m_xCameraOrientation);
} // pdbx: the closing brace's line entry is line 863
// pdbx: overlap: the first line entry of Sniper2_Actor_Camera::SetEmergedReturnPosAndOri is line 867, but line 917 is the first free one
// match: 0x01767DB0
// Sniper2_Actor_Camera::SetEmergedReturnPosAndOri
void Sniper2_Actor_Camera::SetEmergedReturnPosAndOri(const Asura_Vector_3 &xReturnPos, const Asura_Matrix_3x3 &xReturnOri)
{
    m_xEmergedCoverReturnPoint = xReturnPos;
    m_xEmergedCoverReturnOrientation = xReturnOri;
} // pdbx: the closing brace's line entry is line 870
// pdbx: overlap: the first line entry of Sniper2_Actor_Camera::UpdateThirdPerson is line 873, but line 925 is the first free one
// match: 0x01767E30
// Sniper2_Actor_Camera::UpdateThirdPerson
void Sniper2_Actor_Camera::UpdateThirdPerson(const Sniper2_ClientEntity_Actor &xOwnerActor)
{
    // pdbx: partial lift (41 of 1213 instructions unrecognised)
    float fAllowedDistance;
    bool bCanEmergeSide;
    bool bNearTransition;
    float fHeightIncrease;
    float fTimeSlice;

    float fHeightInterp;
    bool bUseSpecialCollisionPoint;
    float fHeightFactor;
    const Asura_Vector_3 &xActorPos = xOwnerActor.GetCurrentPosition();
    Sniper2_InventoryWeapon_RangedWeapon *pxWeapon;
    Sniper2_CoverState eEmerge;
    float fDiff;
    float fServerTime;
    float fSpeed;
    float fSpeedScale;
    float fSpeedPercentage;
    float fBobX;
    float fFOVAdjust;
    float fBobY;
    float fZOffset;
    float fFOVScale;
    float fMaxAdjustFOV;
    // unrec +0x0026: mov ecx, dword ptr [eax + 4]
    Asura_Euler_3 xFlattenedEuler(xOwnerActor.GetCurrentOrientation().Heading(), 0.0f, 0.0f);




















    Asura_Matrix_3x3 xActorOri;
    xFlattenedEuler.ToMatrix(xActorOri);
    fTimeSlice = Asura_Timers::GetGameTimeSlice();
    m_xCameraEuler = m_xNewCameraEuler;
    if (m_bIsRemoteCam) {
        Asura_Vector_3 xLookDirection;
        xOwnerActor.GetLookDirection(xLookDirection);
        SetCameraDirection(xLookDirection);
    }
    if (!m_bIsFollowCam) {
        if (m_bIsRemoteCam) {
            UpdateCameraOri(m_xCameraEuler, 0.400000006f);
        } else {
            m_xCameraEuler.ToMatrix(m_xCameraOrientation);
        }
        fHeightInterp = Asura_Maths::ClampToRange<float>(m_fHeightInterpRate * fTimeSlice, 0.0f, 1.0f);
        Asura_Vector_3 xTargetCamOffset(0.0f, 0.0f, 0.0f);
        Asura_Vector_3 xTargetPivot(0.0f, 0.0f, 0.0f);
        Asura_Vector_3 xTargetCollision(0.0f, 0.0f, 0.0f);
        if (xOwnerActor.GetMoveTestsHandler()) {
            bCanEmergeSide = xOwnerActor.GetMoveTestsHandler()->IsSideEmergePossible();
            bUseSpecialCollisionPoint = false;
            Asura_Vector_3 xPeekCollision(0.0f, 0.0f, 0.0f);
            pxWeapon = xOwnerActor.GetCurrentWeaponNoBinos();
            if (pxWeapon != NULL) {
                m_xCameraOffsetADSCrouching = pxWeapon->GetADSCrouchOffset();
                m_xCameraOffsetADSEmergedLeft = pxWeapon->GetADSEmergedLeftOffset();
            }
            if (xOwnerActor.IsEmergedFromCover()) {
                m_bEmergedRight = xOwnerActor.IsEmergedRight();
                m_bEmergedTop = xOwnerActor.IsEmergedTop();
            } else {
                if (xOwnerActor.IsEmergingFromCover()) {
                    eEmerge = xOwnerActor.GetCoverState(true);
                    if (eEmerge != SNIPER2_COVER_END_RIGHT && eEmerge != SNIPER2_COVER_EMERGED_RIGHT) {
                    } else {
                    }
                    m_bEmergedRight = true;
                    if (eEmerge != SNIPER2_COVER_END_RIGHT) {
                        if (eEmerge == SNIPER2_COVER_END_LEFT && eEmerge != SNIPER2_COVER_EMERGED_TOP) {
                        } else {
                        }
                        m_bEmergedTop = true;
                        if (!m_bJustReturnedToCover) {
                            if (!xOwnerActor.IsReturningToCover()) {
                                if (!xOwnerActor.IsEmergedFromCover()) {
                                    bNearTransition = xOwnerActor.IsEmergingFromCover();
                                    if (xOwnerActor.IsMounted()) {
                                        xTargetCamOffset = m_xCameraOffsetMounted;
                                        xTargetPivot = m_xPivotOffsetMounted;
                                        xTargetCollision = m_xCollisionPointMounted;
                                    } else {
                                        if (xOwnerActor.IsProned()) {
                                            xTargetCamOffset = m_xCameraOffsetProne;
                                            xTargetPivot = m_xPivotOffsetProne;
                                            xTargetCollision = m_xCollisionPointProne;
                                        } else {
                                            if (xOwnerActor.IsAtEndOfCover()) {
                                                if (!bCanEmergeSide) {
                                                    if (bNearTransition && !m_bEmergedTop) {
                                                        xTargetCollision = m_xCollisionPointCrouching;
                                                        if (dvs_bSniper2_UseEmergedForPeek) {
                                                            bUseSpecialCollisionPoint = true;
                                                            if (!xOwnerActor.IsFacingLeftInCover()) {
                                                                if (bNearTransition && !m_bEmergedRight) {
                                                                    xPeekCollision = m_xOffsetPeekingLeft;
                                                                    xTargetCamOffset = m_xCameraOffsetADSEmergedLeft + m_xOffsetPeekingLeft;
                                                                    xTargetPivot = m_xPivotOffsetADSCrouching + m_xOffsetPeekingLeft;
                                                                } else {
                                                                    if (!xOwnerActor.IsFacingRightInCover()) {
                                                                        if (bNearTransition && m_bEmergedRight) {
                                                                            xPeekCollision = m_xOffsetPeekingRight;
                                                                            xTargetCamOffset = m_xCameraOffsetADSCrouching + m_xOffsetPeekingRight;
                                                                            xTargetPivot = m_xPivotOffsetADSCrouching + m_xOffsetPeekingRight;
                                                                        }
                                                                        // unrec +0x0619: jmp 0x17684c6
                                                                        xTargetCamOffset = m_xCameraOffsetPeeking;
                                                                        xTargetPivot = m_xPivotOffsetPeeking;
                                                                        if (!xOwnerActor.IsFacingLeftInCover()) {
                                                                            if (bNearTransition && !m_bEmergedRight) {
                                                                                xTargetCamOffset.x = -xTargetCamOffset.x;
                                                                                xTargetPivot.x = -xTargetPivot.x;
                                                                            }
                                                                            // unrec +0x0696: jmp 0x1768733
                                                                            if (xOwnerActor.IsInCover(false)) {
                                                                                if (!xOwnerActor.IsPlayerThrowingGrenadeFromCover()) {
                                                                                    xTargetCollision = m_xCollisionPointCrouching;
                                                                                    xTargetCamOffset = m_xCameraOffsetADSCrouching;
                                                                                    xTargetPivot = m_xPivotOffsetADSCrouching;
                                                                                    if (xOwnerActor.IsAimingOverLedge()) {
                                                                                        xTargetCamOffset += m_xCameraOffsetWindow;
                                                                                    }
                                                                                } else {
                                                                                    if (xOwnerActor.IsPlayingFallMove()) {
                                                                                        m_xCameraOffsetFalling.y = m_fFallHeightOffset;
                                                                                        m_xPivotOffsetFalling.y = m_fFallHeightOffset;
                                                                                        m_xCollisionPointFalling.y = m_fFallHeightOffset;
                                                                                        xTargetCamOffset = m_xCameraOffsetFalling;
                                                                                        xTargetPivot = m_xPivotOffsetFalling;
                                                                                        xTargetCollision = m_xCollisionPointFalling;
                                                                                    } else {
                                                                                        if (xOwnerActor.IsIncapacitated()) {
                                                                                            xTargetCamOffset = m_xCameraOffsetIncapacitated;
                                                                                            xTargetPivot = m_xPivotOffsetIncapacitated;
                                                                                            xTargetCollision = m_xCollisionPointIncapacitated;
                                                                                        } else {
                                                                                            if (xOwnerActor.IsCrouching()) {
                                                                                                if (!xOwnerActor.GetMovementSpeed()) {
                                                                                                    if (xOwnerActor.GetGroundType() == Sniper2_Actor_PhysicsObjectHandler::GT_ON_STAIRS) {
                                                                                                        xTargetCamOffset = m_xCameraOffsetCrouchMoving;
                                                                                                        xTargetPivot = m_xPivotOffsetCrouching;
                                                                                                        xTargetCollision = m_xCollisionPointCrouchMoving;
                                                                                                    } else {
                                                                                                        xTargetCamOffset = m_xCameraOffsetCrouching;
                                                                                                        xTargetPivot = m_xPivotOffsetCrouching;
                                                                                                        xTargetCollision = m_xCollisionPointCrouching;
                                                                                                    }
                                                                                                    // unrec +0x08C5: jmp 0x1768733
                                                                                                    xTargetCamOffset = m_xCameraOffsetStanding;
                                                                                                    xTargetPivot = m_xPivotOffsetStanding;
                                                                                                    xTargetCollision = m_xCollisionPointStanding;
                                                                                                    if (m_eCurrentMode == THROW_CAM) {
                                                                                                        if (xOwnerActor.IsStandUp()) {
                                                                                                            xTargetCamOffset = m_xCameraOffsetThrow;
                                                                                                            xTargetPivot = m_xPivotOffsetThrow;
                                                                                                            xTargetCollision = m_xCollisionPointStanding;
                                                                                                        } else {
                                                                                                            if (xOwnerActor.IsProned()) {
                                                                                                                xTargetCamOffset = m_xCameraOffsetThrowProne;
                                                                                                                xTargetPivot = m_xPivotOffsetThrowProne;
                                                                                                                xTargetCollision = m_xCollisionPointProne;
                                                                                                            } else {
                                                                                                                if (xOwnerActor.IsEmergedFromCover()) {
                                                                                                                    xTargetCamOffset = m_xCameraOffsetThrowCrouch;
                                                                                                                    xTargetPivot = m_xPivotOffsetThrowCrouch;
                                                                                                                } else {
                                                                                                                    xTargetCamOffset += m_xCameraOffsetThrowCrouch - m_xCameraOffsetCrouching;
                                                                                                                    xTargetPivot += m_xPivotOffsetThrowCrouch - m_xPivotOffsetCrouching;
                                                                                                                }
                                                                                                            }
                                                                                                        }
                                                                                                    }
                                                                                                    if (xOwnerActor.IsEmergingFromCover()) {
                                                                                                        // unrec +0x0A7A: mov edx, dword ptr [ecx + 4]
                                                                                                        // unrec +0x0A7D: mov eax, dword ptr [edx + 8]
                                                                                                        // unrec +0x0A83: lea ecx, [ecx + eax + 4]
                                                                                                        // unrec +0x0A87: call 0xb1e68d
                                                                                                        // unrec +0x0A8C: mov ecx, eax
                                                                                                        // unrec +0x0A8E: call 0xb006b0
                                                                                                        // unrec +0x0A9F: mov edx, dword ptr [ecx + 4]
                                                                                                        // unrec +0x0AA2: mov eax, dword ptr [edx + 8]
                                                                                                        // unrec +0x0AA8: lea ecx, [ecx + eax + 4]
                                                                                                        // unrec +0x0AAC: call 0xb1e68d
                                                                                                        // unrec +0x0AB1: mov ecx, eax
                                                                                                        // unrec +0x0AB3: call 0xb1e827
                                                                                                    }
                                                                                                    if (xOwnerActor.GetMovementSpeed() == SNIPER2_MOVESPEED_FAST) {
                                                                                                        fServerTime = Asura_Timers::GetServerAbsoluteTime();
                                                                                                        Asura_Vector_3 xActorVelocity(Asura_Maths::ZeroVector3);
                                                                                                        xOwnerActor.GetVelocityFromAnimation(xActorVelocity);
                                                                                                        fSpeed = xActorVelocity.Magnitude();
                                                                                                        fDiff = m_fMaxRunSpeed - m_fMinRunSpeed;
                                                                                                        if (fSpeed > m_fMaxRunSpeed) {
                                                                                                            fSpeed = m_fMaxRunSpeed;
                                                                                                        }
                                                                                                        if (fSpeed > m_fMinRunSpeed) {
                                                                                                            fSpeedScale = 100.0f / fDiff;
                                                                                                            fSpeedPercentage = (fSpeed - m_fMinRunSpeed) * fSpeedScale;
                                                                                                            fBobX = m_fSprintBOBAmountX * fSpeedPercentage;
                                                                                                            fBobY = m_fSprintBOBAmountY * fSpeedPercentage;
                                                                                                            Asura_Vector_3 xBobVector(Asura_Maths::ZeroVector3);
                                                                                                            xBobVector.x = Asura_Maths::Sine(fServerTime * 1.5f * Asura_Maths::Deg360) * -fBobX;
                                                                                                            // unrec +0x0C64: fstp dword ptr [esp]
                                                                                                            // unrec +0x0C67: call 0x1767800
                                                                                                            // unrec +0x0C6F: fmul dword ptr [ebp - 0x544]
                                                                                                            // unrec +0x0C75: fstp dword ptr [ebp - 0x184]
                                                                                                            fZOffset = m_fSprintBOBAmountZ * fSpeedPercentage;
                                                                                                            xBobVector.z = xBobVector.z - fZOffset;
                                                                                                            fFOVAdjust = 0.0f;
                                                                                                            m_fSprintBOBFOVDelayTimer = Asura_Timers::GetGameTimeSlice() + m_fSprintBOBFOVDelayTimer;
                                                                                                            if (m_fSprintBOBFOVDelayTimer > m_fSprintBOBFOVDelay) {
                                                                                                                m_fSprintBOBFOVTimer = Asura_Timers::GetGameTimeSlice() + m_fSprintBOBFOVTimer;
                                                                                                                if (m_fSprintBOBFOVTimer >= m_fSprintBOBFOVTimeIn) {
                                                                                                                    m_fSprintBOBFOVTimer = m_fSprintBOBFOVTimeIn;
                                                                                                                }
                                                                                                                fFOVScale = 100.0f / m_fSprintBOBFOVTimeIn * m_fSprintBOBFOVTimer;
                                                                                                                fFOVAdjust = m_fSprintBOBFOVPinch * fFOVScale;
                                                                                                            }
                                                                                                            m_fCameraFOV = m_fCameraFOV - m_fLastSprintBOBFOVAdjust;
                                                                                                            m_fCameraFOV = m_fCameraFOV + fFOVAdjust;
                                                                                                            m_fLastSprintBOBFOVAdjust = fFOVAdjust;
                                                                                                            m_xCameraOffset -= m_xLastCameraOffset;
                                                                                                            m_xCameraOffset.Lerp(m_xSprintCameraOffset, fHeightInterp);
                                                                                                            m_xCameraOffset += xBobVector;
                                                                                                            m_xLastCameraOffset = xBobVector;
                                                                                                        }
                                                                                                    } else {
                                                                                                        m_xCameraOffset.Lerp(xTargetCamOffset, fHeightInterp);
                                                                                                        m_xPivotOffset.Lerp(xTargetPivot, fHeightInterp);
                                                                                                        m_xCollisionPoint.Lerp(xTargetCollision, fHeightInterp);
                                                                                                        m_xLastCameraOffset.Zero();
                                                                                                        if (m_fLastSprintBOBFOVAdjust > 0.0f) {
                                                                                                            fMaxAdjustFOV = 0.5f;
                                                                                                            fFOVAdjust = m_fLastSprintBOBFOVAdjust - Asura_Timers::GetGameTimeSlice() * fMaxAdjustFOV;
                                                                                                            m_fCameraFOV = m_fCameraFOV - m_fLastSprintBOBFOVAdjust;
                                                                                                            m_fCameraFOV = m_fCameraFOV + fFOVAdjust;
                                                                                                            m_fLastSprintBOBFOVAdjust = fFOVAdjust;
                                                                                                        } else {
                                                                                                            m_fLastSprintBOBFOVAdjust = 0.0f;
                                                                                                            m_fSprintBOBFOVDelayTimer = 0.0f;
                                                                                                            m_fSprintBOBFOVTimer = 0.0f;
                                                                                                        }
                                                                                                    }
                                                                                                    Asura_Vector_3 xPivotPoint;
                                                                                                    m_bJustReturnedToCover = xOwnerActor.IsReturningToCover();
                                                                                                    if (bNearTransition && !m_bEmergedTop && m_eCurrentMode != THROW_CAM) {
                                                                                                        xPivotPoint = m_xEmergedCoverReturnPoint + m_xPivotOffset * m_xEmergedCoverReturnOrientation;
                                                                                                    } else {
                                                                                                        xPivotPoint = xActorPos + m_xPivotOffset * xActorOri;
                                                                                                    }
                                                                                                    fHeightFactor = GetCamHeightFactor();
                                                                                                    Asura_Vector_3 xCamOffsetTemp(m_xCameraOffset);
                                                                                                    fHeightIncrease = m_fMaxCamHeightIncrease * fHeightFactor;
                                                                                                    xCamOffsetTemp.y = xCamOffsetTemp.y + fHeightIncrease;
                                                                                                    Asura_Vector_3 xPivotToOffset = xCamOffsetTemp - m_xPivotOffset;
                                                                                                    Asura_Vector_3 xDesiredOffsetPos = xPivotPoint + xPivotToOffset * m_xCameraOrientation;
                                                                                                    if (m_bFirstUpdate) {
                                                                                                        m_xCameraPosition = xDesiredOffsetPos;
                                                                                                    }
                                                                                                    Asura_Vector_3 xFlatDirection(m_xCameraDirection);
                                                                                                    xFlatDirection.y = 0.0f;
                                                                                                    Asura_Matrix_3x3 xOrientationAboutY;
                                                                                                    Asura_Maths::OrientationFromDirection(xOrientationAboutY, xFlatDirection);
                                                                                                    Asura_Vector_3 xCollisionPoint = xActorPos + m_xCollisionPoint * xOrientationAboutY;
                                                                                                    if (bUseSpecialCollisionPoint) {
                                                                                                        if (!xOwnerActor.IsReturningToCover()) {
                                                                                                            if (!xOwnerActor.IsEmergingFromCover()) {
                                                                                                                if (xOwnerActor.IsEmergedFromCover()) {
                                                                                                                    xCollisionPoint = m_xEmergedCoverReturnPoint + xPeekCollision * m_xEmergedCoverReturnOrientation + m_xCollisionPoint * xOrientationAboutY;
                                                                                                                } else {
                                                                                                                    xCollisionPoint = xActorPos + xPeekCollision * xActorOri + m_xCollisionPoint * xOrientationAboutY;
                                                                                                                }
                                                                                                                if (dvs_bSniper2_CameraDebug) {
                                                                                                                    Asura_DebugLineRender::AddAxis(xPivotPoint, xActorOri, 1.0f, 1.0f);
                                                                                                                    Asura_DebugLineRender::AddAxis(xCollisionPoint, xOrientationAboutY, 1.0f, 1.0f);
                                                                                                                }

                                                                                                                Asura_Vector_3 xCollisionDirection;
                                                                                                                UpdatePhysics(xOwnerActor, xCollisionPoint, xDesiredOffsetPos, xCollisionDirection, fAllowedDistance);
                                                                                                                InterpolatePosition(xCollisionPoint, xCollisionDirection, xDesiredOffsetPos, fAllowedDistance);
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
        }
    }
} // pdbx: the closing brace's line entry is line 1227
// pdbx: overlap: the first line entry of Sniper2_Actor_Camera::UpdateADSCam is line 1230, but line 1254 is the first free one
// match: 0x01769B30
// Sniper2_Actor_Camera::UpdateADSCam
void Sniper2_Actor_Camera::UpdateADSCam(const Sniper2_ClientEntity_Actor &xOwnerActor)
{
    // pdbx: partial lift (34 of 465 instructions unrecognised)
    float fAllowedDistance;
    Asura_Vector_3 xCollisionPoint;
    float fTimeSlice;
    Asura_Euler_3 xFlattenedEuler;
    float fHeightInterp;
    const Sniper2_InventoryWeapon_RangedWeapon *pxWeapon;
    Asura_Vector_3 xActorPos;
    pxWeapon = xOwnerActor.GetCurrentWeapon();
    if (pxWeapon != NULL) {
        m_xCameraOffsetADSCrouching = pxWeapon->GetADSCrouchOffset();
        m_xCameraOffsetADSEmergedLeft = pxWeapon->GetADSEmergedLeftOffset();
        m_xCameraOffsetADSCrouchMoving = pxWeapon->GetADSCrouchMovingOffset();
        m_xCameraOffsetADSProne = pxWeapon->GetADSProneOffset();
        m_xCameraOffsetADSStanding = pxWeapon->GetADSStandOffset();
    }
    m_xCameraEuler = m_xNewCameraEuler;
    m_xCameraEuler.ToMatrix(m_xCameraOrientation);
    fTimeSlice = Asura_Timers::GetGameTimeSlice();
    Asura_Vector_3 xTargetOffset;
    Asura_Vector_3 xTargetCollision;
    Asura_Vector_3 xPivotOffset;
    fHeightInterp = Asura_Maths::ClampToRange<float>(m_fHeightInterpRate * fTimeSlice, 0.0f, 1.0f);
    if (!xOwnerActor.IsCrouching()) {
        if (xOwnerActor.IsInCover(false)) {
            if (xOwnerActor.IsEmergedFromCover()) {
                if (!xOwnerActor.GetMovementSpeed()) {
                    if (xOwnerActor.GetGroundType() == Sniper2_Actor_PhysicsObjectHandler::GT_ON_STAIRS) {
                        if (!xOwnerActor.IsAimingOverLedge()) {
                            xTargetOffset = m_xCameraOffsetADSCrouchMoving;
                            xTargetCollision = m_xCollisionPointCrouchMoving;
                        } else {
                            if (xOwnerActor.IsEmergedFromCover()) {
                                if (!xOwnerActor.IsEmergedRight()) {
                                    if (!xOwnerActor.IsEmergedTop()) {
                                        xTargetOffset = m_xCameraOffsetADSEmergedLeft;
                                        xTargetCollision = m_xCollisionPointCrouching;
                                    } else {
                                        xTargetOffset = m_xCameraOffsetADSCrouching;
                                        xTargetCollision = m_xCollisionPointCrouching;
                                    }
                                    xPivotOffset = m_xPivotOffsetADSCrouching;
                                    // unrec +0x02B2: jmp 0x1769e6f
                                    if (xOwnerActor.IsProned()) {
                                        xTargetCollision = m_xCollisionPointProne;
                                        xTargetOffset = m_xCameraOffsetADSProne;
                                        xPivotOffset = m_xPivotOffsetADSProne;
                                    } else {
                                        xTargetOffset = m_xCameraOffsetADSStanding;
                                        xTargetCollision = m_xCollisionPointStanding;
                                        xPivotOffset = m_xPivotOffsetADS;
                                    }
                                    if (xOwnerActor.IsAimingOverLedge()) {
                                        xTargetOffset += m_xCameraOffsetWindow;
                                    }
                                    if (m_bXOffsetSwapped) {
                                        if (!xOwnerActor.IsInCover(false)) {
                                            xTargetOffset.x = -xTargetOffset.x;
                                            xTargetCollision.x = -xTargetCollision.x;
                                        }
                                    }
                                    m_xCameraOffset.Lerp(xTargetOffset, fHeightInterp);
                                    m_xCollisionPoint.Lerp(xTargetCollision, fHeightInterp);
                                    // unrec +0x03D8: mov ecx, dword ptr [eax + 4]
                                    // unrec +0x03DB: mov edx, dword ptr [ecx + 8]
                                    // unrec +0x03E1: mov ecx, dword ptr [eax + 4]
                                    // unrec +0x03E4: mov eax, dword ptr [ecx + 8]
                                    // unrec +0x03EA: lea ecx, [ecx + eax + 4]
                                    // unrec +0x03F1: mov edx, dword ptr [eax + edx + 4]
                                    // unrec +0x03F7: mov eax, dword ptr [edx + 8]
                                    // unrec +0x03FA: call eax
                                    // unrec +0x0403: mov ecx, eax
                                    // unrec +0x0405: call 0xaeef1e
                                    // unrec +0x040A: push ecx
                                    // unrec +0x040B: fstp dword ptr [esp]
                                    // unrec +0x0417: call 0xadf302
                                    Asura_Matrix_3x3 xActorOri;
                                    xFlattenedEuler.ToMatrix(xActorOri);
                                    // unrec +0x0439: mov ecx, dword ptr [eax + 4]
                                    // unrec +0x043C: mov edx, dword ptr [ecx + 8]
                                    // unrec +0x0442: mov ecx, dword ptr [eax + 4]
                                    // unrec +0x0445: mov eax, dword ptr [ecx + 8]
                                    // unrec +0x044B: lea ecx, [ecx + eax + 4]
                                    // unrec +0x0452: mov edx, dword ptr [eax + edx + 4]
                                    // unrec +0x0458: mov eax, dword ptr [edx + 4]
                                    // unrec +0x045B: call eax
                                    // unrec +0x0464: push eax
                                    // unrec +0x046B: call 0xb0a4b2
                                    Asura_Vector_3 xPivotPoint = xActorPos + xPivotOffset * xActorOri;
                                    Asura_Vector_3 xPivotToOffset = m_xCameraOffset - xPivotOffset;
                                    Asura_Vector_3 xDesiredOffset = xPivotPoint + xPivotToOffset * m_xCameraOrientation;
                                    Asura_Vector_3 xFlatDirection(m_xCameraDirection);
                                    xFlatDirection.y = 0.0f;
                                    Asura_Matrix_3x3 xOrientationAboutY;
                                    Asura_Maths::OrientationFromDirection(xOrientationAboutY, xFlatDirection);
                                    // unrec +0x0557: mov ecx, dword ptr [eax + 4]
                                    // unrec +0x055A: mov edx, dword ptr [ecx + 8]
                                    // unrec +0x0560: mov ecx, dword ptr [eax + 4]
                                    // unrec +0x0563: mov eax, dword ptr [ecx + 8]
                                    // unrec +0x0569: lea ecx, [ecx + eax + 4]
                                    // unrec +0x0570: mov edx, dword ptr [eax + edx + 4]
                                    // unrec +0x0576: mov eax, dword ptr [edx + 4]
                                    // unrec +0x0579: call eax
                                    // unrec +0x0582: mov ecx, eax
                                    // unrec +0x0584: call 0xaf58b9
                                    if (dvs_bSniper2_CameraDebug) {
                                        Asura_DebugLineRender::AddAxis(xPivotPoint, xActorOri, 1.0f, 1.0f);
                                        Asura_DebugLineRender::AddAxis(xCollisionPoint, xOrientationAboutY, 1.0f, 1.0f);
                                    }
                                    Asura_Vector_3 xCollisionDirection;
                                    UpdatePhysics(xOwnerActor, xCollisionPoint, xDesiredOffset, xCollisionDirection, fAllowedDistance);
                                    InterpolatePosition(xCollisionPoint, xCollisionDirection, xDesiredOffset, fAllowedDistance);
                                    m_fCameraFOV = Asura_Maths::DegToRad(m_fADSZoom);
                                    m_fLastSprintBOBFOVAdjust = 0.0f;
                                    m_fSprintBOBFOVDelayTimer = 0.0f;
                                    m_fSprintBOBFOVTimer = 0.0f;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
} // pdbx: the closing brace's line entry is line 1336
// pdbx: overlap: the first line entry of Sniper2_Actor_Camera::UpdateFirstPerson is line 1340, but line 1384 is the first free one
// match: 0x0176A690
// Sniper2_Actor_Camera::UpdateFirstPerson
void Sniper2_Actor_Camera::UpdateFirstPerson(const Sniper2_ClientEntity_Actor &xOwnerActor)
{
    // pdbx: partial lift (12 of 156 instructions unrecognised)
    float fLerpRate;
    float fTimeSlice;
    float fNewZoom;
    float fHeightInterp;
    Asura_Vector_3 xForwardVector(m_xCameraDirection);
    xForwardVector.y = 0.0f;
    Asura_Matrix_3x3 xOri;
    Asura_Maths::OrientationFromDirection(xOri, xForwardVector);
    // unrec +0x007B: mov ecx, dword ptr [eax + 4]
    // unrec +0x007E: mov edx, dword ptr [ecx + 8]
    // unrec +0x0084: mov ecx, dword ptr [eax + 4]
    // unrec +0x0087: mov eax, dword ptr [ecx + 8]
    // unrec +0x008D: lea ecx, [ecx + eax + 4]
    // unrec +0x0094: mov edx, dword ptr [eax + edx + 4]
    // unrec +0x009A: mov eax, dword ptr [edx + 4]
    // unrec +0x009D: call eax
    // unrec +0x00A6: mov ecx, eax
    // unrec +0x00A8: call 0xaf58b9
    // unrec +0x00AD: push eax
    // unrec +0x00B7: call 0xae681e
    m_xCameraEuler = m_xNewCameraEuler;
    m_xCameraEuler.ToMatrix(m_xCameraOrientation);
    fTimeSlice = Asura_Timers::GetGameTimeSlice();
    fHeightInterp = Asura_Maths::ClampToRange<float>(m_fHeightInterpRate * fTimeSlice, 0.0f, 1.0f);
    Asura_Vector_3 xTargetOffset = GetFirstPersonCameraOffset(xOwnerActor);
    if (xOwnerActor.IsAimingOverLedge()) {
        xTargetOffset += m_xCameraOffsetWindow;
    }
    m_xCameraOffset.Lerp(xTargetOffset, fHeightInterp);
    fNewZoom = GetZoomFromScale();
    fLerpRate = Asura_Maths::ClampToRange<float>(fTimeSlice * m_fZoomLerpRate, 0.0f, 1.0f);
    m_fCurrentZoom = Asura_Maths::Lerp(m_fCurrentZoom, fNewZoom, fLerpRate);
    m_fCameraFOV = Asura_Maths::DegToRad(m_fCurrentZoom);
    m_fLastSprintBOBFOVAdjust = 0.0f;
    m_fSprintBOBFOVDelayTimer = 0.0f;
    m_fSprintBOBFOVTimer = 0.0f;
} // pdbx: the closing brace's line entry is line 1375
// pdbx: overlap: the first line entry of Sniper2_Actor_Camera::GetZoomFromScale is line 1378, but line 1427 is the first free one
// match: 0x0176AA40
// Sniper2_Actor_Camera::GetZoomFromScale
float Sniper2_Actor_Camera::GetZoomFromScale()
{
    float fZoomScale;
    Asura_Graph<float> *pxZoomCurve;
    const Sniper2_ClientEntity_Actor *pxOwner;
    float fZoomBoost;
    fZoomScale = m_fZoomScale;
    pxZoomCurve = m_pxScopeZoomCurve;
    pxOwner = Sniper2_ClientEntity_Actor::FindEntity(m_uOwnerGuid);
    if (pxOwner != NULL) {
        if (pxOwner->IsLookingThroughBins()) {
            pxZoomCurve = m_pxBinocularsZoomCurve;
        }
    }
    if (pxZoomCurve != NULL) {
        fZoomScale = pxZoomCurve->GetValueAtTime(fZoomScale);
    }
    fZoomBoost = Sniper2_Actor_HeartRateHandler::GetEmptyLungZoomBoost();
    return ((1.0f - fZoomScale) * (m_fMinZoom - m_fMaxZoom) + m_fMaxZoom) * fZoomBoost;
} // pdbx: the closing brace's line entry is line 1396
// pdbx: overlap: the first line entry of Sniper2_Actor_Camera::UpdateScopePinchFOV is line 1399, but line 1450 is the first free one
// match: 0x0176AB80
// Sniper2_Actor_Camera::UpdateScopePinchFOV
void Sniper2_Actor_Camera::UpdateScopePinchFOV()
{
    if (GetCurrentMode() == FIRST_PERSON_CAM) {
        m_fPinchFOVTimer = m_fPinchFOVTimer - Asura_Timers::GetGameTimeSlice();
        if (m_fPinchFOVTimer >= 0.0f && m_fPinchFOVTime != 0.0f) {
            m_fCameraFOV = m_fPinchFOVAngle * m_fPinchFOVTimer / m_fPinchFOVTime + m_fPinchFOVStoredOldFOV;
        }
        return;
    }
    m_fPinchFOVAngle = 0.0f;
    m_fPinchFOVTime = 0.0f;
    m_fPinchFOVTimer = 0.0f;
} // pdbx: the closing brace's line entry is line 1415
// pdbx: overlap: the first line entry of Sniper2_Actor_Camera::GetInScopeTransition is line 1418, but line 1466 is the first free one
// match: 0x0176ACC0
// Sniper2_Actor_Camera::GetInScopeTransition
bool Sniper2_Actor_Camera::GetInScopeTransition() const
{
    if (IsInTransition() && m_eCurrentMode == FIRST_PERSON_CAM && m_ePreviousMode == THIRD_PERSON_CAM) {
        return true;
    }
    return false;
} // pdbx: the closing brace's line entry is line 1425
// pdbx: overlap: the first line entry of Sniper2_Actor_Camera::GetInADSTransition is line 1428, but line 1476 is the first free one
// match: 0x0176AD40
// Sniper2_Actor_Camera::GetInADSTransition
bool Sniper2_Actor_Camera::GetInADSTransition() const
{
    if (IsInTransition() && m_eCurrentMode == ADS_CAM && m_ePreviousMode == FIRST_PERSON_CAM) {
        return true;
    }
    return false;
} // pdbx: the closing brace's line entry is line 1435
// pdbx: overlap: the first line entry of Sniper2_Actor_Camera::InitialiseTransition is line 1441, but line 1486 is the first free one
// match: 0x0176ADC0
// Sniper2_Actor_Camera::InitialiseTransition
void Sniper2_Actor_Camera::InitialiseTransition(bool bUseTransition)
{
    Sniper2_ClientEntity_Actor *pxOwnerActor;
    float fZoomScale;
    m_bInTransition = true;
    m_bTransitionFirstUpdate = true;
    pxOwnerActor = Sniper2_ClientEntity_Actor::FindEntity(m_uOwnerGuid);
    if (bUseTransition) {
        if (m_eCurrentMode == FIRST_PERSON_CAM) {
            if (pxOwnerActor != NULL) {
                if (pxOwnerActor->GetCurrentWeapon()) {
                    fZoomScale = pxOwnerActor->GetCurrentWeapon()->GetCurrentWeaponZoom();
                    SetZoomScale(fZoomScale, true);
                    if (pxOwnerActor->GetMovementSpeed() > 0) {
                        m_fCameraTransitionTime = m_fFP_CameraTransitionTimeMoving;
                    } else {
                        m_fCameraTransitionTime = m_fFP_CameraTransitionTimeStationary;
                    }
                }
            }
            if (m_ePreviousMode == ADS_CAM && m_fADSProgression > 0.0f && 1.0f > m_fADSProgression) {
                if (pxOwnerActor->GetMovementSpeed() > 0) {
                    m_ePreviousMode = THIRD_PERSON_CAM;
                }
            }
        } else {
            if (m_eCurrentMode == ADS_CAM && m_ePreviousMode == FIRST_PERSON_CAM) {
                if ((float)pxOwnerActor->GetMovementSpeed() > 0.0f) {
                    m_fCameraTransitionTime = m_fFP_CameraTransitionTimeMoving;
                } else {
                    m_fCameraTransitionTime = m_fFP_CameraTransitionTimeStationary;
                }
            } else {
                m_fCameraTransitionTime = m_fADS_CameraTransitionTimeStationary;
            }
        }
    } else {
        m_fCameraTransitionTime = 0.0f;
    }
    m_fTransitionTimer = 0.0f;
    m_fADSProgression = 0.0f;
} // pdbx: the closing brace's line entry is line 1500
// pdbx: overlap: the first line entry of Sniper2_Actor_Camera::TransitionCameraModes is line 1503, but line 1531 is the first free one
// match: 0x0176B050
// Sniper2_Actor_Camera::TransitionCameraModes
void Sniper2_Actor_Camera::TransitionCameraModes(const Sniper2_ClientEntity_Actor &xOwnerActor)
{
    // pdbx: partial lift (57 of 1333 instructions unrecognised)
    bool bProne;
    bool bCameraOffsetTestPassed;
    bool bCrouching;
    float fHeightIncrease;
    float fFieldOfView;
    Asura_Euler_3 xFlattenedEuler;
    float fFieldOfViewFrom;
    bool bEmergedFromCover;
    float fHeightFactor;
    float fFieldOfViewTo;
    const Asura_Vector_3 &xActorPos = xOwnerActor.GetCurrentPosition();
    static unsigned char ucIgnore;
    const Sniper2_InventoryWeapon_RangedWeapon *pxWeapon;
    float fAllowedDist;
    float fDesiredDist;
    float fDot;
    float fProgression;
    fFieldOfViewFrom = 0.0f;
    fFieldOfViewTo = 0.0f;
    Asura_Vector_3 xCameraToOffset(0.0f, 0.0f, 0.0f);
    Asura_Vector_3 xCameraToPivot(0.0f, 0.0f, 0.0f);
    Asura_Vector_3 xTransitionToPosition(0.0f, 0.0f, 0.0f);
    // unrec +0x008E: mov ecx, dword ptr [eax + 4]
    // unrec +0x0091: mov edx, dword ptr [ecx + 8]
    // unrec +0x0097: mov ecx, dword ptr [eax + 4]
    // unrec +0x009A: mov eax, dword ptr [ecx + 8]
    // unrec +0x00A0: lea ecx, [ecx + eax + 4]
    // unrec +0x00A7: mov edx, dword ptr [eax + edx + 4]
    // unrec +0x00AD: mov eax, dword ptr [edx + 4]
    // unrec +0x00B0: call eax
    // unrec +0x00B9: mov dword ptr [ebp - 0x68], eax
    // unrec +0x00C5: mov ecx, dword ptr [eax + 4]
    // unrec +0x00C8: mov edx, dword ptr [ecx + 8]
    // unrec +0x00CE: mov ecx, dword ptr [eax + 4]
    // unrec +0x00D1: mov eax, dword ptr [ecx + 8]
    // unrec +0x00D7: lea ecx, [ecx + eax + 4]
    // unrec +0x00DE: mov edx, dword ptr [eax + edx + 4]
    // unrec +0x00E4: mov eax, dword ptr [edx + 8]
    // unrec +0x00E7: call eax
    // unrec +0x00F0: mov ecx, eax
    // unrec +0x00F2: call 0xaeef1e
    // unrec +0x00F7: push ecx
    // unrec +0x00F8: fstp dword ptr [esp]
    // unrec +0x0104: call 0xadf302
    Asura_Matrix_3x3 xActorOri;
    xFlattenedEuler.ToMatrix(xActorOri);
    bCrouching = xOwnerActor.IsCrouching();
    bProne = xOwnerActor.IsProned();
    if (xOwnerActor.IsEmergedFromCover()) {
        bEmergedFromCover = xOwnerActor.IsInCover(false);
        if (!bCrouching && !bProne && !bEmergedFromCover && m_eCurrentMode == FIRST_PERSON_CAM) {
        } else {
        }
        bCameraOffsetTestPassed = false;
        if (m_ePreviousMode <= THROW_CAM) {
            // unrec +0x020E: jmp dword ptr [edx*4 + 0x176c644]
            if (m_bTransitionFirstUpdate) {
                m_xTransitionStartPos = m_xCameraPosition;
            }
            fFieldOfViewFrom = m_fDefaultCameraFOV;
            // unrec +0x0244: jmp 0x176b41e
            Asura_Vector_3 xTempPos = GetFirstPersonCameraOffset(xOwnerActor) * xActorOri + xActorPos;
            Asura_Vector_3 xDirection;
            xOwnerActor.GetLookDirection(xDirection);
            xDirection *= -1.0f;
            m_xTransitionStartPos = xTempPos + xDirection * dbg_fDistanceFromHeadToStopAt;
            fFieldOfViewFrom = Asura_Maths::DegToRad(m_fCurrentZoom);
            // unrec +0x0312: jmp 0x176b41e
            if (m_bTransitionFirstUpdate) {
                m_xTransitionStartPos = m_xCameraPosition;
            }
            fFieldOfViewFrom = Asura_Maths::DegToRad(m_fADSZoom);
            // unrec +0x034E: jmp 0x176b41e
            if (m_bTransitionFirstUpdate) {
                m_xTransitionStartPos = m_xCameraPosition;
            }
            fFieldOfViewFrom = m_fDefaultCameraFOV;
        } else {
            ASURA_ASSERT(0, "unhandled case");
        }
        if (m_eCurrentMode <= THROW_CAM) {
            // unrec +0x03ED: jmp dword ptr [edx*4 + 0x176c654]
            if (!bEmergedFromCover) {
                if (xOwnerActor.IsReturningToCover()) {
                    if (m_bEmergedTop) {
                        if (dvs_bSniper2_UseEmergedForPeek) {
                            if (dvs_bSniper2_UseEmergedForPeek) {
                                if (m_bEmergedRight) {
                                    xCameraToOffset = m_xCameraOffsetADSCrouching + m_xOffsetPeekingRight;
                                    xCameraToPivot = m_xPivotOffsetADSCrouching + m_xOffsetPeekingRight;
                                } else {
                                    if (!m_bEmergedTop) {
                                        xCameraToOffset = m_xCameraOffsetADSEmergedLeft + m_xOffsetPeekingLeft;
                                        xCameraToPivot = m_xPivotOffsetADSCrouching + m_xOffsetPeekingLeft;
                                    } else {
                                        xCameraToOffset = m_xCameraOffsetADSCrouching;
                                        xCameraToPivot = m_xPivotOffsetADSCrouching;
                                        if (xOwnerActor.IsAimingOverLedge()) {
                                            xCameraToOffset += m_xCameraOffsetWindow;
                                        }
                                    }
                                }
                            } else {
                                xCameraToOffset = m_xCameraOffsetPeeking;
                                xCameraToPivot = m_xPivotOffsetPeeking;
                                if (!xOwnerActor.IsEmergedFromCover()) {
                                    if (xOwnerActor.IsReturningToCover() && !m_bEmergedRight) {
                                        xCameraToOffset.x = -xCameraToOffset.x;
                                        xCameraToPivot.x = -xCameraToPivot.x;
                                    }
                                    // unrec +0x05A5: jmp 0x176b6b7
                                    if (bCrouching) {
                                        if (!xOwnerActor.GetMovementSpeed()) {
                                            if (xOwnerActor.GetGroundType() == Sniper2_Actor_PhysicsObjectHandler::GT_ON_STAIRS) {
                                                xCameraToOffset = m_xCameraOffsetCrouchMoving;
                                            } else {
                                                xCameraToOffset = m_xCameraOffsetCrouching;
                                            }
                                            xCameraToPivot = m_xPivotOffsetCrouching;
                                            // unrec +0x0614: jmp 0x176b6b7
                                            if (bProne) {
                                                xCameraToOffset = m_xCameraOffsetProne;
                                                xCameraToPivot = m_xPivotOffsetProne;
                                            } else {
                                                xCameraToOffset = m_xCameraOffsetStanding;
                                                xCameraToPivot = m_xPivotOffsetStanding;
                                            }
                                            fFieldOfViewTo = m_fDefaultCameraFOV;
                                            // unrec +0x0674: jmp 0x176baa0
                                            if (xOwnerActor.IsStandUp()) {
                                                xCameraToOffset = m_xCameraOffsetThrow;
                                                xCameraToPivot = m_xPivotOffsetThrow;
                                            } else {
                                                if (xOwnerActor.IsProned()) {
                                                    xCameraToOffset = m_xCameraOffsetThrowProne;
                                                    xCameraToPivot = m_xPivotOffsetThrowProne;
                                                } else {
                                                    xCameraToOffset = m_xCameraOffsetThrowCrouch;
                                                    xCameraToPivot = m_xPivotOffsetThrowCrouch;
                                                }
                                            }
                                            fFieldOfViewTo = m_fDefaultCameraFOV;
                                            // unrec +0x0730: jmp 0x176baa0




                                            Asura_Vector_3 xDirection;
                                            xOwnerActor.GetLookDirection(xDirection);


                                            Asura_Vector_3 xForwardVector(xDirection);
                                            xForwardVector.y = 0.0f;
                                            Asura_Matrix_3x3 xOri;
                                            Asura_Maths::OrientationFromDirection(xOri, xForwardVector);



                                            xCameraToOffset = GetFirstPersonCameraOffset(xOwnerActor);

                                            if (xOwnerActor.IsAimingOverLedge()) {

                                                xCameraToOffset += m_xCameraOffsetWindow;
                                            }
                                            Asura_Vector_3 xTempPos = xCameraToOffset * xOri + xActorPos;



                                            xDirection *= -1.0f;

                                            fFieldOfViewTo = Asura_Maths::DegToRad(m_fCurrentZoom);
                                            // unrec +0x082D: jmp 0x176baa0



                                            pxWeapon = xOwnerActor.GetCurrentWeapon();
                                            if (pxWeapon != NULL) {

                                                m_xCameraOffsetADSCrouching = pxWeapon->GetADSCrouchOffset();
                                                m_xCameraOffsetADSEmergedLeft = pxWeapon->GetADSEmergedLeftOffset();
                                                m_xCameraOffsetADSCrouchMoving = pxWeapon->GetADSCrouchMovingOffset();
                                                m_xCameraOffsetADSProne = pxWeapon->GetADSProneOffset();
                                                m_xCameraOffsetADSStanding = pxWeapon->GetADSStandOffset();
                                            }


                                            if (!bCrouching) {
                                                if (bEmergedFromCover) {

                                                    if (!xOwnerActor.GetMovementSpeed()) {
                                                        if (xOwnerActor.GetGroundType() == Sniper2_Actor_PhysicsObjectHandler::GT_ON_STAIRS) {
                                                            if (!xOwnerActor.IsAimingOverLedge()) {
                                                                xCameraToOffset = m_xCameraOffsetADSCrouchMoving;
                                                            } else {
                                                                if (xOwnerActor.IsEmergedFromCover()) {
                                                                    if (!xOwnerActor.IsEmergedRight()) {
                                                                        if (!xOwnerActor.IsEmergedTop()) {
                                                                            xCameraToOffset = m_xCameraOffsetADSEmergedLeft;
                                                                        } else {
                                                                            xCameraToOffset = m_xCameraOffsetADSCrouching;
                                                                        }
                                                                        xCameraToPivot = m_xPivotOffsetADSCrouching;
                                                                        // unrec +0x09C8: jmp 0x176ba6b
                                                                        if (bProne) {

                                                                            xCameraToOffset = m_xCameraOffsetADSProne;
                                                                            xCameraToPivot = m_xPivotOffsetADSProne;

                                                                        } else {

                                                                            xCameraToOffset = m_xCameraOffsetADSStanding;
                                                                            xCameraToPivot = m_xPivotOffsetADS;
                                                                        }

                                                                        if (xOwnerActor.IsAimingOverLedge()) {

                                                                            xCameraToOffset += m_xCameraOffsetWindow;
                                                                        }

                                                                        fFieldOfViewTo = Asura_Maths::DegToRad(m_fADSZoom);










                                                                        if (m_bXOffsetSwapped) {
                                                                            if (!xOwnerActor.IsInCover(false) && m_eCurrentMode == ADS_CAM) {
                                                                                xCameraToOffset.x = -xCameraToOffset.x;
                                                                                xCameraToPivot.x = -xCameraToPivot.x;
                                                                            }
                                                                        }

                                                                        m_xCameraOffset = xCameraToOffset;
                                                                        m_xPivotOffset = xCameraToPivot;


                                                                        m_xCameraEuler = m_xNewCameraEuler;
                                                                        m_xCameraEuler.ToMatrix(m_xCameraOrientation);

                                                                        Asura_Vector_3 xPivotPoint;
                                                                        Asura_Vector_3 xPivotToOffset;



                                                                        fHeightFactor = GetCamHeightFactor();
                                                                        Asura_Vector_3 xCamOffsetTemp(xCameraToOffset);
                                                                        fHeightIncrease = m_fMaxCamHeightIncrease * fHeightFactor;

                                                                        if (m_eCurrentMode != THIRD_PERSON_CAM) {
                                                                            if (m_eCurrentMode == THROW_CAM) {
                                                                                if (!xOwnerActor.IsPlayerThrowingGrenadeFromCover()) {
                                                                                    xCamOffsetTemp.y = xCamOffsetTemp.y + fHeightIncrease;
                                                                                }
                                                                            }
                                                                            if (!bEmergedFromCover) {
                                                                                if (xOwnerActor.IsReturningToCover() && m_eCurrentMode == THIRD_PERSON_CAM && !m_bEmergedTop) {
                                                                                    xPivotPoint = m_xEmergedCoverReturnPoint + xCameraToPivot * m_xEmergedCoverReturnOrientation;

                                                                                } else {

                                                                                    xPivotPoint = xActorPos + xCameraToPivot * xActorOri;
                                                                                }

                                                                                xPivotToOffset = xCamOffsetTemp - xCameraToPivot;
                                                                                xTransitionToPosition = xPivotPoint + xPivotToOffset * m_xCameraOrientation;





                                                                                m_fTransitionTimer = Asura_Timers::GetGameTimeSlice() + m_fTransitionTimer;
                                                                                m_fADSProgression = m_fTransitionTimer / m_fCameraTransitionTime;
                                                                                m_fADSProgression = Asura_Maths::ClampToRange<float>(m_fADSProgression, 0.0f, 1.0f);

                                                                                Asura_Vector_3 xFlatDirection(m_xCameraDirection);
                                                                                xFlatDirection.y = 0.0f;

                                                                                Asura_Matrix_3x3 xOrientationAboutY;
                                                                                Asura_Maths::OrientationFromDirection(xOrientationAboutY, xFlatDirection);


                                                                                Asura_Vector_3 xCollisionPoint = xActorPos + m_xCollisionPoint * xOrientationAboutY;

                                                                                if (dvs_bSniper2_CameraDebug) {


                                                                                    Asura_DebugLineRender::AddAxis(xPivotPoint, xActorOri, 1.0f, 1.0f);
                                                                                    Asura_DebugLineRender::AddAxis(xCollisionPoint, xOrientationAboutY, 1.0f, 1.0f);
                                                                                }



                                                                                if (m_ePreviousMode == FIRST_PERSON_CAM && m_eCurrentMode == THIRD_PERSON_CAM) {


                                                                                    m_fADSProgression = 1.0f;
                                                                                    fFieldOfView = fFieldOfViewTo;
                                                                                    m_xCameraPosition = xTransitionToPosition;




                                                                                    Asura_Vector_3 xCollisionDirection;
                                                                                    UpdatePhysics(xOwnerActor, xCollisionPoint, m_xCameraPosition, xCollisionDirection, fAllowedDist);

                                                                                    fDesiredDist = (xCollisionPoint - xTransitionToPosition).Magnitude();
                                                                                    m_fCamDistToCollPoint = fDesiredDist;

                                                                                    if (fDesiredDist - 0.0500000007f > fAllowedDist && m_fCamDistToCollPoint > fAllowedDist) {



                                                                                        m_xCameraPosition = xCollisionPoint + xCollisionDirection * fAllowedDist;
                                                                                        m_fCamDistToCollPoint = fAllowedDist;
                                                                                    }


                                                                                } else {



                                                                                    m_xCameraPosition = m_xTransitionStartPos;
                                                                                    m_xCameraPosition.Lerp(xTransitionToPosition, m_fADSProgression);

                                                                                    if (bCameraOffsetTestPassed) {



                                                                                        Asura_Vector_3 xCameraRight(0.0f, 0.0f, 0.0f);
                                                                                        Asura_Camera::GetRightVector(xCameraRight, true);
                                                                                        Asura_Vector_3 xActorVelocity;
                                                                                        fDot = 0.0f;











                                                                                        if (fDot > 0.0f) {
                                                                                            if (m_ePreviousMode == ADS_CAM) {
                                                                                                xActorVelocity = xActorVelocity.Vector_Multiply(g_xOffsetScaleADS);
                                                                                            } else {
                                                                                                xActorVelocity = xActorVelocity.Vector_Multiply(g_xOffsetScaleThirdPerson);
                                                                                            }
                                                                                            Asura_Vector_3 xZeroOffset(0.0f, 0.0f, 0.0f);
                                                                                            if (0.5f >= m_fADSProgression) {
                                                                                                fProgression = m_fADSProgression / 0.5f;
                                                                                                xZeroOffset.Lerp(xActorVelocity, fProgression);
                                                                                                m_xCameraPosition += xZeroOffset;
                                                                                            } else {

                                                                                                fProgression = (m_fADSProgression - 0.5f) / 0.5f;
                                                                                                xActorVelocity.Lerp(xZeroOffset, fProgression);
                                                                                                m_xCameraPosition += xActorVelocity;
                                                                                            }
                                                                                        }
                                                                                    }



                                                                                    Asura_Vector_3 xCollisionDirection;
                                                                                    UpdatePhysics(xOwnerActor, xCollisionPoint, m_xCameraPosition, xCollisionDirection, fAllowedDist);

                                                                                    fDesiredDist = (xCollisionPoint - xTransitionToPosition).Magnitude();
                                                                                    m_fCamDistToCollPoint = Asura_Maths::Lerp(m_fCamDistToCollPoint, fDesiredDist, m_fADSProgression);



                                                                                    if (m_fCamDistToCollPoint > fAllowedDist) {

                                                                                        m_xCameraPosition = xCollisionPoint + xCollisionDirection * fAllowedDist;
                                                                                        m_fCamDistToCollPoint = fAllowedDist;
                                                                                    }


                                                                                    fFieldOfView = Asura_Maths::Lerp(fFieldOfViewFrom, fFieldOfViewTo, m_fADSProgression);
                                                                                }



                                                                                m_fCameraFOV = fFieldOfView;




                                                                                m_bInTransition = false;
                                                                                if (m_fADSProgression == 1.0f) {
                                                                                    m_bInTransition = false;
                                                                                    if (m_eCurrentMode == FIRST_PERSON_CAM) {

                                                                                        Asura_Vector_3 xForwardVector(m_xCameraDirection);
                                                                                        xForwardVector.y = 0.0f;
                                                                                        Asura_Matrix_3x3 xOri;
                                                                                        Asura_Maths::OrientationFromDirection(xOri, xForwardVector);

                                                                                        m_xCameraOffset = GetFirstPersonCameraOffset(xOwnerActor);
                                                                                        if (xOwnerActor.IsAimingOverLedge()) {

                                                                                            m_xCameraOffset += m_xCameraOffsetWindow;
                                                                                        }

                                                                                        // unrec +0x12DC: mov ecx, dword ptr [eax + 4]
                                                                                        // unrec +0x12DF: mov edx, dword ptr [ecx + 8]
                                                                                        // unrec +0x12E5: mov ecx, dword ptr [eax + 4]
                                                                                        // unrec +0x12E8: mov eax, dword ptr [ecx + 8]
                                                                                        // unrec +0x12EE: lea ecx, [ecx + eax + 4]
                                                                                        // unrec +0x12F5: mov edx, dword ptr [eax + edx + 4]
                                                                                        // unrec +0x12FB: mov eax, dword ptr [edx + 4]
                                                                                        // unrec +0x12FE: call eax
                                                                                        // unrec +0x1307: mov ecx, eax
                                                                                        // unrec +0x1309: call 0xaf58b9
                                                                                        // unrec +0x130E: push eax
                                                                                        // unrec +0x1318: call 0xae681e
                                                                                    }
                                                                                }
                                                                                m_bTransitionFirstUpdate = false;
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
} // pdbx: the closing brace's line entry is line 1954
// pdbx: overlap: the first line entry of Sniper2_Actor_Camera::UpdatePhysics is line 1958, but line 1983 is the first free one
// match: 0x0176CD50
// Sniper2_Actor_Camera::UpdatePhysics
void Sniper2_Actor_Camera::UpdatePhysics(const Sniper2_ClientEntity_Actor &xOwnerActor, const Asura_Vector_3 &xCollisionPoint, const Asura_Vector_3 &xDesiredOffsetPos, Asura_Vector_3 &xDirection, float &fAllowedDist) const
{
    // pdbx: partial lift (58 of 276 instructions unrecognised)
    const Sniper2_Actor_PhysicsObjectHandler *pxPhysHandler;
    int iOwnerHandle;
    float fOldMag;
    float fFactor;
    float fHorizOffset;
    const Sniper2_ServerEntity_Actor *pxServer;
    const Asura_Physics_Object *pxPhysObj;
    iOwnerHandle = -1;
    Asura_Vector_3 xStartPoint(xCollisionPoint);
    Asura_OBB xOBB(dvs_fCameraCollisionRadius);
    Asura_Vector_3 xDesiredPos(xDesiredOffsetPos);
    // unrec +0x006C: mov ecx, dword ptr [eax + 4]
    // unrec +0x006F: mov edx, dword ptr [ecx + 8]
    // unrec +0x0075: mov ecx, dword ptr [eax + 4]
    // unrec +0x0078: mov eax, dword ptr [ecx + 8]
    // unrec +0x007E: lea ecx, [ecx + eax + 4]
    // unrec +0x0085: mov edx, dword ptr [eax + edx + 4]
    // unrec +0x008B: mov eax, dword ptr [edx + 4]
    // unrec +0x008E: call eax
    // unrec +0x0097: movss xmm0, dword ptr [eax + 4]
    // unrec +0x009C: subss xmm0, dword ptr [0x1a3a0b4]
    // unrec +0x00AC: comiss xmm1, xmm0
    // unrec +0x00AF: jbe 0x176cff9
    // unrec +0x00B8: mov ecx, dword ptr [eax + 4]
    // unrec +0x00BB: mov edx, dword ptr [ecx + 8]
    // unrec +0x00C1: mov ecx, dword ptr [eax + 4]
    // unrec +0x00C4: mov eax, dword ptr [ecx + 8]
    // unrec +0x00CA: lea ecx, [ecx + eax + 4]
    // unrec +0x00D1: mov edx, dword ptr [eax + edx + 4]
    // unrec +0x00D7: mov eax, dword ptr [edx + 4]
    // unrec +0x00DA: call eax
    // unrec +0x00E3: movss xmm0, dword ptr [eax + 4]
    // unrec +0x00E8: subss xmm0, dword ptr [0x1a3a0b4]
    // unrec +0x00F3: comiss xmm0, dword ptr [ecx + 4]
    // unrec +0x00F7: jbe 0x176cf9a
    // unrec +0x0100: mov ecx, dword ptr [eax + 4]
    // unrec +0x0103: mov edx, dword ptr [ecx + 8]
    // unrec +0x0109: mov ecx, dword ptr [eax + 4]
    // unrec +0x010C: mov eax, dword ptr [ecx + 8]
    // unrec +0x0112: lea ecx, [ecx + eax + 4]
    fFactor = 1.0f;







    xDesiredPos -= xCollisionPoint;
    fOldMag = xDesiredPos.Normalise();
    xDesiredPos *= fOldMag * fFactor;
    Asura_Vector_3 xHorizOffset(xDesiredPos.x, 0.0f, xDesiredPos.z);
    fHorizOffset = xHorizOffset.Normalise();
    if (!xOwnerActor.IsProned() && dvs_fCameraCollisionFloorMinRadius > fHorizOffset) {
        xHorizOffset *= dvs_fCameraCollisionFloorMinRadius;
        xDesiredPos.x = xHorizOffset.x;
        xDesiredPos.z = xHorizOffset.z;
    }
    xDesiredPos += xCollisionPoint;
    // unrec +0x0248: jmp 0x176cff9
    // unrec +0x024D: mov ecx, dword ptr [eax + 4]
    // unrec +0x0250: mov edx, dword ptr [ecx + 8]
    // unrec +0x0256: mov ecx, dword ptr [eax + 4]
    // unrec +0x0259: mov eax, dword ptr [ecx + 8]
    // unrec +0x025F: lea ecx, [ecx + eax + 4]
    // unrec +0x0266: mov edx, dword ptr [eax + edx + 4]
    // unrec +0x026C: mov eax, dword ptr [edx + 4]
    // unrec +0x026F: call eax
    // unrec +0x0278: movss xmm0, dword ptr [eax + 4]
    // unrec +0x027D: subss xmm0, dword ptr [0x1a3a0b4]
    // unrec +0x0285: movss dword ptr [ebp - 0x314], xmm0
    // unrec +0x029B: call 0x1769a00
    // unrec +0x02A3: fstp dword ptr [ebp - 0x90]
    pxPhysHandler = xOwnerActor.GetPhysicsObjectHandler();
    if (pxPhysHandler == NULL) {
        if (xOwnerActor.IsPlayerOnGS2()) {
            if (Sniper2_Settings::GetIsServer()) {
                pxServer = Sniper2_ServerEntity_Actor::FindEntity(xOwnerActor.GetGuid());






                if (pxServer != NULL) {
                    pxPhysHandler = pxServer->GetPhysicsObjectHandler();
                }
            }
        }
    }
    if (pxPhysHandler != NULL) {
        pxPhysObj = pxPhysHandler->GetPhysicsObject();
        if (pxPhysObj != NULL) {
            iOwnerHandle = pxPhysObj->GetHandle();
        }
    }
    Asura_AVector3 xDisplacement(xDesiredPos - xStartPoint);
    Asura_AVector3 xAlignedStartPos(xStartPoint);
    Asura_Physics_MovementQuery xMoveQuery(xAlignedStartPos, xDisplacement, xOBB, Asura_Physics_MovementQuery::ASURA_PMQCP_OBB, 4, true, false, false, false, true, false, 0xFFFFFFFFu, 0xFFFFFFFFu);
    xMoveQuery.SetCollisionProxy(Asura_Physics_MovementQuery::ASURA_PMQCP_SPHERE);
    xMoveQuery.SetHandleToIgnore(iOwnerHandle);
    xMoveQuery.SetCollideWithActorObjects(true);
    xMoveQuery.SetCollideWithExternalControlObjects(true);
    xMoveQuery.SetCollideWithStaticObjects(true);
    xMoveQuery.SetCollideWithDynamicObjects(true);
    xMoveQuery.SetCollideWithEnvironment(true);
    xMoveQuery.SetFlagsToIgnore(68);
    xMoveQuery.SetIgnoreInitialOverlapIfMovingAway(true);
    Asura_Physics_MovementQuery_Results xMoveResults(xMoveQuery);
    xDirection = Asura_Vector_3(xMoveResults.GetAllowedDisplacement());
    fAllowedDist = xDirection.Normalise();
} // pdbx: the closing brace's line entry is line 2032
// pdbx: overlap: the first line entry of Sniper2_Actor_Camera::InterpolatePosition is line 2035, but line 2101 is the first free one
// match: 0x0176D620
// Sniper2_Actor_Camera::InterpolatePosition
void Sniper2_Actor_Camera::InterpolatePosition(const Asura_Vector_3 &xCollisionPoint, const Asura_Vector_3 &xDesiredCollDir, const Asura_Vector_3 &xDesiredOffsetPos, float fAllowedDist)
{
    bool bCamToDesired;
    float fRate;
    float fInterp;
    float fDesiredDist;
    bCamToDesired = false;
    fRate = 0.0f;
    fDesiredDist = (xCollisionPoint - xDesiredOffsetPos).Magnitude();
    if (fDesiredDist - 0.0500000007f > fAllowedDist) {
        if (m_fCamDistToCollPoint > fAllowedDist) {
            bCamToDesired = false;
            fRate = m_fCollisionInterpInRate;
        } else {
            bCamToDesired = false;
            fRate = m_fCollisionInterpOutRate;
        }
    } else {
        if (fDesiredDist > m_fCamDistToCollPoint) {
            bCamToDesired = true;
            fRate = m_fCollisionInterpOutRate;
        } else {
            m_xCameraPosition = xDesiredOffsetPos;
            return;
        }
    }
    fInterp = Asura_Maths::ClampToRange<float>(Asura_Timers::GetGameTimeSlice() * fRate, 0.0f, 1.0f);
    if (bCamToDesired) {
        m_fCamDistToCollPoint = Asura_Maths::Lerp(m_fCamDistToCollPoint, fDesiredDist, fInterp);
    } else {
        m_fCamDistToCollPoint = Asura_Maths::Lerp(m_fCamDistToCollPoint, fAllowedDist, fInterp);
    }
    Asura_Vector_3 xNewPos = xCollisionPoint + xDesiredCollDir * m_fCamDistToCollPoint;
    m_xCameraPosition = xNewPos;
} // pdbx: the closing brace's line entry is line 2086
// pdbx: overlap: the first line entry of Sniper2_Actor_Camera::SetScopePinchFOVAngleAndTime is line 2089, but line 2139 is the first free one
// match: 0x0176D890
// Sniper2_Actor_Camera::SetScopePinchFOVAngleAndTime
void Sniper2_Actor_Camera::SetScopePinchFOVAngleAndTime(const float fPinchFOVAngle, const float fPinchFOVTime)
{
    static unsigned char ucIgnore;
    m_fPinchFOVStoredOldFOV = m_fCameraFOV;
    m_fPinchFOVAngle = Asura_Maths::DegToRad(fPinchFOVAngle);
    m_fPinchFOVTimer = fPinchFOVTime;
    m_fPinchFOVTime = fPinchFOVTime;
    AsuraAssert_CheckForInitialise();
    if (ucIgnore != g_ucAssertIgnoreCounter && m_fPinchFOVTime < 0.0f) {
        if (Asura_AssertFired("c:\\sourcecode\\asura_root\\project\\sniperv2\\game\\independent\\camera\\sniper2_actor_camera.cpp", 2089 + 5, "m_fPinchFOVTime >= 0.0f", "Sniper2_Actor_Camera::SetScopePinchFOVAngleAndTime - Scope FOV Pinch Time should be greater than zero, check BP's", &ucIgnore)) {
        }
    }
} // pdbx: the closing brace's line entry is line 2095
// pdbx: overlap: the first line entry of Sniper2_Actor_Camera::GetFirstPersonCameraOffset is line 2099, but line 2155 is the first free one
// match: 0x0176D9A0
// Sniper2_Actor_Camera::GetFirstPersonCameraOffset
const Asura_Vector_3 Sniper2_Actor_Camera::GetFirstPersonCameraOffset(const Sniper2_ClientEntity_Actor &xActor) const
{
    if (!xActor.IsCrouching()) {
        if (xActor.IsInCover(false)) {
            if (xActor.IsEmergedFromCover()) {
                return m_xCameraOffsetFPCrouching;
            }
        }
        if (xActor.IsProned()) {
            return m_xCameraOffsetFPProne;
        }
    }
    return m_xCameraOffsetFPStanding;
} // pdbx: the closing brace's line entry is line 2112
// pdbx: overlap: the first line entry of Sniper2_Actor_Camera::GetAudioListenerPositionOverride is line 2116, but line 2172 is the first free one
// match: 0x0176DAC0
// Sniper2_Actor_Camera::GetAudioListenerPositionOverride
bool Sniper2_Actor_Camera::GetAudioListenerPositionOverride(Asura_Vector_3 *pxListenerPos) const
{
    // pdbx: partial lift (25 of 82 instructions unrecognised)
    const Sniper2_ClientEntity_Actor *pxOwnerActor;
    Asura_Euler_3 xFlattenedEuler;
    if (m_eCurrentMode != FIRST_PERSON_CAM) {
        pxOwnerActor = Sniper2_ClientEntity_Actor::FindEntity(m_uOwnerGuid);
        if (pxOwnerActor != NULL) {
            // unrec +0x0055: mov ecx, dword ptr [eax + 4]
            // unrec +0x0058: mov edx, dword ptr [ecx + 8]
            // unrec +0x005E: mov ecx, dword ptr [eax + 4]
            // unrec +0x0061: mov eax, dword ptr [ecx + 8]
            // unrec +0x0067: lea ecx, [ecx + eax + 4]
            // unrec +0x006E: mov edx, dword ptr [eax + edx + 4]
            // unrec +0x0074: mov eax, dword ptr [edx + 8]
            // unrec +0x0077: call eax
            // unrec +0x0080: mov ecx, eax
            // unrec +0x0082: call 0xaeef1e
            // unrec +0x0087: push ecx
            // unrec +0x0088: fstp dword ptr [esp]
            // unrec +0x0094: call 0xadf302
            Asura_Matrix_3x3 xActorOri;
            xFlattenedEuler.ToMatrix(xActorOri);
            // unrec +0x00B0: mov ecx, dword ptr [eax + 4]
            // unrec +0x00B3: mov edx, dword ptr [ecx + 8]
            // unrec +0x00B9: mov ecx, dword ptr [eax + 4]
            // unrec +0x00BC: mov eax, dword ptr [ecx + 8]
            // unrec +0x00C2: lea ecx, [ecx + eax + 4]
            // unrec +0x00C9: mov edx, dword ptr [eax + edx + 4]
            // unrec +0x00CF: mov eax, dword ptr [edx + 4]
            // unrec +0x00D2: call eax
            // unrec +0x00DB: push eax
            // unrec +0x010A: call 0xaf58b9
            // unrec +0x010F: push eax
            // unrec +0x0113: call 0xae681e
            return true;
        }
    }
    return false;
} // pdbx: the closing brace's line entry is line 2133
// pdbx: overlap: the first line entry of Sniper2_Actor_Camera::GetCameraNearClipOverride is line 2137, but line 2215 is the first free one
// match: 0x0176DCB0
// Sniper2_Actor_Camera::GetCameraNearClipOverride
bool Sniper2_Actor_Camera::GetCameraNearClipOverride(float *pfNearClip) const
{
    float fLerp;
    if (m_eCurrentMode == FIRST_PERSON_CAM && !m_bInTransition) {
        Asura_Collision_Box xTestBox(-dvs_fSniper2_NearClipSafety_HalfWidth, dvs_fSniper2_NearClipSafety_HalfWidth, -dvs_fSniper2_NearClipSafety_HalfHeight, dvs_fSniper2_NearClipSafety_HalfHeight, 0.0f, dvs_fSniper2_NearClipSafety_Depth);
        if (Asura_Physics_System::CanPlaceObjectAt(m_xCameraPosition, m_xCameraOrientation, xTestBox, 2, -1, 65535, false, false)) {
            fLerp = Asura_Maths::ClampToRange<float>((m_fCurrentZoom - m_fMinZoom) / (m_fMaxZoom - m_fMinZoom), 0.0f, 1.0f);
            *pfNearClip = Asura_Maths::Lerp(dbg_fNearClipAtMinZoom, dbg_fNearClipAtMaxZoom, fLerp);
            return true;
        }
    }
    return false;
} // pdbx: the closing brace's line entry is line 2155
// pdbx: overlap: the first line entry of Sniper2_Actor_Camera::Cmd_SetCameraGuid is line 2158, but line 2231 is the first free one
// match: 0x0176DEF0
// Sniper2_Actor_Camera::Cmd_SetCameraGuid
bool Sniper2_Actor_Camera::Cmd_SetCameraGuid(unsigned int uGuid, bool bInterrogate, bool bHelp)
{
    Sniper2_ClientEntity_Actor *pxPlayerPuppet;
    Sniper2_Actor_Camera *pxActorCamera;
    if (bHelp) {
        Asura_CommandConsole::PrintRaw(L"Set the local player camera owner");
    } else {
        if (bInterrogate) {
            pxPlayerPuppet = Sniper2_Game_Core::GetPlayerActor();
            if (pxPlayerPuppet != NULL) {
                pxActorCamera = pxPlayerPuppet->GetActorCamera();
                if (pxActorCamera != NULL) {
                    Asura_CommandConsole::Printf("Local player camera following actor %d", pxActorCamera->GetOwnerGuid());
                }
            }
        } else {
            Sniper2_Actor_Camera::SetFollowGuid(uGuid, false);
        }
    }
    return true;
} // pdbx: the closing brace's line entry is line 2180
// pdbx: overlap: the first line entry of Sniper2_Actor_Camera::Cmd_UseRemoteCamera is line 2183, but line 2255 is the first free one
// match: 0x0176E010
// Sniper2_Actor_Camera::Cmd_UseRemoteCamera
bool Sniper2_Actor_Camera::Cmd_UseRemoteCamera(bool bActivate, bool bInterrogate, bool bHelp)
{
    // pdbx: partial lift (7 of 72 instructions unrecognised)
    Sniper2_ClientEntity_Actor *pxPlayerPuppet;
    Sniper2_Actor_Camera *pxActorCamera;
    bool bRemoteCameraActive;
    unsigned int uGuid;
    Sniper2_ClientEntity_PlayerInfo *pxOtherPlayerInfo;
    unsigned int uOtherPlayerGuid;
    if (bHelp) {
        Asura_CommandConsole::PrintRaw(L"Set the remote camera active/inactive");
    } else {
        if (bInterrogate) {
            pxPlayerPuppet = Sniper2_Game_Core::GetPlayerActor();
            if (pxPlayerPuppet != NULL) {
                pxActorCamera = pxPlayerPuppet->GetActorCamera();
                if (pxActorCamera != NULL) {
                    bRemoteCameraActive = pxActorCamera->GetOwnerGuid() != pxPlayerPuppet->GetGuid();






                    Asura_CommandConsole::Printf("Remote camera is %s", bRemoteCameraActive ? "ON" : "OFF");
                }
            }
        } else {
            uGuid = 999u;
            if (bActivate) {
                uOtherPlayerGuid = Sniper2_Game_Core::FindOtherPlayerGuid();
                pxOtherPlayerInfo = Sniper2_ClientEntity_PlayerInfo::FindEntity(uOtherPlayerGuid);
                if (pxOtherPlayerInfo != NULL) {
                    uGuid = pxOtherPlayerInfo->GetPuppetGuid();
                }
            }
            Sniper2_Actor_Camera::SetFollowGuid(uGuid, true);
        }
    }
    return true;
} // pdbx: the closing brace's line entry is line 2221
// pdbx: overlap: the first line entry of Sniper2_Actor_Camera::SetFollowGuid is line 2224, but line 2299 is the first free one
// match: 0x0176E190
// Sniper2_Actor_Camera::SetFollowGuid
void Sniper2_Actor_Camera::SetFollowGuid(unsigned int uGuid, bool bFollowLookDirection)
{
    // pdbx: partial lift (5 of 61 instructions unrecognised)
    Sniper2_ClientEntity_Actor *pxPlayerPuppet;
    Sniper2_Actor_Camera *pxActorCamera;
    bool bShouldFollowActor;
    pxPlayerPuppet = Sniper2_Game_Core::GetPlayerActor();
    if (pxPlayerPuppet == NULL) {
        return;
    }
    if (!Sniper2_ClientEntity_Actor::FindEntity(uGuid)) {
        if (uGuid != 999u) {
            return;
        } else {
            // unrec +0x0054: mov ecx, dword ptr [eax + 4]
            // unrec +0x0057: mov edx, dword ptr [ecx + 4]
            // unrec +0x005D: lea ecx, [eax + edx + 4]
            // unrec +0x0061: call 0xb249d4
            // unrec +0x0066: mov dword ptr [ebp + 8], eax
            bFollowLookDirection = false;
        }
    }
    pxActorCamera = pxPlayerPuppet->GetActorCamera();
    if (pxActorCamera != NULL) {
        pxActorCamera->SetOwnerGuid(uGuid);
        bShouldFollowActor = Sniper2_Game_Core::GetPlayerGuid() != uGuid;
        if (bFollowLookDirection) {
            pxActorCamera->SetRemoteCam(bShouldFollowActor);
            pxActorCamera->SetFollowCam(false);
            return;
        }
        pxActorCamera->SetRemoteCam(false);
        pxActorCamera->SetFollowCam(bShouldFollowActor);
    }
} // pdbx: the closing brace's line entry is line 2263

// pdbx: globals the PDB places in Sniper2_Actor_Camera.obj (their lines are not recorded):
//   0x01A0B890  const unsigned int uASURA_MAX_NUM_CONTAINER_INPUTS;
//   0x01A0B894  const float fASURA_PFX_PHYSICS_FRAMERATE;
//   0x01A0B898  const float LargeFloat;
//   0x01A0B89C  const float Pi;
//   0x01A0B8A0  const float fSQRT_2;
//   0x01A3A050  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_ANGLE_INITIAL;
//   0x01A3A054  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_ANGLE_FINAL;
//   0x01A3A058  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_OFFSET_INITIAL;
//   0x01A3A05C  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_OFFSET_FINAL;
//   0x01A3A060  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_FOV_INITIAL;
//   0x01A3A064  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_FOV_FINAL;
//   0x01A3A068  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_LOOKATBULLET;
//   0x01A3A06C  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_TRACKBULLET;
//   0x01A3A070  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_TIMESCALE_PREHIT;
//   0x01A3A074  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_TIMESCALE_INTERNAL;
//   0x01A3A078  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_TIMESCALE_POSTEXIT;
//   0x01A3A07C  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_DURATION;
//   0x01A3A080  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_IMPACTTIME;
//   0x01A3A084  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_EXITTIME;
//   0x01A3A088  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_INHERIT_CAMERA;
//   0x01A3A08C  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_INHERIT_TIMESCALE;
//   0x01A3A090  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_INHERIT_DURATION;
//   0x01A3A094  const char *szSNIPER2_BP_PARAMEXT_BCSEQUENCE_MAXSCORE;
//   0x01A3A098  const char *szSNIPER2_BP_PARAMEXT_BCSEQUENCE_MINSCORE;
//   0x01A3A09C  const char *szSNIPER2_BP_PARAMEXT_BCSEQUENCE_WEIGHT;
//   0x01A3A0A0  float dbg_fOverLoadTimeout;
//   0x01A3A0A4  float dbg_fPivotHeightLerpRateCrouchToStand;
//   0x01A3A0A8  float dbg_fPivotHeightLerpRateStandToCrouch;
//   0x01A3A0AC  float dbg_fCoverInterpRate;
//   0x01A3A0B0  float dvs_fCameraCollisionRadius;
//   0x01A3A0B4  float dvs_fCameraCollisionFloor;
//   0x01A3A0B8  float dvs_fCameraCollisionFloorMinRadius;
//   0x01A3A0BC  float dbg_fNearClipAtMinZoom;
//   0x01A3A0C0  float dbg_fNearClipAtMaxZoom;
//   0x01A3A0C4  bool dvs_bSniper2_AdjustAimForOffset;
//   0x01A3A0C5  bool dvs_bSniper2_UseEmergedForPeek;
//   0x01A3A0C8  float dvs_fSniper2_AdjustAimMinRange;
//   0x01A3A0CC  float dvs_fSniper2_NearClipSafety_HalfWidth;
//   0x01A3A0D0  float dvs_fSniper2_NearClipSafety_HalfHeight;
//   0x01A3A0D4  float dvs_fSniper2_NearClipSafety_Depth;
//   0x01A3A0D8  float dbg_fDistanceFromHeadToStopAt;
//   0x01E681CC  bool dvs_bSniper2_CameraDebug;
//   0x01E681D4  const float Deg90;
//   0x01E681D8  const float fONE_OVER_SQRT_2;
//   0x01E681DC  const float fSNIPER2_KNOWLEDGE_INVALID_TIMER;
//   0x01E681E0  const float fASURA_PFX_PHYSICS_TIMESLICE;
//   0x01E681FC  const float DegToRadConstant;
//   0x01E68200  const float Deg360;

// pdbx: functions the PDB places in Sniper2_Actor_Camera.obj whose lines are in other files (or that have none):
//   0x0176CBF0  Asura_Camera::GetRightVector  c:\sourcecode\asura_root\asura\independent\camera\asura_camera.h:449
//   0x018F43E0  `dynamic initializer for 'Asura_AStarSearch<Sniper2_ServerEntity_TacticalNode,Sniper2_TacticalAStar_GenerateNodeHash>::s_xAStarNodeMempool''  c:\sourcecode\asura_root\asura\independent\collections\asura_pair.h:82
//   0x018F4120  Asura_Maths::`dynamic initializer for 'Deg90''  c:\sourcecode\asura_root\asura\independent\core\asura_maths.h:162
//   0x018F4170  Asura_Maths::`dynamic initializer for 'Deg360''  c:\sourcecode\asura_root\asura\independent\core\asura_maths.h:165
//   0x018F41C0  Asura_Maths::`dynamic initializer for 'DegToRadConstant''  c:\sourcecode\asura_root\asura\independent\core\asura_maths.h:167
//   0x01767C10  Asura_Maths::Lerp  c:\sourcecode\asura_root\asura\independent\core\asura_maths.h:385
//   0x017698F0  Asura_Movement_System::GetInitialMoveOrientation  c:\sourcecode\asura_root\asura\independent\entity\physicalobject\moves\asura_movement_system.h:207
//   0x01769950  Asura_Movement_System::GetInitialMovePosition  c:\sourcecode\asura_root\asura\independent\entity\physicalobject\moves\asura_movement_system.h:215
//   0x018F42B0  `dynamic initializer for 'fASURA_PFX_PHYSICS_TIMESLICE''  c:\sourcecode\asura_root\asura\independent\specialfx\pfx\asura_pfx_enums.h:74
//   0x0176D520  _mm_asura_zero_ps  c:\sourcecode\asura_root\asura\pc\core\asura_pc_vectormaths.h:92
//   0x0176D410  _mm_asura_loadu3_ps  c:\sourcecode\asura_root\asura\pc\core\asura_pc_vectormaths.h:99
//   0x01765050  Asura_Maths::DegToRad  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:44
//   0x017678D0  Asura_Maths::Max<float>  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:57
//   0x01769A00  Asura_Maths::Min<float>  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:63
//   0x01767800  Asura_Maths::Abs  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:68
//   0x01766980  Asura_Maths::Sine  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:189
//   0x01766790  Asura_Maths::ArcSine  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:204
//   0x017667F0  Asura_Maths::ArcTangent  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:212
//   0x01767860  Asura_Maths::SinCos  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:218
//   0x01769850  Asura_Maths::Sqrt  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:249
//   0x0176E3C0  Asura_Maths::FloatToInt_Chop  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:291
//   0x018F4210  `dynamic initializer for 'fONE_OVER_SQRT_2''  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:1347
//   0x018F4260  `dynamic initializer for 'fSNIPER2_KNOWLEDGE_INVALID_TIMER''  c:\sourcecode\asura_root\project\sniperv2\axon\knowledge\sniper2_knowledge.h:30
//   0x0176AB40  Sniper2_Actor_HeartRateHandler::GetEmptyLungZoomBoost  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_heartratehandler.h:69
//   0x017699B0  Sniper2_Actor_MoveTestsHandler::IsSideEmergePossible  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_movetestshandler.h:133
//   0x0176E2D0  Sniper2_Actor_Camera::SetOwnerGuid  c:\sourcecode\asura_root\project\sniperv2\game\independent\camera\sniper2_actor_camera.h:65
//   0x0176E320  Sniper2_Actor_Camera::SetFollowCam  c:\sourcecode\asura_root\project\sniperv2\game\independent\camera\sniper2_actor_camera.h:74
//   0x0176E370  Sniper2_Actor_Camera::SetRemoteCam  c:\sourcecode\asura_root\project\sniperv2\game\independent\camera\sniper2_actor_camera.h:75
//   0x0176DFD0  Sniper2_Actor_Camera::GetOwnerGuid  c:\sourcecode\asura_root\project\sniperv2\game\independent\camera\sniper2_actor_camera.h:79
//   0x0176D5A0  Sniper2_ClientEntity_Actor::GetPhysicsObjectHandler  c:\sourcecode\asura_root\project\sniperv2\game\independent\entity\physicalobject\actor\sniper2_cliententity_actor.h:483
//   0x0176D5E0  Sniper2_ServerEntity_Actor::GetPhysicsObjectHandler  c:\sourcecode\asura_root\project\sniperv2\game\independent\entity\physicalobject\actor\sniper2_serverentity_actor.h:315
//   0x01767940  Sniper2_InventoryItem_Weapon::GetWeaponZoomMax  c:\sourcecode\asura_root\project\sniperv2\game\independent\inventory\items\sniper2_inventoryitem_weapon.h:119
//   0x01767980  Sniper2_InventoryItem_Weapon::GetWeaponZoomMin  c:\sourcecode\asura_root\project\sniperv2\game\independent\inventory\items\sniper2_inventoryitem_weapon.h:120
//   0x017679C0  Sniper2_InventoryItem_Weapon::GetWeaponZoomADS  c:\sourcecode\asura_root\project\sniperv2\game\independent\inventory\items\sniper2_inventoryitem_weapon.h:125
//   0x0176A570  Sniper2_InventoryWeapon_RangedWeapon::GetADSProneOffset  c:\sourcecode\asura_root\project\sniperv2\game\independent\inventory\items\weapons\sniper2_inventoryweapon_rangedweapon.h:322
//   0x01769A70  Sniper2_InventoryWeapon_RangedWeapon::GetADSCrouchOffset  c:\sourcecode\asura_root\project\sniperv2\game\independent\inventory\items\weapons\sniper2_inventoryweapon_rangedweapon.h:323
//   0x01769AD0  Sniper2_InventoryWeapon_RangedWeapon::GetADSEmergedLeftOffset  c:\sourcecode\asura_root\project\sniperv2\game\independent\inventory\items\weapons\sniper2_inventoryweapon_rangedweapon.h:324
//   0x0176A5D0  Sniper2_InventoryWeapon_RangedWeapon::GetADSCrouchMovingOffset  c:\sourcecode\asura_root\project\sniperv2\game\independent\inventory\items\weapons\sniper2_inventoryweapon_rangedweapon.h:325
//   0x0176A630  Sniper2_InventoryWeapon_RangedWeapon::GetADSStandOffset  c:\sourcecode\asura_root\project\sniperv2\game\independent\inventory\items\weapons\sniper2_inventoryweapon_rangedweapon.h:326
//   0x01765090  Sniper2_Actor_Camera::`scalar deleting destructor'  (no line entries)
//   0x01910E80  `dynamic atexit destructor for 'Asura_AStarSearch<Sniper2_ServerEntity_TacticalNode,Sniper2_TacticalAStar_GenerateNodeHash>::s_xAStarNodeMempool''  (no line entries)
