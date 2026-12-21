#include "Actor/Vertebrates/Sniper2_Vertebrate_AnimationHandler.h"
#include "Actor/Sniper2_Actor_AnimStateData.h"
#include "Actor/Sniper2_Actor_FidgetAnimHandler.h"
#include "Animation/Asura_Animation.h"
#include "Animation/Asura_AnimationAttachment.h"
#include "Animation/Asura_AnimationBlend.h"
#include "Animation/Asura_AnimationController.h"
#include "Animation/Asura_AnimationController_Animation.h"
#include "Animation/Asura_AnimationController_Group.h"
#include "Animation/IK/Asura_Animation_IK_Chain_LOS.h"
#include "Animation/IK/Asura_Animation_IK_Chain_MarkerPoint.h"
#include "Animation/IK/Asura_Animation_IK_Solver.h"
#include "Animation/Sniper2_Animation_BodyRig.h"
#include "Animation/Sniper2_AnimationBlend.h"
#include "Blueprint/Asura_Blueprint.h"
#include "Blueprint/Sniper2_Blueprint_HashIDs.h"
#include "Core/Asura_DynamicBVH.h"
#include "Core/Asura_Timers.h"
#include "Entity/Asura_Entity_System.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ClientEntity_Actor.h"
#include "Entity/PhysicalObject/Moves/Asura_Moves.h"
#include "Entity/PhysicalObject/Moves/Sniper2_Moves.h"
#include "Entity/Ragdoll/Asura_Ragdoll_Wrapper.h"
#include "FacialAnimation/Asura_FacialAnimation_AnimationHandler.h"
#include "Interface/Asura_CommandConsole.h"
#include "Inventory/Items/Weapons/Sniper2_InventoryWeapon_RangedWeapon.h"
#include "Inventory/Items/Weapons/Sniper2_RangedWeapon_ClientEffectsHandler.h"
#include "Knowledge/Sniper2_Knowledge.h"
#include "Physics/Asura_Physics_Ragdoll.h"
#include "Rendering/Asura_Skin_Instance.h"

static float dbg_fIKBlendOutTime = 0.2f;
static float dbg_fWeaponGroupTweenTime = 0.2f;
static float dbg_fAimTweenTime = 0.2f;
static float dbg_fEnterExitCoverHoldTweenTime = 0.15f;
static const char *szROOTLEGSFLINCHGROUPNAME = "LegsFlinchGroup";
static const char *szROOTARMSFLINCHGROUPNAME = "ArmsFlinchGroup";
static const char *szROOTTORSOFLINCHGROUPNAME = "TorsoFlinchGroup";
static const char *szWEAPON_ACTIONS_GROUPNAME = "WeaponActionsGroup";
static const char *szTHROWING_GROUPNAME = "ThrowingGroup";
static float dvs_fCoverChangeTweenTime = 0.3f;
static float dvs_fSlowStanceTweenTime = 0.35f;
static float dvs_fFastStanceTweenTime = 0.15f;
static float dvs_fRehitWeight = 0.3f;
static float dvs_fFiringWeight = 0.15f;
static float dvs_fRootBoneMaxMovement = 0.5f;
static float dbg_fVelocityMultiplier = 0.3f;
static float dbg_fBaseRagdollTweenTime = 0.18f;
static float dbg_fRagdollTimescaleAdjustmentOffset = 0.1f;
static float dbg_fRagdollNoTweenTimescale = 0.2f;
static float dbg_fRagdollFadeMoveDownDist = 1.0f;
static float dgb_fRestFidgetTweenDuration = 0.5f;
static float dbg_fBankAnimsBlendRate = 3.0f;
static float dbg_fWeaponStateChangeTweenTime = 0.1f;






















































// data: 0x01E68160
static Asura_AVector3 g_xDownVector(0.0f, 1.0f, 0.0f);
















































// match: 0x0174A660
// Sniper2_Vertebrate_AnimationHandler::MakeRagdoll
bool Sniper2_Vertebrate_AnimationHandler::MakeRagdoll(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation, const Asura_Vector_3 &xImpactStrength, const Asura_Vector_3 &xImpactPosition)
{
    unsigned int uRagdollHash = 0u;
    Asura_Blueprint *pxBP = m_xOwnerActor.GetBlueprint();
    if (pxBP != NULL) {

        unsigned int uRagdollParamHash = 0x39E70F63;






        Asura_Value xValue;
        if (pxBP->GetParameterValueByHashID(uRagdollParamHash, xValue)) {

            uRagdollHash = xValue.GetHashIDValue();
        }
    }

    const Asura_Physics_Ragdoll_Description *pxRagdollDescription = Asura_Physics_Ragdoll_System::GetRagdollDescription(uRagdollHash);

    if (pxRagdollDescription != NULL) {

        if (CreateRagdoll(*pxRagdollDescription, xPosition, xOrientation, xImpactStrength, xImpactPosition)) {



            m_uDeathAnimController = 0u;

            DisableIKSolver();
            return true;
        }
    }

    return false;
}















// match: 0x0174A7E0
// Sniper2_Vertebrate_AnimationHandler::CreateRagdoll
bool Sniper2_Vertebrate_AnimationHandler::CreateRagdoll(const Asura_Physics_Ragdoll_Description &xDescription, const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation, const Asura_Vector_3 &xImpactStrength, const Asura_Vector_3 &xImpactPosition)
{
    if (m_pxAnimation == NULL || m_pxAnimation->GetSkin(0u) == NULL || m_pxAnimation->GetTweenStore() == NULL) return false;

    m_xOwnerActor.FlagMovementSystemForDestruction();

    Asura_AnimationAttachment *pxParentAttachment = m_xOwnerActor.GetParentAttachment();
    Asura_Skin_Instance &xSkinInstance = m_xOwnerActor.GetSkinInstance();


    DestroyRagdoll(false);


    m_pxAnimation->GetModelSpaceTransforms();


    Asura_Vector_3 xVelocity;
    m_xOwnerActor.GetCurrentVelocity(xVelocity);

    int iRagDollPriority = GetRagdollPriority();
    if (m_xOwnerActor.IsADeadBody() || m_xOwnerActor.GetHealth() == 0.0f) {

        iRagDollPriority = 1000;
    }
    if (m_xOwnerActor.GetHighPriorityRagdoll()) {

        iRagDollPriority = 10000;
    }

    const float fTimeScale = Asura_Timers::GetGameTimeScale();

    float fTweenTime = dbg_fBaseRagdollTweenTime;
    if (fTimeScale > dbg_fRagdollNoTweenTimescale) {

        fTweenTime *= 2.0f * fTimeScale - fTimeScale * fTimeScale + dbg_fRagdollTimescaleAdjustmentOffset;
    }
    else {

        fTweenTime = 0.0f;
    }



    m_iRagdollHandle = Asura_Ragdoll_Wrapper::Create(m_uOwnerGuid, m_uOwnerGuid, iRagDollPriority, xDescription, m_pxAnimation, xPosition, xOrientation, xVelocity * dbg_fVelocityMultiplier, xImpactStrength, xImpactPosition, fTweenTime);
    Asura_Ragdoll_Wrapper *pxRagdollWrapper = Asura_Ragdoll_Wrapper::GetRagdollWrapper(m_iRagdollHandle);
    Asura_Physics_Ragdoll *pxRagdoll = NULL;
    if (pxRagdollWrapper != NULL) {

        pxRagdollWrapper->SetShouldFadeOut(false);
        pxRagdoll = pxRagdollWrapper->GetPhysicsRagdollPointer();
    }

    if (pxRagdoll != NULL) {

        pxRagdoll->SetAssociatedEntityGuid(m_uOwnerGuid);


        pxRagdoll->SetReportEnvironmentCollisionFX(true);


        pxRagdoll->SetFlagsOfPolysToIgnore(m_xOwnerActor.GetFlagsToIgnore() | pxRagdoll->GetFlagsOfPolysToIgnore() | 0x200);
        pxRagdoll->SetCollisionGroups(8u);
        pxRagdoll->SetCollisionGroupsToCollideWith(~2u);
        pxRagdollWrapper->SetShouldDestroyServerEntity(true);





        xSkinInstance.AddFlags(0x400);
        if (pxParentAttachment != NULL) {

            pxParentAttachment->SetRenderFlagsToAdd(0x8000000);
        }

        return true;

    } else {

        return false;
    }
}








#if 0
// match: 0x0174AF10
// Sniper2_Vertebrate_AnimationHandler::DestroyRagdoll
bool Sniper2_Vertebrate_AnimationHandler::DestroyRagdoll(bool bDestroyEntity)
{
    // pdbx: partial lift (10 of 52 instructions unrecognised)
    Asura_Skin_Instance &xSkinInstance;
    Asura_AnimationAttachment *pxAttachment;
    if (!IsRagdoll()) {
        return false;
    }
    // unrec +0x005E: mov eax, dword ptr [edx + 4]
    // unrec +0x0061: mov ecx, dword ptr [eax + 8]
    // unrec +0x006A: lea ecx, [edx + ecx + 4]
    // unrec +0x006E: call 0xb1c757
    // unrec +0x0073: mov dword ptr [ebp - 0x14], eax
    // unrec +0x0088: mov eax, dword ptr [edx + 4]
    // unrec +0x008B: mov ecx, dword ptr [eax + 8]
    // unrec +0x0094: lea ecx, [edx + ecx + 4]
    // unrec +0x0098: call 0xb05543
    // unrec +0x009D: mov dword ptr [ebp - 0x20], eax
    xSkinInstance.RemoveFlags(1024u);
    if (pxAttachment != NULL) {
        pxAttachment->RemoveRenderFlags(0x8000000);
    }
    Asura_Ragdoll_Wrapper::Destroy(m_iRagdollHandle, bDestroyEntity);
    m_iRagdollHandle = -1;
    return true;
} // pdbx: the closing brace's line entry is line 331












































// match: 0x0174B0A0
// Sniper2_Vertebrate_AnimationHandler::Sniper2_Vertebrate_AnimationHandler
Sniper2_Vertebrate_AnimationHandler::Sniper2_Vertebrate_AnimationHandler(Sniper2_ClientEntity_Actor &xOwner)
    : Sniper2_Actor_AnimationHandler(xOwner), m_xOwnerVertebrate(xOwner), m_iRagdollHandle(-1), m_xSmoothedMoveDirection(Asura_Vector_3(0.0f, 0.0f, 1.0f))
{
    // pdbx: partial lift (4 of 174 instructions unrecognised)
    unsigned int uSpeedItr;
    unsigned int uDirItr;
    unsigned int u;
    m_fMoveAngle = 0.0f;
    m_fSpeedParametric = 0.0f;
    m_pxCurrentSlowAnimData = NULL;
    m_pxCurrentFastAnimData = NULL;
    m_uFootstepsAACAHash = 0u;
    m_fCurrentBlendSpeed = 0.0f;
    m_fWorldspaceMoveAngle = 0.0f;
    m_fBankLeftTimer = 0.0f;
    m_fBankRightTimer = 0.0f;
    m_pxFacialAnimationHandler = NULL;
    m_fLastFadeParametric = 1.0f;
    m_fDefaultDirectionBlendTweenTime = 0.200000003f;
    m_eCurrentSpeedGroupSlow = SNIPER2_MOVESPEED_BEGIN;
    m_eCurrentSpeedGroupFast = SNIPER2_MOVESPEED_SLOW;
    m_uCurrentWeapon = 0u;
    m_eMovementState = SNIPER2_MOVESTATE_BEGIN;
    m_eAimingState = SNIPER2_AIM_LOW;
    m_bIKSolverInitRequested = false;
    m_bSentPlayerDeadMessage = false;
    m_uNumHits = 0u;
    m_fSpeedRestrictionTimer = 0.0f;
    m_fRestrictionDuration = 0.0f;
    m_fFacialExpressionTimer = 0.0f;
    m_uFacialFlinchACHash = 0u;
    m_uFacialAnimControllerHash = 0u;
    m_uFacialAnimGroupHash = 0u;
    m_uLastAlertState = 4u;
    m_uRestAnimControllerHash = 0u;
    m_fFidgetRestFakeTweenTimer = 999.0f;
    m_bHasRecreatedState = false;
    uSpeedItr = 0u;
    for (; uSpeedItr < 2u; uSpeedItr = uSpeedItr + 1) {
        m_auSpeedAACGHash[uSpeedItr] = 0u;
        m_auWeaponAACAHash[uSpeedItr] = 0u;
        m_afCurrentBlendDir[uSpeedItr] = 0.0f;
        m_auCurrentAnimBlendRegion[uSpeedItr] = 0xFFFFFFFF;
        m_auCurrentACWAnimIndex[uSpeedItr] = 0xFFFFFFFF;
        m_auLastAnimBlendRegion[uSpeedItr] = 0xFFFFFFFF;
        uDirItr = 0u;
        for (; uDirItr < 2u; uDirItr = uDirItr + 1) {
            // unrec +0x02EA: lea edx, [ecx + eax*8 + 0x90]
            // unrec +0x02F4: mov dword ptr [edx + eax*4], 0
            // unrec +0x0301: lea edx, [ecx + eax*8 + 0xa0]
            // unrec +0x0313: movss dword ptr [edx + eax*4], xmm0
        }
        m_auBankLeftAACAHash[uSpeedItr] = 0u;
        m_auBankRightAACAHash[uSpeedItr] = 0u;
    }
    m_fWeaponLoweredTimerProportion = Asura_Random::GetFloat(0.0f, 1.0f);
    u = 0u;
    for (; u < 2u; u = u + 1) {
        m_auSkinHashes[u] = 0u;
    }
} // pdbx: the closing brace's line entry is line 408
// pdbx: overlap: the first line entry of Sniper2_Vertebrate_AnimationHandler::~Sniper2_Vertebrate_AnimationHandler is line 420, but line 440 is the first free one
// match: 0x0174B6B0
// Sniper2_Vertebrate_AnimationHandler::~Sniper2_Vertebrate_AnimationHandler
Sniper2_Vertebrate_AnimationHandler::~Sniper2_Vertebrate_AnimationHandler()
{
    ASURA_ASSERT(m_pxBodyRig == NULL, "Still have a body rig, maybe AnimationHandler wasn't Shutdown before destroying?");
    ASURA_ASSERT(m_pxFidgetAnimHandler == NULL, "Still have a fidget animation handler, maybe AnimationHandler wasn't Shutdown before destroying?");
    DisableFacialAnimation();
} // pdbx: the closing brace's line entry is line 427
// pdbx: overlap: the first line entry of Sniper2_Vertebrate_AnimationHandler::Initialise is line 434, but line 449 is the first free one
// match: 0x0174B800
// Sniper2_Vertebrate_AnimationHandler::Initialise
void Sniper2_Vertebrate_AnimationHandler::Initialise()
{
    // pdbx: partial lift (5 of 170 instructions unrecognised)
    const Asura_Blueprint *pxBlueprint;
    Asura_AnimationController_Group *pxFacialAnimGroup;
    Asura_AnimationBlend *pxBlend;
    static unsigned char ucIgnore;
    class Sniper2_Vertebrate_AnimationHandler::Initialise::__l28::InitiallyHiddenSkinElementEnumerator;
    Sniper2_Actor_AnimationHandler::Initialise();
    ASURA_ASSERT(m_pxBodyRig == NULL, "Already have a body rig, maybe AnimationHandler wasn't Shutdown before re-initialising?");
    m_pxBodyRig = new Sniper2_Animation_BodyRig(m_xOwnerVertebrate);
    ASURA_ASSERT(m_pxFidgetAnimHandler == NULL, "Already have a fidget animation engine, maybe AnimationHandler wasn't Shutdown before re-initialising?");
    m_pxFidgetAnimHandler = new Sniper2_Actor_FidgetAnimHandler(m_xOwnerVertebrate);
    m_bIKSolverInitRequested = true;
    InitialiseIKSolver();
    m_bIKSolverInitRequested = false;
    // unrec +0x01AB: mov eax, dword ptr [edx + 4]
    // unrec +0x01AE: mov ecx, dword ptr [eax + 4]
    // unrec +0x01B7: lea ecx, [edx + ecx + 4]
    // unrec +0x01BB: call 0xaea7fc
    // unrec +0x01C0: mov dword ptr [ebp - 0x14], eax
    if (pxBlueprint != NULL) {
        m_fRestrictionDuration = pxBlueprint->GetParameterAsFloat(0x15BDDBFA, 0.0f);
        if (m_pxAnimation != NULL) {









            Sniper2_Vertebrate_AnimationHandler::Initialise::__l28::InitiallyHiddenSkinElementEnumerator xEnumerator(*m_pxAnimation);

            pxBlueprint->EnumerateParameters(0x57D947D9, 2u, xEnumerator);
        }
    }

    m_uFacialAnimGroupHash = 0xE4142E50;
    pxBlend = new Asura_AnimationBlend(1.0f);
    pxFacialAnimGroup = GetAnimation()->CreateControllerGroup(m_uFacialAnimGroupHash, 5u, 24576u, pxBlend, NULL);
    m_uFacialAnimGroupHash = pxFacialAnimGroup->GetControllerHash();
}
// pdbx: 0x0174BBC0 `Sniper2_Vertebrate_AnimationHandler::Initialise'::`28'::InitiallyHiddenSkinElementEnumerator::InitiallyHiddenSkinElementEnumerator (compiler-generated, line 470)
// pdbx: 0x0174BC30 `Sniper2_Vertebrate_AnimationHandler::Initialise'::`28'::InitiallyHiddenSkinElementEnumerator::BeginEnumeration (compiler-generated, line 472)
// pdbx: 0x0174BC70 `Sniper2_Vertebrate_AnimationHandler::Initialise'::`28'::InitiallyHiddenSkinElementEnumerator::Enumerate (compiler-generated, line 474)
// pdbx: 0x0174BCF0 `Sniper2_Vertebrate_AnimationHandler::Initialise'::`28'::InitiallyHiddenSkinElementEnumerator::EndEnumeration (compiler-generated, line 482)
// pdbx: overlap: the first line entry of Sniper2_Vertebrate_AnimationHandler::Shutdown is line 499, but line 500 is the first free one
// match: 0x0174BDF0
// Sniper2_Vertebrate_AnimationHandler::Shutdown
void Sniper2_Vertebrate_AnimationHandler::Shutdown()
{
    unsigned int u;
    DisableFacialAnimation();
    ShutdownIKSolver();
    if (IsRagdoll()) {
        Asura_Ragdoll_Wrapper::Destroy(m_iRagdollHandle, false);
        m_iRagdollHandle = -1;
    }
    if (m_pxBodyRig != NULL) {
    } else {
    }
    m_pxBodyRig = NULL;
    Sniper2_Actor_AnimationHandler::Shutdown();
    u = 0u;
    for (; u < 2u; u = u + 1) {
        m_auSkinHashes[u] = 0u;
    }
}
// match: 0x0174BF40
// Sniper2_Vertebrate_AnimationHandler::UpdateSkin
void Sniper2_Vertebrate_AnimationHandler::UpdateSkin()
{
    // pdbx: partial lift (2 of 120 instructions unrecognised)
    unsigned int uFirstIndex;
    const Asura_Hierarchy_Skin *pxFirstSkin;
    unsigned int u;
    unsigned int uSkinHash;
    const Asura_Hierarchy_Skin *pxNewSkin;
    static unsigned char ucIgnore;
    const bool bSetupOK;


    m_uSkinHash = m_xOwnerVertebrate.GetSkinHashIDByIndex(0u);
    uFirstIndex = 0u;


    if (m_pxAnimation == NULL) {

        m_pxAnimation = new Asura_Animation(m_uSkinHash);

        uFirstIndex = uFirstIndex + 1;
    }


    if (m_pxAnimation != NULL) {

        pxFirstSkin = m_pxAnimation->GetSkin(0u);


        u = uFirstIndex;
        for (; u < 2u; u = u + 1) {

            uSkinHash = m_xOwnerVertebrate.GetSkinHashIDByIndex(u);

            m_auSkinHashes[u] = uSkinHash;

            pxNewSkin = Asura_Animation_System::GetSkinByHash(uSkinHash);

            if (pxNewSkin == NULL) {


                AsuraAssert_CheckForInitialise();
                if (ucIgnore != g_ucAssertIgnoreCounter && m_auSkinHashes[u] != 0u) {
                    bSetupOK = Asura_AssertfSetup("c:\\sourcecode\\asura_root\\project\\sniperv2\\game\\independent\\actor\\vertebrates\\sniper2_vertebrate_animationhandler.cpp", 526 + 40, "m_auSkinHashes[u] == ASURA_HASH_ID_UNSET", &ucIgnore);
                    if (bSetupOK) {
                        if (Asura_AssertfFired("Failed to find skin with hash %08x.", m_auSkinHashes[u])) {
                            // unrec +0x018E: int3
                        }
                    }
                }
            } else {
                if (u != 0u && pxFirstSkin != NULL) {
                    if (pxFirstSkin->NumberOfBones == pxNewSkin->NumberOfBones) {
                        m_pxAnimation->SetSkin(uSkinHash, u);
                    }
                    // unrec +0x01BE: jmp 0x174c010
                    EnableFacialAnimation();
                }
            }
        }
    }
} // pdbx: the closing brace's line entry is line 582
// pdbx: overlap: the first line entry of Sniper2_Vertebrate_AnimationHandler::Update is line 588, but line 586 is the first free one
// match: 0x0174C1A0
// Sniper2_Vertebrate_AnimationHandler::Update
void Sniper2_Vertebrate_AnimationHandler::Update()
{
    // pdbx: partial lift (28 of 501 instructions unrecognised)
    Sniper2_MovementState ePrevious;
    bool bDontRagdollNow;
    Sniper2_Player *pxPlayer;
    const Asura_AnimationController_Animation *pxController;
    Asura_Ragdoll_Wrapper *pxRagdollWrapper;
    float fMin;
    float fTimer;
    float fMax;
    bool bKindOfTween;
    float fCurrent;
    float fSlice;
    float fTimeLeft;
    if (0.0f >= Asura_Timers::GetGameTimeScale()) {
        return;
    }
    // unrec +0x0047: mov eax, dword ptr [edx + 4]
    // unrec +0x004A: mov ecx, dword ptr [eax + 8]
    // unrec +0x0053: lea ecx, [edx + ecx + 4]
    // unrec +0x0057: call 0xb040d5
    // unrec +0x005C: movzx eax, al
    // unrec +0x005F: test eax, eax
    // unrec +0x0061: jne 0x174c288
    if (!IsRagdoll() && !m_bHasRecreatedState) {
        UpdateMovementParametrics();
        ePrevious = m_eMovementState;
        UpdateAnimState();
        UpdateWeaponAnims(ePrevious);
        UpdateAimAndTurnAnims();
        EnableFacialAnimation();
    } else {
        if (IsRagdoll()) {
            DisableFacialAnimation();
        }
    }
    if (m_xOwnerActor.GetGroundType()) {
        // unrec +0x012E: mov eax, dword ptr [edx + 4]
        // unrec +0x0131: mov ecx, dword ptr [eax + 8]
        // unrec +0x013A: lea ecx, [edx + ecx + 4]
        // unrec +0x013E: call 0xb040d5
        // unrec +0x0143: movzx eax, al
        // unrec +0x0146: test eax, eax
        // unrec +0x0148: je 0x174c368
        if (!m_xOwnerActor.IsMoveInProgress()) {
            // unrec +0x0184: mov eax, dword ptr [edx + 4]
            // unrec +0x0187: mov ecx, dword ptr [eax + 8]
            // unrec +0x0190: lea ecx, [edx + ecx + 4]
            // unrec +0x0194: call 0xb040d5
            // unrec +0x0199: movzx eax, al
            // unrec +0x019C: test eax, eax
            // unrec +0x019E: je 0x174c34e
            m_xIKSolver.DisableRootBoneShift();
            m_xIKSolver.DisableRootBoneMovement(dbg_fIKBlendOutTime);
        } else {
            m_xIKSolver.EnableRootBoneMovement(dbg_fIKBlendOutTime);
        }
        // unrec +0x01F2: mov eax, dword ptr [edx + 4]
        // unrec +0x01F5: mov ecx, dword ptr [eax + 8]
        // unrec +0x01FE: lea ecx, [edx + ecx + 4]
        // unrec +0x0202: call 0xb040d5
        // unrec +0x0207: movzx eax, al
        // unrec +0x020A: test eax, eax
        // unrec +0x020C: je 0x174c47e
        if (m_iRagdollHandle == -1) {
            bDontRagdollNow = false;
            if (m_xOwnerActor.IsLocalPlayer()) {
                pxPlayer = Sniper2_Game_Core::GetPlayer();
                if (pxPlayer != NULL) {
                    if (pxPlayer->IsBulletCamActive()) {
                        bDontRagdollNow = true;
                    }
                }
            }
            if (!bDontRagdollNow && m_uDeathAnimController != 0u) {
                pxController = m_pxAnimation->GetControllerAnimationFromHash(m_uDeathAnimController);
                if (pxController != NULL) {
                    if (pxController->IsFinished()) {
                        m_xOwnerActor.MakeRagdoll(Asura_Maths::ZeroVector3, Asura_Maths::ZeroVector3, NULL, NULL);
                    }
                    if (IsRagdoll()) {
                        pxRagdollWrapper = Asura_Ragdoll_Wrapper::GetRagdollWrapper(m_iRagdollHandle);
                        if (m_pxAnimation != NULL && pxRagdollWrapper != NULL) {
                            if (pxRagdollWrapper->IsFadingOut()) {
                                UpdateRagdollFading(pxRagdollWrapper);
                            }
                        }
                        if (pxRagdollWrapper != NULL) {
                            StartRagdollFadingIfAppropriate(pxRagdollWrapper);
                        }
                    }
                    Sniper2_Actor_AnimationHandler::Update();
                    UpdateIKChainsStatus(false);
                    if (!AreAnyFlinchPlaying() && m_uNumHits != 0u) {
                        m_fSpeedRestrictionTimer = m_fSpeedRestrictionTimer - Asura_Timers::GetGameTimeSlice();
                        if (0.0f >= m_fSpeedRestrictionTimer) {
                            m_uNumHits = 0u;
                            m_fSpeedRestrictionTimer = 0.0f;
                        }
                    }
                    if (m_xOwnerActor.IsPlayer()) {
                        if (GetCurrentAnimStateData()) {
                            fMin = GetCurrentAnimStateData()->GetWeaponLoweredMinTimer();
                            fMax = GetCurrentAnimStateData()->GetWeaponLoweredMaxTimer();
                            bKindOfTween = true;
                            if (m_pxFidgetAnimHandler != NULL) {
                                if (m_pxFidgetAnimHandler->IsPlayingFidget()) {
                                    fMin = Sniper2_Actor_FidgetAnimHandler::GetRestMinTimerOverride();
                                    fMax = Sniper2_Actor_FidgetAnimHandler::GetRestMaxTimerOverride();
                                } else {
                                    if (m_xOwnerActor.GetCurrentWeapon()) {
                                        if (m_xOwnerActor.GetCurrentWeapon()->IsUsing(false)) {
                                            if (m_xOwnerActor.GetCurrentWeapon()->GetUsageType() != 1u) {
                                                bKindOfTween = false;
                                                m_fFidgetRestFakeTweenTimer = dgb_fRestFidgetTweenDuration;
                                            }
                                        }
                                    }
                                }
                                fTimer = (fMax - fMin) * m_fWeaponLoweredTimerProportion + fMin;
                                if (m_pxAnimation != NULL) {
                                } else {
                                }
                                pxController = NULL;
                                if (pxController != NULL) {
                                    fCurrent = pxController->GetParametricTimer();
                                    if (fTimer != fCurrent) {
                                        if (bKindOfTween && dgb_fRestFidgetTweenDuration > m_fFidgetRestFakeTweenTimer) {
                                            fTimeLeft = dgb_fRestFidgetTweenDuration - m_fFidgetRestFakeTweenTimer;
                                            fSlice = Asura_Timers::GetGameTimeSlice();
                                            fTimeLeft = Asura_Maths::Max<float>(fSlice, fTimeLeft);
                                            fTimer = Asura_Maths::Lerp(fCurrent, fTimer, fSlice / fTimeLeft);
                                            m_fFidgetRestFakeTweenTimer = m_fFidgetRestFakeTweenTimer + fSlice;
                                        }
                                        pxController->SetParametricTimer(fTimer, true);
                                    }
                                } else {
                                    if (dgb_fRestFidgetTweenDuration > m_fFidgetRestFakeTweenTimer) {
                                        m_fFidgetRestFakeTweenTimer = Asura_Timers::GetGameTimeSlice() + m_fFidgetRestFakeTweenTimer;
                                    }
                                }
                                UpdateFacialExpression();
                            }
                        }
                    }
                }
            }
        }
    }
} // pdbx: the closing brace's line entry is line 729
// pdbx: overlap: the first line entry of Sniper2_Vertebrate_AnimationHandler::UpdateFacialExpression is line 733, but line 740 is the first free one
// match: 0x0174CD50
// Sniper2_Vertebrate_AnimationHandler::UpdateFacialExpression
void Sniper2_Vertebrate_AnimationHandler::UpdateFacialExpression()
{
    // pdbx: partial lift (15 of 346 instructions unrecognised)
    unsigned int uAlertState;
    Asura_AnimationController_Animation *pxFacialAnimController;
    Asura_Blueprint *pxBlueprint;
    unsigned int uFacialBlueprintHash;
    Asura_Blueprint *pxFacialExpressionBP;
    unsigned int uAnimHashID;
    Asura_Blueprint *pxExpressionBP;
    unsigned int uAlrtBP;
    unsigned int uFacialParamHash;
    unsigned int uNumExpressions;
    unsigned int uSupsBP;
    unsigned int uAggBP;
    unsigned int uPassBP;
    unsigned int uFlags;
    Asura_AnimationController_Group *pxFacialAnimGroup;
    Asura_AnimationBlend_Tween *pxFacialAnimBlend;
    if (!m_xOwnerActor.IsRagdoll()) {
        // unrec +0x005D: mov eax, dword ptr [edx + 4]
        // unrec +0x0060: mov ecx, dword ptr [eax + 8]
        // unrec +0x0069: lea ecx, [edx + ecx + 4]
        // unrec +0x006D: call 0xb040d5
        // unrec +0x0072: movzx eax, al
        // unrec +0x0075: test eax, eax
        // unrec +0x0077: jne 0x174cdd7
        if (m_bHasRecreatedState) {
            return;
        }
        uAlertState = m_xOwnerActor.GetCurrentAlertState();
        uAlertState = 2u;
        if (m_xOwnerActor.IsInitiallyAlerted() && m_uLastAlertState != 3u) {
            uAlertState = 2u;
            if (m_uLastAlertState == 2u) {
                pxFacialAnimController = GetAnimation()->GetControllerAnimationFromHash(m_uFacialAnimControllerHash);
                if (pxFacialAnimController == NULL) {
                    uAlertState = 3u;
                } else {
                    if (pxFacialAnimController->IsFinished()) {
                        uAlertState = 3u;
                    }
                }
            }
        }
        m_fFacialExpressionTimer = m_fFacialExpressionTimer - Asura_Timers::GetGameTimeSlice();
        if (0.0f >= m_fFacialExpressionTimer) {
            if (uAlertState == 2u) {
                if (uAlertState != m_uLastAlertState) {
                    // unrec +0x0182: mov eax, dword ptr [edx + 4]
                    // unrec +0x0185: mov ecx, dword ptr [eax + 4]
                    // unrec +0x018E: lea ecx, [edx + ecx + 4]
                    // unrec +0x0192: call 0xaea7fc
                    // unrec +0x0197: mov dword ptr [ebp - 0x2c], eax
                    if (pxBlueprint != NULL) {
                        uFacialBlueprintHash = pxBlueprint->GetParameterAsHash(0xA8D34B0F, 0u);
                        if (uFacialBlueprintHash != 0u) {
                            pxFacialExpressionBP = Asura_Blueprint_System::GetBlueprintByHashID(0xA8D34B0F, uFacialBlueprintHash);
                            if (pxFacialExpressionBP != NULL) {
                                uAnimHashID = 0u;
                                if (uAlertState != 1u) {
                                    if (uAlertState != 2u) {
                                        if (uAlertState != 3u) {
                                            // unrec +0x0211: jmp 0x174d13d
                                            uAlrtBP = pxFacialExpressionBP->GetParameterAsHash(0xE98C4E0A, 0u);
                                            pxExpressionBP = Asura_Blueprint_System::GetBlueprintByHashID(0xA8D34B0F, uAlrtBP);
                                            if (pxExpressionBP != NULL) {
                                                uNumExpressions = pxExpressionBP->GetParameterAsInt(0x6048C595, 0);
                                                uFacialParamHash = 0u;
                                                if (uNumExpressions <= 1u) {
                                                    uFacialParamHash = 0x3E6E3065;
                                                } else {
                                                    uFacialParamHash = Asura_Random::GetIntU(0u, uNumExpressions - 1) + 0x3E6E3065;
                                                }
                                                uAnimHashID = pxExpressionBP->GetParameterAsHash(uFacialParamHash, 0u);
                                            }
                                            // unrec +0x0294: jmp 0x174d1e2
                                            uSupsBP = pxFacialExpressionBP->GetParameterAsHash(0x7F6FB5D, 0u);
                                            pxExpressionBP = Asura_Blueprint_System::GetBlueprintByHashID(0xA8D34B0F, uSupsBP);
                                            if (pxExpressionBP != NULL) {
                                                uNumExpressions = pxExpressionBP->GetParameterAsInt(0x6048C595, 0);
                                                uFacialParamHash = 0u;
                                                if (uNumExpressions <= 1u) {
                                                    uFacialParamHash = 0xDE8E1E32;
                                                } else {
                                                    uFacialParamHash = Asura_Random::GetIntU(0u, uNumExpressions - 1) - 0x2171E1CE;
                                                }
                                                uAnimHashID = pxExpressionBP->GetParameterAsHash(uFacialParamHash, 0u);
                                            }
                                        } else {
                                            uAggBP = pxFacialExpressionBP->GetParameterAsHash(0x445FDC04, 0u);
                                            pxExpressionBP = Asura_Blueprint_System::GetBlueprintByHashID(0xA8D34B0F, uAggBP);

                                            if (pxExpressionBP != NULL) {

                                                uNumExpressions = pxExpressionBP->GetParameterAsInt(0x6048C595, 0);
                                                uFacialParamHash = 0u;

                                                if (uNumExpressions <= 1u) {

                                                    uFacialParamHash = 0xCF45282B;

                                                } else {

                                                    uFacialParamHash = Asura_Random::GetIntU(0u, uNumExpressions - 1) - 0x30BAD7D5;
                                                }

                                                uAnimHashID = pxExpressionBP->GetParameterAsHash(uFacialParamHash, 0u);
                                            }

                                            // unrec +0x03E8: jmp 0x174d1e2





                                            uPassBP = pxFacialExpressionBP->GetParameterAsHash(0xD0CA6F27, 0u);
                                            pxExpressionBP = Asura_Blueprint_System::GetBlueprintByHashID(0xA8D34B0F, uPassBP);

                                            if (pxExpressionBP != NULL) {

                                                uNumExpressions = pxExpressionBP->GetParameterAsInt(0x6048C595, 0);
                                                uFacialParamHash = 0u;

                                                if (uNumExpressions <= 1u) {

                                                    uFacialParamHash = 0x357D9E28;

                                                } else {

                                                    uFacialParamHash = Asura_Random::GetIntU(0u, uNumExpressions - 1) + 0x357D9E28;
                                                }

                                                uAnimHashID = pxExpressionBP->GetParameterAsHash(uFacialParamHash, 0u);
                                            }
                                        }




                                        if (uAnimHashID != 0u) {

                                            pxFacialAnimGroup = GetAnimation()->GetControllerGroupFromHash(m_uFacialAnimGroupHash);
                                            pxFacialAnimBlend = new Asura_AnimationBlend_Tween(0.200000003f, false);
                                            pxFacialAnimBlend->SetPlayOnStateIn(true);

                                            uFlags = 0x1000D;

                                            if (uAlertState == 2u) {

                                                uFlags = 13u;
                                            }

                                            pxFacialAnimController = GetAnimation()->CreateControllerAnimation(uFlags, 24576u, uAnimHashID, pxFacialAnimBlend, pxFacialAnimGroup);
                                            m_uFacialAnimControllerHash = pxFacialAnimController->GetControllerHash();
                                            m_fFacialExpressionTimer = 10.0f;
                                        }





                                        m_uLastAlertState = uAlertState;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
} // pdbx: the closing brace's line entry is line 907
// data: 0x01E68158
float dbg_fBankAnimsMinRateOfTurn; // dynamic initializer 0x018F3F40
// data: 0x01E68170
float dbg_fRotateDirectionMaxAngle; // dynamic initializer 0x018F3F90


















































// match: 0x0174D480
// Sniper2_Vertebrate_AnimationHandler::UpdateMovementParametrics
void Sniper2_Vertebrate_AnimationHandler::UpdateMovementParametrics()
{
    // pdbx: partial lift (98 of 1205 instructions unrecognised)
    bool bDirectionChange;
    Sniper2_MovementSpeed eTargetSpeed;
    float fObjectSpaceMoveDirAngle;
    Sniper2_MovementSpeed eBaseTargetSpeed;
    float fTimeLeft;
    bool bInstantDirectionUpdate;
    float fTargetAngle;
    bool bInstantSpeedUpdate;
    const Sniper2_InventoryWeapon_RangedWeapon *pxCurrentWeapon;
    const float fTimeSlice;
    float fAngleDiff;
    const bool bFiring;
    const Asura_Matrix_3x3 &xOrientation;
    const Asura_Matrix_3x3 &xOri;
    const float fCosineAngleChange;
    float fMaxAngleForMinAngVel;
    float fMinAngVel;
    float fMinAngleForMinAngVel;
    float fMaxAngVel;
    const Asura_Blueprint *pxMovesBlueprint;
    unsigned int uWeaponBPHash;
    Sniper2_AimingState eAimingState;
    Sniper2_MovementState eMovementState;
    bool bMoveStarted;
    const Sniper2_InventoryWeapon_RangedWeapon *pxWeapon;
    static unsigned char ucIgnore;
    const bool bSetupOK;
    Sniper2_MovementSpeed eTestSpeed;
    const Sniper2_Actor_AnimStateData *pxTestData;
    const int iIncrement;
    Sniper2_MovementSpeed eCurrentSpeed;
    float fChange;
    float fChangeRate;
    const float fNewWorldspaceMoveAngle;
    const float fBankChange;
    const float fActualChange;
    if (m_xOwnerActor.IsControlledByBulletCam()) {
        return;
    }
    Asura_Vector_3 xBaseTargetMoveDir(Asura_Maths::ZeroVector3);
    eBaseTargetSpeed = SNIPER2_MOVESPEED_BEGIN;
    if (!m_xOwnerActor.IsLocalPlayer()) {
        if (m_xOwnerActor.IsAIActor()) {
            if (Asura_Network::IsServer()) {
                Asura_AVector3 xMovementDirection;
                m_xOwnerActor.GetMovementDirection(xMovementDirection);
                xBaseTargetMoveDir = xMovementDirection;
                // unrec +0x00F3: mov eax, dword ptr [edx + 4]
                // unrec +0x00F6: mov ecx, dword ptr [eax + 8]
                // unrec +0x00FF: mov eax, dword ptr [edx + 4]
                // unrec +0x0102: mov edx, dword ptr [eax + 8]
                // unrec +0x010B: lea edx, [eax + edx + 4]
                // unrec +0x0115: mov eax, dword ptr [eax + ecx + 4]
                // unrec +0x011B: mov ecx, edx
                // unrec +0x011D: mov edx, dword ptr [eax + 8]
                // unrec +0x0120: call edx
                // unrec +0x0129: mov dword ptr [ebp - 0x4c], eax
                xBaseTargetMoveDir = xOrientation.ApplyTranspose(xBaseTargetMoveDir);
                eBaseTargetSpeed = m_xOwnerActor.GetMovementSpeed();
            } else {
                Asura_Vector_3 xVel;
                // unrec +0x0191: mov ecx, dword ptr [eax + 4]
                // unrec +0x0194: mov edx, dword ptr [ecx + 8]
                // unrec +0x019D: lea ecx, [eax + edx + 4]
                // unrec +0x01A7: mov eax, dword ptr [edx + 4]
                // unrec +0x01AA: mov edx, dword ptr [eax + 8]
                // unrec +0x01B3: mov edx, dword ptr [eax + edx + 4]
                // unrec +0x01B7: mov eax, dword ptr [edx + 0xc]
                // unrec +0x01BA: call eax
                // unrec +0x01D5: mov eax, dword ptr [edx + 4]
                // unrec +0x01D8: mov ecx, dword ptr [eax + 8]
                // unrec +0x01E1: mov eax, dword ptr [edx + 4]
                // unrec +0x01E4: mov edx, dword ptr [eax + 8]
                // unrec +0x01ED: lea edx, [eax + edx + 4]
                // unrec +0x01F7: mov eax, dword ptr [eax + ecx + 4]
                // unrec +0x01FD: mov ecx, edx
                // unrec +0x01FF: mov edx, dword ptr [eax + 8]
                // unrec +0x0202: call edx
                // unrec +0x020B: mov dword ptr [ebp - 0x6c], eax
                Asura_Vector_3 xDown(xOri.e12, xOri.e22, xOri.e32);
                // unrec +0x0240: push ecx
                // unrec +0x0241: fstp dword ptr [esp]
                // unrec +0x024E: call 0xaf94e1
                // unrec +0x0253: push eax
                // unrec +0x025E: call 0xb18f08
                // unrec +0x0263: push eax
                // unrec +0x0267: call 0xae681e
                xBaseTargetMoveDir = xOri.ApplyTranspose(xVel);
                eBaseTargetSpeed = m_xOwnerActor.GetMovementSpeed();
            }
            eTargetSpeed = eBaseTargetSpeed;
            Asura_Vector_3 xMoveDir(xBaseTargetMoveDir);
            Asura_Vector_3 xCurrent(m_xSmoothedMoveDirection.GetCurrentValue());
            Asura_Vector_3 xMoveDirChange = xMoveDir - xCurrent;
            // unrec +0x0309: push ecx
            // unrec +0x030A: fstp dword ptr [esp]
            // unrec +0x0315: push ecx
            // unrec +0x0316: fstp dword ptr [esp]
            // unrec +0x0319: call 0x174ef50
            // unrec +0x0321: fstp dword ptr [ebp - 0xd4]
            // unrec +0x0342: fstp dword ptr [esp]
            // unrec +0x0345: call 0x174eef0
            // unrec +0x034D: fstp dword ptr [ebp - 0xe0]
            bInstantDirectionUpdate = false;
            bInstantSpeedUpdate = false;
            bDirectionChange = false;
            if (m_xOwnerActor.IsAIActor() && m_uNumHits != 0u) {
                eTargetSpeed = Asura_Maths::ClampToRange<int>(eTargetSpeed - m_uNumHits, 0, eTargetSpeed);
            }
            if (!GetCanUpdateAnimStateData()) {
                bInstantDirectionUpdate = true;
                bInstantSpeedUpdate = true;
            }
            if (m_xOwnerActor.IsInCover(false)) {
                if (m_xOwnerActor.IsEmergedTop()) {
                    if (m_xOwnerActor.IsMoveInProgress()) {
                        if (m_xOwnerActor.IsFacingLeftInCover()) {
                            xMoveDir = Asura_Vector_3(1.0f, 0.0f, 0.0f);
                        } else {
                            if (m_xOwnerActor.IsFacingRightInCover()) {
                                xMoveDir = Asura_Vector_3(-1.0f, 0.0f, 0.0f);
                            } else {
                                xMoveDir = Asura_Maths::ZeroVector3;
                            }
                        }
                        if (!xMoveDir.ApproximatelyEquals(xCurrent, 9.99999997e-07f)) {
                            if (m_eCurrentSpeedGroupSlow == SNIPER2_MOVESPEED_BEGIN) {
                                if (m_fSpeedParametric > 0.0f) {
                                    eTargetSpeed = SNIPER2_MOVESPEED_BEGIN;
                                    xMoveDir.x = -xMoveDir.x;
                                    bDirectionChange = true;
                                }
                                bInstantDirectionUpdate = true;
                                // unrec +0x0557: jmp 0x174da5f
                                if (m_fSpeedParametric == 0.0f && m_eCurrentSpeedGroupSlow == SNIPER2_MOVESPEED_BEGIN) {
                                    bInstantDirectionUpdate = true;
                                } else {
                                    if (m_xOwnerActor.IsPlayer() && fAngleDiff > dbg_fRotateDirectionMaxAngle) {
                                        eTargetSpeed = SNIPER2_MOVESPEED_BEGIN;
                                        xMoveDir = xCurrent;
                                        bDirectionChange = true;
                                    }
                                }
                                if (!m_xOwnerActor.IsEnteringCover()) {
                                    if (!m_xOwnerActor.IsAtEndOfCover()) {
                                        if (!m_xOwnerActor.IsEmergingFromCover()) {
                                            if (m_xOwnerActor.IsEmergedFromCover()) {
                                                if (!m_xOwnerActor.IsEmergedTop()) {
                                                    eTargetSpeed = SNIPER2_MOVESPEED_BEGIN;
                                                }
                                            }
                                            fTimeSlice = Asura_Timers::GetGameTimeSlice();
                                            // unrec +0x065F: fxch st(1)
                                            // unrec +0x0661: fcompi st(1)
                                            // unrec +0x0663: fstp st(0)
                                            // unrec +0x0665: jbe 0x174dbb5
                                            if (bInstantDirectionUpdate) {
                                                // unrec +0x0697: mov edx, dword ptr [eax + 0x10]
                                                // unrec +0x069A: call edx
                                            } else {
                                                fCosineAngleChange = xMoveDir * xCurrent;
                                                if (0.999899983f > fCosineAngleChange) {
                                                    m_xOwnerActor.GetMovementDirectionInterpolationData(fMinAngVel, fMaxAngVel, fMaxAngleForMinAngVel, fMinAngleForMinAngVel);
                                                    m_xSmoothedMoveDirection.SetTargetWithAngularVelocity(xMoveDir, fMaxAngleForMinAngVel, fMinAngVel, fMinAngleForMinAngVel, fMaxAngVel);
                                                }
                                            }
                                            // unrec +0x075A: mov edx, dword ptr [eax + 0x14]
                                            // unrec +0x075D: call edx
                                            xMoveDir = m_xSmoothedMoveDirection.GetCurrentValue();
                                            // unrec +0x0798: push ecx
                                            // unrec +0x0799: fstp dword ptr [esp]
                                            // unrec +0x07A7: push ecx
                                            // unrec +0x07A8: fstp dword ptr [esp]
                                            // unrec +0x07AB: call 0x174ef50
                                            // unrec +0x07B3: fsubr dword ptr [0x1e68174]
                                            // unrec +0x07B9: push ecx
                                            // unrec +0x07BA: fstp dword ptr [esp]
                                            // unrec +0x07BD: call 0x174f0e0
                                            // unrec +0x07C5: fchs
                                            // unrec +0x07C7: fstp dword ptr [ebp - 0x158]
                                            m_fMoveAngle = fObjectSpaceMoveDirAngle;
                                            pxCurrentWeapon = m_xOwnerActor.GetCurrentWeapon();
                                            if (pxCurrentWeapon != NULL) {
                                                if (pxCurrentWeapon->IsUsing(false)) {
                                                    bFiring = pxCurrentWeapon->GetCurrentUsageType() != 1u;
                                                    if (!m_xOwnerActor.IsChangeToRunAllowed() && eTargetSpeed > SNIPER2_MOVESPEED_SLOW) {
                                                        eTargetSpeed = SNIPER2_MOVESPEED_SLOW;
                                                    }
                                                    if (!m_xOwnerActor.IsMoveInProgress() && m_xMoveNextAnimOverrideData.m_uFlags == 0u && fTimeSlice > 0.0f) {
                                                        pxMovesBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(0x29B7D08B, m_xOwnerActor.GetMovesBPHashID());
                                                        if (pxMovesBlueprint != NULL) {
                                                            eAimingState = GetNewAimingState();
                                                            eMovementState = GetNewMovementState();
                                                            pxWeapon = m_xOwnerActor.GetCurrentWeapon();
                                                            if (pxWeapon != NULL) {
                                                            } else {
                                                            }
                                                            uWeaponBPHash = 0u;
                                                            AsuraAssert_CheckForInitialise();
                                                            if (ucIgnore != g_ucAssertIgnoreCounter && uWeaponBPHash == 0u) {
                                                                bSetupOK = Asura_AssertfSetup("c:\\sourcecode\\asura_root\\project\\sniperv2\\game\\independent\\actor\\vertebrates\\sniper2_vertebrate_animationhandler.cpp", 974 + 162, "uWeaponBPHash", &ucIgnore);
                                                                if (bSetupOK) {
                                                                    if (Asura_AssertfFired("Actor %u has no current weapon", m_uOwnerGuid)) {
                                                                        // unrec +0x09C9: int3
                                                                    }
                                                                }
                                                            }
                                                            bMoveStarted = false;
                                                            if (bDirectionChange) {
                                                                eTestSpeed = eBaseTargetSpeed;
                                                                for (; !bMoveStarted && eTestSpeed > SNIPER2_MOVESPEED_BEGIN; eTestSpeed = eTestSpeed - 1) {
                                                                    pxTestData = Sniper2_Actor_AnimStateData::GetAnimStateData(uWeaponBPHash, eAimingState, eMovementState, eTestSpeed);
                                                                    bMoveStarted = StartTransitionMove(pxMovesBlueprint, pxTestData, fTargetAngle, eTestSpeed, false);
                                                                }
                                                            }
                                                            if (!bMoveStarted) {
                                                                if (!m_xOwnerActor.IsAtEndOfCover()) {
                                                                    if (m_fSpeedParametric >= 0.5f) {
                                                                    } else {
                                                                    }
                                                                    eCurrentSpeed = m_eCurrentSpeedGroupSlow;
                                                                    // unrec +0x0ADC: lea ecx, [ecx + ecx - 1]
                                                                    // unrec +0x0AE0: mov dword ptr [ebp - 0x1f4], ecx
                                                                    eTestSpeed = eTargetSpeed;
                                                                    for (; !bMoveStarted && eTestSpeed != eCurrentSpeed; eTestSpeed = eTestSpeed + iIncrement) {
                                                                        pxTestData = Sniper2_Actor_AnimStateData::GetAnimStateData(uWeaponBPHash, eAimingState, eMovementState, eTestSpeed);
                                                                        bMoveStarted = StartTransitionMove(pxMovesBlueprint, pxTestData, m_fMoveAngle, eTestSpeed, false);
                                                                    }
                                                                    if (!bMoveStarted) {
                                                                        pxTestData = Sniper2_Actor_AnimStateData::GetAnimStateData(uWeaponBPHash, eAimingState, eMovementState, eCurrentSpeed);
                                                                        bMoveStarted = StartTransitionMove(pxMovesBlueprint, pxTestData, m_fMoveAngle, eCurrentSpeed, true);
                                                                    }
                                                                }
                                                            }
                                                        }
                                                    }
                                                    fTimeLeft = Asura_Timers::GetGameTimeSlice();
                                                    while (fTimeLeft > 0.0f) {
                                                        if (eTargetSpeed >= m_eCurrentSpeedGroupFast) {
                                                            if (bInstantSpeedUpdate) {
                                                                m_eCurrentSpeedGroupSlow = eTargetSpeed - 1;
                                                                m_eCurrentSpeedGroupFast = eTargetSpeed;
                                                                m_fSpeedParametric = 1.0f;
                                                                fTimeLeft = 0.0f;
                                                            } else {
                                                                if (m_fSpeedParametric == 1.0f) {
                                                                    if (eTargetSpeed > m_eCurrentSpeedGroupFast) {
                                                                        m_eCurrentSpeedGroupSlow = m_eCurrentSpeedGroupSlow + 1;
                                                                        m_eCurrentSpeedGroupFast = m_eCurrentSpeedGroupFast + 1;
                                                                        m_fSpeedParametric = 0.0f;
                                                                    } else {
                                                                        fTimeLeft = 0.0f;
                                                                    }
                                                                } else {
                                                                    fChangeRate = 0.0f;
                                                                    if (m_xOwnerActor.IsAIActor()) {
                                                                        if (bFiring) {
                                                                            // unrec +0x0D30: movss xmm0, dword ptr [edx + eax*4 + 0x1a39e70]
                                                                            // unrec +0x0D39: movss dword ptr [ebp - 0x458], xmm0
                                                                        } else {
                                                                            // unrec +0x0D55: movss xmm0, dword ptr [edx + eax*4 + 0x1a39e30]
                                                                            // unrec +0x0D5E: movss dword ptr [ebp - 0x458], xmm0
                                                                        }
                                                                        fChangeRate = m_eCurrentSpeedGroupSlow;
                                                                    } else {
                                                                        if (bFiring) {
                                                                            // unrec +0x0D95: movss xmm0, dword ptr [edx + eax*4 + 0x1a39db0]
                                                                            // unrec +0x0D9E: movss dword ptr [ebp - 0x458], xmm0
                                                                        } else {
                                                                            // unrec +0x0DBA: movss xmm0, dword ptr [edx + eax*4 + 0x1a39d70]
                                                                            // unrec +0x0DC3: movss dword ptr [ebp - 0x458], xmm0
                                                                        }
                                                                        fChangeRate = m_eCurrentSpeedGroupSlow;
                                                                    }
                                                                    fChange = fChangeRate * fTimeLeft;
                                                                    if (fChange > 1.0f - m_fSpeedParametric) {
                                                                        fTimeLeft = fTimeLeft - (1.0f - m_fSpeedParametric) / fChangeRate;
                                                                        m_fSpeedParametric = 1.0f;
                                                                    } else {
                                                                        m_fSpeedParametric = m_fSpeedParametric + fChange;
                                                                        fTimeLeft = 0.0f;
                                                                    }
                                                                }
                                                            }
                                                        } else {
                                                            if (bInstantSpeedUpdate) {
                                                                m_eCurrentSpeedGroupSlow = eTargetSpeed;
                                                                m_eCurrentSpeedGroupFast = eTargetSpeed + 1;
                                                                m_fSpeedParametric = 0.0f;
                                                                fTimeLeft = 0.0f;
                                                            } else {
                                                                if (m_fSpeedParametric == 0.0f) {
                                                                    if (eTargetSpeed < m_eCurrentSpeedGroupSlow) {
                                                                        m_eCurrentSpeedGroupSlow = m_eCurrentSpeedGroupSlow - 1;
                                                                        m_eCurrentSpeedGroupFast = m_eCurrentSpeedGroupFast - 1;
                                                                        m_fSpeedParametric = 1.0f;
                                                                    } else {
                                                                        fTimeLeft = 0.0f;
                                                                    }
                                                                } else {
                                                                    if (m_xOwnerActor.IsAIActor()) {
                                                                        if (bDirectionChange) {
                                                                            // unrec +0x0F89: movss xmm0, dword ptr [ecx + edx*4 + 0x1a39eb0]
                                                                            // unrec +0x0F92: movss dword ptr [ebp - 0x248], xmm0
                                                                        } else {
                                                                            if (bFiring) {
                                                                                // unrec +0x0FB9: movss xmm0, dword ptr [edx + eax*4 + 0x1a39e70]
                                                                                // unrec +0x0FC2: movss dword ptr [ebp - 0x458], xmm0
                                                                            } else {
                                                                                // unrec +0x0FDE: movss xmm0, dword ptr [edx + eax*4 + 0x1a39e30]
                                                                                // unrec +0x0FE7: movss dword ptr [ebp - 0x458], xmm0
                                                                            }
                                                                            fChangeRate = m_eCurrentSpeedGroupSlow;
                                                                        }
                                                                    } else {
                                                                        if (bDirectionChange) {
                                                                            // unrec +0x1021: movss xmm0, dword ptr [ecx + edx*4 + 0x1a39df0]
                                                                            // unrec +0x102A: movss dword ptr [ebp - 0x248], xmm0
                                                                        } else {
                                                                            if (bFiring) {
                                                                                // unrec +0x1051: movss xmm0, dword ptr [edx + eax*4 + 0x1a39db0]
                                                                                // unrec +0x105A: movss dword ptr [ebp - 0x458], xmm0
                                                                            } else {
                                                                                // unrec +0x1076: movss xmm0, dword ptr [edx + eax*4 + 0x1a39d70]
                                                                                // unrec +0x107F: movss dword ptr [ebp - 0x458], xmm0
                                                                            }
                                                                            fChangeRate = m_eCurrentSpeedGroupSlow;
                                                                        }
                                                                    }
                                                                    fChange = fChangeRate * fTimeLeft;
                                                                    if (fChange > m_fSpeedParametric) {
                                                                        fTimeLeft = fTimeLeft - m_fSpeedParametric / fChangeRate;
                                                                        m_fSpeedParametric = 0.0f;
                                                                    } else {
                                                                        m_fSpeedParametric = m_fSpeedParametric - fChange;
                                                                        fTimeLeft = 0.0f;
                                                                    }
                                                                }
                                                            }
                                                        }
                                                    }
                                                    m_fSpeedParametric = Asura_Maths::ClampToRange<float>(m_fSpeedParametric, 0.0f, 1.0f);
                                                    if (fTimeSlice > 9.99999975e-05f) {
                                                        Asura_Euler_3 xEuler;
                                                        // unrec +0x1198: mov eax, dword ptr [edx + 4]
                                                        // unrec +0x119B: mov ecx, dword ptr [eax + 8]
                                                        // unrec +0x11A4: mov eax, dword ptr [edx + 4]
                                                        // unrec +0x11A7: mov edx, dword ptr [eax + 8]
                                                        // unrec +0x11B0: lea edx, [eax + edx + 4]
                                                        // unrec +0x11BA: mov eax, dword ptr [eax + ecx + 4]
                                                        // unrec +0x11C0: mov ecx, edx
                                                        // unrec +0x11C2: mov edx, dword ptr [eax + 8]
                                                        // unrec +0x11C5: call edx
                                                        // unrec +0x11CE: push eax
                                                        // unrec +0x11D5: call 0xb1cef0
                                                        fNewWorldspaceMoveAngle = m_fMoveAngle + xEuler.y;
                                                        fActualChange = Asura_Maths::RadiansToZeroCentredRange(fNewWorldspaceMoveAngle - m_fWorldspaceMoveAngle);
                                                        fChangeRate = fActualChange / fTimeSlice;
                                                        fBankChange = dbg_fBankAnimsBlendRate * fTimeSlice;
                                                        if (fChangeRate > dbg_fBankAnimsMinRateOfTurn) {
                                                            m_fBankLeftTimer = m_fBankLeftTimer - fBankChange;
                                                            m_fBankRightTimer = m_fBankRightTimer + fBankChange;
                                                        } else {
                                                            if (-dbg_fBankAnimsMinRateOfTurn > fChangeRate) {
                                                                m_fBankLeftTimer = m_fBankLeftTimer + fBankChange;
                                                                m_fBankRightTimer = m_fBankRightTimer - fBankChange;
                                                            } else {
                                                                m_fBankLeftTimer = m_fBankLeftTimer - fBankChange;
                                                                m_fBankRightTimer = m_fBankRightTimer - fBankChange;
                                                            }
                                                        }
                                                        m_fBankLeftTimer = Asura_Maths::ClampToRange<float>(m_fBankLeftTimer, 0.0f, 1.0f);
                                                        m_fBankRightTimer = Asura_Maths::ClampToRange<float>(m_fBankRightTimer, 0.0f, 1.0f);
                                                        m_fWorldspaceMoveAngle = fNewWorldspaceMoveAngle;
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
} // pdbx: the closing brace's line entry is line 1342
// pdbx: overlap: the first line entry of Sniper2_Vertebrate_AnimationHandler::UpdateWeaponAnims is line 1347, but line 1363 is the first free one
// match: 0x0174F2D0
// Sniper2_Vertebrate_AnimationHandler::UpdateWeaponAnims
void Sniper2_Vertebrate_AnimationHandler::UpdateWeaponAnims(Sniper2_MovementState ePreviousState)
{
    Asura_AnimationController_Group *pxWeaponGroup;
    Sniper2_InventoryWeapon_RangedWeapon *pxWeapon;
    unsigned int uActivationDeltaAnimHash;
    Asura_AnimationController_Animation *pxAnim;
    bool bNoNeedToRestart;
    const Sniper2_RangedWeapon_ClientEffectsHandler *pxEffectHandler;
    bool bAnimFinished;
    Sniper2_RangedWeapon_ClientEffectsHandler::EffectType eEffect;
    unsigned int uActivationAnimHash;
    unsigned int uNewStateActorAnim;
    float fTimer;
    if (m_eMovementState != ePreviousState && m_uWeaponActionGroupHash != 0u) {
        pxWeaponGroup = m_pxAnimation->GetControllerGroupFromHash(m_uWeaponActionGroupHash);
        pxWeapon = m_xOwnerActor.GetCurrentWeapon();
        if (pxWeaponGroup != NULL && pxWeapon != NULL) {
            bNoNeedToRestart = false;
            pxEffectHandler = pxWeapon->GetClientEffectsHandler();
            eEffect = Sniper2_RangedWeapon_ClientEffectsHandler::NUM_EFFECT_TYPES;
            uActivationDeltaAnimHash = 0u;
            uActivationAnimHash = 0u;
            pxAnim = pxWeaponGroup->GetFirstChildController();
            if (pxAnim != NULL) {
                if (!pxAnim->IsFinished()) {
                    bAnimFinished = pxAnim->IsFinishing();
                    if (bAnimFinished) {
                        bNoNeedToRestart = true;
                    } else {
                        if (!m_xOwnerActor.IsSwappingWeapon() && pxEffectHandler != NULL && !bAnimFinished) {
                            eEffect = pxEffectHandler->GetEffectForLastActorAnim();
                            if (eEffect != Sniper2_RangedWeapon_ClientEffectsHandler::NUM_EFFECT_TYPES) {
                                uNewStateActorAnim = pxEffectHandler->GetActorAnimForEffectType(eEffect, NULL, NULL, NULL, NULL);
                                if (pxAnim != NULL) {
                                } else {
                                }
                                bNoNeedToRestart = true;
                            } else {
                                bNoNeedToRestart = true;
                            }
                        } else {
                            if (m_xOwnerActor.IsSwappingWeapon()) {
                                uActivationAnimHash = pxWeapon->GetActivationActorAnim(&uActivationDeltaAnimHash);
                                if (pxAnim != NULL) {
                                } else {
                                }
                                bNoNeedToRestart = true;
                            }
                        }
                    }
                    if (!bNoNeedToRestart) {
                        if (pxAnim != NULL) {
                        } else {
                        }
                        fTimer = 0.0f;
                        FinishCurrentWeaponAction();
                        if (m_xOwnerActor.IsSwappingWeapon()) {
                            OnWeaponTweening(uActivationAnimHash, uActivationDeltaAnimHash, false, fTimer);
                            return;
                        }
                        if (pxEffectHandler != NULL && eEffect != Sniper2_RangedWeapon_ClientEffectsHandler::NUM_EFFECT_TYPES) {
                            pxWeapon->RestartEffectActorAnim(eEffect, fTimer);
                        }
                    }
                }
            }
        }
    }
} // pdbx: the closing brace's line entry is line 1419
// pdbx: overlap: the first line entry of Sniper2_Vertebrate_AnimationHandler::UpdateAnimState is line 1422, but line 1435 is the first free one
// match: 0x0174F6E0
// Sniper2_Vertebrate_AnimationHandler::UpdateAnimState
void Sniper2_Vertebrate_AnimationHandler::UpdateAnimState()
{
    // pdbx: partial lift (8 of 380 instructions unrecognised)
    unsigned int uWeaponBPHash;
    Sniper2_MovementState eMovementState;
    Sniper2_AimingState eAimingState;
    const Sniper2_Actor_AnimStateData *pxAnimSlow;
    float fTweenTime;
    bool bSync;
    const Sniper2_Actor_AnimStateData *pxAnimFast;
    const Sniper2_InventoryWeapon_RangedWeapon *pxWeapon;
    static unsigned char ucIgnore;
    const bool bSetupOK;
    const bool bWasCoverState;
    const bool bIsCoverState;
    float fStatesTweenTime;
    eMovementState = GetNewMovementState();
    if (!GetCanUpdateAnimStateData()) {
        m_eMovementState = eMovementState;
        return;
    }
    eAimingState = GetNewAimingState();
    pxWeapon = m_xOwnerActor.GetCurrentWeapon();
    if (pxWeapon != NULL) {
    } else {
    }
    uWeaponBPHash = 0u;
    AsuraAssert_CheckForInitialise();
    if (ucIgnore != g_ucAssertIgnoreCounter && uWeaponBPHash == 0u) {
        bSetupOK = Asura_AssertfSetup("c:\\sourcecode\\asura_root\\project\\sniperv2\\game\\independent\\actor\\vertebrates\\sniper2_vertebrate_animationhandler.cpp", 1422 + 13, "uWeaponBPHash", &ucIgnore);
        if (bSetupOK) {
            if (Asura_AssertfFired("Actor %u has no current weapon", m_uOwnerGuid)) {
                // unrec +0x0106: int3
            }
        }
    }
    if (m_eMovementState == eMovementState) {
        if (m_bIKSolverInitRequested) {
            if (!m_xOwnerActor.IsVaulting()) {
                if (!m_xOwnerActor.IsMantling()) {
                    if (!m_xOwnerActor.IsClimbing()) {
                        InitialiseIKSolver();
                    }
                }
            }
            m_bIKSolverInitRequested = false;
        }
        fTweenTime = 0.0f;
        bSync = true;
        if (eAimingState == m_eAimingState) {
            if (uWeaponBPHash != m_uCurrentWeapon && m_uCurrentWeapon != 0u) {
                fTweenTime = dbg_fAimTweenTime;
            }
            // unrec +0x01BC: jne 0x174f8ac
            // unrec +0x01CA: je 0x174f922
            // unrec +0x01D8: je 0x174f8c6
            bSync = m_xMoveNextAnimOverrideData.m_uFlags & 1;
            // unrec +0x01F1: je 0x174f8e0
            fTweenTime = m_xMoveNextAnimOverrideData.m_fTweenTime;
            RecreateStatesGroup(fTweenTime, bSync, true);
            fTweenTime = 0.0f;
            m_pxCurrentSlowAnimData = NULL;
            m_pxCurrentFastAnimData = NULL;
            // unrec +0x023D: jmp 0x174faea
            if (m_eMovementState != eMovementState) {
                if (m_eMovementState != SNIPER2_MOVESTATE_COVER_MID && m_eMovementState != SNIPER2_MOVESTATE_COVER_LEFT && m_eMovementState != SNIPER2_MOVESTATE_COVER_RIGHT) {
                } else {
                }
                bWasCoverState = true;
                if (eMovementState != SNIPER2_MOVESTATE_COVER_MID && eMovementState != SNIPER2_MOVESTATE_COVER_LEFT && eMovementState != SNIPER2_MOVESTATE_COVER_RIGHT) {
                } else {
                }
                bIsCoverState = true;
                if (!m_xOwnerActor.IsMoveInProgress()) {
                    if (!m_xOwnerActor.IsNextStateTransitionInstant()) {
                        if (bWasCoverState && bIsCoverState) {
                            fStatesTweenTime = dvs_fCoverChangeTweenTime;
                        } else {
                            if (!m_xOwnerActor.IsAiming()) {
                                if (m_eCurrentSpeedGroupSlow == SNIPER2_MOVESPEED_BEGIN && 0.5f > m_fSpeedParametric) {
                                    fStatesTweenTime = dvs_fSlowStanceTweenTime;
                                } else {
                                    fStatesTweenTime = dvs_fFastStanceTweenTime;
                                }
                                RecreateStatesGroup(fStatesTweenTime, true, true);
                                m_xOwnerActor.SetStanceChangeDelay(fStatesTweenTime);
                                // unrec +0x03A3: jmp 0x174faa2
                                if (!bWasCoverState) {
                                    if (bIsCoverState) {
                                        fTweenTime = dbg_fEnterExitCoverHoldTweenTime;
                                    }
                                    // unrec +0x03C2: jmp 0x174faea
                                    if (m_eCurrentSpeedGroupSlow == SNIPER2_MOVESPEED_BEGIN && 1.0f > m_fSpeedParametric) {
                                        if (m_xOwnerActor.GetMovementSpeed()) {
                                            bSync = false;
                                        }
                                    }
                                    m_eMovementState = eMovementState;
                                    m_eAimingState = eAimingState;
                                    m_uCurrentWeapon = uWeaponBPHash;
                                    if (m_xOwnerActor.IsNextStateTransitionInstant()) {
                                        fTweenTime = 0.0f;
                                    }
                                    pxAnimSlow = Sniper2_Actor_AnimStateData::GetAnimStateData(m_uCurrentWeapon, m_eAimingState, m_eMovementState, m_eCurrentSpeedGroupSlow);
                                    pxAnimFast = Sniper2_Actor_AnimStateData::GetAnimStateData(m_uCurrentWeapon, m_eAimingState, m_eMovementState, m_eCurrentSpeedGroupFast);
                                    ASURA_ASSERT(pxAnimSlow && pxAnimFast, "One or more of these animation pointers are invalid");
                                    if (pxAnimSlow != NULL && pxAnimFast != NULL) {
                                        UpdateAnimStateData(pxAnimSlow, pxAnimFast, true, m_fSpeedParametric, m_fMoveAngle, fTweenTime, bSync);
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
} // pdbx: the closing brace's line entry is line 1534
// pdbx: overlap: the first line entry of Sniper2_Vertebrate_AnimationHandler::UpdateAnimStateData is line 1537, but line 1556 is the first free one
// match: 0x0174FE10
// Sniper2_Vertebrate_AnimationHandler::UpdateAnimStateData
void Sniper2_Vertebrate_AnimationHandler::UpdateAnimStateData(const Sniper2_Actor_AnimStateData *pxAnimDataSlow, const Sniper2_Actor_AnimStateData *pxAnimDataFast, const bool bLoop, float fBlendSpeed, const float fOSMoveDirAngle, float fTweenTime, const bool bSynch)
{
    // pdbx: partial lift (62 of 1046 instructions unrecognised)
    unsigned int uGroupFlags;
    unsigned int uAnimFlagsWithVel;
    const Sniper2_Actor_Movement_System *pxMovementSystem;
    unsigned int uAnimFlags;
    bool bAlwaysResetParametric;
    const Sniper2_Move *pxCurrentMove;
    const Asura_MoveData_Animation *pxAnimData;
    const Asura_AnimationController *pxAnimController;
    const Asura_AnimationBlend *pxBlend;
    float fParametric;
    Asura_AnimationController_Group *pxTweenGroup;
    Asura_AnimationController_Animation *pxAACA;
    Asura_AnimationController_Group *pxStatesGroup;
    static unsigned char ucIgnore;
    Asura_AnimationBlend *pxTweenGroupBlend;
    Asura_AnimationController_Group *pxSlowGroup;
    Asura_AnimationController_Group *pxFastGroup;
    unsigned int uSpeedItr;
    const Sniper2_Actor_AnimStateData *pxSpeedData;
    Asura_AnimationBlend *pxSpeedGroupBlend;
    const unsigned int uPriority;
    Asura_AnimationController_Group *pxSpeedGroup;
    unsigned int uAACAHash;
    const unsigned int uBankFlags;
    const unsigned int uBankRightHash;
    Asura_AnimationBlend *pxLowerBlend;
    const unsigned int uBankLeftHash;
    unsigned int uControllerHash;
    Asura_AnimationBlend *pxBankBlend;
    Asura_AnimationController_Animation *pxController;
    int i;
    int j;
    if (m_pxAnimation == NULL) {
        return;
    }
    if (0.0001 > fBlendSpeed) {
        fBlendSpeed = 0.0f;
        pxAnimDataFast = NULL;
    } else {
        if (9.99999975e-05f > Asura_Maths::Abs(fBlendSpeed - 1.0f)) {
            fBlendSpeed = 1.0f;
            pxAnimDataSlow = NULL;
        }
    }
    m_fCurrentBlendSpeed = fBlendSpeed;
    uGroupFlags = 7u;
    uAnimFlags = 13u;
    if (bLoop) {
        uAnimFlags = uAnimFlags | 0x10000;
    }
    uAnimFlagsWithVel = uAnimFlags | 0x400000 | 0x800000 | 0x1000000;
    bAlwaysResetParametric = false;
    // unrec +0x00F1: mov eax, dword ptr [edx + 4]
    // unrec +0x00F4: mov ecx, dword ptr [eax + 8]
    // unrec +0x00FD: lea ecx, [edx + ecx + 4]
    // unrec +0x0101: call 0xaf931a
    // unrec +0x0106: mov dword ptr [ebp - 0x44], eax
    if (pxMovementSystem != NULL) {
        if (pxMovementSystem->ShouldResetBlendedMovementTimer()) {
            pxCurrentMove = pxMovementSystem->GetCurrentMove();
            if (pxCurrentMove != NULL) {
                pxAnimData = pxCurrentMove->GetAnimationData();
                if (pxAnimData != NULL) {
                    pxAnimController = pxAnimData->GetAnimationController();
                    if (pxAnimController != NULL) {
                        pxBlend = pxAnimController->GetBlendToPreviousController();
                        if (pxBlend != NULL) {
                            // unrec +0x018E: fxch st(1)
                            // unrec +0x0190: fucompi st(1)
                            // unrec +0x0192: fstp st(0)
                            // unrec +0x0194: lahf
                            // unrec +0x0195: test ah, 0x44
                            // unrec +0x0198: jp 0x174ffb6
                            // unrec +0x01A4: jmp 0x174ffc0
                            bAlwaysResetParametric = false;
                        } else {
                            pxAnimController = m_pxAnimation->GetControllerGroupFromHash(pxAnimController->GetParentControllerHash());
                            if (pxAnimController != NULL) {
                                pxBlend = pxAnimController->GetBlendToPreviousController();
                                if (pxBlend != NULL) {
                                    // unrec +0x01F3: fxch st(1)
                                    // unrec +0x01F5: fucompi st(1)
                                    // unrec +0x01F7: fstp st(0)
                                    // unrec +0x01F9: lahf
                                    // unrec +0x01FA: test ah, 0x44
                                    // unrec +0x01FD: jp 0x175001b
                                    // unrec +0x0209: jmp 0x1750025
                                    bAlwaysResetParametric = false;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    if (pxAnimDataSlow == m_pxCurrentSlowAnimData) {
        if (pxAnimDataFast != m_pxCurrentFastAnimData) {
            fParametric = 0.0f;
            if (bSynch && !bAlwaysResetParametric) {
                pxAACA = m_pxAnimation->GetControllerAnimationFromHash(m_uFootstepsAACAHash);
                if (pxAACA != NULL) {
                    fParametric = pxAACA->GetParametricTimer();
                }
            }
            pxTweenGroup = m_pxAnimation->GetControllerGroupFromHash(m_uTweenAACGHash);
            if (fTweenTime <= 0.00100000005f && pxTweenGroup != NULL) {
                if (pxAnimDataSlow == NULL) {
                    if (pxAnimDataFast != NULL) {
                        if (pxAnimDataSlow != NULL) {
                            if (pxAnimDataSlow != m_pxCurrentSlowAnimData && pxAnimDataSlow != m_pxCurrentFastAnimData) {
                                if (pxAnimDataFast != NULL) {
                                    if (pxAnimDataFast != m_pxCurrentSlowAnimData && pxAnimDataFast != m_pxCurrentFastAnimData) {
                                        m_pxCurrentSlowAnimData = pxAnimDataSlow;
                                        m_pxCurrentFastAnimData = pxAnimDataFast;
                                        m_afCurrentBlendDir[0] = 0.0f;
                                        m_afCurrentBlendDir[1] = 0.0f;
                                        m_auCurrentAnimBlendRegion[0] = 0xFFFFFFFF;
                                        m_auCurrentAnimBlendRegion[1] = 0xFFFFFFFF;
                                        m_auCurrentACWAnimIndex[0] = 0xFFFFFFFF;
                                        m_auCurrentACWAnimIndex[1] = 0xFFFFFFFF;
                                        m_auLastAnimBlendRegion[0] = 0xFFFFFFFF;
                                        m_auLastAnimBlendRegion[1] = 0xFFFFFFFF;
                                        m_auSpeedAACGHash[0] = 0u;
                                        m_auWeaponAACAHash[0] = 0u;
                                        m_aauAACAHash = 0;
                                        // unrec +0x03D2: mov dword ptr [eax + 0x94], 0
                                        m_aauAnimDurationModifier = 1.0f;
                                        // unrec +0x03FA: movss dword ptr [eax + 0xa4], xmm0
                                        m_auBankLeftAACAHash[0] = 0u;
                                        m_auBankRightAACAHash[0] = 0u;
                                        m_auSpeedAACGHash[1] = 0u;
                                        m_auWeaponAACAHash[1] = 0u;
                                        // unrec +0x0439: mov dword ptr [eax + 0x98], 0
                                        // unrec +0x0446: mov dword ptr [eax + 0x9c], 0
                                        // unrec +0x045B: movss dword ptr [eax + 0xa8], xmm0
                                        // unrec +0x046E: movss dword ptr [eax + 0xac], xmm0
                                        m_auBankLeftAACAHash[1] = 0u;
                                        m_auBankRightAACAHash[1] = 0u;
                                        if (pxAnimDataSlow != NULL) {
                                            if (!pxAnimDataSlow->GetAnimHash()) {
                                                if (pxAnimDataSlow->GetNumBlendRegions() <= 0) {
                                                    if (pxAnimDataFast != NULL) {
                                                        if (!pxAnimDataFast->GetAnimHash()) {
                                                            if (pxAnimDataFast->GetNumBlendRegions() > 0) {
                                                                pxStatesGroup = m_pxAnimation->GetControllerGroupFromHash(m_uStatesGroupHash);
                                                                ASURA_ASSERT(pxStatesGroup, "Unable to get states animation group");
                                                                if (pxStatesGroup != NULL) {
                                                                    pxTweenGroupBlend = new Asura_AnimationBlend_AnimatedTween(fTweenTime, false);
                                                                    pxTweenGroupBlend->SetDeltasUseBlends(true);
                                                                    pxTweenGroup = m_pxAnimation->CreateControllerGroup(0x5F2CCE0, uGroupFlags, 0x30000, pxTweenGroupBlend, pxStatesGroup);
                                                                    if (pxTweenGroup != NULL) {
                                                                    } else {
                                                                    }
                                                                    m_uTweenAACGHash = 0u;
                                                                }
                                                            }
                                                            // unrec +0x0645: jmp 0x1750a58
                                                            pxSlowGroup = m_pxAnimation->GetControllerGroupFromHash(m_auSpeedAACGHash[0]);
                                                            pxFastGroup = m_pxAnimation->GetControllerGroupFromHash(m_auSpeedAACGHash[1]);
                                                            if (pxAnimDataSlow != NULL && pxAnimDataSlow == m_pxCurrentFastAnimData && pxFastGroup != NULL) {
                                                                if (pxSlowGroup != NULL) {
                                                                    pxSlowGroup->DestroyAllChildControllers();
                                                                    pxSlowGroup->SetControllerFlags(pxSlowGroup->GetControllerFlags() | 2);
                                                                }
                                                                pxFastGroup->SetPriority(0x30001);
                                                                m_afCurrentBlendDir[0] = m_afCurrentBlendDir[1];
                                                                m_auCurrentAnimBlendRegion[0] = m_auCurrentAnimBlendRegion[1];
                                                                m_auCurrentACWAnimIndex[0] = m_auCurrentACWAnimIndex[1];
                                                                m_auLastAnimBlendRegion[0] = m_auLastAnimBlendRegion[1];
                                                                m_auSpeedAACGHash[0] = m_auSpeedAACGHash[1];
                                                                m_auWeaponAACAHash[0] = m_auWeaponAACAHash[1];
                                                                // unrec +0x0759: mov edx, dword ptr [ecx + 0x98]
                                                                // unrec +0x075F: mov dword ptr [eax + 0x90], edx
                                                                // unrec +0x076B: mov edx, dword ptr [ecx + 0x9c]
                                                                // unrec +0x0771: mov dword ptr [eax + 0x94], edx
                                                                // unrec +0x077D: fld dword ptr [ecx + 0xa8]
                                                                // unrec +0x0783: fstp dword ptr [eax + 0xa0]
                                                                // unrec +0x078F: fld dword ptr [ecx + 0xac]
                                                                // unrec +0x0795: fstp dword ptr [eax + 0xa4]
                                                                m_auBankLeftAACAHash[0] = m_auBankLeftAACAHash[1];
                                                                m_auBankRightAACAHash[0] = m_auBankRightAACAHash[1];
                                                                m_afCurrentBlendDir[1] = 0.0f;
                                                                m_auCurrentAnimBlendRegion[1] = 0xFFFFFFFF;
                                                                m_auCurrentACWAnimIndex[1] = 0xFFFFFFFF;
                                                                m_auLastAnimBlendRegion[1] = 0xFFFFFFFF;
                                                                m_auSpeedAACGHash[1] = 0u;
                                                                m_auWeaponAACAHash[1] = 0u;
                                                                // unrec +0x0816: mov dword ptr [eax + 0x98], 0
                                                                // unrec +0x0823: mov dword ptr [eax + 0x9c], 0
                                                                // unrec +0x0838: movss dword ptr [eax + 0xa8], xmm0
                                                                // unrec +0x084B: movss dword ptr [eax + 0xac], xmm0
                                                                m_auBankLeftAACAHash[1] = 0u;
                                                                m_auBankRightAACAHash[1] = 0u;
                                                            } else {
                                                                if (pxAnimDataFast != NULL && pxAnimDataFast == m_pxCurrentSlowAnimData && pxSlowGroup != NULL) {
                                                                    if (pxFastGroup != NULL) {
                                                                        pxFastGroup->DestroyAllChildControllers();
                                                                        pxFastGroup->SetControllerFlags(pxSlowGroup->GetControllerFlags() | 2);
                                                                    }
                                                                    pxSlowGroup->SetPriority(0x30000);
                                                                    m_afCurrentBlendDir[1] = m_afCurrentBlendDir[0];
                                                                    m_auCurrentAnimBlendRegion[1] = m_auCurrentAnimBlendRegion[0];
                                                                    m_auCurrentACWAnimIndex[1] = m_auCurrentACWAnimIndex[0];
                                                                    m_auLastAnimBlendRegion[1] = m_auLastAnimBlendRegion[0];
                                                                    m_auSpeedAACGHash[1] = m_auSpeedAACGHash[0];
                                                                    m_auWeaponAACAHash[1] = m_auWeaponAACAHash[0];
                                                                    // unrec +0x0951: mov dword ptr [eax + 0x98], edx
                                                                    // unrec +0x095D: mov edx, dword ptr [ecx + 0x94]
                                                                    // unrec +0x0963: mov dword ptr [eax + 0x9c], edx
                                                                    // unrec +0x0975: fstp dword ptr [eax + 0xa8]
                                                                    // unrec +0x0981: fld dword ptr [ecx + 0xa4]
                                                                    // unrec +0x0987: fstp dword ptr [eax + 0xac]
                                                                    m_auBankLeftAACAHash[1] = m_auBankLeftAACAHash[0];
                                                                    m_auBankRightAACAHash[1] = m_auBankRightAACAHash[0];
                                                                    m_afCurrentBlendDir[0] = 0.0f;
                                                                    m_auCurrentAnimBlendRegion[0] = 0xFFFFFFFF;
                                                                    m_auCurrentACWAnimIndex[0] = 0xFFFFFFFF;
                                                                    m_auLastAnimBlendRegion[0] = 0xFFFFFFFF;
                                                                    m_auSpeedAACGHash[0] = 0u;
                                                                    m_auWeaponAACAHash[0] = 0u;
                                                                    m_aauAACAHash = 0;
                                                                    // unrec +0x0A15: mov dword ptr [eax + 0x94], 0
                                                                    m_aauAnimDurationModifier = 1.0f;
                                                                    // unrec +0x0A3D: movss dword ptr [eax + 0xa4], xmm0
                                                                    m_auBankLeftAACAHash[0] = 0u;
                                                                    m_auBankRightAACAHash[0] = 0u;
                                                                } else {
                                                                    if (pxAnimDataSlow == NULL) {
                                                                        if (pxSlowGroup != NULL) {
                                                                            pxSlowGroup->DestroyAllChildControllers();
                                                                            pxSlowGroup->SetControllerFlags(pxSlowGroup->GetControllerFlags() | 2);
                                                                        }
                                                                        m_afCurrentBlendDir[0] = 0.0f;
                                                                        m_auCurrentAnimBlendRegion[0] = 0xFFFFFFFF;
                                                                        m_auCurrentACWAnimIndex[0] = 0xFFFFFFFF;
                                                                        m_auLastAnimBlendRegion[0] = 0xFFFFFFFF;
                                                                        m_auSpeedAACGHash[0] = 0u;
                                                                        m_auWeaponAACAHash[0] = 0u;
                                                                        m_aauAACAHash = 0;
                                                                        // unrec +0x0B00: mov dword ptr [eax + 0x94], 0
                                                                        m_aauAnimDurationModifier = 1.0f;
                                                                        // unrec +0x0B28: movss dword ptr [eax + 0xa4], xmm0
                                                                        m_auBankLeftAACAHash[0] = 0u;
                                                                        m_auBankRightAACAHash[0] = 0u;
                                                                    }
                                                                    if (pxAnimDataFast == NULL) {
                                                                        if (pxFastGroup != NULL) {
                                                                            pxFastGroup->DestroyAllChildControllers();
                                                                            pxFastGroup->SetControllerFlags(pxSlowGroup->GetControllerFlags() | 2);
                                                                        }
                                                                        m_afCurrentBlendDir[1] = 0.0f;
                                                                        m_auCurrentAnimBlendRegion[1] = 0xFFFFFFFF;
                                                                        m_auCurrentACWAnimIndex[1] = 0xFFFFFFFF;
                                                                        m_auLastAnimBlendRegion[1] = 0xFFFFFFFF;
                                                                        m_auSpeedAACGHash[1] = 0u;
                                                                        m_auWeaponAACAHash[1] = 0u;
                                                                        // unrec +0x0BD9: mov dword ptr [eax + 0x98], 0
                                                                        // unrec +0x0BE6: mov dword ptr [eax + 0x9c], 0
                                                                        // unrec +0x0BFB: movss dword ptr [eax + 0xa8], xmm0
                                                                        // unrec +0x0C0E: movss dword ptr [eax + 0xac], xmm0
                                                                        m_auBankLeftAACAHash[1] = 0u;
                                                                        m_auBankRightAACAHash[1] = 0u;
                                                                    }
                                                                }
                                                            }
                                                            m_pxCurrentSlowAnimData = pxAnimDataSlow;
                                                            m_pxCurrentFastAnimData = pxAnimDataFast;
                                                            if (pxTweenGroup != NULL) {
                                                                pxTweenGroup->SetName("Tween Group");
                                                                uSpeedItr = 0u;
                                                                for (; uSpeedItr < 2u; uSpeedItr = uSpeedItr + 1) {
                                                                    if (uSpeedItr == 0u) {
                                                                    } else {
                                                                    }
                                                                    pxSpeedData = pxAnimDataFast;
                                                                    if (pxSpeedData != NULL && m_auSpeedAACGHash[uSpeedItr] == 0u) {
                                                                        pxSpeedGroupBlend = new Asura_AnimationBlend(1.0f);
                                                                        // unrec +0x0D3E: add eax, 0x30001
                                                                        // unrec +0x0D43: mov dword ptr [ebp - 0xf8], eax
                                                                        pxSpeedGroup = m_pxAnimation->CreateControllerGroup(0xB20DB1BC, uGroupFlags, uPriority, pxSpeedGroupBlend, pxTweenGroup);
                                                                        if (pxSpeedGroup != NULL) {
                                                                            pxSpeedGroup->SetName("Speed Group");
                                                                            m_auSpeedAACGHash[uSpeedItr] = pxSpeedGroup->GetControllerHash();
                                                                            if (pxSpeedData->GetAnimHash()) {
                                                                                pxLowerBlend = new Asura_AnimationBlend(1.0f);
                                                                                uAACAHash = PlayAnimation(uAnimFlagsWithVel, 0x30000, pxSpeedData->GetAnimHash(), pxLowerBlend, pxSpeedGroup, 0.0f);
                                                                                if (bSynch) {
                                                                                    pxAACA = m_pxAnimation->GetControllerAnimationFromHash(uAACAHash);
                                                                                    if (pxAACA != NULL) {
                                                                                        pxAACA->SetParametricTimer(fParametric, false);
                                                                                    }
                                                                                }
                                                                                m_aauAACAHash[uSpeedItr] = uAACAHash;
                                                                                m_aauAnimDurationModifier[uSpeedItr] = pxSpeedData->GetAnimDurationModifier();
                                                                                UpdateWeaponHoldAndLoweredAnims(pxSpeedData, pxSpeedGroup, false);
                                                                                uBankFlags = uAnimFlags | 0x80000;
                                                                                uBankLeftHash = pxSpeedData->GetBankLeftAnimHash();
                                                                                if (uBankLeftHash != 0u) {
                                                                                    if (operator new(32u) != NULL) {
                                                                                        if (0.0f >= m_fBankLeftTimer) {
                                                                                        } else {
                                                                                        }
                                                                                        operator new(32u)->Asura_AnimationBlend(1.0f);
                                                                                        // unrec +0x0FCE: mov dword ptr [ebp - 0x2c0], eax
                                                                                    } else {
                                                                                    }
                                                                                    pxBankBlend = NULL;
                                                                                    uControllerHash = PlayAnimation(uBankFlags, 0x2C000, uBankLeftHash, pxBankBlend, pxSpeedGroup, m_fBankLeftTimer);
                                                                                    if (uControllerHash != 0u) {
                                                                                        pxController = m_pxAnimation->GetControllerAnimationFromHash(uControllerHash);
                                                                                        if (pxController != NULL) {
                                                                                            pxController->SetParametricTargetTime(m_fBankLeftTimer);
                                                                                            m_auBankLeftAACAHash[0] = uControllerHash;
                                                                                        }
                                                                                    }
                                                                                }
                                                                                uBankRightHash = pxSpeedData->GetBankRightAnimHash();
                                                                                if (uBankRightHash != 0u) {
                                                                                    if (operator new(32u) != NULL) {
                                                                                        if (0.0f >= m_fBankRightTimer) {
                                                                                        } else {
                                                                                        }
                                                                                        operator new(32u)->Asura_AnimationBlend(1.0f);
                                                                                        // unrec +0x111E: mov dword ptr [ebp - 0x2c0], eax
                                                                                    } else {
                                                                                    }
                                                                                    pxBankBlend = NULL;
                                                                                    uControllerHash = PlayAnimation(uBankFlags, 0x2C000, uBankRightHash, pxBankBlend, pxSpeedGroup, m_fBankRightTimer);
                                                                                    if (uControllerHash != 0u) {
                                                                                        pxController = m_pxAnimation->GetControllerAnimationFromHash(uControllerHash);
                                                                                        if (pxController != NULL) {
                                                                                            pxController->SetParametricTargetTime(m_fBankRightTimer);
                                                                                            m_auBankRightAACAHash[0] = uControllerHash;
                                                                                        }
                                                                                    }
                                                                                }
                                                                            }
                                                                        }
                                                                    }
                                                                }
                                                            }
                                                            // unrec +0x11CE: jmp 0x1751085
                                                            if (bAlwaysResetParametric) {
                                                                i = 0;
                                                                for (; i < 2; i = i + 1) {
                                                                    j = 0;
                                                                    for (; j < 2; j = j + 1) {
                                                                        // unrec +0x1230: lea edx, [ecx + eax*8 + 0x90]
                                                                        // unrec +0x123D: mov ecx, dword ptr [edx + eax*4]
                                                                        // unrec +0x1240: push ecx
                                                                        // unrec +0x1247: call 0xb1d58a
                                                                        // unrec +0x124C: mov dword ptr [ebp - 0x1b8], eax
                                                                        if (pxAACA != NULL) {
                                                                            pxAACA->SetParametricTimer(0.0f, true);
                                                                        }
                                                                    }
                                                                }
                                                            }
                                                            UpdateAnimBlends(bLoop, fOSMoveDirAngle, bSynch);
                                                            UpdateBankAnims();
                                                            m_xMoveNextAnimOverrideData.m_uFlags = 0u;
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
} // pdbx: the closing brace's line entry is line 1923
// pdbx: overlap: the first line entry of Sniper2_Vertebrate_AnimationHandler::UpdateAimAndTurnAnims is line 1926, but line 1939 is the first free one
// match: 0x01751610
// Sniper2_Vertebrate_AnimationHandler::UpdateAimAndTurnAnims
void Sniper2_Vertebrate_AnimationHandler::UpdateAimAndTurnAnims()
{
    // pdbx: partial lift (6 of 176 instructions unrecognised)
    const Sniper2_Actor_AnimStateData *pxCurrentStateData;
    float fTweenTime;
    unsigned int uLookDownUpAnim;
    unsigned int uAimRightLeftAnim;
    unsigned int uAimDownUpAnim;
    if (m_pxBodyRig != NULL) {
        pxCurrentStateData = m_xOwnerActor.GetCurrentAnimStateOverride();
        if (pxCurrentStateData == NULL) {
            pxCurrentStateData = GetCurrentAnimStateData();
        }
        fTweenTime = 0.200000003f;
        if (m_xOwnerActor.IsNextStateTransitionInstant()) {
            fTweenTime = 0.0f;
        }
        if (pxCurrentStateData != NULL) {
            if (m_xOwnerActor.GetCarryState() == SNIPER2_NUM_CARRY_STATES) {
                uAimDownUpAnim = pxCurrentStateData->GetAimDownUpAnimHash();
                uAimRightLeftAnim = pxCurrentStateData->GetAimRightLeftAnimHash();
                uLookDownUpAnim = pxCurrentStateData->GetLookDownUpAnimHash();
                // unrec +0x0108: push ecx
                // unrec +0x0109: fstp dword ptr [esp]
                // unrec +0x0112: call 0xb2542e
                // unrec +0x012D: push ecx
                // unrec +0x012E: fstp dword ptr [esp]
                // unrec +0x0137: call 0xb05322
                m_pxBodyRig->SetAimAnimations(uAimDownUpAnim, uAimRightLeftAnim, uLookDownUpAnim, fTweenTime);
                m_pxBodyRig->SetTurnAnimations(pxCurrentStateData->GetTurn45LeftAnimHash(), pxCurrentStateData->GetTurn45RightAnimHash(), pxCurrentStateData->GetTurn90LeftAnimHash(), pxCurrentStateData->GetTurn90RightAnimHash(), pxCurrentStateData->GetTurn180LeftAnimHash(), pxCurrentStateData->GetTurn180RightAnimHash());
                return;
            }
        }
        m_pxBodyRig->SetAimAnimations(0u, 0u, 0u, fTweenTime);
        m_pxBodyRig->SetTurnAnimations(0u, 0u, 0u, 0u, 0u, 0u);
    }
} // pdbx: the closing brace's line entry is line 1965
// pdbx: overlap: the first line entry of Sniper2_Vertebrate_AnimationHandler::UpdateRagdollFading is line 1968, but line 1979 is the first free one
// match: 0x01751A40
// Sniper2_Vertebrate_AnimationHandler::UpdateRagdollFading
void Sniper2_Vertebrate_AnimationHandler::UpdateRagdollFading(Asura_Ragdoll_Wrapper *pxRagdollWrapper)
{
    float fFadePara;
    Asura_Physics_Ragdoll *pxRagdoll;
    unsigned int uBone;
    Asura_Hierarchy_TweenStore_BoneData &xBoneData;
    pxRagdoll = pxRagdollWrapper->GetPhysicsRagdollPointer();
    if (pxRagdoll != NULL) {
        pxRagdoll->Sleep();
    }
    fFadePara = pxRagdollWrapper->GetFadeParametric();
    Asura_Vector_3 xDeltaPos(0.0f, (m_fLastFadeParametric - fFadePara) * dbg_fRagdollFadeMoveDownDist, 0.0f);
    m_fLastFadeParametric = fFadePara;
    m_pxAnimation->Update(-1.0f, true);
    uBone = 0u;
    for (; uBone < m_pxAnimation->GetSkin(0u)->NumberOfBones; uBone = uBone + 1) {
        xBoneData = m_pxAnimation->GetTweenStore()->GetBoneData(uBone);
        Asura_Vector_3 xBonePos;
        xBoneData.GetPosition(xBonePos);
        xBoneData.SetPosition(xBonePos + xDeltaPos);
    }
} // pdbx: the closing brace's line entry is line 1987
// pdbx: overlap: the first line entry of Sniper2_Vertebrate_AnimationHandler::StartRagdollFadingIfAppropriate is line 1990, but line 2004 is the first free one
// match: 0x01751CB0
// Sniper2_Vertebrate_AnimationHandler::StartRagdollFadingIfAppropriate
void Sniper2_Vertebrate_AnimationHandler::StartRagdollFadingIfAppropriate(Asura_Ragdoll_Wrapper *pxRagdollWrapper)
{
} // pdbx: the closing brace's line entry is line 1992
// pdbx: overlap: the first line entry of Sniper2_Vertebrate_AnimationHandler::UpdateWeaponHoldAndLoweredAnims is line 1997, but line 2010 is the first free one
// match: 0x01751CF0
// Sniper2_Vertebrate_AnimationHandler::UpdateWeaponHoldAndLoweredAnims
void Sniper2_Vertebrate_AnimationHandler::UpdateWeaponHoldAndLoweredAnims(const Sniper2_Actor_AnimStateData *pxStateData, Asura_AnimationController_Group *pxDestGroup, bool bHoldAnimOnly)
{
    const unsigned int uLoweredHash;
    const unsigned int uHoldHash;
    unsigned int uAnimFlags;
    unsigned int uControllerHash;
    Asura_AnimationBlend *pxHoldBlend;
    const unsigned int uHoldFlags;
    Asura_AnimationController_Animation *pxController;
    const float fMin;
    Asura_AnimationBlend *pxLoweredBlend;
    const float fTimer;
    const float fMax;
    if (pxStateData != NULL) {
        if (!m_xOwnerActor.CanPlayHoldAnim()) {
            return;
        }
        uAnimFlags = 0x8000D;
        uHoldHash = pxStateData->GetWeaponHoldAnimHash();
        if (uHoldHash != 0u) {
            pxHoldBlend = new Asura_AnimationBlend(1.0f);
            uHoldFlags = uAnimFlags;
            uControllerHash = PlayAnimation(uHoldFlags, 0x28000, uHoldHash, pxHoldBlend, pxDestGroup, 0.0f);
            if (uControllerHash != 0u) {
                pxController = m_pxAnimation->GetControllerAnimationFromHash(uControllerHash);
                if (pxController != NULL) {
                    pxController->SetParametricEndTime(0.0f);
                }
            }
        }
        uLoweredHash = pxStateData->GetWeaponLoweredAnimHash();
        if (!bHoldAnimOnly && uLoweredHash != 0u) {
            fMin = pxStateData->GetWeaponLoweredMinTimer();
            fMax = pxStateData->GetWeaponLoweredMaxTimer();
            fTimer = (fMax - fMin) * m_fWeaponLoweredTimerProportion + fMin;
            pxLoweredBlend = new Asura_AnimationBlend(1.0f);
            m_uRestAnimControllerHash = PlayAnimation(uAnimFlags, 0x28000, uLoweredHash, pxLoweredBlend, pxDestGroup, fTimer);
            if (m_uRestAnimControllerHash != 0u) {
                pxController = m_pxAnimation->GetControllerAnimationFromHash(m_uRestAnimControllerHash);
                if (pxController != NULL) {
                    pxController->SetParametricEndTime(fTimer);
                }
            }
        }
    }
} // pdbx: the closing brace's line entry is line 2039
// pdbx: overlap: the first line entry of Sniper2_Vertebrate_AnimationHandler::ChangeWeaponLoweredTimer is line 2042, but line 2059 is the first free one
// match: 0x01752010
// Sniper2_Vertebrate_AnimationHandler::ChangeWeaponLoweredTimer
void Sniper2_Vertebrate_AnimationHandler::ChangeWeaponLoweredTimer()
{
    m_fWeaponLoweredTimerProportion = Asura_Random::GetFloat(0.0f, 1.0f);
} // pdbx: the closing brace's line entry is line 2044
// pdbx: overlap: the first line entry of Sniper2_Vertebrate_AnimationHandler::AddConsoleVariables is line 2047, but line 2066 is the first free one
// match: 0x01752080
// Sniper2_Vertebrate_AnimationHandler::AddConsoleVariables
void Sniper2_Vertebrate_AnimationHandler::AddConsoleVariables()
{
    Asura_CommandConsole::AddVar(L"Animation.BlendRates.Default_IdleTowardsWalk", "", 0.100000001f, 30.0f);
    Asura_CommandConsole::AddVar(L"Animation.BlendRates.Default_IdleTowardsRun", "", 0.100000001f, 30.0f);
    Asura_CommandConsole::AddVar(L"Animation.BlendRates.Default_IdleTowardsSprint", "", 0.100000001f, 30.0f);
    Asura_CommandConsole::AddVar(L"Animation.BlendRates.Default_WalkTowardsIdle", "", 0.100000001f, 30.0f);
    Asura_CommandConsole::AddVar(L"Animation.BlendRates.Default_WalkTowardsRun", "", 0.100000001f, 30.0f);
    Asura_CommandConsole::AddVar(L"Animation.BlendRates.Default_WalkTowardsSprint", "", 0.100000001f, 30.0f);
    Asura_CommandConsole::AddVar(L"Animation.BlendRates.Default_RunTowardsIdle", "", 0.100000001f, 30.0f);
    Asura_CommandConsole::AddVar(L"Animation.BlendRates.Default_RunTowardsWalk", "", 0.100000001f, 30.0f);
    Asura_CommandConsole::AddVar(L"Animation.BlendRates.Default_RunTowardsSprint", "", 0.100000001f, 30.0f);
    Asura_CommandConsole::AddVar(L"Animation.BlendRates.Default_SprintTowardsIdle", "", 0.100000001f, 30.0f);
    Asura_CommandConsole::AddVar(L"Animation.BlendRates.Default_SprintTowardsWalk", "", 0.100000001f, 30.0f);
    Asura_CommandConsole::AddVar(L"Animation.BlendRates.Default_SprintTowardsRun", "", 0.100000001f, 30.0f);
    Asura_CommandConsole::AddVar(L"Animation.BlendRates.Firing_RunTowardsIdle", "", 0.100000001f, 30.0f);
    Asura_CommandConsole::AddVar(L"Animation.BlendRates.Firing_RunTowardsWalk", "", 0.100000001f, 30.0f);
    Asura_CommandConsole::AddVar(L"Animation.BlendRates.Firing_SprintTowardsIdle", "", 0.100000001f, 30.0f);
    Asura_CommandConsole::AddVar(L"Animation.BlendRates.Firing_SprintTowardsWalk", "", 0.100000001f, 30.0f);
    Asura_CommandConsole::AddVar(L"Animation.BlendRates.Firing_SprintTowardsRun", "", 0.100000001f, 30.0f);
    Asura_CommandConsole::AddVar(L"Animation.BlendRates.AI.Default_IdleTowardsWalk", "", 0.100000001f, 30.0f);
    Asura_CommandConsole::AddVar(L"Animation.BlendRates.AI.Default_IdleTowardsRun", "", 0.100000001f, 30.0f);
    Asura_CommandConsole::AddVar(L"Animation.BlendRates.AI.Default_IdleTowardsSprint", "", 0.100000001f, 30.0f);
    Asura_CommandConsole::AddVar(L"Animation.BlendRates.AI.Default_WalkTowardsIdle", "", 0.100000001f, 30.0f);
    Asura_CommandConsole::AddVar(L"Animation.BlendRates.AI.Default_WalkTowardsRun", "", 0.100000001f, 30.0f);

    Asura_CommandConsole::AddVar(L"Animation.BlendRates.AI.Default_WalkTowardsSprint", "", 0.100000001f, 30.0f);

    Asura_CommandConsole::AddVar(L"Animation.BlendRates.AI.Default_RunTowardsIdle", "", 0.100000001f, 30.0f);

    Asura_CommandConsole::AddVar(L"Animation.BlendRates.AI.Default_RunTowardsWalk", "", 0.100000001f, 30.0f);

    Asura_CommandConsole::AddVar(L"Animation.BlendRates.AI.Default_RunTowardsSprint", "", 0.100000001f, 30.0f);

    Asura_CommandConsole::AddVar(L"Animation.BlendRates.AI.Default_SprintTowardsIdle", "", 0.100000001f, 30.0f);

    Asura_CommandConsole::AddVar(L"Animation.BlendRates.AI.Default_SprintTowardsWalk", "", 0.100000001f, 30.0f);

    Asura_CommandConsole::AddVar(L"Animation.BlendRates.AI.Default_SprintTowardsRun", "", 0.100000001f, 30.0f);

    Asura_CommandConsole::AddVar(L"Animation.BlendRates.AI.Firing_RunTowardsIdle", "", 0.100000001f, 30.0f);

    Asura_CommandConsole::AddVar(L"Animation.BlendRates.AI.Firing_RunTowardsWalk", "", 0.100000001f, 30.0f);

    Asura_CommandConsole::AddVar(L"Animation.BlendRates.AI.Firing_SprintTowardsIdle", "", 0.100000001f, 30.0f);

    Asura_CommandConsole::AddVar(L"Animation.BlendRates.AI.Firing_SprintTowardsWalk", "", 0.100000001f, 30.0f);

    Asura_CommandConsole::AddVar(L"Animation.BlendRates.AI.Firing_SprintTowardsRun", "", 0.100000001f, 30.0f);


    Asura_CommandConsole::AddVar(L"Sniper2.Actor.FlinchWhileFiringWeight", &dvs_fFiringWeight, 0.0500000007f, 1.0f);
    Asura_CommandConsole::AddVar(L"Sniper2.Actor.RehitFlinchWeight", &dvs_fRehitWeight, 0.100000001f, 1.0f);
    Asura_CommandConsole::AddVar(L"Sniper2.Actor.StanceChangeTweenTime_Idle", &dvs_fSlowStanceTweenTime, 0.100000001f, 1.0f);
    Asura_CommandConsole::AddVar(L"Sniper2.Actor.StanceChangeTweenTime_Moving", &dvs_fFastStanceTweenTime, 0.100000001f, 1.0f);
    Asura_CommandConsole::AddVar(L"Sniper2.Actor.CoverChangeTweenTime", &dvs_fCoverChangeTweenTime, 0.100000001f, 1.0f);

    Asura_CommandConsole::AddVar(L"Animation.IK.RootBoneMaxMovement", &dvs_fRootBoneMaxMovement, 0.0500000007f, 0.5f);

    Sniper2_Actor_FidgetAnimHandler::AddConsoleVariables();

}
// pdbx: overlap: the first line entry of Sniper2_Vertebrate_AnimationHandler::RequestIKSolverReinitialisation is line 2133, but line 2130 is the first free one
// match: 0x01752820
// Sniper2_Vertebrate_AnimationHandler::RequestIKSolverReinitialisation
void Sniper2_Vertebrate_AnimationHandler::RequestIKSolverReinitialisation()
{
    m_bIKSolverInitRequested = true;

    if (m_xIKSolver.GetFirstChain()) {

        m_xIKSolver.Clear();
    }
}






// match: 0x017528E0
// Sniper2_Vertebrate_AnimationHandler::Render
void Sniper2_Vertebrate_AnimationHandler::Render() const
{
    // pdbx: partial lift (5 of 90 instructions unrecognised)
    Asura_Ragdoll_Wrapper *pxRagdollWrapper;
    Asura_Physics_Ragdoll *pxRagdoll;
    const Asura_AnimationAttachment_Sticky *pxAttachment;
    Asura_Animation *pxParentAnimation;
    const int iMarkerPointIndex;
    const int iMarkerPointSkinIndex;
    const unsigned int uBoneID;
    pxRagdollWrapper = Asura_Ragdoll_Wrapper::GetRagdollWrapper(m_iRagdollHandle);
    pxRagdoll = NULL;
    if (pxRagdollWrapper != NULL) {
        if (Asura_CPUProfile_Renderer::IsDetailedEntityRender()) {
            Asura_CPUProfile_Renderer::SetName(46, "Entity Render - Ragdoll Animation Update");
            Asura_CPUProfile_Renderer::StartProfile(46);
        }
        if (!pxRagdollWrapper->IsFadingOut()) {
            pxRagdoll = pxRagdollWrapper->GetPhysicsRagdollPointer();
            if (pxRagdoll != NULL) {
                // unrec +0x00A5: mov eax, dword ptr [edx + 4]
                // unrec +0x00A8: mov ecx, dword ptr [eax + 8]
                // unrec +0x00B1: lea ecx, [edx + ecx + 4]
                // unrec +0x00B5: call 0xb1c757
                // unrec +0x00BA: mov dword ptr [ebp - 0x2c], eax
                if (pxAttachment != NULL) {
                    iMarkerPointIndex = pxAttachment->GetMarkerPointIndex();
                    iMarkerPointSkinIndex = pxAttachment->GetMarkerPointSkinIndex();
                    pxParentAnimation = pxAttachment->GetParentAnimation();
                    Asura_Vector_3 xPosition;
                    if (pxParentAnimation->GetMarkerLocation(iMarkerPointIndex, iMarkerPointSkinIndex, &xPosition, NULL, true)) {
                        uBoneID = pxAttachment->GetStickyBoneID();
                        pxRagdoll->SetBonePosition(uBoneID, xPosition);
                    }
                }
            }
        }

        pxRagdollWrapper->Update(m_pxAnimation);

        if (Asura_CPUProfile_Renderer::IsDetailedEntityRender()) {

            Asura_CPUProfile_Renderer::StopProfile(46);
        }


        return;
    }
    Sniper2_Actor_AnimationHandler::Render();

}



// match: 0x01752B30
// Sniper2_Vertebrate_AnimationHandler::RenderDebugInfo
void Sniper2_Vertebrate_AnimationHandler::RenderDebugInfo(Asura_Vector_3 &xOutputPos)
{
    // pdbx: partial lift (11 of 163 instructions unrecognised)
    int iOutputPosY;
    int iOutputPosX;
    const Sniper2_InventoryWeapon_RangedWeapon *pxCurrentWeapon;
    const int iFormatFlags;
    const unsigned int uARGB;
    const char *szSlowText;
    const char *szFastText;
    Sniper2_Actor_AnimationHandler::RenderDebugInfo(xOutputPos);
    // unrec +0x0037: push ecx
    // unrec +0x0038: fstp dword ptr [esp]
    // unrec +0x003B: call 0xae2101
    // unrec +0x0043: mov dword ptr [ebp - 0x14], eax
    // unrec +0x004E: push ecx
    // unrec +0x004F: fstp dword ptr [esp]
    // unrec +0x0052: call 0xae8362
    // unrec +0x005A: mov dword ptr [ebp - 0x20], eax
    uARGB = 0xFFFFFFFF;
    iFormatFlags = 2;
    iOutputPosY = iOutputPosY + 1;
    // unrec +0x008F: fstp qword ptr [esp]
    // unrec +0x00A6: call 0xb03112
    szSlowText = Sniper2_Actor_AnimStateData::GetStateText(m_eCurrentSpeedGroupSlow);
    szFastText = Sniper2_Actor_AnimStateData::GetStateText(m_eCurrentSpeedGroupFast);
    iOutputPosY = iOutputPosY + 1;
    // unrec +0x0132: call 0xb03112
    iOutputPosY = iOutputPosY + 1;
    Asura_DebugText::AddTextBlock(iOutputPosX, iOutputPosY, -1, 2, "%s", Sniper2_Actor_AnimStateData::GetStateText(m_eMovementState, false));
    iOutputPosY = iOutputPosY + 1;
    Asura_DebugText::AddTextBlock(iOutputPosX, iOutputPosY, -1, 2, "%s", Sniper2_Actor_AnimStateData::GetStateText(m_eAimingState));
    pxCurrentWeapon = m_xOwnerActor.GetCurrentWeapon();
    if (pxCurrentWeapon != NULL) {
    } else {
    }
    iOutputPosY = iOutputPosY + 1;
    Asura_DebugText::AddTextBlock(iOutputPosX, iOutputPosY, -1, 2, "Weapon: %S", L"none");
} // pdbx: the closing brace's line entry is line 2233
// pdbx: overlap: the first line entry of Sniper2_Vertebrate_AnimationHandler::IsRagdoll is line 2238, but line 2245 is the first free one
// match: 0x01752E60
// Sniper2_Vertebrate_AnimationHandler::IsRagdoll
bool Sniper2_Vertebrate_AnimationHandler::IsRagdoll() const
{
    return Asura_Ragdoll_Wrapper::GetRagdollWrapper(m_iRagdollHandle) != NULL;
} // pdbx: the closing brace's line entry is line 2240
// pdbx: overlap: the first line entry of Sniper2_Vertebrate_AnimationHandler::IsRagdollFadingOut is line 2243, but line 2252 is the first free one
// match: 0x01752EC0
// Sniper2_Vertebrate_AnimationHandler::IsRagdollFadingOut
bool Sniper2_Vertebrate_AnimationHandler::IsRagdollFadingOut() const
{
    const Asura_Ragdoll_Wrapper *pxRW;
    pxRW = Asura_Ragdoll_Wrapper::GetRagdollWrapper(m_iRagdollHandle);
    if (pxRW != NULL) {
    } else {
    }
    return false;
} // pdbx: the closing brace's line entry is line 2246
// pdbx: overlap: the first line entry of Sniper2_Vertebrate_AnimationHandler::EnableIKSolver is line 2249, but line 2264 is the first free one
// match: 0x01752F50
// Sniper2_Vertebrate_AnimationHandler::EnableIKSolver
void Sniper2_Vertebrate_AnimationHandler::EnableIKSolver()
{
    if (m_pxAnimation != NULL) {
        m_pxAnimation->SetIKSolver(&m_xIKSolver);
        m_xIKSolver.Enable();
    }
} // pdbx: the closing brace's line entry is line 2255
// pdbx: overlap: the first line entry of Sniper2_Vertebrate_AnimationHandler::DisableIKSolver is line 2258, but line 2274 is the first free one
// match: 0x01753080
// Sniper2_Vertebrate_AnimationHandler::DisableIKSolver
void Sniper2_Vertebrate_AnimationHandler::DisableIKSolver()
{
    if (m_pxAnimation != NULL) {
        m_pxAnimation->SetIKSolver(NULL);
        m_xIKSolver.Disable();
    }
} // pdbx: the closing brace's line entry is line 2264
// pdbx: overlap: the first line entry of Sniper2_Vertebrate_AnimationHandler::ResetMovementParametrics is line 2267, but line 2284 is the first free one
// match: 0x01753160
// Sniper2_Vertebrate_AnimationHandler::ResetMovementParametrics
void Sniper2_Vertebrate_AnimationHandler::ResetMovementParametrics()
{
    // pdbx: partial lift (11 of 33 instructions unrecognised)
    m_fMoveAngle = 0.0f;
    m_fSpeedParametric = 0.0f;
    Asura_Euler_3 xEuler;
    // unrec +0x005D: mov eax, dword ptr [edx + 4]
    // unrec +0x0060: mov ecx, dword ptr [eax + 8]
    // unrec +0x0069: mov eax, dword ptr [edx + 4]
    // unrec +0x006C: mov edx, dword ptr [eax + 8]
    // unrec +0x0075: lea edx, [eax + edx + 4]
    // unrec +0x007F: mov eax, dword ptr [eax + ecx + 4]
    // unrec +0x0085: mov ecx, edx
    // unrec +0x0087: mov edx, dword ptr [eax + 8]
    // unrec +0x008A: call edx
    // unrec +0x0093: push eax
    // unrec +0x0097: call 0xb1cef0
    m_fWorldspaceMoveAngle = xEuler.y;
} // pdbx: the closing brace's line entry is line 2274
// pdbx: overlap: the first line entry of Sniper2_Vertebrate_AnimationHandler::IsCurrentAnimStateFinished is line 2277, but line 2306 is the first free one
// match: 0x01753290
// Sniper2_Vertebrate_AnimationHandler::IsCurrentAnimStateFinished
bool Sniper2_Vertebrate_AnimationHandler::IsCurrentAnimStateFinished() const
{
    Asura_AnimationController_Animation *pxAACA;
    if (m_pxAnimation != NULL) {
    } else {
    }
    pxAACA = NULL;
    if (pxAACA != NULL) {
    }
    return pxAACA->IsFinished();
} // pdbx: the closing brace's line entry is line 2280
// pdbx: overlap: the first line entry of Sniper2_Vertebrate_AnimationHandler::PauseCurrentAnimState is line 2283, but line 2320 is the first free one
// match: 0x01753370
// Sniper2_Vertebrate_AnimationHandler::PauseCurrentAnimState
void Sniper2_Vertebrate_AnimationHandler::PauseCurrentAnimState()
{
    // pdbx: partial lift (5 of 38 instructions unrecognised)
    unsigned int uSpeedItr;
    unsigned int uDirItr;
    Asura_AnimationController_Animation *pxAACA;
    uSpeedItr = 0u;
    for (; uSpeedItr < 2u; uSpeedItr = uSpeedItr + 1) {
        uDirItr = 0u;
        for (; uDirItr < 2u; uDirItr = uDirItr + 1) {
            if (m_pxAnimation != NULL) {
                // unrec +0x0062: lea edx, [ecx + eax*8 + 0x90]
                // unrec +0x006C: mov ecx, dword ptr [edx + eax*4]
                // unrec +0x006F: push ecx
                // unrec +0x0076: call 0xb1d58a
                // unrec +0x007B: mov dword ptr [ebp - 0x2c], eax
                if (pxAACA != NULL) {
                    if (pxAACA->IsPlaying()) {
                        pxAACA->Pause();
                    }
                }
            }
        }
    }
} // pdbx: the closing brace's line entry is line 2299
// pdbx: overlap: the first line entry of Sniper2_Vertebrate_AnimationHandler::PlayCurrentAnimState is line 2302, but line 2348 is the first free one
// match: 0x01753450
// Sniper2_Vertebrate_AnimationHandler::PlayCurrentAnimState
void Sniper2_Vertebrate_AnimationHandler::PlayCurrentAnimState()
{
    // pdbx: partial lift (5 of 38 instructions unrecognised)
    unsigned int uSpeedItr;
    unsigned int uDirItr;
    Asura_AnimationController_Animation *pxAACA;
    uSpeedItr = 0u;
    for (; uSpeedItr < 2u; uSpeedItr = uSpeedItr + 1) {
        uDirItr = 0u;
        for (; uDirItr < 2u; uDirItr = uDirItr + 1) {
            if (m_pxAnimation != NULL) {
                // unrec +0x0062: lea edx, [ecx + eax*8 + 0x90]
                // unrec +0x006C: mov ecx, dword ptr [edx + eax*4]
                // unrec +0x006F: push ecx
                // unrec +0x0076: call 0xb1d58a
                // unrec +0x007B: mov dword ptr [ebp - 0x2c], eax
                if (pxAACA != NULL) {
                    if (!pxAACA->IsPlaying()) {
                        pxAACA->Play();
                    }
                }
            }
        }
    }
} // pdbx: the closing brace's line entry is line 2318
// pdbx: overlap: the first line entry of Sniper2_Vertebrate_AnimationHandler::SetCurrentAnimStateLooped is line 2321, but line 2376 is the first free one
// match: 0x01753530
// Sniper2_Vertebrate_AnimationHandler::SetCurrentAnimStateLooped
void Sniper2_Vertebrate_AnimationHandler::SetCurrentAnimStateLooped(const bool bSet)
{
    // pdbx: partial lift (5 of 77 instructions unrecognised)
    unsigned int uSpeedItr;
    unsigned int uDirItr;
    Asura_AnimationController_Animation *pxAACA;
    bool bIsStateAnim;
    const Asura_AnimationController_Group *pxParent;
    uSpeedItr = 0u;
    for (; uSpeedItr < 2u; uSpeedItr = uSpeedItr + 1) {
        uDirItr = 0u;
        for (; uDirItr < 2u; uDirItr = uDirItr + 1) {
            if (m_pxAnimation != NULL) {
                // unrec +0x006E: lea edx, [ecx + eax*8 + 0x90]
                // unrec +0x0078: mov ecx, dword ptr [edx + eax*4]
                // unrec +0x007B: push ecx
                // unrec +0x0082: call 0xb1d58a
                // unrec +0x0087: mov dword ptr [ebp - 0x2c], eax
                if (pxAACA != NULL) {
                    bIsStateAnim = false;
                    pxParent = m_pxAnimation->GetControllerGroupFromHash(pxAACA->GetParentControllerHash());
                    while (pxParent != NULL && !bIsStateAnim) {
                        if (pxParent->GetControllerHash() == m_uRootStatesGroupHash) {
                            bIsStateAnim = true;
                        }
                        pxParent = m_pxAnimation->GetControllerGroupFromHash(pxParent->GetParentControllerHash());
                    }
                    if (bIsStateAnim) {
                        if (bSet) {
                            pxAACA->SetControllerFlags(pxAACA->GetControllerFlags() | 0x10000);
                        } else {
                            pxAACA->SetControllerFlags(pxAACA->GetControllerFlags() & 0xFFFEFFFF);
                        }
                    }
                }
            }
        }
    }
} // pdbx: the closing brace's line entry is line 2357
// pdbx: overlap: the first line entry of Sniper2_Vertebrate_AnimationHandler::RecreateFlinchGroup is line 2364, but line 2418 is the first free one
// match: 0x017536D0
// Sniper2_Vertebrate_AnimationHandler::RecreateFlinchGroup
unsigned int Sniper2_Vertebrate_AnimationHandler::RecreateFlinchGroup(unsigned int uGroupHash, const char *szGroupName, Asura_AnimationController_Group *&pxGroup, unsigned int uPriority)
{
    // pdbx: partial lift (1 of 155 instructions unrecognised)
    unsigned int uGroupControllerHash;
    Sniper2_AnimationBlend_TweenInUseGroup *pxGroupBlend;
    static unsigned char ucIgnore;
    const bool bSetupOK;
    Asura_AnimationController_Animation *pxAACA;
    unsigned int uNullID;
    unsigned int uNullFlags;
    Asura_AnimationBlend *pxNullBlend;
    uGroupControllerHash = 0u;
    pxGroupBlend = new Sniper2_AnimationBlend_TweenInUseGroup(0.100000001f, 0.100000001f, false, true, true, true);
    pxGroup = m_pxAnimation->CreateControllerGroup(uGroupHash, 0x40003, uPriority, pxGroupBlend, NULL);
    AsuraAssert_CheckForInitialise();
    if (ucIgnore != g_ucAssertIgnoreCounter && pxGroup == NULL) {
        bSetupOK = Asura_AssertfSetup("c:\\sourcecode\\asura_root\\project\\sniperv2\\game\\independent\\actor\\vertebrates\\sniper2_vertebrate_animationhandler.cpp", 2364 + 7, "pxGroup", &ucIgnore);
        if (bSetupOK) {
            if (Asura_AssertfFired("Failed to create flinch group: %s", szGroupName)) {
                // unrec +0x011A: int3
            }
        }
    }
    if (pxGroup == NULL) {
        if (pxGroupBlend != NULL) {
        } else {
        }
    } else {
        uGroupControllerHash = pxGroup->GetControllerHash();
        pxGroup->SetName(szGroupName);
        pxNullBlend = new Asura_AnimationBlend(1.0f, false);
        uNullFlags = 13u;
        pxNullBlend->SetDeltasUseBlends(true);
        uNullID = PlayAnimation(uNullFlags, 24576u, Sniper2_Actor_AnimationHandler::s_uNullDelta, pxNullBlend, pxGroup, 0.0f);
        pxAACA = m_pxAnimation->GetControllerAnimationFromHash(uNullID);
        if (pxAACA != NULL) {
            pxAACA->Stop();
        }
    }
    return uGroupControllerHash;
} // pdbx: the closing brace's line entry is line 2395
// pdbx: overlap: the first line entry of Sniper2_Vertebrate_AnimationHandler::AreAnyFlinchPlaying is line 2398, but line 2462 is the first free one
// match: 0x017539D0
// Sniper2_Vertebrate_AnimationHandler::AreAnyFlinchPlaying
bool Sniper2_Vertebrate_AnimationHandler::AreAnyFlinchPlaying() const
{
    Asura_AnimationController_Group *pxArmsGroup;
    Asura_AnimationController_Group *pxLegsGroup;
    Asura_AnimationController_Group *pxTorsoGroup;
    pxLegsGroup = m_pxAnimation->GetControllerGroupFromHash(m_uRootLegsFlinchGroupHash);
    pxArmsGroup = m_pxAnimation->GetControllerGroupFromHash(m_uRootArmsFlinchGroupHash);
    pxTorsoGroup = m_pxAnimation->GetControllerGroupFromHash(m_uRootTorsoFlinchGroupHash);
    if (pxLegsGroup == NULL && pxArmsGroup == NULL && pxTorsoGroup == NULL) {
    } else {
    }
    return true;
} // pdbx: the closing brace's line entry is line 2404
// pdbx: overlap: the first line entry of Sniper2_Vertebrate_AnimationHandler::StopAllFlinches is line 2407, but line 2478 is the first free one
// match: 0x01753AA0
// Sniper2_Vertebrate_AnimationHandler::StopAllFlinches
void Sniper2_Vertebrate_AnimationHandler::StopAllFlinches(bool bInstant)
{
    StopFlinchesInGroup(m_uRootLegsFlinchGroupHash, bInstant);
    StopFlinchesInGroup(m_uRootArmsFlinchGroupHash, bInstant);
    StopFlinchesInGroup(m_uRootTorsoFlinchGroupHash, bInstant);
} // pdbx: the closing brace's line entry is line 2411
// pdbx: overlap: the first line entry of Sniper2_Vertebrate_AnimationHandler::StopFlinchesInGroup is line 2414, but line 2487 is the first free one
// match: 0x01753B40
// Sniper2_Vertebrate_AnimationHandler::StopFlinchesInGroup
void Sniper2_Vertebrate_AnimationHandler::StopFlinchesInGroup(unsigned int uGroupHash, bool bInstant)
{
    // pdbx: partial lift (7 of 73 instructions unrecognised)
    Asura_AnimationController_Group *pxGroup;
    Asura_AnimationController_Animation *pxAACA;
    // unrec +0x0035: mov eax, dword ptr [edx + 4]
    // unrec +0x0038: mov ecx, dword ptr [eax + 8]
    // unrec +0x0041: lea ecx, [edx + ecx + 4]
    // unrec +0x0045: call 0xb040d5
    // unrec +0x004A: movzx eax, al
    // unrec +0x004D: test eax, eax
    // unrec +0x004F: je 0x1753b96
    return;
    if (uGroupHash != 0u) {
        if (m_pxAnimation == NULL) {
            ASURA_ASSERT(false, "StopFlinchesinGroup: Could not get animation from the animation handler");
            return;
        }
        pxGroup = m_pxAnimation->GetControllerGroupFromHash(uGroupHash);
        if (pxGroup != NULL) {
            if (bInstant) {
                pxGroup->DestroyAllChildControllers();
                return;
            }
            pxAACA = pxGroup->GetFirstChildController();
            while (pxAACA != NULL) {
                pxAACA->Stop();
                if (pxAACA->GetBlendToNextController()) {
                    pxAACA = pxAACA->GetBlendToNextController()->GetNextController();
                } else {
                    pxAACA = NULL;
                }
            }
        }
    }
} // pdbx: the closing brace's line entry is line 2455
// pdbx: overlap: the first line entry of Sniper2_Vertebrate_AnimationHandler::PlayFlinchAnimation is line 2458, but line 2526 is the first free one
// match: 0x01753CD0
// Sniper2_Vertebrate_AnimationHandler::PlayFlinchAnimation
void Sniper2_Vertebrate_AnimationHandler::PlayFlinchAnimation(int iBoneHit, float fBaseWeight, const Asura_Vector_3 &xImpactDirection, bool bForceTorso, bool bDeathReplacement, bool bPlayLegFlinches)
{
    // pdbx: partial lift (84 of 1643 instructions unrecognised)
    unsigned int uFlags;
    bool bTorsoUseRandomDir;
    Asura_AnimationController_Group *pxArmsGroup;
    const Sniper2_Actor_AnimStateData *pxState;
    Asura_AnimationController_Group *pxLegsGroup;
    bool bIsPlayingTorsoFlinch;
    float fWeight;
    float fProbability;
    bool bRehit;
    Asura_Blueprint *pxHitReaction;
    unsigned int uNullFlags;
    bool bPlayTorsoFlinch;
    bool bHeadUseRandomDir;
    unsigned int uFaceAnimHash;
    bool bPlayLegsFlinch;
    bool bLegsUseRandomDir;
    int iFlags;
    bool bIsPlayingLegsFlinch;
    Sniper2_Flinch_Blend xFlinchBlend;
    Asura_Vector_3 xRandomDir;
    Asura_AnimationController_Group *pxTorsoGroup;
    bool bArmsUseRandomDir;
    Asura_AnimationController_Group *pxFiringGroup;
    unsigned int uBaseParamHash;
    bool bPlayHeadFlinch;
    Asura_AnimationBlend_AnimatedTween *pxFacialAnimBlend;
    bool bIsPlayingArmsFlinch;
    bool bFiring;
    bool bPlayArmsFlinch;
    char szState[32];
    static unsigned char ucIgnore;
    const bool bSetupOK;
    Asura_AnimationBlend *pxBlend;
    const Asura_Matrix_3x3 &xOri;
    float fBlendInTime;
    unsigned int uMovingAnimFlags;
    Asura_AnimationController_Animation *pxAACA;
    Sniper2_Inventory_System *pxInventory;
    Sniper2_Inventory_Group *pxGroup;
    Sniper2_InventoryWeapon_RangedWeapon *pxCurrentWeapon;
    pxState = GetCurrentAnimStateData();
    if (m_pxAnimation != NULL) {
        if (pxState == NULL) {
            return;
        }
        pxLegsGroup = m_pxAnimation->GetControllerGroupFromHash(m_uRootLegsFlinchGroupHash);
        pxArmsGroup = m_pxAnimation->GetControllerGroupFromHash(m_uRootArmsFlinchGroupHash);
        pxTorsoGroup = m_pxAnimation->GetControllerGroupFromHash(m_uRootTorsoFlinchGroupHash);
        pxHitReaction = Asura_Blueprint_System::GetBlueprintByHashID(0xAA552ABC, pxState->GetHitReactionBPHash());
        if (m_xOwnerActor.IsAIActor()) {
            // unrec +0x010D: mov eax, dword ptr [edx + 4]
            // unrec +0x0110: mov ecx, dword ptr [eax + 8]
            // unrec +0x0119: lea ecx, [edx + ecx + 4]
            // unrec +0x011D: call 0xaf931a
            // unrec +0x0122: test eax, eax
            // unrec +0x0124: je 0x1753e81
            // unrec +0x013C: mov eax, dword ptr [edx + 4]
            // unrec +0x013F: mov ecx, dword ptr [eax + 8]
            // unrec +0x0148: lea ecx, [edx + ecx + 4]
            // unrec +0x014C: call 0xaf931a
            // unrec +0x0151: mov ecx, eax
            // unrec +0x0153: call 0xb17793
            // unrec +0x0158: test eax, eax
            // unrec +0x015A: je 0x1753e81
            // unrec +0x016E: mov eax, dword ptr [edx + 4]
            // unrec +0x0171: mov ecx, dword ptr [eax + 8]
            // unrec +0x017A: lea ecx, [edx + ecx + 4]
            // unrec +0x017E: call 0xaf931a
            // unrec +0x0183: mov ecx, eax
            // unrec +0x0185: call 0xb17793
            // unrec +0x018A: mov ecx, eax
            // unrec +0x018C: call 0xb210f4
            // unrec +0x0191: mov esi, eax
            // unrec +0x0198: cmp esi, eax
            // unrec +0x019A: jne 0x1753e81
            pxHitReaction = Asura_Blueprint_System::GetBlueprintByHashID(0xAA552ABC, 0x1E98C000);
        }
        iFlags = m_pxAnimation->GetFlagsForAllAnimsLastFrame();
        // unrec +0x01C7: je 0x1753e9e
        return;
        if (pxHitReaction == NULL) {
            Sniper2_Actor_AnimStateData::GetStateDescription(&szState, 32u, m_eAimingState, m_eMovementState, m_xOwnerActor.GetMovementSpeed());
            AsuraAssert_CheckForInitialise();
            if (ucIgnore != g_ucAssertIgnoreCounter && (1 & 1) != 0) {
                bSetupOK = Asura_AssertfSetup("c:\\sourcecode\\asura_root\\project\\sniperv2\\game\\independent\\actor\\vertebrates\\sniper2_vertebrate_animationhandler.cpp", 2458 + 41, "false", &ucIgnore);
                if (bSetupOK) {
                    if (Asura_AssertfFired("PlayFlinch: Could not get the hit reaction blueprint\nState: %s", &szState)) {
                        // unrec +0x0285: int3
                    }
                }
            }
            return;
        }
        bIsPlayingLegsFlinch = pxLegsGroup != NULL;
        bIsPlayingArmsFlinch = pxArmsGroup != NULL;
        bIsPlayingTorsoFlinch = pxTorsoGroup != NULL;
        fWeight = fBaseWeight;
        if (!bIsPlayingLegsFlinch && !bIsPlayingArmsFlinch && !bIsPlayingTorsoFlinch) {
        } else {
        }
        bRehit = true;
        bFiring = false;
        pxFiringGroup = m_pxAnimation->GetControllerGroupFromHash(m_uRootFiringGroupHash);
        if (pxFiringGroup != NULL) {
            bFiring = !pxFiringGroup->IsFinished();
            if (bFiring) {
                if (!m_xOwnerActor.IsAIActor()) {
                    fWeight = fWeight * dvs_fFiringWeight;
                }
            }
            uNullFlags = 13u;
            uFlags = uNullFlags | 0x80000;
            uBaseParamHash = Sniper2_ClientEntity_Actor::GetFlinchRegionFromBoneID(iBoneHit);
            fProbability = pxHitReaction->GetParameterAsFloat(Asura_ConcatenateHashID(uBaseParamHash, szARMFLINCH_USE_HITDIR), 0.0f);
            if (pxHitReaction->GetParameterAsBool(Asura_ConcatenateHashID(uBaseParamHash, szPLAY_ARMS), false) && !bForceTorso) {
            } else {
            }
            bPlayArmsFlinch = false;
            // unrec +0x047F: fxch st(1)
            // unrec +0x0481: fcompi st(1)
            // unrec +0x0483: fstp st(0)
            // unrec +0x0485: jbe 0x1754163
            // unrec +0x0491: jmp 0x175416d
            bArmsUseRandomDir = false;
            fProbability = pxHitReaction->GetParameterAsFloat(Asura_ConcatenateHashID(uBaseParamHash, szLEGFLINCH_USE_HITDIR), 0.0f);
            if (pxHitReaction->GetParameterAsBool(Asura_ConcatenateHashID(uBaseParamHash, szPLAY_LEGS), false) && !bForceTorso) {
                if (!m_xOwnerActor.IsPlayer() && bPlayLegFlinches) {
                } else {
                }
                bPlayLegsFlinch = false;
                // unrec +0x0569: fxch st(1)
                // unrec +0x056B: fcompi st(1)
                // unrec +0x056D: fstp st(0)
                // unrec +0x056F: jbe 0x175424d
                // unrec +0x057B: jmp 0x1754257
                bLegsUseRandomDir = false;
                fProbability = pxHitReaction->GetParameterAsFloat(Asura_ConcatenateHashID(uBaseParamHash, szTORSOFLINCH_USE_HITDIR), 0.0f);
                if (!pxHitReaction->GetParameterAsBool(Asura_ConcatenateHashID(uBaseParamHash, szPLAY_TORSO), false) && !bForceTorso) {
                } else {
                }
                bPlayTorsoFlinch = true;
                // unrec +0x0628: fxch st(1)
                // unrec +0x062A: fcompi st(1)
                // unrec +0x062C: fstp st(0)
                // unrec +0x062E: jbe 0x1754314
                bTorsoUseRandomDir = !bForceTorso;
                fProbability = pxHitReaction->GetParameterAsFloat(Asura_ConcatenateHashID(uBaseParamHash, szHEADFLINCH_USE_HITDIR), 0.0f);
                if (pxHitReaction->GetParameterAsBool(Asura_ConcatenateHashID(uBaseParamHash, szPLAY_HEAD), false) && !bForceTorso) {
                } else {
                }
                bPlayHeadFlinch = false;
                // unrec +0x06EF: fxch st(1)
                // unrec +0x06F1: fcompi st(1)
                // unrec +0x06F3: fstp st(0)
                // unrec +0x06F5: jbe 0x17543d3
                // unrec +0x0701: jmp 0x17543dd
                bHeadUseRandomDir = false;
                fWeight = pxHitReaction->GetParameterAsFloat(Asura_ConcatenateHashID(uBaseParamHash, szWEIGHT_MODIFIER), 1.0f) * fWeight;
                // unrec +0x0761: fstp dword ptr [esp]
                // unrec +0x078B: call 0xae7bb5
                // unrec +0x079D: fxch st(1)
                // unrec +0x079F: fucompi st(1)
                // unrec +0x07A1: fstp st(0)
                // unrec +0x07A3: lahf
                // unrec +0x07A4: test ah, 0x44
                // unrec +0x07A7: jp 0x17544ce
                // unrec +0x07C1: fstp dword ptr [esp]
                // unrec +0x07EB: call 0xae7bb5
                // unrec +0x07F0: push eax
                // unrec +0x07F7: call 0xae681e
                // unrec +0x07FC: jmp 0x1754460
                xFlinchBlend.Clear();
                if (bPlayArmsFlinch) {
                    if (pxArmsGroup == NULL) {
                        m_uRootArmsFlinchGroupHash = RecreateFlinchGroup(0xA4CDBC78, szROOTARMSFLINCHGROUPNAME, pxArmsGroup, 384u);
                    }
                    if (bArmsUseRandomDir) {
                        xFlinchBlend.m_fPrimaryDirWeight = 1.0f;
                        xFlinchBlend.m_uPrimaryDirFlinch = m_xOwnerActor.GetDeathOrFlinchAnim(Sniper2_ClientEntity_Actor::GetAnyBoneIDFromBodyPart(SNIPER2_BODY_PART_LEFT_ARM), xRandomDir, false, false, false, false);
                    } else {
                        m_xOwnerActor.GetFlinchBlend(Sniper2_ClientEntity_Actor::GetAnyBoneIDFromBodyPart(SNIPER2_BODY_PART_LEFT_ARM), xImpactDirection, xFlinchBlend);
                    }
                    xFlinchBlend.m_fPrimaryDirWeight = xFlinchBlend.m_fPrimaryDirWeight * fWeight;
                    xFlinchBlend.m_fSecondaryDirWeight = xFlinchBlend.m_fSecondaryDirWeight * fWeight;
                    if (bRehit) {
                        if (!m_xOwnerActor.IsAIActor()) {
                            xFlinchBlend.m_fPrimaryDirWeight = xFlinchBlend.m_fPrimaryDirWeight * dvs_fRehitWeight;
                            xFlinchBlend.m_fSecondaryDirWeight = xFlinchBlend.m_fSecondaryDirWeight * dvs_fRehitWeight;
                        }
                    }
                    if (xFlinchBlend.m_uPrimaryDirFlinch != 0u && pxArmsGroup != NULL) {
                        pxBlend = new Asura_AnimationBlend_Secondary(xFlinchBlend.m_fPrimaryDirWeight, 0.100000001f, 0.300000012f);
                        PlayAnimation(uFlags, 384u, xFlinchBlend.m_uPrimaryDirFlinch, pxBlend, pxArmsGroup, 0.0f);
                    }
                    if (xFlinchBlend.m_uSecondaryDirFlinch != 0u && pxArmsGroup != NULL) {
                        pxBlend = new Asura_AnimationBlend_Secondary(xFlinchBlend.m_fSecondaryDirWeight, 0.100000001f, 0.300000012f);
                        PlayAnimation(uFlags, 384u, xFlinchBlend.m_uSecondaryDirFlinch, pxBlend, pxArmsGroup, 0.0f);
                    }
                }
                xFlinchBlend.Clear();
                if (bPlayLegsFlinch) {
                    if (pxLegsGroup == NULL) {
                        m_uRootLegsFlinchGroupHash = RecreateFlinchGroup(0x71E5E92A, szROOTLEGSFLINCHGROUPNAME, pxLegsGroup, 512u);
                    }
                    xFlinchBlend.m_fPrimaryDirWeight = 1.0f;
                    if (bLegsUseRandomDir) {
                        xFlinchBlend.m_uPrimaryDirFlinch = m_xOwnerActor.GetDeathOrFlinchAnim(Sniper2_ClientEntity_Actor::GetAnyBoneIDFromBodyPart(SNIPER2_BODY_PART_LEFT_LEG), xRandomDir, false, false, false, false);
                    } else {
                        if (m_xOwnerActor.IsAIActor()) {
                            if (m_xOwnerActor.GetMovementSpeed() >= SNIPER2_MOVESPEED_MEDIUM) {
                                Asura_Vector_3 xBaseTargetMoveDir;
                                if (Asura_Network::IsServer()) {
                                    Asura_AVector3 xMovementDirection;
                                    m_xOwnerActor.GetMovementDirection(xMovementDirection);
                                    xBaseTargetMoveDir = xMovementDirection;
                                } else {
                                    Asura_Vector_3 xVel;
                                    // unrec +0x0C03: mov ecx, dword ptr [eax + 4]
                                    // unrec +0x0C06: mov edx, dword ptr [ecx + 8]
                                    // unrec +0x0C0F: lea ecx, [eax + edx + 4]
                                    // unrec +0x0C19: mov eax, dword ptr [edx + 4]
                                    // unrec +0x0C1C: mov edx, dword ptr [eax + 8]
                                    // unrec +0x0C25: mov edx, dword ptr [eax + edx + 4]
                                    // unrec +0x0C29: mov eax, dword ptr [edx + 0xc]
                                    // unrec +0x0C2C: call eax
                                    // unrec +0x0C47: mov eax, dword ptr [edx + 4]
                                    // unrec +0x0C4A: mov ecx, dword ptr [eax + 8]
                                    // unrec +0x0C53: mov eax, dword ptr [edx + 4]
                                    // unrec +0x0C56: mov edx, dword ptr [eax + 8]
                                    // unrec +0x0C5F: lea edx, [eax + edx + 4]
                                    // unrec +0x0C69: mov eax, dword ptr [eax + ecx + 4]
                                    // unrec +0x0C6F: mov ecx, edx
                                    // unrec +0x0C71: mov edx, dword ptr [eax + 8]
                                    // unrec +0x0C74: call edx
                                    // unrec +0x0C7D: mov dword ptr [ebp - 0x200], eax
                                    Asura_Vector_3 xDown(xOri.e12, xOri.e22, xOri.e32);
                                    // unrec +0x0CC7: push ecx
                                    // unrec +0x0CC8: fstp dword ptr [esp]
                                    // unrec +0x0CD8: call 0xaf94e1
                                    // unrec +0x0CDD: push eax
                                    // unrec +0x0CEB: call 0xb18f08
                                    // unrec +0x0CF0: push eax
                                    // unrec +0x0CF7: call 0xae681e
                                }
                                xFlinchBlend.m_uPrimaryDirFlinch = m_xOwnerActor.GetDeathOrFlinchAnimForMovement(Sniper2_ClientEntity_Actor::GetAnyBoneIDFromBodyPart(SNIPER2_BODY_PART_LEFT_LEG), xBaseTargetMoveDir, false, false, false, true);
                            } else {
                                xFlinchBlend.m_uPrimaryDirFlinch = m_xOwnerActor.GetDeathOrFlinchAnim(Sniper2_ClientEntity_Actor::GetAnyBoneIDFromBodyPart(SNIPER2_BODY_PART_LEFT_LEG), xImpactDirection, false, false, false, true);
                            }
                            if (xFlinchBlend.m_uPrimaryDirFlinch != 0u && pxLegsGroup != NULL && !bIsPlayingLegsFlinch) {
                                if (m_xOwnerActor.IsAIActor()) {
                                    if (m_xOwnerActor.GetMovementSpeed()) {
                                        uMovingAnimFlags = uFlags | 0x1000000 | 0x800000 | 0x400000;
                                        if (m_xOwnerActor.GetMovementSpeed() == SNIPER2_MOVESPEED_SLOW) {
                                        } else {
                                        }
                                        fBlendInTime = 0.300000012f;
                                        pxBlend = new Asura_AnimationBlend_Secondary(xFlinchBlend.m_fPrimaryDirWeight, fBlendInTime, 0.300000012f);
                                        PlayAnimation(uMovingAnimFlags, 512u, xFlinchBlend.m_uPrimaryDirFlinch, pxBlend, pxLegsGroup, 0.0f);
                                    } else {
                                        pxBlend = new Asura_AnimationBlend_Secondary(xFlinchBlend.m_fPrimaryDirWeight, 0.100000001f, 0.300000012f);
                                        PlayAnimation(uFlags, 512u, xFlinchBlend.m_uPrimaryDirFlinch, pxBlend, pxLegsGroup, 0.0f);
                                    }
                                    xFlinchBlend.Clear();
                                    if (bPlayTorsoFlinch) {
                                        if (pxTorsoGroup == NULL) {
                                            m_uRootTorsoFlinchGroupHash = RecreateFlinchGroup(0x3D31A69C, szROOTTORSOFLINCHGROUPNAME, pxTorsoGroup, 384u);
                                        }
                                        if (bTorsoUseRandomDir) {
                                            xFlinchBlend.m_fPrimaryDirWeight = 1.0f;
                                            xFlinchBlend.m_uPrimaryDirFlinch = m_xOwnerActor.GetDeathOrFlinchAnim(Sniper2_ClientEntity_Actor::GetAnyBoneIDFromBodyPart(SNIPER2_BODY_PART_CHEST), xRandomDir, false, false, false, false);
                                        } else {
                                            Asura_Vector_3 xRealDir(xImpactDirection);
                                            if (Sniper2_ClientEntity_Actor::GetBodyPartFromBoneID(iBoneHit) != SNIPER2_BODY_PART_CROTCH) {
                                                if (Sniper2_ClientEntity_Actor::GetBodyPartFromBoneID(iBoneHit) != SNIPER2_BODY_PART_BUTT) {
                                                    if (Sniper2_ClientEntity_Actor::GetBodyPartFromBoneID(iBoneHit) == SNIPER2_BODY_PART_ABDOMEN) {
                                                        xRealDir = xImpactDirection.operator-();
                                                    }
                                                    m_xOwnerActor.GetFlinchBlend(Sniper2_ClientEntity_Actor::GetAnyBoneIDFromBodyPart(SNIPER2_BODY_PART_CHEST), xRealDir, xFlinchBlend);
                                                    xFlinchBlend.m_fPrimaryDirWeight = xFlinchBlend.m_fPrimaryDirWeight * fWeight;
                                                    xFlinchBlend.m_fSecondaryDirWeight = xFlinchBlend.m_fSecondaryDirWeight * fWeight;
                                                    if (bRehit) {
                                                        if (!m_xOwnerActor.IsAIActor()) {
                                                            xFlinchBlend.m_fPrimaryDirWeight = xFlinchBlend.m_fPrimaryDirWeight * dvs_fRehitWeight;
                                                            xFlinchBlend.m_fSecondaryDirWeight = xFlinchBlend.m_fSecondaryDirWeight * dvs_fRehitWeight;
                                                        }
                                                    }
                                                    if (xFlinchBlend.m_uPrimaryDirFlinch != 0u && pxTorsoGroup != NULL) {
                                                        pxBlend = new Asura_AnimationBlend_Secondary(xFlinchBlend.m_fPrimaryDirWeight, 0.100000001f, 0.300000012f);
                                                        PlayAnimation(uFlags, 384u, xFlinchBlend.m_uPrimaryDirFlinch, pxBlend, pxTorsoGroup, 0.0f);
                                                    }
                                                    if (xFlinchBlend.m_uSecondaryDirFlinch != 0u && pxTorsoGroup != NULL) {
                                                        pxBlend = new Asura_AnimationBlend_Secondary(xFlinchBlend.m_fSecondaryDirWeight, 0.100000001f, 0.300000012f);
                                                        PlayAnimation(uFlags, 384u, xFlinchBlend.m_uSecondaryDirFlinch, pxBlend, pxTorsoGroup, 0.0f);
                                                    }
                                                    xFlinchBlend.Clear();
                                                    if (bPlayHeadFlinch) {
                                                        if (pxTorsoGroup == NULL) {
                                                            m_uRootTorsoFlinchGroupHash = RecreateFlinchGroup(0x3D31A69C, szROOTTORSOFLINCHGROUPNAME, pxTorsoGroup, 384u);
                                                        }
                                                        if (bHeadUseRandomDir) {
                                                            xFlinchBlend.m_fPrimaryDirWeight = 1.0f;
                                                            xFlinchBlend.m_uPrimaryDirFlinch = m_xOwnerActor.GetDeathOrFlinchAnim(Sniper2_ClientEntity_Actor::GetAnyBoneIDFromBodyPart(SNIPER2_BODY_PART_HEAD), xRandomDir, false, false, false, false);
                                                        } else {
                                                            m_xOwnerActor.GetFlinchBlend(Sniper2_ClientEntity_Actor::GetAnyBoneIDFromBodyPart(SNIPER2_BODY_PART_HEAD), xImpactDirection, xFlinchBlend);
                                                        }
                                                        xFlinchBlend.m_fPrimaryDirWeight = xFlinchBlend.m_fPrimaryDirWeight * fWeight;
                                                        xFlinchBlend.m_fSecondaryDirWeight = xFlinchBlend.m_fSecondaryDirWeight * fWeight;
                                                        if (bRehit) {
                                                            if (!m_xOwnerActor.IsAIActor()) {
                                                                xFlinchBlend.m_fPrimaryDirWeight = xFlinchBlend.m_fPrimaryDirWeight * dvs_fRehitWeight;
                                                                xFlinchBlend.m_fSecondaryDirWeight = xFlinchBlend.m_fSecondaryDirWeight * dvs_fRehitWeight;
                                                            }
                                                        }
                                                        if (xFlinchBlend.m_uPrimaryDirFlinch != 0u && pxTorsoGroup != NULL) {
                                                            pxBlend = new Asura_AnimationBlend_Secondary(xFlinchBlend.m_fPrimaryDirWeight, 0.100000001f, 0.300000012f);
                                                            PlayAnimation(uFlags, 384u, xFlinchBlend.m_uPrimaryDirFlinch, pxBlend, pxTorsoGroup, 0.0f);
                                                        }
                                                        if (xFlinchBlend.m_uSecondaryDirFlinch != 0u && pxTorsoGroup != NULL) {
                                                            pxBlend = new Asura_AnimationBlend_Secondary(xFlinchBlend.m_fSecondaryDirWeight, 0.100000001f, 0.300000012f);
                                                            PlayAnimation(uFlags, 384u, xFlinchBlend.m_uSecondaryDirFlinch, pxBlend, pxTorsoGroup, 0.0f);
                                                        }
                                                    }
                                                    uFaceAnimHash = m_xOwnerActor.GetDeathOrFlinchFacialAnim(bDeathReplacement);
                                                    uFlags = 0x80005;
                                                    pxFacialAnimBlend = NULL;
                                                    if (!bDeathReplacement) {
                                                        uFlags = uFlags | 2;
                                                        pxFacialAnimBlend = new Asura_AnimationBlend_AnimatedTween(0.100000001f, 0.100000001f, false);
                                                        m_uNumHits = m_uNumHits + 1;
                                                        m_fSpeedRestrictionTimer = m_fRestrictionDuration;
                                                    } else {
                                                        pxFacialAnimBlend = new Asura_AnimationBlend_AnimatedTween(0.100000001f, false);
                                                        uFlags = uFlags | 8;
                                                        uFlags = uFlags | 0x10000;
                                                    }
                                                    if (pxFacialAnimBlend != NULL && uFaceAnimHash != 0u) {
                                                        if (m_uFacialFlinchACHash != 0u) {
                                                            pxAACA = GetAnimation()->GetControllerAnimationFromHash(m_uFacialFlinchACHash);
                                                            if (pxAACA != NULL) {
                                                                pxAACA->Stop();
                                                            }
                                                        }
                                                        pxFacialAnimBlend->SetPlayOnStateIn(true);
                                                        pxFacialAnimBlend->SetDeltasUseBlends(true);
                                                        m_uFacialFlinchACHash = PlayAnimation(uFlags, 384u, uFaceAnimHash, pxFacialAnimBlend, NULL, 0.0f);
                                                    } else {
                                                        if (pxFacialAnimBlend != NULL) {
                                                            if (pxFacialAnimBlend != NULL) {
                                                            } else {
                                                            }
                                                        }
                                                    }
                                                    if (m_xOwnerActor.IsAIActor()) {
                                                        if (m_xOwnerActor.GetInventorySystem()) {
                                                            if (m_xOwnerActor.GetInventorySystem()->IsMaster() && !bDeathReplacement) {
                                                                pxInventory = m_xOwnerActor.GetInventorySystem();
                                                                if (pxInventory != NULL) {
                                                                    pxGroup = pxInventory->GetGroup(0xD0CDC21C);
                                                                    if (pxGroup != NULL) {
                                                                        pxCurrentWeapon = pxGroup->GetCurrentInventoryItem();
                                                                        if (pxCurrentWeapon != NULL) {
                                                                            if (pxCurrentWeapon->IsUsing(false)) {
                                                                                pxCurrentWeapon->RequestEndUsage(false, 0u);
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
} // pdbx: the closing brace's line entry is line 2839
// pdbx: overlap: the first line entry of Sniper2_Vertebrate_AnimationHandler::AddHandsPose is line 2842, but line 2915 is the first free one
// match: 0x01755DC0
// Sniper2_Vertebrate_AnimationHandler::AddHandsPose
void Sniper2_Vertebrate_AnimationHandler::AddHandsPose(unsigned int uRightHandPoseAnimHash, unsigned int uLeftHandPoseAnimHash, bool bInstant)
{
    unsigned int uFlags;
    Asura_AnimationBlend *pxBlend;
    uFlags = 0x8000D;
    uFlags = uFlags | 0x10000;
    if (uRightHandPoseAnimHash != 0u) {
        pxBlend = NULL;
        if (bInstant) {
            pxBlend = new Asura_AnimationBlend(1.0f);
        } else {
            pxBlend = new Asura_AnimationBlend_AnimatedTween(0.100000001f, false);
        }
        PlayAnimation(uFlags, 256u, uRightHandPoseAnimHash, pxBlend, NULL, 0.0f);
    }
    if (uLeftHandPoseAnimHash != 0u) {
        pxBlend = NULL;
        if (bInstant) {
            pxBlend = new Asura_AnimationBlend(1.0f);
        } else {
            pxBlend = new Asura_AnimationBlend_AnimatedTween(0.100000001f, false);
        }
        PlayAnimation(uFlags, 256u, uLeftHandPoseAnimHash, pxBlend, NULL, 0.0f);
    }
} // pdbx: the closing brace's line entry is line 2873
// pdbx: overlap: the first line entry of Sniper2_Vertebrate_AnimationHandler::GetCurrentStateDescription is line 2876, but line 2943 is the first free one
// match: 0x01756070
// Sniper2_Vertebrate_AnimationHandler::GetCurrentStateDescription
void Sniper2_Vertebrate_AnimationHandler::GetCurrentStateDescription(char *szStateDesc)
{
    Sniper2_Actor_AnimStateData::GetStateDescription(szStateDesc, 64u, m_eAimingState, m_eMovementState, m_xOwnerActor.GetMovementSpeed());
} // pdbx: the closing brace's line entry is line 2878
// pdbx: overlap: the first line entry of Sniper2_Vertebrate_AnimationHandler::OnWeaponTweening is line 2883, but line 2950 is the first free one
// match: 0x01756110
// Sniper2_Vertebrate_AnimationHandler::OnWeaponTweening
bool Sniper2_Vertebrate_AnimationHandler::OnWeaponTweening(const unsigned int uAnimHash, const unsigned int uDeltaAnimHash, const bool bInstant, float fStartTimer)
{
    // pdbx: partial lift (7 of 58 instructions unrecognised)
    unsigned int uJunkHash;
    unsigned int uAnimFlags;
    if (m_pxAnimation != NULL) {
        // unrec +0x003E: mov eax, dword ptr [edx + 4]
        // unrec +0x0041: mov ecx, dword ptr [eax + 8]
        // unrec +0x004A: lea ecx, [edx + ecx + 4]
        // unrec +0x004E: call 0xb040d5
        // unrec +0x0053: movzx eax, al
        // unrec +0x0056: test eax, eax
        // unrec +0x0058: jne 0x1756178
        if (m_bHasRecreatedState) {
            return false;
        }
        m_uCurrentExtendWeaponAnimHashID = 0u;
        m_uCurrentRetractWeaponAnimHashID = 0u;
        if (!bInstant && uAnimHash != 0u) {
            uAnimFlags = 13u;
            uJunkHash = 0u;
            m_uCurrentExtendWeaponAnimHashID = PlayWeaponAnimation(uAnimHash, uDeltaAnimHash, dbg_fWeaponSwitchAnimsTweenDuration, dbg_fWeaponSwitchAnimsTweenDuration, false, false, false, true, uJunkHash, uAnimFlags, fStartTimer);
        }
    }
    return true;
} // pdbx: the closing brace's line entry is line 2904
// pdbx: overlap: the first line entry of Sniper2_Vertebrate_AnimationHandler::OnWeaponExtending is line 2907, but line 2979 is the first free one
// match: 0x01756280
// Sniper2_Vertebrate_AnimationHandler::OnWeaponExtending
bool Sniper2_Vertebrate_AnimationHandler::OnWeaponExtending(const unsigned int uAnimHash, const unsigned int uDeltaAnimHash, const bool bCalculateMovement)
{
    // pdbx: partial lift (14 of 114 instructions unrecognised)
    unsigned int uJunkHash;
    unsigned int uAnimFlags;
    const float fTweenTime;
    Asura_AnimationBlend *pxBlend;
    if (m_pxAnimation != NULL) {
        // unrec +0x003E: mov eax, dword ptr [edx + 4]
        // unrec +0x0041: mov ecx, dword ptr [eax + 8]
        // unrec +0x004A: lea ecx, [edx + ecx + 4]
        // unrec +0x004E: call 0xb040d5
        // unrec +0x0053: movzx eax, al
        // unrec +0x0056: test eax, eax
        // unrec +0x0058: jne 0x17562e8
        if (m_bHasRecreatedState) {
            return false;
        }
        m_uCurrentExtendWeaponAnimHashID = 0u;
        m_uCurrentRetractWeaponAnimHashID = 0u;
        if (uAnimHash != 0u) {
            uAnimFlags = 0x80007;
            uJunkHash = 0u;
            fTweenTime = dbg_fWeaponSwitchAnimsTweenDuration;
            // unrec +0x00BA: mov eax, dword ptr [edx + 4]
            // unrec +0x00BD: mov ecx, dword ptr [eax + 8]
            // unrec +0x00C6: lea ecx, [edx + ecx + 4]
            // unrec +0x00CA: call 0xaf3f28
            // unrec +0x00CF: test eax, eax
            // unrec +0x00D1: je 0x17563e8
            pxBlend = new Sniper2_AnimationBlend_TweenInUseGroup(fTweenTime, 0.200000003f, false, false, false, false);
            m_uCurrentExtendWeaponAnimHashID = PlayAnimation(uAnimFlags, 384u, uAnimHash, pxBlend, NULL, 0.0f);
            // unrec +0x0166: jmp 0x1756422
            m_uCurrentExtendWeaponAnimHashID = PlayWeaponAnimation(uAnimHash, uDeltaAnimHash, fTweenTime, fTweenTime, false, false, false, true, uJunkHash, uAnimFlags, 0.0f);
            return true;
        }
    }
    return false;
} // pdbx: the closing brace's line entry is line 2938
// pdbx: overlap: the first line entry of Sniper2_Vertebrate_AnimationHandler::OnWeaponRetracting is line 2941, but line 3021 is the first free one
// match: 0x017564F0
// Sniper2_Vertebrate_AnimationHandler::OnWeaponRetracting
bool Sniper2_Vertebrate_AnimationHandler::OnWeaponRetracting(const unsigned int uAnimHash, const unsigned int uDeltaAnimHash, const bool bCalculateMovement)
{
    // pdbx: partial lift (14 of 114 instructions unrecognised)
    unsigned int uJunkHash;
    unsigned int uAnimFlags;
    const float fTweenTime;
    Asura_AnimationBlend *pxBlend;
    if (m_pxAnimation != NULL) {
        // unrec +0x003E: mov eax, dword ptr [edx + 4]
        // unrec +0x0041: mov ecx, dword ptr [eax + 8]
        // unrec +0x004A: lea ecx, [edx + ecx + 4]
        // unrec +0x004E: call 0xb040d5
        // unrec +0x0053: movzx eax, al
        // unrec +0x0056: test eax, eax
        // unrec +0x0058: jne 0x1756558
        if (m_bHasRecreatedState) {
            return false;
        }
        m_uCurrentExtendWeaponAnimHashID = 0u;
        m_uCurrentRetractWeaponAnimHashID = 0u;
        if (uAnimHash != 0u) {
            uAnimFlags = 0x80007;
            uJunkHash = 0u;
            fTweenTime = dbg_fWeaponSwitchAnimsTweenDuration;
            // unrec +0x00BA: mov eax, dword ptr [edx + 4]
            // unrec +0x00BD: mov ecx, dword ptr [eax + 8]
            // unrec +0x00C6: lea ecx, [edx + ecx + 4]
            // unrec +0x00CA: call 0xaf3f28
            // unrec +0x00CF: test eax, eax
            // unrec +0x00D1: je 0x1756658
            pxBlend = new Sniper2_AnimationBlend_TweenInUseGroup(fTweenTime, 0.200000003f, false, false, true, false);
            m_uCurrentRetractWeaponAnimHashID = PlayAnimation(uAnimFlags, 384u, uAnimHash, pxBlend, NULL, 0.0f);
            // unrec +0x0166: jmp 0x1756692
            m_uCurrentRetractWeaponAnimHashID = PlayWeaponAnimation(uAnimHash, uDeltaAnimHash, fTweenTime, fTweenTime, false, false, false, true, uJunkHash, uAnimFlags, 0.0f);
            return true;
        }
    }
    return false;
} // pdbx: the closing brace's line entry is line 2973
// pdbx: overlap: the first line entry of Sniper2_Vertebrate_AnimationHandler::PlayThrowAnimation is line 2982, but line 3063 is the first free one
// match: 0x01756760
// Sniper2_Vertebrate_AnimationHandler::PlayThrowAnimation
unsigned int Sniper2_Vertebrate_AnimationHandler::PlayThrowAnimation(const unsigned int uAnimHash, const unsigned int uDeltaAnimHash, const float fTweenInTime, const float fTweenOutTime, unsigned int &uDeltaAnimControllerHash, unsigned int uFlags)
{
    Asura_AnimationController_Group *pxThrowGroup;
    Asura_AnimationController_Animation *pxAACA;
    unsigned int uGroupFlags;
    unsigned int uNullID;
    Sniper2_AnimationBlend_TweenInUseGroup *pxGroupBlend;
    unsigned int uNullFlags;
    Asura_AnimationBlend *pxNullBlend;
    const unsigned int uAACAHash;
    Asura_AnimationBlend_Tween *pxBlend;
    Asura_AnimationBlend_Tween *pxBlend2;
    if (m_pxAnimation != NULL) {
        if (m_uThrowGroupHash != 0u) {
        } else {
        }
        pxThrowGroup = NULL;
        if (pxThrowGroup == NULL) {
            pxGroupBlend = new Sniper2_AnimationBlend_TweenInUseGroup(0.0f, 0.0f, false, false, false, false);
            uGroupFlags = 0x40003;
            pxThrowGroup = m_pxAnimation->CreateControllerGroup(0x64F65CC3, uGroupFlags, 12800u, pxGroupBlend, NULL);
            if (pxThrowGroup != NULL) {
                m_uThrowGroupHash = pxThrowGroup->GetControllerHash();
                pxThrowGroup->SetName(szTHROWING_GROUPNAME);
            }
            pxNullBlend = new Asura_AnimationBlend(1.0f, false);
            uNullFlags = 13u;
            pxNullBlend->SetDeltasUseBlends(true);
            uNullID = PlayAnimation(uNullFlags, 24576u, Sniper2_Actor_AnimationHandler::s_uNullDelta, pxNullBlend, pxThrowGroup, 0.0f);
            pxAACA = m_pxAnimation->GetControllerAnimationFromHash(uNullID);
            if (pxAACA != NULL) {
                pxAACA->Stop();
            }
        }
        if (pxThrowGroup != NULL) {
            pxBlend = new Asura_AnimationBlend_AnimatedTween(fTweenInTime, fTweenOutTime, false);
            uAACAHash = PlayAnimation(uFlags, 12800u, uAnimHash, pxBlend, pxThrowGroup, 0.0f);
            if (uDeltaAnimHash != 0u) {
                pxBlend2 = new Asura_AnimationBlend_Secondary(1.0f, fTweenInTime, fTweenOutTime);
                pxBlend2->SetDeltasUseBlends(true);
                uDeltaAnimControllerHash = PlayAnimation(uFlags | 0x80000, 12800u, uDeltaAnimHash, pxBlend2, pxThrowGroup, 0.0f);
            } else {
                uDeltaAnimControllerHash = 0u;
            }
            return uAACAHash;
        }
    }
    return 0u;
} // pdbx: the closing brace's line entry is line 3038
// pdbx: overlap: the first line entry of Sniper2_Vertebrate_AnimationHandler::FinishCurrentWeaponAction is line 3041, but line 3115 is the first free one
// match: 0x01756B60
// Sniper2_Vertebrate_AnimationHandler::FinishCurrentWeaponAction
void Sniper2_Vertebrate_AnimationHandler::FinishCurrentWeaponAction()
{
    // pdbx: partial lift (3 of 52 instructions unrecognised)
    Asura_AnimationController_Animation *pxAnim;
    Asura_AnimationController_Group *pxWeaponGroup;
    Sniper2_AnimationBlend_TweenInUseGroup *pxGroupTween;
    pxWeaponGroup = m_pxAnimation->GetControllerGroupFromHash(m_uWeaponActionGroupHash);
    if (pxWeaponGroup != NULL) {
    } else {
    }
    pxAnim = NULL;
    while (pxAnim != NULL) {
        pxAnim->Stop();
        if (pxAnim->GetBlendToNextController()) {
            pxAnim = pxAnim->GetBlendToNextController()->GetNextController();
        } else {
            pxAnim = NULL;
        }
    }
    if (pxWeaponGroup != NULL) {
    } else {
    }
    pxGroupTween = NULL;
    if (pxGroupTween != NULL) {
        // unrec +0x00D9: push ecx
        // unrec +0x00DA: fstp dword ptr [esp]
        // unrec +0x00E0: call 0xb111c7
    }
} // pdbx: the closing brace's line entry is line 3065
// pdbx: overlap: the first line entry of Sniper2_Vertebrate_AnimationHandler::PlayWeaponAnimation is line 3077, but line 3147 is the first free one
// match: 0x01756CA0
// Sniper2_Vertebrate_AnimationHandler::PlayWeaponAnimation
unsigned int Sniper2_Vertebrate_AnimationHandler::PlayWeaponAnimation(const unsigned int uAnimHash, const unsigned int uDeltaAnimHash, const float fTweenInTime, const float fTweenOutTime, bool bUseFiringGroup, bool bUseNewGroup, bool bAnimatedTweenIn, bool bAnimatedTweenOut, unsigned int &uDeltaAnimControllerHash, unsigned int uFlags, float fStartTimer)
{
    // pdbx: partial lift (1 of 480 instructions unrecognised)
    unsigned int uGroup;
    Asura_AnimationController_Group *pxWeaponGroup;
    float fTweenIn;
    unsigned int uGroupFlags;
    Asura_AnimationController_Group *pxGroup;
    Sniper2_AnimationBlend_TweenInUseGroup *pxGroupBlend;
    Asura_AnimationController_Group *pxParentGroup;
    static unsigned char ucIgnore;
    const unsigned int uAACAHash;
    unsigned int uPriority;
    Asura_AnimationBlend_Tween *pxBlend;
    Sniper2_AnimationBlend_TweenInUseGroup *pxGroupTween;
    Asura_AnimationController_Animation *pxAACA;
    Asura_AnimationBlend_Tween *pxBlend2;
    if (m_pxAnimation != NULL) {
        uGroup = 0u;
        if (bUseFiringGroup) {
            uGroup = m_uRootFiringGroupHash;
        } else {
            if (m_uWeaponActionGroupHash != 0u) {
            } else {
            }
            pxWeaponGroup = NULL;
            if (pxWeaponGroup != NULL && fStartTimer <= 0.0f && !bUseNewGroup) {
                if (m_uWeaponActionGroupWeaponHash != m_uCurrentWeapon) {
                    pxParentGroup = m_pxAnimation->GetControllerGroupFromHash(m_uRootWeaponGroupHash);
                    if (fStartTimer > 0.0f) {
                    } else {
                    }
                    fTweenIn = fTweenInTime;
                    pxGroupBlend = new Sniper2_AnimationBlend_TweenInUseGroup(fTweenIn, fTweenOutTime, false, bAnimatedTweenIn, bAnimatedTweenOut, false);
                    if (!bAnimatedTweenIn) {
                        pxGroupBlend->SetPlayOnStateIn(true);
                    }
                    uGroupFlags = 3u;
                    if (pxWeaponGroup != NULL) {
                        uGroupFlags = uGroupFlags | 4;
                    }
                    pxGroup = m_pxAnimation->CreateControllerGroup(0xF6573BBE, uGroupFlags, 0x10000, pxGroupBlend, pxParentGroup);
                    if (pxGroup != NULL) {
                        m_uWeaponActionGroupHash = pxGroup->GetControllerHash();
                        m_uWeaponActionGroupWeaponHash = m_uCurrentWeapon;
                        pxGroup->SetName(szWEAPON_ACTIONS_GROUPNAME);
                    }
                }
                uGroup = m_uWeaponActionGroupHash;
                pxWeaponGroup = m_pxAnimation->GetControllerGroupFromHash(uGroup);
                ASURA_ASSERT(pxWeaponGroup, "Unable to get weapon group");
                if (pxWeaponGroup != NULL) {
                    pxBlend = NULL;
                    if (bAnimatedTweenIn && bAnimatedTweenOut) {
                        pxBlend = new Asura_AnimationBlend_AnimatedTween(fTweenInTime, fTweenOutTime, false);
                    } else {
                        if (!bAnimatedTweenIn) {
                            if (bAnimatedTweenOut) {
                                pxBlend = new Sniper2_AnimationBlend_TweenInUseGroup(fTweenInTime, fTweenOutTime, false, bAnimatedTweenIn, bAnimatedTweenOut, false);
                            } else {
                                pxBlend = new Asura_AnimationBlend_Tween(fTweenInTime, fTweenOutTime, false);
                            }
                            pxBlend->SetDeltasUseBlends(true);
                            if (!bAnimatedTweenIn) {
                                pxBlend->SetPlayOnStateIn(true);
                            }
                            pxGroupTween = pxWeaponGroup->GetBlendToPreviousController();
                            if (pxGroupTween != NULL) {
                                pxGroupTween->SetUseAnimatedTweenIn(bAnimatedTweenIn);
                                pxGroupTween->SetUseAnimatedTweenOut(bAnimatedTweenOut);
                                pxGroupTween->ChangeTweenDuration(fTweenInTime, fTweenOutTime);
                                pxGroupTween->SetPlayOnStateIn(bAnimatedTweenIn == bAnimatedTweenIn);
                            }
                            uPriority = 0x10000;
                            uAACAHash = PlayAnimation(uFlags, uPriority, uAnimHash, pxBlend, pxWeaponGroup, 0.0f);
                            if (!bAnimatedTweenIn && uAACAHash != 0u) {
                                pxAACA = m_pxAnimation->GetControllerAnimationFromHash(uAACAHash);
                                if (pxAACA != NULL) {
                                    if (fStartTimer > 0.0f) {
                                        pxAACA->SetParametricTimer(fStartTimer, true);
                                    }
                                    pxAACA->Pause();
                                }
                            }
                            if (uDeltaAnimHash != 0u) {
                                pxBlend2 = NULL;
                                if (bAnimatedTweenIn && bAnimatedTweenOut) {
                                    pxBlend2 = new Asura_AnimationBlend_AnimatedTween(fTweenInTime, fTweenOutTime, false);
                                } else {
                                    if (!bAnimatedTweenIn) {
                                        if (bAnimatedTweenOut) {
                                            pxBlend2 = new Sniper2_AnimationBlend_TweenInUseGroup(fTweenInTime, fTweenOutTime, false, bAnimatedTweenIn, bAnimatedTweenOut, false);
                                        } else {
                                            pxBlend2 = new Asura_AnimationBlend_Tween(fTweenInTime, fTweenOutTime, false);
                                        }
                                        pxBlend2->SetDeltasUseBlends(true);
                                        if (!bAnimatedTweenIn) {
                                            pxBlend2->SetPlayOnStateIn(true);
                                        }
                                        uDeltaAnimControllerHash = PlayAnimation(uFlags | 0x80000, uPriority, uDeltaAnimHash, pxBlend2, pxWeaponGroup, 0.0f);
                                        if (!bAnimatedTweenIn) {
                                            pxAACA = m_pxAnimation->GetControllerAnimationFromHash(uDeltaAnimControllerHash);
                                            if (pxAACA != NULL) {
                                                if (fStartTimer > 0.0f) {
                                                    pxAACA->SetParametricTimer(fStartTimer, true);
                                                }
                                                pxAACA->Pause();
                                            }
                                        }
                                        // unrec +0x06CE: jmp 0x1757379
                                        uDeltaAnimControllerHash = 0u;
                                        return uAACAHash;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return 0u;
} // pdbx: the closing brace's line entry is line 3234
// pdbx: overlap: the first line entry of Sniper2_Vertebrate_AnimationHandler::StopWeaponAnimation is line 3237, but line 3273 is the first free one
// match: 0x01757600
// Sniper2_Vertebrate_AnimationHandler::StopWeaponAnimation
void Sniper2_Vertebrate_AnimationHandler::StopWeaponAnimation(const unsigned int uAnimControllerHash, const bool bInstant)
{
    // pdbx: partial lift (2 of 46 instructions unrecognised)
    Asura_AnimationController_Animation *pxAACA;
    unsigned int uControllerFlags;
    if (uAnimControllerHash != 0u && m_pxAnimation != NULL) {
        pxAACA = m_pxAnimation->GetControllerAnimationFromHash(uAnimControllerHash);
        if (pxAACA != NULL) {
            uControllerFlags = pxAACA->GetControllerFlags();
            uControllerFlags = uControllerFlags & 0xFFFEFFFF;
            if (bInstant) {
                if (m_xOwnerActor.IsSwappingWeapon()) {
                    // unrec +0x0084: jne 0x1757697
                    // unrec +0x008C: jne 0x1757697
                }
                uControllerFlags = uControllerFlags | 2;
                pxAACA->SetControllerFlags(uControllerFlags);
                if (bInstant) {
                    pxAACA->Stop();
                }
            }
        }
    }
} // pdbx: the closing brace's line entry is line 3268
// pdbx: overlap: the first line entry of Sniper2_Vertebrate_AnimationHandler::IsWeaponAnimationPlaying is line 3271, but line 3300 is the first free one
// match: 0x01757700
// Sniper2_Vertebrate_AnimationHandler::IsWeaponAnimationPlaying
bool Sniper2_Vertebrate_AnimationHandler::IsWeaponAnimationPlaying(const unsigned int uAnimControllerHash) const
{
    Asura_AnimationController_Animation *pxAACA;
    if (m_pxAnimation != NULL) {
    } else {
    }
    pxAACA = NULL;
    if (pxAACA != NULL) {
        return pxAACA->IsFinished() == 0;
    }
    return false;
} // pdbx: the closing brace's line entry is line 3281
// pdbx: overlap: the first line entry of Sniper2_Vertebrate_AnimationHandler::GetFootStepFlags is line 3284, but line 3315 is the first free one
// match: 0x017577C0
// Sniper2_Vertebrate_AnimationHandler::GetFootStepFlags
unsigned int Sniper2_Vertebrate_AnimationHandler::GetFootStepFlags() const
{
    const Asura_AnimationController_Animation *pxAACA;
    pxAACA = m_pxAnimation->GetControllerAnimationFromHash(m_uFootstepsAACAHash);
    if (pxAACA != NULL) {
        return pxAACA->GetFlagsForLastFrame();
    }
    return 0u;
} // pdbx: the closing brace's line entry is line 3295
// pdbx: overlap: the first line entry of Sniper2_Vertebrate_AnimationHandler::UpdateAnimBlends is line 3298, but line 3327 is the first free one
// match: 0x01757850
// Sniper2_Vertebrate_AnimationHandler::UpdateAnimBlends
void Sniper2_Vertebrate_AnimationHandler::UpdateAnimBlends(const bool bLoop, const float fOSMoveDirAngle, const bool bNewStateSync)
{
    // pdbx: partial lift (112 of 955 instructions unrecognised)
    float fFastDuration;
    Asura_AnimationController_Group *pxSlowSpeedAACG;
    float fSlowDuration;
    Asura_AnimationController_Animation *pxSlowWeaponAACA;
    unsigned int uBestDir;
    unsigned int uBestSpeed;
    float fDuration;
    Asura_AnimationBlend *pxBlend;
    unsigned int uSpeedItr;
    const Sniper2_Actor_AnimStateData *pxSpeedData;
    unsigned int uNumInRegions;
    int iLastRegionIndex;
    int aiInRegion[2];
    int iRegionOverride;
    int iCurrentRegionIndex;
    bool bInTweenRegion[2];
    unsigned int uNextRegionIndex;
    int aiInRegionACWAnimIndex[2];
    bool bTweenNow;
    float fTweenTime;
    float afInRegionParametric[2];
    bool bTweenFlagPresent;
    unsigned int uRegionIndexItr;
    unsigned int uRegionItr;
    const Sniper2_Actor_AnimStateData_Directional_Region *pxRegion;
    unsigned int uAnimItr;
    float fParametric;
    static unsigned char ucIgnore;
    const bool bSetupOK;
    const Sniper2_Actor_AnimStateData *pxAnimDataCW;
    const Sniper2_Actor_AnimStateData *pxAnimDataACW;
    Asura_AnimationController_Animation *pxAACA;
    unsigned int uDirItr;
    Asura_Hierarchy_Anim *pxSlowHA;
    const Asura_AnimationController_Animation *pxSlowCWAACA;
    const Asura_AnimationController_Animation *pxSlowACWAACA;
    const Asura_Hierarchy_Anim *pxSlowCWAnim;
    const Asura_Hierarchy_Anim *pxSlowACWAnim;
    float fSlowACWDuration;
    float fSlowCWDuration;
    Asura_Hierarchy_Anim *pxFastHA;
    const Asura_AnimationController_Animation *pxFastACWAACA;
    const Asura_Hierarchy_Anim *pxFastCWAnim;
    const Asura_AnimationController_Animation *pxFastCWAACA;
    const Asura_Hierarchy_Anim *pxFastACWAnim;
    float fFastACWDuration;
    float fFastCWDuration;
    if (m_pxAnimation == NULL) {
        return;
    }
    pxSlowSpeedAACG = m_pxAnimation->GetControllerGroupFromHash(m_auSpeedAACGHash[0]);
    if (pxSlowSpeedAACG != NULL) {
        pxBlend = pxSlowSpeedAACG->GetBlendToNextController();
        if (pxBlend != NULL) {
            pxBlend->SetWeight(m_fCurrentBlendSpeed);
        }
    }
    pxSlowWeaponAACA = m_pxAnimation->GetControllerAnimationFromHash(m_auWeaponAACAHash[0]);
    if (pxSlowWeaponAACA != NULL) {
        pxBlend = pxSlowWeaponAACA->GetBlendToNextController();
        if (pxBlend != NULL) {
            pxBlend->SetWeight(m_fCurrentBlendSpeed);
        }
    }
    uBestSpeed = m_fCurrentBlendSpeed > 0.5f;
    uBestDir = 0u;
    uSpeedItr = 0u;
    for (; uSpeedItr < 2u; uSpeedItr = uSpeedItr + 1) {
        if (uSpeedItr == 0u) {
        } else {
        }
        pxSpeedData = m_pxCurrentFastAnimData;
        if (pxSpeedData != NULL) {
            if (pxSpeedData->GetNumBlendRegions() > 0) {
                uNumInRegions = 0u;
                iCurrentRegionIndex = -1;
                iLastRegionIndex = -1;
                uRegionIndexItr = 0u;
                for (; uRegionIndexItr < 2u; uRegionIndexItr = uRegionIndexItr + 1) {
                    // unrec +0x01A8: mov dword ptr [ebp + eax*4 - 0x9c], 0xffffffff
                    // unrec +0x01B9: mov dword ptr [ebp + eax*4 - 0xac], 0xffffffff
                    // unrec +0x01D2: movss dword ptr [ebp + eax*4 - 0xbc], xmm0
                    // unrec +0x01E1: mov byte ptr [ebp + eax - 0xc8], 0
                }
                uRegionItr = 0u;
                for (; uRegionItr < pxSpeedData->GetNumBlendRegions() && uNumInRegions < 2u; uRegionItr = uRegionItr + 1) {
                    pxRegion = pxSpeedData->GetBlendRegion(uRegionItr);
                    if (pxRegion != NULL) {
                        if (pxRegion->GetNumAnims() > 1u) {
                            // unrec +0x0292: push ecx
                            // unrec +0x0293: fstp dword ptr [esp]
                            // unrec +0x02A3: push ecx
                            // unrec +0x02A4: fstp dword ptr [esp]
                            // unrec +0x02AE: call 0xaeedca
                            // unrec +0x02B6: movzx eax, al
                            // unrec +0x02B9: test eax, eax
                            // unrec +0x02BB: je 0x1757c42
                            // unrec +0x02CE: push ecx
                            // unrec +0x02CF: fstp dword ptr [esp]
                            // unrec +0x02DD: push ecx
                            // unrec +0x02DE: fstp dword ptr [esp]
                            // unrec +0x02E8: call 0xaeedca
                            // unrec +0x02F3: mov byte ptr [ebp + ecx - 0xc8], al
                            if (m_auCurrentAnimBlendRegion[uSpeedItr] == uRegionItr) {
                                iCurrentRegionIndex = uNumInRegions;
                            }
                            if (m_auLastAnimBlendRegion[uSpeedItr] == uRegionItr) {
                                iLastRegionIndex = uNumInRegions;
                            }
                            // unrec +0x033C: mov dword ptr [ebp + eax*4 - 0x9c], ecx
                            uAnimItr = 1u;
                            for (; uAnimItr < pxRegion->GetNumAnims(); uAnimItr = uAnimItr + 1) {
                                // unrec +0x038A: push ecx
                                // unrec +0x038B: fstp dword ptr [esp]
                                // unrec +0x03A3: push ecx
                                // unrec +0x03A4: fstp dword ptr [esp]
                                // unrec +0x03AE: call 0xaeedca
                                // unrec +0x03B6: movzx eax, al
                                // unrec +0x03B9: test eax, eax
                                // unrec +0x03BB: je 0x1757c34
                                // unrec +0x03C9: mov dword ptr [ebp + ecx*4 - 0xac], eax
                                // unrec +0x03DB: movss dword ptr [ebp + eax*4 - 0xbc], xmm0
                            }
                            uNumInRegions = uNumInRegions + 1;
                        }
                    }
                }
                ASURA_ASSERT(!( bInTweenRegion[ 0 ] && bInTweenRegion[ 1 ] ), "Can't be in two tween regions at one, error in movement template blueprint");
                AsuraAssert_CheckForInitialise();
                if (ucIgnore != g_ucAssertIgnoreCounter && uNumInRegions != 1u && uNumInRegions != 2u) {
                    bSetupOK = Asura_AssertfSetup("c:\\sourcecode\\asura_root\\project\\sniperv2\\game\\independent\\actor\\vertebrates\\sniper2_vertebrate_animationhandler.cpp", 3298 + 79, "uNumInRegions == 1 || uNumInRegions == 2", &ucIgnore);
                    if (bSetupOK) {
                        // unrec +0x04B4: fstp qword ptr [esp]
                        // unrec +0x04C7: call 0xaff8c8
                        // unrec +0x04CF: movzx eax, al
                        // unrec +0x04D2: test eax, eax
                        // unrec +0x04D4: je 0x1757d27
                        // unrec +0x04D6: int3
                    }
                }
                bTweenFlagPresent = true;
                uNextRegionIndex = 0u;
                bTweenNow = false;
                fTweenTime = GetDefaultDirectionBlendTweenTime();
                iRegionOverride = m_xMoveNextAnimOverrideData.m_uRegion;
                if (uBestSpeed == uSpeedItr && uBestSpeed != uSpeedItr) {
                    if (aiInRegion[0] != iRegionOverride) {
                        if (aiInRegion[1] == iRegionOverride) {
                            bTweenNow = true;
                            if (aiInRegion[1] == iRegionOverride) {
                                uNextRegionIndex = 1u;
                            }
                        } else {
                            if (iCurrentRegionIndex < 0) {
                                bTweenNow = true;
                                if (uNumInRegions == 2u) {
                                    if (iLastRegionIndex != 0) {
                                        // unrec +0x0589: movzx eax, byte ptr [ebp - 0xc7]
                                        // unrec +0x0590: test eax, eax
                                        // unrec +0x0592: je 0x1757dee
                                    }
                                    uNextRegionIndex = 1u;
                                }
                            } else {
                                if (uNumInRegions == 2u) {
                                    // unrec +0x05B1: movzx ecx, byte ptr [ebp + eax - 0xc8]
                                    // unrec +0x05B9: test ecx, ecx
                                    // unrec +0x05BB: je 0x1757e2f
                                    if (bTweenFlagPresent) {
                                        bTweenNow = true;
                                        uNextRegionIndex = 1 - iCurrentRegionIndex;
                                    } else {
                                        // unrec +0x05EF: cmp eax, dword ptr [ebp + edx*4 - 0xac]
                                        // unrec +0x05F6: je 0x1757e79
                                        bTweenNow = true;
                                        uNextRegionIndex = iCurrentRegionIndex;
                                        if (0.100000001f > fTweenTime) {
                                            fTweenTime = 0.100000001f;
                                        }
                                    }
                                    bTweenNow = true;
                                    fTweenTime = 0.0f;
                                    if (m_auCurrentACWAnimIndex[uSpeedItr] == -1) {
                                        bTweenNow = true;
                                        fTweenTime = 0.0f;
                                        if (!bNewStateSync) {
                                            m_uFootstepsAACAHash = 0u;
                                        }
                                    }
                                    if (bTweenNow) {
                                        // unrec +0x067C: mov ecx, dword ptr [ebp + eax*4 - 0x9c]
                                        // unrec +0x0683: push ecx
                                        // unrec +0x068F: call edx
                                        // unrec +0x0698: mov dword ptr [ebp - 0x158], eax
                                        if (pxRegion != NULL) {
                                            // unrec +0x06BE: lea edx, [ebp + ecx*4 - 0xac]
                                            // unrec +0x06C5: push edx
                                            // unrec +0x06C6: call 0x17602c0
                                            // unrec +0x06CE: push eax
                                            // unrec +0x06D5: call 0xaf8019
                                            // unrec +0x06DA: mov dword ptr [ebp - 0x358], eax
                                        } else {
                                        }
                                        pxAnimDataACW = NULL;
                                        if (pxRegion != NULL) {
                                            // unrec +0x0707: mov ecx, dword ptr [ebp + eax*4 - 0xac]
                                            // unrec +0x070E: add ecx, 1
                                            // unrec +0x0711: push ecx
                                            // unrec +0x0718: call 0xaf8019
                                            // unrec +0x071D: mov dword ptr [ebp - 0x358], eax
                                        } else {
                                        }
                                        pxAnimDataCW = NULL;
                                        // unrec +0x0747: fld dword ptr [ebp + edx*4 - 0xbc]
                                        // unrec +0x074E: fstp dword ptr [ecx + eax*4 + 0xc8]
                                        m_auLastAnimBlendRegion[uSpeedItr] = m_auCurrentAnimBlendRegion[uSpeedItr];
                                        // unrec +0x077B: mov edx, dword ptr [ebp + edx*4 - 0x9c]
                                        // unrec +0x0782: mov dword ptr [ecx + eax*4 + 0xd0], edx
                                        // unrec +0x0795: mov edx, dword ptr [ebp + edx*4 - 0xac]
                                        // unrec +0x079C: mov dword ptr [ecx + eax*4 + 0xd8], edx
                                        if (pxAnimDataACW != NULL) {
                                            if (pxAnimDataACW->GetAnimHash() && pxAnimDataCW != NULL) {
                                                if (pxAnimDataCW->GetAnimHash()) {
                                                    // unrec +0x080F: fld dword ptr [ebp + ecx*4 - 0xbc]
                                                    // unrec +0x0816: fstp dword ptr [esp]
                                                    // unrec +0x082E: call 0xb0c136
                                                }
                                            }
                                        }
                                        if (uSpeedItr == uBestSpeed) {
                                            // unrec +0x0841: movss xmm0, dword ptr [ebp + eax*4 - 0xbc]
                                            // unrec +0x084A: comiss xmm0, dword ptr [0x1919e00]
                                            // unrec +0x0851: jbe 0x17580af
                                            // unrec +0x085D: jmp 0x17580b9
                                            uBestDir = 0u;
                                        }
                                    } else {
                                        pxAACA = m_pxAnimation->GetControllerAnimationFromHash(m_aauAACAHash[uSpeedItr]);
                                        if (pxAACA != NULL) {
                                            pxBlend = pxAACA->GetBlendToNextController();
                                            if (pxBlend != NULL) {
                                                // unrec +0x08BD: fld dword ptr [ebp + eax*4 - 0xbc]
                                                // unrec +0x08C4: fstp dword ptr [esp]
                                                // unrec +0x08CD: call 0xaef7ca
                                                // unrec +0x08DB: fld dword ptr [ebp + edx*4 - 0xbc]
                                                // unrec +0x08E2: fstp dword ptr [ecx + eax*4 + 0xc8]
                                            }
                                        }
                                        if (uSpeedItr == uBestSpeed) {
                                            // unrec +0x08F4: movss xmm0, dword ptr [ebp + eax*4 - 0xbc]
                                            // unrec +0x08FD: comiss xmm0, dword ptr [0x1919e00]
                                            // unrec +0x0904: jbe 0x1758162
                                            // unrec +0x0910: jmp 0x175816c
                                            uBestDir = 0u;
                                        }
                                    }
                                    // unrec +0x0925: jmp 0x17581d7
                                    uDirItr = 0u;
                                    for (; uDirItr < 2u; uDirItr = uDirItr + 1) {
                                        // unrec +0x0951: lea edx, [ecx + eax*8 + 0x90]
                                        // unrec +0x095E: mov dword ptr [edx + eax*4], 0
                                        // unrec +0x096B: lea edx, [ecx + eax*8 + 0xa0]
                                        // unrec +0x0980: movss dword ptr [edx + eax*4], xmm0
                                    }
                                    // unrec +0x0987: jmp 0x175794c
                                    // unrec +0x0992: lea edx, [ecx + eax*8 + 0x90]
                                    // unrec +0x099F: mov edx, dword ptr [edx + ecx*4]
                                    // unrec +0x09A2: mov dword ptr [eax + 0xb0], edx
                                    UpdateCanPlaySoundsFlags();
                                    fSlowDuration = -1.0f;
                                    if (m_pxCurrentSlowAnimData != NULL) {
                                        if (m_pxCurrentSlowAnimData->GetAnimHash()) {
                                            pxSlowHA = Asura_Animation_System::GetAnimByHash(m_pxCurrentSlowAnimData->GetAnimHash());
                                            if (pxSlowHA != NULL) {
                                            } else {
                                            }
                                            fSlowDuration = -1.0f;
                                            fSlowDuration = m_pxCurrentSlowAnimData->GetAnimDurationModifier() * fSlowDuration;
                                        } else {
                                            pxSlowACWAACA = m_pxAnimation->GetControllerAnimationFromHash(m_aauAACAHash);
                                            if (pxSlowACWAACA != NULL) {
                                            } else {
                                            }
                                            pxSlowACWAnim = NULL;
                                            if (pxSlowACWAnim != NULL) {
                                            } else {
                                            }
                                            fSlowACWDuration = -1.0f;
                                            fSlowACWDuration = fSlowACWDuration * m_aauAnimDurationModifier;
                                            // unrec +0x0B47: mov ecx, dword ptr [eax + 0x94]
                                            // unrec +0x0B4D: push ecx
                                            // unrec +0x0B54: call 0xb1d58a
                                            // unrec +0x0B59: mov dword ptr [ebp - 0x1dc], eax
                                            if (pxSlowCWAACA != NULL) {
                                            } else {
                                            }
                                            pxSlowCWAnim = NULL;
                                            if (pxSlowCWAnim != NULL) {
                                            } else {
                                            }
                                            fSlowCWDuration = -1.0f;
                                            // unrec +0x0BD8: mulss xmm0, dword ptr [eax + 0xa4]
                                            // unrec +0x0BE0: movss dword ptr [ebp - 0x1f4], xmm0
                                            if (0.0f > fSlowACWDuration) {
                                            } else {
                                                if (0.0f > fSlowCWDuration) {
                                                } else {
                                                }
                                            }
                                            fSlowDuration = Asura_Maths::Lerp(fSlowACWDuration, fSlowCWDuration, m_afCurrentBlendDir[0]);
                                        }
                                    }
                                    fFastDuration = -1.0f;
                                    if (m_pxCurrentFastAnimData != NULL) {
                                        if (m_pxCurrentFastAnimData->GetAnimHash()) {
                                            pxFastHA = Asura_Animation_System::GetAnimByHash(m_pxCurrentFastAnimData->GetAnimHash());
                                            if (pxFastHA != NULL) {
                                            } else {
                                            }
                                            fFastDuration = -1.0f;
                                            fFastDuration = m_pxCurrentFastAnimData->GetAnimDurationModifier() * fFastDuration;
                                        } else {
                                            // unrec +0x0D70: mov ecx, dword ptr [eax + 0x98]
                                            // unrec +0x0D76: push ecx
                                            // unrec +0x0D7D: call 0xb1d58a
                                            // unrec +0x0D82: mov dword ptr [ebp - 0x218], eax
                                            if (pxFastACWAACA != NULL) {
                                            } else {
                                            }
                                            pxFastACWAnim = NULL;
                                            if (pxFastACWAnim != NULL) {
                                            } else {
                                            }
                                            fFastACWDuration = -1.0f;
                                            // unrec +0x0E01: mulss xmm0, dword ptr [eax + 0xa8]
                                            // unrec +0x0E09: movss dword ptr [ebp - 0x230], xmm0
                                            // unrec +0x0E14: mov ecx, dword ptr [eax + 0x9c]
                                            // unrec +0x0E1A: push ecx
                                            // unrec +0x0E21: call 0xb1d58a
                                            // unrec +0x0E26: mov dword ptr [ebp - 0x23c], eax
                                            if (pxFastCWAACA != NULL) {
                                            } else {
                                            }
                                            pxFastCWAnim = NULL;
                                            if (pxFastCWAnim != NULL) {
                                            } else {
                                            }
                                            fFastCWDuration = -1.0f;
                                            // unrec +0x0EA5: mulss xmm0, dword ptr [eax + 0xac]
                                            // unrec +0x0EAD: movss dword ptr [ebp - 0x254], xmm0
                                            if (0.0f > fFastACWDuration) {
                                            } else {
                                                if (0.0f > fFastCWDuration) {
                                                } else {
                                                }
                                            }
                                            fFastDuration = Asura_Maths::Lerp(fFastACWDuration, fFastCWDuration, m_afCurrentBlendDir[1]);
                                        }
                                    }
                                    if (0.0f > fSlowDuration) {
                                    } else {
                                        if (0.0f > fFastDuration) {
                                        } else {
                                        }
                                    }
                                    fDuration = Asura_Maths::Lerp(fSlowDuration, fFastDuration, m_fCurrentBlendSpeed);
                                    uSpeedItr = 0u;
                                    for (; uSpeedItr < 2u; uSpeedItr = uSpeedItr + 1) {
                                        uDirItr = 0u;
                                        for (; uDirItr < 2u; uDirItr = uDirItr + 1) {
                                            // unrec +0x1038: lea edx, [ecx + eax*8 + 0x90]
                                            // unrec +0x1045: mov ecx, dword ptr [edx + eax*4]
                                            // unrec +0x1048: push ecx
                                            // unrec +0x104F: call 0xb1d58a
                                            // unrec +0x1054: mov dword ptr [ebp - 0x284], eax
                                            if (pxAACA != NULL) {
                                                ASURA_ASSERT(fDuration >= 0.0f, "Couldn't get a good duration");
                                                if (fDuration >= 0.0f) {
                                                    pxAACA->SetDuration(fDuration);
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
} // pdbx: the closing brace's line entry is line 3551
// data: 0x01E6817C
float dbg_fDefaultFOV; // dynamic initializer 0x018F3FF0
// pdbx: overlap: the first line entry of Sniper2_Vertebrate_AnimationHandler::TweenToNewDirectionalAnimGroup is line 3557, but line 3727 is the first free one
// match: 0x01758F30
// Sniper2_Vertebrate_AnimationHandler::TweenToNewDirectionalAnimGroup
void Sniper2_Vertebrate_AnimationHandler::TweenToNewDirectionalAnimGroup(const Sniper2_Actor_AnimStateData *pxAnimDataACW, const Sniper2_Actor_AnimStateData *pxAnimDataCW, const unsigned int uSpeedItr, const float fDirBlendWeight, const bool bLoop, const float fTweenTime)
{
    // pdbx: partial lift (13 of 473 instructions unrecognised)
    Asura_AnimationController_Animation *pxAACA;
    unsigned int uGroupFlags;
    float fParametric;
    unsigned int uAnimFlagsWithVel;
    Asura_AnimationController_Group *pxSpeedAACG;
    unsigned int uAnimFlags;
    unsigned int uDirItr;
    static unsigned char ucIgnore;
    Asura_AnimationBlend_AnimatedTween *pxDirGroupBlend;
    Asura_AnimationController_Group *pxDirGroup;
    const unsigned int uBankFlags;
    const unsigned int uBankRightHash;
    const unsigned int uBankLeftHash;
    unsigned int uAACAHash;
    unsigned int uAnimHash;
    Asura_AnimationBlend *pxDirBlend;
    Asura_AnimationController_Animation *pxNewAACA;
    unsigned int uControllerHash;
    Asura_AnimationBlend *pxBankBlend;
    Asura_AnimationController_Animation *pxController;
    if (m_pxAnimation == NULL) {
        return;
    }
    uGroupFlags = 7u;
    uAnimFlags = 13u;
    if (bLoop) {
        uAnimFlags = uAnimFlags | 0x10000;
    }
    uAnimFlagsWithVel = uAnimFlags | 0x400000 | 0x800000 | 0x1000000;
    fParametric = 0.0f;
    pxAACA = m_pxAnimation->GetControllerAnimationFromHash(m_uFootstepsAACAHash);
    if (pxAACA != NULL) {
        fParametric = pxAACA->GetParametricTimer();
    }
    uDirItr = 0u;
    for (; uDirItr < 2u; uDirItr = uDirItr + 1) {
        // unrec +0x00BB: lea edx, [ecx + eax*8 + 0x90]
        // unrec +0x00C5: mov dword ptr [edx + eax*4], 0
        // unrec +0x00D2: lea edx, [ecx + eax*8 + 0xa0]
        // unrec +0x00E4: movss dword ptr [edx + eax*4], xmm0
    }
    m_auBankLeftAACAHash[uSpeedItr] = 0u;
    m_auBankRightAACAHash[uSpeedItr] = 0u;
    pxSpeedAACG = m_pxAnimation->GetControllerGroupFromHash(m_auSpeedAACGHash[uSpeedItr]);
    ASURA_ASSERT(pxSpeedAACG, "Speed group gone missing");
    if (pxSpeedAACG != NULL) {
        pxDirGroupBlend = new Asura_AnimationBlend_AnimatedTween(fTweenTime, false);
        pxDirGroup = m_pxAnimation->CreateControllerGroup(0x15C053F4, uGroupFlags, 0x30000, pxDirGroupBlend, pxSpeedAACG);
        if (pxDirGroup != NULL) {
            pxDirGroup->SetName("Direction Group");
            uDirItr = 0u;
            for (; uDirItr < 2u; uDirItr = uDirItr + 1) {
                uAnimHash = 0u;
                if (uDirItr == 0u) {
                    if (pxAnimDataACW != NULL) {
                        uAnimHash = pxAnimDataACW->GetAnimHash();
                    }
                } else {
                    if (pxAnimDataCW != NULL) {
                        uAnimHash = pxAnimDataCW->GetAnimHash();
                    }
                }
                uAACAHash = 0u;
                if (uAnimHash != 0u) {
                    if (operator new(32u) != NULL) {
                        if (uDirItr == 0u) {
                        } else {
                        }
                        operator new(32u)->Asura_AnimationBlend(fDirBlendWeight);
                        // unrec +0x02FC: mov dword ptr [ebp - 0x218], eax
                    } else {
                    }
                    pxDirBlend = NULL;
                    if (uDirItr == 1u) {
                        pxDirBlend->SetSlerpVelocity(true);
                    }
                    uAACAHash = PlayAnimation(uAnimFlagsWithVel, 0x30000, uAnimHash, pxDirBlend, pxDirGroup, 0.0f);
                    pxNewAACA = m_pxAnimation->GetControllerAnimationFromHash(uAACAHash);
                    ASURA_ASSERT(pxNewAACA, "What? No anim!");
                    if (pxNewAACA != NULL) {
                        pxNewAACA->SetParametricTimer(fParametric, false);
                    }
                }
                // unrec +0x03E4: lea edx, [ecx + eax*8 + 0x90]
                // unrec +0x03F4: mov dword ptr [edx + eax*4], ecx
                if (uDirItr == 0u) {
                    if (pxAnimDataACW != NULL) {
                        // unrec +0x041F: lea eax, [edx + ecx*8 + 0xa0]
                        // unrec +0x0429: fstp dword ptr [eax + ecx*4]
                    }
                } else {
                    if (pxAnimDataCW != NULL) {
                        // unrec +0x0450: lea eax, [edx + ecx*8 + 0xa0]
                        // unrec +0x045A: fstp dword ptr [eax + ecx*4]
                    }
                }
            }
            UpdateWeaponHoldAndLoweredAnims(pxAnimDataACW, pxDirGroup, false);
            uBankFlags = uAnimFlags | 0x80000;
            uBankLeftHash = pxAnimDataACW->GetBankLeftAnimHash();
            if (uBankLeftHash != 0u) {
                if (operator new(32u) != NULL) {
                    if (0.0f >= m_fBankLeftTimer) {
                    } else {
                    }
                    operator new(32u)->Asura_AnimationBlend(1.0f);
                    // unrec +0x052D: mov dword ptr [ebp - 0x218], eax
                } else {
                }
                pxBankBlend = NULL;
                pxBankBlend->SetLODRange(20.0f * dbg_fDefaultFOV, 30.0f * dbg_fDefaultFOV);
                uControllerHash = PlayAnimation(uBankFlags, 0x2C000, uBankLeftHash, pxBankBlend, pxDirGroup, m_fBankLeftTimer);
                if (uControllerHash != 0u) {
                    pxController = m_pxAnimation->GetControllerAnimationFromHash(uControllerHash);
                    if (pxController != NULL) {
                        pxController->SetParametricTargetTime(m_fBankLeftTimer);
                        m_auBankLeftAACAHash[uSpeedItr] = uControllerHash;
                    }
                }
            }
            uBankRightHash = pxAnimDataACW->GetBankRightAnimHash();
            if (uBankRightHash != 0u) {
                if (operator new(32u) != NULL) {
                    if (0.0f >= m_fBankRightTimer) {
                    } else {
                    }
                    operator new(32u)->Asura_AnimationBlend(1.0f);
                    // unrec +0x06AD: mov dword ptr [ebp - 0x218], eax
                } else {
                }
                pxBankBlend = NULL;
                pxBankBlend->SetLODRange(20.0f * dbg_fDefaultFOV, 30.0f * dbg_fDefaultFOV);
                uControllerHash = PlayAnimation(uBankFlags, 0x2C000, uBankRightHash, pxBankBlend, pxDirGroup, m_fBankRightTimer);
                if (uControllerHash != 0u) {
                    pxController = m_pxAnimation->GetControllerAnimationFromHash(uControllerHash);
                    if (pxController != NULL) {
                        pxController->SetParametricTargetTime(m_fBankRightTimer);
                        m_auBankRightAACAHash[uSpeedItr] = uControllerHash;
                    }
                }
            }
        }
    }
} // pdbx: the closing brace's line entry is line 3702
// pdbx: overlap: the first line entry of Sniper2_Vertebrate_AnimationHandler::UpdateBankAnims is line 3705, but line 3877 is the first free one
// match: 0x017598C0
// Sniper2_Vertebrate_AnimationHandler::UpdateBankAnims
void Sniper2_Vertebrate_AnimationHandler::UpdateBankAnims()
{
    int i;
    Asura_AnimationController_Animation *pxController;
    Asura_AnimationBlend *pxBlend;
    i = 0;
    for (; i < 2; i = i + 1) {
        if (m_auBankLeftAACAHash[i] != 0u) {
            pxController = m_pxAnimation->GetControllerAnimationFromHash(m_auBankLeftAACAHash[i]);
            if (pxController != NULL) {
                pxController->SetParametricTimer(m_fBankLeftTimer, false);
                pxController->SetParametricTargetTime(m_fBankLeftTimer);
                pxBlend = pxController->GetBlendToPreviousController();
                if (pxBlend != NULL) {
                    if (0.0f >= m_fBankLeftTimer) {
                    } else {
                    }
                    pxBlend->SetWeight(1.0f);
                }
            }
        }
        if (m_auBankRightAACAHash[i] != 0u) {
            pxController = m_pxAnimation->GetControllerAnimationFromHash(m_auBankRightAACAHash[i]);
            if (pxController != NULL) {
                pxController->SetParametricTimer(m_fBankRightTimer, false);
                pxController->SetParametricTargetTime(m_fBankRightTimer);
                pxBlend = pxController->GetBlendToPreviousController();
                if (pxBlend != NULL) {
                    if (0.0f >= m_fBankRightTimer) {
                    } else {
                    }
                    pxBlend->SetWeight(1.0f);
                }
            }
        }
    }
} // pdbx: the closing brace's line entry is line 3740
// pdbx: overlap: the first line entry of Sniper2_Vertebrate_AnimationHandler::GetCurrentAnimStateData is line 3743, but line 3917 is the first free one
// match: 0x01759B10
// Sniper2_Vertebrate_AnimationHandler::GetCurrentAnimStateData
const Sniper2_Actor_AnimStateData *Sniper2_Vertebrate_AnimationHandler::GetCurrentAnimStateData() const
{
    const bool bSlow;
    const Sniper2_Actor_AnimStateData *pxBestData;
    const unsigned int uBlendRegionIndex;
    const Sniper2_Actor_AnimStateData_Directional_Region *pxBestRegion;
    const unsigned int uAnimIndex;
    bSlow = 0.5f > m_fCurrentBlendSpeed;
    if (bSlow) {
    } else {
    }
    pxBestData = m_pxCurrentFastAnimData;
    if (pxBestData != NULL) {
        if (pxBestData->GetNumBlendRegions() > 0) {
            uBlendRegionIndex = m_auCurrentAnimBlendRegion[bSlow == 0];
            if (uBlendRegionIndex < 4u) {
                pxBestRegion = pxBestData->GetBlendRegion(uBlendRegionIndex);
                if (pxBestRegion != NULL) {
                    uAnimIndex = m_auCurrentACWAnimIndex[bSlow == 0];
                    if (uAnimIndex < 5u) {
                        pxBestData = pxBestRegion->GetAnimData(uAnimIndex + (0.5f <= m_afCurrentBlendDir[bSlow == 0]));
                    }
                }
            }
        }
    }
    return pxBestData;
} // pdbx: the closing brace's line entry is line 3764
// pdbx: overlap: the first line entry of Sniper2_Vertebrate_AnimationHandler::GetAnimStateData is line 3770, but line 3948 is the first free one
// match: 0x01759CE0
// Sniper2_Vertebrate_AnimationHandler::GetAnimStateData
const Sniper2_Actor_AnimStateData *Sniper2_Vertebrate_AnimationHandler::GetAnimStateData(const unsigned int uWeaponHash, unsigned int uAimingState, unsigned int uMoveState, unsigned int uMoveSpeed, unsigned int uRegionIndex, unsigned int uAnimIndex) const
{
    const Sniper2_Actor_AnimStateData *pxData;
    const Sniper2_Actor_AnimStateData_Directional_Region *pxRegion;
    pxData = Sniper2_Actor_AnimStateData::GetAnimStateData(uWeaponHash, uAimingState, uMoveState, uMoveSpeed);
    if (pxData != NULL) {
        if (pxData->GetNumBlendRegions() > uRegionIndex) {
            pxRegion = pxData->GetBlendRegion(uRegionIndex);
            if (pxRegion != NULL) {
                if (pxRegion->GetNumAnims() > uAnimIndex) {
                    pxData = pxRegion->GetAnimData(uAnimIndex);
                }
            }
        }
    }
    return pxData;
} // pdbx: the closing brace's line entry is line 3784
// pdbx: overlap: the first line entry of Sniper2_Vertebrate_AnimationHandler::PredictMarkerLocationAtAnimFlag is line 3792, but line 3968 is the first free one
// match: 0x01759DD0
// Sniper2_Vertebrate_AnimationHandler::PredictMarkerLocationAtAnimFlag
void Sniper2_Vertebrate_AnimationHandler::PredictMarkerLocationAtAnimFlag(const unsigned int uMainAnim, const unsigned int uMarkerHash, const unsigned int uFlag, Asura_Vector_3 &xPosition, Asura_Matrix_3x3 &xOrientation, const bool bUseRealBlend) const
{
    float fPosition;
    Asura_Hierarchy_Anim *pxHierarchyAnim;
    pxHierarchyAnim = Asura_Animation_System::GetAnimByHash(uMainAnim);
    fPosition = 0.0f;
    if (pxHierarchyAnim != NULL) {
        pxHierarchyAnim->GetPositionOfFlagStart(uFlag, fPosition);
    }
    PredictMarkerLocationAtParametricTime(uMainAnim, uMarkerHash, fPosition, xPosition, xOrientation, bUseRealBlend);
} // pdbx: the closing brace's line entry is line 3801
// pdbx: overlap: the first line entry of Sniper2_Vertebrate_AnimationHandler::PredictMarkerLocationAtParametricTime is line 3809, but line 3982 is the first free one
// match: 0x01759EC0
// Sniper2_Vertebrate_AnimationHandler::PredictMarkerLocationAtParametricTime
void Sniper2_Vertebrate_AnimationHandler::PredictMarkerLocationAtParametricTime(const unsigned int uMainAnim, const unsigned int uMarkerHash, const float fTime, Asura_Vector_3 &xPosition, Asura_Matrix_3x3 &xOrientation, const bool bUseRealBlend) const
{
    // pdbx: partial lift (23 of 228 instructions unrecognised)
    bool bFound;
    Asura_AnimationBlend *pxBlend;
    unsigned int uInitialFlags;
    Asura_Animation *pxMainSkin;
    Asura_Vector_3 xPos;
    Asura_AnimationController_Animation *pxMainAnim;
    Asura_Matrix_3x3 xOri;
    int i;
    uInitialFlags = 1u;
    // unrec +0x004E: mov eax, dword ptr [edx + 4]
    // unrec +0x0051: mov ecx, dword ptr [eax + 8]
    // unrec +0x005A: mov eax, dword ptr [edx + 4]
    // unrec +0x005D: mov edx, dword ptr [eax + 8]
    // unrec +0x0066: lea edx, [eax + edx + 4]
    // unrec +0x0070: mov eax, dword ptr [eax + ecx + 4]
    // unrec +0x0076: mov ecx, edx
    // unrec +0x0078: mov edx, dword ptr [eax + 4]
    // unrec +0x007B: call edx
    // unrec +0x0084: push eax
    // unrec +0x0088: call 0xb0a4b2
    // unrec +0x009F: mov eax, dword ptr [edx + 4]
    // unrec +0x00A2: mov ecx, dword ptr [eax + 8]
    // unrec +0x00AB: mov eax, dword ptr [edx + 4]
    // unrec +0x00AE: mov edx, dword ptr [eax + 8]
    // unrec +0x00B7: lea edx, [eax + edx + 4]
    // unrec +0x00C1: mov eax, dword ptr [eax + ecx + 4]
    // unrec +0x00C7: mov ecx, edx
    // unrec +0x00C9: mov edx, dword ptr [eax + 8]
    // unrec +0x00CC: call edx
    // unrec +0x00D5: push eax
    // unrec +0x00D9: call 0xb0da77
    if (!bUseRealBlend && m_pxBodyRig != NULL) {
        Asura_AVector3 xAimDir;
        m_pxBodyRig->GetAimDirection(xAimDir);
        xAimDir.SetY(0.0f);
        Asura_Maths::OrientationFromDirection(xOri, Asura_Vector_3(xAimDir));
    }
    pxMainSkin = new Asura_Animation(m_pxAnimation->GetSkinHashID(0u));
    i = 1;
    for (; i < 2; i = i + 1) {
        pxMainSkin->SetSkin(m_pxAnimation->GetSkinHashID(i), i);
    }
    pxMainSkin->Copy(m_pxAnimation, false, false, false);
    pxMainSkin->SetPositionAndOrientation(xPos, xOri);
    pxBlend = NULL;
    if (bUseRealBlend) {
        pxBlend = new Asura_AnimationBlend(1.0f);
    }
    pxMainAnim = pxMainSkin->CreateControllerAnimation(uInitialFlags, 0u, uMainAnim, pxBlend, NULL);
    pxMainAnim->SetParametricTimer(fTime, true);
    pxMainAnim->Pause();
    pxMainSkin->Update(-1.0f, false);
    bFound = pxMainSkin->GetMarkerLocationFromHash(uMarkerHash, &xPosition, &xOrientation, true, -1);
    if (!bFound) {
        xPosition = xPos;
        xOrientation = xOri;
    }
    pxMainSkin->DestroyController(pxMainAnim->GetControllerHash());
    if (pxMainSkin != NULL) {
        pxMainSkin->~Asura_Animation();
        // unrec +0x0359: mov dword ptr [ebp - 0x1b8], eax
        return;
    }
} // pdbx: the closing brace's line entry is line 3855
// pdbx: overlap: the first line entry of Sniper2_Vertebrate_AnimationHandler::InitialiseIKSolver is line 3858, but line 4052 is the first free one
// match: 0x0175A380
// Sniper2_Vertebrate_AnimationHandler::InitialiseIKSolver
void Sniper2_Vertebrate_AnimationHandler::InitialiseIKSolver()
{
    // pdbx: partial lift (3 of 88 instructions unrecognised)
    Sniper2_MovementState eMovementState;
    bool bShouldInitialise;
    bShouldInitialise = false;
    eMovementState = GetNewMovementState();
    if (eMovementState <= SNIPER2_MOVESTATE_CROUCH_HIGH) {
        // unrec +0x004A: movzx edx, byte ptr [ecx + 0x175a504]
        // unrec +0x0051: jmp dword ptr [edx*4 + 0x175a4f8]
        if (m_eMovementState != SNIPER2_MOVESTATE_PRONE && m_eMovementState != SNIPER2_MOVESTATE_CARRY_BODY && m_eMovementState != SNIPER2_MOVESTATE_INCAPACITATED) {
        } else {
        }
        bShouldInitialise = true;
        // unrec +0x009B: jmp 0x175a421
        bShouldInitialise = true;
    }
    if (!bShouldInitialise) {
        if (m_bIKSolverInitRequested) {
            if (m_xIKSolver.GetFirstChain()) {
                m_xIKSolver.Clear();
            }
            DisableIKSolver();
            if (m_xOwnerActor.IsCarryingBody()) {
                return;
            } else {
                if (m_xOwnerActor.IsProned()) {
                    SetIKSolverProned();
                } else {
                    SetIKSolverDefault();
                }
            }
            UpdateIKChainsStatus(true);
            EnableIKSolver();
        }
    }
} // pdbx: the closing brace's line entry is line 3913
// pdbx: overlap: the first line entry of Sniper2_Vertebrate_AnimationHandler::ShutdownIKSolver is line 3916, but line 4092 is the first free one
// match: 0x0175A580
// Sniper2_Vertebrate_AnimationHandler::ShutdownIKSolver
void Sniper2_Vertebrate_AnimationHandler::ShutdownIKSolver()
{
    DisableIKSolver();
    m_xIKSolver.Shutdown();
} // pdbx: the closing brace's line entry is line 3919
// pdbx: overlap: the first line entry of Sniper2_Vertebrate_AnimationHandler::UpdateIKChainsStatus is line 3922, but line 4100 is the first free one
// match: 0x0175A600
// Sniper2_Vertebrate_AnimationHandler::UpdateIKChainsStatus
void Sniper2_Vertebrate_AnimationHandler::UpdateIKChainsStatus(bool bJustCreated)
{
    // pdbx: partial lift (35 of 457 instructions unrecognised)
    int iFlags;
    bool bNotSupported;
    Asura_Animation_IK_Chain *pxChain;
    bool bIsRootBoneMover;
    Asura_Animation_IK_Chain_MarkerPoint *pxIKChainMP;
    bool bAllowIK;
    Asura_PhysicalObject_AttachmentManager *pxAttachmentManager;
    Sniper2_InventoryWeapon_RangedWeapon *pxWeapon;
    Asura_AnimationController_Group *pxGroup;
    int iAttachID;
    Asura_AnimationAttachment *pxAttachAnim;
    if (GetAnimation()) {
        iFlags = m_pxAnimation->GetFlagsForAllAnimsLastFrame();
        if (!m_xOwnerActor.IsFalling()) {
            if (!m_xOwnerActor.IsProned()) {
                if (!m_xOwnerActor.IsMounted()) {
                    if (!m_xOwnerActor.IsCarryingBody() && !m_xOwnerActor.IsCarryingBody()) {
                    } else {
                    }
                    bNotSupported = true;
                    if (bJustCreated) {
                        pxChain = m_xIKSolver.FindChain(0x34E30A7);
                        if (pxChain != NULL && bNotSupported) {
                            pxChain->Disable(true);
                        }
                        pxChain = m_xIKSolver.FindChain(0xAA675A72);
                        if (pxChain != NULL && bNotSupported) {
                            pxChain->Disable(true);
                        }
                    } else {
                        m_xIKSolver.SetChainEnabled(0x34E30A7, bNotSupported == bNotSupported);
                        m_xIKSolver.SetChainEnabled(0xAA675A72, bNotSupported == bNotSupported);
                        if (!m_xOwnerActor.IsBeingStealthKilled()) {
                            bIsRootBoneMover = !m_xOwnerActor.IsStealthKillingVictim();
                            pxChain = m_xIKSolver.FindChain(0x34E30A7);
                            if (pxChain != NULL) {
                                if (pxChain->IsRootBoneMover() != bIsRootBoneMover) {
                                    pxChain->SetIsRootBoneMover(bIsRootBoneMover);
                                }
                            }
                            pxChain = m_xIKSolver.FindChain(0xAA675A72);
                            if (pxChain != NULL) {
                                if (pxChain->IsRootBoneMover() != bIsRootBoneMover) {
                                    pxChain->SetIsRootBoneMover(bIsRootBoneMover);
                                }
                            }
                            if (m_xOwnerActor.IsMounted()) {
                                if (m_xOwnerActor.IsMounting()) {
                                    // unrec +0x0270: je 0x175a890
                                    bAllowIK = !m_xOwnerActor.IsMounting();
                                    if (bJustCreated) {
                                        pxChain = m_xIKSolver.FindChain(0x34E08F5);
                                        if (pxChain != NULL && !bAllowIK) {
                                            pxChain->Disable(true);
                                        }
                                    } else {
                                        if (!m_xOwnerActor.IsStanceTransitioning()) {
                                            if (!m_xOwnerActor.IsSwappingWeapon()) {
                                                if (!m_xOwnerActor.IsMounting()) {
                                                    if (!m_xOwnerActor.IsWeaponHolstered()) {
                                                        pxGroup = m_pxAnimation->GetControllerGroupFromHash(m_uStatesGroupHash);
                                                        if (pxGroup != NULL) {
                                                            if (pxGroup->GetBlendToPreviousController()) {
                                                                if (m_xOwnerActor.IsInCover(false)) {
                                                                    if (!m_xOwnerActor.IsReturningToCover()) {
                                                                        if (!m_xOwnerActor.IsEnteringCover()) {
                                                                            if (m_xOwnerActor.IsEmergingFromCover()) {
                                                                                // unrec +0x03D6: fxch st(1)
                                                                                // unrec +0x03D8: fucompi st(1)
                                                                                // unrec +0x03DA: fstp st(0)
                                                                                // unrec +0x03DC: lahf
                                                                                // unrec +0x03DD: test ah, 0x44
                                                                                // unrec +0x03E0: jnp 0x175a9ee
                                                                                // unrec +0x03EC: jmp 0x175a9f8
                                                                                bAllowIK = bAllowIK | 0;
                                                                            }
                                                                            pxGroup = m_pxAnimation->GetControllerGroupFromHash(m_uTweenAACGHash);
                                                                            if (pxGroup != NULL) {
                                                                                if (pxGroup->GetBlendToPreviousController()) {
                                                                                    // unrec +0x043D: fxch st(1)
                                                                                    // unrec +0x043F: fucompi st(1)
                                                                                    // unrec +0x0441: fstp st(0)
                                                                                    // unrec +0x0443: lahf
                                                                                    // unrec +0x0444: test ah, 0x44
                                                                                    // unrec +0x0447: jnp 0x175aa55
                                                                                    // unrec +0x0453: jmp 0x175aa5f
                                                                                    bAllowIK = bAllowIK | 0;
                                                                                }
                                                                            }
                                                                            pxGroup = m_pxAnimation->GetControllerGroupFromHash(m_auSpeedAACGHash[0]);
                                                                            if (pxGroup != NULL) {
                                                                                if (pxGroup->GetBlendToPreviousController()) {
                                                                                    // unrec +0x04A7: fxch st(1)
                                                                                    // unrec +0x04A9: fucompi st(1)
                                                                                    // unrec +0x04AB: fstp st(0)
                                                                                    // unrec +0x04AD: lahf
                                                                                    // unrec +0x04AE: test ah, 0x44
                                                                                    // unrec +0x04B1: jnp 0x175aabf
                                                                                    // unrec +0x04BD: jmp 0x175aac9
                                                                                    bAllowIK = bAllowIK | 0;
                                                                                }
                                                                            }
                                                                            pxGroup = m_pxAnimation->GetControllerGroupFromHash(m_auSpeedAACGHash[1]);
                                                                            if (pxGroup != NULL) {
                                                                                if (pxGroup->GetBlendToPreviousController()) {
                                                                                    // unrec +0x0511: fxch st(1)
                                                                                    // unrec +0x0513: fucompi st(1)
                                                                                    // unrec +0x0515: fstp st(0)
                                                                                    // unrec +0x0517: lahf
                                                                                    // unrec +0x0518: test ah, 0x44
                                                                                    // unrec +0x051B: jnp 0x175ab29
                                                                                    // unrec +0x0527: jmp 0x175ab33
                                                                                    bAllowIK = bAllowIK | 0;
                                                                                }
                                                                            }
                                                                            // unrec +0x0540: jmp 0x175ab46
                                                                            bAllowIK = false;
                                                                            m_xIKSolver.SetChainEnabled(0x34E08F5, bAllowIK);
                                                                            pxIKChainMP = m_xIKSolver.FindChain(0x34E08F5);
                                                                            // unrec +0x0586: mov eax, dword ptr [edx + 4]
                                                                            // unrec +0x0589: mov ecx, dword ptr [eax + 8]
                                                                            // unrec +0x0592: lea ecx, [edx + ecx + 4]
                                                                            // unrec +0x0596: call 0xadf316
                                                                            // unrec +0x059B: mov dword ptr [ebp - 0x80], eax
                                                                            pxWeapon = m_xOwnerActor.GetCurrentWeapon();
                                                                            if (pxAttachmentManager != NULL && pxWeapon != NULL && pxIKChainMP != NULL) {
                                                                                pxAttachAnim = pxAttachmentManager->GetAnimationAttachment(pxWeapon->GetAttachmentID());
                                                                                if (pxAttachAnim != NULL) {
                                                                                } else {
                                                                                }
                                                                                iAttachID = -1;
                                                                                pxIKChainMP->SetAttachmentID(iAttachID);
                                                                            }
                                                                            return;
                                                                            bNotSupported = m_xOwnerActor.IsDismounting();
                                                                            m_xIKSolver.SetChainEnabled(0x34E08F5, bNotSupported == bNotSupported);
                                                                            m_xIKSolver.SetChainEnabled(0xAA6732C0, bNotSupported == bNotSupported);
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
} // pdbx: the closing brace's line entry is line 4035
// pdbx: overlap: the first line entry of Sniper2_Vertebrate_AnimationHandler::SetIKSolverDefault is line 4038, but line 4262 is the first free one
// match: 0x0175AE90
// Sniper2_Vertebrate_AnimationHandler::SetIKSolverDefault
void Sniper2_Vertebrate_AnimationHandler::SetIKSolverDefault()
{
    // pdbx: partial lift (9 of 141 instructions unrecognised)
    unsigned int uTemplateHash;
    const Asura_Animation_IK_Template *pxIKTemplate;
    Asura_Animation_IK_Chain_MarkerPoint *pxIKChainMP;
    Asura_Animation *pxAnim;
    Asura_Animation_IK_Chain_LOS *pxIKChainLOS;
    Sniper2_ClientEntity_Turret *pxTurret;
    uTemplateHash = 0x53E0C50C;
    pxIKTemplate = Asura_Animation_IK_Template_System::FindTemplate(uTemplateHash);
    if (pxIKTemplate != NULL) {
        pxIKTemplate->SetupIKSolver(&m_xIKSolver, m_pxAnimation);
    }
    pxIKChainLOS = NULL;
    pxIKChainMP = NULL;
    pxIKChainLOS = m_xIKSolver.FindChain(0x34E30A7);
    if (pxIKChainLOS != NULL) {
        pxIKChainLOS->SetTestAgainstEverything(m_uOwnerGuid);
        pxIKChainLOS->SetCosMaxAngleOfSurfaceToConsider(0.649999976f);
        pxIKChainLOS->SetExclusionLists(1u, &s_auExclusions, 0u, NULL);
    }
    pxIKChainLOS = m_xIKSolver.FindChain(0xAA675A72);
    if (pxIKChainLOS != NULL) {
        pxIKChainLOS->SetTestAgainstEverything(m_uOwnerGuid);
        pxIKChainLOS->SetCosMaxAngleOfSurfaceToConsider(0.649999976f);
        pxIKChainLOS->SetExclusionLists(1u, &s_auExclusions, 0u, NULL);
    }
    pxAnim = NULL;
    pxIKChainMP = m_xIKSolver.FindChain(0xAA6732C0);
    if (m_xOwnerActor.IsMounted()) {
        pxTurret = Sniper2_ClientEntity_Turret::FindEntity(m_xOwnerActor.GetOccupiedTurretGuid());
        if (pxTurret != NULL) {
            // unrec +0x0159: mov ecx, dword ptr [eax + 4]
            // unrec +0x015C: mov edx, dword ptr [ecx + 8]
            // unrec +0x0162: mov ecx, dword ptr [eax + 4]
            // unrec +0x0165: mov eax, dword ptr [ecx + 8]
            // unrec +0x016B: lea ecx, [ecx + eax + 4]
            // unrec +0x0172: mov edx, dword ptr [eax + edx + 4]
            // unrec +0x0178: mov eax, dword ptr [edx + 0x48]
            // unrec +0x017B: call eax
            // unrec +0x0184: mov dword ptr [ebp - 0x118], eax
        } else {
        }
        pxAnim = NULL;
        if (pxIKChainMP != NULL && pxAnim != NULL) {
            pxIKChainMP->SetAnim(pxAnim);
        }
    } else {
        pxAnim = m_pxAnimation;
        if (pxIKChainMP != NULL) {
            pxIKChainMP->Disable(true);
        }
    }
    pxIKChainMP = m_xIKSolver.FindChain(0x34E08F5);
    if (pxIKChainMP != NULL && pxAnim != NULL) {
        pxIKChainMP->SetAnim(pxAnim);
    }
    m_xIKSolver.SetRootRootBoneMaxMovement(dvs_fRootBoneMaxMovement);
} // pdbx: the closing brace's line entry is line 4096
// pdbx: overlap: the first line entry of Sniper2_Vertebrate_AnimationHandler::SetIKSolverProned is line 4099, but line 4325 is the first free one
// match: 0x0175B380
// Sniper2_Vertebrate_AnimationHandler::SetIKSolverProned
void Sniper2_Vertebrate_AnimationHandler::SetIKSolverProned()
{
    unsigned int uTemplateHash;
    const Asura_Animation_IK_Template *pxIKTemplate;
    Asura_Animation_IK_Chain *pxIKChain;
    Asura_Animation_IK_Chain_LOS *pxIKChainLOS;
    if ((1 & 1) != 0) {
        return;
    }
    uTemplateHash = 0x53B5CA5A;
    pxIKTemplate = Asura_Animation_IK_Template_System::FindTemplate(uTemplateHash);
    if (pxIKTemplate != NULL) {
        pxIKTemplate->SetupIKSolver(&m_xIKSolver, m_pxAnimation);
    }
    pxIKChain = NULL;
    pxIKChainLOS = NULL;
    pxIKChain = m_xIKSolver.FindChain(0x34E30A7);
    if (pxIKChain != NULL) {
        pxIKChainLOS = pxIKChain;
        m_pxAnimation->GetSkin(0u);
        pxIKChainLOS->SetAxesFromRestPose(m_pxAnimation->GetSkin(0u)->BoneRestPose);
        pxIKChainLOS->SetLocalLOSDirection(g_xDownVector.operator-());
        pxIKChainLOS->SetTestAgainstEverything(m_uOwnerGuid);
        pxIKChainLOS->SetLOSFunctor<Sniper2_Vertebrate_AnimationHandler::Sniper2_IK_LOSFunctor>(new Sniper2_Vertebrate_AnimationHandler::Sniper2_IK_LOSFunctor);
        pxIKChainLOS->SetCosMaxAngleOfSurfaceToConsider(0.649999976f);
    }
    pxIKChain = m_xIKSolver.FindChain(0xAA675A72);
    if (pxIKChain != NULL) {
        pxIKChainLOS = pxIKChain;
        m_pxAnimation->GetSkin(0u);
        pxIKChainLOS->SetAxesFromRestPose(m_pxAnimation->GetSkin(0u)->BoneRestPose);
        pxIKChainLOS->SetLocalLOSDirection(g_xDownVector.operator-());
        pxIKChainLOS->SetTestAgainstEverything(m_uOwnerGuid);
        pxIKChainLOS->SetLOSFunctor<Sniper2_Vertebrate_AnimationHandler::Sniper2_IK_LOSFunctor>(new Sniper2_Vertebrate_AnimationHandler::Sniper2_IK_LOSFunctor);
        pxIKChainLOS->SetCosMaxAngleOfSurfaceToConsider(0.649999976f);
    }
    pxIKChain = m_xIKSolver.FindChain(0xFF4C7890);
    if (pxIKChain != NULL) {
        pxIKChainLOS = pxIKChain;
        pxIKChainLOS->SetLocalLOSDirection(g_xDownVector);
        pxIKChainLOS->SetTestAgainstEverything(m_uOwnerGuid);
        pxIKChainLOS->SetLOSFunctor<Sniper2_Vertebrate_AnimationHandler::Sniper2_IK_LOSFunctor>(new Sniper2_Vertebrate_AnimationHandler::Sniper2_IK_LOSFunctor);
        pxIKChainLOS->SetCosMaxAngleOfSurfaceToConsider(0.980000019f);
    }
    pxIKChain = m_xIKSolver.FindChain(0x9605FA3B);
    if (pxIKChain != NULL) {
        pxIKChainLOS = pxIKChain;
        pxIKChainLOS->SetLocalLOSDirection(g_xDownVector);
        pxIKChainLOS->SetTestAgainstEverything(m_uOwnerGuid);
        pxIKChainLOS->SetLOSFunctor<Sniper2_Vertebrate_AnimationHandler::Sniper2_IK_LOSFunctor>(new Sniper2_Vertebrate_AnimationHandler::Sniper2_IK_LOSFunctor);
        pxIKChainLOS->SetCosMaxAngleOfSurfaceToConsider(0.980000019f);
    }
} // pdbx: the closing brace's line entry is line 4165
// pdbx: overlap: the first line entry of Sniper2_Vertebrate_AnimationHandler::SetRagDollAsleep is line 4169, but line 4381 is the first free one
// match: 0x0175B980
// Sniper2_Vertebrate_AnimationHandler::SetRagDollAsleep
void Sniper2_Vertebrate_AnimationHandler::SetRagDollAsleep() const
{
    Asura_Ragdoll_Wrapper *pxRagdollWrapper;
    Asura_Physics_Ragdoll *pxRagdoll;
    pxRagdollWrapper = Asura_Ragdoll_Wrapper::GetRagdollWrapper(m_iRagdollHandle);
    pxRagdoll = NULL;
    if (pxRagdollWrapper != NULL) {
        pxRagdoll = pxRagdollWrapper->GetPhysicsRagdollPointer();
        if (pxRagdoll != NULL) {
            pxRagdoll->Sleep();
        }
    }
} // pdbx: the closing brace's line entry is line 4180
// pdbx: overlap: the first line entry of Sniper2_Vertebrate_AnimationHandler::WakeUpRagDoll is line 4183, but line 4397 is the first free one
// match: 0x0175BA10
// Sniper2_Vertebrate_AnimationHandler::WakeUpRagDoll
void Sniper2_Vertebrate_AnimationHandler::WakeUpRagDoll() const
{
    Asura_Ragdoll_Wrapper *pxRagdollWrapper;
    Asura_Physics_Ragdoll *pxRagdoll;
    pxRagdollWrapper = Asura_Ragdoll_Wrapper::GetRagdollWrapper(m_iRagdollHandle);
    pxRagdoll = NULL;
    if (pxRagdollWrapper != NULL) {
        pxRagdoll = pxRagdollWrapper->GetPhysicsRagdollPointer();
        if (pxRagdoll != NULL) {
            pxRagdoll->WakeUp();
        }
    }
} // pdbx: the closing brace's line entry is line 4194
// pdbx: overlap: the first line entry of Sniper2_Vertebrate_AnimationHandler::IsRagDollAsleep is line 4197, but line 4413 is the first free one
// match: 0x0175BAA0
// Sniper2_Vertebrate_AnimationHandler::IsRagDollAsleep
bool Sniper2_Vertebrate_AnimationHandler::IsRagDollAsleep() const
{
    Asura_Ragdoll_Wrapper *pxRagdollWrapper;
    Asura_Physics_Ragdoll *pxRagdoll;
    pxRagdollWrapper = Asura_Ragdoll_Wrapper::GetRagdollWrapper(m_iRagdollHandle);
    pxRagdoll = NULL;
    if (pxRagdollWrapper != NULL) {
        pxRagdoll = pxRagdollWrapper->GetPhysicsRagdollPointer();
        if (pxRagdoll != NULL) {
            return pxRagdoll->IsAsleep();
        }
    }
    return false;
} // pdbx: the closing brace's line entry is line 4209
// pdbx: overlap: the first line entry of Sniper2_Vertebrate_AnimationHandler::GetIdleGroup is line 4212, but line 4430 is the first free one
// match: 0x0175BB30
// Sniper2_Vertebrate_AnimationHandler::GetIdleGroup
Asura_AnimationController_Group *Sniper2_Vertebrate_AnimationHandler::GetIdleGroup()
{
    int iIdleIndex;
    iIdleIndex = -1;
    if (m_eCurrentSpeedGroupSlow == SNIPER2_MOVESPEED_BEGIN) {
        iIdleIndex = 0;
    } else {
        if (m_eCurrentSpeedGroupFast == SNIPER2_MOVESPEED_BEGIN) {
            iIdleIndex = 1;
        }
    }
    if (iIdleIndex >= 0) {
        return m_pxAnimation->GetControllerGroupFromHash(m_auSpeedAACGHash[iIdleIndex]);
    }
    return NULL;
} // pdbx: the closing brace's line entry is line 4231
// pdbx: overlap: the first line entry of Sniper2_Vertebrate_AnimationHandler::Sniper2_IK_LOSFunctor::ShouldIgnore is line 4234, but line 4449 is the first free one
// match: 0x0175BBE0
// Sniper2_Vertebrate_AnimationHandler::Sniper2_IK_LOSFunctor::ShouldIgnore
bool Sniper2_Vertebrate_AnimationHandler::Sniper2_IK_LOSFunctor::ShouldIgnore(const unsigned int uGuid, const Asura_Entity_Renderable &xEntity) const
{
    // pdbx: partial lift (7 of 10 instructions unrecognised)
    // unrec +0x0026: mov ecx, dword ptr [eax + 4]
    // unrec +0x0029: mov edx, dword ptr [ecx + 4]
    // unrec +0x002F: lea ecx, [eax + edx + 4]
    // unrec +0x0033: call 0xb249d4
    // unrec +0x003A: cmp dword ptr [ebp + 8], eax
    // unrec +0x003D: sete cl
    // unrec +0x0040: mov al, cl
} // pdbx: the closing brace's line entry is line 4236
// pdbx: overlap: the first line entry of Sniper2_Vertebrate_AnimationHandler::Sniper2_IK_LOSFunctor::TestRay is line 4239, but line 4463 is the first free one
// match: 0x0175BC50
// Sniper2_Vertebrate_AnimationHandler::Sniper2_IK_LOSFunctor::TestRay
bool Sniper2_Vertebrate_AnimationHandler::Sniper2_IK_LOSFunctor::TestRay(Asura_Entity_Renderable &xEntity, const Asura_LOS_InputData &xInputData)
{
    // pdbx: partial lift (12 of 65 instructions unrecognised)
    bool bDoTest;
    const Sniper2_ClientEntity_Actor *pxActor;
    ASURA_ASSERT(m_pxOutData, "Output data not set");
    if (m_pxOutData != NULL) {
        bDoTest = true;
        if (bDoTest) {
            // unrec +0x0086: mov ecx, dword ptr [eax + 4]
            // unrec +0x0089: mov edx, dword ptr [ecx + 4]
            // unrec +0x008F: lea ecx, [eax + edx + 4]
            // unrec +0x0093: call 0xb249d4
            // unrec +0x0098: push eax
            // unrec +0x0099: call 0xafacec
            // unrec +0x00A1: mov dword ptr [ebp - 0x20], eax
            if (pxActor != NULL) {
                // unrec +0x00AD: mov ecx, dword ptr [eax + 4]
                // unrec +0x00B0: mov edx, dword ptr [ecx + 8]
                // unrec +0x00B6: lea ecx, [eax + edx + 4]
                // unrec +0x00BA: call 0xb040d5
                // unrec +0x00BF: mov byte ptr [ebp - 0x11], al
            }
        }
        if (bDoTest) {
            return xEntity.LOSTest(&xInputData, m_pxOutData);
        }
    }
    return false;
} // pdbx: the closing brace's line entry is line 4267
// pdbx: overlap: the first line entry of Sniper2_Vertebrate_AnimationHandler::EnableFacialAnimation is line 4277, but line 4496 is the first free one
// match: 0x0175BDA0
// Sniper2_Vertebrate_AnimationHandler::EnableFacialAnimation
void Sniper2_Vertebrate_AnimationHandler::EnableFacialAnimation()
{
    // pdbx: partial lift (3 of 59 instructions unrecognised)
    const unsigned int uFaceHash;
    if (m_pxFacialAnimationHandler == NULL) {
        uFaceHash = m_xOwnerActor.GetFaceHash();
        if (uFaceHash != 0u) {
            m_pxFacialAnimationHandler = new Asura_FacialAnimation_AnimationHandler_PhysicalObject(m_uOwnerGuid, uFaceHash, "FacialAnimation", 128u, 0u);
            m_pxFacialAnimationHandler->SetActive(true);
            // unrec +0x00DF: push ecx
            // unrec +0x00E0: fstp dword ptr [esp]
            // unrec +0x00EC: call 0xb03658
            Asura_FacialAnimation_System::AddAnimationHandler(m_uOwnerGuid, m_pxFacialAnimationHandler);
        }
    }
} // pdbx: the closing brace's line entry is line 4290
// pdbx: overlap: the first line entry of Sniper2_Vertebrate_AnimationHandler::DisableFacialAnimation is line 4302, but line 4515 is the first free one
// match: 0x0175BFE0
// Sniper2_Vertebrate_AnimationHandler::DisableFacialAnimation
void Sniper2_Vertebrate_AnimationHandler::DisableFacialAnimation()
{
    // pdbx: partial lift (1 of 29 instructions unrecognised)
    if (m_pxFacialAnimationHandler != NULL) {
        Asura_FacialAnimation_System::RemoveAnimationHandler(m_uOwnerGuid);
        if (m_pxFacialAnimationHandler != NULL) {
            m_pxFacialAnimationHandler->~Asura_FacialAnimation_AnimationHandler();
            // unrec +0x007F: mov dword ptr [ebp - 0xe8], eax
        } else {
        }
        m_pxFacialAnimationHandler = NULL;
    }
} // pdbx: the closing brace's line entry is line 4310
// pdbx: overlap: the first line entry of Sniper2_Vertebrate_AnimationHandler::GetNewAimingState is line 4318, but line 4531 is the first free one
// match: 0x0175C0C0
// Sniper2_Vertebrate_AnimationHandler::GetNewAimingState
Sniper2_AimingState Sniper2_Vertebrate_AnimationHandler::GetNewAimingState() const
{
    // pdbx: partial lift (7 of 168 instructions unrecognised)
    Sniper2_AimingState eAimingState;
    eAimingState = SNIPER2_AIM_LOW;
    if (m_xOwnerActor.IsAIActor()) {
        if (m_xOwnerActor.IsInitiallyAlerted()) {
            eAimingState = SNIPER2_AIM_LOW;
        } else {
            if (m_xOwnerActor.GetCurrentAlertState() <= 3u) {
                // unrec +0x00A8: jmp dword ptr [ecx*4 + 0x175c318]
                if (!m_xOwnerActor.IsMounted()) {
                    eAimingState = SNIPER2_AIM_NEUTRAL;
                }
                // unrec +0x00C8: jmp 0x175c21d
                // unrec +0x00F5: and ecx, 0xfffffffe
                // unrec +0x00F8: add ecx, 2
                // unrec +0x00FB: mov dword ptr [ebp - 0x14], ecx
                // unrec +0x00FE: jmp 0x175c21d
                if (!m_xOwnerActor.IsAiming()) {
                    if (AreAnyFlinchPlaying()) {
                        if (!m_xOwnerActor.IsMounted()) {
                            eAimingState = SNIPER2_AIM_NEUTRAL;
                        }
                    }
                    if (m_xOwnerActor.IsIncapacitated()) {
                        eAimingState = SNIPER2_AIM_NEUTRAL;
                    }
                    // unrec +0x01B4: jmp 0x175c2ff
                    if (m_xOwnerActor.IsAiming()) {
                        eAimingState = SNIPER2_AIMINGSTATE_BEGIN;
                    }
                    if (m_xOwnerActor.IsIncapacitated()) {
                        if (m_xOwnerActor.IsWeaponHolstered()) {
                            eAimingState = SNIPER2_AIM_NEUTRAL;
                        }
                    }
                }
            }
        }
    }
    return eAimingState;
} // pdbx: the closing brace's line entry is line 4402
// pdbx: overlap: the first line entry of Sniper2_Vertebrate_AnimationHandler::GetNewMovementState is line 4405, but line 4577 is the first free one
// match: 0x0175C3D0
// Sniper2_Vertebrate_AnimationHandler::GetNewMovementState
Sniper2_MovementState Sniper2_Vertebrate_AnimationHandler::GetNewMovementState() const
{
    // pdbx: partial lift (1 of 175 instructions unrecognised)
    Sniper2_MovementState eMovementState;
    Sniper2_ActorStance eStance;
    eStance = m_xOwnerActor.GetStance(true);
    eMovementState = SNIPER2_MOVESTATE_BEGIN;
    if (eStance == SNIPER2_INCAPACITATED) {
        eMovementState = SNIPER2_MOVESTATE_INCAPACITATED;
    } else {
        if (m_xOwnerActor.IsCarryingBody()) {
            eMovementState = SNIPER2_MOVESTATE_CARRY_BODY;
        } else {
            if (m_xOwnerActor.IsBeingCarried()) {
                eMovementState = SNIPER2_MOVESTATE_BEING_CARRIED;
            } else {
                if (m_xOwnerActor.IsInCover(false)) {
                    if (!m_xOwnerActor.IsEmergedFromCover()) {
                        if (!m_xOwnerActor.IsBeginningEnterCover()) {
                            if (!m_xOwnerActor.IsFinishingExitCover()) {
                                if (m_xOwnerActor.IsFacingRightInCover()) {
                                    eMovementState = SNIPER2_MOVESTATE_COVER_RIGHT;
                                } else {
                                }
                            } else {
                                if (!m_xOwnerActor.IsEmergedFromCover()) {
                                    if (eStance == SNIPER2_CROUCH) {
                                        eMovementState = SNIPER2_MOVESTATE_CROUCH;
                                        if (!m_xOwnerActor.GetMovementSpeed()) {
                                            if (!m_xOwnerActor.IsAimingOverLedge()) {
                                                if (!m_xOwnerActor.IsEmergedFromCover()) {
                                                    if (m_xOwnerActor.GetGroundType() == Sniper2_Actor_PhysicsObjectHandler::GT_ON_STAIRS) {
                                                        eMovementState = SNIPER2_MOVESTATE_CROUCH_HIGH;
                                                    }
                                                }
                                                // unrec +0x0193: jmp 0x175c629
                                                if (eStance == SNIPER2_PRONE) {
                                                    eMovementState = SNIPER2_MOVESTATE_PRONE;
                                                } else {
                                                    if (m_xOwnerActor.IsAIActor()) {
                                                        if (!m_xOwnerActor.IsMounted()) {
                                                            if (!m_xOwnerActor.GetCurrentAlertState()) {
                                                                if (m_xOwnerActor.GetMovementSpeed() != SNIPER2_MOVESPEED_SLOW) {
                                                                    if (!m_xOwnerActor.GetMovementSpeed()) {
                                                                        eMovementState = SNIPER2_MOVESTATE_PATROL;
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
    return eMovementState;
} // pdbx: the closing brace's line entry is line 4462
// pdbx: overlap: the first line entry of Sniper2_Vertebrate_AnimationHandler::StartTransitionMove is line 4473, but line 4644 is the first free one
// match: 0x0175C740
// Sniper2_Vertebrate_AnimationHandler::StartTransitionMove
bool Sniper2_Vertebrate_AnimationHandler::StartTransitionMove(const Asura_Blueprint *pxMovesBP, const Sniper2_Actor_AnimStateData *pxTestData, float fTargetAngle, Sniper2_MovementSpeed eTargetSpeed, bool bIsCurrentState)
{
    // pdbx: partial lift (68 of 482 instructions unrecognised)
    unsigned int uCurrentSpeedIndex;
    unsigned int uAnimIndex;
    unsigned int uMoveParamHash;
    unsigned int uForcedRegion;
    unsigned int uNumInRegions;
    int iLastRegionIndex;
    int aiInRegion[2];
    int iCurrentRegionIndex;
    bool bInTweenRegion[2];
    unsigned int uNextRegionIndex;
    int aiInRegionACWAnimIndex[2];
    float afInRegionParametric[2];
    unsigned int uRegionIndexItr;
    unsigned int uRegionItr;
    const Sniper2_Actor_AnimStateData_Directional_Region *pxRegion;
    unsigned int uAnimItr;
    float fParametric;
    static unsigned char ucIgnore;
    const bool bSetupOK;
    char acIndexBuffer[3];
    unsigned int uMoveAnimHash;
    unsigned int uHighHash;
    Asura_Message *pxMessage;
    Sniper2_Msg_Move_MovementStateTransition_Start *pxData;
    if (pxMovesBP != NULL) {
        if (pxTestData == NULL) {
            return false;
        }
        uMoveParamHash = 0u;
        uForcedRegion = 0u;
        uAnimIndex = 0u;
        uCurrentSpeedIndex = m_fSpeedParametric >= 0.5f;
        if (pxTestData->GetNumBlendRegions() > 0) {
            uNumInRegions = 0u;
            iCurrentRegionIndex = -1;
            iLastRegionIndex = -1;
            uRegionIndexItr = 0u;
            for (; uRegionIndexItr < 2u; uRegionIndexItr = uRegionIndexItr + 1) {
                // unrec +0x00D8: mov dword ptr [ebp + eax*4 - 0x6c], 0xffffffff
                // unrec +0x00E6: mov dword ptr [ebp + eax*4 - 0x7c], 0xffffffff
                // unrec +0x00FC: movss dword ptr [ebp + eax*4 - 0x8c], xmm0
                // unrec +0x010B: mov byte ptr [ebp + eax - 0x98], 0
            }
            uRegionItr = 0u;
            for (; uRegionItr < pxTestData->GetNumBlendRegions() && uNumInRegions < 2u; uRegionItr = uRegionItr + 1) {
                pxRegion = pxTestData->GetBlendRegion(uRegionItr);
                if (pxRegion != NULL) {
                    if (pxRegion->GetNumAnims() > 1u) {
                        // unrec +0x01BC: push ecx
                        // unrec +0x01BD: fstp dword ptr [esp]
                        // unrec +0x01CD: push ecx
                        // unrec +0x01CE: fstp dword ptr [esp]
                        // unrec +0x01D8: call 0xaeedca
                        // unrec +0x01E0: movzx eax, al
                        // unrec +0x01E3: test eax, eax
                        // unrec +0x01E5: je 0x175ca53
                        // unrec +0x01F8: push ecx
                        // unrec +0x01F9: fstp dword ptr [esp]
                        // unrec +0x0207: push ecx
                        // unrec +0x0208: fstp dword ptr [esp]
                        // unrec +0x0212: call 0xaeedca
                        // unrec +0x021D: mov byte ptr [ebp + ecx - 0x98], al
                        if (m_auCurrentAnimBlendRegion[uCurrentSpeedIndex] == uRegionItr) {
                            iCurrentRegionIndex = uNumInRegions;
                        }
                        if (m_auLastAnimBlendRegion[uCurrentSpeedIndex] == uRegionItr) {
                            iLastRegionIndex = uNumInRegions;
                        }
                        // unrec +0x0263: mov dword ptr [ebp + eax*4 - 0x6c], ecx
                        uAnimItr = 1u;
                        for (; uAnimItr < pxRegion->GetNumAnims(); uAnimItr = uAnimItr + 1) {
                            // unrec +0x02AE: push ecx
                            // unrec +0x02AF: fstp dword ptr [esp]
                            // unrec +0x02C7: push ecx
                            // unrec +0x02C8: fstp dword ptr [esp]
                            // unrec +0x02D2: call 0xaeedca
                            // unrec +0x02DA: movzx eax, al
                            // unrec +0x02DD: test eax, eax
                            // unrec +0x02DF: je 0x175ca45
                            // unrec +0x02ED: mov dword ptr [ebp + ecx*4 - 0x7c], eax
                            // unrec +0x02FC: movss dword ptr [ebp + eax*4 - 0x8c], xmm0
                        }
                        uNumInRegions = uNumInRegions + 1;
                    }
                }
            }
            ASURA_ASSERT((!bInTweenRegion[0] || !bInTweenRegion[1]), "Can't be in two tween regions at one, error in movement template blueprint");
            AsuraAssert_CheckForInitialise();
            if (ucIgnore != g_ucAssertIgnoreCounter && uNumInRegions != 1u && uNumInRegions != 2u) {
                bSetupOK = Asura_AssertfSetup("c:\\sourcecode\\asura_root\\project\\sniperv2\\game\\independent\\actor\\vertebrates\\sniper2_vertebrate_animationhandler.cpp", 4473 + 77, "(uNumInRegions == 1) || (uNumInRegions == 2)", &ucIgnore);
                if (bSetupOK) {
                    // unrec +0x03D5: fstp qword ptr [esp]
                    // unrec +0x03E8: call 0xaff8c8
                    // unrec +0x03F0: movzx eax, al
                    // unrec +0x03F3: test eax, eax
                    // unrec +0x03F5: je 0x175cb38
                    // unrec +0x03F7: int3
                }
            }
            // unrec +0x03F8: movzx eax, byte ptr [ebp - 0x97]
            // unrec +0x03FF: neg eax
            // unrec +0x0401: sbb eax, eax
            // unrec +0x0403: neg eax
            // unrec +0x0405: mov dword ptr [ebp - 0xec], eax
            if (bIsCurrentState && !bInTweenRegion[0]) {
                // unrec +0x041E: movzx eax, byte ptr [ebp - 0x97]
                // unrec +0x0425: test eax, eax
                // unrec +0x0427: jne 0x175cb78
                if (iCurrentRegionIndex >= 0) {
                    uNextRegionIndex = iCurrentRegionIndex;
                }
            }
            // unrec +0x043E: mov ecx, dword ptr [ebp + eax*4 - 0x6c]
            // unrec +0x0442: mov dword ptr [ebp - 0x20], ecx
            // unrec +0x044B: mov ecx, dword ptr [ebp + eax*4 - 0x7c]
            // unrec +0x044F: mov dword ptr [ebp - 0x2c], ecx
            if (bIsCurrentState) {
                if (uForcedRegion != m_auCurrentAnimBlendRegion[uCurrentSpeedIndex]) {
                    uMoveParamHash = Asura_ConcatenateHashID(0x316660, Sniper2_Actor_AnimStateData::GetStateText(eTargetSpeed));
                    uMoveParamHash = Asura_ConcatenateHashID(uMoveParamHash, szTRANSITION_MOVE_REGION_EXTENSION);
                    Asura_PrintfToBfr(&acIndexBuffer, "%02d", 3u, true, uForcedRegion + 1);
                    uMoveParamHash = Asura_ConcatenateHashID(uMoveParamHash, &acIndexBuffer);
                    uMoveParamHash = Asura_ConcatenateHashID(uMoveParamHash, szTRANSITION_MOVE_ANIM_EXTENSION);
                    Asura_PrintfToBfr(&acIndexBuffer, "%02d", 3u, true, uAnimIndex + 1);
                    uMoveParamHash = Asura_ConcatenateHashID(uMoveParamHash, &acIndexBuffer);
                }
                // unrec +0x0521: jmp 0x175cc88
                if (!bIsCurrentState) {
                    uMoveParamHash = Asura_ConcatenateHashID(0x316660, Sniper2_Actor_AnimStateData::GetStateText(eTargetSpeed));
                }
                if (uMoveParamHash != 0u) {
                    uMoveAnimHash = 0u;
                    if (GetNewMovementState() == SNIPER2_MOVESTATE_CROUCH_HIGH) {
                        uHighHash = uMoveParamHash;
                        uHighHash = Asura_ConcatenateHashID(uMoveParamHash, szHIGH);
                        uMoveAnimHash = pxMovesBP->GetParameterAsHash(uHighHash, 0u);
                    }
                    if (uMoveAnimHash == 0u) {
                        uMoveAnimHash = pxMovesBP->GetParameterAsHash(uMoveParamHash, 0u);
                    }
                    if (uMoveAnimHash != 0u) {
                        pxMessage = Asura_Network::CreateMessage(186, 36u, 0, NULL);
                        if (pxMessage != NULL) {
                            pxData = pxMessage->GetData();
                            pxData->ClearFlags();
                            pxData->SetMoveID(Sniper2_Move_MovementStateTransition::GetStaticHash());
                            pxData->SetAnimHash(uMoveAnimHash);
                            pxData->SetTargetMovementHeading(fTargetAngle);
                            pxData->SetTargetMovementSpeed(eTargetSpeed);
                            pxData->SetHoldAnimAimingState(GetNewAimingState());
                            pxData->SetHoldAnimMovementState(GetNewMovementState());
                            pxData->SetHoldAnimRegion(uForcedRegion);
                            pxData->SetHoldAnimIndex(uAnimIndex);
                            // unrec +0x06A9: mov eax, dword ptr [edx + 4]
                            // unrec +0x06AC: mov ecx, dword ptr [eax + 4]
                            // unrec +0x06B5: lea ecx, [edx + ecx + 4]
                            // unrec +0x06B9: call 0xb249d4
                            // unrec +0x06BE: push eax
                            // unrec +0x06C5: call 0xb19c23
                            // unrec +0x06DC: mov eax, dword ptr [edx + 4]
                            // unrec +0x06DF: mov ecx, dword ptr [eax + 4]
                            // unrec +0x06E8: lea ecx, [edx + ecx + 4]
                            // unrec +0x06EC: call 0xb249d4
                            // unrec +0x06F1: push eax
                            // unrec +0x06F8: call 0xafd9ec
                            // unrec +0x0718: mov ecx, dword ptr [eax + 4]
                            // unrec +0x071B: mov edx, dword ptr [ecx + 4]
                            // unrec +0x0724: lea ecx, [eax + edx + 4]
                            // unrec +0x072E: mov eax, dword ptr [edx + 4]
                            // unrec +0x0731: mov edx, dword ptr [eax + 4]
                            // unrec +0x073A: mov edx, dword ptr [eax + edx + 4]
                            // unrec +0x073E: mov eax, dword ptr [edx + 0x10]
                            // unrec +0x0741: call eax
                            Asura_Network::DestroyMessage(pxMessage);
                        }
                        SetMoveForcedRegion(uForcedRegion);
                        return true;
                    }
                }
            }
        }
    }
    return false;
} // pdbx: the closing brace's line entry is line 4643
// pdbx: overlap: the first line entry of Sniper2_Vertebrate_AnimationHandler::UpdateCanPlaySoundsFlags is line 4647, but line 4834 is the first free one
// match: 0x0175D3D0
// Sniper2_Vertebrate_AnimationHandler::UpdateCanPlaySoundsFlags
void Sniper2_Vertebrate_AnimationHandler::UpdateCanPlaySoundsFlags()
{
    // pdbx: partial lift (12 of 40 instructions unrecognised)
    unsigned int u;
    unsigned int v;
    Asura_AnimationController_Animation *pxAACA;
    u = 0u;
    for (; u < 2u; u = u + 1) {
        v = 0u;
        for (; v < 2u; v = v + 1) {
            // unrec +0x0059: lea edx, [ecx + eax*8 + 0x90]
            // unrec +0x0063: mov ecx, dword ptr [edx + eax*4]
            // unrec +0x0066: push ecx
            // unrec +0x006D: call 0xb1d58a
            // unrec +0x0072: mov dword ptr [ebp - 0x2c], eax
            if (pxAACA != NULL) {
                // unrec +0x0081: lea edx, [ecx + eax*8 + 0x90]
                // unrec +0x008E: mov edx, dword ptr [edx + eax*4]
                // unrec +0x0091: cmp edx, dword ptr [ecx + 0xb0]
                // unrec +0x0097: sete al
                // unrec +0x009A: movzx ecx, al
                // unrec +0x009D: push ecx
                // unrec +0x00A1: call 0xb07b1d
            }
        }
    }
} // pdbx: the closing brace's line entry is line 4660
// pdbx: overlap: the first line entry of Sniper2_Vertebrate_AnimationHandler::PlayVehiclePassengerFlinch is line 4663, but line 4864 is the first free one
// match: 0x0175D520
// Sniper2_Vertebrate_AnimationHandler::PlayVehiclePassengerFlinch
void Sniper2_Vertebrate_AnimationHandler::PlayVehiclePassengerFlinch(unsigned int uTorsoFlinchAnimHash, unsigned int uHeadFlinchAnimHashID)
{
    Asura_AnimationController_Animation *pxTorsoAnim;
    Asura_AnimationBlend *pxHeadAnimBlend;
    Asura_AnimationController_Animation *pxHeadAnim;
    Asura_AnimationBlend *pxTorsoAnimBlend;
    pxTorsoAnimBlend = new Asura_AnimationBlend(1.0f);
    pxHeadAnimBlend = new Asura_AnimationBlend(1.0f);
    pxTorsoAnim = m_pxAnimation->CreateControllerAnimation(0x80007, 0u, uTorsoFlinchAnimHash, pxTorsoAnimBlend, NULL);
    if (pxTorsoAnim != NULL) {
        pxTorsoAnim->Play();
    }
    pxHeadAnim = m_pxAnimation->CreateControllerAnimation(0x80007, 0u, uHeadFlinchAnimHashID, pxHeadAnimBlend, NULL);
    if (pxHeadAnim != NULL) {
        pxHeadAnim->Play();
    }
} // pdbx: the closing brace's line entry is line 4678
// pdbx: overlap: the first line entry of Sniper2_AnimState_Controller::Sniper2_AnimState_Controller is line 4692, but line 4884 is the first free one
// match: 0x0175D6B0
// Sniper2_AnimState_Controller::Sniper2_AnimState_Controller
Sniper2_AnimState_Controller::Sniper2_AnimState_Controller()
    : m_uPriority(0u), m_pxBlendToPreviousController(NULL), m_pxBlendToNextController(NULL), m_uBaseFlags(0u), m_uSubclassFlags(0u)
{
} // pdbx: the closing brace's line entry is line 4693
// pdbx: overlap: the first line entry of Sniper2_AnimState_Controller::~Sniper2_AnimState_Controller is line 4696, but line 4891 is the first free one
// match: 0x0175D7B0
// Sniper2_AnimState_Controller::~Sniper2_AnimState_Controller
Sniper2_AnimState_Controller::~Sniper2_AnimState_Controller()
{
    // pdbx: partial lift (1 of 49 instructions unrecognised)
    Sniper2_AnimState_Blend *pxBlend;
    Sniper2_AnimState_Controller *pxNextController;
    pxBlend = m_pxBlendToNextController;
    while (pxBlend != NULL) {
        pxNextController = pxBlend->m_pxNextController;
        if (pxBlend != NULL) {
        } else {
        }
        pxBlend = NULL;
        if (pxNextController != NULL) {
            pxBlend = pxNextController->m_pxBlendToNextController;
            pxNextController->m_pxBlendToNextController = NULL;
            if (pxNextController != NULL) {
                pxNextController->~Sniper2_AnimState_Controller();
                // unrec +0x00E0: mov dword ptr [ebp - 0x118], eax
            } else {
            }
        }
    }
} // pdbx: the closing brace's line entry is line 4712
// pdbx: overlap: the first line entry of Sniper2_AnimState_Controller::Pack is line 4717, but line 4917 is the first free one
// match: 0x0175D9B0
// Sniper2_AnimState_Controller::Pack
bool Sniper2_AnimState_Controller::Pack(Asura_BitPacker &xBitPacker) const
{
    Sniper2_Compression::PackUIntBits(xBitPacker, m_uBaseFlags, 4u);
    Sniper2_Compression::PackUIntBits(xBitPacker, m_uSubclassFlags, GetSubclassFlagBits());
    Sniper2_Compression::PackAnimControllerPriority(xBitPacker, m_uPriority);
    return xBitPacker.HasOverflowed() == 0;
} // pdbx: the closing brace's line entry is line 4723
// pdbx: overlap: the first line entry of Sniper2_AnimState_Controller::Unpack is line 4726, but line 4927 is the first free one
// match: 0x0175DA80
// Sniper2_AnimState_Controller::Unpack
void Sniper2_AnimState_Controller::Unpack(Asura_BitUnpacker &xBitUnpacker)
{
    Sniper2_Compression::UnpackUIntBits(xBitUnpacker, m_uBaseFlags, 4u);
    Sniper2_Compression::UnpackUIntBits(xBitUnpacker, m_uSubclassFlags, GetSubclassFlagBits());
    Sniper2_Compression::UnpackAnimControllerPriority(xBitUnpacker, m_uPriority);
} // pdbx: the closing brace's line entry is line 4730
// pdbx: overlap: the first line entry of Sniper2_AnimState_Controller::StoreController is line 4733, but line 4936 is the first free one
// match: 0x0175DB30
// Sniper2_AnimState_Controller::StoreController
void Sniper2_AnimState_Controller::StoreController(const Asura_AnimationController *pxController)
{
    unsigned int uFlags;
    m_uPriority = pxController->GetPriority();
    uFlags = pxController->GetControllerFlags();
    m_uBaseFlags = uFlags & 15;
    m_uSubclassFlags = uFlags >> 16;
} // pdbx: the closing brace's line entry is line 4738
// pdbx: overlap: the first line entry of Sniper2_AnimState_Controller::GetControllerFlags is line 4741, but line 4947 is the first free one
// match: 0x0175DBC0
// Sniper2_AnimState_Controller::GetControllerFlags
unsigned int Sniper2_AnimState_Controller::GetControllerFlags() const
{
    unsigned int uFlags;
    uFlags = m_uSubclassFlags << 16;
    uFlags = uFlags | m_uBaseFlags;
    uFlags = uFlags | 4;
    return uFlags;
} // pdbx: the closing brace's line entry is line 4747
// pdbx: overlap: the first line entry of Sniper2_AnimState_ControllerAnimation::Sniper2_AnimState_ControllerAnimation is line 4758, but line 4958 is the first free one
// match: 0x0175DC30
// Sniper2_AnimState_ControllerAnimation::Sniper2_AnimState_ControllerAnimation
Sniper2_AnimState_ControllerAnimation::Sniper2_AnimState_ControllerAnimation()
    : m_uAnimHash(0u)
{
    m_fDuration = 1.0f;
    m_fParametricStartTime = 0.0f;
    m_fParametricEndTime = 1.0f;
    m_fParametricTimer = 0.0f;
    m_bPlaying = false;
    m_bPaused = false;
    m_bFinished = false;
} // pdbx: the closing brace's line entry is line 4759
// pdbx: overlap: the first line entry of Sniper2_AnimState_ControllerAnimation::StoreAnimation is line 4762, but line 4972 is the first free one
// match: 0x0175DE60
// Sniper2_AnimState_ControllerAnimation::StoreAnimation
void Sniper2_AnimState_ControllerAnimation::StoreAnimation(const Asura_AnimationController_Animation *pxControllerAnim)
{
    m_uAnimHash = pxControllerAnim->GetAnimationHash();
    m_fDuration = pxControllerAnim->GetDuration();
    m_fParametricStartTime = pxControllerAnim->GetParametricStartTime();
    m_fParametricEndTime = pxControllerAnim->GetParametricEndTime();
    m_fParametricTimer = pxControllerAnim->GetParametricTimer();
    m_bPlaying = pxControllerAnim->IsPlaying();
    m_bPaused = pxControllerAnim->IsPaused();
    m_bFinished = pxControllerAnim->IsFinished();
    StoreController(pxControllerAnim);
} // pdbx: the closing brace's line entry is line 4776
// pdbx: overlap: the first line entry of Sniper2_AnimState_ControllerAnimation::CreateAnimation is line 4781, but line 4987 is the first free one
// match: 0x0175DFA0
// Sniper2_AnimState_ControllerAnimation::CreateAnimation
void Sniper2_AnimState_ControllerAnimation::CreateAnimation(Asura_Animation *pxParentAnim, Asura_AnimationBlend *pxBlendToPrevious, Asura_AnimationController_Group *pxParentGroup) const
{
    // pdbx: partial lift (1 of 94 instructions unrecognised)
    unsigned int uFlags;
    Asura_AnimationController_Animation *pxAnimController;
    if (m_uAnimHash == 0u) {
        if (pxBlendToPrevious != NULL) {
            pxBlendToPrevious->~Asura_AnimationBlend();
            // unrec +0x0067: mov dword ptr [ebp - 0x100], eax
        } else {
        }
        return;
    }
    uFlags = GetControllerFlags();
    pxAnimController = pxParentAnim->CreateControllerAnimation(m_uAnimHash, uFlags, m_uPriority, m_uAnimHash, pxBlendToPrevious, pxParentGroup);
    if (pxAnimController != NULL) {
        if (m_fDuration > 0.0f) {
            pxAnimController->SetDuration(m_fDuration);
        }
        pxAnimController->SetParametricStartTime(m_fParametricStartTime);
        pxAnimController->SetParametricEndTime(m_fParametricEndTime);
        pxAnimController->SetParametricTimer(m_fParametricTimer, true);
        if (m_bPlaying) {
            pxAnimController->Play();
            return;
        }
        if (m_bPaused) {
            pxAnimController->Pause();
            return;
        }
        if (m_bFinished) {
            pxAnimController->Stop();
        }
    }
} // pdbx: the closing brace's line entry is line 4818
// pdbx: overlap: the first line entry of Sniper2_AnimState_ControllerAnimation::Pack is line 4821, but line 5025 is the first free one
// match: 0x0175E170
// Sniper2_AnimState_ControllerAnimation::Pack
bool Sniper2_AnimState_ControllerAnimation::Pack(Asura_BitPacker &xBitPacker) const
{
    bool bSuccess;
    bSuccess = Sniper2_AnimState_Controller::Pack(xBitPacker);
    if (bSuccess) {
        Sniper2_Compression::PackHashID(xBitPacker, m_uAnimHash);
        Sniper2_Compression::PackAnimDuration(xBitPacker, m_fDuration);
        Sniper2_Compression::PackParametricFloat(xBitPacker, m_fParametricStartTime);
        Sniper2_Compression::PackParametricFloat(xBitPacker, m_fParametricEndTime);
        Sniper2_Compression::PackParametricFloat(xBitPacker, m_fParametricTimer);
        Sniper2_Compression::PackBool(xBitPacker, m_bPlaying);
        Sniper2_Compression::PackBool(xBitPacker, m_bPaused);
        Sniper2_Compression::PackBool(xBitPacker, m_bFinished);
    }
    if (bSuccess) {
    }
    return !xBitPacker.HasOverflowed();
} // pdbx: the closing brace's line entry is line 4840
// pdbx: overlap: the first line entry of Sniper2_AnimState_ControllerAnimation::Unpack is line 4843, but line 5046 is the first free one
// match: 0x0175E2F0
// Sniper2_AnimState_ControllerAnimation::Unpack
void Sniper2_AnimState_ControllerAnimation::Unpack(Asura_BitUnpacker &xBitUnpacker)
{
    Sniper2_AnimState_Controller::Unpack(xBitUnpacker);
    Sniper2_Compression::UnpackHashID(xBitUnpacker, m_uAnimHash);
    Sniper2_Compression::UnpackAnimDuration(xBitUnpacker, m_fDuration);
    Sniper2_Compression::UnpackParametricFloat(xBitUnpacker, m_fParametricStartTime);
    Sniper2_Compression::UnpackParametricFloat(xBitUnpacker, m_fParametricEndTime);
    Sniper2_Compression::UnpackParametricFloat(xBitUnpacker, m_fParametricTimer);
    Sniper2_Compression::UnpackBool(xBitUnpacker, m_bPlaying);
    Sniper2_Compression::UnpackBool(xBitUnpacker, m_bPaused);
    Sniper2_Compression::UnpackBool(xBitUnpacker, m_bFinished);
} // pdbx: the closing brace's line entry is line 4857
// pdbx: overlap: the first line entry of Sniper2_AnimState_ControllerGroup::Sniper2_AnimState_ControllerGroup is line 4862, but line 5061 is the first free one
// match: 0x0175E410
// Sniper2_AnimState_ControllerGroup::Sniper2_AnimState_ControllerGroup
Sniper2_AnimState_ControllerGroup::Sniper2_AnimState_ControllerGroup()
    : m_uNumChildControllers(0u), m_pxFirstChildController(NULL)
{
} // pdbx: the closing brace's line entry is line 4863
// pdbx: overlap: the first line entry of Sniper2_AnimState_ControllerGroup::~Sniper2_AnimState_ControllerGroup is line 4866, but line 5068 is the first free one
// match: 0x0175E580
// Sniper2_AnimState_ControllerGroup::~Sniper2_AnimState_ControllerGroup
Sniper2_AnimState_ControllerGroup::~Sniper2_AnimState_ControllerGroup()
{
    // pdbx: partial lift (1 of 23 instructions unrecognised)
    if (m_pxFirstChildController != NULL) {
        m_pxFirstChildController->~Sniper2_AnimState_Controller();
        // unrec +0x006A: mov dword ptr [ebp - 0xe8], eax
    } else {
    }
} // pdbx: the closing brace's line entry is line 4868
// pdbx: overlap: the first line entry of Sniper2_AnimState_ControllerGroup::StoreGroup is line 4872, but line 5080 is the first free one
// match: 0x0175E640
// Sniper2_AnimState_ControllerGroup::StoreGroup
void Sniper2_AnimState_ControllerGroup::StoreGroup(const Asura_AnimationController_Group *pxControllerGroup, const Asura_Animation *pxParentAnim)
{
    const Asura_AnimationBlend *pxBlend;
    const Asura_AnimationController *pxNextController;
    Sniper2_AnimState_Controller *pxPreviousControllerState;
    unsigned int u;
    Sniper2_AnimState_Blend *pxNewBlendState;
    bool bIsGroup;
    Sniper2_AnimState_Controller *pxNewControllerState;
    Sniper2_AnimState_ControllerGroup *pxGroup;
    Sniper2_AnimState_ControllerAnimation *pxAnim;
    m_uNumChildControllers = pxControllerGroup->GetNumChildControllers();
    pxBlend = NULL;
    pxNextController = pxControllerGroup->GetFirstChildController();
    pxPreviousControllerState = NULL;
    u = 0u;
    for (; u < m_uNumChildControllers; u = u + 1) {
        pxNewBlendState = NULL;
        if (pxBlend != NULL) {
            pxNewBlendState = new Sniper2_AnimState_Blend;
            pxNewBlendState->StoreBlend(pxBlend);
            pxNewBlendState->m_pxPreviousController = pxPreviousControllerState;
            pxPreviousControllerState->SetBlendToNextController(pxNewBlendState);
        }
        if (pxNextController != NULL) {
            pxNewControllerState = NULL;
            bIsGroup = pxParentAnim->GetControllerGroupFromHash(pxNextController->GetControllerHash()) != NULL;
            if (bIsGroup) {
                pxGroup = new Sniper2_AnimState_ControllerGroup;
                pxGroup->StoreGroup(pxNextController, pxParentAnim);
                pxNewControllerState = pxGroup;
            } else {
                pxAnim = new Sniper2_AnimState_ControllerAnimation;
                pxAnim->StoreAnimation(pxNextController);
                pxNewControllerState = pxAnim;
            }
            pxNewControllerState->SetBlendToPreviousController(pxNewBlendState);
            if (pxNewBlendState != NULL) {
                pxNewBlendState->m_pxNextController = pxNewControllerState;
            }
            if (u == 0u) {
                m_pxFirstChildController = pxNewControllerState;
            }
            pxBlend = pxNextController->GetBlendToNextController();
            if (pxBlend != NULL) {
            } else {
            }
            pxNextController = NULL;
            pxPreviousControllerState = pxNewControllerState;
        }
    }
    StoreController(pxControllerGroup);
} // pdbx: the closing brace's line entry is line 4928
// pdbx: overlap: the first line entry of Sniper2_AnimState_ControllerGroup::CreateGroup is line 4934, but line 5136 is the first free one
// match: 0x0175E9F0
// Sniper2_AnimState_ControllerGroup::CreateGroup
void Sniper2_AnimState_ControllerGroup::CreateGroup(Asura_Animation *pxParentAnim, Asura_AnimationBlend *pxBlendToPrevious, Asura_AnimationController_Group *pxParentGroup, Asura_AnimationController_Group *pxExistingGroup) const
{
    const Sniper2_AnimState_Controller *pxCurrentController;
    Asura_AnimationController_Group *pxNewAnimGroup;
    unsigned int uFlags;
    unsigned int u;
    Asura_AnimationBlend *pxAnimBlend;
    const Sniper2_AnimState_Blend *pxBlend;
    pxNewAnimGroup = pxExistingGroup;
    if (pxNewAnimGroup == NULL) {
        uFlags = GetControllerFlags();
        pxNewAnimGroup = pxParentAnim->CreateControllerGroup(0u, uFlags, m_uPriority, pxBlendToPrevious, pxParentGroup);
    }
    pxCurrentController = m_pxFirstChildController;
    u = 0u;
    for (; u < m_uNumChildControllers && pxCurrentController != NULL; u = u + 1) {
        pxAnimBlend = NULL;
        pxBlend = pxCurrentController->GetBlendToPreviousController();
        if (pxBlend != NULL) {
            pxAnimBlend = pxBlend->CreateBlend();
        }
        if (pxCurrentController->IsGroup()) {
            pxCurrentController->CreateGroup(pxParentAnim, pxAnimBlend, pxNewAnimGroup, NULL);
        } else {
            pxCurrentController->CreateAnimation(pxParentAnim, pxAnimBlend, pxNewAnimGroup);
        }
        if (pxCurrentController->GetBlendToNextController()) {
            pxCurrentController->GetBlendToNextController();
            pxCurrentController = pxCurrentController->GetBlendToNextController()->m_pxNextController;
        } else {
            pxCurrentController = NULL;
        }
    }
} // pdbx: the closing brace's line entry is line 4975
// pdbx: overlap: the first line entry of Sniper2_AnimState_ControllerGroup::Pack is line 4980, but line 5173 is the first free one
// match: 0x0175EC00
// Sniper2_AnimState_ControllerGroup::Pack
bool Sniper2_AnimState_ControllerGroup::Pack(Asura_BitPacker &xBitPacker) const
{
    const Sniper2_AnimState_Blend *pxBlend;
    const Sniper2_AnimState_Controller *pxNextController;
    bool bSuccess;
    unsigned int u;
    bSuccess = Sniper2_AnimState_Controller::Pack(xBitPacker);
    Sniper2_Compression::PackUIntBits(xBitPacker, m_uNumChildControllers, 4u);
    pxBlend = NULL;
    pxNextController = m_pxFirstChildController;
    u = 0u;
    for (; u < m_uNumChildControllers && bSuccess; u = u + 1) {
        if (pxBlend != NULL) {
            pxBlend->Pack(xBitPacker);
        }
        if (pxNextController != NULL) {
            Sniper2_Compression::PackBool(xBitPacker, pxNextController->IsGroup());
            bSuccess = bSuccess & pxNextController->Pack(xBitPacker);
            pxBlend = pxNextController->GetBlendToNextController();
            if (pxBlend != NULL) {
            } else {
            }
            pxNextController = NULL;
        }
    }
    if (bSuccess) {
    }
    return !xBitPacker.HasOverflowed();
} // pdbx: the closing brace's line entry is line 5006
// pdbx: overlap: the first line entry of Sniper2_AnimState_ControllerGroup::Unpack is line 5009, but line 5205 is the first free one
// match: 0x0175EDD0
// Sniper2_AnimState_ControllerGroup::Unpack
void Sniper2_AnimState_ControllerGroup::Unpack(Asura_BitUnpacker &xBitUnpacker)
{
    Sniper2_AnimState_Controller *pxPreviousController;
    unsigned int u;
    Sniper2_AnimState_Blend *pxChildBlend;
    bool bIsGroup;
    Sniper2_AnimState_Controller *pxNewController;
    Sniper2_AnimState_Controller::Unpack(xBitUnpacker);
    Sniper2_Compression::UnpackUIntBits(xBitUnpacker, m_uNumChildControllers, 4u);
    pxPreviousController = NULL;
    u = 0u;
    for (; u < m_uNumChildControllers; u = u + 1) {
        pxChildBlend = NULL;
        if (u != 0u) {
            pxChildBlend = new Sniper2_AnimState_Blend;
            pxChildBlend->Unpack(xBitUnpacker);
            pxChildBlend->m_pxPreviousController = pxPreviousController;
            if (pxPreviousController != NULL) {
                pxPreviousController->SetBlendToNextController(pxChildBlend);
            }
        }
        Sniper2_Compression::UnpackBool(xBitUnpacker, bIsGroup);
        if (bIsGroup) {
            pxNewController = new Sniper2_AnimState_ControllerGroup;
        } else {
            pxNewController = new Sniper2_AnimState_ControllerAnimation;
        }
        pxNewController->Unpack(xBitUnpacker);
        pxNewController->SetBlendToPreviousController(pxChildBlend);
        if (pxChildBlend != NULL) {
            pxChildBlend->m_pxNextController = pxNewController;
        }
        if (u == 0u) {
            m_pxFirstChildController = pxNewController;
        }
        pxPreviousController = pxNewController;
    }
} // pdbx: the closing brace's line entry is line 5059
// pdbx: overlap: the first line entry of Sniper2_AnimState_Blend::Sniper2_AnimState_Blend is line 5066, but line 5246 is the first free one
// match: 0x0175F0A0
// Sniper2_AnimState_Blend::Sniper2_AnimState_Blend
Sniper2_AnimState_Blend::Sniper2_AnimState_Blend()
{
    m_fWeight = 0.0f;
    m_bSyncToNext = false;
    m_bDeltasUseBlends = false;
    m_bSlerpVelocity = false;
} // pdbx: the closing brace's line entry is line 5067
// pdbx: overlap: the first line entry of Sniper2_AnimState_Blend::StoreBlend is line 5070, but line 5256 is the first free one
// match: 0x0175F110
// Sniper2_AnimState_Blend::StoreBlend
void Sniper2_AnimState_Blend::StoreBlend(const Asura_AnimationBlend *pxBlend)
{
    m_fWeight = pxBlend->GetBlendWeight();
    m_bSyncToNext = pxBlend->GetSyncToNext();
    m_bDeltasUseBlends = pxBlend->GetDeltasUseBlends();
    m_bSlerpVelocity = pxBlend->GetSlerpVelocity();
} // pdbx: the closing brace's line entry is line 5079
// pdbx: overlap: the first line entry of Sniper2_AnimState_Blend::CreateBlend is line 5082, but line 5266 is the first free one
// match: 0x0175F1E0
// Sniper2_AnimState_Blend::CreateBlend
Asura_AnimationBlend *Sniper2_AnimState_Blend::CreateBlend() const
{
    Asura_AnimationBlend *pxNewAnimBlend;
    pxNewAnimBlend = new Asura_AnimationBlend(m_fWeight, m_bSyncToNext);
    pxNewAnimBlend->SetDeltasUseBlends(m_bDeltasUseBlends);
    pxNewAnimBlend->SetSlerpVelocity(m_bSlerpVelocity);
    return pxNewAnimBlend;
} // pdbx: the closing brace's line entry is line 5088
// pdbx: overlap: the first line entry of Sniper2_AnimState_Blend::Pack is line 5091, but line 5277 is the first free one
// match: 0x0175F2D0
// Sniper2_AnimState_Blend::Pack
void Sniper2_AnimState_Blend::Pack(Asura_BitPacker &xBitPacker) const
{
    Sniper2_Compression::PackParametricFloat(xBitPacker, m_fWeight);
    Sniper2_Compression::PackBool(xBitPacker, m_bSyncToNext);
    Sniper2_Compression::PackBool(xBitPacker, m_bDeltasUseBlends);
    Sniper2_Compression::PackBool(xBitPacker, m_bSlerpVelocity);
} // pdbx: the closing brace's line entry is line 5096
// pdbx: overlap: the first line entry of Sniper2_AnimState_Blend::Unpack is line 5099, but line 5287 is the first free one
// match: 0x0175F380
// Sniper2_AnimState_Blend::Unpack
void Sniper2_AnimState_Blend::Unpack(Asura_BitUnpacker &xBitUnpacker)
{
    Sniper2_Compression::UnpackParametricFloat(xBitUnpacker, m_fWeight);
    Sniper2_Compression::UnpackBool(xBitUnpacker, m_bSyncToNext);
    Sniper2_Compression::UnpackBool(xBitUnpacker, m_bDeltasUseBlends);
    Sniper2_Compression::UnpackBool(xBitUnpacker, m_bSlerpVelocity);
} // pdbx: the closing brace's line entry is line 5104
// pdbx: overlap: the first line entry of Sniper2_Vertebrate_AnimationStatus::Sniper2_Vertebrate_AnimationStatus is line 5113, but line 5297 is the first free one
// match: 0x0175F430
// Sniper2_Vertebrate_AnimationStatus::Sniper2_Vertebrate_AnimationStatus
Sniper2_Vertebrate_AnimationStatus::Sniper2_Vertebrate_AnimationStatus()
    : m_pxRootControllerStatus(NULL), m_eMovementState(SNIPER2_MOVESTATE_BEGIN), m_eAimingState(SNIPER2_AIMINGSTATE_BEGIN), m_eCurrentSpeedGroupSlow(SNIPER2_MOVESPEED_BEGIN), m_eCurrentSpeedGroupFast(SNIPER2_MOVESPEED_BEGIN)
{
    m_fCurrentBlendSpeed = 0.0f;
    m_auCurrentAnimBlendRegion[0] = 0xFFFFFFFF;
    m_auCurrentAnimBlendRegion[1] = 0xFFFFFFFF;
    m_auCurrentACWAnimIndex[0] = 0xFFFFFFFF;
    m_auCurrentACWAnimIndex[1] = 0xFFFFFFFF;
} // pdbx: the closing brace's line entry is line 5118
// pdbx: overlap: the first line entry of Sniper2_Vertebrate_AnimationStatus::~Sniper2_Vertebrate_AnimationStatus is line 5121, but line 5309 is the first free one
// match: 0x0175F4F0
// Sniper2_Vertebrate_AnimationStatus::~Sniper2_Vertebrate_AnimationStatus
Sniper2_Vertebrate_AnimationStatus::~Sniper2_Vertebrate_AnimationStatus()
{
    if (m_pxRootControllerStatus != NULL) {
        return;
    }
} // pdbx: the closing brace's line entry is line 5123
// pdbx: overlap: the first line entry of Sniper2_Vertebrate_AnimationStatus::StoreStatus is line 5126, but line 5318 is the first free one
// match: 0x0175F5A0
// Sniper2_Vertebrate_AnimationStatus::StoreStatus
void Sniper2_Vertebrate_AnimationStatus::StoreStatus(const Sniper2_Vertebrate_AnimationHandler *pxHandler)
{
    const Asura_Animation *pxAnimation;
    if (pxHandler == NULL) {
        return;
    }
    if (m_pxRootControllerStatus != NULL) {
    } else {
    }
    m_pxRootControllerStatus = NULL;
    m_eMovementState = pxHandler->GetCurrentMovementState();
    m_eAimingState = pxHandler->GetCurrentAimingState();
    m_eCurrentSpeedGroupSlow = pxHandler->GetCurrentSpeedGroupSlow();
    m_eCurrentSpeedGroupFast = pxHandler->GetCurrentSpeedGroupFast();
    m_fCurrentBlendSpeed = pxHandler->GetCurrentBlendSpeed();
    pxHandler->GetCurrentAnimBlendRegions(&m_auCurrentAnimBlendRegion);
    pxHandler->GetCurrentACWAnimIndices(&m_auCurrentACWAnimIndex);
    pxAnimation = pxHandler->GetAnimation();
    if (pxAnimation != NULL) {
        m_pxRootControllerStatus = new Sniper2_AnimState_ControllerGroup;
        m_pxRootControllerStatus->StoreGroup(&pxAnimation->GetRootControllerGroup(), pxAnimation);
    }
} // pdbx: the closing brace's line entry is line 5149
// pdbx: overlap: the first line entry of Sniper2_Vertebrate_AnimationStatus::RecreateStatus is line 5152, but line 5344 is the first free one
// match: 0x0175F900
// Sniper2_Vertebrate_AnimationStatus::RecreateStatus
void Sniper2_Vertebrate_AnimationStatus::RecreateStatus(Sniper2_Vertebrate_AnimationHandler *pxHandler) const
{
    Asura_Animation *pxAnimation;
    if (pxHandler == NULL) {
        return;
    }
    pxAnimation = pxHandler->GetAnimation();
    if (pxAnimation == NULL) {
        return;
    }
    pxHandler->SetCurrentMovementState(m_eMovementState);
    pxHandler->SetCurrentAimingState(m_eAimingState);
    pxHandler->SetCurrentSpeedGroupSlow(m_eCurrentSpeedGroupSlow);
    pxHandler->SetCurrentSpeedGroupFast(m_eCurrentSpeedGroupFast);
    pxHandler->SetCurrentBlendSpeed(m_fCurrentBlendSpeed);
    pxHandler->SetCurrentAnimBlendRegions(&m_auCurrentAnimBlendRegion);
    pxHandler->SetCurrentACWAnimIndices(&m_auCurrentACWAnimIndex);
    pxAnimation->GetRootControllerGroup().DestroyAllChildControllers();
    if (m_pxRootControllerStatus != NULL) {
        m_pxRootControllerStatus->CreateGroup(pxAnimation, NULL, NULL, &pxAnimation->GetRootControllerGroup());
    }
    pxHandler->RegisterRecreatedState();
} // pdbx: the closing brace's line entry is line 5173
// pdbx: overlap: the first line entry of Sniper2_Vertebrate_AnimationStatus::Pack is line 5182, but line 5370 is the first free one
// match: 0x0175FCE0
// Sniper2_Vertebrate_AnimationStatus::Pack
bool Sniper2_Vertebrate_AnimationStatus::Pack(Asura_BitPacker &xBitPacker) const
{
    unsigned int uBlendRegion;
    unsigned int uAnimIndex;
    bool bHasRootGroup;
    Sniper2_Compression::PackUIntBits(xBitPacker, m_eMovementState, 4u);
    Sniper2_Compression::PackUIntBits(xBitPacker, m_eAimingState, 3u);
    Sniper2_Compression::PackUIntBits(xBitPacker, m_eCurrentSpeedGroupSlow, 3u);
    Sniper2_Compression::PackUIntBits(xBitPacker, m_eCurrentSpeedGroupFast, 3u);
    Sniper2_Compression::PackParametricFloat(xBitPacker, m_fCurrentBlendSpeed);
    uBlendRegion = m_auCurrentAnimBlendRegion[0];
    if (uBlendRegion == -1) {
        uBlendRegion = 4u;
    }
    Sniper2_Compression::PackUIntBits(xBitPacker, uBlendRegion, 3u);
    uBlendRegion = m_auCurrentAnimBlendRegion[1];
    if (uBlendRegion == -1) {
        uBlendRegion = 4u;
    }
    Sniper2_Compression::PackUIntBits(xBitPacker, uBlendRegion, 3u);
    uAnimIndex = m_auCurrentACWAnimIndex[0];
    if (uAnimIndex == -1) {
        uAnimIndex = 5u;
    }
    Sniper2_Compression::PackUIntBits(xBitPacker, uAnimIndex, 3u);
    uAnimIndex = m_auCurrentACWAnimIndex[1];
    if (uAnimIndex == -1) {
        uAnimIndex = 5u;
    }
    Sniper2_Compression::PackUIntBits(xBitPacker, uAnimIndex, 3u);
    bHasRootGroup = m_pxRootControllerStatus != NULL;
    Sniper2_Compression::PackBool(xBitPacker, bHasRootGroup);
    if (xBitPacker.HasOverflowed()) {
        return false;
    }
    if (bHasRootGroup) {
        return m_pxRootControllerStatus->Pack(xBitPacker);
    }
    return true;
} // pdbx: the closing brace's line entry is line 5229
// pdbx: overlap: the first line entry of Sniper2_Vertebrate_AnimationStatus::Unpack is line 5232, but line 5413 is the first free one
// match: 0x0175FEF0
// Sniper2_Vertebrate_AnimationStatus::Unpack
void Sniper2_Vertebrate_AnimationStatus::Unpack(Asura_BitUnpacker &xBitUnpacker)
{
    unsigned int uBlendRegion;
    unsigned int uAnimIndex;
    bool bHasRootGroup;
    unsigned int uTemp;
    if (m_pxRootControllerStatus != NULL) {
    } else {
    }
    m_pxRootControllerStatus = NULL;
    Sniper2_Compression::UnpackUIntBits(xBitUnpacker, uTemp, 4u);
    m_eMovementState = uTemp;
    Sniper2_Compression::UnpackUIntBits(xBitUnpacker, uTemp, 3u);
    m_eAimingState = uTemp;
    Sniper2_Compression::UnpackUIntBits(xBitUnpacker, uTemp, 3u);
    m_eCurrentSpeedGroupSlow = uTemp;
    Sniper2_Compression::UnpackUIntBits(xBitUnpacker, uTemp, 3u);
    m_eCurrentSpeedGroupFast = uTemp;
    Sniper2_Compression::UnpackParametricFloat(xBitUnpacker, m_fCurrentBlendSpeed);
    uBlendRegion = m_auCurrentAnimBlendRegion[0];
    if (uBlendRegion == -1) {
        uBlendRegion = 4u;
    }
    Sniper2_Compression::UnpackUIntBits(xBitUnpacker, uBlendRegion, 3u);
    uBlendRegion = m_auCurrentAnimBlendRegion[1];
    if (uBlendRegion == -1) {
        uBlendRegion = 4u;
    }
    Sniper2_Compression::UnpackUIntBits(xBitUnpacker, uBlendRegion, 3u);
    uAnimIndex = m_auCurrentACWAnimIndex[0];
    if (uAnimIndex == -1) {
        uAnimIndex = 5u;
    }
    Sniper2_Compression::UnpackUIntBits(xBitUnpacker, uAnimIndex, 3u);
    uAnimIndex = m_auCurrentACWAnimIndex[1];
    if (uAnimIndex == -1) {
        uAnimIndex = 5u;
    }
    Sniper2_Compression::UnpackUIntBits(xBitUnpacker, uAnimIndex, 3u);
    Sniper2_Compression::UnpackBool(xBitUnpacker, bHasRootGroup);
    if (bHasRootGroup) {
        m_pxRootControllerStatus = new Sniper2_AnimState_ControllerGroup;
        m_pxRootControllerStatus->Unpack(xBitUnpacker);
    }
} // pdbx: the closing brace's line entry is line 5283

// pdbx: globals the PDB places in Sniper2_Vertebrate_AnimationHandler.obj (their lines are not recorded):
//   0x01A09D44  const float fASURA_PFX_PHYSICS_FRAMERATE;
//   0x01A09D48  const unsigned int uASURA_MAX_NUM_CONTAINER_INPUTS;
//   0x01A09D4C  const float fASURA_RAGDOLL_ALLOWED_JOINT_SEPERATION_THRESHOLD;
//   0x01A09D50  const float fASURA_RAGDOLL_DEFAULT_COLLOBJECT_DRAG;
//   0x01A09D54  const unsigned short s_auExclusions[1];
//   0x01A09D58  const char *const szPLAY_ARMS;
//   0x01A09D5C  const char *const szPLAY_LEGS;
//   0x01A09D60  const char *const szPLAY_TORSO;
//   0x01A09D64  const char *const szPLAY_HEAD;
//   0x01A09D68  const char *const szLEGFLINCH_USE_HITDIR;
//   0x01A09D6C  const char *const szARMFLINCH_USE_HITDIR;
//   0x01A09D70  const char *const szTORSOFLINCH_USE_HITDIR;
//   0x01A09D74  const char *const szHEADFLINCH_USE_HITDIR;
//   0x01A09D78  const char *const szWEIGHT_MODIFIER;
//   0x01A09D7C  const float LargeFloat;
//   0x01A09D80  const float Pi;
//   0x01A09D84  const float fSQRT_2;
//   0x01A39CC0  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_ANGLE_INITIAL;
//   0x01A39CC4  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_ANGLE_FINAL;
//   0x01A39CC8  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_OFFSET_INITIAL;
//   0x01A39CCC  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_OFFSET_FINAL;
//   0x01A39CD0  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_FOV_INITIAL;
//   0x01A39CD4  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_FOV_FINAL;
//   0x01A39CD8  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_LOOKATBULLET;
//   0x01A39CDC  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_TRACKBULLET;
//   0x01A39CE0  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_TIMESCALE_PREHIT;
//   0x01A39CE4  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_TIMESCALE_INTERNAL;
//   0x01A39CE8  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_TIMESCALE_POSTEXIT;
//   0x01A39CEC  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_DURATION;
//   0x01A39CF0  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_IMPACTTIME;
//   0x01A39CF4  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_EXITTIME;
//   0x01A39CF8  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_INHERIT_CAMERA;
//   0x01A39CFC  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_INHERIT_TIMESCALE;
//   0x01A39D00  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_INHERIT_DURATION;
//   0x01A39D04  const char *szSNIPER2_BP_PARAMEXT_BCSEQUENCE_MAXSCORE;
//   0x01A39D08  const char *szSNIPER2_BP_PARAMEXT_BCSEQUENCE_MINSCORE;
//   0x01A39D0C  const char *szSNIPER2_BP_PARAMEXT_BCSEQUENCE_WEIGHT;
//   0x01A39D10  float dbg_fOverLoadTimeout;
//   0x01A39D14  float dbg_fIKBlendOutTime;
//   0x01A39D18  float dbg_fWeaponGroupTweenTime;
//   0x01A39D1C  float dbg_fAimTweenTime;
//   0x01A39D20  float dbg_fEnterExitCoverHoldTweenTime;
//   0x01A39D24  const char *szROOTLEGSFLINCHGROUPNAME;
//   0x01A39D28  const char *szROOTARMSFLINCHGROUPNAME;
//   0x01A39D2C  const char *szROOTTORSOFLINCHGROUPNAME;
//   0x01A39D30  const char *szWEAPON_ACTIONS_GROUPNAME;
//   0x01A39D34  const char *szTHROWING_GROUPNAME;
//   0x01A39D38  float dvs_fCoverChangeTweenTime;
//   0x01A39D3C  float dvs_fSlowStanceTweenTime;
//   0x01A39D40  float dvs_fFastStanceTweenTime;
//   0x01A39D44  float dvs_fRehitWeight;
//   0x01A39D48  float dvs_fFiringWeight;
//   0x01A39D4C  float dvs_fRootBoneMaxMovement;
//   0x01A39D50  float dbg_fVelocityMultiplier;
//   0x01A39D54  float dbg_fBaseRagdollTweenTime;
//   0x01A39D58  float dbg_fRagdollTimescaleAdjustmentOffset;
//   0x01A39D5C  float dbg_fRagdollNoTweenTimescale;
//   0x01A39D60  float dbg_fRagdollFadeMoveDownDist;
//   0x01A39D64  float dgb_fRestFidgetTweenDuration;
//   0x01A39D68  float dbg_fBankAnimsBlendRate;
//   0x01A39D6C  float dbg_fWeaponStateChangeTweenTime;
//   0x01A39D70  float dvs_aafStandardAccelerationRates[4][4];
//   0x01A39DB0  float dvs_aafFiringAccelerationRates[4][4];
//   0x01A39DF0  float dvs_aafSpecialistAccelerationRates[4][4];
//   0x01A39E30  float dvs_aafAIStandardAccelerationRates[4][4];
//   0x01A39E70  float dvs_aafAIFiringAccelerationRates[4][4];
//   0x01A39EB0  float dvs_aafAISpecialistAccelerationRates[4][4];
//   0x01A39EF0  float dbg_fWeaponSwitchAnimsTweenDuration;
//   0x01A39EF4  const char *szTRANSITION_MOVE_REGION_EXTENSION;
//   0x01A39EF8  const char *szTRANSITION_MOVE_ANIM_EXTENSION;
//   0x01A39EFC  const char *szHIGH;
//   0x01E68148  const float Deg90;
//   0x01E6814C  const float fASURA_PFX_PHYSICS_TIMESLICE;
//   0x01E68150  const float fONE_OVER_SQRT_2;
//   0x01E68154  const float fSNIPER2_KNOWLEDGE_INVALID_TIMER;
//   0x01E6815C  const float DegToRadConstant;
//   0x01E68174  const float Deg360;
//   0x01E68178  const float RadToDegConstant;

// pdbx: functions the PDB places in Sniper2_Vertebrate_AnimationHandler.obj whose lines are in other files (or that have none):
//   0x0174B050  Asura_AnimationAttachment::RemoveRenderFlags  c:\sourcecode\asura_root\asura\independent\animation\asura_animationattachment.h:180
//   0x01752AE0  Asura_AnimationAttachment_Sticky::GetStickyBoneID  c:\sourcecode\asura_root\asura\independent\animation\asura_animationattachment.h:651
//   0x0175F1A0  Asura_AnimationBlend::GetSyncToNext  c:\sourcecode\asura_root\asura\independent\animation\asura_animationblend.h:76
//   0x01751580  Asura_AnimationController::SetPriority  c:\sourcecode\asura_root\asura\independent\animation\asura_animationcontroller.h:145
//   0x0175D4C0  Asura_AnimationController_Animation::SetCanPlaySounds  c:\sourcecode\asura_root\asura\independent\animation\asura_animationcontroller_animation.h:154
//   0x0175DF60  Asura_AnimationController_Animation::GetParametricStartTime  c:\sourcecode\asura_root\asura\independent\animation\asura_animationcontroller_animation.h:169
//   0x0175B910  Asura_Animation_IK_Chain_LOS::SetLocalLOSDirection  c:\sourcecode\asura_root\asura\independent\animation\ik\asura_animation_ik_chain_los.h:45
//   0x0175B1A0  Asura_Animation_IK_Chain_LOS::SetCosMaxAngleOfSurfaceToConsider  c:\sourcecode\asura_root\asura\independent\animation\ik\asura_animation_ik_chain_los.h:46
//   0x0175B1F0  Asura_Animation_IK_Chain_LOS::SetTestAgainstEverything  c:\sourcecode\asura_root\asura\independent\animation\ik\asura_animation_ik_chain_los.h:48
//   0x0175B250  Asura_Animation_IK_Chain_LOS::SetExclusionLists  c:\sourcecode\asura_root\asura\independent\animation\ik\asura_animation_ik_chain_los.h:49
//   0x01760330  Asura_Animation_IK_Chain_LOS::SetLOSFunctor<Sniper2_Vertebrate_AnimationHandler::Sniper2_IK_LOSFunctor>  c:\sourcecode\asura_root\asura\independent\animation\ik\asura_animation_ik_chain_los.h:57
//   0x0175B2C0  Asura_Animation_IK_Chain_LOS::ExceptionFunctor::SetExclusionLists  c:\sourcecode\asura_root\asura\independent\animation\ik\asura_animation_ik_chain_los.h:77
//   0x01760680  Asura_Animation_IK_Chain_LOS::TLOSFunctorWrapperBase::~TLOSFunctorWrapperBase  c:\sourcecode\asura_root\asura\independent\animation\ik\asura_animation_ik_chain_los.h:112
//   0x01760450  Asura_Animation_IK_Chain_LOS::TLOSFunctorWrapper<Sniper2_Vertebrate_AnimationHandler::Sniper2_IK_LOSFunctor>::TLOSFunctorWrapper<Sniper2_Vertebrate_AnimationHandler::Sniper2_IK_LOSFunctor>  c:\sourcecode\asura_root\asura\independent\animation\ik\asura_animation_ik_chain_los.h:120
//   0x01760600  Asura_Animation_IK_Chain_LOS::TLOSFunctorWrapper<Sniper2_Vertebrate_AnimationHandler::Sniper2_IK_LOSFunctor>::~TLOSFunctorWrapper<Sniper2_Vertebrate_AnimationHandler::Sniper2_IK_LOSFunctor>  c:\sourcecode\asura_root\asura\independent\animation\ik\asura_animation_ik_chain_los.h:121
//   0x017604C0  Asura_Animation_IK_Chain_LOS::TLOSFunctorWrapper<Sniper2_Vertebrate_AnimationHandler::Sniper2_IK_LOSFunctor>::TestEntitiesWithLOSFunctor  c:\sourcecode\asura_root\asura\independent\animation\ik\asura_animation_ik_chain_los.h:123
//   0x0175B330  Asura_Animation_IK_Chain_MarkerPoint::SetAnim  c:\sourcecode\asura_root\asura\independent\animation\ik\asura_animation_ik_chain_markerpoint.h:40
//   0x0175AE40  Asura_Animation_IK_Chain_MarkerPoint::SetAttachmentID  c:\sourcecode\asura_root\asura\independent\animation\ik\asura_animation_ik_chain_markerpoint.h:43
//   0x017528A0  Asura_Animation_IK_Solver::GetFirstChain  c:\sourcecode\asura_root\asura\independent\animation\ik\asura_animation_ik_solver.h:86
//   0x01753030  Asura_Animation_IK_Solver::SetLerp  c:\sourcecode\asura_root\asura\independent\animation\ik\asura_animation_ik_solver.h:89
//   0x01752FD0  Asura_Animation_IK_Solver::Enable  c:\sourcecode\asura_root\asura\independent\animation\ik\asura_animation_ik_solver.h:92
//   0x01753100  Asura_Animation_IK_Solver::Disable  c:\sourcecode\asura_root\asura\independent\animation\ik\asura_animation_ik_solver.h:93
//   0x0175B150  Asura_Animation_IK_Solver::SetRootRootBoneMaxMovement  c:\sourcecode\asura_root\asura\independent\animation\ik\asura_animation_ik_solver.h:104
//   0x018F4050  `dynamic initializer for 'Asura_AStarSearch<Sniper2_ServerEntity_TacticalNode,Sniper2_TacticalAStar_GenerateNodeHash>::s_xAStarNodeMempool''  c:\sourcecode\asura_root\asura\independent\collections\asura_pair.h:82
//   0x017608B0  Asura_DynamicBVH<Asura_Entity_Renderable>::TestRay_Functor<Sniper2_Vertebrate_AnimationHandler::Sniper2_IK_LOSFunctor>  c:\sourcecode\asura_root\asura\independent\core\asura_dynamicbvh.h:554
//   0x018F3CA0  Asura_Maths::`dynamic initializer for 'Deg90''  c:\sourcecode\asura_root\asura\independent\core\asura_maths.h:162
//   0x018F3CF0  Asura_Maths::`dynamic initializer for 'Deg360''  c:\sourcecode\asura_root\asura\independent\core\asura_maths.h:165
//   0x018F3D40  Asura_Maths::`dynamic initializer for 'DegToRadConstant''  c:\sourcecode\asura_root\asura\independent\core\asura_maths.h:167
//   0x018F3D90  Asura_Maths::`dynamic initializer for 'RadToDegConstant''  c:\sourcecode\asura_root\asura\independent\core\asura_maths.h:168
//   0x0174CAC0  Asura_Maths::Lerp  c:\sourcecode\asura_root\asura\independent\core\asura_maths.h:385
//   0x01760780  Asura_Entity_System::TestEntitiesWithLOSFunctor<Sniper2_Vertebrate_AnimationHandler::Sniper2_IK_LOSFunctor>  c:\sourcecode\asura_root\asura\independent\entity\asura_entity_system.h:534
//   0x017515D0  Asura_Move::GetAnimationData  c:\sourcecode\asura_root\asura\independent\entity\physicalobject\moves\asura_moves.h:122
//   0x0174AC60  Asura_Ragdoll_Wrapper::SetShouldDestroyServerEntity  c:\sourcecode\asura_root\asura\independent\entity\ragdoll\asura_ragdoll_wrapper.h:43
//   0x01751C10  Asura_Ragdoll_Wrapper::GetFadeParametric  c:\sourcecode\asura_root\asura\independent\entity\ragdoll\asura_ragdoll_wrapper.h:56
//   0x0175BF50  Asura_FacialAnimation_AnimationHandler::SetLODDistance  c:\sourcecode\asura_root\asura\independent\facialanimation\asura_facialanimation_animationhandler.h:138
//   0x0174ACC0  Asura_Physics_Ragdoll::SetReportEnvironmentCollisionFX  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_ragdoll.h:140
//   0x0174AD20  Asura_Physics_Ragdoll::SetAssociatedEntityGuid  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_ragdoll.h:147
//   0x0174AD70  Asura_Physics_Ragdoll::GetFlagsOfPolysToIgnore  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_ragdoll.h:238
//   0x0174ADC0  Asura_Physics_Ragdoll::SetCollisionGroups  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_ragdoll.h:287
//   0x0174AE10  Asura_Physics_Ragdoll::SetCollisionGroupsToCollideWith  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_ragdoll.h:290
//   0x018F3E30  `dynamic initializer for 'fASURA_PFX_PHYSICS_TIMESLICE''  c:\sourcecode\asura_root\asura\independent\specialfx\pfx\asura_pfx_enums.h:74
//   0x0175B890  _mm_asura_zero_ps  c:\sourcecode\asura_root\asura\pc\core\asura_pc_vectormaths.h:92
//   0x0175BF10  Asura_Maths::DegToRad  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:44
//   0x01752E20  Asura_Maths::RadToDeg  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:49
//   0x0174CC60  Asura_Maths::Max<float>  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:57
//   0x017602C0  Asura_Maths::Max<int>  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:57
//   0x0174F260  Asura_Maths::Min<float>  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:63
//   0x01760250  Asura_Maths::Min<int>  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:63
//   0x0174EEF0  Asura_Maths::Abs  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:68
//   0x0174F200  Asura_Maths::ArcSine  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:204
//   0x0174EF50  Asura_Maths::ArcTangent  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:212
//   0x0174F160  Asura_Maths::Sqrt  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:249
//   0x0174F030  Asura_Maths::AngleToRange  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:341
//   0x0174EFB0  Asura_Maths::RadiansToZeroCentredRange  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:355
//   0x0174F0E0  Asura_Maths::RadiansToZeroMinimumRange  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:360
//   0x018F3DE0  `dynamic initializer for 'fONE_OVER_SQRT_2''  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:1347
//   0x018F3E80  `dynamic initializer for 'fSNIPER2_KNOWLEDGE_INVALID_TIMER''  c:\sourcecode\asura_root\project\sniperv2\axon\knowledge\sniper2_knowledge.h:30
//   0x01758E70  Sniper2_Actor_AnimStateData_Directional_Region::GetNumAnims  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_animstatedata.h:410
//   0x01758EB0  Sniper2_Actor_AnimStateData_Directional_Region::GetTweenAngleACW  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_animstatedata.h:411
//   0x01758EF0  Sniper2_Actor_AnimStateData_Directional_Region::GetTweenAngleCW  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_animstatedata.h:412
//   0x0174CCD0  Sniper2_Actor_FidgetAnimHandler::GetRestMinTimerOverride  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_fidgetanimhandler.h:56
//   0x0174CD10  Sniper2_Actor_FidgetAnimHandler::GetRestMaxTimerOverride  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_fidgetanimhandler.h:57
//   0x01755D40  Sniper2_Flinch_Blend::Clear  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\vertebrates\sniper2_vertebrate_animationhandler.h:89
//   0x0174B530  Sniper2_Vertebrate_AnimationHandler::RenderDebugInfo  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\vertebrates\sniper2_vertebrate_animationhandler.h:120
//   0x0174B580  Sniper2_Vertebrate_AnimationHandler::GetDefaultDirectionBlendTweenTime  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\vertebrates\sniper2_vertebrate_animationhandler.h:123
//   0x0174B5C0  Sniper2_Vertebrate_AnimationHandler::GetRagdollStartFadingOutTime  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\vertebrates\sniper2_vertebrate_animationhandler.h:131
//   0x0175F780  Sniper2_Vertebrate_AnimationHandler::GetCurrentSpeedGroupSlow  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\vertebrates\sniper2_vertebrate_animationhandler.h:210
//   0x0175F7C0  Sniper2_Vertebrate_AnimationHandler::GetCurrentSpeedGroupFast  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\vertebrates\sniper2_vertebrate_animationhandler.h:211
//   0x0175F800  Sniper2_Vertebrate_AnimationHandler::GetCurrentBlendSpeed  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\vertebrates\sniper2_vertebrate_animationhandler.h:212
//   0x0175F840  Sniper2_Vertebrate_AnimationHandler::GetCurrentAnimBlendRegions  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\vertebrates\sniper2_vertebrate_animationhandler.h:214
//   0x0175F8A0  Sniper2_Vertebrate_AnimationHandler::GetCurrentACWAnimIndices  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\vertebrates\sniper2_vertebrate_animationhandler.h:219
//   0x0175FA40  Sniper2_Vertebrate_AnimationHandler::SetCurrentMovementState  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\vertebrates\sniper2_vertebrate_animationhandler.h:225
//   0x0175FA90  Sniper2_Vertebrate_AnimationHandler::SetCurrentAimingState  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\vertebrates\sniper2_vertebrate_animationhandler.h:226
//   0x0175FAE0  Sniper2_Vertebrate_AnimationHandler::SetCurrentSpeedGroupSlow  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\vertebrates\sniper2_vertebrate_animationhandler.h:227
//   0x0175FB30  Sniper2_Vertebrate_AnimationHandler::SetCurrentSpeedGroupFast  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\vertebrates\sniper2_vertebrate_animationhandler.h:228
//   0x0175FB80  Sniper2_Vertebrate_AnimationHandler::SetCurrentBlendSpeed  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\vertebrates\sniper2_vertebrate_animationhandler.h:229
//   0x0175FBD0  Sniper2_Vertebrate_AnimationHandler::SetCurrentAnimBlendRegions  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\vertebrates\sniper2_vertebrate_animationhandler.h:231
//   0x0175FC30  Sniper2_Vertebrate_AnimationHandler::SetCurrentACWAnimIndices  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\vertebrates\sniper2_vertebrate_animationhandler.h:236
//   0x0175FC90  Sniper2_Vertebrate_AnimationHandler::RegisterRecreatedState  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\vertebrates\sniper2_vertebrate_animationhandler.h:241
//   0x0175B810  Sniper2_Vertebrate_AnimationHandler::Sniper2_IK_LOSFunctor::Sniper2_IK_LOSFunctor  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\vertebrates\sniper2_vertebrate_animationhandler.h:247
//   0x01760540  Sniper2_Vertebrate_AnimationHandler::Sniper2_IK_LOSFunctor::SetOutputData  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\vertebrates\sniper2_vertebrate_animationhandler.h:249
//   0x01760DE0  Sniper2_Vertebrate_AnimationHandler::Sniper2_IK_LOSFunctor::GetInitialMaxDistance  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\vertebrates\sniper2_vertebrate_animationhandler.h:253
//   0x01760E60  Sniper2_Vertebrate_AnimationHandler::Sniper2_IK_LOSFunctor::GetMaxDistance  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\vertebrates\sniper2_vertebrate_animationhandler.h:254
//   0x01760EE0  Sniper2_Vertebrate_AnimationHandler::Sniper2_IK_LOSFunctor::ShouldStop  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\vertebrates\sniper2_vertebrate_animationhandler.h:255
//   0x0174B600  Sniper2_Vertebrate_AnimationHandler::GetRagdollPriority  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\vertebrates\sniper2_vertebrate_animationhandler.h:284
//   0x0175E950  Sniper2_AnimState_Controller::SetBlendToPreviousController  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\vertebrates\sniper2_vertebrate_animationhandler.h:410
//   0x0175E9A0  Sniper2_AnimState_Controller::SetBlendToNextController  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\vertebrates\sniper2_vertebrate_animationhandler.h:411
//   0x0175EB80  Sniper2_AnimState_Controller::GetBlendToPreviousController  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\vertebrates\sniper2_vertebrate_animationhandler.h:413
//   0x0175EBC0  Sniper2_AnimState_Controller::GetBlendToNextController  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\vertebrates\sniper2_vertebrate_animationhandler.h:414
//   0x0175DE00  Sniper2_AnimState_ControllerAnimation::~Sniper2_AnimState_ControllerAnimation  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\vertebrates\sniper2_vertebrate_animationhandler.h:441
//   0x0175DD10  Sniper2_AnimState_ControllerAnimation::IsGroup  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\vertebrates\sniper2_vertebrate_animationhandler.h:450
//   0x0175DD50  Sniper2_AnimState_ControllerAnimation::GetSubclassFlagBits  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\vertebrates\sniper2_vertebrate_animationhandler.h:453
//   0x0175E490  Sniper2_AnimState_ControllerGroup::IsGroup  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\vertebrates\sniper2_vertebrate_animationhandler.h:482
//   0x0175E4D0  Sniper2_AnimState_ControllerGroup::GetSubclassFlagBits  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\vertebrates\sniper2_vertebrate_animationhandler.h:485
//   0x0175D970  Sniper2_AnimState_Blend::~Sniper2_AnimState_Blend  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\vertebrates\sniper2_vertebrate_animationhandler.h:498
//   0x017518E0  Sniper2_Animation_BodyRig::SetTurnAnimations  c:\sourcecode\asura_root\project\sniperv2\game\independent\animation\sniper2_animation_bodyrig.h:127
//   0x01751960  Sniper2_Animation_BodyRig::SetMaxAimDownUp  c:\sourcecode\asura_root\project\sniperv2\game\independent\animation\sniper2_animation_bodyrig.h:146
//   0x017519B0  Sniper2_Animation_BodyRig::SetMaxAimRightLeft  c:\sourcecode\asura_root\project\sniperv2\game\independent\animation\sniper2_animation_bodyrig.h:147
//   0x01757560  Sniper2_AnimationBlend_TweenInUseGroup::SetUseAnimatedTweenIn  c:\sourcecode\asura_root\project\sniperv2\game\independent\animation\sniper2_animationblend.h:42
//   0x017575B0  Sniper2_AnimationBlend_TweenInUseGroup::SetUseAnimatedTweenOut  c:\sourcecode\asura_root\project\sniperv2\game\independent\animation\sniper2_animationblend.h:43
//   0x0174FDC0  Sniper2_ClientEntity_Actor::SetStanceChangeDelay  c:\sourcecode\asura_root\project\sniperv2\game\independent\entity\physicalobject\actor\sniper2_cliententity_actor.h:346
//   0x01751A00  Sniper2_ClientEntity_Actor::GetCarryState  c:\sourcecode\asura_root\project\sniperv2\game\independent\entity\physicalobject\actor\sniper2_cliententity_actor.h:416
//   0x0175C6E0  Sniper2_ClientEntity_Actor::IsFinishingExitCover  c:\sourcecode\asura_root\project\sniperv2\game\independent\entity\physicalobject\actor\sniper2_cliententity_actor.h:434
//   0x0174AE60  Sniper2_ClientEntity_Actor::FlagMovementSystemForDestruction  c:\sourcecode\asura_root\project\sniperv2\game\independent\entity\physicalobject\actor\sniper2_cliententity_actor.h:584
//   0x0175BFA0  Sniper2_ClientEntity_Actor::GetFaceHash  c:\sourcecode\asura_root\project\sniperv2\game\independent\entity\physicalobject\actor\sniper2_cliententity_actor.h:702
//   0x0174AEC0  Sniper2_ClientEntity_Actor::GetHighPriorityRagdoll  c:\sourcecode\asura_root\project\sniperv2\game\independent\entity\physicalobject\actor\sniper2_cliententity_actor.h:857
//   0x0175D1A0  Sniper2_Msg_Move_MovementStateTransition_Start::SetAnimHash  c:\sourcecode\asura_root\project\sniperv2\game\independent\entity\physicalobject\moves\sniper2_moves.h:1331
//   0x0175D1F0  Sniper2_Msg_Move_MovementStateTransition_Start::SetTargetMovementHeading  c:\sourcecode\asura_root\project\sniperv2\game\independent\entity\physicalobject\moves\sniper2_moves.h:1332
//   0x0175D240  Sniper2_Msg_Move_MovementStateTransition_Start::SetTargetMovementSpeed  c:\sourcecode\asura_root\project\sniperv2\game\independent\entity\physicalobject\moves\sniper2_moves.h:1333
//   0x0175D290  Sniper2_Msg_Move_MovementStateTransition_Start::SetHoldAnimAimingState  c:\sourcecode\asura_root\project\sniperv2\game\independent\entity\physicalobject\moves\sniper2_moves.h:1334
//   0x0175D2E0  Sniper2_Msg_Move_MovementStateTransition_Start::SetHoldAnimMovementState  c:\sourcecode\asura_root\project\sniperv2\game\independent\entity\physicalobject\moves\sniper2_moves.h:1335
//   0x0175D330  Sniper2_Msg_Move_MovementStateTransition_Start::SetHoldAnimRegion  c:\sourcecode\asura_root\project\sniperv2\game\independent\entity\physicalobject\moves\sniper2_moves.h:1336
//   0x0175D380  Sniper2_Msg_Move_MovementStateTransition_Start::SetHoldAnimIndex  c:\sourcecode\asura_root\project\sniperv2\game\independent\entity\physicalobject\moves\sniper2_moves.h:1337
//   0x0174F6A0  Sniper2_RangedWeapon_ClientEffectsHandler::GetEffectForLastActorAnim  c:\sourcecode\asura_root\project\sniperv2\game\independent\inventory\items\weapons\sniper2_rangedweapon_clienteffectshandler.h:125
//   0x0174B640  Sniper2_Vertebrate_AnimationHandler::`scalar deleting destructor'  (no line entries)
//   0x0174BD30  `Sniper2_Vertebrate_AnimationHandler::Initialise'::`28'::InitiallyHiddenSkinElementEnumerator::~InitiallyHiddenSkinElementEnumerator  (no line entries)
//   0x0174BD80  `Sniper2_Vertebrate_AnimationHandler::Initialise'::`28'::InitiallyHiddenSkinElementEnumerator::`scalar deleting destructor'  (no line entries)
//   0x0175D740  Sniper2_AnimState_Controller::`scalar deleting destructor'  (no line entries)
//   0x0175D900  Sniper2_AnimState_Blend::`scalar deleting destructor'  (no line entries)
//   0x0175DD90  Sniper2_AnimState_ControllerAnimation::`scalar deleting destructor'  (no line entries)
//   0x0175E510  Sniper2_AnimState_ControllerGroup::`scalar deleting destructor'  (no line entries)
//   0x01760590  Asura_Animation_IK_Chain_LOS::TLOSFunctorWrapper<Sniper2_Vertebrate_AnimationHandler::Sniper2_IK_LOSFunctor>::`scalar deleting destructor'  (no line entries)
//   0x017606C0  Asura_Animation_IK_Chain_LOS::TLOSFunctorWrapperBase::`scalar deleting destructor'  (no line entries)
//   0x01760730  Asura_Animation_IK_Chain_LOS::TLOSFunctorWrapperBase::TLOSFunctorWrapperBase  (no line entries)
//   0x01910DE0  `dynamic atexit destructor for 'Asura_AStarSearch<Sniper2_ServerEntity_TacticalNode,Sniper2_TacticalAStar_GenerateNodeHash>::s_xAStarNodeMempool''  (no line entries)
#endif
