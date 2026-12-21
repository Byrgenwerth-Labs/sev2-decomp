#include "Actor/Sniper2_Actor_AnimationHandler.h"
#include "Actor/Sniper2_Actor_AnimStateData.h"
#include "Actor/Sniper2_Actor_FidgetAnimHandler.h"
#include "Animation/Asura_Animation.h"
#include "Animation/Asura_AnimationBlend.h"
#include "Animation/Asura_AnimationController_Animation.h"
#include "Animation/Asura_AnimationController_Group.h"
#include "Animation/Asura_Animation_System.h"
#include "Animation/Asura_Hierarchy.h"
#include "Animation/Sniper2_AnimationBlend.h"
#include "Animation/Sniper2_Animation_BodyRig.h"
#include "Blueprint/Asura_Blueprint.h"
#include "Blueprint/Asura_Blueprint_System.h"
#include "Camera/Asura_Camera.h"
#include "Core/Asura_Timers.h"
#include "Core/Sniper2_Game_Core.h"
#include "Debugging/Asura_Assert.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ClientEntity_Actor.h"
#include "Entity/PhysicalObject/Sniper2_ClientEntity_PhysicalObject.h"
#include "Entity/PhysicalObject/Moves/Asura_Movement_System.h"
#include "Entity/PhysicalObject/Moves/Sniper2_Moves.h"
#include "FacialAnimation/Asura_FacialAnimation_AnimationHandler.h"
#include "FacialAnimation/Asura_FacialAnimation_Face.h"
#include "FacialAnimation/Asura_FacialAnimation_FaceAnimation.h"
#include "FacialAnimation/Asura_FacialAnimation_System.h"
#include "Interface/Asura_CommandConsole.h"
#include "Network/Sniper2_Player.h"
#include "Rendering/Asura_Viewport.h"

// data: 0x01A39050
static const char *s_szRootStatesGroupName = "RootStatesGroup";
// data: 0x01A39054
static const char *s_szStatesGroupName = "StatesGroup";
// data: 0x01A39058
static const char *s_szRootFiringGroupName = "FiringGroup";
// data: 0x01A3905C
static const char *s_szRootWeaponGroupName = "WeaponGroup";
// data: 0x01A39060
static float dbg_fDeathAnimTweenDuration = 0.2f;
// data: 0x01A39064
static float dbg_fWeaponSwitchAnimsTweenDuration = 0.1f;
// data: 0x01E67A5C
static bool dvs_bRenderDebugInfo;
// data: 0x01A03D84
const unsigned int Sniper2_Actor_AnimationHandler::s_uNullDelta = 0x2370C850;
// data: 0x01E67A60
unsigned int Sniper2_Actor_AnimationHandler::s_uConsoleVarReferenceCount;






































// match: 0x016E2390
// Sniper2_Actor_AnimationHandler::SetDebugGuidToLocalPlayerGuid
bool Sniper2_Actor_AnimationHandler::SetDebugGuidToLocalPlayerGuid(bool bHelp)
{
    unsigned int uGuid;
    if (bHelp) {
        Asura_CommandConsole::Printf(L"Sniper2.Animation.SetDebugGuidToLocalPlayerGuid: Set guid to local player guid");
    } else {
        uGuid = Sniper2_Game_Core::GetPlayer() ? Sniper2_Game_Core::GetPlayer()->GetPuppetGuid() : 999u;
        Asura_Animation_System::SetPrintDebugInfoGuid(uGuid);
    }
    return true;
}


// match: 0x016E2440
// Sniper2_Actor_AnimationHandler::SetMoveForcedTweenTime
void Sniper2_Actor_AnimationHandler::SetMoveForcedTweenTime(float fTweenTime)
{
    m_xMoveNextAnimOverrideData.m_fTweenTime = fTweenTime;
    m_xMoveNextAnimOverrideData.m_uFlags = m_xMoveNextAnimOverrideData.m_uFlags | 2;
}
// match: 0x016E24A0
// Sniper2_Actor_AnimationHandler::SetMoveForcedSync
void Sniper2_Actor_AnimationHandler::SetMoveForcedSync(bool bSync)
{
    m_xMoveNextAnimOverrideData.m_bSync = bSync;
    m_xMoveNextAnimOverrideData.m_uFlags = m_xMoveNextAnimOverrideData.m_uFlags | 4;
}
// match: 0x016E2510
// Sniper2_Actor_AnimationHandler::SetMoveForcedRegion
void Sniper2_Actor_AnimationHandler::SetMoveForcedRegion(unsigned int uRegion)
{
    m_xMoveNextAnimOverrideData.m_uRegion = uRegion;
    m_xMoveNextAnimOverrideData.m_uFlags = m_xMoveNextAnimOverrideData.m_uFlags | 8;
}
// match: 0x016E2570
// Sniper2_Actor_AnimationHandler::GetHasMoveForcedData
bool Sniper2_Actor_AnimationHandler::GetHasMoveForcedData() const
{


    return m_xMoveNextAnimOverrideData.m_bSetTweenTimeOverride
        || m_xMoveNextAnimOverrideData.m_bSetSyncOverride
        || m_xMoveNextAnimOverrideData.m_bSetRegionOverride;
}



// match: 0x016E2600
// Sniper2_Actor_AnimationHandler::PlayAnimation
unsigned int Sniper2_Actor_AnimationHandler::PlayAnimation(const unsigned int uAnimFlags, const unsigned int uPriority, unsigned int uAnimHashID, Asura_AnimationBlend *pxBlend, Asura_AnimationController_Group *pxParentGroup, const float fParametricStartTime) const
{
    Asura_AnimationController_Animation *pxAnimation = NULL;

    const Asura_Hierarchy_Anim *pxHierarchyAnim = Asura_Animation_System::GetAnimByHash(uAnimHashID);
    if (pxHierarchyAnim != NULL) {

        const char *szAnimName = pxHierarchyAnim->GetName();





        pxAnimation = m_pxAnimation->CreateControllerAnimation(pxHierarchyAnim->GetHashID(), uAnimFlags, uPriority, uAnimHashID, pxBlend, pxParentGroup);
        if (pxAnimation != NULL) {
            pxAnimation->SetName(szAnimName);
        }
    } else {
        
        pxAnimation = m_pxAnimation->CreateControllerAnimation(uAnimFlags, uPriority, uAnimHashID, pxBlend, pxParentGroup);
    }




    Asura_FacialAnimation_AnimationHandler *pxFacialAnimationHandler = Asura_FacialAnimation_System::FindAnimationHandler(m_uOwnerGuid);


    if (pxFacialAnimationHandler != NULL) {

        Asura_FacialAnimation_FaceAnimation *pxFaceAnimation = Asura_FacialAnimation_System::FindFaceAnimation(uAnimHashID);

        if (pxFaceAnimation != NULL) {

            pxFacialAnimationHandler->PlayFaceAnimation(uAnimHashID, false);
        }
    }


    if (pxAnimation != NULL) {

        pxAnimation->SetParametricTimer(fParametricStartTime, true);
        if (pxAnimation->GetAnimation()) {

            pxAnimation->Play();
            return pxAnimation->GetControllerHash();

        } else {

            m_pxAnimation->DestroyController(pxAnimation->GetControllerHash());
            return 0u;
        }

    } else {

        ASURA_ASSERTF(false, "Unable to create animation with hash ID 0x%08X", uAnimHashID);
        return 0u;
    }
}































// match: 0x016E2830
// Sniper2_Actor_AnimationHandler::Sniper2_Actor_AnimationHandler
Sniper2_Actor_AnimationHandler::Sniper2_Actor_AnimationHandler(Sniper2_ClientEntity_Actor &xOwner)
    : m_pxAnimation(NULL), m_pxBodyRig(NULL), m_pxFidgetAnimHandler(NULL), m_uOwnerGuid(xOwner.GetGuid()), m_xOwnerActor(xOwner), m_uSkinHash(0u), m_uRootStatesGroupHash(0u), m_uStatesGroupHash(0u), m_uRootFiringGroupHash(0u), m_uRootWeaponGroupHash(0u), m_uWeaponActionGroupHash(0u), m_uWeaponActionGroupWeaponHash(0u), m_uThrowGroupHash(0u), m_uRootLegsFlinchGroupHash(0u), m_uRootArmsFlinchGroupHash(0u), m_uRootTorsoFlinchGroupHash(0u), m_uTweenAACGHash(0u), m_uCurrentExtendWeaponAnimHashID(0u), m_uCurrentRetractWeaponAnimHashID(0u), m_uCurrentPermanentWeaponAnimHashID(0u), m_uDeathAnimController(0u), m_fRagdollFlagParametric(1.0f), m_uFlags(0u)
{

    if (Sniper2_Actor_AnimationHandler::s_uConsoleVarReferenceCount == 0u) {


        Asura_CommandConsole::AddVar(L"Sniper2.States.RenderPlayerDebugInfo", &dvs_bRenderDebugInfo);
    }

    Sniper2_Actor_AnimationHandler::s_uConsoleVarReferenceCount = Sniper2_Actor_AnimationHandler::s_uConsoleVarReferenceCount + 1;

}






// match: 0x016E2CD0
// Sniper2_Actor_AnimationHandler::~Sniper2_Actor_AnimationHandler
Sniper2_Actor_AnimationHandler::~Sniper2_Actor_AnimationHandler()
{

    Sniper2_Actor_AnimationHandler::s_uConsoleVarReferenceCount = Sniper2_Actor_AnimationHandler::s_uConsoleVarReferenceCount - 1;
    if (Sniper2_Actor_AnimationHandler::s_uConsoleVarReferenceCount == 0u) {


        Asura_CommandConsole::RemoveVar(L"Sniper2.States.RenderPlayerDebugInfo", false);
    }


}

// match: 0x016E2D50
// stop: CRC relocation CRC 0x4432174C vs 0x996F00CF: bytes and lines exact; target has 2 more ucIgnore scope ordinals per ASURA_ASSERTF expansion (scope 19 vs 21 for the 2nd, 29 vs 33 the 3rd, 114 vs 118 the 10th)
void Sniper2_Actor_AnimationHandler::Initialise()
{
    Asura_Blueprint *pxBlueprint = m_xOwnerActor.GetBlueprint();

    if (pxBlueprint == NULL) {

        ASURA_ASSERTF(false, "Cannot find the blueprint for actor %d - initialisation failed.", m_uOwnerGuid);

        return;
    }
    UpdateSkin();
    if (m_pxAnimation == NULL) {

        ASURA_ASSERTF(false, "No animation created for actor with guid %d. Initialisation failed, are any skins set in its blueprint?", m_xOwnerActor.GetGuid());

        return;
    }

    m_pxAnimation->SetParentEntity(m_uOwnerGuid);

    m_xOwnerActor.GetAnimProjectData().SetAnimation(m_pxAnimation);
    m_xOwnerActor.GetSkinInstance().SetAnimationPointer(m_pxAnimation);

    Asura_AnimationBlend *pxRootStatesGroupBlend = new Asura_AnimationBlend(1.0f);
    Asura_AnimationBlend *pxWeaponGroupBlend = new Asura_AnimationBlend(1.0f);

    Asura_AnimationBlend *pxFiringGroupBlend = new Sniper2_AnimationBlend_TweenInUseGroup(0.0f, false, true, false, true);

    ASURA_ASSERT(m_uRootStatesGroupHash == ASURA_HASH_ID_UNSET, "Already got a state root group?  Shouldn't have one.");
    ASURA_ASSERT(m_uRootFiringGroupHash == ASURA_HASH_ID_UNSET, "Already got a firing root group?  Shouldn't have one.");
    ASURA_ASSERT(m_uRootWeaponGroupHash == ASURA_HASH_ID_UNSET, "Already got a weapon root group?  Shouldn't have one.");




    Asura_AnimationController_Group *pxRootStatesGroup = m_pxAnimation->CreateControllerGroup(0x571C179B, 0x10001, 0x30000, pxRootStatesGroupBlend, NULL);



    Asura_AnimationController_Group *pxRootFiringGroup = m_pxAnimation->CreateControllerGroup(0x97A508EC, 0x10001, 0x14000, pxFiringGroupBlend, NULL);





    Asura_AnimationController_Group *pxRootWeaponGroup = m_pxAnimation->CreateControllerGroup(0xE92425E3, 0x50001, 12288u, pxWeaponGroupBlend, NULL);

    ASURA_ASSERT(pxRootStatesGroup, "Did not create root states animation group");
    if (pxRootStatesGroup == NULL) {

        delete pxRootStatesGroupBlend;

    } else {

        m_uRootStatesGroupHash = pxRootStatesGroup->GetControllerHash();

        pxRootStatesGroup->SetName(s_szRootStatesGroupName);


        Asura_AnimationBlend *pxStatesGroupBlend = new Asura_AnimationBlend(1.0f);

        ASURA_ASSERT(m_uStatesGroupHash == ASURA_HASH_ID_UNSET, "Already got a state group?  Shouldn't have one.");




        Asura_AnimationController_Group *pxStatesGroup = m_pxAnimation->CreateControllerGroup(0x7CED99BD, 3u, 0x30000, pxStatesGroupBlend, pxRootStatesGroup);

        ASURA_ASSERT(pxStatesGroup, "Did not create states animation group");
        if (pxStatesGroup == NULL) {

            delete pxStatesGroupBlend;

        } else {

            m_uStatesGroupHash = pxRootStatesGroup->GetControllerHash();

            pxStatesGroup->SetName(s_szStatesGroupName);
        }

    }

    ASURA_ASSERT(pxRootFiringGroup, "Did not create root human firing animation group");
    if (pxRootFiringGroup == NULL) {

        delete pxFiringGroupBlend;

    } else {

        m_uRootFiringGroupHash = pxRootFiringGroup->GetControllerHash();

        pxRootFiringGroup->SetName(s_szRootFiringGroupName);
    }


    ASURA_ASSERT(pxRootWeaponGroup, "Did not create root human weapons animation group");
    if (pxRootWeaponGroup == NULL) {

        delete pxWeaponGroupBlend;

        return;
    }
    m_uRootWeaponGroupHash = pxRootWeaponGroup->GetControllerHash();

    pxRootWeaponGroup->SetName(s_szRootWeaponGroupName);


    Asura_AnimationBlend *pxNullBlend = new Asura_AnimationBlend(1.0f, false);
    pxNullBlend->SetDeltasUseBlends(true);

    unsigned int uNullID = PlayAnimation(5u, 0x10000, 0x2370C850, pxNullBlend, pxRootWeaponGroup, 0.0f);
    Asura_AnimationController_Animation *pxAACA = m_pxAnimation->GetControllerAnimationFromHash(uNullID);
    if (pxAACA != NULL) {

        pxAACA->Stop();
    }




}
// match: 0x016E3880
// Sniper2_Actor_AnimationHandler::Shutdown
void Sniper2_Actor_AnimationHandler::Shutdown()
{
    Asura_Movement_System *pxMS;
    pxMS = m_xOwnerActor.GetMovementSystem();
    if (pxMS != NULL) {

        pxMS->Reset();
    }

    if (m_pxFidgetAnimHandler != NULL) {

        delete m_pxFidgetAnimHandler;
        m_pxFidgetAnimHandler = NULL;
    }

    if (m_xOwnerActor.GetParentGuid() != ASURA_GUID_UNREGISTERED) {

        const float fServerTime = Asura_Timers::GetServerAbsoluteTime();

        m_xOwnerActor.UnlinkFromParent(fServerTime);
    }

    m_pxAnimation = NULL;

    m_xOwnerActor.GetSkinInstance().SetAnimationPointer(NULL);

    m_uRootStatesGroupHash = 0u;
    m_uStatesGroupHash = 0u;
    m_uRootFiringGroupHash = 0u;
    m_uRootWeaponGroupHash = 0u;
    m_uRootLegsFlinchGroupHash = 0u;
    m_uRootArmsFlinchGroupHash = 0u;
    m_uRootTorsoFlinchGroupHash = 0u;
    m_uTweenAACGHash = 0u;
}
// match: 0x016E3AF0
// Sniper2_Actor_AnimationHandler::Reset
void Sniper2_Actor_AnimationHandler::Reset()
{
    m_uDeathAnimController = 0u;
}
// match: 0x016E3B40
// Sniper2_Actor_AnimationHandler::Update
void Sniper2_Actor_AnimationHandler::Update()
{
    if (m_pxBodyRig != NULL) {
        m_pxBodyRig->Update();
    }
    if (m_pxFidgetAnimHandler != NULL) {
        m_pxFidgetAnimHandler->Update();
    }
    m_uFlags = m_uFlags | 2;
}









// match: 0x016E3BF0
// Sniper2_Actor_AnimationHandler::UpdateFidgetHandler
void Sniper2_Actor_AnimationHandler::UpdateFidgetHandler()
{

    if (m_pxFidgetAnimHandler != NULL) {

        m_pxFidgetAnimHandler->Update();
    }
}





// match: 0x016E3C70
// Sniper2_Actor_AnimationHandler::Render
void Sniper2_Actor_AnimationHandler::Render() const
{
}


// match: 0x016E3CB0
// Sniper2_Actor_AnimationHandler::RenderDebugInfo
void Sniper2_Actor_AnimationHandler::RenderDebugInfo()
{
    if (dvs_bRenderDebugInfo) {
        Asura_Vector_3 xOutputPos;
        if (Sniper2_Game_Core::IsLocalPlayer(m_xOwnerActor.GetGuid())) {
            xOutputPos = Asura_Vector_3((float)Asura_Viewport::GetWidth() * 0.5f, (float)Asura_Viewport::GetHeight() * 0.800000012f, 0.0f);
        } else {
            xOutputPos = m_xOwnerActor.GetCurrentPosition();
            Asura_Camera::ProjectWorldCoordsToScreenSpace(xOutputPos, true);
            xOutputPos.y = xOutputPos.y - 20.0f;
        }
        if (xOutputPos.z >= 0.0f) {
            RenderDebugInfo(xOutputPos);
        }
    }
}











// match: 0x016E3EC0
// Sniper2_Actor_AnimationHandler::GetCameraData
bool Sniper2_Actor_AnimationHandler::GetCameraData(Asura_Vector_3 &xPosition, Asura_Matrix_3x3 &xOrientation) const
{
    const Sniper2_ClientEntity_Actor *pxClient = Sniper2_ClientEntity_Actor::FindEntity(m_uOwnerGuid);
    const Asura_Vector_3 &xClientPosition = pxClient->GetCurrentPosition();
    const Asura_Matrix_3x3 &xClientOrientation = pxClient->GetCurrentOrientation();


    m_pxAnimation->SetPositionAndOrientation(xClientPosition, xClientOrientation);
    m_pxAnimation->Update(-1.0f, true);


    if (pxClient->GetMarkerLocationFromHash(0x2fbc62, &xPosition, &xOrientation, true, -1, 0)) {

        return true;

    } else {

        ASURA_ASSERT(false, "Cannot find marker-point to use for camera.");
        return false;
    }
}




// match: 0x016E4080
// Sniper2_Actor_AnimationHandler::PlayDeathAnimation
bool Sniper2_Actor_AnimationHandler::PlayDeathAnimation(unsigned int uDeathAnimID, bool bForceToRagdollPosition)
{
    if (uDeathAnimID == 0u) return true;
    if (m_pxAnimation == NULL) return false;

    Asura_AnimationBlend *pxBlend = bForceToRagdollPosition ? new Asura_AnimationBlend(1.0f) : new Asura_AnimationBlend_AnimatedTween(dbg_fDeathAnimTweenDuration, false);
    if (pxBlend == NULL) return false;

    const unsigned int uFlags = 0x1C00005;
    const unsigned int uPriority = 256u;

    Asura_AnimationController_Animation *pxDeathAnim = m_pxAnimation->CreateControllerAnimation(uDeathAnimID, uFlags, uPriority, uDeathAnimID, pxBlend, NULL);
    if (pxDeathAnim != NULL) {

        pxDeathAnim->Play();


        float fParametricPosition = 1.0f;
        if (pxDeathAnim->GetPositionOfFlagStart(0x80000000, fParametricPosition)) m_fRagdollFlagParametric = fParametricPosition;





        if (bForceToRagdollPosition) {

            pxDeathAnim->SetParametricTimer(m_fRagdollFlagParametric, true);
        }

        m_uDeathAnimController = pxDeathAnim->GetControllerHash();
        if (pxDeathAnim->GetAnimation()) {


            Asura_FacialAnimation_AnimationHandler *pxFacialAnimationHandler = Asura_FacialAnimation_System::FindAnimationHandler(m_uOwnerGuid);


            if (pxFacialAnimationHandler != NULL) {

                Asura_FacialAnimation_FaceAnimation *pxFaceAnimation = Asura_FacialAnimation_System::FindFaceAnimation(uDeathAnimID);

                if (pxFaceAnimation != NULL) {

                    pxFacialAnimationHandler->PlayFaceAnimation(uDeathAnimID, false);
                }
            }

            return true;
        }
    }
    return false;
}
// match: 0x016E4370
void Sniper2_Actor_AnimationHandler::CancelDeathAnimation()
{
    if (m_uDeathAnimController == 0u) return;
    if (m_pxAnimation == NULL) return;

    Asura_AnimationController_Animation *pxDeathAnim = m_pxAnimation->GetControllerAnimationFromHash(m_uDeathAnimController);
    if (pxDeathAnim != NULL) {

        pxDeathAnim->SetParametricEndTime(pxDeathAnim->GetParametricTimer());
        pxDeathAnim->SetParametricTargetTime(pxDeathAnim->GetParametricTimer());
        Asura_AnimationBlend_TweenOut *pxTweenOut = new Asura_AnimationBlend_TweenOut(0.200000003f);
        const Asura_AnimationBlend *pxOldBlend = pxDeathAnim->GetBlendToPreviousController();
        if (pxTweenOut != NULL && pxOldBlend != NULL) {

            pxTweenOut->SetWeight(pxOldBlend->GetBlendWeight());
        }

        pxDeathAnim->ReplaceBlendToPreviousController(pxTweenOut);

        m_uDeathAnimController = 0u;
    }
}

// match: 0x016E4500
// Sniper2_Actor_AnimationHandler::IsActivateAnimPlaying
bool Sniper2_Actor_AnimationHandler::IsActivateAnimPlaying() const
{
    const Asura_AnimationController_Animation *pxAACA;
    if (m_pxAnimation == NULL) {
        return false;
    }
    if (m_uCurrentExtendWeaponAnimHashID == 0u) {
        return false;
    } else {
        pxAACA = m_pxAnimation->GetControllerAnimationFromHash(m_uCurrentExtendWeaponAnimHashID);
        if (pxAACA == NULL) {
            return false;
        } else {
            return pxAACA->IsFinished() == 0;
        }
    }
}



// match: 0x016E45C0
// Sniper2_Actor_AnimationHandler::IsDeactivateAnimPlaying
bool Sniper2_Actor_AnimationHandler::IsDeactivateAnimPlaying() const
{
    const Asura_AnimationController_Animation *pxAACA;
    if (m_pxAnimation == NULL) {
        return false;
    }
    if (m_uCurrentRetractWeaponAnimHashID == 0u) {
        return false;
    } else {
        pxAACA = m_pxAnimation->GetControllerAnimationFromHash(m_uCurrentRetractWeaponAnimHashID);
        if (pxAACA == NULL) {
            return false;
        } else {
            return pxAACA->GetTimeUntilFinished() > dbg_fWeaponSwitchAnimsTweenDuration;
        }
    }
}



// match: 0x016E46B0
// Sniper2_Actor_AnimationHandler::IsDeathAnimPlaying
bool Sniper2_Actor_AnimationHandler::IsDeathAnimPlaying() const
{
    const Asura_AnimationController_Animation *pxAACA;
    if (m_pxAnimation == NULL) {
        return false;
    }
    if (m_uDeathAnimController == 0u) {
        return false;
    } else {
        pxAACA = m_pxAnimation->GetControllerAnimationFromHash(m_uDeathAnimController);
        if (pxAACA != NULL) {
            return pxAACA->IsFinished() == 0;
        } else {
            return false;
        }
    }
}



// match: 0x016E4770
// Sniper2_Actor_AnimationHandler::GetDeathAnimTimer
float Sniper2_Actor_AnimationHandler::GetDeathAnimTimer() const
{
    const Asura_AnimationController_Animation *pxAACA;
    if (m_pxAnimation == NULL) {
        return 0.0f;
    }
    if (m_uDeathAnimController == 0u) {
        return 0.0f;
    } else {
        pxAACA = m_pxAnimation->GetControllerAnimationFromHash(m_uDeathAnimController);
        if (pxAACA != NULL) {
            return pxAACA->GetParametricTimer();
        } else {
            return 0.0f;
        }
    }
}





// match: 0x016E4810
// Sniper2_Actor_AnimationHandler::RecreateStatesGroup
void Sniper2_Actor_AnimationHandler::RecreateStatesGroup(const float fTweenTime, const bool bSync, const bool bAnimatedTween)
{
    Asura_AnimationController_Group *pxRootGroup = m_pxAnimation->GetControllerGroupFromHash(m_uRootStatesGroupHash);

    if (pxRootGroup != NULL) {


        Asura_AnimationBlend_Tween *pxBlend = bAnimatedTween ? new Asura_AnimationBlend_AnimatedTween(fTweenTime, bSync)
                                                             : new Asura_AnimationBlend_Tween(fTweenTime, bSync);
        if (pxBlend != NULL && !bAnimatedTween) {



            pxBlend->SetPlayOnStateIn(true);
        }

        const unsigned int uFlags = 7u;


        Asura_AnimationController_Group *pxGroup = m_pxAnimation->CreateControllerGroup(0x7CED99BD, uFlags, 0x30000, pxBlend, pxRootGroup);

        ASURA_ASSERT(pxGroup, "Failed to recreate states animation group");
        if (pxGroup == NULL) {

            delete pxBlend;

        } else {

            m_uStatesGroupHash = pxGroup->GetControllerHash();

            pxGroup->SetName(s_szStatesGroupName);
        }


        m_uTweenAACGHash = 0u;
    }
}
// match: 0x016E4AD0
// Sniper2_Actor_AnimationHandler::GetCanUpdateAnimStateData
bool Sniper2_Actor_AnimationHandler::GetCanUpdateAnimStateData() const
{
    const Sniper2_Move *pxMove;
    if (m_xOwnerActor.IsControlledByBulletCam()) {
        return false;
    }
    if (m_xOwnerActor.IsMoveInProgress()) {
        pxMove = static_cast<const Sniper2_Move *>(m_xOwnerActor.GetMovementSystem()->GetCurrentMove());
        if (pxMove->GetPlayInMovementGroup()) {
            return false;
        }
    }
    return true;
}
