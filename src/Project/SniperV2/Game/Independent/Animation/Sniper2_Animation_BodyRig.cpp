#include "Animation/Sniper2_Animation_BodyRig.h"
#include "Inventory/Items/Weapons/Sniper2_InventoryWeapon_RangedWeapon.h"
#include "Actor/Sniper2_Actor_FidgetAnimHandler.h"
#include "Actor/Vertebrates/Sniper2_Vertebrate_AnimationHandler.h"
#include "FacialAnimation/Asura_FacialAnimation_AnimationHandler.h"
#include "Entity/PhysicalObject/Moves/Sniper2_Moves.h"
#include "Entity/PhysicalObject/Turret/Sniper2_ClientEntity_Turret.h"
#include "Core/Sniper2_Game_Core.h"
#include "FacialAnimation/Asura_FacialAnimation_Face.h"
#include "Animation/Asura_AnimationController_Animation.h"
#include "Animation/Asura_AnimationController_Group.h"
#include "Animation/Asura_AnimationBlend.h"
#include "Animation/Asura_Animation_System.h"
#include "FacialAnimation/Asura_FacialAnimation_System.h"
#include "Network/Asura_Network.h"
#include "Debugging/Asura_DebugLineRender.h"
#include "Interface/Asura_CommandConsole.h"
#include "Animation/Sniper2_AnimFlags.h"
// data: 0x019D556C
const float Deg120 = 2.0f * 3.14159265f / 3.0f;
// data: 0x019D5570
const float Deg60 = 3.14159265f / 3.0f;
// data: 0x01A33780
static float dvs_fTurnTweenInTime = 0.05f;
// data: 0x01A33784
static float dvs_fTurnTweenOutTime = 0.1f;
// data: 0x01A33788
static bool dvs_bEnableTurnAnims = true;
// data: 0x01A3378C
static unsigned int dbg_uUpdateTimersPriority = 4096;
// data: 0x01A33790
static unsigned int dbg_uUpdateBoneDataPriority = 4096;
// data: 0x01A33794
static float dbg_fAimRLTurnRecenterRate = 5.0f;
// data: 0x01A33798
static unsigned int dvs_uDebugEyeGuid = ASURA_GUID_UNREGISTERED;
// data: 0x01A3379C
float Sniper2_Animation_BodyRig::s_fStartTurn90Percentage = 0.9f;
// data: 0x01A337A0
float Sniper2_Animation_BodyRig::s_fStartTurn45Percentage = 0.6f;
// data: 0x01A337A4
float Sniper2_Animation_BodyRig::s_fTurnIdleTime = 1.0f;
// data: 0x01A337A8
float Sniper2_Animation_BodyRig::s_fTurnIdleTurretTime = 2.0f;
// data: 0x01A337AC
float Sniper2_Animation_BodyRig::s_fStartTurnMountedPercentage = 1.3f;
// data: 0x01A337B0
float Sniper2_Animation_BodyRig::s_fStartTurnSmallMountedPercentage = 0.95f;
// data: 0x01A337B4
float Sniper2_Animation_BodyRig::s_fTurretSettleMinPercentage = 0.4f;
// data: 0x01A337B8
static float dbg_fTurnAnimSpeed = 1.0f;
// data: 0x01A337BC
static float dbg_fAimGroupBlendRate = 5.0f;
// data: 0x01A337C0
static float dgb_fRestFidgetTweenDuration = 0.5f;
// data: 0x01A337C4
static float dgb_fIncapacitatedSwitchTweenDuration = 0.25f;
// data: 0x01A337C8
static float dbg_fParametricPerSecond = 1.5f;
// data: 0x01E62790
static bool dvs_bRenderDebugOutput;
// data: 0x01E62794
static float dvs_fEyeNaturalFocusAngle;
// data: 0x01E62798
static float dvs_fEyeRestClose;
// data: 0x01E6279C
static float dvs_fEyeSquint;
// data: 0x01E627A0
static float dvs_fEyeBalance;
// match: 0x014D70F0
void Sniper2_Animation_BodyRig::AddConsoleCmdsAndVars()
{


    Asura_CommandConsole::AddVar(L"Sniper2.BodyRig.RenderDebugOutput", &dvs_bRenderDebugOutput);

    Asura_CommandConsole::AddVar(L"Sniper2.BodyRig.TurnIdleTime", &Sniper2_Animation_BodyRig::s_fTurnIdleTime, 0.0f, 1.0f);
    Asura_CommandConsole::AddVar(L"Sniper2.BodyRig.TurnIdleTurretTime", &Sniper2_Animation_BodyRig::s_fTurnIdleTurretTime, 0.0f, 2.0f);
    Asura_CommandConsole::AddVar(L"Sniper2.BodyRig.EyeControlGuid", &dvs_uDebugEyeGuid, 0u, 100000u);
    Asura_CommandConsole::AddVar(L"Sniper2.BodyRig.EyeBalance", &dvs_fEyeBalance, -1.0f, 1.0f);
    Asura_CommandConsole::AddVar(L"Sniper2.BodyRig.EyeClose", &dvs_fEyeRestClose, 0.0f, 1.0f);
    Asura_CommandConsole::AddVar(L"Sniper2.BodyRig.EyeSquint", &dvs_fEyeSquint, 0.0f, 1.0f);
    Asura_CommandConsole::AddVar(L"Sniper2.BodyRig.EyeNaturalFocus", &dvs_fEyeNaturalFocusAngle, -Pi, Pi);
    Asura_CommandConsole::AddVar(L"Sniper2.BodyRig.EnableTurnAnims", &dvs_bEnableTurnAnims);
    Asura_CommandConsole::AddVar(L"Sniper2.BodyRig.StartTurn45Percentage", &Sniper2_Animation_BodyRig::s_fStartTurn45Percentage, 0.5f, 1.0f);
    Asura_CommandConsole::AddVar(L"Sniper2.BodyRig.StartTurn90Percentage", &Sniper2_Animation_BodyRig::s_fStartTurn90Percentage, 0.5f, 1.0f);

}
// match: 0x014D72E0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
Sniper2_Animation_BodyRig::Sniper2_Animation_BodyRig(Sniper2_ClientEntity_Actor &xOwnerActor) :
      Asura_Animation_BoneDataModifier(xOwnerActor.GetSkinInstance().GetAnimation(), dbg_uUpdateTimersPriority, dbg_uUpdateBoneDataPriority),
      m_xOwnerActor(xOwnerActor),
      m_pxAimDirInterpolator(NULL),
      m_uTurn45LeftAnimHash(0),
      m_uTurn45RightAnimHash(0),
      m_uTurn90LeftAnimHash(0),
      m_uTurn90RightAnimHash(0),
      m_uTurnAACAHash(0),
      m_fCurrentTurnAngle(0.0f),
      m_fCurrentTurnAngVel(0.0f),
      m_fLookRLTurnRecenterProportion(0.0f),
      m_uRLAimGroupHash(0),
      m_uRLAim_WDGroupHash(0),
      m_uDUAimGroupHash(0),
      m_uDULookGroupHash(0),
      m_uAimDownUpAACAHash(0),
      m_uAimRightLeftAACAHash(0),
      m_uLookDownUpAACAHash(0),
      m_uAimDownUpAnimHash(0),
      m_uAimRightLeftAnimHash(0),
      m_uLookDownUpAnimHash(0),
      m_xAimDirection(0.0f, 0.0f, 1.0f),
      m_xNeckParentRestPoseQuatOS(Asura_Maths::IdentityQuat),
      m_xEyeParentRestPoseQuatOS(Asura_Maths::IdentityQuat),
      m_xCurrentNeckEuler(0.0f, 0.0f, 0.0f),
      m_fIdleTimer(0.0f),
      m_fFakeTweenTimer(0.0f),
      m_fLookDownToUpParametric(0.5f),
      m_fLookRightToLeftParametric(0.5f),
      m_fMaxAimDownUp(Asura_Maths::Deg90),
      m_fMaxAimRightLeft(Asura_Maths::Deg180 / 3.0f),
      m_fNeckBlend(1.0f),
      m_fMaxNeckDownUp(Asura_Maths::DegToRad(30.0f)),
      m_fMaxNeckRightLeft(Asura_Maths::DegToRad(60.0f)),
      m_fMaxNeckTilt(Asura_Maths::DegToRad(20.0f)),
      m_fNeckTilt(0.0f),
      m_fHeadRightLeftAngSpeed(Asura_Maths::DegToRad(160.0f)),
      m_fHeadDownUpAngSpeed(Asura_Maths::DegToRad(60.0f)),
      m_fHeadTiltAngSpeed(Asura_Maths::DegToRad(30.0f)),
      m_fHeadRandomVelocityX(0.0f),
      m_fHeadRandomVelocityY(0.0f),
      m_fHeadRandomDisplacementX(0.0f),
      m_fHeadRandomDisplacementY(0.0f),
      m_fEyeNaturalFocusAngle(0.0f),
      m_fEyeCurrentClose(0.0f),
      m_fEyeRestClose(0.0f),
      m_fEyeSquint(0.0f),
      m_fEyeBalance(0.0f),
      m_fHalfBlinkDuration(0.075f),
      m_fMinBlinkTime(12.0f),
      m_fMaxBlinkTime(30.0f),
      m_fBlinkTimer(20.0f),
      m_eBlinkState(BLINK_OPEN),
      m_iNeckBoneIndex(BONEID_BIP01_NECK),
      m_iLeftEyeBoneIndex(BONEID_EYE_LEFT),
      m_iRightEyeBoneIndex(BONEID_EYE_RIGHT),
      m_bCanPlayTurnAnim(false) {
    bool bLocalPlayer = Sniper2_Game_Core::IsLocalPlayer(m_xOwnerActor.GetGuid());
    if (!bLocalPlayer) {

        m_pxAimDirInterpolator = new Sniper2_Direction_Interpolator;
    }






    Sniper2_Actor_AnimationHandler *pxAnimHandler = m_xOwnerActor.GetAnimationHandler();
    Asura_Animation *pxAnimation = pxAnimHandler ? pxAnimHandler->GetAnimation() : NULL;
    if (pxAnimation) {


        const unsigned int uGroupFlags = 0x10005;

        Asura_AnimationBlend *pxRootRLAimGroupBlend = new Asura_AnimationBlend(1.0f);


        Asura_AnimationController_Group *pxRootRLAimGroup = pxAnimation->CreateControllerGroup(0xE777294C, uGroupFlags, SNIPER2_AAPC_AIM_RL_GROUP, pxRootRLAimGroupBlend, NULL);
        if (pxRootRLAimGroup) {

            m_uRLAimGroupHash = pxRootRLAimGroup->GetControllerHash();

            pxRootRLAimGroup->SetName("Aim Group Right To Left");
        }


        Asura_AnimationBlend *pxRootDUAimGroupBlend = new Asura_AnimationBlend(1.0f);


        Asura_AnimationController_Group *pxRootDUAimGroup = pxAnimation->CreateControllerGroup(0x8F745F1E, uGroupFlags, SNIPER2_AAPC_AIM_DU_GROUP, pxRootDUAimGroupBlend, NULL);
        if (pxRootDUAimGroup) {

            m_uDUAimGroupHash = pxRootDUAimGroup->GetControllerHash();

            pxRootDUAimGroup->SetName("Aim Group Down To Up");
        }


        Asura_AnimationBlend *pxRootDULookGroupBlend = new Asura_AnimationBlend(1.0f);


        Asura_AnimationController_Group *pxRootDULookGroup = pxAnimation->CreateControllerGroup(0xD3B03104, uGroupFlags, SNIPER2_AAPC_LOOK_DU_GROUP, pxRootDULookGroupBlend, NULL);
        if (pxRootDUAimGroup) {

            m_uDULookGroupHash = pxRootDULookGroup->GetControllerHash();

            pxRootDULookGroup->SetName("Look Group Down To Up");
        }
    }


    const Asura_Hierarchy_Skin *pxSkin = pxAnimation ? pxAnimation->GetSkin(0) : NULL;
    if (pxSkin) {

        if (m_iNeckBoneIndex > 0 && m_iNeckBoneIndex < pxSkin->NumberOfBones) {

            const Asura_Quat &xNeckQuat = pxSkin->BoneRestPose[m_iNeckBoneIndex].Quat;
            xNeckQuat.ToEuler(m_xCurrentNeckEuler);

            int iParentBone = pxSkin->ParentBone[m_iNeckBoneIndex];
            m_xNeckParentRestPoseQuatOS = pxSkin->BoneRestPose[iParentBone].Quat;
            while (iParentBone > 0 && iParentBone < pxSkin->NumberOfBones) {

                iParentBone = pxSkin->ParentBone[iParentBone];
                m_xNeckParentRestPoseQuatOS = pxSkin->BoneRestPose[iParentBone].Quat * m_xNeckParentRestPoseQuatOS;
            }
        }

        if (m_iLeftEyeBoneIndex > 0 && m_iLeftEyeBoneIndex < pxSkin->NumberOfBones) {

            int iParentBone = pxSkin->ParentBone[m_iLeftEyeBoneIndex];
            m_xEyeParentRestPoseQuatOS = pxSkin->BoneRestPose[iParentBone].Quat;
            while (iParentBone > 0 && iParentBone < pxSkin->NumberOfBones) {

                iParentBone = pxSkin->ParentBone[iParentBone];
                m_xEyeParentRestPoseQuatOS = pxSkin->BoneRestPose[iParentBone].Quat * m_xEyeParentRestPoseQuatOS;
            }
        }
    }

    const Asura_Matrix_3x3 &xOri = m_xOwnerActor.GetCurrentOrientation();
    Asura_AVector3 xInitialFwdVec(xOri.e13, xOri.e23, xOri.e33);
    ResetAimDirection(xInitialFwdVec);
}

// match: 0x014D8280
Sniper2_Animation_BodyRig::~Sniper2_Animation_BodyRig() {
    delete m_pxAimDirInterpolator;
}

// match: 0x014D8340
void Sniper2_Animation_BodyRig::Update() {
    UpdateBlinking();


    if (dvs_uDebugEyeGuid == m_xOwnerActor.GetGuid()) {

        m_fEyeBalance = dvs_fEyeBalance;
        m_fEyeRestClose = dvs_fEyeRestClose;
        m_fEyeSquint = dvs_fEyeSquint;
        m_fEyeNaturalFocusAngle = dvs_fEyeNaturalFocusAngle;
    }

}

// match: 0x014D8430
void Sniper2_Animation_BodyRig::UpdateTimers(const float fTime) {
    if (m_xOwnerActor.IsDead()) {

        m_xOwnerActor.GetSkinInstance().SetAnimTimestep(-1.0f);
        UpdateAimAnims(fTime);

    } else {

        UpdateTurning(fTime);

        UpdateAimAnims(fTime);
















        m_xOwnerActor.GetSkinInstance().SetAnimTimestep(-1.0f);
    }

}

// match: 0x014D85D0
void Sniper2_Animation_BodyRig::UpdateBoneData(const int iFirstBone, const int iLastBone) {
    if (!m_xOwnerActor.IsDead()) {

        if ((iFirstBone <= m_iLeftEyeBoneIndex && m_iLeftEyeBoneIndex <= iLastBone) || (iFirstBone <= m_iRightEyeBoneIndex && m_iRightEyeBoneIndex <= iLastBone)) {

            UpdateEyeBones();
        }
    }


    RenderDebugOutput();

}


// match: 0x014D86B0
void Sniper2_Animation_BodyRig::SetAimAnimations(const unsigned int uAimDownUpHash, const unsigned int uAimRightLeftHash, const unsigned int uLookDownUpHash, const float fTweenTime)
{
    Sniper2_Actor_AnimationHandler *pxAnimHandler = m_xOwnerActor.GetAnimationHandler();
    Asura_Animation *pxAnimation = pxAnimHandler ? pxAnimHandler->GetAnimation() : NULL;
    float fRealTween = fTweenTime;
    if (m_xOwnerActor.IsStanceTransitioning()) {

        fRealTween = 0.2f;
    }
    if (pxAnimation) {

        if (m_xOwnerActor.IsIncapacitated() && m_xOwnerActor.IsPlayer()) {

            Asura_AnimationController_Group *pxRootRLAimGroup = pxAnimation->GetControllerGroupFromHash(m_uRLAim_WDGroupHash);
            if (!pxRootRLAimGroup) {


                const unsigned int uGroupFlags = 0x10005;

                Asura_AnimationBlend *pxRootRLAimGroupBlend = new Asura_AnimationBlend(1.0f);
                pxRootRLAimGroup = pxAnimation->CreateControllerGroup(0xE777294C, uGroupFlags, SNIPER2_AAPC_WD_AIM_RL_GROUP, pxRootRLAimGroupBlend, NULL);
                if (pxRootRLAimGroup) {

                    m_uRLAim_WDGroupHash = pxRootRLAimGroup->GetControllerHash();

                    pxRootRLAimGroup->SetName("Aim Group Right To Left");
                }
            }







            SetAimAnimations_SetupGroupHelper(m_uRLAim_WDGroupHash, uAimRightLeftHash, fRealTween, pxAnimation, m_uAimRightLeftAnimHash, m_uAimRightLeftAACAHash, "Aim Right To Left");

            pxRootRLAimGroup = pxAnimation->GetControllerGroupFromHash(m_uRLAimGroupHash);
            if (pxRootRLAimGroup && pxRootRLAimGroup->GetNumChildControllers() > 0) {

                pxRootRLAimGroup->DestroyAllChildControllers();
            }


        } else {

            Asura_AnimationController_Group *pxRootRLAimGroup = pxAnimation->GetControllerGroupFromHash(m_uRLAim_WDGroupHash);
            if (pxRootRLAimGroup) {

                pxRootRLAimGroup->DestroyAllChildControllers();
                pxAnimation->DestroyController(m_uRLAim_WDGroupHash);
            }






            SetAimAnimations_SetupGroupHelper(m_uRLAimGroupHash, uAimRightLeftHash, fRealTween, pxAnimation, m_uAimRightLeftAnimHash, m_uAimRightLeftAACAHash, "Aim Right To Left");
        }






        SetAimAnimations_SetupGroupHelper(m_uDUAimGroupHash, uAimDownUpHash, fRealTween, pxAnimation, m_uAimDownUpAnimHash, m_uAimDownUpAACAHash, "Aim Down To Up");






        SetAimAnimations_SetupGroupHelper(m_uDULookGroupHash, uLookDownUpHash, fRealTween, pxAnimation, m_uLookDownUpAnimHash, m_uLookDownUpAACAHash, "Look Down To Up");
    }
}





const unsigned int uAIM_ANIMS_ANIMATION_FLAGS = 13; // guess: the place; the PDB gives the name, the type and the value, and names none of the controller flags in it






// match: 0x014D8A50
void Sniper2_Animation_BodyRig::SetAimAnimations_SetupGroupHelper(const unsigned int uGroupHash, const unsigned int uNewAnimHash, const float fBaseTweenDuration, Asura_Animation *pxAnimation, unsigned int &uStoredAnimHash, unsigned int &uStoredAACAHash, const char *szAACAName)
{
    if (uNewAnimHash != uStoredAnimHash) {

        Asura_AnimationController_Group *pxGroup = pxAnimation->GetControllerGroupFromHash(uGroupHash);
        if (pxGroup) {

            if (uNewAnimHash == 0) {


                uStoredAACAHash = uStoredAnimHash = 0;

            } else {

                float fFinalTween = fBaseTweenDuration;
                if (uStoredAnimHash == 0) {



                    Asura_AnimationBlend *pxGroupBlend = pxGroup->GetBlendToPreviousController();
                    float fWeight = pxGroupBlend ? pxGroupBlend->GetBlendWeight() : 0.0f;
                    if (fWeight <= 0.0f) {

                        fFinalTween = 0.0f;
                    }
                }
                Asura_AnimationController_Animation *pxAACA = NULL;
                Asura_AnimationBlend *pxBlend = new Asura_AnimationBlend_Tween(fFinalTween, false);
                pxBlend->SetDeltasUseBlends(true);

                pxAACA = pxAnimation->CreateControllerAnimation(uAIM_ANIMS_ANIMATION_FLAGS, SNIPER2_AAPC_GENERAL_ANIM, uNewAnimHash, pxBlend, pxGroup);

                ASURA_ASSERTF(pxAACA != NULL, "Unable to create look anim with hash ID 0x%08x", uNewAnimHash);
                if (pxAACA) {


                    pxAACA->SetName(szAACAName);

                    pxAACA->Stop();
                    uStoredAnimHash = uNewAnimHash;
                    uStoredAACAHash = pxAACA->GetControllerHash();

                } else {

                    uStoredAACAHash = uStoredAnimHash = 0;
                    delete pxBlend;
                }
            }
        }
    }
}

// match: 0x014D8DE0
void Sniper2_Animation_BodyRig::GetAimDirection(Asura_AVector3 &xOutDirection) const {
    if (m_pxAimDirInterpolator) {

        if (m_xOwnerActor.IsAIActor() && m_xOwnerActor.GetAimDirectionUsage() == Sniper2_ClientEntity_Actor::AIM_DIRECTION_RESET) {

            xOutDirection = m_xAimDirection;

        } else {

            m_pxAimDirInterpolator->GetCurrent(xOutDirection);
        }

    } else {

        xOutDirection = m_xAimDirection;
    }
}

// match: 0x014D8EC0
void Sniper2_Animation_BodyRig::SetAimDirection(const Asura_AVector3 &xDirection, const float fTime) {
    ASURA_ASSERT(xDirection == xDirection, "Trying To Set AimDirection to NAN");
    if (xDirection == xDirection) {

        if (m_pxAimDirInterpolator) {

            m_pxAimDirInterpolator->Update(xDirection, fTime);
            m_xAimDirection = xDirection;

        } else {

            ASURA_ASSERT(Asura_Maths::Abs( 1.0f - xDirection.MagnitudeSquared() ) < 1e-5f, "Direction is not normalized, it should be");
            m_xAimDirection = xDirection;
        }
    }
}

// match: 0x014D91D0
void Sniper2_Animation_BodyRig::ResetAimDirection(const Asura_AVector3 &xDirection) {
    ASURA_ASSERT(xDirection == xDirection, "Trying To Set AimDirection to NAN");
    if (xDirection == xDirection) {

        if (m_pxAimDirInterpolator) {

            m_pxAimDirInterpolator->Reset(xDirection, -1.0f);
            m_xAimDirection = xDirection;

        } else {

            m_xAimDirection = xDirection;
        }
    }
}







// match: 0x014D92F0
void Sniper2_Animation_BodyRig::GetCurrentAimDirection(Asura_AVector3 &xOutDirection) const
{



    if (m_xOwnerActor.IsMounted()) {

        if (m_pxAimDirInterpolator) {

            m_pxAimDirInterpolator->GetCurrent(xOutDirection);

        } else {

            xOutDirection = m_xAimDirection;
        }

    } else {

        Sniper2_Vertebrate_AnimationHandler *pxAnimHandler = m_xOwnerActor.GetAnimationHandler();
        Asura_Animation *pxAnimation = pxAnimHandler ? pxAnimHandler->GetAnimation() : NULL;
        if (!pxAnimation) { return; }

        Asura_Matrix_3x3 xClientOri(pxAnimation->GetOrientation());

        Asura_Euler_3 xAimParametric(m_fLookDownToUpParametric * Asura_Maths::Deg180 - Asura_Maths::Deg90, -(m_fLookRightToLeftParametric * Deg120 - Deg60), 0.0f);
        Asura_Matrix_3x3 xRotation;
        xAimParametric.ToMatrix(xRotation);

        Asura_Matrix_3x3 xResultantOri = xClientOri * xRotation;
        xOutDirection = xResultantOri.GetColumn2();
    }
}

// match: 0x014D9740
void Sniper2_Animation_BodyRig::Blink() {
    if (m_eBlinkState == BLINK_OPEN) {

        m_eBlinkState = BLINK_CLOSING; m_fBlinkTimer = m_fHalfBlinkDuration;
    }
}

// match: 0x014D97B0
void Sniper2_Animation_BodyRig::UpdateEyeBones() {

    Asura_FacialAnimation_AnimationHandler *pxFaceHandler = Asura_FacialAnimation_System::FindAnimationHandler(m_xOwnerActor.GetGuid());
    if (pxFaceHandler) {

        Sniper2_Actor_AnimationHandler *pxAnimHandler = m_xOwnerActor.GetAnimationHandler();
        Asura_Animation *pxAnimation = pxAnimHandler ? pxAnimHandler->GetAnimation() : NULL;
        const Asura_Hierarchy_Skin *pxSkin = pxAnimation ? pxAnimation->GetSkin(0) : NULL;
        (void)pxSkin; // RULE-EXCEPTION: R17, the PDB has pxSkin, no code reads it and the next line entry is the closing brace, 50 lines on: its uses are compiled out here, and C4189 stops the build without this
    }
















































}

// match: 0x014D98D0
bool Sniper2_Animation_BodyRig::IsTurnRequiredForEmerged() const {
    Asura_Euler_3 xFlatEuler(0.0f, m_xOwnerActor.GetCurrentOrientation().Heading(), 0.0f);
    Asura_Matrix_3x3 xUAClientOri;
    xFlatEuler.ToMatrix(xUAClientOri);
    const Asura_AMatrix3x3 xClientOri(xUAClientOri);

    Asura_AVector3 xOSAim;
    GetAimDirection(xOSAim);
    xOSAim = xClientOri.ApplyTranspose(xOSAim);
    float fOSAimPhi = Asura_Maths::ArcTangent(xOSAim.GetX(), xOSAim.GetZ());
    float fAbsPhi = Asura_Maths::Abs(fOSAimPhi);

    return fAbsPhi > GetMaxAimRightLeft() * s_fStartTurn90Percentage;
}


// match: 0x014D9CB0
void Sniper2_Animation_BodyRig::UpdateTurning(float fTime)
{
    UpdateCanTurn();


    bool bSettingTrap = false;
    const Sniper2_Inventory_Item *pxItem = m_xOwnerActor.GetCurrentItem();
    if (pxItem && pxItem->GetItemType() == SNIPER2_INVENTORYITEMTYPE_TRAP && pxItem->IsUsing(true)) {

        bSettingTrap = true;
    }

    float fIdleTimer = m_xOwnerActor.IsMounted() ? s_fTurnIdleTurretTime : s_fTurnIdleTime;


    if (bSettingTrap || m_xOwnerActor.IsMoveInProgress() || m_xOwnerActor.IsReorienting() || m_xOwnerActor.IsIncapacitated() || m_xOwnerActor.GetGroundType() == Sniper2_Actor_PhysicsObjectHandler::GT_OFF_GROUND) {

        if (m_xOwnerActor.IsMoveInProgress()) {

            m_fIdleTimer = 0.0f;
        }
        StopTurnAnim();

    } else {


        Asura_Euler_3 xFlatEuler(0.0f, m_xOwnerActor.GetCurrentOrientation().Heading(), 0.0f);
        Asura_Matrix_3x3 xUAClientOri;
        xFlatEuler.ToMatrix(xUAClientOri);
        const Asura_AMatrix3x3 xClientOri(xUAClientOri);

        Asura_AVector3 xOSAim;
        GetAimDirection(xOSAim);
        xOSAim = xClientOri.ApplyTranspose(xOSAim);
        float fOSAimPhi = Asura_Maths::ArcTangent(xOSAim.GetX(), xOSAim.GetZ());
        float fAbsPhi = Asura_Maths::Abs(fOSAimPhi);
        const float fTimeSlice = fTime;

        if (fTimeSlice > 0.0f) {

            if (m_xOwnerActor.GetMovementSpeed() != SNIPER2_MOVESPEED_IDLE) {

                m_fIdleTimer = 0.0f;
                StopTurnAnim();



            } else if (!m_xOwnerActor.IsFalling() && m_bCanPlayTurnAnim && (!m_xOwnerActor.IsInCover(false) || m_xOwnerActor.IsEmergedFromCover())) {


                m_fIdleTimer += fTimeSlice;
                float fTurnPercentage = m_xOwnerActor.IsMounted() ? s_fStartTurnMountedPercentage : s_fStartTurn90Percentage;


                if (fAbsPhi > GetMaxAimRightLeft() * fTurnPercentage) {


                    if (fOSAimPhi < 0.0f) {

                        m_fCurrentTurnAngle = -GetMaxAimRightLeft();
                        PlayTurnAnim(m_uTurn90LeftAnimHash, dbg_fTurnAnimSpeed);

                    } else {

                        m_fCurrentTurnAngle = GetMaxAimRightLeft();
                        PlayTurnAnim(m_uTurn90RightAnimHash, dbg_fTurnAnimSpeed);
                    }
                    m_fIdleTimer = 0.0f;

                } else {

                    fTurnPercentage = m_xOwnerActor.IsMounted() ? s_fStartTurnSmallMountedPercentage : s_fStartTurn45Percentage;
                    if (fAbsPhi > GetMaxAimRightLeft() * fTurnPercentage) {

                        if (m_fIdleTimer > fIdleTimer || m_xOwnerActor.IsMounted() || m_xOwnerActor.IsProned()) {


                            if (fOSAimPhi < 0.0f && m_uTurn45LeftAnimHash) {

                                m_fCurrentTurnAngle = -GetMaxAimRightLeft() * 0.5f;
                                PlayTurnAnim(m_uTurn45LeftAnimHash, fAbsPhi / (GetMaxAimRightLeft() * s_fStartTurn45Percentage));

                            } else if (m_uTurn45RightAnimHash) {

                                m_fCurrentTurnAngle = GetMaxAimRightLeft() * 0.5f;
                                PlayTurnAnim(m_uTurn45RightAnimHash, fAbsPhi / (GetMaxAimRightLeft() * s_fStartTurn45Percentage));
                            }
                            m_fIdleTimer = 0.0f;
                        }

                    } else {

                        if (m_xOwnerActor.IsMounted()) {

                            if (fAbsPhi > GetMaxAimRightLeft() * s_fTurretSettleMinPercentage) {

                                if (m_fIdleTimer > fIdleTimer) {

                                    Sniper2_ClientEntity_Turret *pxTurret = Sniper2_ClientEntity_Turret::FindEntity(m_xOwnerActor.GetOccupiedTurretGuid());
                                    unsigned int uTurnHash = pxTurret ? pxTurret->GetActorSettleAnim(fOSAimPhi > 0.0f) : 0;
                                    if (uTurnHash) {

                                        PlayTurnAnim(uTurnHash, fAbsPhi / (GetMaxAimRightLeft() * s_fTurretSettleMinPercentage));
                                    }
                                    m_fIdleTimer = 0.0f;
                                }

                            } else {

                                m_fIdleTimer = 0.0f;
                            }

                        } else {

                            m_fIdleTimer = 0.0f;
                        }
                    }
                }
            }
        }
    }

    Sniper2_Actor_AnimationHandler *pxAnimHandler = m_xOwnerActor.GetAnimationHandler();
    Asura_Animation *pxAnimation = pxAnimHandler ? pxAnimHandler->GetAnimation() : NULL;
    if (pxAnimation) {

        if (m_uTurnAACAHash) {

            Asura_AnimationController_Animation *pxAACA = pxAnimation->GetControllerAnimationFromHash(m_uTurnAACAHash);
            if (!pxAACA) {

                m_uTurnAACAHash = 0;
            }
        }
    }
}




// match: 0x014DA9F0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Sniper2_Animation_BodyRig::UpdateAimAnims(float fTime)
{
    Sniper2_Vertebrate_AnimationHandler *pxAnimHandler = m_xOwnerActor.GetAnimationHandler();
    Asura_Animation *pxAnimation = pxAnimHandler ? pxAnimHandler->GetAnimation() : NULL;
    if (!pxAnimation) { return; }

    Asura_Euler_3 xFlatEuler(0.0f, pxAnimation->GetOrientation().Heading(), 0.0f);
    Asura_Matrix_3x3 xUAClientOri;
    xFlatEuler.ToMatrix(xUAClientOri);
    const Asura_AMatrix3x3 xClientOri(xUAClientOri);

    Asura_AVector3 xAimDir;
    GetAimDirection(xAimDir);


    xAimDir = xClientOri.ApplyTranspose(xAimDir);

    const float fAimX = Asura_Maths::ArcSine(xAimDir.GetY());
    const float fAimY = Asura_Maths::ArcTangent(xAimDir.GetX(), xAimDir.GetZ());

    float fPreviousDU = m_fLookDownToUpParametric;
    float fPreviousRL = m_fLookRightToLeftParametric;

    m_fLookDownToUpParametric = (GetMaxAimDownUp() == 0.0f) ? 0.5f : Asura_Maths::ClampToRange<float>(-fAimX / (2.0f * GetMaxAimDownUp()) + 0.5f, 0.0f, 1.0f);
    m_fLookRightToLeftParametric = (GetMaxAimRightLeft() == 0.0f) ? 0.5f : Asura_Maths::ClampToRange<float>(-fAimY / (2.0f * GetMaxAimRightLeft()) + 0.5f, 0.0f, 1.0f);

    const float fTimeSlice = fTime;
    if (m_xOwnerActor.IsAIActor()) {

        const float fParametricChangeMax = dbg_fParametricPerSecond * fTimeSlice;

        if (Asura_Maths::Abs(m_fLookDownToUpParametric - fPreviousDU) > fParametricChangeMax) {

            m_fLookDownToUpParametric = fPreviousDU + Asura_Maths::ClampToRange<float>(m_fLookDownToUpParametric - fPreviousDU, -fParametricChangeMax, fParametricChangeMax);
        }
        if (Asura_Maths::Abs(m_fLookRightToLeftParametric - fPreviousRL) > fParametricChangeMax) {

            m_fLookRightToLeftParametric = fPreviousRL + Asura_Maths::ClampToRange<float>(m_fLookRightToLeftParametric - fPreviousRL, -fParametricChangeMax, fParametricChangeMax);
        }
    }

    if (m_xOwnerActor.IsPlayer()) {


        float fFakeTweenTimer = 0.0f;
        float fTargetTimer = 0.0f;

        if (pxAnimHandler->GetFidgetAnimHandler() && pxAnimHandler->GetFidgetAnimHandler()->IsPlayingFidget()) {

            m_fLookDownToUpParametric = 0.5f;
            m_fLookRightToLeftParametric = 0.5f;
            fFakeTweenTimer = pxAnimHandler->GetFidgetFakeTweenTimer();
            fTargetTimer = dgb_fRestFidgetTweenDuration;

        } else if (m_xOwnerActor.IsIncapacitated()) {

            if (m_fFakeTweenTimer == 0.0f) {


                if (Asura_Maths::Abs(fPreviousRL - m_fLookRightToLeftParametric) > 0.8f) {

                    fTargetTimer = dgb_fIncapacitatedSwitchTweenDuration;
                }

            } else {

                const Sniper2_InventoryWeapon_RangedWeapon *pxWeapon = m_xOwnerActor.GetCurrentWeapon();
                bool bFiringWeapon = pxWeapon && pxWeapon->IsUsing(false) && pxWeapon->GetUsageType() != Sniper2_InventoryItem_Weapon::UT_RELOAD_ALL;
                if (!bFiringWeapon) {

                    fFakeTweenTimer = m_fFakeTweenTimer;
                    fTargetTimer = dgb_fIncapacitatedSwitchTweenDuration;

                } else {

                    m_fFakeTweenTimer = 0.0f;
                }
            }

            fPreviousDU = m_fLookDownToUpParametric;
        }



        if (fTargetTimer > fFakeTweenTimer) {

            float fTimeLeft = fTargetTimer - fFakeTweenTimer;
            float fSlice = Asura_Timers::GetGameTimeSlice();
            m_fFakeTweenTimer += fSlice;
            fTimeLeft = Asura_Maths::Max<float>(fSlice, fTimeLeft);
            m_fLookDownToUpParametric = Asura_Maths::Lerp(fPreviousDU, m_fLookDownToUpParametric, fSlice / fTimeLeft);
            m_fLookRightToLeftParametric = Asura_Maths::Lerp(fPreviousRL, m_fLookRightToLeftParametric, fSlice / fTimeLeft);

        } else {

            m_fFakeTweenTimer = 0.0f;
        }
    }





















    const float fTurnRecenterStep = fTime * dbg_fAimRLTurnRecenterRate;
    bool bProneTurning = IsTurning() && m_xOwnerActor.IsProned();
    if (bProneTurning && m_pxAnimation) {


        const Asura_AnimationController_Animation *pxAACA = m_pxAnimation->GetControllerAnimationFromHash(m_uTurnAACAHash);
        if (pxAACA) {

            bProneTurning &= pxAACA->GetTimeUntilFinished() > 1.0f / dbg_fAimRLTurnRecenterRate;
        }
    }
    if (bProneTurning) {

        m_fLookRLTurnRecenterProportion += fTurnRecenterStep;

    } else {

        m_fLookRLTurnRecenterProportion -= fTurnRecenterStep;
    }
    m_fLookRLTurnRecenterProportion = Asura_Maths::ClampToRange<float>(m_fLookRLTurnRecenterProportion, 0.0f, 1.0f);


    const float fRLTimer = m_fLookRightToLeftParametric - (m_fLookRightToLeftParametric - 0.5f) * m_fLookRLTurnRecenterProportion;
    const float fDUTimer = m_fLookDownToUpParametric;

    unsigned int uAimDUAnimHash = m_uAimDownUpAnimHash;
    unsigned int uAimRLAnimHash = m_uAimRightLeftAnimHash;
    unsigned int uLookDUAnimHash = m_uLookDownUpAnimHash;



    if (m_xOwnerActor.IsMounting()) {

        uAimDUAnimHash = 0;
        uAimRLAnimHash = 0;
        uLookDUAnimHash = 0;
    }


    UpdateAimAnims_UpdateGroupHelper(m_uDUAimGroupHash, m_uAimDownUpAACAHash, uAimDUAnimHash, fDUTimer, fTimeSlice, pxAnimation);


    UpdateAimAnims_UpdateGroupHelper(m_uRLAimGroupHash, m_uAimRightLeftAACAHash, uAimRLAnimHash, fRLTimer, fTimeSlice, pxAnimation);


    UpdateAimAnims_UpdateGroupHelper(m_uDULookGroupHash, m_uLookDownUpAACAHash, uLookDUAnimHash, fDUTimer, fTimeSlice, pxAnimation);
}





// match: 0x014DBAC0
void Sniper2_Animation_BodyRig::UpdateAimAnims_UpdateGroupHelper(const unsigned int uGroupHash, const unsigned int uControllerHash, const unsigned int uAnimationHash, const float fTargetTimer, const float fTimeSlice, Asura_Animation *pxAnimation)
{
    Asura_AnimationController_Animation *pxAACA = pxAnimation->GetControllerAnimationFromHash(uControllerHash);
    if (pxAACA) {

        pxAACA->SetParametricTimer(fTargetTimer, true);
    }
    Asura_AnimationController_Group *pxGroup = pxAnimation->GetControllerGroupFromHash(uGroupHash);
    Asura_AnimationBlend *pxBlend = pxGroup ? pxGroup->GetBlendToPreviousController() : NULL;
    if (pxBlend) {

        float fWeight = pxBlend->GetBlendWeight();
        if (uAnimationHash == 0 && fWeight > 0.0f) {

            fWeight = Asura_Maths::Max<float>(0.0f, fWeight - dbg_fAimGroupBlendRate * fTimeSlice);

        } else if (uAnimationHash != 0 && 1.0f > fWeight) {

            fWeight = Asura_Maths::Min<float>(1.0f, fWeight + dbg_fAimGroupBlendRate * fTimeSlice);
        }
        pxBlend->SetWeight(fWeight);
    }
}
// data: 0x01E627BC
static float dbg_fTurn45Limit = Asura_Maths::DegToRad(67.5f);
// data: 0x01E627C0
static float dbg_fTurn90Limit = Asura_Maths::DegToRad(135.0f);
// match: 0x014DBC90
void Sniper2_Animation_BodyRig::RequestTurn(const float fTurnAngle) {
    const Asura_Movement_System *pxMovementSystem = m_xOwnerActor.GetMovementSystem();

    if (!pxMovementSystem || pxMovementSystem->IsMoveInProgress() || m_xOwnerActor.GetGroundType() == Sniper2_Actor_PhysicsObjectHandler::GT_OFF_GROUND || m_xOwnerActor.IsReorienting()) {

        return;
    }

    m_fCurrentTurnAngle = fTurnAngle;
    const float fAbsTurnAngle = Asura_Maths::Abs(fTurnAngle);
    float fTurnAnimAngle;
    unsigned int uTurnAnimHash;

    if (fAbsTurnAngle < dbg_fTurn45Limit) {

        if (fTurnAngle < 0.0f) {

            if (m_uTurn45LeftAnimHash) {

                fTurnAnimAngle = Asura_Maths::Deg90 * 0.5f;
                uTurnAnimHash = m_uTurn45LeftAnimHash;

            } else {

                fTurnAnimAngle = Asura_Maths::Deg90;
                uTurnAnimHash = m_uTurn90LeftAnimHash;
            }

        } else {

            if (m_uTurn45RightAnimHash) {

                fTurnAnimAngle = Asura_Maths::Deg90 * 0.5f;
                uTurnAnimHash = m_uTurn45RightAnimHash;

            } else {

                fTurnAnimAngle = Asura_Maths::Deg90;
                uTurnAnimHash = m_uTurn90RightAnimHash;
            }
        }

    } else if (fAbsTurnAngle < dbg_fTurn90Limit) {

        fTurnAnimAngle = Asura_Maths::Deg90;
        if (fTurnAngle < 0.0f) {

            uTurnAnimHash = m_uTurn90LeftAnimHash;

        } else {

            uTurnAnimHash = m_uTurn90RightAnimHash;
        }

    } else {

        if (fTurnAngle < 0.0f) {

            if (m_uTurn180LeftAnimHash) {

                fTurnAnimAngle = Asura_Maths::Deg180;
                uTurnAnimHash = m_uTurn180LeftAnimHash;

            } else {

                fTurnAnimAngle = Asura_Maths::Deg90;
                uTurnAnimHash = m_uTurn90LeftAnimHash;
            }

        } else {

            if (m_uTurn180RightAnimHash) {

                fTurnAnimAngle = Asura_Maths::Deg180;
                uTurnAnimHash = m_uTurn180RightAnimHash;

            } else {

                fTurnAnimAngle = Asura_Maths::Deg90;
                uTurnAnimHash = m_uTurn90RightAnimHash;
            }
        }
    }

    if (uTurnAnimHash) {

        PlayTurnAnim(uTurnAnimHash, fAbsTurnAngle / fTurnAnimAngle);
    }
}
// match: 0x014DBF70
void Sniper2_Animation_BodyRig::UpdateCanTurn()
{
    if (m_xOwnerActor.IsPlayer()) {

        m_bCanPlayTurnAnim = !IsTurning();

    } else {

        if (m_bCanPlayTurnAnim) {

            return;

        } else {

            Sniper2_Actor_AnimationHandler *pxAnimHandler = m_xOwnerActor.GetAnimationHandler();
            Asura_Animation *pxAnimation = pxAnimHandler ? pxAnimHandler->GetAnimation() : NULL;
            if (pxAnimation) {

                if (m_uTurnAACAHash && !m_xOwnerActor.IsMounted()) {

                    Asura_AnimationController_Animation *pxAACA = pxAnimation->GetControllerAnimationFromHash(m_uTurnAACAHash);

                    if (pxAACA) {

                        if (pxAACA->GetFlagsForLastFrame() & SNIPER2_ANIMFLAG_CAN_TWEEN) {

                            m_bCanPlayTurnAnim = true;
                        }

                    } else {


                        m_bCanPlayTurnAnim = true;
                    }

                } else if (!m_xOwnerActor.IsMounted()) {


                    m_bCanPlayTurnAnim = true;

                } else {

                    m_bCanPlayTurnAnim = !m_xOwnerActor.IsTurningOnTurret();
                }
            }
        }
    }
}
// match: 0x014DC160
bool Sniper2_Animation_BodyRig::IsTurning() const
{
    Sniper2_Actor_AnimationHandler *pxAnimHandler = m_xOwnerActor.GetAnimationHandler();
    bool bTurning = false;
    Asura_Animation *pxAnimation = pxAnimHandler ? pxAnimHandler->GetAnimation() : NULL;
    if (pxAnimation) {

        if (m_xOwnerActor.IsMounted()) {

            return m_xOwnerActor.IsTurningOnTurret();

        } else if (m_uTurnAACAHash) {

            Asura_AnimationController_Animation *pxAACA = pxAnimation->GetControllerAnimationFromHash(m_uTurnAACAHash);
            if (pxAACA) {

                bTurning = true;
            }
        }
    }

    return bTurning;
}
// match: 0x014DC270
void Sniper2_Animation_BodyRig::PlayTurnAnim(const unsigned int uTurnAnimHash, const float fAngVelScale)
{
    m_bCanPlayTurnAnim = false;

    if (m_xOwnerActor.IsMounted()) {



        Asura_Message *pxMessage = Asura_Network::CreateMessage(ASURA_MSG_MOVE_START, sizeof(Sniper2_Msg_MoveStart), 0, NULL);
        if (pxMessage) {

            Sniper2_Msg_MoveStart *pxData = static_cast<Sniper2_Msg_MoveStart *>(pxMessage->GetData());

            pxData->Clear();
            pxData->SetTargetPosition(m_xOwnerActor.GetCurrentPosition());
            pxData->SetTargetBaseDirection(m_xAimDirection);
            pxData->SetAnimParamHashID(uTurnAnimHash);
            pxData->SetMoveID(Sniper2_Move_Turret_Turn::GetStaticHash());

            pxMessage->SetFromGuid(m_xOwnerActor.GetGuid());
            pxMessage->SetToGuid(m_xOwnerActor.GetGuid());
            m_xOwnerActor.HandleMessage(pxMessage);


            Asura_Network::DestroyMessage(pxMessage);
        }

    } else {

        Sniper2_Actor_AnimationHandler *pxAnimHandler = m_xOwnerActor.GetAnimationHandler();
        Asura_Animation *pxAnimation = pxAnimHandler ? pxAnimHandler->GetAnimation() : NULL;
        Asura_AnimationController_Group *pxIdleGroup = pxAnimHandler ? pxAnimHandler->GetIdleGroup() : NULL;
        if (uTurnAnimHash && pxAnimation && pxIdleGroup) {

            if (!dvs_bEnableTurnAnims) {

                return;
            }





            const unsigned int uFlags = 0xFC8000D;
            const unsigned int uPriority = SNIPER2_AAPC_TURN_ANIM;


            Asura_AnimationBlend_Tween *pxBlend = new Asura_AnimationBlend_AnimatedTween(dvs_fTurnTweenInTime, dvs_fTurnTweenOutTime, false);
            pxBlend->SetPlayOnStateIn(true);

            Asura_AnimationController_Animation *pxAACA = NULL;


            const Asura_Hierarchy_Anim *pxHierarchyAnim = Asura_Animation_System::GetAnimByHash(uTurnAnimHash);
            if (pxHierarchyAnim) {

                const char *szAnimName = pxHierarchyAnim->GetName();

                pxAACA = pxAnimation->CreateControllerAnimation(pxHierarchyAnim->GetHashID(), uFlags, uPriority, uTurnAnimHash, pxBlend, pxIdleGroup);
                if (pxAACA) { pxAACA->SetName(szAnimName); }

            } else {


                pxAACA = pxAnimation->CreateControllerAnimation(uFlags, uPriority, uTurnAnimHash, pxBlend, pxIdleGroup);
            }


            Asura_FacialAnimation_AnimationHandler *pxFacialAnimationHandler = Asura_FacialAnimation_System::FindAnimationHandler(m_xOwnerActor.GetGuid());


            if (pxFacialAnimationHandler) {

                Asura_FacialAnimation_FaceAnimation *pxFaceAnimation = Asura_FacialAnimation_System::FindFaceAnimation(uTurnAnimHash);

                if (pxFaceAnimation) {

                    pxFacialAnimationHandler->PlayFaceAnimation(uTurnAnimHash, false);
                }
            }


            if (pxAACA) {

                m_fCurrentTurnAngVel = m_fCurrentTurnAngle / pxAACA->GetDuration();
                m_xOwnerActor.SetTurnAnimAngularVelocityMultiplier(1.0f);

                if (pxAACA->GetAnimation()) {

                    Blink();
                    m_uTurnAACAHash = pxAACA->GetControllerHash();

                } else {

                    pxAnimation->DestroyController(pxAACA->GetControllerHash());
                    m_uTurnAACAHash = 0;
                }

            } else {

                delete pxBlend;
                m_uTurnAACAHash = 0;
            }
        }
    }
}
// match: 0x014DC9A0
void Sniper2_Animation_BodyRig::StopTurnAnim()
{
    Sniper2_Actor_AnimationHandler *pxAnimHandler = m_xOwnerActor.GetAnimationHandler();
    Asura_Animation *pxAnimation = pxAnimHandler ? pxAnimHandler->GetAnimation() : NULL;
    if (pxAnimation) {

        if (m_uTurnAACAHash) {

            Asura_AnimationController_Animation *pxAACA = pxAnimation->GetControllerAnimationFromHash(m_uTurnAACAHash);
            if (pxAACA) {



                float fTargetTime = Asura_Maths::Min<float>(1.0f, pxAACA->GetParametricTimer() + dvs_fTurnTweenOutTime / pxAACA->GetDuration());
                pxAACA->SetParametricTargetTime(fTargetTime);
            }
            m_uTurnAACAHash = 0;
        }
    }
}
// match: 0x014DCB00
void Sniper2_Animation_BodyRig::UpdateBlinking()
{
    m_fBlinkTimer -= Asura_Timers::GetGameTimeSlice();
    switch (m_eBlinkState) {

        case BLINK_OPEN:
        {
            m_fEyeCurrentClose = m_fEyeRestClose;
            if (m_fBlinkTimer < 0.0f) {

                m_fBlinkTimer = m_fHalfBlinkDuration;
                m_eBlinkState = BLINK_CLOSING;
            }

            break;
        }
        case BLINK_CLOSING:
        {
            m_fEyeCurrentClose = Asura_Maths::Lerp(1.0f, m_fEyeRestClose, Asura_Maths::ClampToRange<float>(m_fBlinkTimer / m_fHalfBlinkDuration, 0.0f, 1.0f));
            if (m_fBlinkTimer < 0.0f) {

                m_fBlinkTimer = m_fHalfBlinkDuration;
                m_eBlinkState = BLINK_OPENING;
            }

            break;
        }
        case BLINK_OPENING:
        {
            m_fEyeCurrentClose = Asura_Maths::Lerp(m_fEyeRestClose, 1.0f, Asura_Maths::ClampToRange<float>(m_fBlinkTimer / m_fHalfBlinkDuration, 0.0f, 1.0f));
            if (m_fBlinkTimer < 0.0f) {

                m_fBlinkTimer = Asura_Random::GetFloat(m_fMinBlinkTime, m_fMaxBlinkTime);
                m_eBlinkState = BLINK_OPEN;
            }

            break;
        }
        default:
        {
            ASURA_ASSERT(false, "Unhandled case");
        }
    }

}

// match: 0x014DCE50
void Sniper2_Animation_BodyRig::RenderDebugOutput()
{
    if (dvs_bRenderDebugOutput) {

        const Asura_Matrix_3x3 &xOri = m_xOwnerActor.GetCurrentOrientation();
        const Asura_Vector_3 xPos = m_xOwnerActor.GetCurrentPosition() - Asura_Vector_3(xOri.e12, xOri.e22, xOri.e32);
        const Asura_AVector3 xAPos(xPos);
        Asura_AVector3 xAimDirection;
        GetAimDirection(xAimDirection);

        Asura_Vector_3 xScaledDirection(xOri.e13, xOri.e23, xOri.e33);
        xScaledDirection.y = 0.0f;
        xScaledDirection.Normalise();
        xScaledDirection *= 3.0f;

        Asura_Vector_3 xScaledAimDirection(xAimDirection);
        xScaledAimDirection.y = 0.0f;
        xScaledAimDirection.Normalise();
        xScaledAimDirection *= 3.0f;

        Asura_DebugLineRender::AddArrow(xPos, xPos + xScaledDirection, 0xFF00FF00, 0.1f, 0.1f);
        Asura_DebugLineRender::AddArrow(xPos, xPos + xScaledAimDirection, 0xFFFFFF00, 0.1f, 0.1f);
    }
}
