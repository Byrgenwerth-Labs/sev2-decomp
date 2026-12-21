#include "Animation/Asura_AnimationController_Animation.h"
#include "Animation/Asura_Animation.h"
#include "Animation/Asura_AnimationController_Group.h"
#include "Animation/Asura_Animation_System.h"
#include "Animation/Asura_Hierarchy.h"
#include "Animation/Asura_Hierarchy_Tween.h"
#include "Core/Asura_Timers.h"
#include "Debugging/Asura_LogFile.h"
#include "Rendering/Asura_Colour.h"
#include "Rendering/Asura_Primitive_Render.h"
#include "Rendering/Asura_Viewport.h"










































































// match: 0x00BA80A0
bool Asura_AnimationController_Animation::InitialiseAnimation()
{

    ASURA_ASSERT((m_pxAnimation == NULL), "We already have an animation - this will be overridden by the one we're initialising.");


    if (m_uAnimationHash == 0) {


        m_fDuration = 0.0f;
        m_fOneOverDuration = 0.0f;
        m_bIsDeltaAnimation = 0;

    } else {

        m_pxAnimation = Asura_Animation_System::GetAnimByHash(m_uAnimationHash);

        if (m_pxAnimation == NULL) {

            ASURA_ASSERTF(false, "Failed to find animation with hash-ID %08X", m_uAnimationHash);
            return false;

        } else {


            m_bIsDeltaAnimation = m_pxAnimation->IsDeltaAnimation;
            m_fDuration = m_pxAnimation->Duration;
            m_fOneOverDuration = (m_fDuration > 0.0f) ? 1.0f / m_fDuration : 0.0f;



            delete[] m_pxCachedKeyFrames;
            m_pxCachedKeyFrames = new Asura_Cached_KeyFrame[m_pxAnimation->GetNumberOfBones()];
        }
    }


    m_fTimeDelay = 0.0f;


    m_fParametricStartTime = 0.0f;
    m_fParametricEndTime = 1.0f;
    m_fParametricTimer = 0.0f;
    m_fParametricTargetTime = 0.0f;
    m_bUseParametricTargetTime = 0;

    m_fTimeUntilFinished = (m_uControllerFlags & 0x10000) ? LargeFloat : m_fDuration;
    m_fAnimPlayed = ((m_uControllerFlags & 0x20000) == 0) ? 0.0f : 1.0f;
    m_fOldAnimPlayed = m_fAnimPlayed;


    return true;
}









// match: 0x00BA8600
// stop: bytes exact, relocation CRC differs (crcsolve: no solution for 6 ucIgnore scopes + 4 $LN labels)
bool Asura_AnimationController_Animation::ChangeState(const Asura_AnimationController_Animation::State eState)
{

    switch (eState) {
    case PAUSED:


        switch (m_eNewState) {
        case INVALID:



            if (m_eCurrentState == static_cast<unsigned int>(eState)) {


                return true;

            } else if (m_eCurrentState == PLAYING) {

                m_eNewState = eState;
                return true;

            } else {

                ASURA_ASSERTF(false, "Incorrect state (%d) for animation instance to be paused from.", m_eCurrentState);
                return false;
            }



        case PAUSED:
        case PLAYING:
            m_eNewState = eState;
            return true;





        case FINISHED:
            return true;



        default:
            ASURA_ASSERTF(false, "Cannot change from new state (%d) to PAUSED.", m_eNewState);
            return false;
        }



    case PLAYING:

        switch (m_eNewState) {
        case INVALID:



            if (m_eCurrentState == static_cast<unsigned int>(eState)) {


                return true;

            } else if (m_eCurrentState == PAUSED || m_eCurrentState == FINISHED) {

                m_eNewState = eState;
                return true;

            } else {

                ASURA_ASSERTF(false, "Incorrect state (%d) for animation instance to be played from.", m_eCurrentState);
                return false;
            }



        case PAUSED:
        case PLAYING:
        case FINISHED:
            m_eNewState = eState;
            return true;



        default:
            ASURA_ASSERTF(false, "Cannot change from new state (%d) to PLAYING.", m_eNewState);
            return false;
        }



    case FINISHED:

        switch (m_eNewState) {
        case INVALID:


            m_eNewState = eState;
            return true;



        case PAUSED:
        case PLAYING:
        case FINISHED:
            m_eNewState = eState;
            return true;



        default:
            ASURA_ASSERTF(false, "Cannot change from new state (%d) to FINISHED.", m_eNewState);
            return false;
        }




    default:
        ASURA_ASSERTF(false, "Unexpected state (%d) to change to.", eState);
        return false;
    }

}










// match: 0x00BA8C60
void Asura_AnimationController_Animation::UpdateAnimPlayed(bool bUpdateOldAnimPlayed)
{
    float fClampedTime = Asura_Maths::ClampToRange(m_fParametricTimer, m_fParametricStartTime, m_fParametricEndTime);
    if (m_bUseParametricTargetTime && fClampedTime > m_fParametricTargetTime) {

        fClampedTime = m_fParametricTargetTime;
    }


    if (!(m_uControllerFlags & 0x20000)) {

        if (bUpdateOldAnimPlayed) {

            m_fOldAnimPlayed = m_fAnimPlayed;
        }
        m_fAnimPlayed = fClampedTime;

    } else {

        if (bUpdateOldAnimPlayed) {

            m_fOldAnimPlayed = m_fAnimPlayed;
        }
        m_fAnimPlayed = 1.0f - fClampedTime;
    }


    if (m_bUseParametricTargetTime) {

        if (m_fParametricStartTime == 0.0f && m_fParametricEndTime == 1.0f) {

            m_fTimeUntilFinished = (m_fParametricTargetTime - m_fAnimPlayed) * m_fDuration;

        } else {




            float fDistanceToGo = 0.0f;
            if (m_fParametricEndTime > m_fParametricTargetTime) {


                fDistanceToGo = m_fParametricTargetTime - m_fAnimPlayed;

            } else {


                fDistanceToGo = m_fParametricEndTime - m_fAnimPlayed;


                float fLoops = static_cast<float>(Asura_Maths::FloatToInt_Chop(m_fParametricTargetTime));
                if (fLoops > 1.0f) {

                    fDistanceToGo += (fLoops - 1.0f) * (m_fParametricEndTime - m_fParametricStartTime);
                }


                float fModifiedTargetTime = m_fParametricTargetTime - fLoops;
                fDistanceToGo += Asura_Maths::ClampToRange(fModifiedTargetTime - m_fParametricStartTime, 0.0f, m_fParametricEndTime - m_fParametricStartTime);
            }

            m_fTimeUntilFinished = fDistanceToGo * m_fDuration;
        }

        if (m_fTimeUntilFinished < 0.0f) { m_fTimeUntilFinished = 0.0f; }

    } else {

        if (m_uControllerFlags & 0x10000) {

            m_fTimeUntilFinished = LargeFloat;

        } else {

            m_fTimeUntilFinished = (m_fParametricEndTime - fClampedTime) * m_fDuration;
        }
    }
}












// match: 0x00BA9140
bool Asura_AnimationController_Animation::CalculateBoundingBox(const Asura_Hierarchy_Skin &xSkin, const Asura_Hierarchy_Tween &xTweenStore, Asura_Bounding_Box &xBB) const
{
    const Asura_Bounding_Box *pxAnimationBB = (m_pxAnimation == NULL) ? NULL : m_pxAnimation->GetBB();


    if (pxAnimationBB == NULL) {

        const Asura_Hierarchy_TweenStore_BoneData &xBoneData = xTweenStore.GetBoneData(0);


        Asura_AMatrix4x4 xRootTransform;
        Asura_AMatrix4x4 xTransform;

        Asura_Vector_3 xDisplacement;
        Asura_Matrix_3x3 xOrientation;


        xBoneData.GetTransform(xRootTransform);
        xRootTransform.Apply(*xSkin.m_pxBoneRestPoseInverseTransforms, xTransform);

        xDisplacement = xTransform.GetTranslation();
        xTransform.ToMatrix(xOrientation);

        xBB.FromOBB(xSkin.GetBB(), xOrientation, false);
        xBB.Displace(xDisplacement);


















    } else {

        xBB = *pxAnimationBB;
    }

    return true;
}
