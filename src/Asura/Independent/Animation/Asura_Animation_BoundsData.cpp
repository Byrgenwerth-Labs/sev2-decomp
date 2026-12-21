#include "Animation/Asura_Animation_BoundsData.h"
#include "Animation/Asura_Animation.h"
#include "Animation/Asura_AnimationAttachment.h"
#include "Animation/Asura_AnimationController_Group.h"
#include "Animation/Asura_Hierarchy.h"
#include "Animation/Asura_Hierarchy_Tween.h"
#include "Animation/IK/Asura_Animation_IK_Solver.h"
#include "Debugging/Asura_CPUProfile_Renderer.h"
#include "Debugging/Asura_Assert.h"






























// match: 0x00B804B0
Asura_Animation_BoundsData::Asura_Animation_BoundsData()
    : m_xBSCentre(Asura_Maths::ZeroVector3)
{
    m_fTightBSRadius = -1.0f;
    m_fCoarseBSRadius = -1.0f;
    m_uBoundingBoxUpdateStamp = 0u;
    m_uCoarseBoundingSphereBBUpdateStamp = 0u;
    m_uCoarseBoundingSpherePosnUpdateStamp = 0u;
    m_uTightBoundingSphereUpdateStamp = 0u;
    m_xObjectSpaceBB.Zero();
}
// match: 0x00B80570
// stop: temp layout: $T wrap shifts 3 temporary slots (tool BLOCKED: no room above)
void Asura_Animation_BoundsData::UpdateCoarseBoundingSphere(const Asura_Animation *pxAnim)
{
    if (Asura_CPUProfile_Renderer::IsDetailedEntityRender()) {
        Asura_CPUProfile_Renderer::SetName(34, "Entity Render - Update Bounding Spheres");
        Asura_CPUProfile_Renderer::StartProfile(34);
    }

    UpdateBoundingBox(pxAnim);

    if (m_uCoarseBoundingSphereBBUpdateStamp != m_uBoundingBoxUpdateStamp ||
        m_uCoarseBoundingSpherePosnUpdateStamp != pxAnim->GetPositionUpdateStamp()) {
        m_uCoarseBoundingSphereBBUpdateStamp = m_uBoundingBoxUpdateStamp;
        m_uCoarseBoundingSpherePosnUpdateStamp = pxAnim->GetPositionUpdateStamp();
        m_fCoarseBSRadius = m_xObjectSpaceBB.CalculateRadius();
        m_xBSCentre = m_xObjectSpaceBB.CalculateCentre();
        m_xBSCentre = m_xBSCentre * pxAnim->GetOrientation() + pxAnim->GetPosition();
        pxAnim->UpdateAttachmentLocations();

        const Asura_AnimationAttachment *pxAttachment = pxAnim->GetFirstAttachment();
        while (pxAttachment != NULL) {
            pxAttachment->UpdateCoarseBoundingSphere(m_xBSCentre, m_fCoarseBSRadius);
            pxAttachment = pxAttachment->GetNextAttachment();
        }
    }

    if (Asura_CPUProfile_Renderer::IsDetailedEntityRender()) {
        Asura_CPUProfile_Renderer::StopProfile(34);
    }
}
// match: 0x00B80920
void Asura_Animation_BoundsData::UpdateTightBoundingSphere(const Asura_Animation *pxAnim)
{
    pxAnim->m_xControllerData.UpdateBones(pxAnim, Asura_Animation_ControllerData::ASURA_ANIMATION_USE_NORMAL_LOD);

    if (Asura_CPUProfile_Renderer::IsDetailedEntityRender()) {
        Asura_CPUProfile_Renderer::SetName(34, "Entity Render - Update Bounding Spheres");
        Asura_CPUProfile_Renderer::StartProfile(34);
    }

    if (m_uTightBoundingSphereUpdateStamp != pxAnim->m_xControllerData.GetBonesUpdateStamp()) {
        m_uTightBoundingSphereUpdateStamp = pxAnim->m_xControllerData.GetBonesUpdateStamp();

        if (pxAnim->m_apxSkins[0] != NULL && pxAnim->m_apxSkins[0]->m_pxSectionBoundingBoxData != NULL) {
            const unsigned int uNumBones = pxAnim->m_apxSkins[0]->NumberOfBones;
            unsigned int uNumBoneBBsUsed = 0u;
            UpdateBoundingBox(pxAnim);
            const Asura_Animation_ModelSpaceTransforms &xTransforms = pxAnim->GetModelSpaceTransforms();
            Asura_Vector_3 xNewBSCentre = m_xObjectSpaceBB.CalculateCentre();
            xNewBSCentre = xNewBSCentre * pxAnim->GetOrientation() + pxAnim->GetPosition();
            Asura_AVector4 xNewBSCentre4 = xTransforms.GetInverseBaseTransform().Apply(Asura_AVector4(xNewBSCentre, 1.0f));
            m_fTightBSRadius = 0.0f;

            for (unsigned int uBone = 0u; uBone < uNumBones; ++uBone) {
                const Asura_Bounding_Box *pxBoneBB = pxAnim->GetBoneBB(uBone);
                if (pxBoneBB != NULL) {
                    Asura_AMatrix4x4 xInverseBoneTransform;
                    xTransforms.GetBoneTransform(uBone).InvertOrthogonal(xInverseBoneTransform);

                    Asura_AVector4 xBSCentreInBoneSpace4 = xInverseBoneTransform.Apply(xNewBSCentre4);
                    Asura_Vector_3 xBSCentreInBoneSpace(xBSCentreInBoneSpace4.GetX(), xBSCentreInBoneSpace4.GetY(), xBSCentreInBoneSpace4.GetZ());
                    Asura_Vector_3 xBoneCentre = pxBoneBB->CalculateCentre();
                    Asura_Vector_3 xCorner = pxBoneBB->CalculateExtents() * 0.5f;
                    if (xBSCentreInBoneSpace.x > xBoneCentre.x) {
                        xCorner.x = -xCorner.x;
                    }
                    if (xBSCentreInBoneSpace.y > xBoneCentre.y) {
                        xCorner.y = -xCorner.y;
                    }
                    if (xBSCentreInBoneSpace.z > xBoneCentre.z) {
                        xCorner.z = -xCorner.z;
                    }
                    Asura_Vector_3 xBSCentreToBBCorner = xBSCentreInBoneSpace - (xBoneCentre + xCorner);
                    const float fDistance = xBSCentreToBBCorner.Magnitude();
                    m_fTightBSRadius = Asura_Maths::Max<float>(m_fTightBSRadius, fDistance);
                    ++uNumBoneBBsUsed;
                }
            }

            if (uNumBoneBBsUsed == 0u) {
                m_fTightBSRadius = m_xObjectSpaceBB.CalculateRadius();
            }

            const Asura_AnimationAttachment *pxAttachment = pxAnim->m_pxFirstAttachment;
            while (pxAttachment != NULL) {
                pxAttachment->UpdateTightBoundingSphere(xNewBSCentre, m_fTightBSRadius);
                pxAttachment = pxAttachment->GetNextAttachment();
            }

            m_xBSCentre = xNewBSCentre;
            m_fCoarseBSRadius = m_fTightBSRadius;
        }
    }

    if (Asura_CPUProfile_Renderer::IsDetailedEntityRender()) {
        Asura_CPUProfile_Renderer::StopProfile(34);
    }
}




























// match: 0x00B81B50
void Asura_Animation_BoundsData::UpdateBoundingBox(const Asura_Animation *pxAnim)
{
    pxAnim->m_xControllerData.UpdateZerothBone(pxAnim);

    if (m_uBoundingBoxUpdateStamp != pxAnim->m_xControllerData.GetBoneZeroUpdateStamp()) {
        m_uBoundingBoxUpdateStamp = pxAnim->m_xControllerData.GetBoneZeroUpdateStamp();

        if (pxAnim->GetRootControllerGroup().IsActive()) {
            ASURA_ASSERT(pxAnim->m_apxSkins[0], "UpdateBoundingBox() failed - NULL Skin pointer");
            if (pxAnim->m_apxSkins[0] != NULL) {
                Asura_Vector_3 xRestPoseBoneZeroPos(Asura_Maths::ZeroVector3);
                if (pxAnim->m_apxSkins[0]->BoneRestPose != NULL) {
                    xRestPoseBoneZeroPos = pxAnim->m_apxSkins[0]->BoneRestPose[0].Position;
                }
                Asura_Vector_3 xBoneZeroPos(Asura_Maths::ZeroVector3);
                pxAnim->GetTweenStore()->GetBoneData(0u).GetPosition(xBoneZeroPos);
                Asura_Vector_3 xBoneZeroDisp = xBoneZeroPos - xRestPoseBoneZeroPos;
                m_xObjectSpaceBB.Reset();

                for (unsigned int uSkinItr = 0u; uSkinItr < pxAnim->m_uSkinCount && uSkinItr < 3u && pxAnim->m_apxSkins[uSkinItr] != NULL; ++uSkinItr) {
                    Asura_Bounding_Box xSkinBB = pxAnim->m_apxSkins[uSkinItr]->GetBB();
                    xSkinBB.Displace(xBoneZeroDisp);
                    m_xObjectSpaceBB.Set(xSkinBB);
                }

                pxAnim->m_xControllerData.GetRootControllerGroup().TweenBoundingBox(m_xObjectSpaceBB);
            }
        }

        if (pxAnim->m_pxIKSolver != NULL && pxAnim->m_pxIKSolver->IsActive()) {
            const Asura_Vector_3 &xLastIKDisp = pxAnim->m_pxIKSolver->GetRootBoneDisplacement();
            m_xObjectSpaceBB.Displace(xLastIKDisp);
        }
    }
}
