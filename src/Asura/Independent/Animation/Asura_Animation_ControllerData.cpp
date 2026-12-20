#include "Animation/Asura_Animation_ControllerData.h"

#include "Animation/Asura_Animation.h"
#include "Animation/Asura_Animation_BoneDataModifier.h"
#include "Animation/Asura_AnimationController.h"
#include "Animation/Asura_AnimationController_Animation.h"
#include "Animation/Asura_AnimationController_Group.h"
#include "Animation/Asura_Hierarchy.h"
#include "Animation/IK/Asura_Animation_IK_Solver.h"
#include "Camera/Asura_Camera.h"
#include "Core/Asura_Maths.h"
#include "Debugging/Asura_CPUProfile_Renderer.h"






















// match: 0x00B82030
// Asura_Animation_ControllerData::Asura_Animation_ControllerData
Asura_Animation_ControllerData::Asura_Animation_ControllerData()
    : m_pxRootControllerGroup(NULL),
      m_xControllerGroupContainer(4u, NULL),
      m_xControllerAnimationContainer(4u, NULL),
      m_iLastAnimFlagQueryData(0),
      m_uTimerUpdateStamp(1u),
      m_uBoneZeroUpdateStamp(0u),
      m_uBonesUpdateStamp(0u),
      m_uVelocityUpdateStamp(0u),
      m_uAnimFlagUpdateStamp(0u)
{
}
// match: 0x00B82100
Asura_Animation_ControllerData::~Asura_Animation_ControllerData()
{
    if (m_pxRootControllerGroup != NULL) {
        delete m_pxRootControllerGroup;
        m_pxRootControllerGroup = NULL;
    }


    ASURA_ASSERT(m_xControllerGroupContainer.IsEmpty(), "Failed to destroy all animation groups!");
    ASURA_ASSERT(m_xControllerAnimationContainer.IsEmpty(), "Failed to destory all animation controllers!");
}
// match: 0x00B822B0
// Asura_Animation_ControllerData::UpdateTimers
void Asura_Animation_ControllerData::UpdateTimers(const Asura_Animation * /*pxAnim*/, float fTime, bool bIgnoreTimerFrameStamp)
{
    if (GetRootControllerGroup().IsActive()) {
        GetRootControllerGroup().UpdateTimers(fTime, bIgnoreTimerFrameStamp);
        m_uTimerUpdateStamp++;
    }
}

// match: 0x00B82370
// Asura_Animation_ControllerData::UpdateBones
void Asura_Animation_ControllerData::UpdateBones(const Asura_Animation *pxAnim, Asura_Animation_ControllerData::Asura_AnimationLODLevel eLOD)
{
    if (!pxAnim->GetSkin(0u)) {
        return;
    }
    UpdateZerothBone(pxAnim);
    if (m_uBonesUpdateStamp != m_uTimerUpdateStamp) {
        UpdateBoneData(pxAnim, 1u, pxAnim->GetSkin(0u)->NumberOfBones - 1, eLOD);
        pxAnim->UpdateAttachmentLocations();
        m_uBonesUpdateStamp = m_uTimerUpdateStamp;
    }
}



// match: 0x00B82430
// Asura_Animation_ControllerData::UpdateZerothBone
void Asura_Animation_ControllerData::UpdateZerothBone(const Asura_Animation *pxAnim)
{
    if (m_uBoneZeroUpdateStamp != m_uTimerUpdateStamp) {
        if (m_pxRootControllerGroup->IsActive() && pxAnim->m_apxSkins[0] != NULL) {
            m_pxRootControllerGroup->TweenBoneData(*pxAnim->m_apxSkins[0], 0u, 0u, 0u, 1.0f, false, NULL);
        }
        m_uBoneZeroUpdateStamp = m_uTimerUpdateStamp;
    }
}

// match: 0x00B82500
// stop: relocation CRC only (bytes and referents exact; compiler-internal label/scope symbol numbering)
// Asura_Animation_ControllerData::UpdateBoneData
bool Asura_Animation_ControllerData::UpdateBoneData(const Asura_Animation *pxAnim, const unsigned int uFirstBone, const unsigned int uLastBone, Asura_Animation_ControllerData::Asura_AnimationLODLevel eLOD)
{
    if (uLastBone < uFirstBone) {
        return false;
    }



    ASURA_ASSERT(pxAnim->m_apxSkins[0], "UpdateBoneData() failed - NULL Skin pointer");
    if (pxAnim->m_apxSkins[0] == NULL) {
        return false;
    }



    ASURA_ASSERT(static_cast<int>(uLastBone) < pxAnim->m_apxSkins[0]->NumberOfBones, "");
    if (m_uBonesUpdateStamp == m_uTimerUpdateStamp) {
        return false;
    }

    unsigned int uLODLastBone = uLastBone;
    if (eLOD == ASURA_ANIMATION_USE_NORMAL_LOD) {
        float fScaledDistance = (pxAnim->GetCachedBoundingSphereCentre() - *Asura_Camera::GetPosition()).Magnitude();
        fScaledDistance *= Asura_Camera::GetVerticalFieldOfView();
        uLODLastBone = Asura_Maths::Min<unsigned int>(uLastBone, pxAnim->m_apxSkins[0]->GetMaxLODBoneForScale(fScaledDistance));
    } else if (eLOD == ASURA_ANIMATION_USE_LOWEST_LOD) {
        uLODLastBone = pxAnim->m_apxSkins[0]->GetBoneLODLevel(2u).m_iMaxBone;
    }

    if (Asura_CPUProfile_Renderer::IsDetailedEntityRender()) {
        Asura_CPUProfile_Renderer::SetName(31, "Entity Render - Update Bone Data");
        Asura_CPUProfile_Renderer::StartProfile(31);
    }

    if (m_pxRootControllerGroup->IsActive()) {
        m_pxRootControllerGroup->TweenBoneData(*pxAnim->m_apxSkins[0], uFirstBone, uLODLastBone, uLastBone, 1.0f, false, NULL);
    }

    m_uBonesUpdateStamp = m_uTimerUpdateStamp;

    Asura_ConstIterator_List<Asura_Collection_LinkedList<Asura_Animation_BoneDataModifier *>, Asura_Animation_BoneDataModifier *, Asura_CollectionNode_DoublyLinkedList_Base<Asura_Animation_BoneDataModifier *> > xIterator = pxAnim->m_xUpdateBoneDataList.BeginIteration();
    for (; xIterator.IsIterating(); xIterator.Next()) {
        Asura_Animation_BoneDataModifier *pxModifier = xIterator.GetData();
        if (pxModifier != NULL) {
            pxModifier->UpdateBoneData(uFirstBone, uLODLastBone);
        }
    }

    if (Asura_CPUProfile_Renderer::IsDetailedEntityRender()) {
        Asura_CPUProfile_Renderer::StopProfile(31);
    }

    if (Asura_CPUProfile_Renderer::IsDetailedEntityRender()) {
        Asura_CPUProfile_Renderer::SetName(30, "Entity Render - IK");
        Asura_CPUProfile_Renderer::StartProfile(30);
    }

    if (pxAnim->m_pxIKSolver != NULL && pxAnim->m_bDoIKUpdates && eLOD != ASURA_ANIMATION_USE_LOWEST_LOD && uLastBone == static_cast<unsigned int>(pxAnim->m_apxSkins[0]->NumberOfBones - 1) && pxAnim->m_uIKUpdateStamp != m_uTimerUpdateStamp) {
        pxAnim->m_uIKUpdateStamp = m_uTimerUpdateStamp;
        pxAnim->m_pxIKSolver->UpdateBones(*pxAnim, m_pxRootControllerGroup->GetTweenStore());
    }

    if (Asura_CPUProfile_Renderer::IsDetailedEntityRender()) {
        Asura_CPUProfile_Renderer::StopProfile(30);
    }

    return true;
}
























// match: 0x00B82A40
// Asura_Animation_ControllerData::UpdateVelocities
void Asura_Animation_ControllerData::UpdateVelocities(const Asura_Animation *pxAnim)
{
    if (m_uVelocityUpdateStamp != m_uTimerUpdateStamp) {
        m_uVelocityUpdateStamp = m_uTimerUpdateStamp;
        if (GetRootControllerGroup().IsActive()) {



            ASURA_ASSERT(pxAnim->m_apxSkins[0], "UpdateBoundingBox() failed - NULL Skin pointer");
            if (pxAnim->m_apxSkins[0] != NULL) {
                UpdateZerothBone(pxAnim);
                GetRootControllerGroup().TweenVelocity(*pxAnim->m_apxSkins[0], 1.0f, false, false, NULL);
            }
        }
    }
}



















// match: 0x00B82BA0
// Asura_Animation_ControllerData::CreateControllerGroup
Asura_AnimationController_Group *Asura_Animation_ControllerData::CreateControllerGroup(const unsigned int uControllerHash, const unsigned int uInitialFlags, const unsigned int uPriority, Asura_AnimationBlend *pxBlend, Asura_AnimationController_Group *pxParentGroup, Asura_Animation *pxParentAnim)
{
    unsigned int uFinalHash = uControllerHash;
    bool bFoundValidGroupHash = false;
    if (uInitialFlags & 4) {
        do {
            if (uFinalHash != 0u) {
                bFoundValidGroupHash = !m_xControllerGroupContainer.Contains(uFinalHash);
            }
            if (!bFoundValidGroupHash) {
                uFinalHash++;
            }
        } while (!bFoundValidGroupHash);
    } else if (uControllerHash == 0u) {










        ASURA_ASSERT(false, "Must specify a valid hash-ID when creating animation-controller groups.");
        return NULL;
    } else {
        bFoundValidGroupHash = !m_xControllerGroupContainer.Contains(uFinalHash);
    }

    if (pxParentGroup == NULL) {
        pxParentGroup = m_pxRootControllerGroup;
    }

    if (!bFoundValidGroupHash) {







        ASURA_ASSERT(false, "Cannot create a new group - we already have one with the specified hash-ID.");
        return NULL;
    } else {


        Asura_AnimationController_Group *pxNewGroup = new Asura_AnimationController_Group(uFinalHash, uInitialFlags, uPriority, pxParentGroup);
        pxNewGroup->SetAsuraAnimation(pxParentAnim);

        if (!m_xControllerGroupContainer.Insert(uFinalHash, pxNewGroup)) {

            ASURA_ASSERT(false, "Failed to add new group to store.");
            delete pxNewGroup;
            return NULL;
        }

        if (pxParentGroup != NULL) {
            pxParentGroup->AddChildController(*pxNewGroup, pxBlend);
        }

        return pxNewGroup;
    }
}

























// match: 0x00B82F00
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
// Asura_Animation_ControllerData::CreateControllerAnimation
Asura_AnimationController_Animation *Asura_Animation_ControllerData::CreateControllerAnimation(const unsigned int uControllerHash, const unsigned int uInitialFlags, const unsigned int uPriority, const unsigned int uAnimationHash, Asura_AnimationBlend *pxBlend, Asura_AnimationController_Group *pxParentGroup, Asura_Animation *pxParentAnim)
{
    unsigned int uFinalHash = uControllerHash;
    bool bFoundValidAnimHash = false;
    if (uInitialFlags & 4) {
        do {
            if (uFinalHash != 0u) {
                bFoundValidAnimHash = !m_xControllerAnimationContainer.Contains(uFinalHash);
            }
            if (!bFoundValidAnimHash) {
                uFinalHash++;
            }
        } while (!bFoundValidAnimHash);
    } else if (uControllerHash == 0u) {











        ASURA_ASSERT(false, "Must specify a valid hash-ID when creating animation-controller animations.");
        return NULL;
    } else {
        bFoundValidAnimHash = !m_xControllerAnimationContainer.Contains(uFinalHash);
    }

    if (pxParentGroup == NULL) {
        pxParentGroup = m_pxRootControllerGroup;
    }

    if (!bFoundValidAnimHash) {







        ASURA_ASSERTF(false, "Cannot create a new animation - we already have one with the specified hash-ID (0x%x).", uControllerHash);
        return NULL;
    } else {


        Asura_AnimationController_Animation *pxNewAnimation = new Asura_AnimationController_Animation(uFinalHash, uInitialFlags, uPriority, uAnimationHash);
        pxNewAnimation->SetAsuraAnimation(pxParentAnim);

        if (!m_xControllerAnimationContainer.Insert(uFinalHash, pxNewAnimation)) {

            ASURA_ASSERT(false, "Failed to add new animation to store.");
            delete pxNewAnimation;
            return NULL;
        }

        pxParentGroup->AddChildController(*pxNewAnimation, pxBlend);
        pxNewAnimation->InitialiseBoneReferenceTable(pxParentAnim->GetSkin(0u));

        return pxNewAnimation;
    }
}



















// match: 0x00B83290
// Asura_Animation_ControllerData::CreateControllerAnimation
Asura_AnimationController_Animation *Asura_Animation_ControllerData::CreateControllerAnimation(const unsigned int uInitialFlags, const unsigned int uPriority, const unsigned int uAnimationHash, Asura_AnimationBlend *pxBlend, Asura_AnimationController_Group *pxParentGroup, Asura_Animation *pxParentAnim)
{
    const unsigned int uControllerHash = (uAnimationHash == 0u) ? 0xC1FF0752u : uAnimationHash;
    const unsigned int uModifiedFlags = uInitialFlags | 4;
    return CreateControllerAnimation(uControllerHash, uModifiedFlags, uPriority, uAnimationHash, pxBlend, pxParentGroup, pxParentAnim);
}











// match: 0x00B83340
// Asura_Animation_ControllerData::CreateControllerAnimationFromCurrentPose
Asura_AnimationController_RuntimeGeneratedAnimation *Asura_Animation_ControllerData::CreateControllerAnimationFromCurrentPose(const unsigned int uControllerHash, const unsigned int uInitialFlags, const unsigned int uPriority, Asura_AnimationBlend *pxBlend, Asura_Animation &xParentAnim, Asura_Vector_3 *pxCompassPositionOut, Asura_Quat *pxCompassOrientationOut, const Asura_AnimationFromPose_RootPosAndOriFunctor *pxPosAndOriFunctor, Asura_AnimationController_Group *pxParentGroup)
{
    unsigned int uFinalHash = uControllerHash;
    bool bFoundValidControllerHash = false;
    if (uInitialFlags & 4) {
        do {
            if (uFinalHash != 0u) {
                bFoundValidControllerHash = !m_xControllerAnimationContainer.Contains(uFinalHash);
            }
            if (!bFoundValidControllerHash) {
                uFinalHash++;
            }
        } while (!bFoundValidControllerHash);
    } else if (uControllerHash == 0u) {











        ASURA_ASSERT(false, "Must specify a valid hash-ID when creating animation-controller animations.");
        return NULL;
    } else {
        bFoundValidControllerHash = !m_xControllerAnimationContainer.Contains(uFinalHash);
    }

    if (pxParentGroup == NULL) {
        pxParentGroup = m_pxRootControllerGroup;
    }

    if (!bFoundValidControllerHash) {







        ASURA_ASSERTF(false, "Cannot create a new animation - we already have one with the specified hash-ID (0x%x).", uControllerHash);
        return NULL;
    } else {



        Asura_AnimationController_RuntimeGeneratedAnimation *pxNewAnimation = new Asura_AnimationController_RuntimeGeneratedAnimation(uFinalHash, uInitialFlags, uPriority);
        pxNewAnimation->SetAsuraAnimation(&xParentAnim);
        Asura_Vector_3 xCompassPosition;
        Asura_Quat xCompassOrientation;
        const Asura_Hierarchy_Tween &xTweenStore = m_pxRootControllerGroup->GetTweenStore();
        pxNewAnimation->GenerateAnimationFromTweenStore(xTweenStore, xParentAnim, xCompassPosition, xCompassOrientation, pxPosAndOriFunctor, "Stored Pose");

        if (!m_xControllerAnimationContainer.Insert(uFinalHash, pxNewAnimation)) {






            ASURA_ASSERT(false, "Failed to add new animation to store.");
            delete pxNewAnimation;
            return NULL;
        }

        if (pxCompassPositionOut != NULL) {
            *pxCompassPositionOut = xCompassPosition;
        }
        if (pxCompassOrientationOut != NULL) {
            *pxCompassOrientationOut = xCompassOrientation;
        }

        pxParentGroup->AddChildController(*pxNewAnimation, pxBlend);

        return pxNewAnimation;
    }
}





















// match: 0x00B837B0
// stop: relocation CRC only (bytes and referents exact; compiler-internal label/scope symbol numbering)
// Asura_Animation_ControllerData::SetControllerAnimationID
bool Asura_Animation_ControllerData::SetControllerAnimationID(const unsigned int uOldID, const unsigned int uNewID)
{
    Asura_AnimationController_Animation *pxAnimCtrl = GetControllerAnimationFromHash(uOldID);
    if (pxAnimCtrl != NULL) {
        if (!m_xControllerAnimationContainer.Contains(uNewID)) {
            ControllerAnimationContainer::Iterator xInsertionIt = m_xControllerAnimationContainer.InsertReturningIterator(uNewID, pxAnimCtrl);
            if (!xInsertionIt.IsValid()) {
                return false;
            }
            if (!m_xControllerAnimationContainer.Erase(uOldID)) {
                m_xControllerAnimationContainer.Erase(xInsertionIt);
                return false;
            }
            pxAnimCtrl->SetControllerHash(uNewID);
            return true;
        }
    }
    return false;
}








// match: 0x00B839D0
// Asura_Animation_ControllerData::DestroyController
bool Asura_Animation_ControllerData::DestroyController(const unsigned int uControllerHash)
{
    ControllerGroupContainer::Iterator xGroupIt = m_xControllerGroupContainer.FindIterator(uControllerHash);
    Asura_AnimationController_Group *pxGroup = xGroupIt.IsValid() ? xGroupIt.GetData() : NULL;
    if (pxGroup == NULL) {
        ControllerAnimationContainer::Iterator xAnimIt = m_xControllerAnimationContainer.FindIterator(uControllerHash);
        Asura_AnimationController_Animation *pxAnimation = xAnimIt.IsValid() ? xAnimIt.GetData() : NULL;
        if (pxAnimation == NULL) {






            ASURA_ASSERTF(false, "Cannot find specified controller (0x%08x) to be destroyed.", uControllerHash);
            return false;
        } else {
            ControllerGroupContainer::Iterator xParentGroupIt = m_xControllerGroupContainer.FindIterator(pxAnimation->GetParentControllerHash());
            Asura_AnimationController_Group *pxParentGroup = xParentGroupIt.IsValid() ? xParentGroupIt.GetData() : m_pxRootControllerGroup;
            if (pxParentGroup == NULL) {
















                ASURA_ASSERT(false, "Cannot find parent group-controller to remove controller from.");
                return false;
            } else {
                if (pxParentGroup->DestroyChildController(pxAnimation)) {
                    return true;
                } else {





                    ASURA_ASSERT(false, "Failed to destroy child controller.");
                    return false;
                }
            }
        }
    } else {
        ControllerGroupContainer::Iterator xParentGroupIt = m_xControllerGroupContainer.FindIterator(pxGroup->GetParentControllerHash());
        Asura_AnimationController_Group *pxParentGroup = xParentGroupIt.IsValid() ? xParentGroupIt.GetData() : m_pxRootControllerGroup;
        if (pxParentGroup == NULL) {
















            ASURA_ASSERT(false, "Cannot find parent group-controller to remove controller from.");
            return false;
        } else {
            if (pxParentGroup->DestroyChildController(pxGroup)) {
                return true;
            } else {





                ASURA_ASSERT(false, "Failed to destroy child controller.");
                return false;
            }
        }
    }
}

// match: 0x00B83F10
// Asura_Animation_ControllerData::TraverseControllerAnimations
void Asura_Animation_ControllerData::TraverseControllerAnimations(bool (__cdecl *pfnTraverse)(unsigned int, Asura_AnimationController_Animation *, void *), void *pUserData)
{
    ControllerAnimationContainer::Iterator xIt = m_xControllerAnimationContainer.BeginIteration();
    while (!xIt.IsDone()) {
        if (!pfnTraverse(xIt.GetKey(), xIt.GetData(), pUserData)) {
            return;
        }
        xIt.Next();
    }
}
// match: 0x00B84000
// Asura_Animation_ControllerData::TraverseControllerGroups
void Asura_Animation_ControllerData::TraverseControllerGroups(bool (__cdecl *pfnTraverse)(unsigned int, Asura_AnimationController_Group *, void *), void *pUserData)
{
    ControllerGroupContainer::Iterator xIt = m_xControllerGroupContainer.BeginIteration();
    while (!xIt.IsDone()) {
        if (!pfnTraverse(xIt.GetKey(), xIt.GetData(), pUserData)) {
            return;
        }
        xIt.Next();
    }
}


// match: 0x00B840F0
// Asura_Animation_ControllerData::UpdateAnimFlags
void Asura_Animation_ControllerData::UpdateAnimFlags(const Asura_Animation * /*pxAnim*/)
{
    if (GetRootControllerGroup().IsActive()) {
        int iCulmulativeFlags = 0;
        void *pvCulmulativeFlags = &iCulmulativeFlags;
        ControllerAnimationContainer::ConstIterator xIt(m_xControllerAnimationContainer.BeginIteration());
        while (!xIt.IsDone()) {
            if (!GetFlagsForLastFrame_Traverse(xIt.GetKey(), xIt.GetData(), pvCulmulativeFlags)) {
                break;
            }
            xIt.Next();
        }
        m_iLastAnimFlagQueryData = iCulmulativeFlags;
    } else {
        m_iLastAnimFlagQueryData = 0;
    }

    m_uAnimFlagUpdateStamp = m_uTimerUpdateStamp;
}


















// match: 0x00B84260
// Asura_Animation_ControllerData::GetFlagsForLastFrame_Traverse
bool Asura_Animation_ControllerData::GetFlagsForLastFrame_Traverse(unsigned int /*uHash*/, const Asura_AnimationController_Animation *pxAnimation, void *pvCulmulativeFlags)
{
    if (pxAnimation != NULL) {
        if (pxAnimation->IsActive()) {
            int *piCulmulativeFlags = static_cast<int *>(pvCulmulativeFlags);
            *piCulmulativeFlags |= pxAnimation->GetFlagsForLastFrame();
        }
    }
    return true;
}
