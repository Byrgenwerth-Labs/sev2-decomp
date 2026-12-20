#include "Animation/Sniper2_AnimationAttachment_Ragdoll.h"
#include "Entity/Ragdoll/Asura_Ragdoll_Wrapper.h"
#include "Physics/Asura_Physics_Ragdoll.h"












// match: 0x014DE350
// Sniper2_AnimationAttachment_Ragdoll::Update
void Sniper2_AnimationAttachment_Ragdoll::Update(float fTime, bool bIgnoreTimerFrameStamp)
{
    Asura_Ragdoll_Wrapper *pxRagdollWrapper = Asura_Ragdoll_Wrapper::GetRagdollWrapper(m_iRagdollWrapperHandle);
    if (pxRagdollWrapper != NULL)
    {

        Asura_Vector_3 xPos(Asura_Maths::ZeroVector3);
        Asura_Matrix_3x3 xOri(Asura_Maths::IdentityMatrix3x3);

        if (GetWorldRelativePosition(&xPos, &xOri))
        {
            if (m_xOldPos == Asura_Maths::ZeroVector3)
            {
                m_xOldPos = xPos;
            }
            Asura_Physics_Ragdoll *pxRagdoll = pxRagdollWrapper->GetPhysicsRagdollPointer();
            ASURA_ASSERT(pxRagdoll != NULL, "No Ragdoll");
            if (pxRagdoll != NULL)
            {
                pxRagdoll->SetBonePosition(m_uBoneID, xPos);
            }
            m_xOldPos = xPos;
        }
    }
    else
    {
        m_bNeedsDeleting = true;
    }
}
