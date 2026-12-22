#include "Animation/Asura_AnimationAttachment.h"
#include "SpecialFX/Asura_Corona_System.h"
#include "Core/Asura_Maths.h"
#include "SpecialFX/Pfx/Asura_PFX_System.h"
#include "Entity/Container/Asura_Container.h"
#include "Animation/Asura_Animation.h"
#include "Core/Asura_Mempool.h"
#include "Light/Asura_Photon.h"
#include "Entity/Container/Asura_Container_System.h"
#include "Core/Asura_PlatformMaths.h"
#include "Physics/Asura_Physics_Object.h"
#include "Animation/Asura_Animation_ControllerData.h"
#include "Core/Asura_HashedList.h"
#include "SpecialFX/Pfx/Asura_PFX_Enums.h"
#include "Physics/Constraints/Asura_Physics_Constraint_List.h"
#include "Entity/Container/Asura_ContainerState.h"
#include "Collections/Deprecated/Asura_FixedArray.h"
#include "Physics/Asura_Physics_Ragdoll.h"
#include "Core/Asura_MempoolFactory_Template.h"
#include "Entity/Container/Asura_ContainerInstance.h"
#include "Network/Asura_Network.h"
#include "Entity/PhysicalObject/Asura_ClientEntity_PhysicalObject.h"
#include "Entity/Container/Asura_ClientContainerInstance.h"
#include "Core/Asura_PC_VectorMaths.h"

#include "SpecialFX/Pfx/Asura_PFX_Effect.h"
#include "Entity/Container/Asura_ClientEntity_Container.h"












// match: 0x00B94080
Asura_AnimationAttachment::Asura_AnimationAttachment()
{
    m_pxNextAttachment = NULL;
    m_iMarkerPointIndex = -1;
    m_uMarkerPointSkinIndex = 0u;
    m_uDeleteWhenUnlinked = false;
    m_uDeleteAttachedObjectWithParent = false;
    m_uWorldOrientOverride = false;
    m_uWorldPosOverride = false;
    m_uUseMarkerOffset = false;
    m_uWorldRelative = false;
    m_pxParentAnimation = NULL;
    m_iID = 0;

    m_uCachedFrameStamp = 0xFFFFFFFE;

    m_uFrameNumberStamp = 0xFFFFFFFE;

    m_uCanBeTestedForLOS = false;

    m_uRenderFlagsToAdd = 0u;
    m_uRenderFlagsToRemove = 0u;

    m_xMarkerOffsetPos.Zero();
    m_xMarkerOffsetOrient.Identity();
}
// match: 0x00B94690
Asura_AnimationAttachment::Asura_AnimationAttachment(const Asura_AnimationAttachment *pxAnimAttach)
{
    m_pxNextAttachment = NULL;

    m_iMarkerPointIndex = pxAnimAttach->m_iMarkerPointIndex;
    m_uMarkerPointSkinIndex = pxAnimAttach->m_uMarkerPointSkinIndex;
    m_uDeleteWhenUnlinked = pxAnimAttach->m_uDeleteWhenUnlinked;
    m_uDeleteAttachedObjectWithParent = pxAnimAttach->m_uDeleteAttachedObjectWithParent;
    m_uWorldOrientOverride = pxAnimAttach->m_uWorldOrientOverride;
    m_uWorldPosOverride = pxAnimAttach->m_uWorldPosOverride;
    m_uUseMarkerOffset = pxAnimAttach->m_uUseMarkerOffset;
    m_uWorldRelative = pxAnimAttach->m_uWorldRelative;



    m_pxParentAnimation = NULL;

    m_iID = pxAnimAttach->m_iID;

    m_uCachedFrameStamp = 0xFFFFFFFE;
    m_xCachedOrient = pxAnimAttach->m_xCachedOrient;

    m_uFrameNumberStamp = 0xFFFFFFFE;

    m_uCanBeTestedForLOS = false;

    m_uRenderFlagsToAdd = pxAnimAttach->m_uRenderFlagsToAdd;
    m_uRenderFlagsToRemove = pxAnimAttach->m_uRenderFlagsToRemove;

    m_xMarkerOffsetPos = pxAnimAttach->m_xMarkerOffsetPos;
    m_xMarkerOffsetOrient = pxAnimAttach->m_xMarkerOffsetOrient;
}
// match: 0x00B94920
bool Asura_AnimationAttachment::LinkAttachment(Asura_Animation *pxParentAnimation, const char *pszMarkerName, bool bDeleteWhenUnlinked)
{
    ASURA_ASSERT(pszMarkerName, "");

    return LinkAttachment(pxParentAnimation, Asura_GetHashID(pszMarkerName), bDeleteWhenUnlinked);
}
// match: 0x00B94A00
bool Asura_AnimationAttachment::LinkAttachment(Asura_Animation *pxParentAnimation, unsigned int uMarkerHash, bool bDeleteWhenUnlinked)
{
    if (pxParentAnimation == NULL) {

        ASURA_ASSERT(false, "pxParentAnimation is NULL");
        return false;
    }

    ASURA_ASSERT(uMarkerHash!=ASURA_HASH_ID_UNSET, "");
    if (m_pxParentAnimation != NULL) {

        ASURA_ASSERT(!m_pxParentAnimation, "Attachment already linked to an animation");
        return false;
    }


    int iIndex = -1;
    for (unsigned int uSkin = 0; uSkin < 3; ++uSkin) {

        const Asura_Hierarchy_Skin *pxSkin = pxParentAnimation->GetSkin(uSkin);
        if (pxSkin != NULL && pxSkin->GetMarkerPointIndex(uMarkerHash, iIndex)) {


            InvalidateFrameStamp();
            m_pxParentAnimation = pxParentAnimation;
            m_iMarkerPointIndex = iIndex;
            m_uMarkerPointSkinIndex = uSkin;
            m_pxNextAttachment = pxParentAnimation->m_pxFirstAttachment;
            m_uDeleteWhenUnlinked = bDeleteWhenUnlinked;
            pxParentAnimation->m_pxFirstAttachment = this;
            return true;
        }
    }


    Asura_AnimationAttachment *pxAttachment = pxParentAnimation->m_pxFirstAttachment;
    while (pxAttachment != NULL) {


        if (pxAttachment->GetAttachedAnimation() && pxAttachment->GetAttachedAnimation() != pxParentAnimation) {

            if (LinkAttachment(pxAttachment->GetAttachedAnimation(), uMarkerHash, false)) {


                SetDeleteWhenUnlinked(bDeleteWhenUnlinked);
                return true;
            }
        }

        pxAttachment = pxAttachment->GetNextAttachment();
    }

    if (bDeleteWhenUnlinked) {









        delete this;
    }
    return false;
}
// match: 0x00B94E40
void Asura_AnimationAttachment::UnlinkAttachment()
{
    if (m_pxParentAnimation == NULL) {

        ASURA_ASSERT(0, "Unlinking attachment that has yet to be linked");
        return;
    }


    Asura_AnimationAttachment **ppxAttachment = &m_pxParentAnimation->m_pxFirstAttachment;
    while (*ppxAttachment != NULL && *ppxAttachment != this) {

        ppxAttachment = &(*ppxAttachment)->m_pxNextAttachment;
    }

    if (*ppxAttachment == NULL) {

        ASURA_ASSERT(0, "Failed to find attachment in parent attachment list");
        return;
    }


    *ppxAttachment = (*ppxAttachment)->m_pxNextAttachment;

    m_pxParentAnimation = NULL;
    m_pxNextAttachment = NULL;

    if (m_uDeleteWhenUnlinked) {

        delete this;
    }
}
// match: 0x00B95040
void Asura_AnimationAttachment::UnlinkAttachment(bool bAndDelete)
{
    if (bAndDelete) {

        m_uDeleteWhenUnlinked = true;
    }
    UnlinkAttachment();
}
// match: 0x00B950C0
bool Asura_AnimationAttachment::MoveAttachment(Asura_Animation *pxParentAnimation, const char *pszMarkerName, bool bDeleteWhenUnlinked)
{
    if (IsLinked()) {

        UnlinkAttachment();
    }

    return LinkAttachment(pxParentAnimation, pszMarkerName, bDeleteWhenUnlinked);
}
// match: 0x00B951C0
bool Asura_AnimationAttachment::MoveAttachment(Asura_Animation *pxParentAnimation, unsigned int uMarkerHash, bool bDeleteWhenUnlinked)
{
    if (IsLinked()) {

        UnlinkAttachment();
    }

    return LinkAttachment(pxParentAnimation, uMarkerHash, bDeleteWhenUnlinked);
}
// match: 0x00B95270
void Asura_AnimationAttachment::SetID(int iID)
{
    ASURA_ASSERT(INVALID_ID != iID, "");
    m_iID = iID;
}
// match: 0x00B95320
bool Asura_AnimationAttachment::GetPosition(Asura_Vector_3 *pxOutputPosition, Asura_Matrix_3x3 *pxOutputOrient) const
{
    ASURA_ASSERT(m_pxParentAnimation, "no parent animation");
    if (m_pxParentAnimation == NULL) {

        return false;
    }
    if (ArePositionAndOrientCached()) {


        m_pxParentAnimation->UpdateAttachmentLocations();

        if (ArePositionAndOrientCached()) {

            return false;
        }
    }

    if (m_uWorldRelative || m_uWorldPosOverride) {
        return GetWorldRelativePosition(pxOutputPosition, pxOutputOrient);
    } else {
        return GetParentRelativePosition(pxOutputPosition, pxOutputOrient);
    } }
// match: 0x00B95460
bool Asura_AnimationAttachment::GetParentRelativePosition(Asura_Vector_3 *pxOutputPosition, Asura_Matrix_3x3 *pxOutputOrient) const
{
    ASURA_ASSERT(m_pxParentAnimation, "no parent animation");
    if (m_pxParentAnimation == NULL) {

        return false;
    }
    if (ArePositionAndOrientCached()) {


        m_pxParentAnimation->UpdateAttachmentLocations();

        if (ArePositionAndOrientCached()) {

            return false;
        }
    }

    Asura_Quat xParentInverseOrient;



    xParentInverseOrient = m_pxParentAnimation->GetOrientQuat();
    xParentInverseOrient.Invert();


    if (pxOutputPosition != NULL) {

        if (m_uWorldRelative || m_uWorldPosOverride) {


            *pxOutputPosition = m_xCachedPos - m_pxParentAnimation->GetPosition();
            *pxOutputPosition = xParentInverseOrient.RotateVector(*pxOutputPosition);

        } else {

            *pxOutputPosition = m_xCachedPos;
        }
    }
    if (pxOutputOrient != NULL) {

        if (m_uWorldRelative || m_uWorldOrientOverride || m_uWorldPosOverride) {


            Asura_Quat xParentRelOrient = xParentInverseOrient * m_xCachedOrient;
            xParentRelOrient.ToMatrix(*pxOutputOrient);

        } else {

            m_xCachedOrient.ToMatrix(*pxOutputOrient);
        }
    }
    return true;
}
// match: 0x00B95720
bool Asura_AnimationAttachment::GetWorldRelativePosition(Asura_Vector_3 *pxOutputPosition, Asura_Matrix_3x3 *pxOutputOrient) const
{
    ASURA_ASSERT(m_pxParentAnimation, "no parent animation");
    if (m_pxParentAnimation == NULL) {

        return false;
    }
    if (ArePositionAndOrientCached()) {


        m_pxParentAnimation->UpdateAttachmentLocations();

        if (ArePositionAndOrientCached()) {

            return false;
        }
    }


    if (pxOutputPosition != NULL) {

        if (m_uWorldRelative || m_uWorldPosOverride) {

            *pxOutputPosition = m_xCachedPos;

        } else {


            *pxOutputPosition = m_pxParentAnimation->GetOrientQuat().RotateVector(m_xCachedPos);
            *pxOutputPosition += m_pxParentAnimation->GetPosition();
        }
    }
    if (pxOutputOrient != NULL) {

        if (m_uWorldRelative || m_uWorldOrientOverride || m_uWorldPosOverride) {

            m_xCachedOrient.ToMatrix(*pxOutputOrient);

        } else {


            Asura_Quat xWorldRelOrient = m_pxParentAnimation->GetOrientQuat() * m_xCachedOrient;
            xWorldRelOrient.ToMatrix(*pxOutputOrient);
        }
    }
    return true;
}

// match: 0x00B95970
void Asura_AnimationAttachment::SetWorldRelativeOrientation(const Asura_Matrix_3x3 &xOrient)
{
    m_uCachedFrameStamp = 0xFFFFFFFE;
    m_xCachedOrient.FromMatrix(xOrient);
    m_uWorldOrientOverride = true;
}

// match: 0x00B95A90
void Asura_AnimationAttachment::SetWorldRelativeOrientation(const Asura_Quat &xOrient) {
    m_uCachedFrameStamp = 0xFFFFFFFE;
    m_xCachedOrient = xOrient;
    m_uWorldOrientOverride = true;
} // pdbx: the closing brace's line entry is line 383

// match: 0x00B95B10
void Asura_AnimationAttachment::SetWorldRelativePosition(const Asura_Vector_3 &xPos) {
    m_uCachedFrameStamp = 0xFFFFFFFE;
    m_xCachedPos = xPos;
    m_uWorldPosOverride = true;
} // pdbx: the closing brace's line entry is line 390

// match: 0x00B95B90
void Asura_AnimationAttachment::ClearOrientationOverride() {
    if (m_uWorldOrientOverride) {

        m_uCachedFrameStamp = 0xFFFFFFFE;
        m_uWorldOrientOverride = false;
    }
}
// match: 0x00B95C00
void Asura_AnimationAttachment::ClearPositionOverride()
{
    if (m_uWorldPosOverride) {

        m_uCachedFrameStamp = 0xFFFFFFFE;
        m_uWorldPosOverride = false;
    }
}
// match: 0x00B95C70
bool Asura_AnimationAttachment::UpdateCachedPosition(const Asura_Hierarchy_Bone_RestFrame *pxBoneData, const Asura_Hierarchy_Skin *pxSkin, bool bWorldRelative) const
{
    if (pxSkin != NULL) {

        if (m_iMarkerPointIndex >= 0 && m_iMarkerPointIndex < pxSkin->NumberOfMarkerPoints) {

            Asura_Vector_3 xAttachmentPos;
            Asura_Quat xAttachmentOrient;

            const Asura_Hierarchy_Marker_Point *pxMarker = &pxSkin->MarkerPoint[m_iMarkerPointIndex];


            if (pxMarker->BoneIndex == -1) {


                xAttachmentPos = pxMarker->Position;




                bWorldRelative = false;

            } else {

                xAttachmentPos = pxMarker->Position;
                xAttachmentPos = pxBoneData[pxMarker->BoneIndex].Quat.RotateVector(xAttachmentPos);
                xAttachmentPos += pxBoneData[pxMarker->BoneIndex].Position;
            }


            if (!m_uWorldOrientOverride) {

                Asura_Quat xMarkerQuat;
                xMarkerQuat.FromMatrix(pxMarker->Matrix);

                if (pxMarker->BoneIndex == -1) {


                    xAttachmentOrient = xMarkerQuat;

                } else {

                    xAttachmentOrient = pxBoneData[pxMarker->BoneIndex].Quat * xMarkerQuat;
                }
            }

            if (m_uUseMarkerOffset) {

                xAttachmentPos += xAttachmentOrient.RotateVector(m_xMarkerOffsetPos);
                xAttachmentOrient = xAttachmentOrient * m_xMarkerOffsetOrient;
            }

            SetCachedPositionAndOrient(xAttachmentPos, xAttachmentOrient, bWorldRelative);

            return true;

        } else {



            ASURA_ASSERTF(false, "Attachment %d on skin %s has marker point index %d - should belong to [0, %d)!", GetID(), pxSkin->Name.GetString(), m_iMarkerPointIndex, pxSkin->NumberOfMarkerPoints);

            return false;
        }

    } else {

        ASURA_ASSERTF(false, "Attachment %d on a NULL skin!", GetID());
        return false;
    }
}






// match: 0x00B96090
void Asura_AnimationAttachment::UpdateTightBoundingSphere(Asura_Vector_3 &xCentre, float &fRadius) const
{
    Asura_Vector_3 xNewCentre;
    float fNewRadius;

    if (GetTightBoundingSphere(xNewCentre, fNewRadius)) {

        Asura_Vector_3 xDifference = xNewCentre - xCentre;
        const float fCentreDifference = xDifference.ApproximatelyEquals(Asura_Maths::ZeroVector3, 1e-6f) ? 0.0f : xDifference.Normalise();

        const float fMaximumRadius = fCentreDifference + fNewRadius;

        if (fMaximumRadius > fRadius) {

            const float fCentreDisplacement = (fMaximumRadius - fRadius) * 0.5f;
            xCentre += xDifference * fCentreDisplacement;
            fRadius += fCentreDisplacement;
        }
    }
}
// match: 0x00B96290
void Asura_AnimationAttachment::UpdateCoarseBoundingSphere(Asura_Vector_3 &xCentre, float &fRadius) const
{
    Asura_Vector_3 xNewCentre;
    float fNewRadius;

    if (GetCoarseBoundingSphere(xNewCentre, fNewRadius)) {

        Asura_Vector_3 xDifference = xNewCentre - xCentre;
        const float fCentreDifference = xDifference.Normalise();
        const float fMaximumRadius = fCentreDifference + fNewRadius;

        if (fMaximumRadius > fRadius) {

            const float fCentreDisplacement = (fMaximumRadius - fRadius) * 0.5f;
            xCentre += xDifference * fCentreDisplacement;
            fRadius += fCentreDisplacement;
        }
    }

}



// match: 0x00B96440
void Asura_AnimationAttachment::InvalidateFrameStamp()
{
    m_uCachedFrameStamp = 0xFFFFFFFE;
}
// match: 0x00B96490
bool Asura_AnimationAttachment::ArePositionAndOrientCached() const
{
    return m_uCachedFrameStamp != m_pxParentAnimation->GetNumTimerUpdatesAtLastBoneUpdate();
}
// match: 0x00B96560
void Asura_AnimationAttachment::SetCachedPositionAndOrient(const Asura_Vector_3 &xPos, const Asura_Quat &xQuat, bool bWorldRelative) const
{
    if (!m_uWorldPosOverride) { m_xCachedPos = xPos; }
    if (!m_uWorldOrientOverride) { m_xCachedOrient = xQuat; }

    m_uCachedFrameStamp = m_pxParentAnimation->GetNumTimerUpdatesAtLastBoneUpdate();

    m_uWorldRelative = bWorldRelative;
}
// match: 0x00B96640
void Asura_AnimationAttachment::ApplyAnimationMovementOffset(Asura_Animation *pxAnim) const
{
    ASURA_ASSERT(pxAnim, "");

    Asura_Vector_3 xOffsetPos;
    Asura_Quat xOffsetOri;

    if (pxAnim->GetMovementOffset(&xOffsetPos, &xOffsetOri)) {



        Asura_Vector_3 xOffsetPosAttachSpace;
        xOffsetPosAttachSpace = m_xCachedOrient.RotateVector(xOffsetPos);
        m_xCachedPos += xOffsetPosAttachSpace;



        if (!m_uWorldOrientOverride) {

            m_xCachedOrient = m_xCachedOrient * xOffsetOri;
        }
    }
}
// match: 0x00B96920
int Asura_AnimationAttachment::GetBoneID() const
{
    const Asura_Hierarchy_Skin *pxSkin = m_pxParentAnimation->GetSkin(m_uMarkerPointSkinIndex);
    if (pxSkin != NULL) {

        if (m_iMarkerPointIndex >= 0 && m_iMarkerPointIndex < pxSkin->NumberOfMarkerPoints) {

            return pxSkin->MarkerPoint[m_iMarkerPointIndex].BoneIndex;
        }
    }
    return -1;
}
// match: 0x00B969D0
void Asura_AnimationAttachment::Render(unsigned int uRenderFlags)
{

    Asura_Vector_3 xPos;
    Asura_Matrix_3x3 xMat;
    if (GetWorldRelativePosition(&xPos, &xMat)) {

        const unsigned int uModifiedRenderFlags = (uRenderFlags & ~m_uRenderFlagsToRemove) | m_uRenderFlagsToAdd;


        Render(xPos, xMat, uModifiedRenderFlags);
    }
}
// match: 0x00B96AE0
void Asura_AnimationAttachment::RenderWithCallback(Asura_AnimationAttachment_RenderCB &xCB, bool bShadow) const
{
    RenderWithCallback(xCB, bShadow, m_uRenderFlagsToAdd);
} // pdbx: the closing brace's line entry is line 607

// match: 0x00B96B60
void Asura_AnimationAttachment::SetMarkerPointOffset(const Asura_Vector_3 &xOffsetPos, const Asura_Quat &xOffsetOrient)
{
    m_xMarkerOffsetPos = xOffsetPos;
    m_xMarkerOffsetOrient = xOffsetOrient;
    m_uUseMarkerOffset = true;
} // pdbx: the closing brace's line entry is line 615

// match: 0x00B96C00
void Asura_AnimationAttachment::ClearMarkerPointOffset() {
    m_uUseMarkerOffset = false;
} // pdbx: the closing brace's line entry is line 620





// match: 0x00B96C50
Asura_AnimationAttachment_Animation::Asura_AnimationAttachment_Animation(Asura_Animation *pxAnimation, bool bDeleteAnimationWithParent)
{
    ASURA_ASSERT(pxAnimation, "");

    m_uDeleteAttachedObjectWithParent = bDeleteAnimationWithParent;
    m_bShouldDeleteAnimation = false;
    m_bUseMovementOffset = true;
    m_pxAnimation = pxAnimation;
    m_fUpdateTimeOverride = -1.0f;

    m_uCanBeTestedForLOS = true;
}

// match: 0x00B96EB0
Asura_AnimationAttachment_Animation::Asura_AnimationAttachment_Animation(const Asura_AnimationAttachment_Animation *pxAnimAttach)
    : Asura_AnimationAttachment(pxAnimAttach)
{
    m_pxAnimation = new Asura_Animation(pxAnimAttach->m_pxAnimation);
    m_bShouldDeleteAnimation = true;
    m_bUseMovementOffset = true;
    m_fUpdateTimeOverride = -1.0f;

    m_uCanBeTestedForLOS = true;
}

// match: 0x00B96FC0
Asura_AnimationAttachment_Animation::~Asura_AnimationAttachment_Animation()
{
    if (m_bShouldDeleteAnimation) {

        delete m_pxAnimation;
    }
}
// match: 0x00B97090
bool Asura_AnimationAttachment_Animation::LinkAttachment(Asura_Animation *pxParentAnimation, const char *pszMarkerName, bool bDeleteWhenUnlinked)
{
    return LinkAttachment(pxParentAnimation, Asura_GetHashID(pszMarkerName), bDeleteWhenUnlinked);
} // pdbx: the closing brace's line entry is line 664
// match: 0x00B97110
bool Asura_AnimationAttachment_Animation::LinkAttachment(Asura_Animation *pxParentAnimation, unsigned int uMarkerHash, bool bDeleteWhenUnlinked)
{
    if (Asura_AnimationAttachment::LinkAttachment(pxParentAnimation, uMarkerHash, bDeleteWhenUnlinked)) {


        m_pxAnimation->m_pxParent = m_pxParentAnimation;
        return true;
    }
    return false;
}
// match: 0x00B971A0
void Asura_AnimationAttachment_Animation::UnlinkAttachment()
{


    if (m_pxAnimation != NULL) {

        m_pxAnimation->m_pxParent = NULL;
    }

    Asura_AnimationAttachment::UnlinkAttachment();
}

// match: 0x00B97210
void Asura_AnimationAttachment_Animation::Update(float fTime, bool bIgnoreTimerFrameStamp)
{
    if (bIgnoreTimerFrameStamp || Asura_Timers::GetFrameNumber() != m_uFrameNumberStamp) {

        m_uFrameNumberStamp = Asura_Timers::GetFrameNumber();


        if (m_fUpdateTimeOverride >= 0.0f) {

            fTime = m_fUpdateTimeOverride;
            m_fUpdateTimeOverride = -1.0f;
        }
        m_pxAnimation->Update(fTime, true);
    }
}

// match: 0x00B972E0
void Asura_AnimationAttachment_Animation::Render(const Asura_Vector_3 &xPos, const Asura_Matrix_3x3 &xOrient, unsigned int uRenderFlags)
{
    m_pxAnimation->SetPositionAndOrientation(xPos, xOrient);
    m_pxAnimation->Render(uRenderFlags, 0xFFFFFFFF);
}
// match: 0x00B97360
void Asura_AnimationAttachment_Animation::RenderWithCallback(Asura_AnimationAttachment_RenderCB &xCB, bool bShadow, const unsigned int uRenderFlags) const
{
    xCB.CB(*m_pxAnimation, uRenderFlags);
} // pdbx: the closing brace's line entry is line 716


// match: 0x00B973D0
void Asura_AnimationAttachment_Animation::DebugRenderMarkerPoints()
{
    if (m_pxAnimation != NULL) {

        m_pxAnimation->DebugRenderMarkerPoints(0u);
    }
}

// match: 0x00B97430
bool Asura_AnimationAttachment_Animation::GetTightBoundingSphere(Asura_Vector_3 &xCentre, float &fRadius) const
{
    xCentre = m_pxAnimation->GetBoundingSphereCentre();
    fRadius = m_pxAnimation->GetTightBoundingSphereRadius();
    return fRadius >= 0.0f;
} // pdbx: the closing brace's line entry is line 734

// match: 0x00B975C0
bool Asura_AnimationAttachment_Animation::GetCoarseBoundingSphere(Asura_Vector_3 &xCentre, float &fRadius) const {
    xCentre = m_pxAnimation->GetBoundingSphereCentre();
    fRadius = m_pxAnimation->GetCoarseBoundingSphereRadius();
    return fRadius >= 0.0f;
} // pdbx: the closing brace's line entry is line 741
// match: 0x00B976E0
void Asura_AnimationAttachment_Animation::OnParentTeleport()
{
    Asura_AnimationAttachment::OnParentTeleport();

    Asura_Vector_3 xPos;
    Asura_Matrix_3x3 xOri;

    if (GetParentAnimation() && GetParentAnimation()->GetMarkerLocation(GetMarkerPointIndex(), GetMarkerPointSkinIndex(), &xPos, &xOri, true)) {

        if (GetAttachedAnimation() && GetAttachedAnimation()->GetParentEntityGUID() != ASURA_GUID_UNREGISTERED) {

            Asura_ClientEntity_PhysicalObject *pxPhysicalObject = Asura_ClientEntity_PhysicalObject::FindEntity(GetAttachedAnimation()->GetParentEntityGUID());

            if (pxPhysicalObject != NULL) {

                pxPhysicalObject->TeleportTo(xPos, xOri);
            }
        }
    }


    Asura_AnimationAttachment *pxAttach = m_pxAnimation->GetFirstAttachment();
    while (pxAttach != NULL) {

        pxAttach->OnParentTeleport();
        pxAttach = pxAttach->GetNextAttachment();
    }
}
// match: 0x00B97980
void Asura_AnimationAttachment_Animation::OnParentDeletion()
{
    if (m_uDeleteAttachedObjectWithParent && m_pxAnimation != NULL) {



        m_pxAnimation->m_pxParent = NULL;
        delete m_pxAnimation;
        m_pxAnimation = NULL;
    }
}
// match: 0x00B97A70
void Asura_AnimationAttachment_Animation::OnParentVisibilityChanged(bool bInvisible)
{
    Asura_AnimationAttachment::OnParentVisibilityChanged(bInvisible);

    if (m_pxAnimation != NULL) {

        Asura_AnimationAttachment *pxAttachment = m_pxAnimation->GetFirstAttachment();
        while (pxAttachment != NULL) {

            pxAttachment->OnParentVisibilityChanged(bInvisible);
            pxAttachment = pxAttachment->GetNextAttachment();
        }
    }
}
// match: 0x00B97B20
bool Asura_AnimationAttachment_Animation::LOSTest(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrient, const Asura_LOS_InputData *pxInput, Asura_LOS_OutputData *pxOutput) const
{
    return m_pxAnimation->LOSTest(xPosition, xOrient, pxInput, pxOutput);
} // pdbx: the closing brace's line entry is line 802
// match: 0x00B97B90
Asura_AnimationAttachment *Asura_AnimationAttachment_Animation::Clone(Asura_Animation *pxParent)
{
    Asura_AnimationAttachment_Animation *pxAttachment = new Asura_AnimationAttachment_Animation(this);

    pxAttachment->m_pxParentAnimation = pxParent;
    pxAttachment->m_pxAnimation->m_pxParent = pxParent;


    if (m_pxNextAttachment != NULL) {

        pxAttachment->m_pxNextAttachment = m_pxNextAttachment->Clone(pxParent);
    }

    return pxAttachment;
}
// match: 0x00B97CA0
void Asura_AnimationAttachment_Animation::SetAlpha(float fAlpha, bool bSetAttachments)
{
    m_pxAnimation->SetAlpha(fAlpha, bSetAttachments);
} // pdbx: the closing brace's line entry is line 823

// match: 0x00B97D10
void Asura_AnimationAttachment_Animation::SetSkin(unsigned int uSkinID) {
    m_pxAnimation->SetSkin(uSkinID, 0u);
} // pdbx: the closing brace's line entry is line 828

// match: 0x00B97D70
void Asura_AnimationAttachment_Animation::SetRGB(float fR, float fG, float fB, bool bPropogateToAttachments) {
    m_pxAnimation->SetRGB(fR, fG, fB, bPropogateToAttachments);
} // pdbx: the closing brace's line entry is line 833
// match: 0x00B97DF0
bool Asura_AnimationAttachment_Animation::UpdateCachedPosition(const Asura_Hierarchy_Bone_RestFrame *pxBoneData, const Asura_Hierarchy_Skin *pxSkin, bool bWorldRelative) const
{
    if (Asura_AnimationAttachment::UpdateCachedPosition(pxBoneData, pxSkin, bWorldRelative)) {


        if (m_bUseMovementOffset) {

            ApplyAnimationMovementOffset(m_pxAnimation);
        }

        Asura_Vector_3 xPos;
        Asura_Matrix_3x3 xMat;
        if (GetWorldRelativePosition(&xPos, &xMat)) {

            m_pxAnimation->SetPositionAndOrientation(xPos, xMat);
        }

        return true;
    }
    return false;
}
// match: 0x00B97F20
void Asura_AnimationAttachment_Animation::SetDeleteAnimOnUnlink(bool bDelete)
{
    m_bShouldDeleteAnimation = bDelete;

    if (m_bShouldDeleteAnimation) {

        m_uDeleteAttachedObjectWithParent = false;
    }
}
// match: 0x00B97F90
void Asura_AnimationAttachment_Animation::SetUseMovementOffset(bool bUseOffset)
{
    m_bUseMovementOffset = bUseOffset;
} // pdbx: the closing brace's line entry is line 870

// match: 0x00B97FE0
void Asura_AnimationAttachment_Animation::SetUpdateTimeOverride(float fTime) {
    m_fUpdateTimeOverride = fTime;
} // pdbx: the closing brace's line entry is line 875
// match: 0x00B98030
unsigned int Asura_AnimationAttachment_Animation::GetSkinHashID() const
{
    return m_pxAnimation ? m_pxAnimation->GetSkinHashID(0) : 0;
}





// match: 0x00B980B0
Asura_AnimationAttachment_Corona::Asura_AnimationAttachment_Corona(int iCoronaHandle, bool bDeleteCoronaWithParent)
{
    ASURA_ASSERT(iCoronaHandle != ASURA_INVALID_HANDLE, "");

    m_uDeleteAttachedObjectWithParent = bDeleteCoronaWithParent;
    m_iCoronaHandle = iCoronaHandle;
}

// match: 0x00B982F0
Asura_AnimationAttachment_Corona::Asura_AnimationAttachment_Corona(const Asura_AnimationAttachment_Corona *pxAnimAttach)
    : Asura_AnimationAttachment(pxAnimAttach)
{

    m_iCoronaHandle = Asura_Corona_System::CopyCorona(pxAnimAttach->m_iCoronaHandle);


    m_uDeleteAttachedObjectWithParent = true;
}

// match: 0x00B98390
void Asura_AnimationAttachment_Corona::Render(const Asura_Vector_3 &xPos, const Asura_Matrix_3x3 &xOrient, unsigned int uRenderFlags)
{
    Asura_Corona_System::SetPosition(m_iCoronaHandle, xPos);

    Asura_Vector_3 xDir;
    xDir.x = xOrient.e13;
    xDir.y = xOrient.e23;
    xDir.z = xOrient.e33;
    Asura_Corona_System::SetDirection(m_iCoronaHandle, xDir);
}
// match: 0x00B98580
void Asura_AnimationAttachment_Corona::OnParentDeletion()
{
    if (m_uDeleteAttachedObjectWithParent) {

        Asura_Corona_System::DestroyCorona(m_iCoronaHandle);
    }
}
// match: 0x00B985F0
Asura_AnimationAttachment *Asura_AnimationAttachment_Corona::Clone(Asura_Animation *pxParent)
{
    Asura_AnimationAttachment_Corona *pxAttachment = new Asura_AnimationAttachment_Corona(this);

    pxAttachment->m_pxParentAnimation = pxParent;


    if (m_pxNextAttachment != NULL) {

        pxAttachment->m_pxNextAttachment = m_pxNextAttachment->Clone(pxParent);
    }

    return pxAttachment;
}



// match: 0x00B986F0
bool Asura_AnimationAttachment_Corona::UpdateCachedPosition(const Asura_Hierarchy_Bone_RestFrame *pxBoneData, const Asura_Hierarchy_Skin *pxSkin, bool bWorldRelative) const
{
    if (Asura_AnimationAttachment::UpdateCachedPosition(pxBoneData, pxSkin, bWorldRelative)) {

        Asura_Vector_3 xPos;
        Asura_Matrix_3x3 xOri;
        if (GetWorldRelativePosition(&xPos, &xOri)) {

            Asura_Corona_System::SetPosition(m_iCoronaHandle, xPos);

            Asura_Vector_3 xDir;
            xDir.x = xOri.e13;
            xDir.y = xOri.e23;
            xDir.z = xOri.e33;
            Asura_Corona_System::SetDirection(m_iCoronaHandle, xDir);

            return true;
        }
    }

    return false;
}
















// match: 0x00B98860
Asura_AnimationAttachment_Ragdoll::Asura_AnimationAttachment_Ragdoll(const int uRagdollHandle, const unsigned int uRagdollMarkerHash, const bool bRenderAttachedRagdoll) : m_xPreviousPosition(Asura_Maths::ZeroVector3), m_pxConstraint(NULL), m_iRagdollHandle(uRagdollHandle), m_uRagdollCollisionObjectIndex(0), m_uRagdollMarkerHash(uRagdollMarkerHash), m_bRenderRagdoll(bRenderAttachedRagdoll) { }
// match: 0x00B98A20
Asura_AnimationAttachment_Ragdoll::~Asura_AnimationAttachment_Ragdoll()
{
    DestroyConstraint();
}
// match: 0x00B98A90
Asura_AnimationAttachment *Asura_AnimationAttachment_Ragdoll::Clone(Asura_Animation *pxParent)
{
    ASURA_ASSERT(false, "Cannot clone a ragdoll attachment.");
    return NULL;
}

// match: 0x00B98B40
void Asura_AnimationAttachment_Ragdoll::Update(float fTime, bool bIgnoreTimerFrameStamp) {
    const bool bShouldUpdate = bIgnoreTimerFrameStamp || Asura_Timers::GetFrameNumber() != m_uFrameNumberStamp;

    Asura_AnimationAttachment::Update(fTime, bIgnoreTimerFrameStamp);

    if (bShouldUpdate && m_pxConstraint) {

        Asura_Physics_Ragdoll *const pxRagdoll = GetRagdoll();
        ASURA_ASSERT(pxRagdoll, "Ragdoll attachment still exists but our ragdoll has been deleted. Potential dangling constraint pointer.");
        if (!pxRagdoll) {


            DestroyConstraint();

        } else {


        Asura_Matrix_3x3 xOrientation(Asura_Maths::IdentityMatrix3x3);
        Asura_Vector_3 xPosition(Asura_Maths::ZeroVector3);

        GetWorldRelativePosition(&xPosition, &xOrientation);

        if (!m_xPreviousPosition.ApproximatelyEquals(xPosition)) {


            m_pxConstraint->GetData().Reposition(Asura_AVector3(xPosition), Asura_AMatrix3x3(xOrientation));

            pxRagdoll->WakeUp();


            m_xPreviousPosition = xPosition;
            }
        }
    }
}
// match: 0x00B99120
void Asura_AnimationAttachment_Ragdoll::Render(const Asura_Vector_3 &xPos, const Asura_Matrix_3x3 &xOrient, unsigned int uRenderFlags)
{
    if (m_bRenderRagdoll) {

        Asura_Physics_Ragdoll *const pxRagdoll = GetRagdoll();
        if (pxRagdoll && pxRagdoll->GetAnimation()) {

            pxRagdoll->GetAnimation()->SetPositionAndOrientation(xPos, xOrient);
            pxRagdoll->GetAnimation()->Render(uRenderFlags, 0xFFFFFFFF);
        }
    }
}

// match: 0x00B99220
void Asura_AnimationAttachment_Ragdoll::RenderWithCallback(Asura_AnimationAttachment_RenderCB &xCB, bool bShadow, const unsigned int uRenderFlags) const
{
    if (m_bRenderRagdoll) {

        const Asura_Physics_Ragdoll *const pxRagdoll = GetRagdoll();
        if (pxRagdoll && pxRagdoll->GetAnimation()) {

            xCB.CB(*pxRagdoll->GetAnimation(), uRenderFlags);
        }
    }
}

// match: 0x00B992D0
bool Asura_AnimationAttachment_Ragdoll::LinkAttachment(Asura_Animation *pxParentAnimation, const char *pszMarkerName, bool bDeleteWhenUnlinked)
{
    return Asura_AnimationAttachment::LinkAttachment(pxParentAnimation, pszMarkerName, bDeleteWhenUnlinked);
}
// match: 0x00B99340
bool Asura_AnimationAttachment_Ragdoll::LinkAttachment(Asura_Animation *pxParentAnimation, unsigned int uMarkerHash, bool bDeleteWhenUnlinked)
{
    const bool bSuccess = Asura_AnimationAttachment::LinkAttachment(pxParentAnimation, uMarkerHash, bDeleteWhenUnlinked);

    if (bSuccess) {

        CreateConstraint();
    }

    return bSuccess;
}
// match: 0x00B993C0
void Asura_AnimationAttachment_Ragdoll::UnlinkAttachment()
{
    DestroyConstraint();

    Asura_AnimationAttachment::UnlinkAttachment();
}



// match: 0x00B99420
bool Asura_AnimationAttachment_Ragdoll::UpdateCachedPosition(const Asura_Hierarchy_Bone_RestFrame *pxBoneData, const Asura_Hierarchy_Skin *pxSkin, bool bWorldRelative) const
{

    Asura_Matrix_3x3 xOrientation(Asura_Maths::IdentityMatrix3x3);
    Asura_Vector_3 xPosition(Asura_Maths::ZeroVector3);


    if (Asura_AnimationAttachment::UpdateCachedPosition(pxBoneData, pxSkin, bWorldRelative) && GetWorldRelativePosition(&xPosition, &xOrientation)) {

        const Asura_Physics_Ragdoll *const pxRagdoll = GetRagdoll();
        if (pxRagdoll && pxRagdoll->GetAnimation()) {

            pxRagdoll->GetAnimation()->SetPositionAndOrientation(xPosition, xOrientation);
        }

        return true;
    }

    return false;
}
// match: 0x00B99570
const Asura_Physics_Ragdoll_Constraint *Asura_AnimationAttachment_Ragdoll::GetPhysicsConstraint() const
{
    if (m_pxConstraint) {

        return &m_pxConstraint->GetData();
    }

    return NULL;
}
// match: 0x00B995E0
Asura_Physics_Ragdoll_Constraint *Asura_AnimationAttachment_Ragdoll::GetPhysicsConstraint()
{
    if (m_pxConstraint) {

        return &m_pxConstraint->GetData();
    }

    return NULL;
}
// match: 0x00B99650
const Asura_Physics_Ragdoll *Asura_AnimationAttachment_Ragdoll::GetRagdoll() const
{
    return Asura_Physics_Ragdoll_System::GetRagdollPointer(m_iRagdollHandle);
}
// match: 0x00B99700
Asura_Physics_Ragdoll *Asura_AnimationAttachment_Ragdoll::GetRagdoll()
{
    return Asura_Physics_Ragdoll_System::GetRagdollPointer(m_iRagdollHandle);
}

// match: 0x00B99760
void Asura_AnimationAttachment_Ragdoll::CreateConstraint() {
    DestroyConstraint();

    ASURA_ASSERT(!m_pxConstraint, "Failed to destroy existing constraint");

    if (m_pxParentAnimation && !m_pxConstraint) {

        Asura_Physics_Ragdoll *const pxRagdoll = GetRagdoll();

        if (pxRagdoll) {

            Asura_Animation *const pxAnimation = pxRagdoll->GetAnimation();

            if (pxAnimation) {


                Asura_Matrix_3x3 xAttachmentOrientation(Asura_Maths::IdentityMatrix3x3);
                Asura_Vector_3 xAttachmentPosition(Asura_Maths::ZeroVector3);

                pxAnimation->GetMarkerLocationFromHash(m_uRagdollMarkerHash, &xAttachmentPosition, &xAttachmentOrientation, true, -1);


                Asura_Matrix_3x3 xParentOrientation(Asura_Maths::IdentityMatrix3x3);
                Asura_Vector_3 xParentPosition(Asura_Maths::ZeroVector3);

                GetWorldRelativePosition(&xParentPosition, &xParentOrientation);

                m_uRagdollCollisionObjectIndex = pxRagdoll->FindNearestObject(Asura_AVector3(xAttachmentPosition));


                Asura_Physics_Ragdoll_Constraint xConstraint(Asura_AVector3(xAttachmentPosition), Asura_AMatrix3x3(xAttachmentOrientation), pxRagdoll, m_uRagdollCollisionObjectIndex);


                xConstraint.Reposition(Asura_AVector3(xParentPosition), Asura_AMatrix3x3(xParentOrientation));


                m_pxConstraint = pxRagdoll->AddConstraint(xConstraint);
            }
        }
    }
}
// match: 0x00B99AF0
void Asura_AnimationAttachment_Ragdoll::DestroyConstraint()
{
    if (m_pxConstraint) {


        Asura_Physics_Ragdoll *const pxRagdoll = GetRagdoll();
        if (pxRagdoll) {

            pxRagdoll->RemoveConstraint(m_pxConstraint);
            pxRagdoll->SetIgnoreEnvironment(false);
        }

        m_pxConstraint = NULL;
    }
}






// match: 0x00B99BF0
Asura_AnimationAttachment_BoneRelative::Asura_AnimationAttachment_BoneRelative(const Asura_AnimationAttachment_BoneRelative *pxAnimAttach)
    : Asura_AnimationAttachment(pxAnimAttach)
{
    m_iBoneID = pxAnimAttach->m_iBoneID;
    m_xBoneRelativeOrientation = pxAnimAttach->m_xBoneRelativeOrientation;
    m_xBoneRelativePosition = pxAnimAttach->m_xBoneRelativePosition;
} // pdbx: the closing brace's line entry is line 1209
// match: 0x00B99F90
bool Asura_AnimationAttachment_BoneRelative::LinkAttachment_BoneRelative(Asura_Animation *pxParentAnimation, const Asura_Vector_3 &xBoneRelativePos, const Asura_Quat &xBoneRelativeOri, int iBoneID, bool bDeleteWhenUnlinked)
{
    ASURA_ASSERT(pxParentAnimation, "Parent animation is NULL");
    ASURA_ASSERT(!m_pxParentAnimation, "Attachment already linked to an animation");


    m_xBoneRelativePosition = xBoneRelativePos;
    m_xBoneRelativeOrientation = xBoneRelativeOri;
    m_iBoneID = iBoneID;


    m_pxParentAnimation = pxParentAnimation;
    m_pxNextAttachment = pxParentAnimation->m_pxFirstAttachment;
    m_uDeleteWhenUnlinked = bDeleteWhenUnlinked;
    pxParentAnimation->m_pxFirstAttachment = this;

    return true;
}
// match: 0x00B9A130
bool Asura_AnimationAttachment_BoneRelative::UpdateCachedPosition(const Asura_Hierarchy_Bone_RestFrame *pxBoneData, const Asura_Hierarchy_Skin *pxSkin, bool bWorldRelative) const
{
    Asura_Vector_3 xAttachmentPos;
    Asura_Quat xAttachmentOrient;

    ASURA_ASSERTF(m_iBoneID >= 0, "Invalid bone index (%d)", m_iBoneID);


    xAttachmentPos = m_xBoneRelativePosition;
    xAttachmentPos = pxBoneData[m_iBoneID].Quat.RotateVector(xAttachmentPos);
    xAttachmentPos += pxBoneData[m_iBoneID].Position;


    xAttachmentOrient = pxBoneData[m_iBoneID].Quat * m_xBoneRelativeOrientation;


    SetCachedPositionAndOrient(xAttachmentPos, xAttachmentOrient, bWorldRelative);

    return true;
}







// match: 0x00B9A340
Asura_AnimationAttachment_BoneRelativeAnimation::Asura_AnimationAttachment_BoneRelativeAnimation(Asura_Animation *pxAnimation, bool bDeleteAnimationWithParent, bool bCanBeTestedForLOS)
{
    ASURA_ASSERT(pxAnimation, "");

    m_uDeleteAttachedObjectWithParent = bDeleteAnimationWithParent;
    m_bShouldDeleteAnimation = false;
    m_pxAnimation = pxAnimation;
    m_uCanBeTestedForLOS = bCanBeTestedForLOS != false;
}

// match: 0x00B9A630
Asura_AnimationAttachment_BoneRelativeAnimation::Asura_AnimationAttachment_BoneRelativeAnimation(const Asura_AnimationAttachment_BoneRelativeAnimation *pxAnimAttach)
    : Asura_AnimationAttachment_BoneRelative(pxAnimAttach)
{
    m_pxAnimation = new Asura_Animation(pxAnimAttach->m_pxAnimation);
    m_bShouldDeleteAnimation = true;

}
// match: 0x00B9A720
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
Asura_AnimationAttachment_BoneRelativeAnimation::~Asura_AnimationAttachment_BoneRelativeAnimation()
{
    if (m_bShouldDeleteAnimation) {

        delete m_pxAnimation;
    }
}

// match: 0x00B9A800
bool Asura_AnimationAttachment_BoneRelativeAnimation::LinkAttachment_BoneRelative(Asura_Animation *pxParentAnimation, const Asura_Vector_3 &xBoneRelativePos, const Asura_Quat &xBoneRelativeOri, int iBoneID, bool bDeleteWhenUnlinked)
{

    if (Asura_AnimationAttachment_BoneRelative::LinkAttachment_BoneRelative(pxParentAnimation, xBoneRelativePos, xBoneRelativeOri, iBoneID, bDeleteWhenUnlinked)) {


        m_pxAnimation->m_pxParent = pxParentAnimation;

        return true;
    }

    return false;
}

// match: 0x00B9A8A0
void Asura_AnimationAttachment_BoneRelativeAnimation::UnlinkAttachment()
{


    if (m_pxAnimation != NULL) {

        m_pxAnimation->m_pxParent = NULL;
    }

    Asura_AnimationAttachment::UnlinkAttachment();
}
// match: 0x00B9A920
bool Asura_AnimationAttachment_BoneRelativeAnimation::LOSTest(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrient, const Asura_LOS_InputData *pxInput, Asura_LOS_OutputData *pxOutput) const
{
    return m_pxAnimation->LOSTest(xPosition, xOrient, pxInput, pxOutput);
}
// match: 0x00B9A990
void Asura_AnimationAttachment_BoneRelativeAnimation::Update(float fTime, bool bIgnoreTimerFrameStamp)
{
    if (bIgnoreTimerFrameStamp || Asura_Timers::GetFrameNumber() != m_uFrameNumberStamp) {

        m_uFrameNumberStamp = Asura_Timers::GetFrameNumber();

        m_pxAnimation->Update(fTime, true);
    }
}
// match: 0x00B9AA20
void Asura_AnimationAttachment_BoneRelativeAnimation::Render(const Asura_Vector_3 &xPos, const Asura_Matrix_3x3 &xOrient, unsigned int uRenderFlags)
{
    m_pxAnimation->SetPositionAndOrientation(xPos, xOrient);
    m_pxAnimation->Render(uRenderFlags, 0xFFFFFFFF);
}
// match: 0x00B9AAA0
void Asura_AnimationAttachment_BoneRelativeAnimation::RenderWithCallback(Asura_AnimationAttachment_RenderCB &xCB, bool bShadow, const unsigned int uRenderFlags) const
{
    xCB.CB(*m_pxAnimation, uRenderFlags);
}


// match: 0x00B9AB20
bool Asura_AnimationAttachment_BoneRelativeAnimation::GetTightBoundingSphere(Asura_Vector_3 &xCentre, float &fRadius) const
{
    xCentre = m_pxAnimation->GetBoundingSphereCentre();
    fRadius = m_pxAnimation->GetTightBoundingSphereRadius();
    return fRadius >= 0.0f;
}
// match: 0x00B9ABE0
bool Asura_AnimationAttachment_BoneRelativeAnimation::GetCoarseBoundingSphere(Asura_Vector_3 &xCentre, float &fRadius) const
{
    xCentre = m_pxAnimation->GetBoundingSphereCentre();
    fRadius = m_pxAnimation->GetCoarseBoundingSphereRadius();
    return fRadius >= 0.0f;
}
// match: 0x00B9ACA0
void Asura_AnimationAttachment_BoneRelativeAnimation::OnParentDeletion()
{
    if (m_uDeleteAttachedObjectWithParent && m_pxAnimation != NULL) {



        m_pxAnimation->m_pxParent = NULL;
        delete m_pxAnimation;
        m_pxAnimation = NULL;
    }
}

// match: 0x00B9ADA0
Asura_AnimationAttachment *Asura_AnimationAttachment_BoneRelativeAnimation::Clone(Asura_Animation *pxParent)
{
    Asura_AnimationAttachment_BoneRelativeAnimation *pxAttachment = new Asura_AnimationAttachment_BoneRelativeAnimation(this);

    pxAttachment->m_pxParentAnimation = pxParent;
    pxAttachment->m_pxAnimation->m_pxParent = pxParent;


    if (m_pxNextAttachment != NULL) {

        pxAttachment->m_pxNextAttachment = m_pxNextAttachment->Clone(pxParent);
    }

    return pxAttachment;
}
// match: 0x00B9AEC0
void Asura_AnimationAttachment_BoneRelativeAnimation::SetAlpha(float fAlpha, bool bSetAttachments)
{
    m_pxAnimation->SetAlpha(fAlpha, bSetAttachments);
}

// match: 0x00B9AF30
void Asura_AnimationAttachment_BoneRelativeAnimation::SetRGB(float fR, float fG, float fB, bool bPropogateToAttachments)
{
    m_pxAnimation->SetRGB(fR, fG, fB, bPropogateToAttachments);
}

// match: 0x00B9AFB0
bool Asura_AnimationAttachment_BoneRelativeAnimation::UpdateCachedPosition(const Asura_Hierarchy_Bone_RestFrame *pxBoneData, const Asura_Hierarchy_Skin *pxSkin, bool bWorldRelative) const
{
    if (Asura_AnimationAttachment_BoneRelative::UpdateCachedPosition(pxBoneData, pxSkin, bWorldRelative)) {


        ApplyAnimationMovementOffset(m_pxAnimation);

        Asura_Vector_3 xPos;
        Asura_Matrix_3x3 xMat;
        if (GetWorldRelativePosition(&xPos, &xMat)) {

            m_pxAnimation->SetPositionAndOrientation(xPos, xMat);
        }

        return true;
    }
    return false;
}








// match: 0x00B9B0D0
Asura_AnimationAttachment_Projector::Asura_AnimationAttachment_Projector(int iProjectorHandle, bool bDeleteEffectWithParent) : m_iProjectorHandle(iProjectorHandle)
{

    const Asura_Photon *pxProjector = Asura_Photon_System::GetPhotonPointer(m_iProjectorHandle);
    ASURA_ASSERT((pxProjector != NULL), "Cannot find projector for attachment.");


    m_uDeleteAttachedObjectWithParent = bDeleteEffectWithParent;
}

// match: 0x00B9B2D0
Asura_AnimationAttachment_Projector::Asura_AnimationAttachment_Projector(const Asura_AnimationAttachment_Projector *pxOther)
    : Asura_AnimationAttachment(pxOther)
{
    m_iProjectorHandle = pxOther->m_iProjectorHandle;
    m_uDeleteAttachedObjectWithParent = pxOther->m_uDeleteAttachedObjectWithParent;
}
// match: 0x00B9B370
Asura_AnimationAttachment_Projector::~Asura_AnimationAttachment_Projector()
{
    if (m_uDeleteAttachedObjectWithParent) {

        Asura_Photon *const pxProjector = Asura_Photon_System::GetPhotonPointer(m_iProjectorHandle);
        ASURA_ASSERT(pxProjector != NULL, "Unable to find projector for destruction");
        if (pxProjector != NULL) {

            Asura_Photon_System::DestroyPhoton(pxProjector);
        }
    }
}
// match: 0x00B9B470
Asura_AnimationAttachment *Asura_AnimationAttachment_Projector::Clone(Asura_Animation *pxParent)
{
    Asura_AnimationAttachment_Projector *pxAttachment = new Asura_AnimationAttachment_Projector(this);

    pxAttachment->m_pxParentAnimation = pxParent;


    if (m_pxNextAttachment != NULL) {

        pxAttachment->m_pxNextAttachment = m_pxNextAttachment->Clone(pxParent);
    }

    return pxAttachment;
}

// match: 0x00B9B570
void Asura_AnimationAttachment_Projector::Update(float fTime, bool bIgnoreTimerFrameStamp)
{
    if (bIgnoreTimerFrameStamp || Asura_Timers::GetFrameNumber() != m_uFrameNumberStamp) {

        m_uFrameNumberStamp = Asura_Timers::GetFrameNumber();

        Asura_Photon *const pxProjector = Asura_Photon_System::GetPhotonPointer(m_iProjectorHandle);

        if (pxProjector) {


            Asura_Vector_3 xPos(Asura_Maths::ZeroVector3);
            Asura_Matrix_3x3 xOri(Asura_Maths::IdentityMatrix3x3);

            if (GetWorldRelativePosition(&xPos, &xOri)) {

                pxProjector->SetPosition(xPos);
                pxProjector->SetOrientation(xOri);
                pxProjector->UpdateVertices();
            }
        }
    }
}
// match: 0x00B9B790
bool Asura_AnimationAttachment_Projector::UpdateCachedPosition(const Asura_Hierarchy_Bone_RestFrame *pxBoneData, const Asura_Hierarchy_Skin *pxSkin, bool bWorldRelative) const
{
    if (Asura_AnimationAttachment::UpdateCachedPosition(pxBoneData, pxSkin, bWorldRelative)) {

        Asura_Photon *const pxProjector = Asura_Photon_System::GetPhotonPointer(m_iProjectorHandle);
        if (pxProjector) {


            Asura_Vector_3 xPos(Asura_Maths::ZeroVector3);
            Asura_Matrix_3x3 xOri(Asura_Maths::IdentityMatrix3x3);

            if (GetWorldRelativePosition(&xPos, &xOri)) {

                pxProjector->SetPosition(xPos);
                pxProjector->SetOrientation(xOri);
                return true;
            }
        }
    }
    return false;
}








// match: 0x00B9B8D0
Asura_AnimationAttachment_PFX::Asura_AnimationAttachment_PFX(unsigned int uEffectGuid, bool bDeleteEffectWithParent) : m_uEffectGuid(uEffectGuid)

{
    ASURA_ASSERT(Asura_PFX_System::DoesEffectExist( m_uEffectGuid ), "Cannot find PFX effect for attachment.");

    m_uStartOnFirstUpdate = false;
    m_uDeleteWhenFinished = true;
    m_uDeleteAttachedObjectWithParent = bDeleteEffectWithParent;
}
// match: 0x00B9BB60
Asura_AnimationAttachment_PFX::Asura_AnimationAttachment_PFX(unsigned int uTemplateID, unsigned short usPFXFlags, unsigned int uParentGuid)
{

    m_uEffectGuid = Asura_PFX_Effect::Create(Asura_Maths::ZeroVector3, Asura_Maths::IdentityMatrix3x3, uTemplateID, NULL, usPFXFlags | 0x10F, uParentGuid, NULL);
    m_uStartOnFirstUpdate = true;
    m_uDeleteWhenFinished = true;
    m_uDeleteAttachedObjectWithParent = true;
}

// match: 0x00B9BC40
Asura_AnimationAttachment_PFX::Asura_AnimationAttachment_PFX(const Asura_AnimationAttachment_PFX *pxOther)
    : Asura_AnimationAttachment(pxOther)
{
    m_uEffectGuid = pxOther->m_uEffectGuid;
    m_uStartOnFirstUpdate = false;
    m_uDeleteWhenFinished = true;
}
// match: 0x00B9BCE0
Asura_AnimationAttachment_PFX::~Asura_AnimationAttachment_PFX()
{
    if (m_uDeleteAttachedObjectWithParent) {

        Asura_PFX_System::DestroyEffect(m_uEffectGuid);
    }
}
// match: 0x00B9BD60
Asura_AnimationAttachment *Asura_AnimationAttachment_PFX::Clone(Asura_Animation *pxParent)
{
    Asura_AnimationAttachment_PFX *pxAttachment = new Asura_AnimationAttachment_PFX(this);

    pxAttachment->m_pxParentAnimation = pxParent;


    if (m_pxNextAttachment != NULL) {

        pxAttachment->m_pxNextAttachment = m_pxNextAttachment->Clone(pxParent);
    }

    return pxAttachment;
}

// match: 0x00B9BE60
void Asura_AnimationAttachment_PFX::Update(float fTime, bool bIgnoreTimerFrameStamp)
{
    if (bIgnoreTimerFrameStamp || Asura_Timers::GetFrameNumber() != m_uFrameNumberStamp) {

        m_uFrameNumberStamp = Asura_Timers::GetFrameNumber();


        if (GetWorldRelativePosition(NULL, NULL)) {

            if (m_uStartOnFirstUpdate) {

                m_uStartOnFirstUpdate = false;
                Asura_PFX_System::StartEffect(m_uEffectGuid);
            }
        }
    }
}
// match: 0x00B9BF20
bool Asura_AnimationAttachment_PFX::UpdateCachedPosition(const Asura_Hierarchy_Bone_RestFrame *pxBoneData, const Asura_Hierarchy_Skin *pxSkin, bool bWorldRelative) const
{
    if (Asura_AnimationAttachment::UpdateCachedPosition(pxBoneData, pxSkin, bWorldRelative)) {

        if (m_uEffectGuid == 0) { return true; }

        Asura_Vector_3 xPos;
        Asura_Matrix_3x3 xMat;
        if (GetWorldRelativePosition(&xPos, &xMat)) {



            unsigned int uDummyEffectID = m_uEffectGuid;
            Asura_PFX_System::SetEffectPosition(uDummyEffectID, xPos, xMat, m_uStartOnFirstUpdate != 0);

            if (uDummyEffectID == 0) { return false; }
            return true;
        }
    }

    return false;
}

// match: 0x00B9C090
void Asura_AnimationAttachment_PFX::Render(const Asura_Vector_3 &xPos, const Asura_Matrix_3x3 &xOrient, unsigned int uRenderFlags)
{


    Asura_PFX_System::SetEffectPosition(m_uEffectGuid, xPos, xOrient, m_uStartOnFirstUpdate != 0);
}
// match: 0x00B9C110
bool Asura_AnimationAttachment_PFX::NeedsDeleting() const
{
    if (!m_uDeleteWhenFinished) { return false; }

    return !Asura_PFX_System::DoesEffectExist(m_uEffectGuid);
}
// match: 0x00B9C190
void Asura_AnimationAttachment_PFX::OnParentVisibilityChanged(bool bInvisible)
{
    if (m_uEffectGuid == 0u) { return; }

    Asura_PFX_System::SetEffectInvisibleByAttachment(m_uEffectGuid, bInvisible);
}








// match: 0x00B9C200
Asura_AnimationAttachment_BoneRelativePFX::Asura_AnimationAttachment_BoneRelativePFX(unsigned int uEffectGuid, bool bDeleteEffectWithParent) : m_uEffectGuid(uEffectGuid)

{
    ASURA_ASSERT(Asura_PFX_System::DoesEffectExist( m_uEffectGuid ), "Cannot find PFX effect for attachment.");

    m_uStartOnFirstUpdate = false;
    m_uDeleteWhenFinished = true;
    m_uDeleteAttachedObjectWithParent = bDeleteEffectWithParent;
}
// match: 0x00B9C440
Asura_AnimationAttachment_BoneRelativePFX::Asura_AnimationAttachment_BoneRelativePFX(unsigned int uTemplateID, unsigned short usPFXFlags, unsigned int uParentGuid)
{

    m_uEffectGuid = Asura_PFX_Effect::Create(Asura_Maths::ZeroVector3, Asura_Maths::IdentityMatrix3x3, uTemplateID, NULL, usPFXFlags | 0x10F, uParentGuid, NULL);
    m_uStartOnFirstUpdate = true;
    m_uDeleteWhenFinished = true;
    m_uDeleteAttachedObjectWithParent = true;
}

// match: 0x00B9C530
Asura_AnimationAttachment_BoneRelativePFX::Asura_AnimationAttachment_BoneRelativePFX(const Asura_AnimationAttachment_BoneRelativePFX *pxOther)
    : Asura_AnimationAttachment_BoneRelative(pxOther)
{
    m_uStartOnFirstUpdate = false;
    m_uDeleteWhenFinished = true;
    m_uEffectGuid = pxOther->m_uEffectGuid;
}
// match: 0x00B9C5E0
Asura_AnimationAttachment_BoneRelativePFX::~Asura_AnimationAttachment_BoneRelativePFX()
{
    if (m_uDeleteAttachedObjectWithParent) {

        Asura_PFX_System::DestroyEffect(m_uEffectGuid);
    }
}
// match: 0x00B9C660
Asura_AnimationAttachment *Asura_AnimationAttachment_BoneRelativePFX::Clone(Asura_Animation *pxParent)
{
    Asura_AnimationAttachment_BoneRelativePFX *pxAttachment = new Asura_AnimationAttachment_BoneRelativePFX(this);

    pxAttachment->m_pxParentAnimation = pxParent;


    if (m_pxNextAttachment != NULL) {

        pxAttachment->m_pxNextAttachment = m_pxNextAttachment->Clone(pxParent);
    }

    return pxAttachment;
}

// match: 0x00B9C760
void Asura_AnimationAttachment_BoneRelativePFX::Update(float fTime, bool bIgnoreTimerFrameStamp)
{
    if (bIgnoreTimerFrameStamp || Asura_Timers::GetFrameNumber() != m_uFrameNumberStamp) {

        m_uFrameNumberStamp = Asura_Timers::GetFrameNumber();


        Asura_Vector_3 xPos(Asura_Maths::ZeroVector3);
        Asura_Matrix_3x3 xOri(Asura_Maths::IdentityMatrix3x3);

        if (GetWorldRelativePosition(&xPos, &xOri)) {

            Asura_PFX_System::SetEffectPosition(m_uEffectGuid, xPos, xOri, m_uStartOnFirstUpdate);

            if (m_uStartOnFirstUpdate) {

                Asura_PFX_System::StartEffect(m_uEffectGuid);
                m_uStartOnFirstUpdate = false;
            }
        }
    }
}
// match: 0x00B9C8E0
bool Asura_AnimationAttachment_BoneRelativePFX::UpdateCachedPosition(const Asura_Hierarchy_Bone_RestFrame *pxBoneData, const Asura_Hierarchy_Skin *pxSkin, bool bWorldRelative) const
{
    if (Asura_AnimationAttachment_BoneRelative::UpdateCachedPosition(pxBoneData, pxSkin, bWorldRelative)) {

        if (m_uEffectGuid == 0) { return true; }

        Asura_Vector_3 xPos;
        Asura_Matrix_3x3 xMat;
        if (GetWorldRelativePosition(&xPos, &xMat)) {




            unsigned int uDummyEffectID = m_uEffectGuid;
            Asura_PFX_System::SetEffectPosition(uDummyEffectID, xPos, xMat, m_uStartOnFirstUpdate);

            if (uDummyEffectID == 0) { return false; }

            return true;
        }
    }
    return false;
}

// match: 0x00B9CA50
bool Asura_AnimationAttachment_BoneRelativePFX::NeedsDeleting() const
{
    if (!m_uDeleteWhenFinished) { return false; }

    return !Asura_PFX_System::DoesEffectExist(m_uEffectGuid);
}
// match: 0x00B9CAD0
void Asura_AnimationAttachment_BoneRelativePFX::OnParentVisibilityChanged(bool bInvisible)
{
    if (m_uEffectGuid == 0) { return; }

    Asura_PFX_System::SetEffectInvisibleByAttachment(m_uEffectGuid, bInvisible);
}















// match: 0x00B9CB50
Asura_AnimationAttachment_Sticky::Asura_AnimationAttachment_Sticky(Asura_Animation *pxAnimation, const bool bDeleteAnimationWithParent, const unsigned int uFixedBoneID, const Asura_Vector_3 &xWorldSpacePosition)
    : PARENT(pxAnimation, bDeleteAnimationWithParent), m_uFlags(0), m_xBoneOffset(xWorldSpacePosition) {
    m_uStickyBoneID = uFixedBoneID;
}










// match: 0x00B9CD60
void Asura_AnimationAttachment_Sticky::Update(float fTime, bool bIgnoreTimerFrameStamp)
{
    if (bIgnoreTimerFrameStamp || Asura_Timers::GetFrameNumber() != m_uFrameNumberStamp) {

        m_uFrameNumberStamp = Asura_Timers::GetFrameNumber();


        if (!m_bHasBoneOffset) {

            Asura_Vector_3 xBonePosition;
            Asura_Matrix_3x3 xBoneOrientation;

            if (m_pxAnimation->GetBoneLocation(m_uStickyBoneID, &xBonePosition, &xBoneOrientation, true)) {


                xBoneOrientation.Transpose();

                m_xBoneOffset -= xBonePosition;
                m_xBoneOffset = m_xBoneOffset * xBoneOrientation;
                m_bHasBoneOffset = true;
            }
        }


        PARENT::Update(fTime, bIgnoreTimerFrameStamp);


        if (!m_bHasRotation) {

            const Asura_Quat &xCurrentQuat = m_pxAnimation->GetOrientQuat();
            Asura_Quat xParentQuat = m_pxParentAnimation->GetOrientQuat();

            xParentQuat.Invert();

            m_xRotation = xCurrentQuat * xParentQuat;
            m_bHasRotation = true;
        }
    }
}












// match: 0x00B9CFE0
bool Asura_AnimationAttachment_Sticky::UpdateCachedPosition(const Asura_Hierarchy_Bone_RestFrame *pxBoneData, const Asura_Hierarchy_Skin *pxSkin, bool bWorldRelative) const
{
    Asura_Matrix_3x3 xBoneOrientation;
    Asura_Vector_3 xBonePosition;


    bWorldRelative = bWorldRelative || m_pxAnimation->GetTweenStore()->IsPositionDataInWorldspace();




    if (m_bHasRotation && m_bHasBoneOffset && m_pxAnimation->GetBoneLocation(m_uStickyBoneID, &xBonePosition, &xBoneOrientation, bWorldRelative)) {

        Asura_Matrix_3x3 xOrientation;
        Asura_Vector_3 xPosition;
        Asura_Vector_3 xBoneOffset = m_xBoneOffset * xBoneOrientation;


        if (bWorldRelative) {


            xPosition = xBonePosition + xBoneOffset;


            if (m_iMarkerPointIndex >= 0) {

                Asura_Vector_3 xMarkerPosition;


                if (m_pxParentAnimation->GetMarkerLocation(m_iMarkerPointIndex, m_uMarkerPointSkinIndex, &xMarkerPosition, &xOrientation, true)) {

                    xPosition = xMarkerPosition * 2.0f - xPosition;

                } else {

                    xPosition = m_pxParentAnimation->GetPosition() * 2.0f - xPosition;
                }

            } else {

                xPosition = m_pxParentAnimation->GetPosition() * 2.0f - xPosition;
            }

        } else {


            xBonePosition += xBoneOffset;
            xPosition = m_xRotation.RotateVector(xBonePosition);


            if (m_iMarkerPointIndex >= 0) {

                Asura_Vector_3 xMarkerPosition;


                if (m_pxParentAnimation->GetMarkerLocation(m_iMarkerPointIndex, m_uMarkerPointSkinIndex, &xMarkerPosition, NULL, false)) {

                    m_xRotation.ToMatrix(xOrientation);
                    xPosition = xMarkerPosition - xPosition;

                } else {

                    m_xRotation.ToMatrix(xOrientation);
                    xPosition = -xPosition;
                }

            } else {

                m_xRotation.ToMatrix(xOrientation);
                xPosition = -xPosition;
            }
        }


        SetCachedPositionAndOrient(xPosition, Asura_Quat(xOrientation), bWorldRelative);

        Asura_Vector_3 xPos;
        Asura_Matrix_3x3 xMat;
        if (GetWorldRelativePosition(&xPos, &xMat)) {

            m_pxAnimation->SetPositionAndOrientation(xPos, xMat);
        }

        return true;

    } else {

        return PARENT::UpdateCachedPosition(pxBoneData, pxSkin, bWorldRelative);
    }
}










// match: 0x00B9D5F0
Asura_AnimationAttachment_ContainerInstance_Internal::Asura_AnimationAttachment_ContainerInstance_Internal(Asura_ClientContainerInstance_Attachment *pxContainerInstance)
    : m_pxContainerInstance(pxContainerInstance)
{
    SetCanBeTestedForLOS(false);



    m_xLastRenderPosition.Zero();
    m_xLastRenderOrient.Zero();
}


// match: 0x00B9D950
void Asura_AnimationAttachment_ContainerInstance_Internal::Render(const Asura_Vector_3 &xPos, const Asura_Matrix_3x3 &xOrient, unsigned int uRenderFlags)
{
    if (m_pxContainerInstance == NULL) { return; }

    Asura_ClientContainerInstance *const pxChild = m_pxContainerInstance->GetChild();
    if (pxChild) {

        const Asura_Container_Attachment &xAttachment = m_pxContainerInstance->GetContainer();
        Asura_ContainerTraversalFlags xTraversalFlags(2);


        if (xAttachment.HasOffset()) {

            Asura_Vector_3 xNewPos;
            Asura_Matrix_3x3 xNewOri;

            xAttachment.ApplyOffset(xPos, xOrient, xNewPos, xNewOri);
            OnPositionChange(xNewPos, xNewOri);

        } else {

            OnPositionChange(xPos, xOrient);
        }
        pxChild->Render(uRenderFlags, xTraversalFlags);
    }
}



// match: 0x00B9DCF0
bool Asura_AnimationAttachment_ContainerInstance_Internal::UpdateCachedPosition(const Asura_Hierarchy_Bone_RestFrame *pxBoneData, const Asura_Hierarchy_Skin *pxSkin, bool bWorldRelative) const
{
    if (Asura_AnimationAttachment::UpdateCachedPosition(pxBoneData, pxSkin, bWorldRelative)) {

        Asura_Vector_3 xPos;
        Asura_Matrix_3x3 xOri;
        if (GetWorldRelativePosition(&xPos, &xOri)) {

            if (m_pxContainerInstance) {


                const Asura_Container_Attachment &xAttachment = m_pxContainerInstance->GetContainer();
                if (xAttachment.HasOffset()) {

                    Asura_Vector_3 xNewPos;
                    Asura_Matrix_3x3 xNewOri;

                    xAttachment.ApplyOffset(xPos, xOri, xNewPos, xNewOri);
                    OnPositionChange(xNewPos, xNewOri);

                } else {

                    OnPositionChange(xPos, xOri);
                }
            }
        }
        return true;
    }

    return false;
}


// match: 0x00B9DEB0
void Asura_AnimationAttachment_ContainerInstance_Internal::OnPositionChange(const Asura_Vector_3 &xNewPos, const Asura_Matrix_3x3 &xNewOrient) const
{

    if (!m_xLastRenderPosition.ApproximatelyEquals(xNewPos) || !m_xLastRenderOrient.ApproximatelyEquals(xNewOrient)) {


        Asura_ClientContainerInstance *const pxChild = m_pxContainerInstance->GetChild();
        if (pxChild) {

            pxChild->OnPositionChange(xNewPos, xNewOrient, true);
        }

        m_xLastRenderPosition = xNewPos;
        m_xLastRenderOrient = xNewOrient;
    }
}
// match: 0x00B9DFB0
void Asura_AnimationAttachment_ContainerInstance_Internal::RenderWithCallback(Asura_AnimationAttachment_RenderCB &xCB, bool bShadow, const unsigned int uRenderFlags) const
{
    if (m_pxContainerInstance && m_pxContainerInstance->GetChild()) {

        m_pxContainerInstance->GetChild()->RenderWithCallback(xCB, bShadow, uRenderFlags);
    }
}



// match: 0x00B9E060
bool Asura_AnimationAttachment_ContainerInstance_Internal::GetTightBoundingSphere(Asura_Vector_3 &xCentre, float &fRadius) const
{
    if (m_pxContainerInstance) {

        return m_pxContainerInstance->GetTightBoundingSphere(fRadius, xCentre);
    }

    return false;
}
// match: 0x00B9E0F0
bool Asura_AnimationAttachment_ContainerInstance_Internal::GetCoarseBoundingSphere(Asura_Vector_3 &xCentre, float &fRadius) const
{
    if (m_pxContainerInstance) {

        return m_pxContainerInstance->GetCoarseBoundingSphere(fRadius, xCentre);
    }

    return false;
}

// match: 0x00B9E180
Asura_AnimationAttachment *Asura_AnimationAttachment_ContainerInstance_Internal::Clone(Asura_Animation *pxParent)
{



    ASURA_ASSERT(0, "Cloning of Asura_AnimationAttachment_ContainerInstance_Internal not fully implemented");
    Asura_AnimationAttachment_ContainerInstance_Internal *pxAttachment = new Asura_AnimationAttachment_ContainerInstance_Internal(NULL);

    pxAttachment->m_pxParentAnimation = pxParent;


    if (m_pxNextAttachment != NULL) {

        pxAttachment->m_pxNextAttachment = m_pxNextAttachment->Clone(pxParent);
    }

    return pxAttachment;
}











// match: 0x00B9E2E0
Asura_AnimationAttachment_ContainerData::Asura_AnimationAttachment_ContainerData(unsigned int uContainerHash, const Asura_Container_InputState &xInputState, unsigned int uOwnerGuid)
    : m_pxInterface(NULL), m_pxClientInstance(NULL), m_uContainerHash(uContainerHash), m_xInputState(xInputState), m_uOwnerGuid(uOwnerGuid), m_uFlags(0u), m_iNumExternalMovement(0)
{


    m_xLastRenderPosition.Zero();
    m_xLastRenderOrient.Zero();
}






// match: 0x00B9E4E0
Asura_AnimationAttachment_ContainerData::Asura_AnimationAttachment_ContainerData(const Asura_AnimationAttachment_ContainerData &xOther)
    : m_pxInterface(NULL), m_pxClientInstance(NULL), m_uContainerHash(xOther.m_uContainerHash), m_xInputState(xOther.m_xInputState), m_uOwnerGuid(xOther.m_uOwnerGuid), m_uFlags(0u), m_iNumExternalMovement(0)
{
    m_xLastRenderPosition.Zero();
    m_xLastRenderOrient.Zero();
}
// match: 0x00B9E5D0
Asura_AnimationAttachment_ContainerData::~Asura_AnimationAttachment_ContainerData()
{
    delete m_pxInterface;

    ASURA_ASSERTF(m_iNumExternalMovement == 0, "Failed to unregister meshes for external movement! (num = %d)", m_iNumExternalMovement);
}



// match: 0x00B9E7D0
void Asura_AnimationAttachment_ContainerData::ChangeState(const Asura_Container_InputState &xInputState, Asura_AnimationAttachment *pxThis)
{
    if (m_xInputState != xInputState) {


        m_xInputState = xInputState;

        if (m_bParentInvisible || m_bDisabled) {


            DestroyInstance(true, pxThis);

        } else {


            CreateInstance(pxThis);

            if (m_pxClientInstance != NULL) {

                Asura_Vector_3 xPos;
                Asura_Matrix_3x3 xOrient;


                pxThis->GetWorldRelativePosition(&xPos, &xOrient);
                m_pxClientInstance->TeleportAndInitialise(xPos, xOrient);
            }
        }
    }
}



// match: 0x00B9EA70
void Asura_AnimationAttachment_ContainerData::OnParentVisibilityChanged(bool bInvisible, Asura_AnimationAttachment *pxThis)
{
    m_bParentInvisible = bInvisible;

    if (m_bParentInvisible || m_bDisabled) {


        DestroyInstance(true, pxThis);

    } else if (m_pxClientInstance == NULL) {

        CreateInstance(pxThis);
    }
}



// match: 0x00B9EB30
void Asura_AnimationAttachment_ContainerData::SetDisabled(bool bDisabled, Asura_AnimationAttachment *pxThis)
{
    m_bDisabled = bDisabled;

    if (m_bParentInvisible || m_bDisabled) {


        DestroyInstance(true, pxThis);

    } else {

    if (m_pxClientInstance == NULL) {

        CreateInstance(pxThis);
    }

    if (m_pxClientInstance != NULL) {

        Asura_Vector_3 xPos;
        Asura_Matrix_3x3 xOrient;

        pxThis->GetWorldRelativePosition(&xPos, &xOrient);
        m_pxClientInstance->TeleportAndInitialise(xPos, xOrient);
    }
    }
}
// match: 0x00B9ECA0
void Asura_AnimationAttachment_ContainerData::SetIgnorePhysics(bool bIgnore, Asura_AnimationAttachment *pxThis)
{

    if (GetIgnorePhysics() != bIgnore) {

        if (m_pxClientInstance != NULL) {

            m_pxClientInstance->SetIgnorePhysics(bIgnore);
        }
    }

    m_bIgnorePhysics = bIgnore;
}





// match: 0x00B9ED90
void Asura_AnimationAttachment_ContainerData::Render(const Asura_Vector_3 &xPos, const Asura_Matrix_3x3 &xOrient, unsigned int uRenderFlags)
{

    if ((uRenderFlags & 0x2000000) && !(uRenderFlags & 0x1000000)) {

        if (m_bRemoveDontRender) {



            uRenderFlags &= ~0x2000000;

        } else {


            return;
        }
    }

    if (m_pxClientInstance != NULL) {

        Asura_ContainerTraversalFlags xTraversalFlags(2);

        if (m_pxClientInstance->CanTraverse(xTraversalFlags)) {

            if (m_bApplyDontRender) {


                uRenderFlags |= 0x2000000;
            }

            OnPositionChange(xPos, xOrient);
            m_pxClientInstance->Render(uRenderFlags, xTraversalFlags);
        }
    }
}




// match: 0x00B9F000
void Asura_AnimationAttachment_ContainerData::OnPositionChange(const Asura_Vector_3 &xNewPos, const Asura_Matrix_3x3 &xNewOrient) const
{

    if (!m_xLastRenderPosition.ApproximatelyEquals(xNewPos) || !m_xLastRenderOrient.ApproximatelyEquals(xNewOrient)) {


        if (m_pxClientInstance != NULL) {

            m_pxClientInstance->OnPositionChange(xNewPos, xNewOrient, true);
        }

        m_xLastRenderPosition = xNewPos;
        m_xLastRenderOrient = xNewOrient;
    }
}

// match: 0x00B9F100
void Asura_AnimationAttachment_ContainerData::RegisterShadow(bool bShadowsDisabled, bool bCSMShadowsDisabled)
{
    if (m_pxClientInstance != NULL) {

        m_pxClientInstance->RegisterShadow(bShadowsDisabled, bCSMShadowsDisabled);
    }
}

// match: 0x00B9F190
void Asura_AnimationAttachment_ContainerData::RenderWithCallback(Asura_AnimationAttachment_RenderCB &xCB, bool bShadow, const unsigned int uRenderFlags) const
{
    if (!m_bRemoveDontRender && (uRenderFlags & 0x2000000)) {


        return;
    }

    if (m_pxClientInstance != NULL && (!bShadow || m_bShouldCallRenderShadow) && !m_bApplyDontRender) {

        m_pxClientInstance->RenderWithCallback(xCB, bShadow, uRenderFlags);
    }
}




// match: 0x00B9F270
bool Asura_AnimationAttachment_ContainerData::GetTightBoundingSphere(Asura_Vector_3 &xCentre, float &fRadius) const
{
    if (m_pxClientInstance != NULL) {

        return m_pxClientInstance->GetTightBoundingSphere(fRadius, xCentre);
    }

    return false;
}
// match: 0x00B9F300
bool Asura_AnimationAttachment_ContainerData::GetCoarseBoundingSphere(Asura_Vector_3 &xCentre, float &fRadius) const
{
    if (m_pxClientInstance != NULL) {

        return m_pxClientInstance->GetCoarseBoundingSphere(fRadius, xCentre);
    }

    return false;
}




// match: 0x00B9F390
void Asura_AnimationAttachment_ContainerData::PreStateChange()
{
    Asura_Container_System::SetDoingStateChange(true);
}




// match: 0x00B9F430
void Asura_AnimationAttachment_ContainerData::PostStateChange()
{
    Asura_Container_System::SetDoingStateChange(false);
}



// match: 0x00B9F490
void Asura_AnimationAttachment_ContainerData::CreateInstance(Asura_AnimationAttachment *pxThis)
{

    UnregisterForExternalMovement();

    const bool bTurnOff = m_xInputState.IsOff();

    if (m_pxClientInstance != NULL) {



        if (m_pxClientInstance->GetContainerHash() != m_uContainerHash || bTurnOff) {

            DestroyInstance(true, pxThis);
        }
    }

    if (m_pxClientInstance == NULL && !bTurnOff) {

        if (m_pxInterface == NULL) {

            m_pxInterface = new Asura_ContainerInterface_ClientInstance;
        }


        if (m_pxInterface == NULL) {

            ASURA_ASSERT(false, "We don't have an \"Asura_ContainerInterface_ClientInstance\" for this attachement.");

        } else {

            m_pxClientInstance = Asura_Container_System::CreateClientInstance(m_uContainerHash, *m_pxInterface, NULL);
        }
    }

    if (m_pxInterface != NULL) {

        m_pxInterface->SetRootInstance(m_pxClientInstance);
    }

    if (m_pxClientInstance != NULL) {




        PreStateChange();
        m_pxClientInstance->ChangeState(m_xInputState);
        m_pxClientInstance->SetAttachedToMarkerPoint();
        PostStateChange();


        Asura_ContainerInstance_Properties xData(NULL, m_uOwnerGuid);

        m_pxClientInstance->Initialise(NULL, xData);


        m_bShouldCallRenderShadow = xData.m_iNumRenderShadow > 0;
        m_bEnableLOSTest = xData.m_iNumLOS > 0;


        RegisterForExternalMovement();

    } else {


        m_bShouldCallRenderShadow = false;
        m_bEnableLOSTest = false;
    }

    pxThis->SetCanBeTestedForLOS(m_bEnableLOSTest);

    ASURA_ASSERTF(m_pxClientInstance || m_uContainerHash == ASURA_HASH_ID_UNSET || m_xInputState.IsOff(), "Failed to create container instance (0x%08x)", m_uContainerHash);



    if (m_bIgnorePhysics) {

        m_bIgnorePhysics = false;
        SetIgnorePhysics(true, pxThis);
    }
}



// match: 0x00B9FB10
void Asura_AnimationAttachment_ContainerData::DestroyInstance(bool bChangingState, Asura_AnimationAttachment *pxThis)
{
    pxThis->SetCanBeTestedForLOS(false);
    if (m_pxClientInstance == NULL) { return; }


    UnregisterForExternalMovement();

    if (bChangingState) {

        PreStateChange();
    }

    Asura_Container_System::DestroyClientInstance(m_pxClientInstance);
    m_pxClientInstance = NULL;

    if (bChangingState) {

        PostStateChange();
    }

}




// match: 0x00B9FBD0
bool Asura_AnimationAttachment_ContainerData::LOSTest(const Asura_LOS_InputData *pxInput, Asura_LOS_OutputData *pxOutput) const
{
    if (m_bParentInvisible || m_bDisabled || !m_bEnableLOSTest) {

        return false;
    }

    if (pxInput->m_uEntityToIgnore == GetOwnerGuid()) {

        return false;
    }

    if (pxInput == NULL || pxOutput == NULL) {

        ASURA_ASSERT(0, "Null pointer");
        return false;
    }

    if (m_pxInterface != NULL) {

        if (m_pxInterface->LOSTest(pxInput, pxOutput)) {


            pxOutput->m_uHitEntity = GetOwnerGuid();

            pxOutput->m_iHitAttachmentID = -1;
            return true;
        }
    }

    return false;
}








// vtable: 0x0191FBFC
class Asura_Container_Functor_RegisterForExternalMovement : public Asura_Container_ClientFunctor {
public:
    // match: 0x00B9FE50
    Asura_Container_Functor_RegisterForExternalMovement(Asura_ContainerInterface_ClientInstance *pxInterface, int &iCount, bool bRegister) : m_xInterfaceHandle(pxInterface->GetHandle()), m_iCount(iCount), m_bRegister(bRegister) { }
    // match: 0x00BA0270
    virtual void Process(const Asura_ClientContainerInstance *pxEntry)
    {
        if (pxEntry->GetClassification() == 1) {

            ProcessMesh(static_cast<const Asura_ClientContainerInstance_Mesh *>(pxEntry));
        }
    }
    // match: 0x00BA02E0
    void ProcessMesh(const Asura_ClientContainerInstance_Mesh *pxMesh)
    {
        const Asura_Physics_Object *pxPhysics = pxMesh->GetPhysicsObject();
        if (pxPhysics) {

            ASURA_PHYSICS_OBJECT_TYPE eType = pxPhysics->GetType();
            if (eType == ASURA_PHYSICS_OBJECT_DYNAMIC || eType == ASURA_PHYSICS_OBJECT_EXTERNALCONTROL) {

                Asura_ContainerIdentifier_ClientInstance xIdentifier(m_xInterfaceHandle, pxMesh->GetUniqueID(), 0);

                if (m_bRegister) {

                    Asura_Container_System::RegisterExternalMovement(xIdentifier);
                    m_iCount++;

                } else {

                    Asura_Container_System::UnregisterExternalMovement(xIdentifier);
                    m_iCount--;
                }
            }
        }
    }

protected:
    Asura_Container_Handle m_xInterfaceHandle;
    int &m_iCount;
    bool m_bRegister;
};




// match: 0x00B9FD80
void Asura_AnimationAttachment_ContainerData::RegisterForExternalMovement()
{
    if (m_pxClientInstance == NULL || m_pxInterface == NULL) {

        return;
    }

    Asura_Container_Functor_RegisterForExternalMovement xFunctor(m_pxInterface, m_iNumExternalMovement, true);
    m_pxInterface->TraverseMeshes(xFunctor);
}




// match: 0x00BA05A0
void Asura_AnimationAttachment_ContainerData::UnregisterForExternalMovement()
{
    if (m_iNumExternalMovement == 0 || m_pxClientInstance == NULL || m_pxInterface == NULL) {

        return;
    }

    Asura_Container_Functor_RegisterForExternalMovement xFunctor(m_pxInterface, m_iNumExternalMovement, false);
    m_pxInterface->TraverseMeshes(xFunctor);

    ASURA_ASSERTF(m_iNumExternalMovement == 0, "Failed to unregister meshes for external movement! (num = %d)", m_iNumExternalMovement);
}








// match: 0x00BA0700
Asura_AnimationAttachment_ClientContainerInstance::Asura_AnimationAttachment_ClientContainerInstance(unsigned int uContainerHash, const Asura_Container_InputState &xInputState, unsigned int uOwnerGuid)
    : m_xData(uContainerHash, xInputState, uOwnerGuid)
{
    SetCanBeTestedForLOS(false);
    m_xData.CreateInstance(this);
} // pdbx: the closing brace's line entry is line 2596

// match: 0x00BA0B70
Asura_AnimationAttachment_ClientContainerInstance::Asura_AnimationAttachment_ClientContainerInstance(const Asura_AnimationAttachment_ClientContainerInstance *pxOther)
    : Asura_AnimationAttachment(pxOther), m_xData(pxOther->m_xData)
{
    SetCanBeTestedForLOS(false);

    m_xData.CreateInstance(this);
}
// match: 0x00BA0C10
Asura_AnimationAttachment_ClientContainerInstance::~Asura_AnimationAttachment_ClientContainerInstance()
{
    m_xData.DestroyInstance(false, this);
} // pdbx: the closing brace's line entry is line 2610
// match: 0x00BA0C90
bool Asura_AnimationAttachment_ClientContainerInstance::LinkAttachment(Asura_Animation *pxParentAnimation, unsigned int uMarkerHash, bool bDeleteWhenUnlinked)
{
    if (Asura_AnimationAttachment::LinkAttachment(pxParentAnimation, uMarkerHash, bDeleteWhenUnlinked)) {

        m_xData.SetDisabled(false, this);
        return true;
    }

    return false;
}
// match: 0x00BA0D20
void Asura_AnimationAttachment_ClientContainerInstance::UnlinkAttachment()
{
    m_xData.SetDisabled(true, this);

    Asura_AnimationAttachment::UnlinkAttachment();
}
// match: 0x00BA0D90
bool Asura_AnimationAttachment_ClientContainerInstance::MoveAttachment(Asura_Animation *pxParentAnimation, const char *pszMarkerName, bool bDeleteWhenUnlinked)
{
    if (IsLinked()) {

        Asura_AnimationAttachment::UnlinkAttachment();
    }

    return Asura_AnimationAttachment::LinkAttachment(pxParentAnimation, pszMarkerName, bDeleteWhenUnlinked);
}
// match: 0x00BA0E10
bool Asura_AnimationAttachment_ClientContainerInstance::MoveAttachment(Asura_Animation *pxParentAnimation, unsigned int uMarkerHash, bool bDeleteWhenUnlinked)
{
    if (IsLinked()) {

        Asura_AnimationAttachment::UnlinkAttachment();
    }

    return Asura_AnimationAttachment::LinkAttachment(pxParentAnimation, uMarkerHash, bDeleteWhenUnlinked);
}



// match: 0x00BA0E90
bool Asura_AnimationAttachment_ClientContainerInstance::UpdateCachedPosition(const Asura_Hierarchy_Bone_RestFrame *pxBoneData, const Asura_Hierarchy_Skin *pxSkin, bool bWorldRelative) const
{
    if (Asura_AnimationAttachment::UpdateCachedPosition(pxBoneData, pxSkin, bWorldRelative)) {

        Asura_Vector_3 xPos;
        Asura_Matrix_3x3 xOri;
        if (GetWorldRelativePosition(&xPos, &xOri)) {

            m_xData.OnPositionChange(xPos, xOri);
        }
        return true;
    }
    return false;
}


// match: 0x00BA0FA0
void Asura_AnimationAttachment_ClientContainerInstance::ApplyLinearImpulseFromMsg(const Asura_Vector_3 &xSourcePos, const Asura_Vector_3 &xDirectionFromMsg, const Asura_Vector_3 &xOffsetFromCentreOfMass, const ApplyForceMsg_ImpulseData &xImpulseData, int iRigidBodyHandle)
{
    if (!Asura_Network::IsServer()) {

        ASURA_ASSERT(0, "Only server can call ApplyLinearImpulseFromMsg!");
        return;
    }

    if (GetClientContainerInstance()) {

        Asura_Container_ClientFunctor_ApplyImpulse xFunctor(xSourcePos, xDirectionFromMsg, xOffsetFromCentreOfMass, xImpulseData, iRigidBodyHandle);
        GetClientContainerInstance()->Traverse(xFunctor);
    }
}




// match: 0x00BA1340
Asura_AnimationAttachment *Asura_AnimationAttachment_ClientContainerInstance::Clone(Asura_Animation *pxParent)
{
    Asura_AnimationAttachment_ClientContainerInstance *pxAttachment;
    pxAttachment = new Asura_AnimationAttachment_ClientContainerInstance(this);

    pxAttachment->m_pxParentAnimation = pxParent;


    if (m_pxNextAttachment != NULL) {

        pxAttachment->m_pxNextAttachment = m_pxNextAttachment->Clone(pxParent);
    }

    return pxAttachment;
}

// match: 0x00BA1440
void Asura_AnimationAttachment_ClientContainerInstance::DebugRenderMarkerPoints()
{
    Asura_Animation *pxAnim = GetAttachedAnimation();
    if (pxAnim != NULL) {

        pxAnim->DebugRenderMarkerPoints(0u);
    }
}



// vtable: 0x0191FCDC
class AnimSearch_Functor : public Asura_Container_ClientFunctor {
public:
    // match: 0x00BA16B0
    AnimSearch_Functor() : m_pxFoundAnim(NULL) { }
    virtual ~AnimSearch_Functor() { } // match: 0x00BA1720

    // match: 0x00BA1780
    virtual void Process(const Asura_ClientContainerInstance *pxEntry)
    {
        m_pxFoundAnim = pxEntry->GetAnimation();
        if (m_pxFoundAnim) {

            SetDone();
        }
    }
    // match: 0x00BA1840
    const Asura_Animation *GetFoundAnimation() const { return m_pxFoundAnim; }
protected:
    const Asura_Animation *m_pxFoundAnim;
};




// match: 0x00BA14C0
Asura_Animation *Asura_AnimationAttachment_ClientContainerInstance::GetAttachedAnimation() const
{
    AnimSearch_Functor xFunctor;

    const Asura_ClientContainerInstance *pxInstance = GetClientContainerInstance();
    if (pxInstance) {

        pxInstance->Traverse(xFunctor);
    }




    return const_cast<Asura_Animation *>(xFunctor.GetFoundAnimation());
}










// match: 0x00BA18F0
Asura_AnimationAttachment_BoneRelativeClientContainerInstance::Asura_AnimationAttachment_BoneRelativeClientContainerInstance(unsigned int uContainerHash, const Asura_Container_InputState &xInputState, unsigned int uOwnerGuid)
    : m_xData(uContainerHash, xInputState, uOwnerGuid)
{
    SetCanBeTestedForLOS(false);
    m_xData.CreateInstance(this);
}

// match: 0x00BA1DB0
Asura_AnimationAttachment_BoneRelativeClientContainerInstance::Asura_AnimationAttachment_BoneRelativeClientContainerInstance(const Asura_AnimationAttachment_BoneRelativeClientContainerInstance *pxOther)
    : Asura_AnimationAttachment_BoneRelative(pxOther), m_xData(pxOther->m_xData)
{
    SetCanBeTestedForLOS(false);
    m_xData.CreateInstance(this);
}

// match: 0x00BA1E60
Asura_AnimationAttachment_BoneRelativeClientContainerInstance::~Asura_AnimationAttachment_BoneRelativeClientContainerInstance() {
    m_xData.DestroyInstance(false, this);
} // pdbx: the closing brace's line entry is line 2787



// match: 0x00BA1EF0
Asura_AnimationAttachment *Asura_AnimationAttachment_BoneRelativeClientContainerInstance::Clone(Asura_Animation *pxParent)
{
    Asura_AnimationAttachment_BoneRelativeClientContainerInstance *pxAttachment;
    pxAttachment = new Asura_AnimationAttachment_BoneRelativeClientContainerInstance(this);

    pxAttachment->m_pxParentAnimation = pxParent;


    if (m_pxNextAttachment != NULL) {

        pxAttachment->m_pxNextAttachment = m_pxNextAttachment->Clone(pxParent);
    }

    return pxAttachment;
}


// match: 0x00BA1FF0
bool Asura_AnimationAttachment_BoneRelativeClientContainerInstance::UpdateCachedPosition(const Asura_Hierarchy_Bone_RestFrame *pxBoneData, const Asura_Hierarchy_Skin *pxSkin, bool bWorldRelative) const
{
    if (m_iBoneID < 0) {


        SetCachedPositionAndOrient(m_xBoneRelativePosition, m_xBoneRelativeOrientation, bWorldRelative);

        Asura_Vector_3 xPos;
        Asura_Matrix_3x3 xMat;
        if (GetWorldRelativePosition(&xPos, &xMat)) {

            m_xData.OnPositionChange(xPos, xMat);
        }
        return true;
    }

    if (Asura_AnimationAttachment_BoneRelative::UpdateCachedPosition(pxBoneData, pxSkin, bWorldRelative)) {

        Asura_Vector_3 xPos;
        Asura_Matrix_3x3 xMat;
        if (GetWorldRelativePosition(&xPos, &xMat)) {

            m_xData.OnPositionChange(xPos, xMat);
        }
    }
    return false;
}

// match: 0x00BA21B0
bool Asura_AnimationAttachment_BoneRelativeClientContainerInstance::LinkAttachment(Asura_Animation *pxParentAnimation, unsigned int uMarkerHash, bool bDeleteWhenUnlinked)
{
    if (Asura_AnimationAttachment::LinkAttachment(pxParentAnimation, uMarkerHash, bDeleteWhenUnlinked)) {

        m_xData.SetDisabled(false, this);
        return true;
    }

    return false;
}
// match: 0x00BA2240
void Asura_AnimationAttachment_BoneRelativeClientContainerInstance::UnlinkAttachment()
{
    m_xData.SetDisabled(true, this);

    Asura_AnimationAttachment::UnlinkAttachment();
}
// pdbx: globals the PDB places in Asura_AnimationAttachment.obj (their lines are not recorded):
//   0x0191EF14  const unsigned int uASURA_MAX_NUM_CONTAINER_INPUTS;
//   0x0191EF18  const float fASURA_RAGDOLL_ALLOWED_JOINT_SEPERATION_THRESHOLD;
//   0x0191EF1C  const float fASURA_RAGDOLL_DEFAULT_COLLOBJECT_DRAG;
//   0x0191EF20  const float fASURA_PFX_PHYSICS_FRAMERATE;
//   0x0191EF24  const float LargeFloat;
//   0x0191EF28  const float Pi;
//   0x0191EF2C  const float fSQRT_2;
//   0x01A2C29C  const char *szPFX_EFFECT_STATS_LOGFILE;
//   0x01A2C2A0  const char *szPFX_SOURCE_STATS_LOGFILE;
//   0x01A42175  unsigned char ucIgnore;
//   0x01A42176  unsigned char ucIgnore;
//   0x01A42178  const float fONE_OVER_SQRT_2;
//   0x01A4217C  const float fASURA_PFX_PHYSICS_TIMESLICE;
// pdbx: functions the PDB places in Asura_AnimationAttachment.obj whose lines are in other files (or that have none):
//   0x00B974E0  Asura_Animation::GetTightBoundingSphereRadius  c:\sourcecode\asura_root\asura\independent\animation\asura_animation.h:189
//   0x00B97670  Asura_Animation::GetCoarseBoundingSphereRadius  c:\sourcecode\asura_root\asura\independent\animation\asura_animation.h:190
//   0x00B97550  Asura_Animation::GetBoundingSphereCentre  c:\sourcecode\asura_root\asura\independent\animation\asura_animation.h:192
//   0x00B96830  Asura_Animation::GetMovementOffset  c:\sourcecode\asura_root\asura\independent\animation\asura_animation.h:198
//   0x00B96500  Asura_Animation::GetNumTimerUpdatesAtLastBoneUpdate  c:\sourcecode\asura_root\asura\independent\animation\asura_animation.h:591
//   0x00B968B0  Asura_Animation_ControllerData::GetMovementOffset  c:\sourcecode\asura_root\asura\independent\animation\asura_animation_controllerdata.h:97
//   0x00B94650  Asura_AnimationAttachment::~Asura_AnimationAttachment  c:\sourcecode\asura_root\asura\independent\animation\asura_animationattachment.h:65
//   0x00B94220  Asura_AnimationAttachment::LinkAttachment_BoneRelative  c:\sourcecode\asura_root\asura\independent\animation\asura_animationattachment.h:78
//   0x00B94260  Asura_AnimationAttachment::NeedsDeleting  c:\sourcecode\asura_root\asura\independent\animation\asura_animationattachment.h:84
//   0x00B942A0  Asura_AnimationAttachment::OnParentVisibilityChanged  c:\sourcecode\asura_root\asura\independent\animation\asura_animationattachment.h:87
//   0x00B942E0  Asura_AnimationAttachment::OnParentTeleport  c:\sourcecode\asura_root\asura\independent\animation\asura_animationattachment.h:90
//   0x00B9D790  Asura_AnimationAttachment::SetCanBeTestedForLOS  c:\sourcecode\asura_root\asura\independent\animation\asura_animationattachment.h:96
//   0x00B94320  Asura_AnimationAttachment::LOSTest  c:\sourcecode\asura_root\asura\independent\animation\asura_animationattachment.h:102
//   0x00B94DE0  Asura_AnimationAttachment::SetDeleteWhenUnlinked  c:\sourcecode\asura_root\asura\independent\animation\asura_animationattachment.h:107
//   0x00B94360  Asura_AnimationAttachment::GetAttachedAnimation  c:\sourcecode\asura_root\asura\independent\animation\asura_animationattachment.h:134
//   0x00B978E0  Asura_AnimationAttachment::GetParentAnimation  c:\sourcecode\asura_root\asura\independent\animation\asura_animationattachment.h:137
//   0x00B943A0  Asura_AnimationAttachment::Update  c:\sourcecode\asura_root\asura\independent\animation\asura_animationattachment.h:141
//   0x00B943E0  Asura_AnimationAttachment::DebugRenderMarkerPoints  c:\sourcecode\asura_root\asura\independent\animation\asura_animationattachment.h:146
//   0x00B94420  Asura_AnimationAttachment::SetAlpha  c:\sourcecode\asura_root\asura\independent\animation\asura_animationattachment.h:150
//   0x00B94460  Asura_AnimationAttachment::SetRGB  c:\sourcecode\asura_root\asura\independent\animation\asura_animationattachment.h:151
//   0x00B95170  Asura_AnimationAttachment::IsLinked  c:\sourcecode\asura_root\asura\independent\animation\asura_animationattachment.h:171
//   0x00B944A0  Asura_AnimationAttachment::Render  c:\sourcecode\asura_root\asura\independent\animation\asura_animationattachment.h:194
//   0x00B944E0  Asura_AnimationAttachment::RenderWithCallback  c:\sourcecode\asura_root\asura\independent\animation\asura_animationattachment.h:195
//   0x00B94520  Asura_AnimationAttachment::GetTightBoundingSphere  c:\sourcecode\asura_root\asura\independent\animation\asura_animationattachment.h:197
//   0x00B94560  Asura_AnimationAttachment::GetCoarseBoundingSphere  c:\sourcecode\asura_root\asura\independent\animation\asura_animationattachment.h:198
//   0x00B945A0  Asura_AnimationAttachment::OnParentDeletion  c:\sourcecode\asura_root\asura\independent\animation\asura_animationattachment.h:208
//   0x00B96D70  Asura_AnimationAttachment_Animation::GetAttachedAnimation  c:\sourcecode\asura_root\asura\independent\animation\asura_animationattachment.h:281
//   0x00B96E00  Asura_AnimationAttachment_Animation::GetStaticClassHash  c:\sourcecode\asura_root\asura\independent\animation\asura_animationattachment.h:302
//   0x00B96DB0  Asura_AnimationAttachment_Animation::GetClassHash  c:\sourcecode\asura_root\asura\independent\animation\asura_animationattachment.h:303
//   0x00B981F0  Asura_AnimationAttachment_Corona::GetStaticClassHash  c:\sourcecode\asura_root\asura\independent\animation\asura_animationattachment.h:341
//   0x00B981A0  Asura_AnimationAttachment_Corona::GetClassHash  c:\sourcecode\asura_root\asura\independent\animation\asura_animationattachment.h:342
//   0x00B98970  Asura_AnimationAttachment_Ragdoll::GetStaticClassHash  c:\sourcecode\asura_root\asura\independent\animation\asura_animationattachment.h:388
//   0x00B98920  Asura_AnimationAttachment_Ragdoll::GetClassHash  c:\sourcecode\asura_root\asura\independent\animation\asura_animationattachment.h:389
//   0x00B9A470  Asura_AnimationAttachment_BoneRelative::Asura_AnimationAttachment_BoneRelative  c:\sourcecode\asura_root\asura\independent\animation\asura_animationattachment.h:426
//   0x00B99CC0  Asura_AnimationAttachment_BoneRelative::GetBoneRelativePosition  c:\sourcecode\asura_root\asura\independent\animation\asura_animationattachment.h:431
//   0x00B99D00  Asura_AnimationAttachment_BoneRelative::GetBoneRelativeOrientation  c:\sourcecode\asura_root\asura\independent\animation\asura_animationattachment.h:432
//   0x00B99D40  Asura_AnimationAttachment_BoneRelative::GetBoneID  c:\sourcecode\asura_root\asura\independent\animation\asura_animationattachment.h:433
//   0x00B99D80  Asura_AnimationAttachment_BoneRelative::SetBoneRelativePosition  c:\sourcecode\asura_root\asura\independent\animation\asura_animationattachment.h:434
//   0x00B99DE0  Asura_AnimationAttachment_BoneRelative::SetBoneRelativeOrientation  c:\sourcecode\asura_root\asura\independent\animation\asura_animationattachment.h:435
//   0x00B99E90  Asura_AnimationAttachment_BoneRelative::GetStaticClassHash  c:\sourcecode\asura_root\asura\independent\animation\asura_animationattachment.h:442
//   0x00B99E40  Asura_AnimationAttachment_BoneRelative::GetClassHash  c:\sourcecode\asura_root\asura\independent\animation\asura_animationattachment.h:443
//   0x00B9A540  Asura_AnimationAttachment_BoneRelativeAnimation::GetStaticClassHash  c:\sourcecode\asura_root\asura\independent\animation\asura_animationattachment.h:483
//   0x00B9A4F0  Asura_AnimationAttachment_BoneRelativeAnimation::GetClassHash  c:\sourcecode\asura_root\asura\independent\animation\asura_animationattachment.h:484
//   0x00B9A580  Asura_AnimationAttachment_BoneRelativeAnimation::GetAttachedAnimation  c:\sourcecode\asura_root\asura\independent\animation\asura_animationattachment.h:496
//   0x00B9B220  Asura_AnimationAttachment_Projector::GetStaticClassHash  c:\sourcecode\asura_root\asura\independent\animation\asura_animationattachment.h:528
//   0x00B9B1D0  Asura_AnimationAttachment_Projector::GetClassHash  c:\sourcecode\asura_root\asura\independent\animation\asura_animationattachment.h:529
//   0x00B9BA50  Asura_AnimationAttachment_PFX::GetStaticClassHash  c:\sourcecode\asura_root\asura\independent\animation\asura_animationattachment.h:574
//   0x00B9BA00  Asura_AnimationAttachment_PFX::GetClassHash  c:\sourcecode\asura_root\asura\independent\animation\asura_animationattachment.h:575
//   0x00B9C390  Asura_AnimationAttachment_BoneRelativePFX::GetStaticClassHash  c:\sourcecode\asura_root\asura\independent\animation\asura_animationattachment.h:622
//   0x00B9C340  Asura_AnimationAttachment_BoneRelativePFX::GetClassHash  c:\sourcecode\asura_root\asura\independent\animation\asura_animationattachment.h:623
//   0x00B9CC60  Asura_AnimationAttachment_Sticky::GetStaticClassHash  c:\sourcecode\asura_root\asura\independent\animation\asura_animationattachment.h:682
//   0x00B9CC10  Asura_AnimationAttachment_Sticky::GetClassHash  c:\sourcecode\asura_root\asura\independent\animation\asura_animationattachment.h:683
//   0x00B9D8F0  Asura_AnimationAttachment_ContainerInstance_Internal::~Asura_AnimationAttachment_ContainerInstance_Internal  c:\sourcecode\asura_root\asura\independent\animation\asura_animationattachment.h:738
//   0x00B9D840  Asura_AnimationAttachment_ContainerInstance_Internal::GetStaticClassHash  c:\sourcecode\asura_root\asura\independent\animation\asura_animationattachment.h:743
//   0x00B9D7F0  Asura_AnimationAttachment_ContainerInstance_Internal::GetClassHash  c:\sourcecode\asura_root\asura\independent\animation\asura_animationattachment.h:744
//   0x00B9FD40  Asura_AnimationAttachment_ContainerData::GetOwnerGuid  c:\sourcecode\asura_root\asura\independent\animation\asura_animationattachment.h:800
//   0x00B9ED40  Asura_AnimationAttachment_ContainerData::GetIgnorePhysics  c:\sourcecode\asura_root\asura\independent\animation\asura_animationattachment.h:833
//   0x00BA07A0  Asura_AnimationAttachment_ClientContainerInstance::OnParentVisibilityChanged  c:\sourcecode\asura_root\asura\independent\animation\asura_animationattachment.h:890
//   0x00BA0800  Asura_AnimationAttachment_ClientContainerInstance::LinkAttachment  c:\sourcecode\asura_root\asura\independent\animation\asura_animationattachment.h:892
//   0x00BA0870  Asura_AnimationAttachment_ClientContainerInstance::Render  c:\sourcecode\asura_root\asura\independent\animation\asura_animationattachment.h:899
//   0x00BA08E0  Asura_AnimationAttachment_ClientContainerInstance::RenderWithCallback  c:\sourcecode\asura_root\asura\independent\animation\asura_animationattachment.h:901
//   0x00BA10F0  Asura_AnimationAttachment_ClientContainerInstance::GetClientContainerInstance  c:\sourcecode\asura_root\asura\independent\animation\asura_animationattachment.h:924
//   0x00BA15A0  Asura_AnimationAttachment_ClientContainerInstance::GetClientContainerInstance  c:\sourcecode\asura_root\asura\independent\animation\asura_animationattachment.h:925
//   0x00BA0950  Asura_AnimationAttachment_ClientContainerInstance::LOSTest  c:\sourcecode\asura_root\asura\independent\animation\asura_animationattachment.h:930
//   0x00BA0A00  Asura_AnimationAttachment_ClientContainerInstance::GetStaticClassHash  c:\sourcecode\asura_root\asura\independent\animation\asura_animationattachment.h:941
//   0x00BA09B0  Asura_AnimationAttachment_ClientContainerInstance::GetClassHash  c:\sourcecode\asura_root\asura\independent\animation\asura_animationattachment.h:942
//   0x00BA0A40  Asura_AnimationAttachment_ClientContainerInstance::GetTightBoundingSphere  c:\sourcecode\asura_root\asura\independent\animation\asura_animationattachment.h:945
//   0x00BA0AA0  Asura_AnimationAttachment_ClientContainerInstance::GetCoarseBoundingSphere  c:\sourcecode\asura_root\asura\independent\animation\asura_animationattachment.h:946
//   0x00BA19A0  Asura_AnimationAttachment_BoneRelativeClientContainerInstance::OnParentVisibilityChanged  c:\sourcecode\asura_root\asura\independent\animation\asura_animationattachment.h:989
//   0x00BA1A10  Asura_AnimationAttachment_BoneRelativeClientContainerInstance::LinkAttachment  c:\sourcecode\asura_root\asura\independent\animation\asura_animationattachment.h:991
//   0x00BA1A80  Asura_AnimationAttachment_BoneRelativeClientContainerInstance::LOSTest  c:\sourcecode\asura_root\asura\independent\animation\asura_animationattachment.h:1016
//   0x00BA1B40  Asura_AnimationAttachment_BoneRelativeClientContainerInstance::GetStaticClassHash  c:\sourcecode\asura_root\asura\independent\animation\asura_animationattachment.h:1024
//   0x00BA1AF0  Asura_AnimationAttachment_BoneRelativeClientContainerInstance::GetClassHash  c:\sourcecode\asura_root\asura\independent\animation\asura_animationattachment.h:1025
//   0x00BA1B80  Asura_AnimationAttachment_BoneRelativeClientContainerInstance::Render  c:\sourcecode\asura_root\asura\independent\animation\asura_animationattachment.h:1028
//   0x00BA1BF0  Asura_AnimationAttachment_BoneRelativeClientContainerInstance::RenderWithCallback  c:\sourcecode\asura_root\asura\independent\animation\asura_animationattachment.h:1030
//   0x00BA1C60  Asura_AnimationAttachment_BoneRelativeClientContainerInstance::GetTightBoundingSphere  c:\sourcecode\asura_root\asura\independent\animation\asura_animationattachment.h:1034
//   0x00BA1CD0  Asura_AnimationAttachment_BoneRelativeClientContainerInstance::GetCoarseBoundingSphere  c:\sourcecode\asura_root\asura\independent\animation\asura_animationattachment.h:1035
//   0x00BA2B00  Asura_FixedArray<unsigned int,8>::Asura_FixedArray<unsigned int,8>  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_fixedarray.h:49
//   0x00BA2B40  Asura_FixedArray<unsigned int,8>::~Asura_FixedArray<unsigned int,8>  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_fixedarray.h:54
//   0x00BA2C30  Asura_FixedArray<unsigned int,8>::operator[]  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_fixedarray.h:59
//   0x00BA2B80  Asura_FixedArray<unsigned int,8>::operator[]  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_fixedarray.h:66
//   0x00BA24C0  Asura_Hashed_List<Asura_ClientEntity_PhysicalObject>::FindObject  c:\sourcecode\asura_root\asura\independent\core\asura_hashedlist.h:193
//   0x00BA2460  Asura_Hashed_List<Asura_ClientEntity_PhysicalObject>::FindEntity  c:\sourcecode\asura_root\asura\independent\core\asura_hashedlist.h:222
//   0x00BA2800  Asura_Hashed_List<Asura_ClientEntity_PhysicalObject>::GetHashIndex  c:\sourcecode\asura_root\asura\independent\core\asura_hashedlist.h:227
//   0x00B9D6A0  Asura_Matrix_3x3::Zero  c:\sourcecode\asura_root\asura\independent\core\asura_maths.h:900
//   0x00BA2850  Asura_TrackingHandlePool_Node<Asura_Corona>::GetPointer  c:\sourcecode\asura_root\asura\independent\core\asura_mempool.h:762
//   0x00BA29F0  Asura_TrackingHandlePool_Node<Asura_Physics_Ragdoll>::GetPointer  c:\sourcecode\asura_root\asura\independent\core\asura_mempool.h:762
//   0x00BA22B0  Asura_TrackingHandlePool<Asura_Corona>::GetPointer  c:\sourcecode\asura_root\asura\independent\core\asura_mempool.h:983
//   0x00BA26B0  Asura_TrackingHandlePool<Asura_Physics_Ragdoll>::GetPointer  c:\sourcecode\asura_root\asura\independent\core\asura_mempool.h:983
//   0x00BA2620  Asura_TrackingHandlePool<Asura_Corona>::FindNodeWithHandle  c:\sourcecode\asura_root\asura\independent\core\asura_mempool.h:1079
//   0x00BA2960  Asura_TrackingHandlePool<Asura_Physics_Ragdoll>::FindNodeWithHandle  c:\sourcecode\asura_root\asura\independent\core\asura_mempool.h:1079
//   0x00BA2400  Asura_MempoolFactory_Template<Asura_Physics_Ragdoll>::GetInstancePointer  c:\sourcecode\asura_root\asura\independent\core\asura_mempoolfactory_template.h:82
//   0x00B9FFA0  Asura_Container_ClientFunctor::Asura_Container_ClientFunctor  c:\sourcecode\asura_root\asura\independent\entity\container\asura_clientcontainerinstance.h:58
//   0x00B9FA30  Asura_ContainerInstance_Properties::Asura_ContainerInstance_Properties  c:\sourcecode\asura_root\asura\independent\entity\container\asura_clientcontainerinstance.h:198
//   0x00BA15E0  Asura_ClientContainerInstance::Traverse  c:\sourcecode\asura_root\asura\independent\entity\container\asura_clientcontainerinstance.h:427
//   0x00BA1170  Asura_ClientContainerInstance::Traverse  c:\sourcecode\asura_root\asura\independent\entity\container\asura_clientcontainerinstance.h:428
//   0x00BA04A0  Asura_ClientContainerInstance_Mesh::GetPhysicsObject  c:\sourcecode\asura_root\asura\independent\entity\container\asura_clientcontainerinstance.h:570
//   0x00B9DC70  Asura_ClientContainerInstance_Attachment::GetChild  c:\sourcecode\asura_root\asura\independent\entity\container\asura_clientcontainerinstance.h:1135
//   0x00B9DCB0  Asura_ClientContainerInstance_Attachment::GetContainer  c:\sourcecode\asura_root\asura\independent\entity\container\asura_clientcontainerinstance.h:1170
//   0x00B9FAC0  Asura_ContainerInterface_ClientInstance::SetRootInstance  c:\sourcecode\asura_root\asura\independent\entity\container\asura_clientcontainerinstance.h:2043
//   0x00BA01C0  Asura_ContainerInterface_ClientInstance::GetHandle  c:\sourcecode\asura_root\asura\independent\entity\container\asura_clientcontainerinstance.h:2053
//   0x00B9DAF0  Asura_Container_Attachment::HasOffset  c:\sourcecode\asura_root\asura\independent\entity\container\asura_container.h:654
//   0x00B9F3F0  Asura_Container_System::SetDoingStateChange  c:\sourcecode\asura_root\asura\independent\entity\container\asura_container_system.h:266
//   0x00BA1240  Asura_ContainerTraversalFlags::Asura_ContainerTraversalFlags  c:\sourcecode\asura_root\asura\independent\entity\container\asura_containerinstance.h:52
//   0x00B9DB40  Asura_ContainerTraversalFlags::Asura_ContainerTraversalFlags  c:\sourcecode\asura_root\asura\independent\entity\container\asura_containerinstance.h:53
//   0x00B9FF40  Asura_ContainerTraversalFlags::Reset  c:\sourcecode\asura_root\asura\independent\entity\container\asura_containerinstance.h:62
//   0x00B9DBA0  Asura_ContainerTraversalFlags::Reset  c:\sourcecode\asura_root\asura\independent\entity\container\asura_containerinstance.h:63
//   0x00B9DC10  Asura_ContainerTraversalFlags::SetFlags  c:\sourcecode\asura_root\asura\independent\entity\container\asura_containerinstance.h:76
//   0x00B9EF50  Asura_ContainerTraversalFlags::CanTraverse  c:\sourcecode\asura_root\asura\independent\entity\container\asura_containerinstance.h:133
//   0x00B9FEE0  Asura_Container_Functor::GetTraversalFlags  c:\sourcecode\asura_root\asura\independent\entity\container\asura_containerinstance.h:207
//   0x00BA1800  Asura_Container_Functor::SetDone  c:\sourcecode\asura_root\asura\independent\entity\container\asura_containerinstance.h:210
//   0x00BA0000  Asura_Container_Functor::Asura_Container_Functor  c:\sourcecode\asura_root\asura\independent\entity\container\asura_containerinstance.h:218
//   0x00BA00C0  Asura_Container_Functor::~Asura_Container_Functor  c:\sourcecode\asura_root\asura\independent\entity\container\asura_containerinstance.h:219
//   0x00BA0220  Asura_Container_Handle::Asura_Container_Handle  c:\sourcecode\asura_root\asura\independent\entity\container\asura_containerinstance.h:249
//   0x00BA0420  Asura_ContainerInstance::GetUniqueID  c:\sourcecode\asura_root\asura\independent\entity\container\asura_containerinstance.h:307
//   0x00B9EEF0  Asura_ContainerInstance::CanTraverse  c:\sourcecode\asura_root\asura\independent\entity\container\asura_containerinstance.h:368
//   0x00B9F9F0  Asura_ContainerState::GetOffStateHash  c:\sourcecode\asura_root\asura\independent\entity\container\asura_containerstate.h:114
//   0x00B9F970  Asura_ContainerState::IsOff  c:\sourcecode\asura_root\asura\independent\entity\container\asura_containerstate.h:118
//   0x00B9E3C0  Asura_Container_InputState::Asura_Container_InputState  c:\sourcecode\asura_root\asura\independent\entity\container\asura_containerstate.h:219
//   0x00B9E430  Asura_Container_InputState::operator=  c:\sourcecode\asura_root\asura\independent\entity\container\asura_containerstate.h:285
//   0x00B9E9B0  Asura_Container_InputState::operator==  c:\sourcecode\asura_root\asura\independent\entity\container\asura_containerstate.h:296
//   0x00B9E940  Asura_Container_InputState::operator!=  c:\sourcecode\asura_root\asura\independent\entity\container\asura_containerstate.h:309
//   0x00B9F8D0  Asura_Container_InputState::IsOff  c:\sourcecode\asura_root\asura\independent\entity\container\asura_containerstate.h:313
//   0x00B97920  Asura_ClientEntity_PhysicalObject::FindEntity  c:\sourcecode\asura_root\asura\independent\entity\physicalobject\asura_cliententity_physicalobject.h:300
//   0x00B9B6B0  Asura_Photon::SetPosition  c:\sourcecode\asura_root\asura\independent\light\asura_photon.h:92
//   0x00B9B720  Asura_Photon::SetOrientation  c:\sourcecode\asura_root\asura\independent\light\asura_photon.h:199
//   0x00BA1130  Asura_Network::IsServer  c:\sourcecode\asura_root\asura\independent\network\asura_network.h:192
//   0x00BA0460  Asura_Physics_Object::GetType  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_object.h:67
//   0x00B99080  Asura_Physics_Ragdoll::WakeUp  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_ragdoll.h:226
//   0x00B99B90  Asura_Physics_Ragdoll::SetIgnoreEnvironment  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_ragdoll.h:262
//   0x00B991E0  Asura_Physics_Ragdoll::GetAnimation  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_ragdoll.h:278
//   0x00B996B0  Asura_Physics_Ragdoll_System::GetRagdollPointer  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_ragdoll.h:495
//   0x00BA25E0  Asura_Physics_Constraint_ListNode<Asura_Physics_Ragdoll_Constraint>::GetData  c:\sourcecode\asura_root\asura\independent\physics\constraints\asura_physics_constraint_list.h:36
//   0x00B98480  Asura_Corona_System::SetPosition  c:\sourcecode\asura_root\asura\independent\specialfx\asura_corona_system.h:149
//   0x00B98500  Asura_Corona_System::SetDirection  c:\sourcecode\asura_root\asura\independent\specialfx\asura_corona_system.h:167
//   0x018BBCC0  `dynamic initializer for 'fASURA_PFX_PHYSICS_TIMESLICE''  c:\sourcecode\asura_root\asura\independent\specialfx\pfx\asura_pfx_enums.h:74
//   0x00B9BA90  Asura_PFX_System::DoesEffectExist  c:\sourcecode\asura_root\asura\independent\specialfx\pfx\asura_pfx_system.h:112
//   0x00B98DA0  _mm_asura_loadu3_ps  c:\sourcecode\asura_root\asura\pc\core\asura_pc_vectormaths.h:99
//   0x00B98EB0  Asura_AMatrix3x3::Asura_AMatrix3x3  c:\sourcecode\asura_root\asura\pc\core\asura_pc_vectormaths.h:812
//   0x00B98F30  Asura_AMatrix3x3::FromMat3  c:\sourcecode\asura_root\asura\pc\core\asura_pc_vectormaths.h:906
//   0x00B959F0  Asura_Maths::Sqrt  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:249
//   0x018BBC70  `dynamic initializer for 'fONE_OVER_SQRT_2''  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:1347
//   0x00B945E0  Asura_AnimationAttachment::`scalar deleting destructor'  (no line entries)
//   0x00B96E40  Asura_AnimationAttachment_Animation::`scalar deleting destructor'  (no line entries)
//   0x00B98230  Asura_AnimationAttachment_Corona::`scalar deleting destructor'  (no line entries)
//   0x00B982A0  Asura_AnimationAttachment_Corona::~Asura_AnimationAttachment_Corona  (no line entries)
//   0x00B989B0  Asura_AnimationAttachment_Ragdoll::`scalar deleting destructor'  (no line entries)
//   0x00B99AA0  Asura_Physics_Ragdoll_Constraint::~Asura_Physics_Ragdoll_Constraint  (no line entries)
//   0x00B99ED0  Asura_AnimationAttachment_BoneRelative::`scalar deleting destructor'  (no line entries)
//   0x00B99F40  Asura_AnimationAttachment_BoneRelative::~Asura_AnimationAttachment_BoneRelative  (no line entries)
//   0x00B9A5C0  Asura_AnimationAttachment_BoneRelativeAnimation::`scalar deleting destructor'  (no line entries)
//   0x00B9B260  Asura_AnimationAttachment_Projector::`scalar deleting destructor'  (no line entries)
//   0x00B9BAF0  Asura_AnimationAttachment_PFX::`scalar deleting destructor'  (no line entries)
//   0x00B9C3D0  Asura_AnimationAttachment_BoneRelativePFX::`scalar deleting destructor'  (no line entries)
//   0x00B9CCA0  Asura_AnimationAttachment_Sticky::`scalar deleting destructor'  (no line entries)
//   0x00B9CD10  Asura_AnimationAttachment_Sticky::~Asura_AnimationAttachment_Sticky  (no line entries)
//   0x00B9D880  Asura_AnimationAttachment_ContainerInstance_Internal::`scalar deleting destructor'  (no line entries)
//   0x00B9E700  Asura_Container_InputState::~Asura_Container_InputState  (no line entries)
//   0x00B9E760  Asura_ContainerInterface_ClientInstance::`scalar deleting destructor'  (no line entries)
//   0x00BA0050  Asura_Container_Functor::`scalar deleting destructor'  (no line entries)
//   0x00BA0100  Asura_Container_ClientFunctor::`scalar deleting destructor'  (no line entries)
//   0x00BA0170  Asura_Container_ClientFunctor::~Asura_Container_ClientFunctor  (no line entries)
//   0x00BA04E0  Asura_Container_Functor_RegisterForExternalMovement::`scalar deleting destructor'  (no line entries)
//   0x00BA0550  Asura_Container_Functor_RegisterForExternalMovement::~Asura_Container_Functor_RegisterForExternalMovement  (no line entries)
//   0x00BA0B00  Asura_AnimationAttachment_ClientContainerInstance::`scalar deleting destructor'  (no line entries)
//   0x00BA12A0  Asura_Container_ClientFunctor_ApplyImpulse::~Asura_Container_ClientFunctor_ApplyImpulse  (no line entries)
//   0x00BA12F0  Asura_Container_ClientFunctor_NonConst::~Asura_Container_ClientFunctor_NonConst  (no line entries)
//   0x00BA1880  AnimSearch_Functor::`scalar deleting destructor'  (no line entries)
//   0x00BA1D40  Asura_AnimationAttachment_BoneRelativeClientContainerInstance::`scalar deleting destructor'  (no line entries)
