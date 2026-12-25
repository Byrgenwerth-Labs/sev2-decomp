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
#include "Animation/IK/Asura_Animation_IK_Template.h"
#include "Animation/IK/Asura_Animation_IK_Template_System.h"
#include "Animation/Sniper2_Animation_BodyRig.h"
#include "Animation/Sniper2_AnimationBlend.h"
#include "Blueprint/Asura_Blueprint.h"
#include "Blueprint/Asura_Blueprint_System.h"
#include "Blueprint/Sniper2_Blueprint_HashIDs.h"
#include "Core/Asura_BitPacker.h"
#include "Core/Asura_DynamicBVH.h"
#include "Core/Asura_Timers.h"
#include "Core/Sniper2_CollisionAvoidance_Controller.h"
#include "Core/Sniper2_Game_Core.h"
#include "Core/Sniper2_Maths.h"
#include "Core/Sniper2_TacticalNavigation.h"
#include "Debugging/Asura_DebugText.h"
#include "Entity/Asura_Entity_System.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ClientEntity_Actor.h"
#include "Entity/PhysicalObject/Asura_PhysicalObject_AttachmentManager.h"
#include "Entity/PhysicalObject/Moves/Asura_Moves.h"
#include "Entity/PhysicalObject/Moves/Sniper2_Actor_Movement_System.h"
#include "Entity/PhysicalObject/Moves/Sniper2_Moves.h"
#include "Entity/PhysicalObject/Moves/Sniper2_Moves_AI.h"
#include "Entity/PhysicalObject/Turret/Sniper2_ClientEntity_Turret.h"
#include "Entity/Ragdoll/Asura_Ragdoll_Wrapper.h"
#include "FacialAnimation/Asura_FacialAnimation_AnimationHandler.h"
#include "FacialAnimation/Asura_FacialAnimation_AnimationHandler_PhysicalObject.h"
#include "FacialAnimation/Asura_FacialAnimation_Face.h"
#include "FacialAnimation/Asura_FacialAnimation_System.h"
#include "Interface/Asura_CommandConsole.h"
#include "Inventory/Items/Weapons/Sniper2_InventoryWeapon_RangedWeapon.h"
#include "Inventory/Items/Weapons/Sniper2_RangedWeapon_ClientEffectsHandler.h"
#include "Inventory/Sniper2_Inventory_Group.h"
#include "Inventory/Sniper2_Inventory_System.h"
#include "Knowledge/Sniper2_Knowledge.h"
#include "Network/Sniper2_Message_Compression.h"
#include "Network/Sniper2_Player.h"
#include "Physics/Asura_Physics_Ragdoll.h"
#include "Rendering/Asura_Skin_Instance.h"
// data: 0x01A39D14
static float dbg_fIKBlendOutTime = 0.2f;
// data: 0x01A39D18
static float dbg_fWeaponGroupTweenTime = 0.2f;
// data: 0x01A39D1C
static float dbg_fAimTweenTime = 0.2f;
// data: 0x01A39D20
static float dbg_fEnterExitCoverHoldTweenTime = 0.15f;
// data: 0x01A39D24
static const char *szROOTLEGSFLINCHGROUPNAME = "LegsFlinchGroup";
// data: 0x01A39D28
static const char *szROOTARMSFLINCHGROUPNAME = "ArmsFlinchGroup";
// data: 0x01A39D2C
static const char *szROOTTORSOFLINCHGROUPNAME = "TorsoFlinchGroup";
// data: 0x01A39D30
static const char *szWEAPON_ACTIONS_GROUPNAME = "WeaponActionsGroup";
// data: 0x01A39D34
static const char *szTHROWING_GROUPNAME = "ThrowingGroup";
// data: 0x01A39D38
static float dvs_fCoverChangeTweenTime = 0.3f;
// data: 0x01A39D3C
static float dvs_fSlowStanceTweenTime = 0.35f;
// data: 0x01A39D40
static float dvs_fFastStanceTweenTime = 0.15f;
// data: 0x01A39D44
static float dvs_fRehitWeight = 0.3f;
// data: 0x01A39D48
static float dvs_fFiringWeight = 0.15f;
// data: 0x01A39D4C
static float dvs_fRootBoneMaxMovement = 0.5f;
// data: 0x01A39D50
static float dbg_fVelocityMultiplier = 0.3f;
// data: 0x01A39D54
static float dbg_fBaseRagdollTweenTime = 0.18f;
// data: 0x01A39D58
static float dbg_fRagdollTimescaleAdjustmentOffset = 0.1f;
// data: 0x01A39D5C
static float dbg_fRagdollNoTweenTimescale = 0.2f;
// data: 0x01A39D60
static float dbg_fRagdollFadeMoveDownDist = 1.0f;
static float dgb_fRestFidgetTweenDuration = 0.5f;
// data: 0x01A39D68
static float dbg_fBankAnimsBlendRate = 3.0f;
// data: 0x01A39D6C
static float dbg_fWeaponStateChangeTweenTime = 0.1f;
// data: 0x01A39D70
static float dvs_aafStandardAccelerationRates[4][4] = { { 0.0f, 4.0f, 10.0f, 10.0f }, { 4.0f, 0.0f, 4.0f, 8.0f }, { 4.0f, 4.0f, 0.0f, 1.0f }, { 4.0f, 4.0f, 4.0f, 0.0f } };
// data: 0x01A39DB0
static float dvs_aafFiringAccelerationRates[4][4] = { { 0.0f, 4.0f, 10.0f, 10.0f }, { 4.0f, 0.0f, 4.0f, 8.0f }, { 10.0f, 10.0f, 0.0f, 1.0f }, { 10.0f, 10.0f, 10.0f, 0.0f } };
// data: 0x01A39DF0
static float dvs_aafSpecialistAccelerationRates[4][4] = { { 0.0f, 4.0f, 4.0f, 4.0f }, { 16.0f, 0.0f, 4.0f, 4.0f }, { 16.0f, 16.0f, 0.0f, 1.0f }, { 16.0f, 16.0f, 16.0f, 0.0f } };
// data: 0x01A39E30
static float dvs_aafAIStandardAccelerationRates[4][4] = { { 0.0f, 2.5f, 2.0f, 2.0f }, { 2.5f, 0.0f, 0.5f, 2.0f }, { 1.5f, 1.5f, 0.0f, 1.0f }, { 4.0f, 4.0f, 4.0f, 0.0f } };
// data: 0x01A39E70
static float dvs_aafAIFiringAccelerationRates[4][4] = { { 0.0f, 4.0f, 10.0f, 2.0f }, { 4.0f, 0.0f, 4.0f, 2.0f }, { 2.0f, 1.0f, 0.0f, 1.0f }, { 10.0f, 10.0f, 10.0f, 0.0f } };
// data: 0x01A39EB0
static float dvs_aafAISpecialistAccelerationRates[4][4] = { { 0.0f, 4.0f, 4.0f, 4.0f }, { 16.0f, 0.0f, 4.0f, 4.0f }, { 16.0f, 16.0f, 0.0f, 1.0f }, { 16.0f, 16.0f, 16.0f, 0.0f } };

// data: 0x01E68160
static Asura_AVector3 g_xDownVector(0.0f, 1.0f, 0.0f);
static float dbg_fWeaponSwitchAnimsTweenDuration = 0.1f;
// data: 0x01A39EF4
static const char *szTRANSITION_MOVE_REGION_EXTENSION = "Region";
// data: 0x01A39EF8
static const char *szTRANSITION_MOVE_ANIM_EXTENSION = "Anim";
// data: 0x01A39EFC
static const char *szHIGH = ".High";
// data: 0x01A09D54
static const unsigned short s_auExclusions[1] = { 0x8001 };
// data: 0x01A09D58
static const char *const szPLAY_ARMS = ".PlayArmsReaction";
// data: 0x01A09D5C
static const char *const szPLAY_LEGS = ".PlayLegsReaction";
// data: 0x01A09D60
static const char *const szPLAY_TORSO = ".PlayTorsoReaction";
// data: 0x01A09D64
static const char *const szPLAY_HEAD = ".PlayHeadReaction";
// data: 0x01A09D68
static const char *const szLEGFLINCH_USE_HITDIR = ".LegsUseHitDirection";
// data: 0x01A09D6C
static const char *const szARMFLINCH_USE_HITDIR = ".ArmsUseHitDirection";
// data: 0x01A09D70
static const char *const szTORSOFLINCH_USE_HITDIR = ".TorsoUseHitDirection";
// data: 0x01A09D74
static const char *const szHEADFLINCH_USE_HITDIR = ".HeadUseHitDirection";
// data: 0x01A09D78
static const char *const szWEIGHT_MODIFIER = ".WeightModifier";





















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









// match: 0x0174AF10
// Sniper2_Vertebrate_AnimationHandler::DestroyRagdoll
bool Sniper2_Vertebrate_AnimationHandler::DestroyRagdoll(bool bDestroyEntity)
{
    if (!IsRagdoll()) {

        return false;

    } else {

        Asura_AnimationAttachment *pxAttachment = m_xOwnerActor.GetParentAttachment();
        Asura_Skin_Instance &xSkinInstance = m_xOwnerActor.GetSkinInstance();


        xSkinInstance.RemoveFlags(0x400);
        if (pxAttachment != NULL) {

            pxAttachment->RemoveRenderFlags(0x8000000);
        }

        Asura_Ragdoll_Wrapper::Destroy(m_iRagdollHandle, bDestroyEntity);
        m_iRagdollHandle = -1;

        return true;
    }
}







// match: 0x0174B0A0
// Sniper2_Vertebrate_AnimationHandler::Sniper2_Vertebrate_AnimationHandler
Sniper2_Vertebrate_AnimationHandler::Sniper2_Vertebrate_AnimationHandler(Sniper2_ClientEntity_Actor &xOwner)
    : Sniper2_Actor_AnimationHandler(xOwner)
    , m_xOwnerVertebrate(xOwner)
    , m_iRagdollHandle(-1)
    , m_fMoveAngle(0.0f)
    , m_fSpeedParametric(0.0f)
    , m_pxCurrentSlowAnimData(NULL)
    , m_pxCurrentFastAnimData(NULL)
    , m_uFootstepsAACAHash(0u)
    , m_fCurrentBlendSpeed(0.0f)
    , m_fWorldspaceMoveAngle(0.0f)
    , m_fBankLeftTimer(0.0f)
    , m_fBankRightTimer(0.0f)
    , m_pxFacialAnimationHandler(NULL)
    , m_fLastFadeParametric(1.0f)
    , m_fDefaultDirectionBlendTweenTime(0.2f)
    , m_eCurrentSpeedGroupSlow(SNIPER2_MOVESPEED_IDLE)
    , m_eCurrentSpeedGroupFast(SNIPER2_MOVESPEED_SLOW)
    , m_xSmoothedMoveDirection(Asura_Vector_3(0.0f, 0.0f, 1.0f))
    , m_uCurrentWeapon(0u)
    , m_eMovementState(SNIPER2_MOVESTATE_NORMAL)
    , m_eAimingState(SNIPER2_AIM_LOW)
    , m_bIKSolverInitRequested(false)
    , m_bSentPlayerDeadMessage(false)
    , m_uNumHits(0u)
    , m_fSpeedRestrictionTimer(0.0f)
    , m_fRestrictionDuration(0.0f)
    , m_fFacialExpressionTimer(0.0f)
    , m_uFacialFlinchACHash(0u)
    , m_uFacialAnimControllerHash(0u)
    , m_uFacialAnimGroupHash(0u)
    , m_uLastAlertState(4u)
    , m_uRestAnimControllerHash(0u)
    , m_fFidgetRestFakeTweenTimer(999.0f)
    , m_bHasRecreatedState(false)






{
    for (unsigned int uSpeedItr = 0u; uSpeedItr < 2u; ++uSpeedItr) {

        m_auSpeedAACGHash[uSpeedItr] = 0u;
        m_auWeaponAACAHash[uSpeedItr] = 0u;
        m_afCurrentBlendDir[uSpeedItr] = 0.0f;
        m_auCurrentAnimBlendRegion[uSpeedItr] = 0xFFFFFFFF;
        m_auCurrentACWAnimIndex[uSpeedItr] = 0xFFFFFFFF;
        m_auLastAnimBlendRegion[uSpeedItr] = 0xFFFFFFFF;

        for (unsigned int uDirItr = 0u; uDirItr < 2u; ++uDirItr) {

            m_aauAACAHash[uSpeedItr][uDirItr] = 0u;
            m_aauAnimDurationModifier[uSpeedItr][uDirItr] = 1.0f;
        }

        m_auBankLeftAACAHash[uSpeedItr] = 0u;
        m_auBankRightAACAHash[uSpeedItr] = 0u;
    }

    m_fWeaponLoweredTimerProportion = Asura_Random::GetFloat(0.0f, 1.0f);

    for (unsigned int u = 0u; u < 2u; ++u) {

        m_auSkinHashes[u] = 0u;
    }
}








// match: 0x0174B6B0
// Sniper2_Vertebrate_AnimationHandler::~Sniper2_Vertebrate_AnimationHandler
Sniper2_Vertebrate_AnimationHandler::~Sniper2_Vertebrate_AnimationHandler()
{
    ASURA_ASSERT(m_pxBodyRig == NULL, "Still have a body rig, maybe AnimationHandler wasn't Shutdown before destroying?");
    ASURA_ASSERT(m_pxFidgetAnimHandler == NULL, "Still have a fidget animation handler, maybe AnimationHandler wasn't Shutdown before destroying?");


    DisableFacialAnimation();

}



// match: 0x0174B800
// Sniper2_Vertebrate_AnimationHandler::Initialise
void Sniper2_Vertebrate_AnimationHandler::Initialise()
{
    Sniper2_Actor_AnimationHandler::Initialise();

    ASURA_ASSERT(m_pxBodyRig == NULL, "Already have a body rig, maybe AnimationHandler wasn't Shutdown before re-initialising?");
    m_pxBodyRig = new Sniper2_Animation_BodyRig(m_xOwnerVertebrate);

    ASURA_ASSERT(m_pxFidgetAnimHandler == NULL, "Already have a fidget animation engine, maybe AnimationHandler wasn't Shutdown before re-initialising?");
    m_pxFidgetAnimHandler = new Sniper2_Actor_FidgetAnimHandler(m_xOwnerVertebrate);

    m_bIKSolverInitRequested = true;
    InitialiseIKSolver();
    m_bIKSolverInitRequested = false;













    const Asura_Blueprint *pxBlueprint = m_xOwnerActor.GetBlueprint();

    if (pxBlueprint != NULL) {

        m_fRestrictionDuration = pxBlueprint->GetParameterAsFloat(0x15BDDBFA, 0.0f);

        if (m_pxAnimation != NULL) {
            // vtable: 0x01A0A0D4
            class InitiallyHiddenSkinElementEnumerator : public Asura_Blueprint_ParameterEnumerator_ByHash {
            public:
                // match: 0x0174BBC0
                InitiallyHiddenSkinElementEnumerator(Asura_Animation &xAnim) : m_xAnimation(xAnim) { }
                // match: 0x0174BC30
                virtual void BeginEnumeration() { }
                // match: 0x0174BC70
                virtual bool Enumerate(const unsigned int uIndex, const unsigned int uNameHash, const Asura_Value &xValue) {
                    int iElement = xValue.GetIntValue();
                    if (iElement >= 0) {

                        m_xAnimation.SetSkinElementVisibility(iElement, false);
                    }
                    return true;
                }
                virtual void EndEnumeration(const bool bSuccess) { }
            private:
                Asura_Animation &m_xAnimation;
            };
            InitiallyHiddenSkinElementEnumerator xEnumerator(*m_pxAnimation);

            pxBlueprint->EnumerateParameters(0x57D947D9, 2u, xEnumerator);
        }
    }

    m_uFacialAnimGroupHash = 0xE4142E50;
    Asura_AnimationBlend *pxBlend = new Asura_AnimationBlend(1.0f);
    Asura_AnimationController_Group *pxFacialAnimGroup = GetAnimation()->CreateControllerGroup(m_uFacialAnimGroupHash, 5u, 0x6000, pxBlend, NULL);
    m_uFacialAnimGroupHash = pxFacialAnimGroup->GetControllerHash();
}

// match: 0x0174BDF0
void Sniper2_Vertebrate_AnimationHandler::Shutdown() {

    DisableFacialAnimation();



    ShutdownIKSolver();

    if (IsRagdoll()) {

        Asura_Ragdoll_Wrapper::Destroy(m_iRagdollHandle, false);
        m_iRagdollHandle = -1;
    }

    delete m_pxBodyRig;
    m_pxBodyRig = NULL;

    Sniper2_Actor_AnimationHandler::Shutdown();

    for (unsigned int u = 0u; u < 2u; ++u) {

        m_auSkinHashes[u] = 0u;
    }
}
// match: 0x0174BF40
// stop: relocation CRC: ucIgnore scope 16 vs 15 (+1 before L566); all ifs braced, ASURA_ASSERTF matches siblings, empty if/else add +3/+2 scopes; remastered shares exact 10-line gap 526..537 (+35)
void Sniper2_Vertebrate_AnimationHandler::UpdateSkin()
{
    {









        m_uSkinHash = m_xOwnerVertebrate.GetSkinHashIDByIndex(0u);
        unsigned int uFirstIndex = 0u;


        if (m_pxAnimation == NULL) {

            m_pxAnimation = new Asura_Animation(m_uSkinHash);

            ++uFirstIndex;
        }


        if (m_pxAnimation != NULL) {

            const Asura_Hierarchy_Skin *pxFirstSkin = m_pxAnimation->GetSkin(0u);


            for (unsigned int u = uFirstIndex; u < 2u; ++u) {


                unsigned int uSkinHash = m_xOwnerVertebrate.GetSkinHashIDByIndex(u);

                m_auSkinHashes[u] = uSkinHash;

                const Asura_Hierarchy_Skin *pxNewSkin = Asura_Animation_System::GetSkinByHash(uSkinHash);

                if (pxNewSkin == NULL) {


                    ASURA_ASSERTF(m_auSkinHashes[u] == ASURA_HASH_ID_UNSET, "Failed to find skin with hash %08x.", m_auSkinHashes[u]);

                } else {


                    if (u == 0u || pxFirstSkin == NULL || pxFirstSkin->NumberOfBones == pxNewSkin->NumberOfBones) {

                        m_pxAnimation->SetSkin(uSkinHash, u);
                    }
                }
            }
        }
    }


    EnableFacialAnimation();
}


// match: 0x0174C1A0
// Sniper2_Vertebrate_AnimationHandler::Update
void Sniper2_Vertebrate_AnimationHandler::Update()
{



    if (0.0f >= Asura_Timers::GetGameTimeScale()) { return; }

    if (!m_xOwnerActor.IsDead() && !IsRagdoll() && !m_bHasRecreatedState) {

        UpdateMovementParametrics();
        Sniper2_MovementState ePrevious = m_eMovementState;
        UpdateAnimState();
        UpdateWeaponAnims(ePrevious);
        UpdateAimAndTurnAnims();

        EnableFacialAnimation();
    }

    else if (IsRagdoll()) {


        DisableFacialAnimation();
    }



    if (!m_xOwnerActor.GetGroundType() || (m_xOwnerActor.IsDead() && !m_xOwnerActor.IsMoveInProgress())) {

        if (m_xOwnerActor.IsDead()) {

            m_xIKSolver.DisableRootBoneShift();
        }

        m_xIKSolver.DisableRootBoneMovement(dbg_fIKBlendOutTime);

    } else {

        m_xIKSolver.EnableRootBoneMovement(dbg_fIKBlendOutTime);
    }


    if (m_xOwnerActor.IsDead() && m_iRagdollHandle == -1) {

        bool bDontRagdollNow = false;
        if (m_xOwnerActor.IsLocalPlayer()) {

            Sniper2_Player *pxPlayer = Sniper2_Game_Core::GetPlayer();
            if (pxPlayer != NULL && pxPlayer->IsBulletCamActive()) {

                bDontRagdollNow = true;
            }
        }

        if (!bDontRagdollNow) {

            if (m_uDeathAnimController != 0u) {


                const Asura_AnimationController_Animation *pxController = m_pxAnimation->GetControllerAnimationFromHash(m_uDeathAnimController);
                if (pxController == NULL || pxController->IsFinished()) {

                    m_xOwnerActor.MakeRagdoll(Asura_Maths::ZeroVector3, Asura_Maths::ZeroVector3, NULL, NULL);
                }
            }
        }
    }

    if (IsRagdoll()) {

        Asura_Ragdoll_Wrapper *pxRagdollWrapper = Asura_Ragdoll_Wrapper::GetRagdollWrapper(m_iRagdollHandle);
        if (m_pxAnimation != NULL && pxRagdollWrapper != NULL && pxRagdollWrapper->IsFadingOut()) {

            UpdateRagdollFading(pxRagdollWrapper);
        }

        if (pxRagdollWrapper != NULL) {

            StartRagdollFadingIfAppropriate(pxRagdollWrapper);
        }
    }

    Sniper2_Actor_AnimationHandler::Update();

    UpdateIKChainsStatus(false);

    if (!AreAnyFlinchPlaying() && m_uNumHits != 0u) {

        m_fSpeedRestrictionTimer -= Asura_Timers::GetGameTimeSlice();
        if (0.0f >= m_fSpeedRestrictionTimer) {

            m_uNumHits = 0u;
            m_fSpeedRestrictionTimer = 0.0f;
        }
    }

    if (m_xOwnerActor.IsPlayer() && GetCurrentAnimStateData()) {

        float fMin = GetCurrentAnimStateData()->GetWeaponLoweredMinTimer();
        float fMax = GetCurrentAnimStateData()->GetWeaponLoweredMaxTimer();
        bool bKindOfTween = true;

        if (m_pxFidgetAnimHandler != NULL && m_pxFidgetAnimHandler->IsPlayingFidget()) {

            fMin = Sniper2_Actor_FidgetAnimHandler::GetRestMinTimerOverride();
            fMax = Sniper2_Actor_FidgetAnimHandler::GetRestMaxTimerOverride();

        } else {


            if (m_xOwnerActor.GetCurrentWeapon() && m_xOwnerActor.GetCurrentWeapon()->IsUsing(false) && m_xOwnerActor.GetCurrentWeapon()->GetUsageType() != 1u) {

                bKindOfTween = false;
                m_fFidgetRestFakeTweenTimer = dgb_fRestFidgetTweenDuration;
            }
        }

        float fTimer = (fMax - fMin) * m_fWeaponLoweredTimerProportion + fMin;

        Asura_AnimationController_Animation *pxController = m_pxAnimation ? m_pxAnimation->GetControllerAnimationFromHash(m_uRestAnimControllerHash) : NULL;
        if (pxController != NULL) {

            float fCurrent = pxController->GetParametricTimer();
            if (fTimer != fCurrent) {

                if (bKindOfTween && dgb_fRestFidgetTweenDuration > m_fFidgetRestFakeTweenTimer) {

                    float fTimeLeft = dgb_fRestFidgetTweenDuration - m_fFidgetRestFakeTweenTimer;
                    float fSlice = Asura_Timers::GetGameTimeSlice();
                    fTimeLeft = Asura_Maths::Max(fSlice, fTimeLeft);
                    fTimer = Asura_Maths::Lerp(fCurrent, fTimer, fSlice / fTimeLeft);
                    m_fFidgetRestFakeTweenTimer += fSlice;
                }
                pxController->SetParametricTimer(fTimer, true);
            }
        } else {
            if (dgb_fRestFidgetTweenDuration > m_fFidgetRestFakeTweenTimer) {

                m_fFidgetRestFakeTweenTimer += Asura_Timers::GetGameTimeSlice();
            }
        }
    }
    UpdateFacialExpression();
}
// match: 0x0174CD50
// Sniper2_Vertebrate_AnimationHandler::UpdateFacialExpression
void Sniper2_Vertebrate_AnimationHandler::UpdateFacialExpression()
{
    if (m_xOwnerActor.IsRagdoll() || m_xOwnerActor.IsDead() || m_bHasRecreatedState) {

        return;
    }

    unsigned int uAlertState = m_xOwnerActor.GetCurrentAlertState();


    if (m_xOwnerActor.IsInitiallyAlerted() && m_uLastAlertState != 3u) {

        uAlertState = 2u;

        if (m_uLastAlertState == 2u) {

            Asura_AnimationController_Animation *pxFacialAnimController = GetAnimation()->GetControllerAnimationFromHash(m_uFacialAnimControllerHash);

            if (pxFacialAnimController == NULL) {

                uAlertState = 3u;

            } else if (pxFacialAnimController->IsFinished()) {

                uAlertState = 3u;
            }
        }
    }

    m_fFacialExpressionTimer -= Asura_Timers::GetGameTimeSlice();

    if ((0.0f >= m_fFacialExpressionTimer && uAlertState != 2u) || uAlertState != m_uLastAlertState) {

        Asura_Blueprint *pxBlueprint = m_xOwnerActor.GetBlueprint();

        if (pxBlueprint != NULL) {

            unsigned int uFacialBlueprintHash = pxBlueprint->GetParameterAsHash(0xA8D34B0Fu, 0u);

            if (uFacialBlueprintHash != 0u) {

                Asura_Blueprint *pxFacialExpressionBP = Asura_Blueprint_System::GetBlueprintByHashID(0xA8D34B0Fu, uFacialBlueprintHash);

                if (pxFacialExpressionBP != NULL) {

                    unsigned int uAnimHashID = 0u;

                    switch (uAlertState) {
                    case 2u: {



                        unsigned int uAlrtBP = pxFacialExpressionBP->GetParameterAsHash(0xE98C4E0Au, 0u);
                        Asura_Blueprint *pxExpressionBP = Asura_Blueprint_System::GetBlueprintByHashID(0xA8D34B0Fu, uAlrtBP);

                        if (pxExpressionBP != NULL) {

                            unsigned int uNumExpressions = pxExpressionBP->GetParameterAsInt(0x6048C595u, 0);
                            unsigned int uFacialParamHash = 0u;

                            if (uNumExpressions <= 1u) {

                                uFacialParamHash = 0x3E6E3065u;

                            } else {

                                uFacialParamHash = Asura_Random::GetIntU(0u, uNumExpressions - 1u) + 0x3E6E3065u;
                            }

                            uAnimHashID = pxExpressionBP->GetParameterAsHash(uFacialParamHash, 0u);
                        }
                    }
                    break;

                    case 1u: {


                        unsigned int uSupsBP = pxFacialExpressionBP->GetParameterAsHash(0x07F6FB5Du, 0u);
                        Asura_Blueprint *pxExpressionBP = Asura_Blueprint_System::GetBlueprintByHashID(0xA8D34B0Fu, uSupsBP);

                        if (pxExpressionBP != NULL) {

                            unsigned int uNumExpressions = pxExpressionBP->GetParameterAsInt(0x6048C595u, 0);
                            unsigned int uFacialParamHash = 0u;

                            if (uNumExpressions <= 1u) {

                                uFacialParamHash = 0xDE8E1E32u;

                            } else {

                                uFacialParamHash = Asura_Random::GetIntU(0u, uNumExpressions - 1u) + 0xDE8E1E32u;
                            }

                            uAnimHashID = pxExpressionBP->GetParameterAsHash(uFacialParamHash, 0u);
                        }
                    }
                    break;

                    case 3u: {


                        unsigned int uAggBP = pxFacialExpressionBP->GetParameterAsHash(0x445FDC04u, 0u);
                        Asura_Blueprint *pxExpressionBP = Asura_Blueprint_System::GetBlueprintByHashID(0xA8D34B0Fu, uAggBP);

                        if (pxExpressionBP != NULL) {

                            unsigned int uNumExpressions = pxExpressionBP->GetParameterAsInt(0x6048C595u, 0);
                            unsigned int uFacialParamHash = 0u;

                            if (uNumExpressions <= 1u) {

                                uFacialParamHash = 0xCF45282Bu;

                            } else {

                                uFacialParamHash = Asura_Random::GetIntU(0u, uNumExpressions - 1u) + 0xCF45282Bu;
                            }

                            uAnimHashID = pxExpressionBP->GetParameterAsHash(uFacialParamHash, 0u);
                        }
                    }
                    break;

                    default: {



                        unsigned int uPassBP = pxFacialExpressionBP->GetParameterAsHash(0xD0CA6F27u, 0u);
                        Asura_Blueprint *pxExpressionBP = Asura_Blueprint_System::GetBlueprintByHashID(0xA8D34B0Fu, uPassBP);

                        if (pxExpressionBP != NULL) {

                            unsigned int uNumExpressions = pxExpressionBP->GetParameterAsInt(0x6048C595u, 0);
                            unsigned int uFacialParamHash = 0u;

                            if (uNumExpressions <= 1u) {

                                uFacialParamHash = 0x357D9E28u;

                            } else {

                                uFacialParamHash = Asura_Random::GetIntU(0u, uNumExpressions - 1u) + 0x357D9E28u;
                            }

                            uAnimHashID = pxExpressionBP->GetParameterAsHash(uFacialParamHash, 0u);
                        }
                    }
                    }



                    if (uAnimHashID != 0u) {

                        Asura_AnimationController_Group *pxFacialAnimGroup = GetAnimation()->GetControllerGroupFromHash(m_uFacialAnimGroupHash);
                        Asura_AnimationBlend_Tween *pxFacialAnimBlend = new Asura_AnimationBlend_Tween(0.2f, false);
                        pxFacialAnimBlend->SetPlayOnStateIn(true);

                        unsigned int uFlags = 0x1000Du;

                        if (uAlertState == 2u) {

                            uFlags = 0xDu;
                        }

                        Asura_AnimationController_Animation *pxFacialAnimController = GetAnimation()->CreateControllerAnimation(uFlags, 0x6000u, uAnimHashID, pxFacialAnimBlend, pxFacialAnimGroup);
                        m_uFacialAnimControllerHash = pxFacialAnimController->GetControllerHash();
                        m_fFacialExpressionTimer = 10.0f;
                    }
                }
            }
        }
    }

    m_uLastAlertState = uAlertState;
}
// data: 0x01E68158
static float dbg_fBankAnimsMinRateOfTurn = Pi * 0.1f;
// data: 0x01E68170
static float dbg_fRotateDirectionMaxAngle = Asura_Maths::DegToRad(120.0f);



























































// match: 0x0174D480
// Sniper2_Vertebrate_AnimationHandler::UpdateMovementParametrics
void Sniper2_Vertebrate_AnimationHandler::UpdateMovementParametrics()
{
    if (m_xOwnerActor.IsControlledByBulletCam()) {


        return;
    }

    Asura_Vector_3 xBaseTargetMoveDir(Asura_Maths::ZeroVector3);
    Sniper2_MovementSpeed eBaseTargetSpeed = SNIPER2_MOVESPEED_IDLE;

    if (m_xOwnerActor.IsLocalPlayer() || (m_xOwnerActor.IsAIActor() && Asura_Network::IsServer())) {


        Asura_AVector3 xMovementDirection;
        m_xOwnerActor.GetMovementDirection(xMovementDirection);
        xBaseTargetMoveDir = xMovementDirection;

        const Asura_Matrix_3x3 &xOrientation = m_xOwnerActor.GetCurrentOrientation();
        xBaseTargetMoveDir = xOrientation.ApplyTranspose(xBaseTargetMoveDir);

        eBaseTargetSpeed = m_xOwnerActor.GetMovementSpeed();

    } else {

        Asura_Vector_3 xVel;
        m_xOwnerActor.GetCurrentVelocity(xVel);
        const Asura_Matrix_3x3 &xOri = m_xOwnerActor.GetCurrentOrientation();
        Asura_Vector_3 xDown(xOri.e12, xOri.e22, xOri.e32);
        xVel = xVel - xDown * (xVel * xDown);
        xBaseTargetMoveDir = xOri.ApplyTranspose(xVel);

        eBaseTargetSpeed = m_xOwnerActor.GetMovementSpeed();
    }
    xBaseTargetMoveDir.Normalise();

    Sniper2_MovementSpeed eTargetSpeed = eBaseTargetSpeed;
    Asura_Vector_3 xMoveDir(xBaseTargetMoveDir);
    Asura_Vector_3 xCurrent(m_xSmoothedMoveDirection.GetCurrentValue());
    Asura_Vector_3 xMoveDirChange = xMoveDir - xCurrent;

    float fTargetAngle = Asura_Maths::ArcTangent(xBaseTargetMoveDir.GetX(), xBaseTargetMoveDir.GetZ());
    float fAngleDiff = Asura_Maths::Abs(Asura_Maths::RadiansToZeroCentredRange(m_fMoveAngle - fTargetAngle));

    bool bInstantDirectionUpdate = false;
    bool bInstantSpeedUpdate = false;
    bool bDirectionChange = false;

    if (m_xOwnerActor.IsAIActor() && m_uNumHits != 0u) {

        eTargetSpeed = static_cast<Sniper2_MovementSpeed>(Asura_Maths::ClampToRange<int>(eTargetSpeed - m_uNumHits, 0, eTargetSpeed));
    }

    if (!GetCanUpdateAnimStateData()) {


        bInstantDirectionUpdate = true;
        bInstantSpeedUpdate = true;
    }

    if (m_xOwnerActor.IsInCover(false) && (!m_xOwnerActor.IsEmergedTop() || m_xOwnerActor.IsMoveInProgress())) {

        if (m_xOwnerActor.IsFacingLeftInCover()) {

            xMoveDir = Asura_Vector_3(1.0f, 0.0f, 0.0f);

        } else if (m_xOwnerActor.IsFacingRightInCover()) {

            xMoveDir = Asura_Vector_3(-1.0f, 0.0f, 0.0f);

        } else {

            xMoveDir = Asura_Maths::ZeroVector3;
        }


        if (!xMoveDir.ApproximatelyEquals(xCurrent, 1e-006f) && (m_eCurrentSpeedGroupSlow != SNIPER2_MOVESPEED_IDLE || m_fSpeedParametric > 0.0f)) {

            eTargetSpeed = SNIPER2_MOVESPEED_IDLE;
            xMoveDir.x = -xMoveDir.x;
            bDirectionChange = true;
        }

        bInstantDirectionUpdate = true;

    } else if (m_fSpeedParametric == 0.0f && m_eCurrentSpeedGroupSlow == SNIPER2_MOVESPEED_IDLE) {

        bInstantDirectionUpdate = true;

    } else if (m_xOwnerActor.IsPlayer() && fAngleDiff > dbg_fRotateDirectionMaxAngle) {

        eTargetSpeed = SNIPER2_MOVESPEED_IDLE;
        xMoveDir = xCurrent;
        bDirectionChange = true;
    }


    if (m_xOwnerActor.IsEnteringCover() || m_xOwnerActor.IsAtEndOfCover() || m_xOwnerActor.IsEmergingFromCover() || (m_xOwnerActor.IsEmergedFromCover() && !m_xOwnerActor.IsEmergedTop())) {

        eTargetSpeed = SNIPER2_MOVESPEED_IDLE;
    }





    const float fTimeSlice = Asura_Timers::GetGameTimeSlice();

    if (xMoveDir.MagnitudeSquared() > 0.001f) {

        if (bInstantDirectionUpdate) {

            m_xSmoothedMoveDirection.SetTargetValue(xMoveDir, 0.0f);
        }
        else {

            const float fCosineAngleChange = xMoveDir * xCurrent;
            if (0.9999f > fCosineAngleChange) {

                float fMinAngVel;
                float fMaxAngVel;
                float fMaxAngleForMinAngVel;
                float fMinAngleForMinAngVel;

                m_xOwnerActor.GetMovementDirectionInterpolationData(fMinAngVel, fMaxAngVel, fMaxAngleForMinAngVel, fMinAngleForMinAngVel);


                m_xSmoothedMoveDirection.SetTargetWithAngularVelocity(xMoveDir, fMaxAngleForMinAngVel, fMinAngVel, fMinAngleForMinAngVel, fMaxAngVel);
            }
        }
    }
    m_xSmoothedMoveDirection.UpdateTimer(fTimeSlice);

    xMoveDir = m_xSmoothedMoveDirection.GetCurrentValue();
    xMoveDir.Normalise();

    const float fObjectSpaceMoveDirAngle = -Asura_Maths::RadiansToZeroMinimumRange(Asura_Maths::Deg360 - Asura_Maths::ArcTangent(xMoveDir.GetX(), xMoveDir.GetZ()));
    m_fMoveAngle = fObjectSpaceMoveDirAngle;

    const Sniper2_InventoryWeapon_RangedWeapon *pxCurrentWeapon = m_xOwnerActor.GetCurrentWeapon();

    const bool bFiring = pxCurrentWeapon != NULL && pxCurrentWeapon->IsUsing(false) && pxCurrentWeapon->GetCurrentUsageType() != 1u;

    if (!m_xOwnerActor.IsChangeToRunAllowed() && eTargetSpeed > SNIPER2_MOVESPEED_SLOW) {

        eTargetSpeed = SNIPER2_MOVESPEED_SLOW;
    }



    if (!m_xOwnerActor.IsMoveInProgress() && m_xMoveNextAnimOverrideData.m_uFlags == 0u && fTimeSlice > 0.0f) {




        const Asura_Blueprint *pxMovesBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(0x29B7D08Bu, m_xOwnerActor.GetMovesBPHashID());

        if (pxMovesBlueprint != NULL) {

            Sniper2_AimingState eAimingState = GetNewAimingState();
            Sniper2_MovementState eMovementState = GetNewMovementState();
            const Sniper2_InventoryWeapon_RangedWeapon *pxWeapon = m_xOwnerActor.GetCurrentWeapon();
            unsigned int uWeaponBPHash = pxWeapon ? pxWeapon->GetItemBlueprintHash() : 0u;
            ASURA_ASSERTF(uWeaponBPHash, "Actor %u has no current weapon", m_uOwnerGuid);

            bool bMoveStarted = false;
            if (bDirectionChange) {




                for (Sniper2_MovementSpeed eTestSpeed = eBaseTargetSpeed;
                    !bMoveStarted && eTestSpeed > SNIPER2_MOVESPEED_IDLE;
                    eTestSpeed = static_cast<Sniper2_MovementSpeed>(eTestSpeed - 1)) {



                    const Sniper2_Actor_AnimStateData *pxTestData = Sniper2_Actor_AnimStateData::GetAnimStateData(uWeaponBPHash, eAimingState, eMovementState, eTestSpeed);

                    bMoveStarted = StartTransitionMove(pxMovesBlueprint, pxTestData, fTargetAngle, eTestSpeed, false);
                }
            }

            if (!bMoveStarted && !m_xOwnerActor.IsAtEndOfCover()) {





                Sniper2_MovementSpeed eCurrentSpeed = m_fSpeedParametric >= 0.5f ? m_eCurrentSpeedGroupFast : m_eCurrentSpeedGroupSlow;
                const int iIncrement = eTargetSpeed > eCurrentSpeed ? -1 : 1;


                for (Sniper2_MovementSpeed eTestSpeed = eTargetSpeed;
                    !bMoveStarted && eTestSpeed != eCurrentSpeed;
                    eTestSpeed = static_cast<Sniper2_MovementSpeed>(eTestSpeed + iIncrement)) {



                    const Sniper2_Actor_AnimStateData *pxTestData = Sniper2_Actor_AnimStateData::GetAnimStateData(uWeaponBPHash, eAimingState, eMovementState, eTestSpeed);

                    bMoveStarted = StartTransitionMove(pxMovesBlueprint, pxTestData, m_fMoveAngle, eTestSpeed, false);
                }

                if (!bMoveStarted) {




                    const Sniper2_Actor_AnimStateData *pxTestData = Sniper2_Actor_AnimStateData::GetAnimStateData(uWeaponBPHash, eAimingState, eMovementState, eCurrentSpeed);

                    bMoveStarted = StartTransitionMove(pxMovesBlueprint, pxTestData, m_fMoveAngle, eCurrentSpeed, true);
                }
            }
        }
    }



    float fTimeLeft = Asura_Timers::GetGameTimeSlice();

    while (fTimeLeft > 0.0f) {

        if (eTargetSpeed >= m_eCurrentSpeedGroupFast) {

            if (bInstantSpeedUpdate) {

                m_eCurrentSpeedGroupSlow = static_cast<Sniper2_MovementSpeed>(eTargetSpeed - 1);
                m_eCurrentSpeedGroupFast = eTargetSpeed;
                m_fSpeedParametric = 1.0f;
                fTimeLeft = 0.0f;

            } else if (m_fSpeedParametric == 1.0f) {

                if (eTargetSpeed > m_eCurrentSpeedGroupFast) {

                    m_eCurrentSpeedGroupSlow = static_cast<Sniper2_MovementSpeed>(m_eCurrentSpeedGroupSlow + 1);
                    m_eCurrentSpeedGroupFast = static_cast<Sniper2_MovementSpeed>(m_eCurrentSpeedGroupFast + 1);
                    m_fSpeedParametric = 0.0f;

                } else {

                    fTimeLeft = 0.0f;
                }

            } else {


                float fChangeRate = 0.0f;
                if (m_xOwnerActor.IsAIActor()) {


                    fChangeRate = bFiring ? dvs_aafAIFiringAccelerationRates[m_eCurrentSpeedGroupSlow][eTargetSpeed] : dvs_aafAIStandardAccelerationRates[m_eCurrentSpeedGroupSlow][eTargetSpeed];

                } else {


                    fChangeRate = bFiring ? dvs_aafFiringAccelerationRates[m_eCurrentSpeedGroupSlow][eTargetSpeed] : dvs_aafStandardAccelerationRates[m_eCurrentSpeedGroupSlow][eTargetSpeed];
                }
                float fChange = fChangeRate * fTimeLeft;
                if (fChange > 1.0f - m_fSpeedParametric) {

                    fTimeLeft -= (1.0f - m_fSpeedParametric) / fChangeRate;
                    m_fSpeedParametric = 1.0f;

                } else {

                    m_fSpeedParametric += fChange;
                    fTimeLeft = 0.0f;
                }
            }

        } else {

            if (bInstantSpeedUpdate) {

                m_eCurrentSpeedGroupSlow = eTargetSpeed;
                m_eCurrentSpeedGroupFast = static_cast<Sniper2_MovementSpeed>(eTargetSpeed + 1);
                m_fSpeedParametric = 0.0f;
                fTimeLeft = 0.0f;

            } else if (m_fSpeedParametric == 0.0f) {

                if (eTargetSpeed < m_eCurrentSpeedGroupSlow) {

                    m_eCurrentSpeedGroupSlow = static_cast<Sniper2_MovementSpeed>(m_eCurrentSpeedGroupSlow - 1);
                    m_eCurrentSpeedGroupFast = static_cast<Sniper2_MovementSpeed>(m_eCurrentSpeedGroupFast - 1);
                    m_fSpeedParametric = 1.0f;

                } else {

                    fTimeLeft = 0.0f;
                }

            } else {

                float fChangeRate;
                float fChange;
                if (m_xOwnerActor.IsAIActor()) {

                    if (bDirectionChange) {

                        fChangeRate = dvs_aafAISpecialistAccelerationRates[m_eCurrentSpeedGroupFast][eTargetSpeed];

                    } else {


                        fChangeRate = bFiring ? dvs_aafAIFiringAccelerationRates[m_eCurrentSpeedGroupFast][eTargetSpeed] : dvs_aafAIStandardAccelerationRates[m_eCurrentSpeedGroupFast][eTargetSpeed];
                    }

                } else {

                    if (bDirectionChange) {

                        fChangeRate = dvs_aafSpecialistAccelerationRates[m_eCurrentSpeedGroupFast][eTargetSpeed];

                    } else {


                        fChangeRate = bFiring ? dvs_aafFiringAccelerationRates[m_eCurrentSpeedGroupFast][eTargetSpeed] : dvs_aafStandardAccelerationRates[m_eCurrentSpeedGroupFast][eTargetSpeed];
                    }
                }
                fChange = fChangeRate * fTimeLeft;
                if (fChange > m_fSpeedParametric) {

                    fTimeLeft -= m_fSpeedParametric / fChangeRate;
                    m_fSpeedParametric = 0.0f;

                } else {

                    m_fSpeedParametric -= fChange;
                    fTimeLeft = 0.0f;
                }
            }
        }
    }

    m_fSpeedParametric = Asura_Maths::ClampToRange(m_fSpeedParametric, 0.0f, 1.0f);


    if (fTimeSlice > 0.0001f) {

        Asura_Euler_3 xEuler;
        xEuler.FromMatrix(m_xOwnerActor.GetCurrentOrientation());
        const float fNewWorldspaceMoveAngle = m_fMoveAngle + xEuler.y;


        const float fActualChange = Asura_Maths::RadiansToZeroCentredRange(fNewWorldspaceMoveAngle - m_fWorldspaceMoveAngle);
        const float fChangeRate = fActualChange / fTimeSlice;
        const float fBankChange = dbg_fBankAnimsBlendRate * fTimeSlice;
        if (fChangeRate > dbg_fBankAnimsMinRateOfTurn) {

            m_fBankLeftTimer -= fBankChange;
            m_fBankRightTimer += fBankChange;

        } else if (-dbg_fBankAnimsMinRateOfTurn > fChangeRate) {

            m_fBankLeftTimer += fBankChange;
            m_fBankRightTimer -= fBankChange;

        } else {

            m_fBankLeftTimer -= fBankChange;
            m_fBankRightTimer -= fBankChange;
        }
        m_fBankLeftTimer = Asura_Maths::ClampToRange(m_fBankLeftTimer, 0.0f, 1.0f);
        m_fBankRightTimer = Asura_Maths::ClampToRange(m_fBankRightTimer, 0.0f, 1.0f);
        m_fWorldspaceMoveAngle = fNewWorldspaceMoveAngle;
    }
}


// match: 0x0174F2D0
void Sniper2_Vertebrate_AnimationHandler::UpdateWeaponAnims(Sniper2_MovementState ePreviousState)
{
    if (m_eMovementState != ePreviousState) {


        if (m_uWeaponActionGroupHash != 0u) {

            Asura_AnimationController_Group *pxWeaponGroup = m_pxAnimation->GetControllerGroupFromHash(m_uWeaponActionGroupHash);

            Sniper2_InventoryWeapon_RangedWeapon *pxWeapon = m_xOwnerActor.GetCurrentWeapon();
            if (pxWeaponGroup != NULL && pxWeapon != NULL) {

                bool bNoNeedToRestart = false;
                const Sniper2_RangedWeapon_ClientEffectsHandler *pxEffectHandler = pxWeapon->GetClientEffectsHandler();
                Sniper2_RangedWeapon_ClientEffectsHandler::EffectType eEffect = Sniper2_RangedWeapon_ClientEffectsHandler::NUM_EFFECT_TYPES;
                unsigned int uActivationDeltaAnimHash = 0u;
                unsigned int uActivationAnimHash = 0u;

                Asura_AnimationController_Animation *pxAnim = static_cast<Asura_AnimationController_Animation *>(pxWeaponGroup->GetFirstChildController());
                bool bAnimFinished = pxAnim != NULL && (pxAnim->IsFinished() || pxAnim->IsFinishing());

                if (bAnimFinished) {

                    bNoNeedToRestart = true;
                }
                else if (!m_xOwnerActor.IsSwappingWeapon() && pxEffectHandler != NULL && !bAnimFinished) {


                    eEffect = pxEffectHandler->GetEffectForLastActorAnim();
                    if (eEffect != Sniper2_RangedWeapon_ClientEffectsHandler::NUM_EFFECT_TYPES) {


                        unsigned int uNewStateActorAnim = pxEffectHandler->GetActorAnimForEffectType(eEffect, NULL, NULL, NULL, NULL);
                        bNoNeedToRestart = pxAnim != NULL ? pxAnim->GetAnimationHash() == uNewStateActorAnim : true;
                    }
                    else {


                        bNoNeedToRestart = true;
                    }
                }
                else if (m_xOwnerActor.IsSwappingWeapon()) {

                    uActivationAnimHash = pxWeapon->GetActivationActorAnim(&uActivationDeltaAnimHash);
                    bNoNeedToRestart = pxAnim != NULL ? pxAnim->GetAnimationHash() == uActivationAnimHash : true;
                }

                if (!bNoNeedToRestart) {


                    float fTimer = pxAnim != NULL ? pxAnim->GetParametricTimer() : 0.0f;
                    FinishCurrentWeaponAction();


                    if (m_xOwnerActor.IsSwappingWeapon()) {

                        OnWeaponTweening(uActivationAnimHash, uActivationDeltaAnimHash, false, fTimer);
                    }
                    else {


                        if (pxEffectHandler != NULL) {

                            if (eEffect != Sniper2_RangedWeapon_ClientEffectsHandler::NUM_EFFECT_TYPES) {

                                pxWeapon->RestartEffectActorAnim(eEffect, fTimer);
                            }
                        }
                    }
                }
            }
        }
    }
}
// match: 0x0174F6E0
void Sniper2_Vertebrate_AnimationHandler::UpdateAnimState()
{
    Sniper2_MovementState eMovementState = GetNewMovementState();
    if (!GetCanUpdateAnimStateData()) {

        m_eMovementState = eMovementState;
        return;
    }

    Sniper2_AimingState eAimingState = GetNewAimingState();

    const Sniper2_InventoryWeapon_RangedWeapon *pxWeapon = m_xOwnerActor.GetCurrentWeapon();
    unsigned int uWeaponBPHash = pxWeapon ? pxWeapon->GetItemBlueprintHash() : 0u;

    ASURA_ASSERTF(uWeaponBPHash, "Actor %u has no current weapon", m_uOwnerGuid);


    if (m_eMovementState != eMovementState || m_bIKSolverInitRequested) {


        if (!m_xOwnerActor.IsVaulting() && !m_xOwnerActor.IsMantling() && !m_xOwnerActor.IsClimbing()) {

            InitialiseIKSolver();
        }
        m_bIKSolverInitRequested = false;
    }

    float fTweenTime = 0.0f;
    bool bSync = true;
    if (eAimingState != m_eAimingState || (uWeaponBPHash != m_uCurrentWeapon && m_uCurrentWeapon != 0u)) {

        fTweenTime = dbg_fAimTweenTime;
    }


    if (m_xMoveNextAnimOverrideData.m_bSetTweenTimeOverride || m_xMoveNextAnimOverrideData.m_bSetSyncOverride) {


        if (m_xMoveNextAnimOverrideData.m_bSetSyncOverride) {

            bSync = m_xMoveNextAnimOverrideData.m_bSync;
        }
        if (m_xMoveNextAnimOverrideData.m_bSetTweenTimeOverride) {

            fTweenTime = m_xMoveNextAnimOverrideData.m_fTweenTime;
        }
        RecreateStatesGroup(fTweenTime, bSync, true);


        fTweenTime = 0.0f;


        m_pxCurrentSlowAnimData = NULL;
        m_pxCurrentFastAnimData = NULL;
    }
    else if (m_eMovementState != eMovementState) {



        const bool bWasCoverState = m_eMovementState == SNIPER2_MOVESTATE_COVER_MID || m_eMovementState == SNIPER2_MOVESTATE_COVER_LEFT || m_eMovementState == SNIPER2_MOVESTATE_COVER_RIGHT;


        const bool bIsCoverState = eMovementState == SNIPER2_MOVESTATE_COVER_MID || eMovementState == SNIPER2_MOVESTATE_COVER_LEFT || eMovementState == SNIPER2_MOVESTATE_COVER_RIGHT;

        if (!m_xOwnerActor.IsMoveInProgress() && !m_xOwnerActor.IsNextStateTransitionInstant()) {

            float fStatesTweenTime;
            if (bWasCoverState && bIsCoverState) {

                fStatesTweenTime = dvs_fCoverChangeTweenTime;
            }
            else
            if (m_xOwnerActor.IsAiming() || (m_eCurrentSpeedGroupSlow == SNIPER2_MOVESPEED_IDLE && m_fSpeedParametric < 0.5f)) {

                fStatesTweenTime = dvs_fSlowStanceTweenTime;
            }
            else {

                fStatesTweenTime = dvs_fFastStanceTweenTime;
            }
            RecreateStatesGroup(fStatesTweenTime, true, true);
            m_xOwnerActor.SetStanceChangeDelay(fStatesTweenTime);
        }

        else if (bWasCoverState || bIsCoverState) {


            fTweenTime = dbg_fEnterExitCoverHoldTweenTime;
        }

    }
    else if (m_eCurrentSpeedGroupSlow == SNIPER2_MOVESPEED_IDLE && m_fSpeedParametric < 1.0f && m_xOwnerActor.GetMovementSpeed() != SNIPER2_MOVESPEED_IDLE) {

        bSync = false;
    }

    m_eMovementState = eMovementState;
    m_eAimingState = eAimingState;
    m_uCurrentWeapon = uWeaponBPHash;

    if (m_xOwnerActor.IsNextStateTransitionInstant()) {

        fTweenTime = 0.0f;
    }

    const Sniper2_Actor_AnimStateData *pxAnimSlow = Sniper2_Actor_AnimStateData::GetAnimStateData(m_uCurrentWeapon, m_eAimingState, m_eMovementState, m_eCurrentSpeedGroupSlow);
    const Sniper2_Actor_AnimStateData *pxAnimFast = Sniper2_Actor_AnimStateData::GetAnimStateData(m_uCurrentWeapon, m_eAimingState, m_eMovementState, m_eCurrentSpeedGroupFast);

    ASURA_ASSERT(pxAnimSlow && pxAnimFast, "One or more of these animation pointers are invalid");
    if (pxAnimSlow != NULL && pxAnimFast != NULL) {

        UpdateAnimStateData(pxAnimSlow, pxAnimFast, true, m_fSpeedParametric, m_fMoveAngle, fTweenTime, bSync);
    }
}

// match: 0x0174FE10
void Sniper2_Vertebrate_AnimationHandler::UpdateAnimStateData(const Sniper2_Actor_AnimStateData *pxAnimDataSlow, const Sniper2_Actor_AnimStateData *pxAnimDataFast, const bool bLoop, float fBlendSpeed, const float fOSMoveDirAngle, float fTweenTime, const bool bSynch) {
    if (m_pxAnimation == NULL) {

        return;
    }

    if (fBlendSpeed < 0.0001) {


        fBlendSpeed = 0.0f;
        pxAnimDataFast = NULL;
    }
    else if (Asura_Maths::Abs(fBlendSpeed - 1.0f) < 0.0001) {

        fBlendSpeed = 1.0f;
        pxAnimDataSlow = NULL;
    }

    m_fCurrentBlendSpeed = fBlendSpeed;
    unsigned int uGroupFlags = 7u;
    unsigned int uAnimFlags = 0xDu;

    if (bLoop) {

        uAnimFlags |= 0x10000u;
    }
    unsigned int uAnimFlagsWithVel = uAnimFlags | 0x400000u | 0x800000u | 0x1000000u;

    bool bAlwaysResetParametric = false;

    const Sniper2_Actor_Movement_System *pxMovementSystem = static_cast<const Sniper2_Actor_Movement_System *>(m_xOwnerActor.GetMovementSystem());
    if (pxMovementSystem != NULL && pxMovementSystem->ShouldResetBlendedMovementTimer()) {


        const Sniper2_Move *pxCurrentMove = static_cast<const Sniper2_Move *>(pxMovementSystem->GetCurrentMove());
        if (pxCurrentMove != NULL) {

            const Asura_MoveData_Animation *pxAnimData = pxCurrentMove->GetAnimationData();
            if (pxAnimData != NULL) {

                const Asura_AnimationController *pxAnimController = pxAnimData->GetAnimationController();
                if (pxAnimController != NULL) {

                    const Asura_AnimationBlend *pxBlend = pxAnimController->GetBlendToPreviousController();
                    if (pxBlend != NULL) {

                        bAlwaysResetParametric = pxBlend->GetWeight() == 1.0f;

                    } else {



                        pxAnimController = m_pxAnimation->GetControllerGroupFromHash(pxAnimController->GetParentControllerHash());
                        if (pxAnimController != NULL) {

                            pxBlend = pxAnimController->GetBlendToPreviousController();
                            if (pxBlend != NULL) {

                                bAlwaysResetParametric = pxBlend->GetWeight() == 1.0f;
                            }
                        }
                    }
                }
            }
        }
    }

    if (pxAnimDataSlow != m_pxCurrentSlowAnimData || pxAnimDataFast != m_pxCurrentFastAnimData) {

        float fParametric = 0.0f;
        if (bSynch && !bAlwaysResetParametric) {

            Asura_AnimationController_Animation *pxAACA = m_pxAnimation->GetControllerAnimationFromHash(m_uFootstepsAACAHash);
            if (pxAACA != NULL) {

                fParametric = pxAACA->GetParametricTimer();
            }
        }

        Asura_AnimationController_Group *pxTweenGroup = m_pxAnimation->GetControllerGroupFromHash(m_uTweenAACGHash);



        if (fTweenTime > 0.001f || pxTweenGroup == NULL || (pxAnimDataSlow == NULL && pxAnimDataFast == NULL) || ((pxAnimDataSlow == NULL || (pxAnimDataSlow != m_pxCurrentSlowAnimData && pxAnimDataSlow != m_pxCurrentFastAnimData)) && (pxAnimDataFast == NULL || (pxAnimDataFast != m_pxCurrentSlowAnimData && pxAnimDataFast != m_pxCurrentFastAnimData)))) {

            m_pxCurrentSlowAnimData = pxAnimDataSlow;
            m_pxCurrentFastAnimData = pxAnimDataFast;
            m_afCurrentBlendDir[0] = 0.0f;
            m_afCurrentBlendDir[1] = 0.0f;
            m_auCurrentAnimBlendRegion[0] = 0xFFFFFFFFu;
            m_auCurrentAnimBlendRegion[1] = 0xFFFFFFFFu;
            m_auCurrentACWAnimIndex[0] = 0xFFFFFFFFu;
            m_auCurrentACWAnimIndex[1] = 0xFFFFFFFFu;
            m_auLastAnimBlendRegion[0] = 0xFFFFFFFFu;
            m_auLastAnimBlendRegion[1] = 0xFFFFFFFFu;
            m_auSpeedAACGHash[0] = 0u;
            m_auWeaponAACAHash[0] = 0u;
            m_aauAACAHash[0][0] = 0u;
            m_aauAACAHash[0][1] = 0u;
            m_aauAnimDurationModifier[0][0] = 1.0f;
            m_aauAnimDurationModifier[0][1] = 1.0f;
            m_auBankLeftAACAHash[0] = 0u;
            m_auBankRightAACAHash[0] = 0u;
            m_auSpeedAACGHash[1] = 0u;
            m_auWeaponAACAHash[1] = 0u;
            m_aauAACAHash[1][0] = 0u;
            m_aauAACAHash[1][1] = 0u;
            m_aauAnimDurationModifier[1][0] = 1.0f;
            m_aauAnimDurationModifier[1][1] = 1.0f;
            m_auBankLeftAACAHash[1] = 0u;
            m_auBankRightAACAHash[1] = 0u;




            if ((pxAnimDataSlow != NULL && (pxAnimDataSlow->GetAnimHash() != 0u || pxAnimDataSlow->GetNumBlendRegions() > 0u)) || (pxAnimDataFast != NULL && (pxAnimDataFast->GetAnimHash() != 0u || pxAnimDataFast->GetNumBlendRegions() > 0u))) {


                Asura_AnimationController_Group *pxStatesGroup = m_pxAnimation->GetControllerGroupFromHash(m_uStatesGroupHash);
                ASURA_ASSERT(pxStatesGroup, "Unable to get states animation group");
                if (pxStatesGroup != NULL) {


                    Asura_AnimationBlend *pxTweenGroupBlend = new Asura_AnimationBlend_AnimatedTween(fTweenTime, false);
                    pxTweenGroupBlend->SetDeltasUseBlends(true);


                    pxTweenGroup = m_pxAnimation->CreateControllerGroup(0x5F2CCE0u, uGroupFlags, 0x30000u, pxTweenGroupBlend, pxStatesGroup);
                    m_uTweenAACGHash = pxTweenGroup != NULL ? pxTweenGroup->GetControllerHash() : 0u;
                }
            }

        } else {



            Asura_AnimationController_Group *pxSlowGroup = m_pxAnimation->GetControllerGroupFromHash(m_auSpeedAACGHash[0]);

            Asura_AnimationController_Group *pxFastGroup = m_pxAnimation->GetControllerGroupFromHash(m_auSpeedAACGHash[1]);

            if (pxAnimDataSlow != NULL && pxAnimDataSlow == m_pxCurrentFastAnimData && pxFastGroup != NULL) {


                if (pxSlowGroup != NULL) {

                    pxSlowGroup->DestroyAllChildControllers();

                    pxSlowGroup->SetControllerFlags(pxSlowGroup->GetControllerFlags() | 2u);
                }

                pxFastGroup->SetPriority(0x30001u);

                m_afCurrentBlendDir[0] = m_afCurrentBlendDir[1];
                m_auCurrentAnimBlendRegion[0] = m_auCurrentAnimBlendRegion[1];
                m_auCurrentACWAnimIndex[0] = m_auCurrentACWAnimIndex[1];
                m_auLastAnimBlendRegion[0] = m_auLastAnimBlendRegion[1];
                m_auSpeedAACGHash[0] = m_auSpeedAACGHash[1];
                m_auWeaponAACAHash[0] = m_auWeaponAACAHash[1];
                m_aauAACAHash[0][0] = m_aauAACAHash[1][0];
                m_aauAACAHash[0][1] = m_aauAACAHash[1][1];
                m_aauAnimDurationModifier[0][0] = m_aauAnimDurationModifier[1][0];
                m_aauAnimDurationModifier[0][1] = m_aauAnimDurationModifier[1][1];
                m_auBankLeftAACAHash[0] = m_auBankLeftAACAHash[1];
                m_auBankRightAACAHash[0] = m_auBankRightAACAHash[1];
                m_afCurrentBlendDir[1] = 0.0f;
                m_auCurrentAnimBlendRegion[1] = 0xFFFFFFFFu;
                m_auCurrentACWAnimIndex[1] = 0xFFFFFFFFu;
                m_auLastAnimBlendRegion[1] = 0xFFFFFFFFu;
                m_auSpeedAACGHash[1] = 0u;
                m_auWeaponAACAHash[1] = 0u;
                m_aauAACAHash[1][0] = 0u;
                m_aauAACAHash[1][1] = 0u;
                m_aauAnimDurationModifier[1][0] = 1.0f;
                m_aauAnimDurationModifier[1][1] = 1.0f;
                m_auBankLeftAACAHash[1] = 0u;
                m_auBankRightAACAHash[1] = 0u;
            }
            else if (pxAnimDataFast != NULL && pxAnimDataFast == m_pxCurrentSlowAnimData && pxSlowGroup != NULL) {


                if (pxFastGroup != NULL) {

                    pxFastGroup->DestroyAllChildControllers();

                    pxFastGroup->SetControllerFlags(pxSlowGroup->GetControllerFlags() | 2u);
                }

                pxSlowGroup->SetPriority(0x30000u);

                m_afCurrentBlendDir[1] = m_afCurrentBlendDir[0];
                m_auCurrentAnimBlendRegion[1] = m_auCurrentAnimBlendRegion[0];
                m_auCurrentACWAnimIndex[1] = m_auCurrentACWAnimIndex[0];
                m_auLastAnimBlendRegion[1] = m_auLastAnimBlendRegion[0];
                m_auSpeedAACGHash[1] = m_auSpeedAACGHash[0];
                m_auWeaponAACAHash[1] = m_auWeaponAACAHash[0];
                m_aauAACAHash[1][0] = m_aauAACAHash[0][0];
                m_aauAACAHash[1][1] = m_aauAACAHash[0][1];
                m_aauAnimDurationModifier[1][0] = m_aauAnimDurationModifier[0][0];
                m_aauAnimDurationModifier[1][1] = m_aauAnimDurationModifier[0][1];
                m_auBankLeftAACAHash[1] = m_auBankLeftAACAHash[0];
                m_auBankRightAACAHash[1] = m_auBankRightAACAHash[0];
                m_afCurrentBlendDir[0] = 0.0f;
                m_auCurrentAnimBlendRegion[0] = 0xFFFFFFFFu;
                m_auCurrentACWAnimIndex[0] = 0xFFFFFFFFu;
                m_auLastAnimBlendRegion[0] = 0xFFFFFFFFu;
                m_auSpeedAACGHash[0] = 0u;
                m_auWeaponAACAHash[0] = 0u;
                m_aauAACAHash[0][0] = 0u;
                m_aauAACAHash[0][1] = 0u;
                m_aauAnimDurationModifier[0][0] = 1.0f;
                m_aauAnimDurationModifier[0][1] = 1.0f;
                m_auBankLeftAACAHash[0] = 0u;
                m_auBankRightAACAHash[0] = 0u;

            } else {

                if (pxAnimDataSlow == NULL) {

                    if (pxSlowGroup != NULL) {

                        pxSlowGroup->DestroyAllChildControllers();

                        pxSlowGroup->SetControllerFlags(pxSlowGroup->GetControllerFlags() | 2u);
                    }
                    m_afCurrentBlendDir[0] = 0.0f;
                    m_auCurrentAnimBlendRegion[0] = 0xFFFFFFFFu;
                    m_auCurrentACWAnimIndex[0] = 0xFFFFFFFFu;
                    m_auLastAnimBlendRegion[0] = 0xFFFFFFFFu;
                    m_auSpeedAACGHash[0] = 0u;
                    m_auWeaponAACAHash[0] = 0u;
                    m_aauAACAHash[0][0] = 0u;
                    m_aauAACAHash[0][1] = 0u;
                    m_aauAnimDurationModifier[0][0] = 1.0f;
                    m_aauAnimDurationModifier[0][1] = 1.0f;
                    m_auBankLeftAACAHash[0] = 0u;
                    m_auBankRightAACAHash[0] = 0u;
                }
                if (pxAnimDataFast == NULL) {

                    if (pxFastGroup != NULL) {

                        pxFastGroup->DestroyAllChildControllers();

                        pxFastGroup->SetControllerFlags(pxSlowGroup->GetControllerFlags() | 2u);
                    }
                    m_afCurrentBlendDir[1] = 0.0f;
                    m_auCurrentAnimBlendRegion[1] = 0xFFFFFFFFu;
                    m_auCurrentACWAnimIndex[1] = 0xFFFFFFFFu;
                    m_auLastAnimBlendRegion[1] = 0xFFFFFFFFu;
                    m_auSpeedAACGHash[1] = 0u;
                    m_auWeaponAACAHash[1] = 0u;
                    m_aauAACAHash[1][0] = 0u;
                    m_aauAACAHash[1][1] = 0u;
                    m_aauAnimDurationModifier[1][0] = 1.0f;
                    m_aauAnimDurationModifier[1][1] = 1.0f;
                    m_auBankLeftAACAHash[1] = 0u;
                    m_auBankRightAACAHash[1] = 0u;
                }
            }

            m_pxCurrentSlowAnimData = pxAnimDataSlow;
            m_pxCurrentFastAnimData = pxAnimDataFast;
        }

        if (pxTweenGroup != NULL) {


            pxTweenGroup->SetName("Tween Group");


            for (unsigned int uSpeedItr = 0u; uSpeedItr < 2u; ++uSpeedItr) {

                const Sniper2_Actor_AnimStateData *pxSpeedData = uSpeedItr == 0u ? pxAnimDataSlow : pxAnimDataFast;
                if (pxSpeedData != NULL && m_auSpeedAACGHash[uSpeedItr] == 0u) {

                    Asura_AnimationBlend *pxSpeedGroupBlend = new Asura_AnimationBlend(1.0f);
                    const unsigned int uPriority = uSpeedItr != 0u ? 0x30000u : 0x30001u;
                    Asura_AnimationController_Group *pxSpeedGroup = m_pxAnimation->CreateControllerGroup(0xB20DB1BCu, uGroupFlags, uPriority, pxSpeedGroupBlend, pxTweenGroup);
                    if (pxSpeedGroup != NULL) {


                        pxSpeedGroup->SetName("Speed Group");

                        m_auSpeedAACGHash[uSpeedItr] = pxSpeedGroup->GetControllerHash();

                        if (pxSpeedData->GetAnimHash() != 0u) {

                            Asura_AnimationBlend *pxLowerBlend = new Asura_AnimationBlend(1.0f);
                            unsigned int uAACAHash = PlayAnimation(uAnimFlagsWithVel, 0x30000u, pxSpeedData->GetAnimHash(), pxLowerBlend, pxSpeedGroup, 0.0f);

                            if (bSynch) {

                                Asura_AnimationController_Animation *pxAACA = m_pxAnimation->GetControllerAnimationFromHash(uAACAHash);
                                if (pxAACA != NULL) {

                                    pxAACA->SetParametricTimer(fParametric, false);
                                }
                            }
                            m_aauAACAHash[uSpeedItr][0] = uAACAHash;
                            m_aauAnimDurationModifier[uSpeedItr][0] = pxSpeedData->GetAnimDurationModifier();


                            UpdateWeaponHoldAndLoweredAnims(pxSpeedData, pxSpeedGroup, false);


                            const unsigned int uBankFlags = uAnimFlags | 0x80000u;

                            const unsigned int uBankLeftHash = pxSpeedData->GetBankLeftAnimHash();
                            if (uBankLeftHash != 0u) {

                                Asura_AnimationBlend *pxBankBlend = new Asura_AnimationBlend(
                                    m_fBankLeftTimer <= 0.0f ? 0.0f : 1.0f);


                                unsigned int uControllerHash = PlayAnimation(uBankFlags, 0x2C000u, uBankLeftHash, pxBankBlend, pxSpeedGroup, m_fBankLeftTimer);
                                if (uControllerHash != 0u) {


                                    Asura_AnimationController_Animation *pxController = m_pxAnimation->GetControllerAnimationFromHash(uControllerHash);
                                    if (pxController != NULL) {

                                        pxController->SetParametricTargetTime(m_fBankLeftTimer);
                                        m_auBankLeftAACAHash[0] = uControllerHash;
                                    }
                                }
                            }

                            const unsigned int uBankRightHash = pxSpeedData->GetBankRightAnimHash();
                            if (uBankRightHash != 0u) {

                                Asura_AnimationBlend *pxBankBlend = new Asura_AnimationBlend(
                                    m_fBankRightTimer <= 0.0f ? 0.0f : 1.0f);


                                unsigned int uControllerHash = PlayAnimation(uBankFlags, 0x2C000u, uBankRightHash, pxBankBlend, pxSpeedGroup, m_fBankRightTimer);
                                if (uControllerHash != 0u) {


                                    Asura_AnimationController_Animation *pxController = m_pxAnimation->GetControllerAnimationFromHash(uControllerHash);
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
    }
    else if (bAlwaysResetParametric) {

        for (int i = 0; i < 2; ++i) {

            for (int j = 0; j < 2; ++j) {


                Asura_AnimationController_Animation *pxAACA = m_pxAnimation->GetControllerAnimationFromHash(m_aauAACAHash[i][j]);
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
// match: 0x01751610
void Sniper2_Vertebrate_AnimationHandler::UpdateAimAndTurnAnims()
{
    if (m_pxBodyRig != NULL) {


        const Sniper2_Actor_AnimStateData *pxCurrentStateData = m_xOwnerActor.GetCurrentAnimStateOverride();
        if (pxCurrentStateData == NULL) {

            pxCurrentStateData = GetCurrentAnimStateData();
        }

        float fTweenTime = 0.2f;
        if (m_xOwnerActor.IsNextStateTransitionInstant()) {

            fTweenTime = 0.0f;
        }

        if (pxCurrentStateData != NULL && m_xOwnerActor.GetCarryState() == SNIPER2_NUM_CARRY_STATES) {

            unsigned int uAimDownUpAnim = pxCurrentStateData->GetAimDownUpAnimHash();
            unsigned int uAimRightLeftAnim = pxCurrentStateData->GetAimRightLeftAnimHash();
            unsigned int uLookDownUpAnim = pxCurrentStateData->GetLookDownUpAnimHash();

            m_pxBodyRig->SetMaxAimDownUp(pxCurrentStateData->GetAimMaxDownUp());
            m_pxBodyRig->SetMaxAimRightLeft(pxCurrentStateData->GetAimMaxRightLeft());
            m_pxBodyRig->SetAimAnimations(uAimDownUpAnim, uAimRightLeftAnim, uLookDownUpAnim, fTweenTime);
            m_pxBodyRig->SetTurnAnimations(pxCurrentStateData->GetTurn45LeftAnimHash(),
                                           pxCurrentStateData->GetTurn45RightAnimHash(),
                                           pxCurrentStateData->GetTurn90LeftAnimHash(),
                                           pxCurrentStateData->GetTurn90RightAnimHash(),
                                           pxCurrentStateData->GetTurn180LeftAnimHash(),
                                           pxCurrentStateData->GetTurn180RightAnimHash());
        }
        else {

            m_pxBodyRig->SetAimAnimations(0u, 0u, 0u, fTweenTime);

            m_pxBodyRig->SetTurnAnimations(0u, 0u, 0u, 0u, 0u, 0u);
        }
    }
}

// match: 0x01751A40
void Sniper2_Vertebrate_AnimationHandler::UpdateRagdollFading(Asura_Ragdoll_Wrapper *pxRagdollWrapper) {
    Asura_Physics_Ragdoll *pxRagdoll = pxRagdollWrapper->GetPhysicsRagdollPointer();
    if (pxRagdoll != NULL) {

        pxRagdoll->Sleep();
    }

    float fFadePara = pxRagdollWrapper->GetFadeParametric();
    Asura_Vector_3 xDeltaPos(0.0f, (m_fLastFadeParametric - fFadePara) * dbg_fRagdollFadeMoveDownDist, 0.0f);
    m_fLastFadeParametric = fFadePara;

    m_pxAnimation->Update(-1.0f, true);
    for (unsigned int uBone = 0u; uBone < static_cast<unsigned int>(m_pxAnimation->GetSkin(0)->NumberOfBones); ++uBone) {

        Asura_Hierarchy_TweenStore_BoneData &xBoneData = m_pxAnimation->GetTweenStore()->GetBoneData(uBone);
        Asura_Vector_3 xBonePos;
        xBoneData.GetPosition(xBonePos);
        xBoneData.SetPosition(xBonePos + xDeltaPos);
    }
}

// match: 0x01751CB0
void Sniper2_Vertebrate_AnimationHandler::StartRagdollFadingIfAppropriate(Asura_Ragdoll_Wrapper *pxRagdollWrapper) {

}


// match: 0x01751CF0
void Sniper2_Vertebrate_AnimationHandler::UpdateWeaponHoldAndLoweredAnims(const Sniper2_Actor_AnimStateData *pxStateData, Asura_AnimationController_Group *pxDestGroup, bool bHoldAnimOnly)
{
    if (pxStateData == NULL || !m_xOwnerActor.CanPlayHoldAnim()) return;


    unsigned int uAnimFlags = 0x8000Du;
    const unsigned int uHoldHash = pxStateData->GetWeaponHoldAnimHash();
    if (uHoldHash != 0u) {

        Asura_AnimationBlend *pxHoldBlend = new Asura_AnimationBlend(1.0f);
        const unsigned int uHoldFlags = uAnimFlags;

        unsigned int uControllerHash = PlayAnimation(uHoldFlags, 0x28000u, uHoldHash, pxHoldBlend, pxDestGroup, 0.0f);
        if (uControllerHash != 0u) {


            Asura_AnimationController_Animation *pxController = m_pxAnimation->GetControllerAnimationFromHash(uControllerHash);
            if (pxController != NULL) {

                pxController->SetParametricEndTime(0.0f);
            }
        }
    }

    const unsigned int uLoweredHash = pxStateData->GetWeaponLoweredAnimHash();
    if (!bHoldAnimOnly && uLoweredHash != 0u) {

        const float fMin = pxStateData->GetWeaponLoweredMinTimer();
        const float fMax = pxStateData->GetWeaponLoweredMaxTimer();
        const float fTimer = fMin + m_fWeaponLoweredTimerProportion * (fMax - fMin);
        Asura_AnimationBlend *pxLoweredBlend = new Asura_AnimationBlend(1.0f);

        m_uRestAnimControllerHash = PlayAnimation(uAnimFlags, 0x28000u, uLoweredHash, pxLoweredBlend, pxDestGroup, fTimer);
        if (m_uRestAnimControllerHash != 0u) {


            Asura_AnimationController_Animation *pxController = m_pxAnimation->GetControllerAnimationFromHash(m_uRestAnimControllerHash);
            if (pxController != NULL) {

                pxController->SetParametricEndTime(fTimer);
            }
        }
    }
}

// match: 0x01752010
void Sniper2_Vertebrate_AnimationHandler::ChangeWeaponLoweredTimer() {
    m_fWeaponLoweredTimerProportion = Asura_Random::GetFloat(0.0f, 1.0f);
}
// match: 0x01752080
void Sniper2_Vertebrate_AnimationHandler::AddConsoleVariables()
{


    Asura_CommandConsole::AddVar(L"Animation.BlendRates.Default_IdleTowardsWalk", &dvs_aafStandardAccelerationRates[0][1], 0.1f, 30.0f);

    Asura_CommandConsole::AddVar(L"Animation.BlendRates.Default_IdleTowardsRun", &dvs_aafStandardAccelerationRates[0][2], 0.1f, 30.0f);

    Asura_CommandConsole::AddVar(L"Animation.BlendRates.Default_IdleTowardsSprint", &dvs_aafStandardAccelerationRates[0][3], 0.1f, 30.0f);

    Asura_CommandConsole::AddVar(L"Animation.BlendRates.Default_WalkTowardsIdle", &dvs_aafStandardAccelerationRates[1][0], 0.1f, 30.0f);

    Asura_CommandConsole::AddVar(L"Animation.BlendRates.Default_WalkTowardsRun", &dvs_aafStandardAccelerationRates[1][2], 0.1f, 30.0f);

    Asura_CommandConsole::AddVar(L"Animation.BlendRates.Default_WalkTowardsSprint", &dvs_aafStandardAccelerationRates[1][3], 0.1f, 30.0f);

    Asura_CommandConsole::AddVar(L"Animation.BlendRates.Default_RunTowardsIdle", &dvs_aafStandardAccelerationRates[2][0], 0.1f, 30.0f);

    Asura_CommandConsole::AddVar(L"Animation.BlendRates.Default_RunTowardsWalk", &dvs_aafStandardAccelerationRates[2][1], 0.1f, 30.0f);

    Asura_CommandConsole::AddVar(L"Animation.BlendRates.Default_RunTowardsSprint", &dvs_aafStandardAccelerationRates[2][3], 0.1f, 30.0f);

    Asura_CommandConsole::AddVar(L"Animation.BlendRates.Default_SprintTowardsIdle", &dvs_aafStandardAccelerationRates[3][0], 0.1f, 30.0f);

    Asura_CommandConsole::AddVar(L"Animation.BlendRates.Default_SprintTowardsWalk", &dvs_aafStandardAccelerationRates[3][1], 0.1f, 30.0f);

    Asura_CommandConsole::AddVar(L"Animation.BlendRates.Default_SprintTowardsRun", &dvs_aafStandardAccelerationRates[3][2], 0.1f, 30.0f);

    Asura_CommandConsole::AddVar(L"Animation.BlendRates.Firing_RunTowardsIdle", &dvs_aafFiringAccelerationRates[2][0], 0.1f, 30.0f);

    Asura_CommandConsole::AddVar(L"Animation.BlendRates.Firing_RunTowardsWalk", &dvs_aafFiringAccelerationRates[2][1], 0.1f, 30.0f);

    Asura_CommandConsole::AddVar(L"Animation.BlendRates.Firing_SprintTowardsIdle", &dvs_aafFiringAccelerationRates[3][0], 0.1f, 30.0f);

    Asura_CommandConsole::AddVar(L"Animation.BlendRates.Firing_SprintTowardsWalk", &dvs_aafFiringAccelerationRates[3][1], 0.1f, 30.0f);

    Asura_CommandConsole::AddVar(L"Animation.BlendRates.Firing_SprintTowardsRun", &dvs_aafFiringAccelerationRates[3][2], 0.1f, 30.0f);


    Asura_CommandConsole::AddVar(L"Animation.BlendRates.AI.Default_IdleTowardsWalk", &dvs_aafAIStandardAccelerationRates[0][1], 0.1f, 30.0f);

    Asura_CommandConsole::AddVar(L"Animation.BlendRates.AI.Default_IdleTowardsRun", &dvs_aafAIStandardAccelerationRates[0][2], 0.1f, 30.0f);

    Asura_CommandConsole::AddVar(L"Animation.BlendRates.AI.Default_IdleTowardsSprint", &dvs_aafAIStandardAccelerationRates[0][3], 0.1f, 30.0f);

    Asura_CommandConsole::AddVar(L"Animation.BlendRates.AI.Default_WalkTowardsIdle", &dvs_aafAIStandardAccelerationRates[1][0], 0.1f, 30.0f);

    Asura_CommandConsole::AddVar(L"Animation.BlendRates.AI.Default_WalkTowardsRun", &dvs_aafAIStandardAccelerationRates[1][2], 0.1f, 30.0f);

    Asura_CommandConsole::AddVar(L"Animation.BlendRates.AI.Default_WalkTowardsSprint", &dvs_aafAIStandardAccelerationRates[1][3], 0.1f, 30.0f);

    Asura_CommandConsole::AddVar(L"Animation.BlendRates.AI.Default_RunTowardsIdle", &dvs_aafAIStandardAccelerationRates[2][0], 0.1f, 30.0f);

    Asura_CommandConsole::AddVar(L"Animation.BlendRates.AI.Default_RunTowardsWalk", &dvs_aafAIStandardAccelerationRates[2][1], 0.1f, 30.0f);

    Asura_CommandConsole::AddVar(L"Animation.BlendRates.AI.Default_RunTowardsSprint", &dvs_aafAIStandardAccelerationRates[2][3], 0.1f, 30.0f);

    Asura_CommandConsole::AddVar(L"Animation.BlendRates.AI.Default_SprintTowardsIdle", &dvs_aafAIStandardAccelerationRates[3][0], 0.1f, 30.0f);

    Asura_CommandConsole::AddVar(L"Animation.BlendRates.AI.Default_SprintTowardsWalk", &dvs_aafAIStandardAccelerationRates[3][1], 0.1f, 30.0f);

    Asura_CommandConsole::AddVar(L"Animation.BlendRates.AI.Default_SprintTowardsRun", &dvs_aafAIStandardAccelerationRates[3][2], 0.1f, 30.0f);

    Asura_CommandConsole::AddVar(L"Animation.BlendRates.AI.Firing_RunTowardsIdle", &dvs_aafAIFiringAccelerationRates[2][0], 0.1f, 30.0f);

    Asura_CommandConsole::AddVar(L"Animation.BlendRates.AI.Firing_RunTowardsWalk", &dvs_aafAIFiringAccelerationRates[2][1], 0.1f, 30.0f);

    Asura_CommandConsole::AddVar(L"Animation.BlendRates.AI.Firing_SprintTowardsIdle", &dvs_aafAIFiringAccelerationRates[3][0], 0.1f, 30.0f);

    Asura_CommandConsole::AddVar(L"Animation.BlendRates.AI.Firing_SprintTowardsWalk", &dvs_aafAIFiringAccelerationRates[3][1], 0.1f, 30.0f);

    Asura_CommandConsole::AddVar(L"Animation.BlendRates.AI.Firing_SprintTowardsRun", &dvs_aafAIFiringAccelerationRates[3][2], 0.1f, 30.0f);


    Asura_CommandConsole::AddVar(L"Sniper2.Actor.FlinchWhileFiringWeight", &dvs_fFiringWeight, 0.05f, 1.0f);
    Asura_CommandConsole::AddVar(L"Sniper2.Actor.RehitFlinchWeight", &dvs_fRehitWeight, 0.1f, 1.0f);
    Asura_CommandConsole::AddVar(L"Sniper2.Actor.StanceChangeTweenTime_Idle", &dvs_fSlowStanceTweenTime, 0.1f, 1.0f);
    Asura_CommandConsole::AddVar(L"Sniper2.Actor.StanceChangeTweenTime_Moving", &dvs_fFastStanceTweenTime, 0.1f, 1.0f);
    Asura_CommandConsole::AddVar(L"Sniper2.Actor.CoverChangeTweenTime", &dvs_fCoverChangeTweenTime, 0.1f, 1.0f);

    Asura_CommandConsole::AddVar(L"Animation.IK.RootBoneMaxMovement", &dvs_fRootBoneMaxMovement, 0.05f, 0.5f);

    Sniper2_Actor_FidgetAnimHandler::AddConsoleVariables();

}

// match: 0x01752820
void Sniper2_Vertebrate_AnimationHandler::RequestIKSolverReinitialisation() {
    m_bIKSolverInitRequested = true;



    if (m_xIKSolver.GetFirstChain() != NULL) {

        m_xIKSolver.Clear();
    }
}








// match: 0x017528E0
void Sniper2_Vertebrate_AnimationHandler::Render() const {
    Asura_Ragdoll_Wrapper *pxRagdollWrapper = Asura_Ragdoll_Wrapper::GetRagdollWrapper(m_iRagdollHandle);
    Asura_Physics_Ragdoll *pxRagdoll = NULL;
    if (pxRagdollWrapper != NULL) {


        if (Asura_CPUProfile_Renderer::IsDetailedEntityRender()) {

            Asura_CPUProfile_Renderer::SetName(46, "Entity Render - Ragdoll Animation Update"); Asura_CPUProfile_Renderer::StartProfile(46);
        }

        if (!pxRagdollWrapper->IsFadingOut()) {

            pxRagdoll = pxRagdollWrapper->GetPhysicsRagdollPointer();

            if (pxRagdoll != NULL) {

                const Asura_AnimationAttachment_Sticky *pxAttachment = static_cast<const Asura_AnimationAttachment_Sticky *>(m_xOwnerVertebrate.GetParentAttachment());

                if (pxAttachment != NULL) {

                    const int iMarkerPointIndex = pxAttachment->GetMarkerPointIndex();
                    const int iMarkerPointSkinIndex = pxAttachment->GetMarkerPointSkinIndex();
                    Asura_Animation *pxParentAnimation = pxAttachment->GetParentAnimation();

                    Asura_Vector_3 xPosition;

                    if (pxParentAnimation->GetMarkerLocation(iMarkerPointIndex, iMarkerPointSkinIndex, &xPosition, NULL, true)) {

                        const unsigned int uBoneID = pxAttachment->GetStickyBoneID();

                        pxRagdoll->SetBonePosition(uBoneID, xPosition);
                    }
                }
            }
        }

        pxRagdollWrapper->Update(m_pxAnimation);

        if (Asura_CPUProfile_Renderer::IsDetailedEntityRender()) {

            Asura_CPUProfile_Renderer::StopProfile(46);
        }


    } else {

        Sniper2_Actor_AnimationHandler::Render();
    }
}




// match: 0x01752B30
void Sniper2_Vertebrate_AnimationHandler::RenderDebugInfo(Asura_Vector_3 &xOutputPos)
{
    PARENT::RenderDebugInfo(xOutputPos);



    int iOutputPosX = Asura_DebugText::GetNearestBlockCoordX(xOutputPos.GetX());
    int iOutputPosY = Asura_DebugText::GetNearestBlockCoordY(xOutputPos.GetY());

    const unsigned int uARGB = 0xFFFFFFFF;
    const int iFormatFlags = 2;

    Asura_DebugText::AddTextBlock(iOutputPosX, iOutputPosY++, uARGB, iFormatFlags, "Move Angle: %3.1f", Asura_Maths::RadToDeg(m_fMoveAngle));

    const char *szSlowText = Sniper2_Actor_AnimStateData::GetStateText(m_eCurrentSpeedGroupSlow);
    const char *szFastText = Sniper2_Actor_AnimStateData::GetStateText(m_eCurrentSpeedGroupFast);
    Asura_DebugText::AddTextBlock(iOutputPosX, iOutputPosY++, uARGB, iFormatFlags, "%s: %1.2f : %s: %1.2f", szSlowText, 1.0f - m_fSpeedParametric, szFastText, m_fSpeedParametric);

    Asura_DebugText::AddTextBlock(iOutputPosX, iOutputPosY++, uARGB, iFormatFlags, "%s", Sniper2_Actor_AnimStateData::GetStateText(m_eMovementState, false));

    Asura_DebugText::AddTextBlock(iOutputPosX, iOutputPosY++, uARGB, iFormatFlags, "%s", Sniper2_Actor_AnimStateData::GetStateText(m_eAimingState));

    const Sniper2_InventoryWeapon_RangedWeapon *pxCurrentWeapon = m_xOwnerActor.GetCurrentWeapon();
    Asura_DebugText::AddTextBlock(iOutputPosX, iOutputPosY++, uARGB, iFormatFlags, "Weapon: %S", pxCurrentWeapon ? pxCurrentWeapon->GetItemName() : L"none");


}



// match: 0x01752E60
bool Sniper2_Vertebrate_AnimationHandler::IsRagdoll() const {
    return Asura_Ragdoll_Wrapper::GetRagdollWrapper(m_iRagdollHandle) != NULL;
}

// match: 0x01752EC0
bool Sniper2_Vertebrate_AnimationHandler::IsRagdollFadingOut() const {
    const Asura_Ragdoll_Wrapper *pxRW = Asura_Ragdoll_Wrapper::GetRagdollWrapper(m_iRagdollHandle);
    return pxRW != NULL ? pxRW->IsFadingOut() : false;
}

// match: 0x01752F50
void Sniper2_Vertebrate_AnimationHandler::EnableIKSolver() {
    if (m_pxAnimation != NULL) {

        m_pxAnimation->SetIKSolver(&m_xIKSolver);
        m_xIKSolver.Enable();
    }
}

// match: 0x01753080
void Sniper2_Vertebrate_AnimationHandler::DisableIKSolver() {
    if (m_pxAnimation != NULL) {

        m_pxAnimation->SetIKSolver(NULL);
        m_xIKSolver.Disable();
    }
}

// match: 0x01753160
void Sniper2_Vertebrate_AnimationHandler::ResetMovementParametrics() {
    m_fMoveAngle = 0.0f;
    m_fSpeedParametric = 0.0f;

    Asura_Euler_3 xEuler;
    xEuler.FromMatrix(m_xOwnerActor.GetCurrentOrientation());
    m_fWorldspaceMoveAngle = xEuler.y;
}

// match: 0x01753290
bool Sniper2_Vertebrate_AnimationHandler::IsCurrentAnimStateFinished() const {
    Asura_AnimationController_Animation *pxAACA = m_pxAnimation != NULL ? m_pxAnimation->GetControllerAnimationFromHash(m_uFootstepsAACAHash) : NULL;
    return pxAACA == NULL || pxAACA->IsFinished();
}

// match: 0x01753370
void Sniper2_Vertebrate_AnimationHandler::PauseCurrentAnimState() {
    for (unsigned int uSpeedItr = 0u; uSpeedItr < 2u; ++uSpeedItr) {

        for (unsigned int uDirItr = 0u; uDirItr < 2u; ++uDirItr) {

            if (m_pxAnimation != NULL) {

                Asura_AnimationController_Animation *pxAACA = m_pxAnimation->GetControllerAnimationFromHash(m_aauAACAHash[uSpeedItr][uDirItr]);

                if (pxAACA != NULL && pxAACA->IsPlaying()) {

                    pxAACA->Pause();
                }
            }
        }
    }
}

// match: 0x01753450
void Sniper2_Vertebrate_AnimationHandler::PlayCurrentAnimState() {
    for (unsigned int uSpeedItr = 0u; uSpeedItr < 2u; ++uSpeedItr) {

        for (unsigned int uDirItr = 0u; uDirItr < 2u; ++uDirItr) {

            if (m_pxAnimation != NULL) {

                Asura_AnimationController_Animation *pxAACA = m_pxAnimation->GetControllerAnimationFromHash(m_aauAACAHash[uSpeedItr][uDirItr]);

                if (pxAACA != NULL && !pxAACA->IsPlaying()) {

                    pxAACA->Play();
                }
            }
        }
    }
}

// match: 0x01753530
void Sniper2_Vertebrate_AnimationHandler::SetCurrentAnimStateLooped(const bool bSet) {
    for (unsigned int uSpeedItr = 0u; uSpeedItr < 2u; ++uSpeedItr) {

        for (unsigned int uDirItr = 0u; uDirItr < 2u; ++uDirItr) {

            if (m_pxAnimation != NULL) {

                Asura_AnimationController_Animation *pxAACA = m_pxAnimation->GetControllerAnimationFromHash(m_aauAACAHash[uSpeedItr][uDirItr]);

                if (pxAACA != NULL) {

                    bool bIsStateAnim = false;
                    const Asura_AnimationController_Group *pxParent = m_pxAnimation->GetControllerGroupFromHash(pxAACA->GetParentControllerHash());
                    while (pxParent != NULL && !bIsStateAnim) {

                        if (pxParent->GetControllerHash() == m_uRootStatesGroupHash) {

                            bIsStateAnim = true;
                        }
                        pxParent = m_pxAnimation->GetControllerGroupFromHash(pxParent->GetParentControllerHash());
                    }
                    if (bIsStateAnim) {

                        if (bSet) {

                            pxAACA->SetControllerFlags(pxAACA->GetControllerFlags() | 0x10000u);

                        } else {

                            pxAACA->SetControllerFlags(pxAACA->GetControllerFlags() & ~0x10000u);
                        }
                    }
                }
            }
        }
    }
}




// match: 0x017536D0
unsigned int Sniper2_Vertebrate_AnimationHandler::RecreateFlinchGroup(unsigned int uGroupHash, const char *szGroupName, Asura_AnimationController_Group *&pxGroup, unsigned int uPriority)
{
    unsigned int uGroupControllerHash = 0u;
    Sniper2_AnimationBlend_TweenInUseGroup *pxGroupBlend = new Sniper2_AnimationBlend_TweenInUseGroup(0.1f, 0.1f, false, true, true, true);



    pxGroup = m_pxAnimation->CreateControllerGroup(uGroupHash, 0x40003u, uPriority, pxGroupBlend, NULL);
    ASURA_ASSERTF(pxGroup, "Failed to create flinch group: %s", szGroupName);
    if (pxGroup == NULL) {

        delete pxGroupBlend;
    }
    else {

        uGroupControllerHash = pxGroup->GetControllerHash();

        pxGroup->SetName(szGroupName);


        Asura_AnimationBlend *pxNullBlend = new Asura_AnimationBlend(1.0f, false);
        unsigned int uNullFlags = 13u;
        pxNullBlend->SetDeltasUseBlends(true);
        unsigned int uNullID = PlayAnimation(uNullFlags, 0x6000u, s_uNullDelta, pxNullBlend, pxGroup, 0.0f);
        Asura_AnimationController_Animation *pxAACA = m_pxAnimation->GetControllerAnimationFromHash(uNullID);
        if (pxAACA != NULL) {

            pxAACA->Stop();
        }
    }

    return uGroupControllerHash;
}

// match: 0x017539D0
bool Sniper2_Vertebrate_AnimationHandler::AreAnyFlinchPlaying() const {
    Asura_AnimationController_Group *pxLegsGroup = m_pxAnimation->GetControllerGroupFromHash(m_uRootLegsFlinchGroupHash);
    Asura_AnimationController_Group *pxArmsGroup = m_pxAnimation->GetControllerGroupFromHash(m_uRootArmsFlinchGroupHash);
    Asura_AnimationController_Group *pxTorsoGroup = m_pxAnimation->GetControllerGroupFromHash(m_uRootTorsoFlinchGroupHash);

    return pxLegsGroup != NULL || pxArmsGroup != NULL || pxTorsoGroup != NULL;
}

// match: 0x01753AA0
void Sniper2_Vertebrate_AnimationHandler::StopAllFlinches(bool bInstant) {
    StopFlinchesInGroup(m_uRootLegsFlinchGroupHash, bInstant);
    StopFlinchesInGroup(m_uRootArmsFlinchGroupHash, bInstant);
    StopFlinchesInGroup(m_uRootTorsoFlinchGroupHash, bInstant);
}

// match: 0x01753B40
void Sniper2_Vertebrate_AnimationHandler::StopFlinchesInGroup(unsigned int uGroupHash, bool bInstant) {
    if (m_xOwnerActor.IsDead()) {


        return;
    }

    if (uGroupHash != 0u) {

        if (m_pxAnimation == NULL) {


            ASURA_ASSERT(false, "StopFlinchesinGroup: Could not get animation from the animation handler");
            return;
        }

        Asura_AnimationController_Group *pxGroup = m_pxAnimation->GetControllerGroupFromHash(uGroupHash);
        if (pxGroup != NULL) {

            if (bInstant) {

                pxGroup->DestroyAllChildControllers();

            } else {

                Asura_AnimationController_Animation *pxAACA = static_cast<Asura_AnimationController_Animation *>(pxGroup->GetFirstChildController());
                while (pxAACA != NULL) {

                    pxAACA->Stop();
                    if (pxAACA->GetBlendToNextController()) {

                        pxAACA = static_cast<Asura_AnimationController_Animation *>(pxAACA->GetBlendToNextController()->GetNextController());

                    } else {

                        pxAACA = NULL;
                    }
                }
            }
        }
    }
}

// match: 0x01753CD0
void Sniper2_Vertebrate_AnimationHandler::PlayFlinchAnimation(int iBoneHit, float fBaseWeight, const Asura_Vector_3 &xImpactDirection, bool bForceTorso, bool bDeathReplacement, bool bPlayLegFlinches) {
    const Sniper2_Actor_AnimStateData *pxState = GetCurrentAnimStateData();
    if (m_pxAnimation == NULL || pxState == NULL) {





        return;
    }

    Asura_AnimationController_Group *pxLegsGroup = m_pxAnimation->GetControllerGroupFromHash(m_uRootLegsFlinchGroupHash);
    Asura_AnimationController_Group *pxArmsGroup = m_pxAnimation->GetControllerGroupFromHash(m_uRootArmsFlinchGroupHash);
    Asura_AnimationController_Group *pxTorsoGroup = m_pxAnimation->GetControllerGroupFromHash(m_uRootTorsoFlinchGroupHash);

    Asura_Blueprint *pxHitReaction = Asura_Blueprint_System::GetBlueprintByHashID(0xAA552ABCu, pxState->GetHitReactionBPHash());


    if (m_xOwnerActor.IsAIActor()) {



        if (m_xOwnerActor.GetMovementSystem() && m_xOwnerActor.GetMovementSystem()->GetCurrentMove() && m_xOwnerActor.GetMovementSystem()->GetCurrentMove()->GetHash() == Sniper2_Move_AICover_In::GetStaticHash()) {

            pxHitReaction = Asura_Blueprint_System::GetBlueprintByHashID(0xAA552ABCu, 0x1E98C000u);
        }
    }


    int iFlags = m_pxAnimation->GetFlagsForAllAnimsLastFrame();
    if (iFlags & 0x1000) {


        return;
    }

    if (pxHitReaction == NULL) {

        char szState[32];
        Sniper2_Actor_AnimStateData::GetStateDescription(szState, 32, m_eAimingState, m_eMovementState, m_xOwnerActor.GetMovementSpeed());

        ASURA_ASSERTF(false, "PlayFlinch: Could not get the hit reaction blueprint\nState: %s", szState);
        return;
    }

    bool bIsPlayingLegsFlinch = pxLegsGroup != NULL;
    bool bIsPlayingArmsFlinch = pxArmsGroup != NULL;
    bool bIsPlayingTorsoFlinch = pxTorsoGroup != NULL;

    float fWeight = fBaseWeight;

    bool bRehit = bIsPlayingLegsFlinch || bIsPlayingArmsFlinch || bIsPlayingTorsoFlinch;

    bool bFiring = false;
    Asura_AnimationController_Group *pxFiringGroup = m_pxAnimation->GetControllerGroupFromHash(m_uRootFiringGroupHash);
    bFiring = pxFiringGroup != NULL && !pxFiringGroup->IsFinished();
    if (bFiring && !m_xOwnerActor.IsAIActor()) {

        fWeight *= dvs_fFiringWeight;
    }

    unsigned int uNullFlags = 0xDu;
    unsigned int uFlags = uNullFlags | 0x80000u;




    unsigned int uBaseParamHash = Sniper2_ClientEntity_Actor::GetFlinchRegionFromBoneID(iBoneHit);

    float fProbability = pxHitReaction->GetParameterAsFloat(Asura_ConcatenateHashID(uBaseParamHash, szARMFLINCH_USE_HITDIR), 0.0f);
    bool bPlayArmsFlinch = pxHitReaction->GetParameterAsBool(Asura_ConcatenateHashID(uBaseParamHash, szPLAY_ARMS), false) && !bForceTorso;
    bool bArmsUseRandomDir = Asura_Random::GetFloat(0.0f, 1.0f) > fProbability;
    fProbability = pxHitReaction->GetParameterAsFloat(Asura_ConcatenateHashID(uBaseParamHash, szLEGFLINCH_USE_HITDIR), 0.0f);
    bool bPlayLegsFlinch = pxHitReaction->GetParameterAsBool(Asura_ConcatenateHashID(uBaseParamHash, szPLAY_LEGS), false) && !bForceTorso && !m_xOwnerActor.IsPlayer() && bPlayLegFlinches;
    bool bLegsUseRandomDir = Asura_Random::GetFloat(0.0f, 1.0f) > fProbability;
    fProbability = pxHitReaction->GetParameterAsFloat(Asura_ConcatenateHashID(uBaseParamHash, szTORSOFLINCH_USE_HITDIR), 0.0f);
    bool bPlayTorsoFlinch = pxHitReaction->GetParameterAsBool(Asura_ConcatenateHashID(uBaseParamHash, szPLAY_TORSO), false) || bForceTorso;
    bool bTorsoUseRandomDir = Asura_Random::GetFloat(0.0f, 1.0f) > fProbability && !bForceTorso;
    fProbability = pxHitReaction->GetParameterAsFloat(Asura_ConcatenateHashID(uBaseParamHash, szHEADFLINCH_USE_HITDIR), 0.0f);
    bool bPlayHeadFlinch = pxHitReaction->GetParameterAsBool(Asura_ConcatenateHashID(uBaseParamHash, szPLAY_HEAD), false) && !bForceTorso;
    bool bHeadUseRandomDir = Asura_Random::GetFloat(0.0f, 1.0f) > fProbability;
    fWeight *= pxHitReaction->GetParameterAsFloat(Asura_ConcatenateHashID(uBaseParamHash, szWEIGHT_MODIFIER), 1.0f);


    Asura_Vector_3 xRandomDir(Asura_Random::GetFloat(-1.0f, 1.0f), 0.0f, Asura_Random::GetFloat(-1.0f, 1.0f));


    while (xRandomDir.Magnitude() == 0.0f) {

        xRandomDir = Asura_Vector_3(Asura_Random::GetFloat(-1.0f, 1.0f), 0.0f, Asura_Random::GetFloat(-1.0f, 1.0f));
    }
    xRandomDir.Normalise();

    Sniper2_Flinch_Blend xFlinchBlend;
    xFlinchBlend.Clear();

    if (bPlayArmsFlinch) {

        if (pxArmsGroup == NULL) {





            m_uRootArmsFlinchGroupHash = RecreateFlinchGroup(0xA4CDBC78u, szROOTARMSFLINCHGROUPNAME, pxArmsGroup, 0x180u);
        }

        if (bArmsUseRandomDir) {

            xFlinchBlend.m_fPrimaryDirWeight = 1.0f;

            xFlinchBlend.m_uPrimaryDirFlinch = m_xOwnerActor.GetDeathOrFlinchAnim(Sniper2_ClientEntity_Actor::GetAnyBoneIDFromBodyPart(SNIPER2_BODY_PART_LEFT_ARM), xRandomDir, false, false, false, false);

        } else {

            m_xOwnerActor.GetFlinchBlend(Sniper2_ClientEntity_Actor::GetAnyBoneIDFromBodyPart(SNIPER2_BODY_PART_LEFT_ARM), xImpactDirection, xFlinchBlend);
        }

        xFlinchBlend.m_fPrimaryDirWeight *= fWeight;
        xFlinchBlend.m_fSecondaryDirWeight *= fWeight;

        if (bRehit && !m_xOwnerActor.IsAIActor()) {

            xFlinchBlend.m_fPrimaryDirWeight *= dvs_fRehitWeight;
            xFlinchBlend.m_fSecondaryDirWeight *= dvs_fRehitWeight;
        }

        if (xFlinchBlend.m_uPrimaryDirFlinch != 0u && pxArmsGroup != NULL) {

            Asura_AnimationBlend *pxBlend = new Asura_AnimationBlend_Secondary(xFlinchBlend.m_fPrimaryDirWeight, 0.1f, 0.3f);
            PlayAnimation(uFlags, 0x180u, xFlinchBlend.m_uPrimaryDirFlinch, pxBlend, pxArmsGroup, 0.0f);
        }

        if (xFlinchBlend.m_uSecondaryDirFlinch != 0u && pxArmsGroup != NULL) {

            Asura_AnimationBlend *pxBlend = new Asura_AnimationBlend_Secondary(xFlinchBlend.m_fSecondaryDirWeight, 0.1f, 0.3f);
            PlayAnimation(uFlags, 0x180u, xFlinchBlend.m_uSecondaryDirFlinch, pxBlend, pxArmsGroup, 0.0f);
        }
    }

    xFlinchBlend.Clear();

    if (bPlayLegsFlinch) {

        if (pxLegsGroup == NULL) {





            m_uRootLegsFlinchGroupHash = RecreateFlinchGroup(0x71E5E92Au, szROOTLEGSFLINCHGROUPNAME, pxLegsGroup, 0x200u);
        }

        xFlinchBlend.m_fPrimaryDirWeight = 1.0f;

        if (bLegsUseRandomDir) {


            xFlinchBlend.m_uPrimaryDirFlinch = m_xOwnerActor.GetDeathOrFlinchAnim(Sniper2_ClientEntity_Actor::GetAnyBoneIDFromBodyPart(SNIPER2_BODY_PART_LEFT_LEG), xRandomDir, false, false, false, false);

        } else {

            if (m_xOwnerActor.IsAIActor() && m_xOwnerActor.GetMovementSpeed() >= SNIPER2_MOVESPEED_MEDIUM) {

                Asura_Vector_3 xBaseTargetMoveDir;
                if (Asura_Network::IsServer()) {


                    Asura_AVector3 xMovementDirection;
                    m_xOwnerActor.GetMovementDirection(xMovementDirection);
                    xBaseTargetMoveDir = xMovementDirection;




                } else {

                    Asura_Vector_3 xVel;
                    m_xOwnerActor.GetCurrentVelocity(xVel);
                    const Asura_Matrix_3x3 &xOri = m_xOwnerActor.GetCurrentOrientation();
                    Asura_Vector_3 xDown(xOri.e12, xOri.e22, xOri.e32);
                    xVel = xVel - xDown * (xVel * xDown);
                }

                xBaseTargetMoveDir.Normalise();







                xFlinchBlend.m_uPrimaryDirFlinch = m_xOwnerActor.GetDeathOrFlinchAnimForMovement(Sniper2_ClientEntity_Actor::GetAnyBoneIDFromBodyPart(SNIPER2_BODY_PART_LEFT_LEG), xBaseTargetMoveDir, false, false, false, true);

            } else {


                xFlinchBlend.m_uPrimaryDirFlinch = m_xOwnerActor.GetDeathOrFlinchAnim(Sniper2_ClientEntity_Actor::GetAnyBoneIDFromBodyPart(SNIPER2_BODY_PART_LEFT_LEG), xImpactDirection, false, false, false, true);
            }
        }



        if (xFlinchBlend.m_uPrimaryDirFlinch != 0u && pxLegsGroup != NULL && !bIsPlayingLegsFlinch) {

            if (m_xOwnerActor.IsAIActor() && m_xOwnerActor.GetMovementSpeed() != SNIPER2_MOVESPEED_IDLE) {

                unsigned int uMovingAnimFlags = uFlags | 0x1000000u | 0x800000u | 0x400000u;
                float fBlendInTime = m_xOwnerActor.GetMovementSpeed() == SNIPER2_MOVESPEED_SLOW ? 0.1f : 0.3f;

                Asura_AnimationBlend *pxBlend = new Asura_AnimationBlend_Secondary(xFlinchBlend.m_fPrimaryDirWeight, fBlendInTime, 0.3f);
                PlayAnimation(uMovingAnimFlags, 0x200u, xFlinchBlend.m_uPrimaryDirFlinch, pxBlend, pxLegsGroup, 0.0f);

            } else {

                Asura_AnimationBlend *pxBlend = new Asura_AnimationBlend_Secondary(xFlinchBlend.m_fPrimaryDirWeight, 0.1f, 0.3f);
                PlayAnimation(uFlags, 0x200u, xFlinchBlend.m_uPrimaryDirFlinch, pxBlend, pxLegsGroup, 0.0f);
            }
        }
    }

    xFlinchBlend.Clear();

    if (bPlayTorsoFlinch) {

        if (pxTorsoGroup == NULL) {





            m_uRootTorsoFlinchGroupHash = RecreateFlinchGroup(0x3D31A69Cu, szROOTTORSOFLINCHGROUPNAME, pxTorsoGroup, 0x180u);
        }

        if (bTorsoUseRandomDir) {

            xFlinchBlend.m_fPrimaryDirWeight = 1.0f;

            xFlinchBlend.m_uPrimaryDirFlinch = m_xOwnerActor.GetDeathOrFlinchAnim(Sniper2_ClientEntity_Actor::GetAnyBoneIDFromBodyPart(SNIPER2_BODY_PART_CHEST), xRandomDir, false, false, false, false);

        } else {


            Asura_Vector_3 xRealDir(xImpactDirection);


            if (Sniper2_ClientEntity_Actor::GetBodyPartFromBoneID(iBoneHit) == SNIPER2_BODY_PART_CROTCH || Sniper2_ClientEntity_Actor::GetBodyPartFromBoneID(iBoneHit) == SNIPER2_BODY_PART_BUTT || Sniper2_ClientEntity_Actor::GetBodyPartFromBoneID(iBoneHit) == SNIPER2_BODY_PART_ABDOMEN) {

                xRealDir = -xImpactDirection;
            }
            m_xOwnerActor.GetFlinchBlend(Sniper2_ClientEntity_Actor::GetAnyBoneIDFromBodyPart(SNIPER2_BODY_PART_CHEST), xRealDir, xFlinchBlend);
        }

        xFlinchBlend.m_fPrimaryDirWeight *= fWeight;
        xFlinchBlend.m_fSecondaryDirWeight *= fWeight;
        if (bRehit && !m_xOwnerActor.IsAIActor()) {

            xFlinchBlend.m_fPrimaryDirWeight *= dvs_fRehitWeight;
            xFlinchBlend.m_fSecondaryDirWeight *= dvs_fRehitWeight;
        }

        if (xFlinchBlend.m_uPrimaryDirFlinch != 0u && pxTorsoGroup != NULL) {


            Asura_AnimationBlend *pxBlend = new Asura_AnimationBlend_Secondary(xFlinchBlend.m_fPrimaryDirWeight, 0.1f, 0.3f);
            PlayAnimation(uFlags, 0x180u, xFlinchBlend.m_uPrimaryDirFlinch, pxBlend, pxTorsoGroup, 0.0f);
        }

        if (xFlinchBlend.m_uSecondaryDirFlinch != 0u && pxTorsoGroup != NULL) {

            Asura_AnimationBlend *pxBlend = new Asura_AnimationBlend_Secondary(xFlinchBlend.m_fSecondaryDirWeight, 0.1f, 0.3f);
            PlayAnimation(uFlags, 0x180u, xFlinchBlend.m_uSecondaryDirFlinch, pxBlend, pxTorsoGroup, 0.0f);
        }
    }

    xFlinchBlend.Clear();

    if (bPlayHeadFlinch) {

        if (pxTorsoGroup == NULL) {





            m_uRootTorsoFlinchGroupHash = RecreateFlinchGroup(0x3D31A69Cu, szROOTTORSOFLINCHGROUPNAME, pxTorsoGroup, 0x180u);
        }

        if (bHeadUseRandomDir) {

            xFlinchBlend.m_fPrimaryDirWeight = 1.0f;

            xFlinchBlend.m_uPrimaryDirFlinch = m_xOwnerActor.GetDeathOrFlinchAnim(Sniper2_ClientEntity_Actor::GetAnyBoneIDFromBodyPart(SNIPER2_BODY_PART_HEAD), xRandomDir, false, false, false, false);

        } else {

            m_xOwnerActor.GetFlinchBlend(Sniper2_ClientEntity_Actor::GetAnyBoneIDFromBodyPart(SNIPER2_BODY_PART_HEAD), xImpactDirection, xFlinchBlend);
        }

        xFlinchBlend.m_fPrimaryDirWeight *= fWeight;
        xFlinchBlend.m_fSecondaryDirWeight *= fWeight;
        if (bRehit && !m_xOwnerActor.IsAIActor()) {

            xFlinchBlend.m_fPrimaryDirWeight *= dvs_fRehitWeight;
            xFlinchBlend.m_fSecondaryDirWeight *= dvs_fRehitWeight;
        }

        if (xFlinchBlend.m_uPrimaryDirFlinch != 0u && pxTorsoGroup != NULL) {


            Asura_AnimationBlend *pxBlend = new Asura_AnimationBlend_Secondary(xFlinchBlend.m_fPrimaryDirWeight, 0.1f, 0.3f);
            PlayAnimation(uFlags, 0x180u, xFlinchBlend.m_uPrimaryDirFlinch, pxBlend, pxTorsoGroup, 0.0f);
        }

        if (xFlinchBlend.m_uSecondaryDirFlinch != 0u && pxTorsoGroup != NULL) {

            Asura_AnimationBlend *pxBlend = new Asura_AnimationBlend_Secondary(xFlinchBlend.m_fSecondaryDirWeight, 0.1f, 0.3f);
            PlayAnimation(uFlags, 0x180u, xFlinchBlend.m_uSecondaryDirFlinch, pxBlend, pxTorsoGroup, 0.0f);
        }
    }


    unsigned int uFaceAnimHash = m_xOwnerActor.GetDeathOrFlinchFacialAnim(bDeathReplacement);
    uFlags = 0x80005u;
    Asura_AnimationBlend_AnimatedTween *pxFacialAnimBlend = NULL;

    if (!bDeathReplacement) {

        uFlags |= 2u;
        pxFacialAnimBlend = new Asura_AnimationBlend_AnimatedTween(0.1f, 0.1f, false);


        ++m_uNumHits;
        m_fSpeedRestrictionTimer = m_fRestrictionDuration;

    } else {

        pxFacialAnimBlend = new Asura_AnimationBlend_AnimatedTween(0.1f, false);
        uFlags |= 8u;
        uFlags |= 0x10000u;
    }

    if (pxFacialAnimBlend != NULL && uFaceAnimHash != 0u) {

        if (m_uFacialFlinchACHash != 0u) {

            Asura_AnimationController_Animation *pxAACA = GetAnimation()->GetControllerAnimationFromHash(m_uFacialFlinchACHash);
            if (pxAACA != NULL) {

                pxAACA->Stop();
            }
        }
        pxFacialAnimBlend->SetPlayOnStateIn(true);
        pxFacialAnimBlend->SetDeltasUseBlends(true);
        m_uFacialFlinchACHash = PlayAnimation(uFlags, 0x180u, uFaceAnimHash, pxFacialAnimBlend, NULL, 0.0f);

    } else if (pxFacialAnimBlend != NULL) {

        delete pxFacialAnimBlend;
    }





    if (m_xOwnerActor.IsAIActor() && m_xOwnerActor.GetInventorySystem() && m_xOwnerActor.GetInventorySystem()->IsMaster() && !bDeathReplacement) {

        Sniper2_Inventory_System *pxInventory = m_xOwnerActor.GetInventorySystem();
        if (pxInventory != NULL) {

            Sniper2_Inventory_Group *pxGroup = pxInventory->GetGroup(0xD0CDC21Cu);
            if (pxGroup != NULL) {

                Sniper2_InventoryWeapon_RangedWeapon *pxCurrentWeapon = static_cast<Sniper2_InventoryWeapon_RangedWeapon *>(pxGroup->GetCurrentInventoryItem());
                if (pxCurrentWeapon != NULL && pxCurrentWeapon->IsUsing(false)) {

                    pxCurrentWeapon->RequestEndUsage(false, 0u);
                }
            }
        }
    }
}

// match: 0x01755DC0
void Sniper2_Vertebrate_AnimationHandler::AddHandsPose(unsigned int uRightHandPoseAnimHash, unsigned int uLeftHandPoseAnimHash, bool bInstant) {
    unsigned int uFlags = 0x8000Du;

    uFlags |= 0x10000u;
    if (uRightHandPoseAnimHash != 0u) {

        Asura_AnimationBlend *pxBlend = NULL;
        if (bInstant) {

            pxBlend = new Asura_AnimationBlend(1.0f);
        }
        else {

            pxBlend = new Asura_AnimationBlend_AnimatedTween(0.1f, false);
        }
        PlayAnimation(uFlags, 0x100u, uRightHandPoseAnimHash, pxBlend, NULL, 0.0f);
    }

    if (uLeftHandPoseAnimHash != 0u) {

        Asura_AnimationBlend *pxBlend = NULL;
        if (bInstant) {

            pxBlend = new Asura_AnimationBlend(1.0f);
        }
        else {

            pxBlend = new Asura_AnimationBlend_AnimatedTween(0.1f, false);
        }
        PlayAnimation(uFlags, 0x100u, uLeftHandPoseAnimHash, pxBlend, NULL, 0.0f);
    }
}

// match: 0x01756070
void Sniper2_Vertebrate_AnimationHandler::GetCurrentStateDescription(char *szStateDesc) {
    Sniper2_Actor_AnimStateData::GetStateDescription(szStateDesc, 64u, m_eAimingState, m_eMovementState, m_xOwnerActor.GetMovementSpeed());
}



// match: 0x01756110
bool Sniper2_Vertebrate_AnimationHandler::OnWeaponTweening(const unsigned int uAnimHash, const unsigned int uDeltaAnimHash, const bool bInstant, float fStartTimer) {


    if (m_pxAnimation == NULL || m_xOwnerActor.IsDead() || m_bHasRecreatedState) {

        return false;
    }

    m_uCurrentExtendWeaponAnimHashID = 0u;

    m_uCurrentRetractWeaponAnimHashID = 0u;

    if (!bInstant && uAnimHash != 0u) {

        unsigned int uAnimFlags = 0xD;
        unsigned int uJunkHash = 0u;

        m_uCurrentExtendWeaponAnimHashID = PlayWeaponAnimation(uAnimHash, uDeltaAnimHash, dbg_fWeaponSwitchAnimsTweenDuration, dbg_fWeaponSwitchAnimsTweenDuration, false, false, false, true, uJunkHash, uAnimFlags, fStartTimer);
    }

    return true;
}

// match: 0x01756280
bool Sniper2_Vertebrate_AnimationHandler::OnWeaponExtending(const unsigned int uAnimHash, const unsigned int uDeltaAnimHash, const bool bCalculateMovement) {


    if (m_pxAnimation == NULL || m_xOwnerActor.IsDead() || m_bHasRecreatedState) {

        return false;
    }

    m_uCurrentExtendWeaponAnimHashID = 0u;
    m_uCurrentRetractWeaponAnimHashID = 0u;

    if (uAnimHash != 0u) {

        unsigned int uAnimFlags = 0x80007u;
        unsigned int uJunkHash = 0u;
        const float fTweenTime = dbg_fWeaponSwitchAnimsTweenDuration;

        if (m_xOwnerVertebrate.GetAnimSequenceHandler() != NULL) {

            Asura_AnimationBlend *pxBlend = new Sniper2_AnimationBlend_TweenInUseGroup(fTweenTime, 0.2f, false, false, false, false);
            m_uCurrentExtendWeaponAnimHashID = PlayAnimation(uAnimFlags, 0x180u, uAnimHash, pxBlend, NULL, 0.0f);

        } else {

            m_uCurrentExtendWeaponAnimHashID = PlayWeaponAnimation(uAnimHash, uDeltaAnimHash, fTweenTime, fTweenTime, false, false, false, true, uJunkHash, uAnimFlags, 0.0f);
        }

        return true;
    }

    return false;
}

// match: 0x017564F0
bool Sniper2_Vertebrate_AnimationHandler::OnWeaponRetracting(const unsigned int uAnimHash, const unsigned int uDeltaAnimHash, const bool bCalculateMovement) {



    if (m_pxAnimation == NULL || m_xOwnerActor.IsDead() || m_bHasRecreatedState) {

        return false;
    }

    m_uCurrentExtendWeaponAnimHashID = 0u;
    m_uCurrentRetractWeaponAnimHashID = 0u;

    if (uAnimHash != 0u) {

        unsigned int uAnimFlags = 0x80007u;
        unsigned int uJunkHash = 0u;
        const float fTweenTime = dbg_fWeaponSwitchAnimsTweenDuration;

        if (m_xOwnerVertebrate.GetAnimSequenceHandler() != NULL) {

            Asura_AnimationBlend *pxBlend = new Sniper2_AnimationBlend_TweenInUseGroup(fTweenTime, 0.2f, false, false, true, false);
            m_uCurrentRetractWeaponAnimHashID = PlayAnimation(uAnimFlags, 0x180u, uAnimHash, pxBlend, NULL, 0.0f);

        } else {

            m_uCurrentRetractWeaponAnimHashID = PlayWeaponAnimation(uAnimHash, uDeltaAnimHash, fTweenTime, fTweenTime, false, false, false, true, uJunkHash, uAnimFlags, 0.0f);
        }

        return true;
    }

    return false;
}






// match: 0x01756760
unsigned int Sniper2_Vertebrate_AnimationHandler::PlayThrowAnimation(const unsigned int uAnimHash, const unsigned int uDeltaAnimHash, const float fTweenInTime, const float fTweenOutTime, unsigned int &uDeltaAnimControllerHash, unsigned int uFlags)
{
    if (m_pxAnimation != NULL) {


        Asura_AnimationController_Group *pxThrowGroup = m_uThrowGroupHash != 0u ? m_pxAnimation->GetControllerGroupFromHash(m_uThrowGroupHash) : NULL;

        if (pxThrowGroup == NULL) {


            Sniper2_AnimationBlend_TweenInUseGroup *pxGroupBlend = new Sniper2_AnimationBlend_TweenInUseGroup(0.0f, 0.0f, false, false, false, false);
            unsigned int uGroupFlags = 0x40003u;

            pxThrowGroup = m_pxAnimation->CreateControllerGroup(0x64F65CC3u, uGroupFlags, 0x3200u, pxGroupBlend, NULL);
            if (pxThrowGroup != NULL) {

                m_uThrowGroupHash = pxThrowGroup->GetControllerHash();

                pxThrowGroup->SetName(szTHROWING_GROUPNAME);
            }



            Asura_AnimationBlend *pxNullBlend = new Asura_AnimationBlend(1.0f, false);
            unsigned int uNullFlags = 13u;
            pxNullBlend->SetDeltasUseBlends(true);
            unsigned int uNullID = PlayAnimation(uNullFlags, 0x6000u, s_uNullDelta, pxNullBlend, pxThrowGroup, 0.0f);
            Asura_AnimationController_Animation *pxAACA = m_pxAnimation->GetControllerAnimationFromHash(uNullID);
            if (pxAACA != NULL) {

                pxAACA->Stop();
            }
        }

        if (pxThrowGroup != NULL) {

            Asura_AnimationBlend_Tween *pxBlend = new Asura_AnimationBlend_AnimatedTween(fTweenInTime, fTweenOutTime, false);

            const unsigned int uAACAHash = PlayAnimation(uFlags, 0x3200u, uAnimHash, pxBlend, pxThrowGroup, 0.0f);
            if (uDeltaAnimHash != 0u) {

                Asura_AnimationBlend_Tween *pxBlend2 = new Asura_AnimationBlend_Secondary(1.0f, fTweenInTime, fTweenOutTime);
                pxBlend2->SetDeltasUseBlends(true);


                uDeltaAnimControllerHash = PlayAnimation(uFlags | 0x80000u, 0x3200u, uDeltaAnimHash, pxBlend2, pxThrowGroup, 0.0f);
            }
            else {

                uDeltaAnimControllerHash = 0u;
            }

            return uAACAHash;
        }
    }

    return 0u;
}

// match: 0x01756B60
void Sniper2_Vertebrate_AnimationHandler::FinishCurrentWeaponAction() {
    Asura_AnimationController_Group *pxWeaponGroup = m_pxAnimation->GetControllerGroupFromHash(m_uWeaponActionGroupHash);

    Asura_AnimationController_Animation *pxAnim = pxWeaponGroup != NULL ? static_cast<Asura_AnimationController_Animation *>(pxWeaponGroup->GetFirstChildController()) : NULL;
    while (pxAnim != NULL) {

        pxAnim->Stop();
        if (pxAnim->GetBlendToNextController()) {

            pxAnim = static_cast<Asura_AnimationController_Animation *>(pxAnim->GetBlendToNextController()->GetNextController());

        } else {

            pxAnim = NULL;
        }
    }



    Sniper2_AnimationBlend_TweenInUseGroup *pxGroupTween = pxWeaponGroup != NULL ? static_cast<Sniper2_AnimationBlend_TweenInUseGroup *>(pxWeaponGroup->GetBlendToPreviousController()) : NULL;
    if (pxGroupTween != NULL) {

        pxGroupTween->ChangeTweenDuration(pxGroupTween->GetTweenInDuration(), dbg_fWeaponStateChangeTweenTime);
    }
}









// match: 0x01756CA0
unsigned int Sniper2_Vertebrate_AnimationHandler::PlayWeaponAnimation(const unsigned int uAnimHash, const unsigned int uDeltaAnimHash, const float fTweenInTime, const float fTweenOutTime, bool bUseFiringGroup, bool bUseNewGroup, bool bAnimatedTweenIn, bool bAnimatedTweenOut, unsigned int &uDeltaAnimControllerHash, unsigned int uFlags, float fStartTimer)
{
    if (m_pxAnimation != NULL) {

        unsigned int uGroup = 0u;
        if (bUseFiringGroup) {

            uGroup = m_uRootFiringGroupHash;
        }
        else {


            Asura_AnimationController_Group *pxWeaponGroup = m_uWeaponActionGroupHash != 0u ? m_pxAnimation->GetControllerGroupFromHash(m_uWeaponActionGroupHash) : NULL;






            if (pxWeaponGroup == NULL || fStartTimer > 0.0f || bUseNewGroup || m_uWeaponActionGroupWeaponHash != m_uCurrentWeapon) {

                Asura_AnimationController_Group *pxParentGroup = m_pxAnimation->GetControllerGroupFromHash(m_uRootWeaponGroupHash);
                float fTweenIn = fStartTimer > 0.0f ? dbg_fWeaponStateChangeTweenTime : fTweenInTime;


                Sniper2_AnimationBlend_TweenInUseGroup *pxGroupBlend = new Sniper2_AnimationBlend_TweenInUseGroup(fTweenIn, fTweenOutTime, false, bAnimatedTweenIn, bAnimatedTweenOut, false);

                if (!bAnimatedTweenIn) {

                    pxGroupBlend->SetPlayOnStateIn(true);
                }

                unsigned int uGroupFlags = 3u;
                if (pxWeaponGroup != NULL) {

                    uGroupFlags |= 4u;
                }



                Asura_AnimationController_Group *pxGroup = m_pxAnimation->CreateControllerGroup(0xF6573BBEu, uGroupFlags, 0x10000u, pxGroupBlend, pxParentGroup);
                if (pxGroup != NULL) {

                    m_uWeaponActionGroupHash = pxGroup->GetControllerHash();
                    m_uWeaponActionGroupWeaponHash = m_uCurrentWeapon;

                    pxGroup->SetName(szWEAPON_ACTIONS_GROUPNAME);
                }
            }


            uGroup = m_uWeaponActionGroupHash;
        }


        Asura_AnimationController_Group *pxWeaponGroup = m_pxAnimation->GetControllerGroupFromHash(uGroup);
        ASURA_ASSERT(pxWeaponGroup, "Unable to get weapon group");
        if (pxWeaponGroup != NULL) {

            Asura_AnimationBlend_Tween *pxBlend = NULL;
            if (bAnimatedTweenIn && bAnimatedTweenOut) {

                pxBlend = new Asura_AnimationBlend_AnimatedTween(fTweenInTime, fTweenOutTime, false);
            }
            else if (bAnimatedTweenIn || bAnimatedTweenOut) {

                pxBlend = new Sniper2_AnimationBlend_TweenInUseGroup(fTweenInTime, fTweenOutTime, false, bAnimatedTweenIn, bAnimatedTweenOut, false);
            }
            else {

                pxBlend = new Asura_AnimationBlend_Tween(fTweenInTime, fTweenOutTime, false);
            }

            pxBlend->SetDeltasUseBlends(true);

            if (!bAnimatedTweenIn) {

                pxBlend->SetPlayOnStateIn(true);
            }




            Sniper2_AnimationBlend_TweenInUseGroup *pxGroupTween = static_cast<Sniper2_AnimationBlend_TweenInUseGroup *>(pxWeaponGroup->GetBlendToPreviousController());
            if (pxGroupTween != NULL) {

                pxGroupTween->SetUseAnimatedTweenIn(bAnimatedTweenIn);
                pxGroupTween->SetUseAnimatedTweenOut(bAnimatedTweenOut);
                pxGroupTween->ChangeTweenDuration(fTweenInTime, fTweenOutTime);
                pxGroupTween->SetPlayOnStateIn(!bAnimatedTweenIn);
            }

            unsigned int uPriority = 0x10000u;

            const unsigned int uAACAHash = PlayAnimation(uFlags, uPriority, uAnimHash, pxBlend, pxWeaponGroup, 0.0f);

            if (!bAnimatedTweenIn && uAACAHash != 0u) {


                Asura_AnimationController_Animation *pxAACA = m_pxAnimation->GetControllerAnimationFromHash(uAACAHash);
                if (pxAACA != NULL) {

                    if (fStartTimer > 0.0f) {

                        pxAACA->SetParametricTimer(fStartTimer, true);
                    }
                    pxAACA->Pause();
                }
            }

            if (uDeltaAnimHash != 0u) {

                Asura_AnimationBlend_Tween *pxBlend2 = NULL;
                if (bAnimatedTweenIn && bAnimatedTweenOut) {

                    pxBlend2 = new Asura_AnimationBlend_AnimatedTween(fTweenInTime, fTweenOutTime, false);
                }
                else if (bAnimatedTweenIn || bAnimatedTweenOut) {

                    pxBlend2 = new Sniper2_AnimationBlend_TweenInUseGroup(fTweenInTime, fTweenOutTime, false, bAnimatedTweenIn, bAnimatedTweenOut, false);
                }
                else {

                    pxBlend2 = new Asura_AnimationBlend_Tween(fTweenInTime, fTweenOutTime, false);
                }

                pxBlend2->SetDeltasUseBlends(true);
                if (!bAnimatedTweenIn) {

                    pxBlend2->SetPlayOnStateIn(true);
                }

                uDeltaAnimControllerHash = PlayAnimation(uFlags | 0x80000u, uPriority, uDeltaAnimHash, pxBlend2, pxWeaponGroup, 0.0f);

                if (!bAnimatedTweenIn) {

                    Asura_AnimationController_Animation *pxAACA = m_pxAnimation->GetControllerAnimationFromHash(uDeltaAnimControllerHash);
                    if (pxAACA != NULL) {

                        if (fStartTimer > 0.0f) {

                            pxAACA->SetParametricTimer(fStartTimer, true);
                        }
                        pxAACA->Pause();
                    }
                }
            }

            else {

                uDeltaAnimControllerHash = 0u;
            }

            return uAACAHash;
        }
    }

    return 0u;
}

// match: 0x01757600
void Sniper2_Vertebrate_AnimationHandler::StopWeaponAnimation(const unsigned int uAnimControllerHash, const bool bInstant) {


    if (uAnimControllerHash != 0u) {

        if (m_pxAnimation != NULL) {

            Asura_AnimationController_Animation *pxAACA = m_pxAnimation->GetControllerAnimationFromHash(uAnimControllerHash);
            if (pxAACA != NULL) {

                unsigned int uControllerFlags = pxAACA->GetControllerFlags();
                uControllerFlags &= ~0x10000u;





                if ((bInstant && !m_xOwnerActor.IsSwappingWeapon()) || ((uControllerFlags & 2u) == 0u && (uControllerFlags & 8u) == 0u)) {

                    uControllerFlags |= 2u;
                }

                pxAACA->SetControllerFlags(uControllerFlags);

                if (bInstant) {

                    pxAACA->Stop();
                }
            }
        }
    }
}

// match: 0x01757700
bool Sniper2_Vertebrate_AnimationHandler::IsWeaponAnimationPlaying(const unsigned int uAnimControllerHash) const {
    Asura_AnimationController_Animation *pxAACA = m_pxAnimation != NULL ? m_pxAnimation->GetControllerAnimationFromHash(uAnimControllerHash) : NULL;
    if (pxAACA != NULL) {

        return !pxAACA->IsFinished();

    } else {

        return false;
    }
}

// match: 0x017577C0
unsigned int Sniper2_Vertebrate_AnimationHandler::GetFootStepFlags() const {
    const Asura_AnimationController_Animation *pxAACA = m_pxAnimation->GetControllerAnimationFromHash(m_uFootstepsAACAHash);
    if (pxAACA != NULL) {

        return pxAACA->GetFlagsForLastFrame();

    } else {


        return 0u;
    }
}

// match: 0x01757850
void Sniper2_Vertebrate_AnimationHandler::UpdateAnimBlends(const bool bLoop, const float fOSMoveDirAngle, const bool bNewStateSync) {
    if (m_pxAnimation == NULL) { return; }


    Asura_AnimationController_Group *pxSlowSpeedAACG = m_pxAnimation->GetControllerGroupFromHash(m_auSpeedAACGHash[0]);
    if (pxSlowSpeedAACG != NULL) {

        Asura_AnimationBlend *pxBlend = pxSlowSpeedAACG->GetBlendToNextController();
        if (pxBlend != NULL) {

            pxBlend->SetWeight(m_fCurrentBlendSpeed);
        }
    }


    Asura_AnimationController_Animation *pxSlowWeaponAACA = m_pxAnimation->GetControllerAnimationFromHash(m_auWeaponAACAHash[0]);
    if (pxSlowWeaponAACA != NULL) {

        Asura_AnimationBlend *pxBlend = pxSlowWeaponAACA->GetBlendToNextController();
        if (pxBlend != NULL) {

            pxBlend->SetWeight(m_fCurrentBlendSpeed);
        }
    }

    unsigned int uBestSpeed = m_fCurrentBlendSpeed > 0.5f ? 1u : 0u;
    unsigned int uBestDir = 0u;
    for (unsigned int uSpeedItr = 0u; uSpeedItr < 2u; ++uSpeedItr) {

        const Sniper2_Actor_AnimStateData *pxSpeedData = uSpeedItr == 0u ? m_pxCurrentSlowAnimData : m_pxCurrentFastAnimData;
        if (pxSpeedData != NULL) {

            if (pxSpeedData->GetNumBlendRegions() > 0u) {

                unsigned int uNumInRegions = 0u;
                int iCurrentRegionIndex = -1;
                int iLastRegionIndex = -1;
                int aiInRegion[2];
                int aiInRegionACWAnimIndex[2];
                float afInRegionParametric[2];
                bool bInTweenRegion[2];

                for (unsigned int uRegionIndexItr = 0u; uRegionIndexItr < 2u; ++uRegionIndexItr) {

                    aiInRegion[uRegionIndexItr] = -1;
                    aiInRegionACWAnimIndex[uRegionIndexItr] = -1;
                    afInRegionParametric[uRegionIndexItr] = 0.0f;
                    bInTweenRegion[uRegionIndexItr] = false;
                }

                for (unsigned int uRegionItr = 0u; uRegionItr < pxSpeedData->GetNumBlendRegions() && uNumInRegions < 2u; ++uRegionItr) {

                    const Sniper2_Actor_AnimStateData_Directional_Region *pxRegion = pxSpeedData->GetBlendRegion(uRegionItr);
                    if (pxRegion != NULL && pxRegion->GetNumAnims() > 1u && Sniper2_Maths::IsAngleInRange(fOSMoveDirAngle, pxRegion->GetAngle(0u), pxRegion->GetAngle(pxRegion->GetNumAnims() - 1u), NULL)) {

                        bInTweenRegion[uNumInRegions] = Sniper2_Maths::IsAngleInRange(fOSMoveDirAngle, pxRegion->GetTweenAngleACW(), pxRegion->GetTweenAngleCW(), NULL);
                        if (m_auCurrentAnimBlendRegion[uSpeedItr] == uRegionItr) {

                            iCurrentRegionIndex = uNumInRegions;
                        }
                        if (m_auLastAnimBlendRegion[uSpeedItr] == uRegionItr) {

                            iLastRegionIndex = uNumInRegions;
                        }
                        aiInRegion[uNumInRegions] = uRegionItr;
                        for (unsigned int uAnimItr = 1u; uAnimItr < pxRegion->GetNumAnims(); ++uAnimItr) {

                            float fParametric;
                            if (Sniper2_Maths::IsAngleInRange(fOSMoveDirAngle, pxRegion->GetAngle(uAnimItr - 1u), pxRegion->GetAngle(uAnimItr), &fParametric)) {

                                aiInRegionACWAnimIndex[uNumInRegions] = uAnimItr - 1u;
                                afInRegionParametric[uNumInRegions] = fParametric;
                            }
                        }
                        ++uNumInRegions;
                    }
                }

                ASURA_ASSERT(!( bInTweenRegion[ 0 ] && bInTweenRegion[ 1 ] ), "Can't be in two tween regions at one, error in movement template blueprint");
                ASURA_ASSERTF(uNumInRegions == 1 || uNumInRegions == 2, "Blended Anim Movement Blueprint not set up correctly for entity %d we have %d valid regions at angle %.0f", m_uOwnerGuid, uNumInRegions, Asura_Maths::RadToDeg(fOSMoveDirAngle));
                bool bTweenFlagPresent = true;
                unsigned int uNextRegionIndex = 0u;
                bool bTweenNow = false;
                float fTweenTime = GetDefaultDirectionBlendTweenTime();
                int iRegionOverride = m_xMoveNextAnimOverrideData.m_uRegion;


                if (uBestSpeed == uSpeedItr && m_xMoveNextAnimOverrideData.m_bSetRegionOverride && (aiInRegion[0] == iRegionOverride || aiInRegion[1] == iRegionOverride)) {

                    bTweenNow = true;
                    if (aiInRegion[1] == iRegionOverride) {

                        uNextRegionIndex = 1u;
                    }
                }
                else if (iCurrentRegionIndex < 0) {

                    bTweenNow = true;
                    if (uNumInRegions == 2u && (iLastRegionIndex == 0 || bInTweenRegion[1])) {

                        uNextRegionIndex = 1u;
                    }
                }
                else if (uNumInRegions == 2u && bInTweenRegion[1 - iCurrentRegionIndex] && bTweenFlagPresent) {

                    bTweenNow = true;
                    uNextRegionIndex = 1 - iCurrentRegionIndex;
                }
                else if (m_auCurrentACWAnimIndex[uSpeedItr] != static_cast<unsigned int>(aiInRegionACWAnimIndex[iCurrentRegionIndex])) {

                    bTweenNow = true;
                    uNextRegionIndex = iCurrentRegionIndex;


                    if (fTweenTime < 0.1f) {

                        fTweenTime = 0.1f;
                    }
                }

                if (m_auCurrentACWAnimIndex[uSpeedItr] == 0xFFFFFFFFu) {

                    bTweenNow = true;
                    fTweenTime = 0.0f;
                    if (!bNewStateSync) {

                        m_uFootstepsAACAHash = 0u;
                    }
                }

                if (bTweenNow) {

                    const Sniper2_Actor_AnimStateData_Directional_Region *pxRegion = pxSpeedData->GetBlendRegion(aiInRegion[uNextRegionIndex]);
                    const Sniper2_Actor_AnimStateData *pxAnimDataACW = pxRegion != NULL ? pxRegion->GetAnimData(Asura_Maths::Max(aiInRegionACWAnimIndex[uNextRegionIndex], 0)) : NULL;
                    const Sniper2_Actor_AnimStateData *pxAnimDataCW = pxRegion != NULL ? pxRegion->GetAnimData(aiInRegionACWAnimIndex[uNextRegionIndex] + 1) : NULL;

                    m_afCurrentBlendDir[uSpeedItr] = afInRegionParametric[uNextRegionIndex];
                    m_auLastAnimBlendRegion[uSpeedItr] = m_auCurrentAnimBlendRegion[uSpeedItr];
                    m_auCurrentAnimBlendRegion[uSpeedItr] = aiInRegion[uNextRegionIndex];
                    m_auCurrentACWAnimIndex[uSpeedItr] = aiInRegionACWAnimIndex[uNextRegionIndex];
                    if (pxAnimDataACW != NULL && pxAnimDataACW->GetAnimHash() != 0u && pxAnimDataCW != NULL && pxAnimDataCW->GetAnimHash() != 0u) {

                        TweenToNewDirectionalAnimGroup(pxAnimDataACW, pxAnimDataCW, uSpeedItr, afInRegionParametric[uNextRegionIndex], bLoop, fTweenTime);
                    }
                    if (uSpeedItr == uBestSpeed) {

                        uBestDir = afInRegionParametric[uNextRegionIndex] > 0.5f ? 1u : 0u;
                    }

                } else {

                    Asura_AnimationController_Animation *pxAACA = m_pxAnimation->GetControllerAnimationFromHash(m_aauAACAHash[uSpeedItr][0]);
                    if (pxAACA != NULL) {

                        Asura_AnimationBlend *pxBlend = pxAACA->GetBlendToNextController();
                        if (pxBlend != NULL) {

                            pxBlend->SetWeight(afInRegionParametric[iCurrentRegionIndex]);
                            m_afCurrentBlendDir[uSpeedItr] = afInRegionParametric[iCurrentRegionIndex];
                        }
                    }
                    if (uSpeedItr == uBestSpeed) {

                        uBestDir = afInRegionParametric[iCurrentRegionIndex] > 0.5f ? 1u : 0u;
                    }
                }
            }



        } else {

            for (unsigned int uDirItr = 0u; uDirItr < 2u; ++uDirItr) {

                m_aauAACAHash[uSpeedItr][uDirItr] = 0u;
                m_aauAnimDurationModifier[uSpeedItr][uDirItr] = 1.0f;
            }

        }
    }

    m_uFootstepsAACAHash = m_aauAACAHash[uBestSpeed][uBestDir];

    UpdateCanPlaySoundsFlags();


    float fSlowDuration = -1.0f;
    if (m_pxCurrentSlowAnimData != NULL) {

        if (m_pxCurrentSlowAnimData->GetAnimHash() != 0u) {

            Asura_Hierarchy_Anim *pxSlowHA = Asura_Animation_System::GetAnimByHash(m_pxCurrentSlowAnimData->GetAnimHash());
            fSlowDuration = pxSlowHA != NULL ? pxSlowHA->GetDuration() : -1.0f;
            fSlowDuration *= m_pxCurrentSlowAnimData->GetAnimDurationModifier();

        } else {

            const Asura_AnimationController_Animation *pxSlowACWAACA = m_pxAnimation->GetControllerAnimationFromHash(m_aauAACAHash[0][0]);
            const Asura_Hierarchy_Anim *pxSlowACWAnim = pxSlowACWAACA != NULL ? pxSlowACWAACA->GetAnimation() : NULL;
            float fSlowACWDuration = pxSlowACWAnim != NULL ? pxSlowACWAnim->GetDuration() : -1.0f;
            fSlowACWDuration *= m_aauAnimDurationModifier[0][0];

            const Asura_AnimationController_Animation *pxSlowCWAACA = m_pxAnimation->GetControllerAnimationFromHash(m_aauAACAHash[0][1]);
            const Asura_Hierarchy_Anim *pxSlowCWAnim = pxSlowCWAACA != NULL ? pxSlowCWAACA->GetAnimation() : NULL;
            float fSlowCWDuration = pxSlowCWAnim != NULL ? pxSlowCWAnim->GetDuration() : -1.0f;
            fSlowCWDuration *= m_aauAnimDurationModifier[0][1];

            fSlowDuration = fSlowACWDuration < 0.0f ? fSlowCWDuration : fSlowCWDuration < 0.0f ? fSlowACWDuration : Asura_Maths::Lerp(fSlowACWDuration, fSlowCWDuration, m_afCurrentBlendDir[0]);
        }
    }

    float fFastDuration = -1.0f;
    if (m_pxCurrentFastAnimData != NULL) {

        if (m_pxCurrentFastAnimData->GetAnimHash() != 0u) {

            Asura_Hierarchy_Anim *pxFastHA = Asura_Animation_System::GetAnimByHash(m_pxCurrentFastAnimData->GetAnimHash());
            fFastDuration = pxFastHA != NULL ? pxFastHA->GetDuration() : -1.0f;
            fFastDuration *= m_pxCurrentFastAnimData->GetAnimDurationModifier();

        } else {

            const Asura_AnimationController_Animation *pxFastACWAACA = m_pxAnimation->GetControllerAnimationFromHash(m_aauAACAHash[1][0]);
            const Asura_Hierarchy_Anim *pxFastACWAnim = pxFastACWAACA != NULL ? pxFastACWAACA->GetAnimation() : NULL;
            float fFastACWDuration = pxFastACWAnim != NULL ? pxFastACWAnim->GetDuration() : -1.0f;
            fFastACWDuration *= m_aauAnimDurationModifier[1][0];

            const Asura_AnimationController_Animation *pxFastCWAACA = m_pxAnimation->GetControllerAnimationFromHash(m_aauAACAHash[1][1]);
            const Asura_Hierarchy_Anim *pxFastCWAnim = pxFastCWAACA != NULL ? pxFastCWAACA->GetAnimation() : NULL;
            float fFastCWDuration = pxFastCWAnim != NULL ? pxFastCWAnim->GetDuration() : -1.0f;
            fFastCWDuration *= m_aauAnimDurationModifier[1][1];

            fFastDuration = fFastACWDuration < 0.0f ? fFastCWDuration : fFastCWDuration < 0.0f ? fFastACWDuration : Asura_Maths::Lerp(fFastACWDuration, fFastCWDuration, m_afCurrentBlendDir[1]);
        }
    }

    float fDuration = fSlowDuration < 0.0f ? fFastDuration : fFastDuration < 0.0f ? fSlowDuration : Asura_Maths::Lerp(fSlowDuration, fFastDuration, m_fCurrentBlendSpeed);

    for (unsigned int uSpeedItr = 0u; uSpeedItr < 2u; ++uSpeedItr) {

        for (unsigned int uDirItr = 0u; uDirItr < 2u; ++uDirItr) {

            Asura_AnimationController_Animation *pxAACA = m_pxAnimation->GetControllerAnimationFromHash(m_aauAACAHash[uSpeedItr][uDirItr]);
            if (pxAACA != NULL) {

                ASURA_ASSERT(fDuration >= 0.0f, "Couldn't get a good duration");
                if (fDuration >= 0.0f) {

                    pxAACA->SetDuration(fDuration);
                }
            }
        }
    }
}

// data: 0x01E6817C
static float dbg_fDefaultFOV = Asura_Maths::DegToRad(53.0f);
// match: 0x01758F30
void Sniper2_Vertebrate_AnimationHandler::TweenToNewDirectionalAnimGroup(const Sniper2_Actor_AnimStateData *pxAnimDataACW, const Sniper2_Actor_AnimStateData *pxAnimDataCW, const unsigned int uSpeedItr, const float fDirBlendWeight, const bool bLoop, const float fTweenTime)
{
    if (m_pxAnimation == NULL) { return; }

    unsigned int uGroupFlags = 7u;
    unsigned int uAnimFlags = 13u;
    if (bLoop) {

        uAnimFlags |= 0x10000u;
    }
    unsigned int uAnimFlagsWithVel = uAnimFlags | 0x400000u | 0x800000u | 0x1000000u;

    float fParametric = 0.0f;
    Asura_AnimationController_Animation *pxAACA = m_pxAnimation->GetControllerAnimationFromHash(m_uFootstepsAACAHash);
    if (pxAACA != NULL) {

        fParametric = pxAACA->GetParametricTimer();
    }

    for (unsigned int uDirItr = 0u; uDirItr < 2u; uDirItr++) {

        m_aauAACAHash[uSpeedItr][uDirItr] = 0u;
        m_aauAnimDurationModifier[uSpeedItr][uDirItr] = 1.0f;
    }
    m_auBankLeftAACAHash[uSpeedItr] = 0u;
    m_auBankRightAACAHash[uSpeedItr] = 0u;

    Asura_AnimationController_Group *pxSpeedAACG = m_pxAnimation->GetControllerGroupFromHash(m_auSpeedAACGHash[uSpeedItr]);
    ASURA_ASSERT(pxSpeedAACG, "Speed group gone missing");
    if (pxSpeedAACG != NULL) {

        Asura_AnimationBlend_AnimatedTween *pxDirGroupBlend = new Asura_AnimationBlend_AnimatedTween(fTweenTime, false);
        Asura_AnimationController_Group *pxDirGroup = m_pxAnimation->CreateControllerGroup(0x15C053F4u, uGroupFlags, 0x30000u, pxDirGroupBlend, pxSpeedAACG);
        if (pxDirGroup != NULL) {


            pxDirGroup->SetName("Direction Group");


            for (unsigned int uDirItr = 0u; uDirItr < 2u; uDirItr++) {


                unsigned int uAnimHash = 0u;
                if (uDirItr == 0u) {

                    if (pxAnimDataACW != NULL) {

                        uAnimHash = pxAnimDataACW->GetAnimHash();
                    }
                }
                else {

                    if (pxAnimDataCW != NULL) {

                        uAnimHash = pxAnimDataCW->GetAnimHash();
                    }
                }

                unsigned int uAACAHash = 0u;
                if (uAnimHash != 0u) {

                    Asura_AnimationBlend *pxDirBlend = new Asura_AnimationBlend(uDirItr == 0u ? 1.0f : fDirBlendWeight);
                    if (uDirItr == 1u) {

                        pxDirBlend->SetSlerpVelocity(true);
                    }

                    uAACAHash = PlayAnimation(uAnimFlagsWithVel, 0x30000u, uAnimHash, pxDirBlend, pxDirGroup, 0.0f);

                    Asura_AnimationController_Animation *pxNewAACA = m_pxAnimation->GetControllerAnimationFromHash(uAACAHash);
                    ASURA_ASSERT(pxNewAACA, "What? No anim!");
                    if (pxNewAACA != NULL) {

                        pxNewAACA->SetParametricTimer(fParametric, false);
                    }
                }

                m_aauAACAHash[uSpeedItr][uDirItr] = uAACAHash;

                if (uDirItr == 0u) {

                    if (pxAnimDataACW != NULL) {

                        m_aauAnimDurationModifier[uSpeedItr][uDirItr] = pxAnimDataACW->GetAnimDurationModifier();
                    }
                }
                else {

                    if (pxAnimDataCW != NULL) {

                        m_aauAnimDurationModifier[uSpeedItr][uDirItr] = pxAnimDataCW->GetAnimDurationModifier();
                    }
                }
            }




            UpdateWeaponHoldAndLoweredAnims(pxAnimDataACW, pxDirGroup, false);


            const unsigned int uBankFlags = uAnimFlags | 0x80000u;

            const unsigned int uBankLeftHash = pxAnimDataACW->GetBankLeftAnimHash();
            if (uBankLeftHash != 0u) {

                Asura_AnimationBlend *pxBankBlend = new Asura_AnimationBlend(
                    m_fBankLeftTimer <= 0.0f ? 0.0f : 1.0f);
                pxBankBlend->SetLODRange(20.0f * dbg_fDefaultFOV, 30.0f * dbg_fDefaultFOV);


                unsigned int uControllerHash = PlayAnimation(uBankFlags, 0x2C000u, uBankLeftHash, pxBankBlend, pxDirGroup, m_fBankLeftTimer);
                if (uControllerHash != 0u) {


                    Asura_AnimationController_Animation *pxController = m_pxAnimation->GetControllerAnimationFromHash(uControllerHash);
                    if (pxController != NULL) {

                        pxController->SetParametricTargetTime(m_fBankLeftTimer);
                        m_auBankLeftAACAHash[uSpeedItr] = uControllerHash;
                    }
                }
            }

            const unsigned int uBankRightHash = pxAnimDataACW->GetBankRightAnimHash();
            if (uBankRightHash != 0u) {

                Asura_AnimationBlend *pxBankBlend = new Asura_AnimationBlend(
                    m_fBankRightTimer <= 0.0f ? 0.0f : 1.0f);
                pxBankBlend->SetLODRange(20.0f * dbg_fDefaultFOV, 30.0f * dbg_fDefaultFOV);


                unsigned int uControllerHash = PlayAnimation(uBankFlags, 0x2C000u, uBankRightHash, pxBankBlend, pxDirGroup, m_fBankRightTimer);
                if (uControllerHash != 0u) {


                    Asura_AnimationController_Animation *pxController = m_pxAnimation->GetControllerAnimationFromHash(uControllerHash);
                    if (pxController != NULL) {

                        pxController->SetParametricTargetTime(m_fBankRightTimer);
                        m_auBankRightAACAHash[uSpeedItr] = uControllerHash;
                    }
                }
            }
        }
    }
}
// match: 0x017598C0
void Sniper2_Vertebrate_AnimationHandler::UpdateBankAnims()
{
    for (int i = 0; i < 2; i++) {

        if (m_auBankLeftAACAHash[i] != 0u) {


            Asura_AnimationController_Animation *pxController = m_pxAnimation->GetControllerAnimationFromHash(m_auBankLeftAACAHash[i]);
            if (pxController != NULL) {

                pxController->SetParametricTimer(m_fBankLeftTimer, false);
                pxController->SetParametricTargetTime(m_fBankLeftTimer);
                Asura_AnimationBlend *pxBlend = pxController->GetBlendToPreviousController();
                if (pxBlend != NULL) {

                    pxBlend->SetWeight(m_fBankLeftTimer <= 0.0f ? 0.0f : 1.0f);
                }
            }
        }

        if (m_auBankRightAACAHash[i] != 0u) {


            Asura_AnimationController_Animation *pxController = m_pxAnimation->GetControllerAnimationFromHash(m_auBankRightAACAHash[i]);
            if (pxController != NULL) {

                pxController->SetParametricTimer(m_fBankRightTimer, false);
                pxController->SetParametricTargetTime(m_fBankRightTimer);
                Asura_AnimationBlend *pxBlend = pxController->GetBlendToPreviousController();
                if (pxBlend != NULL) {

                    pxBlend->SetWeight(m_fBankRightTimer <= 0.0f ? 0.0f : 1.0f);
                }
            }
        }
    }
}

// match: 0x01759B10
const Sniper2_Actor_AnimStateData *Sniper2_Vertebrate_AnimationHandler::GetCurrentAnimStateData() const {
    const bool bSlow = m_fCurrentBlendSpeed < 0.5f;
    const Sniper2_Actor_AnimStateData *pxBestData = bSlow ? m_pxCurrentSlowAnimData : m_pxCurrentFastAnimData;
    if (pxBestData != NULL && pxBestData->GetNumBlendRegions() > 0u) {

        const unsigned int uBlendRegionIndex = m_auCurrentAnimBlendRegion[bSlow ? 0 : 1];
        if (uBlendRegionIndex < 4u) {

            const Sniper2_Actor_AnimStateData_Directional_Region *pxBestRegion = pxBestData->GetBlendRegion(uBlendRegionIndex);
            if (pxBestRegion != NULL) {

                const unsigned int uAnimIndex = m_auCurrentACWAnimIndex[bSlow ? 0 : 1];
                if (uAnimIndex < 5u) {

                    pxBestData = pxBestRegion->GetAnimData(uAnimIndex + (m_afCurrentBlendDir[bSlow ? 0 : 1] < 0.5f ? 0 : 1));
                }
            }
        }
    }

    return pxBestData;
}




// match: 0x01759CE0
const Sniper2_Actor_AnimStateData *Sniper2_Vertebrate_AnimationHandler::GetAnimStateData(const unsigned int uWeaponHash, unsigned int uAimingState, unsigned int uMoveState, unsigned int uMoveSpeed, unsigned int uRegionIndex, unsigned int uAnimIndex) const {


    const Sniper2_Actor_AnimStateData *pxData = Sniper2_Actor_AnimStateData::GetAnimStateData(uWeaponHash, uAimingState, uMoveState, uMoveSpeed);
    if (pxData != NULL && pxData->GetNumBlendRegions() > uRegionIndex) {

        const Sniper2_Actor_AnimStateData_Directional_Region *pxRegion = pxData->GetBlendRegion(uRegionIndex);
        if (pxRegion != NULL && pxRegion->GetNumAnims() > uAnimIndex) {

            pxData = pxRegion->GetAnimData(uAnimIndex);
        }
    }

    return pxData;
}






// match: 0x01759DD0
void Sniper2_Vertebrate_AnimationHandler::PredictMarkerLocationAtAnimFlag(const unsigned int uMainAnim, const unsigned int uMarkerHash, const unsigned int uFlag, Asura_Vector_3 &xPosition, Asura_Matrix_3x3 &xOrientation, const bool bUseRealBlend) const {
    Asura_Hierarchy_Anim *pxHierarchyAnim = Asura_Animation_System::GetAnimByHash(uMainAnim);
    float fPosition = 0.0f;
    if (pxHierarchyAnim != NULL) {

        pxHierarchyAnim->GetPositionOfFlagStart(uFlag, fPosition);
    }

    PredictMarkerLocationAtParametricTime(uMainAnim, uMarkerHash, fPosition, xPosition, xOrientation, bUseRealBlend);
}





// match: 0x01759EC0
void Sniper2_Vertebrate_AnimationHandler::PredictMarkerLocationAtParametricTime(const unsigned int uMainAnim, const unsigned int uMarkerHash, const float fTime, Asura_Vector_3 &xPosition, Asura_Matrix_3x3 &xOrientation, const bool bUseRealBlend) const
{
    unsigned int uInitialFlags = 1u;
    Asura_Vector_3 xPos(m_xOwnerActor.GetCurrentPosition());
    Asura_Matrix_3x3 xOri(m_xOwnerActor.GetCurrentOrientation());

    if (!bUseRealBlend && m_pxBodyRig != NULL) {

        Asura_AVector3 xAimDir;
        m_pxBodyRig->GetAimDirection(xAimDir);
        xAimDir.SetY(0.0f);
        Asura_Maths::OrientationFromDirection(xOri, Asura_Vector_3(xAimDir));
    }

    Asura_Animation *pxMainSkin = new Asura_Animation(m_pxAnimation->GetSkinHashID(0u));
    for (int i = 1; i < 2; i++) {

        pxMainSkin->SetSkin(m_pxAnimation->GetSkinHashID(i), i);
    }

    pxMainSkin->Copy(m_pxAnimation, false, false, false);
    pxMainSkin->SetPositionAndOrientation(xPos, xOri);

    Asura_AnimationBlend *pxBlend = NULL;
    if (bUseRealBlend) {

        pxBlend = new Asura_AnimationBlend(1.0f);
    }

    Asura_AnimationController_Animation *pxMainAnim = pxMainSkin->CreateControllerAnimation(uInitialFlags, 0u, uMainAnim, pxBlend, NULL);

    pxMainAnim->SetParametricTimer(fTime, true);
    pxMainAnim->Pause();

    pxMainSkin->Update(-1.0f, false);

    bool bFound = pxMainSkin->GetMarkerLocationFromHash(uMarkerHash, &xPosition, &xOrientation, true, -1);

    if (!bFound) {

        xPosition = xPos;
        xOrientation = xOri;
    }


    pxMainSkin->DestroyController(pxMainAnim->GetControllerHash());
    delete pxMainSkin;
}
// match: 0x0175A380
void Sniper2_Vertebrate_AnimationHandler::InitialiseIKSolver()
{
    bool bShouldInitialise = false;
    Sniper2_MovementState eMovementState = GetNewMovementState();
    switch (eMovementState) {

        case SNIPER2_MOVESTATE_NORMAL:
        case SNIPER2_MOVESTATE_CROUCH:
        case SNIPER2_MOVESTATE_CROUCH_HIGH:
        case SNIPER2_MOVESTATE_PATROL:
        {


            bShouldInitialise = m_eMovementState == SNIPER2_MOVESTATE_PRONE || m_eMovementState == SNIPER2_MOVESTATE_CARRY_BODY || m_eMovementState == SNIPER2_MOVESTATE_INCAPACITATED;
            break;
        }
        case SNIPER2_MOVESTATE_PRONE:
        case SNIPER2_MOVESTATE_INCAPACITATED:
        case SNIPER2_MOVESTATE_CARRY_BODY:
        {

            bShouldInitialise = true;
            break;
        }
        default:
        {
            break;
        }
    }


    if (bShouldInitialise || m_bIKSolverInitRequested) {

        if (m_xIKSolver.GetFirstChain()) {

            m_xIKSolver.Clear();
        }
        DisableIKSolver();

        if (m_xOwnerActor.IsCarryingBody()) return;


        else {

            if (m_xOwnerActor.IsProned()) {

                SetIKSolverProned();
            }
            else {

                SetIKSolverDefault();
            }
        }
        UpdateIKChainsStatus(true);
        EnableIKSolver();
    }
}

// match: 0x0175A580
void Sniper2_Vertebrate_AnimationHandler::ShutdownIKSolver() {
    DisableIKSolver();
    m_xIKSolver.Shutdown();
}
// match: 0x0175A600
void Sniper2_Vertebrate_AnimationHandler::UpdateIKChainsStatus(bool bJustCreated)
{
    if (GetAnimation()) {

        int iFlags = m_pxAnimation->GetFlagsForAllAnimsLastFrame();

        bool bNotSupported = m_xOwnerActor.IsFalling() || m_xOwnerActor.IsProned() || m_xOwnerActor.IsMounted() || m_xOwnerActor.IsCarryingBody() || (iFlags & 0x40000000);
        if (bJustCreated) {

            Asura_Animation_IK_Chain *pxChain = m_xIKSolver.FindChain(0x034E30A7u);
            if (pxChain != NULL) {

                if (bNotSupported) {

                    pxChain->Disable(true);
                }
            }
            pxChain = m_xIKSolver.FindChain(0xAA675A72u);
            if (pxChain != NULL) {

                if (bNotSupported) {

                    pxChain->Disable(true);
                }
            }
        }
        else {

            m_xIKSolver.SetChainEnabled(0x034E30A7u, !bNotSupported);
            m_xIKSolver.SetChainEnabled(0xAA675A72u, !bNotSupported);
            bool bIsRootBoneMover = !m_xOwnerActor.IsBeingStealthKilled() && !m_xOwnerActor.IsStealthKillingVictim();
            Asura_Animation_IK_Chain *pxChain = m_xIKSolver.FindChain(0x034E30A7u);
            if (pxChain != NULL && pxChain->IsRootBoneMover() != bIsRootBoneMover) {

                pxChain->SetIsRootBoneMover(bIsRootBoneMover);
            }
            pxChain = m_xIKSolver.FindChain(0xAA675A72u);
            if (pxChain != NULL && pxChain->IsRootBoneMover() != bIsRootBoneMover) {

                pxChain->SetIsRootBoneMover(bIsRootBoneMover);
            }
        }

        if (!m_xOwnerActor.IsMounted() || m_xOwnerActor.IsMounting()) {

            bool bAllowIK = (iFlags & 0x20000000) && !m_xOwnerActor.IsMounting();

            if (bJustCreated) {

                Asura_Animation_IK_Chain *pxChain = m_xIKSolver.FindChain(0x034E08F5u);
                if (pxChain != NULL) {

                    if (!bAllowIK) {

                        pxChain->Disable(true);
                    }
                }
            }
            else {


                if (!m_xOwnerActor.IsStanceTransitioning() && !m_xOwnerActor.IsSwappingWeapon() && !m_xOwnerActor.IsMounting() && !m_xOwnerActor.IsWeaponHolstered()) {


                    Asura_AnimationController_Group *pxGroup = m_pxAnimation->GetControllerGroupFromHash(m_uStatesGroupHash);
                    if (pxGroup != NULL && pxGroup->GetBlendToPreviousController()) {


                        if (!m_xOwnerActor.IsInCover(false) || m_xOwnerActor.IsReturningToCover() || m_xOwnerActor.IsEnteringCover() || m_xOwnerActor.IsEmergingFromCover()) {

                            bAllowIK |= pxGroup->GetBlendToPreviousController()->GetBlendWeight() != 1.0f;
                        }
                    }
                    pxGroup = m_pxAnimation->GetControllerGroupFromHash(m_uTweenAACGHash);
                    if (pxGroup != NULL && pxGroup->GetBlendToPreviousController()) {

                        bAllowIK |= pxGroup->GetBlendToPreviousController()->GetBlendWeight() != 1.0f;
                    }
                    pxGroup = m_pxAnimation->GetControllerGroupFromHash(m_auSpeedAACGHash[0]);
                    if (pxGroup != NULL && pxGroup->GetBlendToPreviousController()) {

                        bAllowIK |= pxGroup->GetBlendToPreviousController()->GetBlendWeight() != 1.0f;
                    }
                    pxGroup = m_pxAnimation->GetControllerGroupFromHash(m_auSpeedAACGHash[1]);
                    if (pxGroup != NULL && pxGroup->GetBlendToPreviousController()) {

                        bAllowIK |= pxGroup->GetBlendToPreviousController()->GetBlendWeight() != 1.0f;
                    }
                }
                else {

                    bAllowIK = false;
                }

                m_xIKSolver.SetChainEnabled(0x034E08F5u, bAllowIK);
            }

            Asura_Animation_IK_Chain_MarkerPoint *pxIKChainMP = static_cast<Asura_Animation_IK_Chain_MarkerPoint *>(m_xIKSolver.FindChain(0x034E08F5u));
            Asura_PhysicalObject_AttachmentManager *pxAttachmentManager = m_xOwnerActor.GetAttachmentManager();
            Sniper2_InventoryWeapon_RangedWeapon *pxWeapon = m_xOwnerActor.GetCurrentWeapon();
            if (pxAttachmentManager != NULL && pxWeapon != NULL && pxIKChainMP != NULL) {

                Asura_AnimationAttachment *pxAttachAnim = pxAttachmentManager->GetAnimationAttachment(pxWeapon->GetAttachmentID());
                int iAttachID = pxAttachAnim != NULL ? pxAttachAnim->GetID() : -1;
                pxIKChainMP->SetAttachmentID(iAttachID);
            }
        }
        else {

            bNotSupported = m_xOwnerActor.IsDismounting();
            m_xIKSolver.SetChainEnabled(0x034E08F5u, !bNotSupported);
            m_xIKSolver.SetChainEnabled(0xAA6732C0u, !bNotSupported);
        }
    }
}
// match: 0x0175AE90
void Sniper2_Vertebrate_AnimationHandler::SetIKSolverDefault()
{
    unsigned int uTemplateHash = 0x53E0C50Cu;
    const Asura_Animation_IK_Template *pxIKTemplate = Asura_Animation_IK_Template_System::FindTemplate(uTemplateHash);
    if (pxIKTemplate != NULL) {

        pxIKTemplate->SetupIKSolver(&m_xIKSolver, m_pxAnimation);
    }

    Asura_Animation_IK_Chain_LOS *pxIKChainLOS = NULL;
    Asura_Animation_IK_Chain_MarkerPoint *pxIKChainMP = NULL;


    pxIKChainLOS = static_cast<Asura_Animation_IK_Chain_LOS *>(m_xIKSolver.FindChain(0x034E30A7u));
    if (pxIKChainLOS != NULL) {

        pxIKChainLOS->SetTestAgainstEverything(m_uOwnerGuid);
        pxIKChainLOS->SetCosMaxAngleOfSurfaceToConsider(0.65f);
        pxIKChainLOS->SetExclusionLists(1u, s_auExclusions, 0u, NULL);
    }


    pxIKChainLOS = static_cast<Asura_Animation_IK_Chain_LOS *>(m_xIKSolver.FindChain(0xAA675A72u));
    if (pxIKChainLOS != NULL) {

        pxIKChainLOS->SetTestAgainstEverything(m_uOwnerGuid);
        pxIKChainLOS->SetCosMaxAngleOfSurfaceToConsider(0.65f);
        pxIKChainLOS->SetExclusionLists(1u, s_auExclusions, 0u, NULL);
    }

    Asura_Animation *pxAnim = NULL;
    pxIKChainMP = static_cast<Asura_Animation_IK_Chain_MarkerPoint *>(m_xIKSolver.FindChain(0xAA6732C0u));
    if (m_xOwnerActor.IsMounted()) {

        Sniper2_ClientEntity_Turret *pxTurret = Sniper2_ClientEntity_Turret::FindEntity(m_xOwnerActor.GetOccupiedTurretGuid());
        pxAnim = pxTurret != NULL ? pxTurret->GetAnimation() : NULL;


        if (pxIKChainMP != NULL && pxAnim != NULL) {

            pxIKChainMP->SetAnim(pxAnim);
        }
    }
    else {

        pxAnim = m_pxAnimation;
        if (pxIKChainMP != NULL) {

            pxIKChainMP->Disable(true);
        }
    }

    pxIKChainMP = static_cast<Asura_Animation_IK_Chain_MarkerPoint *>(m_xIKSolver.FindChain(0x034E08F5u));
    if (pxIKChainMP != NULL && pxAnim != NULL) {

        pxIKChainMP->SetAnim(pxAnim);
    }

    m_xIKSolver.SetRootRootBoneMaxMovement(dvs_fRootBoneMaxMovement);
}
// match: 0x0175B380
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Sniper2_Vertebrate_AnimationHandler::SetIKSolverProned() {

    if (true) {

        return;
    }

    unsigned int uTemplateHash = 0x53B5CA5Au;
    const Asura_Animation_IK_Template *pxIKTemplate = Asura_Animation_IK_Template_System::FindTemplate(uTemplateHash);
    if (pxIKTemplate != NULL) {

        pxIKTemplate->SetupIKSolver(&m_xIKSolver, m_pxAnimation);
    }

    Asura_Animation_IK_Chain *pxIKChain = NULL;
    Asura_Animation_IK_Chain_LOS *pxIKChainLOS = NULL;


    pxIKChain = m_xIKSolver.FindChain(0x034E30A7u);
    if (pxIKChain != NULL) {


        pxIKChainLOS = static_cast<Asura_Animation_IK_Chain_LOS *>(pxIKChain);
        pxIKChainLOS->SetAxesFromRestPose(m_pxAnimation->GetSkin(0u)->BoneRestPose);
        pxIKChainLOS->SetLocalLOSDirection(-g_xDownVector);
        pxIKChainLOS->SetTestAgainstEverything(m_uOwnerGuid);
        pxIKChainLOS->SetLOSFunctor(new Sniper2_IK_LOSFunctor);
        pxIKChainLOS->SetCosMaxAngleOfSurfaceToConsider(0.65f);
    }



    pxIKChain = m_xIKSolver.FindChain(0xAA675A72u);
    if (pxIKChain != NULL) {

        pxIKChainLOS = static_cast<Asura_Animation_IK_Chain_LOS *>(pxIKChain);
        pxIKChainLOS->SetAxesFromRestPose(m_pxAnimation->GetSkin(0u)->BoneRestPose);
        pxIKChainLOS->SetLocalLOSDirection(-g_xDownVector);
        pxIKChainLOS->SetTestAgainstEverything(m_uOwnerGuid);
        pxIKChainLOS->SetLOSFunctor(new Sniper2_IK_LOSFunctor);
        pxIKChainLOS->SetCosMaxAngleOfSurfaceToConsider(0.65f);
    }


    pxIKChain = m_xIKSolver.FindChain(0xFF4C7890u);
    if (pxIKChain != NULL) {

        pxIKChainLOS = static_cast<Asura_Animation_IK_Chain_LOS *>(pxIKChain);
        pxIKChainLOS->SetLocalLOSDirection(g_xDownVector);
        pxIKChainLOS->SetTestAgainstEverything(m_uOwnerGuid);
        pxIKChainLOS->SetLOSFunctor(new Sniper2_IK_LOSFunctor);
        pxIKChainLOS->SetCosMaxAngleOfSurfaceToConsider(0.98f);
    }


    pxIKChain = m_xIKSolver.FindChain(0x9605FA3Bu);
    if (pxIKChain != NULL) {

        pxIKChainLOS = static_cast<Asura_Animation_IK_Chain_LOS *>(pxIKChain);
        pxIKChainLOS->SetLocalLOSDirection(g_xDownVector);
        pxIKChainLOS->SetTestAgainstEverything(m_uOwnerGuid);
        pxIKChainLOS->SetLOSFunctor(new Sniper2_IK_LOSFunctor);
        pxIKChainLOS->SetCosMaxAngleOfSurfaceToConsider(0.98f);
    }


}


// match: 0x0175B980
void Sniper2_Vertebrate_AnimationHandler::SetRagDollAsleep() const {
    Asura_Ragdoll_Wrapper *pxRagdollWrapper = Asura_Ragdoll_Wrapper::GetRagdollWrapper(m_iRagdollHandle);
    Asura_Physics_Ragdoll *pxRagdoll = NULL;
    if (pxRagdollWrapper != NULL) {

        pxRagdoll = pxRagdollWrapper->GetPhysicsRagdollPointer();
        if (pxRagdoll != NULL) {

            pxRagdoll->Sleep();
        }
    }
}

// match: 0x0175BA10
void Sniper2_Vertebrate_AnimationHandler::WakeUpRagDoll() const {
    Asura_Ragdoll_Wrapper *pxRagdollWrapper = Asura_Ragdoll_Wrapper::GetRagdollWrapper(m_iRagdollHandle);
    Asura_Physics_Ragdoll *pxRagdoll = NULL;
    if (pxRagdollWrapper != NULL) {

        pxRagdoll = pxRagdollWrapper->GetPhysicsRagdollPointer();
        if (pxRagdoll != NULL) {

            pxRagdoll->WakeUp();
        }
    }
}

// match: 0x0175BAA0
bool Sniper2_Vertebrate_AnimationHandler::IsRagDollAsleep() const {
    Asura_Ragdoll_Wrapper *pxRagdollWrapper = Asura_Ragdoll_Wrapper::GetRagdollWrapper(m_iRagdollHandle);
    Asura_Physics_Ragdoll *pxRagdoll = NULL;
    if (pxRagdollWrapper != NULL) {

        pxRagdoll = pxRagdollWrapper->GetPhysicsRagdollPointer();
        if (pxRagdoll != NULL) {

            return pxRagdoll->IsAsleep();
        }
    }
    return false;
}

// match: 0x0175BB30
Asura_AnimationController_Group *Sniper2_Vertebrate_AnimationHandler::GetIdleGroup() {
    int iIdleIndex = -1;
    if (m_eCurrentSpeedGroupSlow == SNIPER2_MOVESPEED_IDLE) {

        iIdleIndex = 0;

    } else if (m_eCurrentSpeedGroupFast == SNIPER2_MOVESPEED_IDLE) {

        iIdleIndex = 1;
    }

    if (iIdleIndex >= 0) {

        return m_pxAnimation->GetControllerGroupFromHash(m_auSpeedAACGHash[iIdleIndex]);

    } else {

        return NULL;
    }
}

// match: 0x0175BBE0
bool Sniper2_Vertebrate_AnimationHandler::Sniper2_IK_LOSFunctor::ShouldIgnore(const unsigned int uGuid, const Asura_Entity_Renderable &xEntity) const {
    return uGuid == xEntity.GetGuid();
}

// match: 0x0175BC50
bool Sniper2_Vertebrate_AnimationHandler::Sniper2_IK_LOSFunctor::TestRay(Asura_Entity_Renderable &xEntity, const Asura_LOS_InputData &xInputData) {
    ASURA_ASSERT(m_pxOutData, "Output data not set");
    if (m_pxOutData != NULL) {

        bool bDoTest = true;








        if (bDoTest) {

            const Sniper2_ClientEntity_Actor *pxActor = Sniper2_ClientEntity_Actor::FindEntity(xEntity.GetGuid());
            if (pxActor != NULL) {

                bDoTest = pxActor->IsDead();
            }
        }

        if (bDoTest) {

            return xEntity.LOSTest(&xInputData, m_pxOutData);
        }
    }
    return false;
}








// match: 0x0175BDA0
void Sniper2_Vertebrate_AnimationHandler::EnableFacialAnimation() {
    if (m_pxFacialAnimationHandler == NULL) {

        const unsigned int uFaceHash = m_xOwnerActor.GetFaceHash();
        if (uFaceHash != 0u) {


            m_pxFacialAnimationHandler = new Asura_FacialAnimation_AnimationHandler_PhysicalObject(m_uOwnerGuid, uFaceHash, "FacialAnimation", 0x80, 0u);
            m_pxFacialAnimationHandler->SetActive(true);
            m_pxFacialAnimationHandler->SetLODDistance(Asura_Maths::DegToRad(53.0f) * 10.0f);
            Asura_FacialAnimation_System::AddAnimationHandler(m_uOwnerGuid, m_pxFacialAnimationHandler);
        }
    }
}










// match: 0x0175BFE0
void Sniper2_Vertebrate_AnimationHandler::DisableFacialAnimation() {
    if (m_pxFacialAnimationHandler != NULL) {

        Asura_FacialAnimation_System::RemoveAnimationHandler(m_uOwnerGuid);
        delete m_pxFacialAnimationHandler;

        m_pxFacialAnimationHandler = NULL;
    }
}





// match: 0x0175C0C0
Sniper2_AimingState Sniper2_Vertebrate_AnimationHandler::GetNewAimingState() const
{
    Sniper2_AimingState eAimingState = SNIPER2_AIM_LOW;






    if (m_xOwnerActor.IsAIActor()) {


        if (m_xOwnerActor.IsInitiallyAlerted()) {

            eAimingState = SNIPER2_AIM_LOW;
        }
        else {

            switch (m_xOwnerActor.GetCurrentAlertState()) {
                case SNIPER2_ALERT_STATE_PASSIVE:
                case SNIPER2_ALERT_STATE_SUSPICIOUS:
                {

                    if (!m_xOwnerActor.IsMounted()) {

                        eAimingState = SNIPER2_AIM_NEUTRAL;
                    }
                    break;
                }
                case SNIPER2_ALERT_STATE_ALERT:
                {

                    eAimingState = m_xOwnerActor.IsAiming() ? SNIPER2_AIM_WEAPON : SNIPER2_AIM_LOW;
                    break;
                }
                case SNIPER2_ALERT_STATE_AGGRESSIVE:
                {


                    if (m_xOwnerActor.IsAiming() || m_xOwnerActor.GetMovementSpeed() == SNIPER2_MOVESPEED_IDLE) {

                        eAimingState = SNIPER2_AIM_WEAPON;
                    }
                    else {

                        eAimingState = SNIPER2_AIM_LOW;
                    }
                    break;
                }
                default:
                {
                    break;
                }
            }
        }


        if (AreAnyFlinchPlaying() && !m_xOwnerActor.IsMounted()) {

            eAimingState = SNIPER2_AIM_NEUTRAL;
        }




        if (m_xOwnerActor.IsIncapacitated()) {

            eAimingState = SNIPER2_AIM_NEUTRAL;
        }
    }
    else {

        if (m_xOwnerActor.IsAiming()) {

            eAimingState = SNIPER2_AIM_WEAPON;
        }


        if (m_xOwnerActor.IsIncapacitated() && m_xOwnerActor.IsWeaponHolstered()) {

            eAimingState = SNIPER2_AIM_NEUTRAL;
        }
    }

    return eAimingState;
}
// match: 0x0175C3D0
Sniper2_MovementState Sniper2_Vertebrate_AnimationHandler::GetNewMovementState() const
{
    Sniper2_ActorStance eStance = m_xOwnerActor.GetStance(true);

    Sniper2_MovementState eMovementState = SNIPER2_MOVESTATE_NORMAL;


    if (eStance == SNIPER2_INCAPACITATED) {

        eMovementState = SNIPER2_MOVESTATE_INCAPACITATED;
    }
    else if (m_xOwnerActor.IsCarryingBody()) {

        eMovementState = SNIPER2_MOVESTATE_CARRY_BODY;
    }
    else if (m_xOwnerActor.IsBeingCarried()) {

        eMovementState = SNIPER2_MOVESTATE_BEING_CARRIED;
    }
    else
    if (m_xOwnerActor.IsInCover(false) && !m_xOwnerActor.IsEmergedFromCover() && !m_xOwnerActor.IsBeginningEnterCover() && !m_xOwnerActor.IsFinishingExitCover()) {

        if (m_xOwnerActor.IsFacingRightInCover()) {

            eMovementState = SNIPER2_MOVESTATE_COVER_RIGHT;
        }
        else if (m_xOwnerActor.IsFacingLeftInCover()) {

            eMovementState = SNIPER2_MOVESTATE_COVER_LEFT;
        }
        else {

            eMovementState = SNIPER2_MOVESTATE_COVER_MID;
        }
    }
    else if (m_xOwnerActor.IsEmergedFromCover() || eStance == SNIPER2_CROUCH) {

        eMovementState = SNIPER2_MOVESTATE_CROUCH;


        if (m_xOwnerActor.GetMovementSpeed() == SNIPER2_MOVESPEED_IDLE && (m_xOwnerActor.IsAimingOverLedge() || (!m_xOwnerActor.IsEmergedFromCover() && m_xOwnerActor.GetGroundType() == Sniper2_Actor_PhysicsObjectHandler::GT_ON_STAIRS))) {

            eMovementState = SNIPER2_MOVESTATE_CROUCH_HIGH;
        }

    }
    else if (eStance == SNIPER2_PRONE) {

        eMovementState = SNIPER2_MOVESTATE_PRONE;
    }
    else

    if (m_xOwnerActor.IsAIActor() && !m_xOwnerActor.IsMounted() && m_xOwnerActor.GetCurrentAlertState() == SNIPER2_ALERT_STATE_PASSIVE && (m_xOwnerActor.GetMovementSpeed() == SNIPER2_MOVESPEED_SLOW || m_xOwnerActor.GetMovementSpeed() == SNIPER2_MOVESPEED_IDLE)) {

        eMovementState = SNIPER2_MOVESTATE_PATROL;
    }

    return eMovementState;
}








// match: 0x0175C740
bool Sniper2_Vertebrate_AnimationHandler::StartTransitionMove(const Asura_Blueprint *pxMovesBP, const Sniper2_Actor_AnimStateData *pxTestData, float fTargetAngle, Sniper2_MovementSpeed eTargetSpeed, bool bIsCurrentState)
{
    if (pxMovesBP == NULL || pxTestData == NULL) {

        return false;
    }





    unsigned int uMoveParamHash = 0u;
    unsigned int uForcedRegion = 0u;
    unsigned int uAnimIndex = 0u;

    unsigned int uCurrentSpeedIndex = m_fSpeedParametric >= 0.5f ? 1u : 0u;







    if (pxTestData->GetNumBlendRegions() > 0u) {

        unsigned int uNumInRegions = 0u;
        int iCurrentRegionIndex = -1;
        int iLastRegionIndex = -1;
        int aiInRegion[2];
        int aiInRegionACWAnimIndex[2];
        float afInRegionParametric[2];
        bool bInTweenRegion[2];

        for (unsigned int uRegionIndexItr = 0u; uRegionIndexItr < 2u; uRegionIndexItr++) {

            aiInRegion[uRegionIndexItr] = -1;
            aiInRegionACWAnimIndex[uRegionIndexItr] = -1;
            afInRegionParametric[uRegionIndexItr] = 0.0f;
            bInTweenRegion[uRegionIndexItr] = false;
        }

        for (unsigned int uRegionItr = 0u; uRegionItr < pxTestData->GetNumBlendRegions() && uNumInRegions < 2u; uRegionItr++) {

            const Sniper2_Actor_AnimStateData_Directional_Region *pxRegion = pxTestData->GetBlendRegion(uRegionItr);


            if (pxRegion != NULL && pxRegion->GetNumAnims() > 1u && Sniper2_Maths::IsAngleInRange(fTargetAngle, pxRegion->GetAngle(0u), pxRegion->GetAngle(pxRegion->GetNumAnims() - 1u), NULL)) {



                bInTweenRegion[uNumInRegions] = Sniper2_Maths::IsAngleInRange(fTargetAngle, pxRegion->GetTweenAngleACW(), pxRegion->GetTweenAngleCW(), NULL);
                if (m_auCurrentAnimBlendRegion[uCurrentSpeedIndex] == uRegionItr) {

                    iCurrentRegionIndex = uNumInRegions;
                }
                if (m_auLastAnimBlendRegion[uCurrentSpeedIndex] == uRegionItr) {

                    iLastRegionIndex = uNumInRegions;
                }
                aiInRegion[uNumInRegions] = uRegionItr;
                for (unsigned int uAnimItr = 1u; uAnimItr < pxRegion->GetNumAnims(); uAnimItr++) {

                    float fParametric;

                    if (Sniper2_Maths::IsAngleInRange(fTargetAngle, pxRegion->GetAngle(uAnimItr - 1u), pxRegion->GetAngle(uAnimItr), &fParametric)) {

                        aiInRegionACWAnimIndex[uNumInRegions] = uAnimItr - 1u;
                        afInRegionParametric[uNumInRegions] = fParametric;
                    }
                }
                uNumInRegions++;
            }
        }


        ASURA_ASSERT((!bInTweenRegion[0] || !bInTweenRegion[1]), "Can't be in two tween regions at one, error in movement template blueprint");


        ASURA_ASSERTF((uNumInRegions == 1) || (uNumInRegions == 2), "Blended Anim Movement Blueprint not set up correctly for entity %d we have %d valid regions at angle %.0f", m_uOwnerGuid, uNumInRegions, Asura_Maths::RadToDeg(fTargetAngle));
        unsigned int uNextRegionIndex = bInTweenRegion[1] ? 1u : 0u;
        if (bIsCurrentState) {


            if (!bInTweenRegion[0] && !bInTweenRegion[1] && iCurrentRegionIndex >= 0) {

                uNextRegionIndex = iCurrentRegionIndex;
            }
        }

        uForcedRegion = aiInRegion[uNextRegionIndex];

        uAnimIndex = aiInRegionACWAnimIndex[uNextRegionIndex];

        if (!bIsCurrentState || uForcedRegion != m_auCurrentAnimBlendRegion[uCurrentSpeedIndex]) {

            char acIndexBuffer[3];



            uMoveParamHash = Asura_ConcatenateHashID(0x00316660u, Sniper2_Actor_AnimStateData::GetStateText(eTargetSpeed));
            uMoveParamHash = Asura_ConcatenateHashID(uMoveParamHash, szTRANSITION_MOVE_REGION_EXTENSION);

            Asura_PrintfToBfr(acIndexBuffer, "%02d", sizeof(acIndexBuffer), true, uForcedRegion + 1u);
            uMoveParamHash = Asura_ConcatenateHashID(uMoveParamHash, acIndexBuffer);
            uMoveParamHash = Asura_ConcatenateHashID(uMoveParamHash, szTRANSITION_MOVE_ANIM_EXTENSION);
            Asura_PrintfToBfr(acIndexBuffer, "%02d", sizeof(acIndexBuffer), true, uAnimIndex + 1u);
            uMoveParamHash = Asura_ConcatenateHashID(uMoveParamHash, acIndexBuffer);
        }
    }
    else {




        if (!bIsCurrentState) {


            uMoveParamHash = Asura_ConcatenateHashID(0x00316660u, Sniper2_Actor_AnimStateData::GetStateText(eTargetSpeed));
        }
    }

    if (uMoveParamHash != 0u) {

        unsigned int uMoveAnimHash = 0u;
        if (GetNewMovementState() == SNIPER2_MOVESTATE_CROUCH_HIGH) {

            unsigned int uHighHash = uMoveParamHash;
            uHighHash = Asura_ConcatenateHashID(uMoveParamHash, szHIGH);
            uMoveAnimHash = pxMovesBP->GetParameterAsHash(uHighHash, 0u);
        }

        if (uMoveAnimHash == 0u) {

            uMoveAnimHash = pxMovesBP->GetParameterAsHash(uMoveParamHash, 0u);
        }

        if (uMoveAnimHash != 0u) {





            Asura_Message *pxMessage = Asura_Network::CreateMessage(186, sizeof(Sniper2_Msg_Move_MovementStateTransition_Start), 0, NULL);
            if (pxMessage != NULL) {


                Sniper2_Msg_Move_MovementStateTransition_Start *pxData = static_cast<Sniper2_Msg_Move_MovementStateTransition_Start *>(pxMessage->GetData());
                pxData->ClearFlags();
                pxData->SetMoveID(Sniper2_Move_MovementStateTransition::GetStaticHash());
                pxData->SetAnimHash(uMoveAnimHash);
                pxData->SetTargetMovementHeading(fTargetAngle);
                pxData->SetTargetMovementSpeed(eTargetSpeed);
                pxData->SetHoldAnimAimingState(GetNewAimingState());
                pxData->SetHoldAnimMovementState(GetNewMovementState());
                pxData->SetHoldAnimRegion(uForcedRegion);
                pxData->SetHoldAnimIndex(uAnimIndex);

                pxMessage->SetToGuid(m_xOwnerActor.GetGuid());
                pxMessage->SetFromGuid(m_xOwnerActor.GetGuid());
                m_xOwnerActor.HandleMessage(pxMessage);

                Asura_Network::DestroyMessage(pxMessage);
            }

            SetMoveForcedRegion(uForcedRegion);

            return true;
        }
    }

    return false;
}


// match: 0x0175D3D0
void Sniper2_Vertebrate_AnimationHandler::UpdateCanPlaySoundsFlags() {
    for (unsigned int u = 0u; u < 2u; ++u) {

        for (unsigned int v = 0u; v < 2u; ++v) {


            Asura_AnimationController_Animation *pxAACA = m_pxAnimation->GetControllerAnimationFromHash(m_aauAACAHash[u][v]);
            if (pxAACA != NULL) {

                pxAACA->SetCanPlaySounds(m_aauAACAHash[u][v] == m_uFootstepsAACAHash);
            }
        }
    }
}

// match: 0x0175D520
void Sniper2_Vertebrate_AnimationHandler::PlayVehiclePassengerFlinch(unsigned int uTorsoFlinchAnimHash, unsigned int uHeadFlinchAnimHashID) {
    Asura_AnimationBlend *pxTorsoAnimBlend = new Asura_AnimationBlend(1.0f);
    Asura_AnimationBlend *pxHeadAnimBlend = new Asura_AnimationBlend(1.0f);

    Asura_AnimationController_Animation *pxTorsoAnim = m_pxAnimation->CreateControllerAnimation(0x80007u, 0u, uTorsoFlinchAnimHash, pxTorsoAnimBlend, NULL);
    if (pxTorsoAnim != NULL) {

        pxTorsoAnim->Play();
    }

    Asura_AnimationController_Animation *pxHeadAnim = m_pxAnimation->CreateControllerAnimation(0x80007u, 0u, uHeadFlinchAnimHashID, pxHeadAnimBlend, NULL);
    if (pxHeadAnim != NULL) {

        pxHeadAnim->Play();
    }
}











// match: 0x0175D6B0
Sniper2_AnimState_Controller::Sniper2_AnimState_Controller() : m_uPriority(0u), m_pxBlendToPreviousController(NULL), m_pxBlendToNextController(NULL), m_uBaseFlags(0u), m_uSubclassFlags(0u)
{
}

// match: 0x0175D7B0
Sniper2_AnimState_Controller::~Sniper2_AnimState_Controller() {


    Sniper2_AnimState_Blend *pxBlend = m_pxBlendToNextController;
    while (pxBlend != NULL) {

        Sniper2_AnimState_Controller *pxNextController = pxBlend->m_pxNextController;
        delete pxBlend;
        pxBlend = NULL;
        if (pxNextController != NULL) {

            pxBlend = pxNextController->m_pxBlendToNextController;
            pxNextController->m_pxBlendToNextController = NULL;
            delete pxNextController;
        }
    }
}



// match: 0x0175D9B0
bool Sniper2_AnimState_Controller::Pack(Asura_BitPacker &xBitPacker) const {
    Sniper2_Compression::PackUIntBits(xBitPacker, m_uBaseFlags, 4u);
    Sniper2_Compression::PackUIntBits(xBitPacker, m_uSubclassFlags, GetSubclassFlagBits());
    Sniper2_Compression::PackAnimControllerPriority(xBitPacker, m_uPriority);

    return !xBitPacker.HasOverflowed();
}

// match: 0x0175DA80
void Sniper2_AnimState_Controller::Unpack(Asura_BitUnpacker &xBitUnpacker) {
    Sniper2_Compression::UnpackUIntBits(xBitUnpacker, m_uBaseFlags, 4u);
    Sniper2_Compression::UnpackUIntBits(xBitUnpacker, m_uSubclassFlags, GetSubclassFlagBits());
    Sniper2_Compression::UnpackAnimControllerPriority(xBitUnpacker, m_uPriority);
}

// match: 0x0175DB30
void Sniper2_AnimState_Controller::StoreController(const Asura_AnimationController *pxController) {
    m_uPriority = pxController->GetPriority();
    unsigned int uFlags = pxController->GetControllerFlags();
    m_uBaseFlags = uFlags & 0xF;
    m_uSubclassFlags = uFlags >> 16;
}

// match: 0x0175DBC0
unsigned int Sniper2_AnimState_Controller::GetControllerFlags() const {
    unsigned int uFlags = m_uSubclassFlags << 16;
    uFlags |= m_uBaseFlags;
    uFlags |= 4u;

    return uFlags;
}








// match: 0x0175DC30
Sniper2_AnimState_ControllerAnimation::Sniper2_AnimState_ControllerAnimation() : m_uAnimHash(0u), m_fDuration(1.0f), m_fParametricStartTime(0.0f), m_fParametricEndTime(1.0f), m_fParametricTimer(0.0f), m_bPlaying(false), m_bPaused(false), m_bFinished(false)
{
}

// match: 0x0175DE60
void Sniper2_AnimState_ControllerAnimation::StoreAnimation(const Asura_AnimationController_Animation *pxControllerAnim) {
    m_uAnimHash = pxControllerAnim->GetAnimationHash();

    m_fDuration = pxControllerAnim->GetDuration();

    m_fParametricStartTime = pxControllerAnim->GetParametricStartTime();
    m_fParametricEndTime = pxControllerAnim->GetParametricEndTime();
    m_fParametricTimer = pxControllerAnim->GetParametricTimer();

    m_bPlaying = pxControllerAnim->IsPlaying();
    m_bPaused = pxControllerAnim->IsPaused();
    m_bFinished = pxControllerAnim->IsFinished();

    StoreController(pxControllerAnim);
}



// match: 0x0175DFA0
void Sniper2_AnimState_ControllerAnimation::CreateAnimation(Asura_Animation *pxParentAnim, Asura_AnimationBlend *pxBlendToPrevious, Asura_AnimationController_Group *pxParentGroup) const {

    if (m_uAnimHash == 0u) {

        delete pxBlendToPrevious;

    } else {

        unsigned int uFlags = GetControllerFlags();


        Asura_AnimationController_Animation *pxAnimController = pxParentAnim->CreateControllerAnimation(m_uAnimHash, uFlags, m_uPriority, m_uAnimHash, pxBlendToPrevious, pxParentGroup);

        if (pxAnimController != NULL) {


            if (m_fDuration > 0.0f) {

                pxAnimController->SetDuration(m_fDuration);
            }
            pxAnimController->SetParametricStartTime(m_fParametricStartTime);
            pxAnimController->SetParametricEndTime(m_fParametricEndTime);
            pxAnimController->SetParametricTimer(m_fParametricTimer, true);
            if (m_bPlaying) {

                pxAnimController->Play();

            } else if (m_bPaused) {

                pxAnimController->Pause();

            } else if (m_bFinished) {

                pxAnimController->Stop();
            }
        }
    }
}

// match: 0x0175E170
bool Sniper2_AnimState_ControllerAnimation::Pack(Asura_BitPacker &xBitPacker) const {
    bool bSuccess = PARENT::Pack(xBitPacker);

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

    return bSuccess && !xBitPacker.HasOverflowed();
}

// match: 0x0175E2F0
void Sniper2_AnimState_ControllerAnimation::Unpack(Asura_BitUnpacker &xBitUnpacker) {
    PARENT::Unpack(xBitUnpacker);

    Sniper2_Compression::UnpackHashID(xBitUnpacker, m_uAnimHash);

    Sniper2_Compression::UnpackAnimDuration(xBitUnpacker, m_fDuration);

    Sniper2_Compression::UnpackParametricFloat(xBitUnpacker, m_fParametricStartTime);
    Sniper2_Compression::UnpackParametricFloat(xBitUnpacker, m_fParametricEndTime);
    Sniper2_Compression::UnpackParametricFloat(xBitUnpacker, m_fParametricTimer);

    Sniper2_Compression::UnpackBool(xBitUnpacker, m_bPlaying);
    Sniper2_Compression::UnpackBool(xBitUnpacker, m_bPaused);
    Sniper2_Compression::UnpackBool(xBitUnpacker, m_bFinished);
}


// match: 0x0175E410
Sniper2_AnimState_ControllerGroup::Sniper2_AnimState_ControllerGroup() : m_uNumChildControllers(0u), m_pxFirstChildController(NULL)
{
}

// match: 0x0175E580
Sniper2_AnimState_ControllerGroup::~Sniper2_AnimState_ControllerGroup() {
    delete m_pxFirstChildController;
}


// match: 0x0175E640
void Sniper2_AnimState_ControllerGroup::StoreGroup(const Asura_AnimationController_Group *pxControllerGroup, const Asura_Animation *pxParentAnim) {
    m_uNumChildControllers = pxControllerGroup->GetNumChildControllers();
    const Asura_AnimationBlend *pxBlend = NULL;
    const Asura_AnimationController *pxNextController = pxControllerGroup->GetFirstChildController();
    Sniper2_AnimState_Controller *pxPreviousControllerState = NULL;
    for (unsigned int u = 0u; u < m_uNumChildControllers; ++u) {

        Sniper2_AnimState_Blend *pxNewBlendState = NULL;
        if (pxBlend != NULL) {

            pxNewBlendState = new Sniper2_AnimState_Blend;
            pxNewBlendState->StoreBlend(pxBlend);
            pxNewBlendState->m_pxPreviousController = pxPreviousControllerState;
            pxPreviousControllerState->SetBlendToNextController(pxNewBlendState);
        }

        if (pxNextController != NULL) {

            Sniper2_AnimState_Controller *pxNewControllerState = NULL;


            bool bIsGroup = pxParentAnim->GetControllerGroupFromHash(pxNextController->GetControllerHash()) != NULL;

            if (bIsGroup) {

                Sniper2_AnimState_ControllerGroup *pxGroup = new Sniper2_AnimState_ControllerGroup;

                pxGroup->StoreGroup(static_cast<const Asura_AnimationController_Group *>(pxNextController), pxParentAnim);
                pxNewControllerState = pxGroup;

            } else {

                Sniper2_AnimState_ControllerAnimation *pxAnim = new Sniper2_AnimState_ControllerAnimation;
                pxAnim->StoreAnimation(static_cast<const Asura_AnimationController_Animation *>(pxNextController));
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
            pxNextController = pxBlend != NULL ? pxBlend->GetNextController() : NULL;
            pxPreviousControllerState = pxNewControllerState;
        }
    }

    StoreController(pxControllerGroup);
}




// match: 0x0175E9F0
void Sniper2_AnimState_ControllerGroup::CreateGroup(Asura_Animation *pxParentAnim, Asura_AnimationBlend *pxBlendToPrevious, Asura_AnimationController_Group *pxParentGroup, Asura_AnimationController_Group *pxExistingGroup) const {
    Asura_AnimationController_Group *pxNewAnimGroup = pxExistingGroup;
    if (pxNewAnimGroup == NULL) {

        unsigned int uFlags = GetControllerFlags();


        pxNewAnimGroup = pxParentAnim->CreateControllerGroup(0u, uFlags, m_uPriority, pxBlendToPrevious, pxParentGroup);
    }

    const Sniper2_AnimState_Controller *pxCurrentController = m_pxFirstChildController;
    for (unsigned int u = 0u; u < m_uNumChildControllers && pxCurrentController != NULL; ++u) {


        Asura_AnimationBlend *pxAnimBlend = NULL;
        const Sniper2_AnimState_Blend *pxBlend = pxCurrentController->GetBlendToPreviousController();
        if (pxBlend != NULL) {

            pxAnimBlend = pxBlend->CreateBlend();
        }

        if (pxCurrentController->IsGroup()) {


            static_cast<const Sniper2_AnimState_ControllerGroup *>(pxCurrentController)->CreateGroup(pxParentAnim, pxAnimBlend, pxNewAnimGroup, NULL);

        } else {


            static_cast<const Sniper2_AnimState_ControllerAnimation *>(pxCurrentController)->CreateAnimation(pxParentAnim, pxAnimBlend, pxNewAnimGroup);
        }

        if (pxCurrentController->GetBlendToNextController()) {

            pxCurrentController = pxCurrentController->GetBlendToNextController()->m_pxNextController;

        } else {

            pxCurrentController = NULL;
        }
    }
}



// match: 0x0175EC00
bool Sniper2_AnimState_ControllerGroup::Pack(Asura_BitPacker &xBitPacker) const {
    bool bSuccess = PARENT::Pack(xBitPacker);

    Sniper2_Compression::PackUIntBits(xBitPacker, m_uNumChildControllers, 4u);

    const Sniper2_AnimState_Blend *pxBlend = NULL;
    const Sniper2_AnimState_Controller *pxNextController = m_pxFirstChildController;
    for (unsigned int u = 0u; u < m_uNumChildControllers && bSuccess; ++u) {

        if (pxBlend != NULL) {

            pxBlend->Pack(xBitPacker);
        }

        if (pxNextController != NULL) {

            Sniper2_Compression::PackBool(xBitPacker, pxNextController->IsGroup());

            bSuccess &= pxNextController->Pack(xBitPacker);

            pxBlend = pxNextController->GetBlendToNextController();
            pxNextController = pxBlend != NULL ? pxBlend->m_pxNextController : NULL;
        }
    }

    return bSuccess && !xBitPacker.HasOverflowed();
}

// match: 0x0175EDD0
void Sniper2_AnimState_ControllerGroup::Unpack(Asura_BitUnpacker &xBitUnpacker) {
    PARENT::Unpack(xBitUnpacker);

    Sniper2_Compression::UnpackUIntBits(xBitUnpacker, m_uNumChildControllers, 4u);

    Sniper2_AnimState_Controller *pxPreviousController = NULL;
    for (unsigned int u = 0u; u < m_uNumChildControllers; ++u) {


        Sniper2_AnimState_Blend *pxChildBlend = NULL;
        if (u != 0u) {

            pxChildBlend = new Sniper2_AnimState_Blend;
            pxChildBlend->Unpack(xBitUnpacker);
            pxChildBlend->m_pxPreviousController = pxPreviousController;
            if (pxPreviousController != NULL) {

                pxPreviousController->SetBlendToNextController(pxChildBlend);
            }
        }

        bool bIsGroup;
        Sniper2_Compression::UnpackBool(xBitUnpacker, bIsGroup);

        Sniper2_AnimState_Controller *pxNewController;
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

        pxPreviousController = pxNewController; }

}




// match: 0x0175F0A0
Sniper2_AnimState_Blend::Sniper2_AnimState_Blend() : m_fWeight(0.0f), m_bSyncToNext(false), m_bDeltasUseBlends(false), m_bSlerpVelocity(false)
{
}

// match: 0x0175F110
void Sniper2_AnimState_Blend::StoreBlend(const Asura_AnimationBlend *pxBlend) {




    m_fWeight = pxBlend->GetBlendWeight();
    m_bSyncToNext = pxBlend->GetSyncToNext();
    m_bDeltasUseBlends = pxBlend->GetDeltasUseBlends();
    m_bSlerpVelocity = pxBlend->GetSlerpVelocity();
}

// match: 0x0175F1E0
Asura_AnimationBlend *Sniper2_AnimState_Blend::CreateBlend() const {
    Asura_AnimationBlend *pxNewAnimBlend = new Asura_AnimationBlend(m_fWeight, m_bSyncToNext);
    pxNewAnimBlend->SetDeltasUseBlends(m_bDeltasUseBlends);
    pxNewAnimBlend->SetSlerpVelocity(m_bSlerpVelocity);

    return pxNewAnimBlend;
}

// match: 0x0175F2D0
void Sniper2_AnimState_Blend::Pack(Asura_BitPacker &xBitPacker) const {
    Sniper2_Compression::PackParametricFloat(xBitPacker, m_fWeight);
    Sniper2_Compression::PackBool(xBitPacker, m_bSyncToNext);
    Sniper2_Compression::PackBool(xBitPacker, m_bDeltasUseBlends);
    Sniper2_Compression::PackBool(xBitPacker, m_bSlerpVelocity);
}

// match: 0x0175F380
void Sniper2_AnimState_Blend::Unpack(Asura_BitUnpacker &xBitUnpacker) {
    Sniper2_Compression::UnpackParametricFloat(xBitUnpacker, m_fWeight);
    Sniper2_Compression::UnpackBool(xBitUnpacker, m_bSyncToNext);
    Sniper2_Compression::UnpackBool(xBitUnpacker, m_bDeltasUseBlends);
    Sniper2_Compression::UnpackBool(xBitUnpacker, m_bSlerpVelocity);
}






// match: 0x0175F430
Sniper2_Vertebrate_AnimationStatus::Sniper2_Vertebrate_AnimationStatus() : m_pxRootControllerStatus(NULL), m_eMovementState(SNIPER2_MOVESTATE_BEGIN), m_eAimingState(SNIPER2_AIMINGSTATE_BEGIN), m_eCurrentSpeedGroupSlow(SNIPER2_MOVESPEED_BEGIN), m_eCurrentSpeedGroupFast(SNIPER2_MOVESPEED_BEGIN), m_fCurrentBlendSpeed(0.0f)
{
    m_auCurrentAnimBlendRegion[0] = 0xFFFFFFFFu;
    m_auCurrentAnimBlendRegion[1] = 0xFFFFFFFFu;
    m_auCurrentACWAnimIndex[0] = 0xFFFFFFFFu;
    m_auCurrentACWAnimIndex[1] = 0xFFFFFFFFu;
}

// match: 0x0175F4F0
Sniper2_Vertebrate_AnimationStatus::~Sniper2_Vertebrate_AnimationStatus() {
    delete m_pxRootControllerStatus;
}

// match: 0x0175F5A0
void Sniper2_Vertebrate_AnimationStatus::StoreStatus(const Sniper2_Vertebrate_AnimationHandler *pxHandler) {
    if (pxHandler == NULL) return;


    delete m_pxRootControllerStatus;
    m_pxRootControllerStatus = NULL;



    m_eMovementState = pxHandler->GetCurrentMovementState();
    m_eAimingState = pxHandler->GetCurrentAimingState();
    m_eCurrentSpeedGroupSlow = pxHandler->GetCurrentSpeedGroupSlow();
    m_eCurrentSpeedGroupFast = pxHandler->GetCurrentSpeedGroupFast();
    m_fCurrentBlendSpeed = pxHandler->GetCurrentBlendSpeed();
    pxHandler->GetCurrentAnimBlendRegions(m_auCurrentAnimBlendRegion);
    pxHandler->GetCurrentACWAnimIndices(m_auCurrentACWAnimIndex);

    const Asura_Animation *pxAnimation = pxHandler->GetAnimation();
    if (pxAnimation != NULL) {

        m_pxRootControllerStatus = new Sniper2_AnimState_ControllerGroup;
        m_pxRootControllerStatus->StoreGroup(&pxAnimation->GetRootControllerGroup(), pxAnimation);
    }
}

// match: 0x0175F900
void Sniper2_Vertebrate_AnimationStatus::RecreateStatus(Sniper2_Vertebrate_AnimationHandler *pxHandler) const {
    if (pxHandler == NULL) return;

    Asura_Animation *pxAnimation = pxHandler->GetAnimation();
    if (pxAnimation == NULL) return;

    pxHandler->SetCurrentMovementState(m_eMovementState);
    pxHandler->SetCurrentAimingState(m_eAimingState);
    pxHandler->SetCurrentSpeedGroupSlow(m_eCurrentSpeedGroupSlow);
    pxHandler->SetCurrentSpeedGroupFast(m_eCurrentSpeedGroupFast);
    pxHandler->SetCurrentBlendSpeed(m_fCurrentBlendSpeed);
    pxHandler->SetCurrentAnimBlendRegions(m_auCurrentAnimBlendRegion);
    pxHandler->SetCurrentACWAnimIndices(m_auCurrentACWAnimIndex);

    pxAnimation->GetRootControllerGroup().DestroyAllChildControllers();
    if (m_pxRootControllerStatus != NULL) {

        m_pxRootControllerStatus->CreateGroup(pxAnimation, NULL, NULL, &pxAnimation->GetRootControllerGroup());
    }

    pxHandler->RegisterRecreatedState();
}







// match: 0x0175FCE0
bool Sniper2_Vertebrate_AnimationStatus::Pack(Asura_BitPacker &xBitPacker) const {
    Sniper2_Compression::PackUIntBits(xBitPacker, m_eMovementState, 4u);
    Sniper2_Compression::PackUIntBits(xBitPacker, m_eAimingState, 3u);
    Sniper2_Compression::PackUIntBits(xBitPacker, m_eCurrentSpeedGroupSlow, 3u);
    Sniper2_Compression::PackUIntBits(xBitPacker, m_eCurrentSpeedGroupFast, 3u);

    Sniper2_Compression::PackParametricFloat(xBitPacker, m_fCurrentBlendSpeed);

    unsigned int uBlendRegion = m_auCurrentAnimBlendRegion[0];
    if (uBlendRegion == 0xFFFFFFFFu) {

        uBlendRegion = 4u;
    }
    Sniper2_Compression::PackUIntBits(xBitPacker, uBlendRegion, 3u);
    uBlendRegion = m_auCurrentAnimBlendRegion[1];
    if (uBlendRegion == 0xFFFFFFFFu) {

        uBlendRegion = 4u;
    }
    Sniper2_Compression::PackUIntBits(xBitPacker, uBlendRegion, 3u);

    unsigned int uAnimIndex = m_auCurrentACWAnimIndex[0];
    if (uAnimIndex == 0xFFFFFFFFu) {

        uAnimIndex = 5u;
    }
    Sniper2_Compression::PackUIntBits(xBitPacker, uAnimIndex, 3u);
    uAnimIndex = m_auCurrentACWAnimIndex[1];
    if (uAnimIndex == 0xFFFFFFFFu) {

        uAnimIndex = 5u;
    }
    Sniper2_Compression::PackUIntBits(xBitPacker, uAnimIndex, 3u);

    bool bHasRootGroup = m_pxRootControllerStatus != NULL;
    Sniper2_Compression::PackBool(xBitPacker, bHasRootGroup);

    if (xBitPacker.HasOverflowed()) return false;

    if (bHasRootGroup) {

        return m_pxRootControllerStatus->Pack(xBitPacker);

    } else {

        return true;
    }
}

// match: 0x0175FEF0
void Sniper2_Vertebrate_AnimationStatus::Unpack(Asura_BitUnpacker &xBitUnpacker) {

    delete m_pxRootControllerStatus;
    m_pxRootControllerStatus = NULL;

    unsigned int uTemp;
    Sniper2_Compression::UnpackUIntBits(xBitUnpacker, uTemp, 4u);
    m_eMovementState = static_cast<Sniper2_MovementState>(uTemp);
    Sniper2_Compression::UnpackUIntBits(xBitUnpacker, uTemp, 3u);
    m_eAimingState = static_cast<Sniper2_AimingState>(uTemp);
    Sniper2_Compression::UnpackUIntBits(xBitUnpacker, uTemp, 3u);
    m_eCurrentSpeedGroupSlow = static_cast<Sniper2_MovementSpeed>(uTemp);
    Sniper2_Compression::UnpackUIntBits(xBitUnpacker, uTemp, 3u);
    m_eCurrentSpeedGroupFast = static_cast<Sniper2_MovementSpeed>(uTemp);

    Sniper2_Compression::UnpackParametricFloat(xBitUnpacker, m_fCurrentBlendSpeed);

    unsigned int uBlendRegion = m_auCurrentAnimBlendRegion[0];
    if (uBlendRegion == 0xFFFFFFFFu) {

        uBlendRegion = 4u;
    }
    Sniper2_Compression::UnpackUIntBits(xBitUnpacker, uBlendRegion, 3u);
    uBlendRegion = m_auCurrentAnimBlendRegion[1];
    if (uBlendRegion == 0xFFFFFFFFu) {

        uBlendRegion = 4u;
    }
    Sniper2_Compression::UnpackUIntBits(xBitUnpacker, uBlendRegion, 3u);

    unsigned int uAnimIndex = m_auCurrentACWAnimIndex[0];
    if (uAnimIndex == 0xFFFFFFFFu) {

        uAnimIndex = 5u;
    }
    Sniper2_Compression::UnpackUIntBits(xBitUnpacker, uAnimIndex, 3u);
    uAnimIndex = m_auCurrentACWAnimIndex[1];
    if (uAnimIndex == 0xFFFFFFFFu) {

        uAnimIndex = 5u;
    }
    Sniper2_Compression::UnpackUIntBits(xBitUnpacker, uAnimIndex, 3u);

    bool bHasRootGroup;
    Sniper2_Compression::UnpackBool(xBitUnpacker, bHasRootGroup);

    if (bHasRootGroup) {

        m_pxRootControllerStatus = new Sniper2_AnimState_ControllerGroup;
        m_pxRootControllerStatus->Unpack(xBitUnpacker);
    }
}





















































































































