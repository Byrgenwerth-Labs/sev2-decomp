#include "Animation/Asura_AnimationController_Animation.h"
#include "Animation/Asura_Animation.h"
#include "Animation/Asura_AnimationBlend.h"
#include "Animation/Asura_AnimationController_Group.h"
#include "Animation/Asura_Animation_System.h"
#include "Animation/Asura_Hierarchy.h"
#include "Animation/Asura_Hierarchy_Tween.h"
#include "Core/Asura_Timers.h"
#include "Debugging/Asura_LogFile.h"
#include "Rendering/Asura_Colour.h"
#include "Rendering/Asura_Primitive_Render.h"
#include "Physics/Asura_Physics.h"
#include "Rendering/Asura_Viewport.h"
// data: 0x01A2C388
static const char *s_aszStateString[4] = { "INVALID", "PAUSED", "PLAYING", "FINISHED" };






































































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
bool Asura_AnimationController_Animation::ChangeState(const Asura_AnimationController_Animation::State eState)
{

    switch (eState) {
    case PAUSED: {


        switch (m_eNewState) {
        case INVALID: {



            if (m_eCurrentState == static_cast<unsigned int>(eState)) {


                return true;

            } else if (m_eCurrentState == PLAYING) {

                m_eNewState = eState;
                return true;

            } else {

                ASURA_ASSERTF(false, "Incorrect state (%d) for animation instance to be paused from.", m_eCurrentState);
                return false;
            }
        }


        case PAUSED:
        case PLAYING: {
            m_eNewState = eState;
            return true;
        }




        case FINISHED: {
            return true;
        }


        default: {
            ASURA_ASSERTF(false, "Cannot change from new state (%d) to PAUSED.", m_eNewState);
            return false;
        }
        }
    }

    case PLAYING: {

        switch (m_eNewState) {
        case INVALID: {



            if (m_eCurrentState == static_cast<unsigned int>(eState)) {


                return true;

            } else if (m_eCurrentState == PAUSED || m_eCurrentState == FINISHED) {

                m_eNewState = eState;
                return true;

            } else {

                ASURA_ASSERTF(false, "Incorrect state (%d) for animation instance to be played from.", m_eCurrentState);
                return false;
            }
        }


        case PAUSED:
        case PLAYING:
        case FINISHED: {
            m_eNewState = eState;
            return true;
        }


        default: {
            ASURA_ASSERTF(false, "Cannot change from new state (%d) to PLAYING.", m_eNewState);
            return false;
        }
        }
    }

    case FINISHED: {

        switch (m_eNewState) {
        case INVALID: {


            m_eNewState = eState;
            return true;
        }


        case PAUSED:
        case PLAYING:
        case FINISHED: {
            m_eNewState = eState;
            return true;
        }


        default: {
            ASURA_ASSERTF(false, "Cannot change from new state (%d) to FINISHED.", m_eNewState);
            return false;
        }
        }
    }


    default: {
        ASURA_ASSERTF(false, "Unexpected state (%d) to change to.", eState);
        return false;
    }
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












// match: 0x00BA94C0
bool Asura_AnimationController_Animation::CalculateBoneRelativeData(const Asura_Hierarchy_Skin &xSkin, const unsigned int uBone, Asura_Hierarchy_Bone_RestFrame &xOutput) const
{
    const bool bMirrored = (m_uControllerFlags & 0x40000) != 0;
    unsigned int uSkinBone = bMirrored ? xSkin.GetMirroredBone(uBone) : uBone;
    unsigned int uAnimBone = uSkinBone;
    bool bUseRestPose = false;

    if (m_pxBoneReferenceTable != NULL) {

        if ((*m_pxBoneReferenceTable)[uSkinBone] == -1) {

            bUseRestPose = true;

        } else {

            uAnimBone = (*m_pxBoneReferenceTable)[uSkinBone];
        }
    }


    if (m_pxAnimation == NULL || bUseRestPose) {

        if (m_bIsDeltaAnimation) {


            return false;

        } else {


            xOutput = xSkin.BoneRestPose[uSkinBone];





            if (bMirrored && !bUseRestPose) {

                xSkin.ApplyMirroring(uSkinBone, false, xOutput.Quat, xOutput.Position);
            }

            return true;
        }

    } else {

        const unsigned int uNumKeyFrames = m_pxAnimation->GetNumberOfKeyFrames(uAnimBone);


        if (uNumKeyFrames == 0) {

            return false;

        } else {



            if (m_pxCachedKeyFrames != NULL) {

                m_pxAnimation->GetRelativeBonePosition(uAnimBone, m_fAnimPlayed, &xOutput.Position, &xOutput.Quat, &m_pxCachedKeyFrames[uAnimBone]);

            } else {


                if (m_fAnimPlayed == 0.0f) {

                    m_pxAnimation->GetKeyFrameQuat(xOutput.Quat, uAnimBone, 0);
                    xOutput.Position = m_pxAnimation->GetKeyFramePosition(uAnimBone, 0);

                } else {

                    m_pxAnimation->GetRelativeBonePosition(uAnimBone, m_fAnimPlayed, &xOutput.Position, &xOutput.Quat, NULL);
                }
            }


            if (m_pxAnimation->BoneLengths != NULL) {

                const float fBoneLength = m_pxAnimation->BoneLengths[uAnimBone];


                if (fBoneLength > 0.01f) {

                    const Asura_Vector_3 &xBoneRestPosition = xSkin.BoneRestPose[uSkinBone].Position;
                    const float fBoneSize = xBoneRestPosition.Magnitude();
                    const float fScale = fBoneSize / fBoneLength;


                    xOutput.Position *= fScale;
                }
            }

            if (m_pxAnimation->m_bSharedAnimDeltaPos) {




                if (m_pxAnimation->m_bSharedAnimDeltaOrient) {

                    xOutput.Quat = xSkin.BoneRestPose[uSkinBone].Quat * xOutput.Quat;
                    xOutput.Position = xSkin.BoneRestPose[uSkinBone].Quat.RotateVector(xOutput.Position);
                }
                xOutput.Position += xSkin.BoneRestPose[uSkinBone].Position;
            }




            if (bMirrored) {

                xSkin.ApplyMirroring(uSkinBone, m_pxAnimation->IsDeltaAnimation, xOutput.Quat, xOutput.Position);
            }

            return true;
        }
    }
}













// match: 0x00BA9B90
bool Asura_AnimationController_Animation::IntervalIntersects(const float fStart1, const float fEnd1, const float fStart2, const float fEnd2)
{


    if ((fStart2 >= fStart1 && fEnd1 >= fStart2) || (fEnd2 >= fStart1 && fEnd1 >= fEnd2)) {

        return true;

    } else {



        if ((fStart1 >= fStart2 && fEnd2 >= fStart1) || (fEnd1 >= fStart2 && fEnd2 >= fEnd1)) {

            return true;

        } else {

            return false;
        }
    }
}

































// match: 0x00BA9C40
Asura_AnimationController_Animation::Asura_AnimationController_Animation(const unsigned int uControllerHash, const unsigned int uInitialFlags, const unsigned int uPriority, const unsigned int uAnimationHash)
    : Asura_AnimationController(uControllerHash, uInitialFlags, uPriority)
    , m_uAnimationHash(uAnimationHash), m_pxAnimation(NULL), m_fDuration(0.0f), m_fOneOverDuration(0.0f), m_fTimeDelay(0.0f), m_fParametricStartTime(0.0f), m_fParametricEndTime(1.0f), m_fParametricTimer(0.0f), m_fParametricTargetTime(0.0f), m_fAnimPlayed(0.0f), m_fOldAnimPlayed(0.0f), m_fTimeUntilFinished(0.0f), m_pxCachedKeyFrames(NULL), m_pxBoneReferenceTable(NULL), m_uControllerAnimationFlags(0)
{

    m_eCurrentState = PAUSED;
    m_eNewState = INVALID;


    m_bCanPlaySounds = 1;


    InitialiseAnimation();
}










// match: 0x00BAA000
Asura_AnimationController_Animation::~Asura_AnimationController_Animation()
{


    delete[] m_pxCachedKeyFrames;



    m_pxAsuraAnimation->m_xControllerData.m_xControllerAnimationContainer.Erase(m_uControllerHash);
}










// match: 0x00BAA0A0
unsigned int Asura_AnimationController_Animation::TweenBoundingBox(Asura_Bounding_Box &xBB)
{

    if (m_pxAnimation != NULL) {

        if (!m_bIsDeltaAnimation && m_pxAnimation->GetBB() != NULL) {

            xBB.Set(*m_pxAnimation->GetBB());
        }
    }


    return 1;
}













// match: 0x00BAA140
unsigned int Asura_AnimationController_Animation::TweenVelocity(const Asura_Hierarchy_Skin &xSkin, const float fWeight, const bool bDeltasUseBlends, const bool bSlerpVelocity, Asura_AnimationController_Group *pxParentGroup)
{
    const bool bReversed = (m_uControllerFlags & 0x20000) != 0;
    const bool bMirrored = (m_uControllerFlags & 0x40000) != 0;

    Asura_Hierarchy_Tween &xToTweenStore = pxParentGroup->GetTweenStore();


    const bool bBlendBoneData = m_bIsDeltaAnimation ? (xToTweenStore.IsBoneDataDelta(0) ? bDeltasUseBlends : false) : true;

    Asura_Hierarchy_Bone_RestFrame xTempRestFrame;


    const bool bDontTweenMovementOffset = (m_uControllerFlags & 0x8000000) != 0;
    if (m_pxAnimation) {

        if (bBlendBoneData) {



            if (m_uControllerFlags & 0x400000) {

                Asura_Vector_3 xVelocity;
                const bool bDontTweenVelocity = (m_uControllerFlags & 0x2000000) != 0;

                const float fAnimPlayed = GetAdjustedAnimPlayed();

                if (m_fDuration != 0.0f && m_pxAnimation->GetVelocity(&xSkin, fAnimPlayed, m_fDuration, &xVelocity, bMirrored, bReversed)) {

                    xToTweenStore.BlendVelocity(xVelocity, m_bIsDeltaAnimation, bDontTweenVelocity ? 1.0f : fWeight, bSlerpVelocity);
                    if (m_uControllerFlags & 0x10000000) {

                        Asura_Quat xMovementOffsetQuat;
                        if (m_pxAnimation->GetMovementOffset(&xSkin, fAnimPlayed, NULL, &xMovementOffsetQuat, bMirrored)) {

                            xMovementOffsetQuat.Invert();
                            if (!bDontTweenMovementOffset) {

                                xMovementOffsetQuat.Slerp(Asura_Maths::IdentityQuat, xMovementOffsetQuat, fWeight);
                            }
                            xToTweenStore.RotateVelocity(xMovementOffsetQuat);
                        }
                    }

                } else {

                    xToTweenStore.BlendEmptyVelocity(bDontTweenVelocity ? 1.0f : fWeight);
                }
            }

            if (m_uControllerFlags & 0x800000) {

                Asura_Vector_3 xAngularVelocityAxis;
                float fAngularVelocityAngle;
                const bool bDontTweenAngularVelocity = (m_uControllerFlags & 0x4000000) != 0;

                const float fAnimPlayed = GetAdjustedAnimPlayed();

                if (m_fDuration != 0.0f && m_pxAnimation->GetAngularVelocity(fAnimPlayed, m_fDuration, &xAngularVelocityAxis, &fAngularVelocityAngle, bMirrored, bReversed)) {

                    xToTweenStore.BlendAngularVelocity(xAngularVelocityAxis, fAngularVelocityAngle, m_bIsDeltaAnimation, bDontTweenAngularVelocity ? 1.0f : fWeight);

                } else {

                    xToTweenStore.BlendEmptyAngularVelocity(bDontTweenAngularVelocity ? 1.0f : fWeight);
                }
            }

            if (m_uControllerFlags & 0x1000000) {

                Asura_Vector_3 xMovementOffsetPosition;
                Asura_Quat xMovementOffsetQuat;

                if (m_pxAnimation->GetMovementOffset(&xSkin, m_fAnimPlayed, &xMovementOffsetPosition, &xMovementOffsetQuat, bMirrored)) {

                    xToTweenStore.BlendMovementOffset(xMovementOffsetPosition, xMovementOffsetQuat, m_bIsDeltaAnimation, bDontTweenMovementOffset ? 1.0f : fWeight);

                } else {

                    xToTweenStore.BlendEmptyMovementOffset(bDontTweenMovementOffset ? 1.0f : fWeight);
                }
            }

        } else {


            if (m_uControllerFlags & 0x400000) {

                Asura_Vector_3 xVelocity;

                if (m_pxAnimation->GetVelocity(&xSkin, m_fAnimPlayed, m_fDuration, &xVelocity, bMirrored, bReversed)) {

                    const bool bDontTweenVelocity = (m_uControllerFlags & 0x2000000) != 0;
                    xToTweenStore.AddVelocity(xVelocity, bDontTweenVelocity ? 1.0f : fWeight);
                    if (m_uControllerFlags & 0x10000000) {

                        Asura_Quat xMovementOffsetQuat;
                        if (m_pxAnimation->GetMovementOffset(&xSkin, m_fAnimPlayed, NULL, &xMovementOffsetQuat, bMirrored)) {

                            xMovementOffsetQuat.Invert();
                            if (!bDontTweenMovementOffset) {

                                xMovementOffsetQuat.Slerp(Asura_Maths::IdentityQuat, xMovementOffsetQuat, fWeight);
                            }
                            xToTweenStore.RotateVelocity(xMovementOffsetQuat);
                        }
                    }
                }
            }

            if (m_uControllerFlags & 0x800000) {

                Asura_Vector_3 xAngularVelocityAxis;
                float fAngularVelocityAngle;

                if (m_pxAnimation->GetAngularVelocity(m_fAnimPlayed, m_fDuration, &xAngularVelocityAxis, &fAngularVelocityAngle, bMirrored, bReversed)) {

                    const bool bDontTweenAngularVelocity = (m_uControllerFlags & 0x4000000) != 0;
                    xToTweenStore.AddAngularVelocity(xAngularVelocityAxis, fAngularVelocityAngle, bDontTweenAngularVelocity ? 1.0f : fWeight);
                }
            }

            if (m_uControllerFlags & 0x1000000) {

                Asura_Vector_3 xMovementOffsetPosition;
                Asura_Quat xMovementOffsetQuat;

                if (m_pxAnimation->GetMovementOffset(&xSkin, m_fAnimPlayed, &xMovementOffsetPosition, &xMovementOffsetQuat, bMirrored)) {

                    xToTweenStore.AddMovementOffset(xMovementOffsetPosition, xMovementOffsetQuat, bDontTweenMovementOffset ? 1.0f : fWeight);
                }
            }
        }
    }


    return 1;
}















// match: 0x00BAD770
unsigned int Asura_AnimationController_Animation::TweenBoneData(const Asura_Hierarchy_Skin &xSkin, const unsigned int uFirstBone, const unsigned int uLODLastBone, const unsigned int uRealLastBone, const float fWeight, const bool bDeltasUseBlends, Asura_AnimationController_Group *pxParentGroup)
{
    const bool bDontTweenRootOrientation = (m_uControllerFlags & 0x200000) != 0;
    const bool bDontTweenRootPosition = (m_uControllerFlags & 0x100000) != 0;

    Asura_Hierarchy_Tween &xToTweenStore = pxParentGroup->GetTweenStore();
    unsigned int uLastValidBone = Asura_Maths::Min<unsigned int>(uLODLastBone, xSkin.NumberOfBones - 1);



    if (!m_pxBoneReferenceTable && m_pxAnimation) {

        uLastValidBone = Asura_Maths::Min<unsigned int>(uLastValidBone, m_pxAnimation->NumberOfBones - 1);
    }

    Asura_Hierarchy_Bone_RestFrame xTempRestFrame;






    xToTweenStore.PreFetchBoneData(uFirstBone);


    for (unsigned int uBone = uFirstBone; uBone <= uLastValidBone; ++uBone) {


        if (uBone < uLastValidBone) {

            xToTweenStore.PreFetchBoneData(uBone + 1);
        }


        bool bHasData = CalculateBoneRelativeData(xSkin, uBone, xTempRestFrame);


        if (!bHasData && m_bIsDeltaAnimation && bDeltasUseBlends && xToTweenStore.IsBoneDataValid(uBone) && xToTweenStore.IsBoneDataDelta(uBone)) {

            xTempRestFrame.Position.Zero();
            xTempRestFrame.Quat.Identity();
            bHasData = true;
        }

        if (bHasData) {



            const bool bBlendBoneData = m_bIsDeltaAnimation ? (xToTweenStore.IsBoneDataDelta(uBone) ? bDeltasUseBlends : false) : true;


            if (bBlendBoneData) {

                if (bDontTweenRootPosition && uBone == 0) {

                    xToTweenStore.BlendBoneData(uBone, xTempRestFrame.Position, m_bIsDeltaAnimation, 1.0f);

                } else {

                    xToTweenStore.BlendBoneData(uBone, xTempRestFrame.Position, m_bIsDeltaAnimation, fWeight);
                }

                if (bDontTweenRootOrientation && uBone == 0) {

                    xToTweenStore.BlendBoneData(uBone, xTempRestFrame.Quat, m_bIsDeltaAnimation, 1.0f);

                } else {

                    xToTweenStore.BlendBoneData(uBone, xTempRestFrame.Quat, m_bIsDeltaAnimation, fWeight);
                }

            } else {




                if (bDontTweenRootPosition && uBone == 0) {

                    xToTweenStore.AddBoneData(uBone, xTempRestFrame.Position, 1.0f);

                } else {

                    xToTweenStore.AddBoneData(uBone, xTempRestFrame.Position, fWeight);
                }

                if (uBone == 0 && bDontTweenRootOrientation) {

                    xToTweenStore.AddBoneData(uBone, xTempRestFrame.Quat, 1.0f);

                } else {

                    xToTweenStore.AddBoneData(uBone, xTempRestFrame.Quat, fWeight);
                }
            }
        }
    }


    (void)uRealLastBone; // RULE-EXCEPTION: R17, parameter in the PDB with no code using it



    return 1;
}











// match: 0x00BAEB40
bool Asura_AnimationController_Animation::HandleMessage(const unsigned int uType, void *pvUserData)
{

    switch (uType) {
    case PLAY_MSG:


        if (!IsPlaying()) {

            Play();
        }
        return true;


    case PAUSE_MSG:

        if (IsPlaying()) {

            Pause();
        }
        return true;


    case STOP_MSG:

        if (!IsFinished()) {

            Stop();
        }
        return true;


    case DESTROY_MSG:

        if (!(m_uControllerFlags & 0xA)) {

            return false;

        } else {



            m_uControllerFlags |= 2;
            if (!IsFinished()) {

                Stop();
            }
            return true;
        }

    case DESTROY_FROM_TWEEN_IN_MSG: {


        const unsigned int uFlags = GetControllerFlags();
        if (uFlags & 0xA) {



            SetControllerFlags(uFlags | 2);
            if (!IsFinished()) {

                Stop();
            }
        }
        return true;
    }

    case SYNC_TIMER_TO_MSG:

        if (!IsFinished() && !IsFinishing()) {

            Asura_AnimationMessage_SyncTimerTo *pxSyncTimerTo = static_cast<Asura_AnimationMessage_SyncTimerTo *>(pvUserData);
            Asura_AnimationController_Animation *pxToAnimation = m_pxAsuraAnimation->GetControllerAnimationFromHash(pxSyncTimerTo->m_uToAnimationHash);

            if (pxToAnimation != NULL) {

                SetParametricTimer(pxToAnimation->GetParametricTimer(), true);

                if (IsPlaying()) {

                    Pause();
                }
            } else
                if (IsPaused()) {




                    Play();
                }
        }
        return true;


    default:

        return false;
    }

}










// match: 0x00BAF090
void Asura_AnimationController_Animation::UpdateTimers(const float fTimeStep, bool bIgnoreTimerFrameStamp)
{
    (void)bIgnoreTimerFrameStamp; // RULE-EXCEPTION: R17, PDB parameter bIgnoreTimerFrameStamp is unused and triggers C4100 under -W4 -WX
    switch (m_eNewState) {
    case INVALID: {



        break;
    }

    case PAUSED:
    case FINISHED: {

        m_eCurrentState = m_eNewState;
        m_eNewState = INVALID;
        break;
    }

    case PLAYING: {

        m_eCurrentState = m_eNewState;
        m_eNewState = INVALID;
        break;
    }

    default: {

        ASURA_ASSERT(false, "Unexpected state to use when updating animation instance.");
        m_eNewState = INVALID;
        return;
    }
    }


    if (m_eCurrentState == PLAYING) {

        float fModifiedTimeStep = fTimeStep;


        if (m_fTimeDelay > 0.0f) {

            if (fModifiedTimeStep > m_fTimeDelay) {


                fModifiedTimeStep -= m_fTimeDelay;
                m_fTimeDelay = 0.0f;

            } else {


                fModifiedTimeStep = 0.0f;
                m_fTimeDelay -= fTimeStep;
            }
        }

        if (m_fTimeDelay <= 0.0f) {

            const float fParametricTimeStep = fModifiedTimeStep * m_fOneOverDuration;

            const float fInitialParametricTargetTime = m_fParametricTargetTime;

            m_fParametricTimer += fParametricTimeStep;
            if (m_fParametricTimer >= m_fParametricEndTime) {


                if ((m_uControllerFlags & 0x10000) || m_bUseParametricTargetTime) {

                    float fParametricLength = m_fParametricEndTime - m_fParametricStartTime;
                    if (fParametricLength != 0.0f) {


                        float fLoops = static_cast<float>(Asura_Maths::FloatToInt_Chop((m_fParametricTimer - m_fParametricStartTime) / fParametricLength));

                        m_fParametricTimer -= fLoops * fParametricLength;
                        m_fParametricTimer = Asura_Maths::ClampToRange(m_fParametricTimer, m_fParametricStartTime, m_fParametricEndTime);

                        if (m_bUseParametricTargetTime) {



                            m_fParametricTargetTime -= fLoops;
                        }

                    } else {

                        if (m_bUseParametricTargetTime) {

                            m_fParametricTimer = m_fParametricTargetTime;

                        } else {

                            m_fParametricTimer = m_fParametricStartTime;
                        }
                    }

                } else {

                    ChangeState(FINISHED);
                    m_fParametricTimer = m_fParametricEndTime;
                }
            }

            if (m_bUseParametricTargetTime && m_fParametricTimer >= m_fParametricTargetTime) {





                m_fParametricTimer = Asura_Maths::FloatMod(m_fParametricTargetTime, 1.0f);
                if (m_fParametricTimer < 0.0f) { m_fParametricTimer += 1.0f; }
                if (fInitialParametricTargetTime > 0.0f && m_fParametricTimer == 0.0f) {





                    m_fParametricTimer = m_fParametricEndTime;
                }
                m_fParametricTargetTime = m_fParametricTimer;
                ChangeState(FINISHED);
            }
        }
    }




    UpdateAnimPlayed(true);

    m_bReadyForDestruction = m_bWillBeReadyForDestruction;
    m_bWillBeReadyForDestruction = (m_uControllerFlags & 2) && IsFinished();
}










// match: 0x00BAF7C0
void Asura_AnimationController_Animation::SetTimeDelay(const float fTimeDelay)
{

    if (fTimeDelay < 0.0f) {

        const float fParametricTimeDelay = -fTimeDelay * m_fOneOverDuration;

        if (m_bUseParametricTargetTime) {

            const float fParametricLength = m_fParametricEndTime - m_fParametricStartTime;
            if (fParametricLength != 0.0f) {

                m_fParametricTimer += fParametricTimeDelay;
                const float fInitialParametricTargetTime = m_fParametricTargetTime;
                if (m_fParametricTimer >= m_fParametricEndTime) {

                    float fLoops = static_cast<float>(Asura_Maths::FloatToInt_Chop((m_fParametricTimer - m_fParametricStartTime) / fParametricLength));
                    m_fParametricTimer -= fLoops * fParametricLength;
                    m_fParametricTimer = Asura_Maths::ClampToRange(m_fParametricTimer, m_fParametricStartTime, m_fParametricEndTime);

                    m_fParametricTargetTime -= fLoops;
                }
                if (m_fParametricTimer >= m_fParametricTargetTime) {





                    m_fParametricTimer = Asura_Maths::FloatMod(m_fParametricTargetTime, 1.0f);
                    if (m_fParametricTimer < 0.0f) { m_fParametricTimer += 1.0f; }
                    if (fInitialParametricTargetTime > 0.0f && m_fParametricTimer == 0.0f) {





                        m_fParametricTimer = m_fParametricEndTime;
                    }
                    m_fParametricTargetTime = m_fParametricTimer;
                }
            }
        } else
            if (IsLooped()) {

                const float fWindowModulus = m_fParametricEndTime - m_fParametricStartTime;


                m_fParametricTimer = Asura_Maths::FloatMod(fParametricTimeDelay, fWindowModulus) + m_fParametricStartTime;

            } else {


                if (m_fParametricStartTime > fParametricTimeDelay) {

                    m_fParametricTimer = m_fParametricStartTime;

                } else if (fParametricTimeDelay > m_fParametricEndTime) {

                    m_fParametricTimer = m_fParametricEndTime;

                } else {

                    m_fParametricTimer = fParametricTimeDelay;
                }
            }

        m_fTimeDelay = 0.0f;
        UpdateAnimPlayed(false);

    } else {


        m_fTimeDelay = fTimeDelay;
    }
}










// match: 0x00BAFB70
void Asura_AnimationController_Animation::SetDuration(const float fDuration)
{

    if (fDuration <= 0.0f) {

        ASURA_ASSERT(false, "Invalid duration set for animation.");

    } else {


        m_fDuration = fDuration;
        m_fOneOverDuration = 1.0f / fDuration;
    }
}










// match: 0x00BAFC60
void Asura_AnimationController_Animation::SetDurationFromSpeed(const Asura_Hierarchy_Skin *pxSkin, const float fSpeed)
{
    if (m_pxAnimation == NULL) {

        ASURA_ASSERT(false, "Invalid m_pxAnimation pointer in Asura_AnimationController_Animation");
        return;
    }


    if (fSpeed == 0.0f) {

        ASURA_ASSERT(false, "Invalid speed set for animation.");

    } else if (m_pxAnimation->Speed == 0.0f) { // RULE-EXCEPTION: R17, target emits an empty branch here (line 1350 holds only its jump)



    } else {

        const float fDuration = m_pxAnimation->Duration * m_pxAnimation->Speed * m_pxAnimation->GetMovementScale(pxSkin) / fSpeed;


        SetDuration(fDuration);
    }
}










// match: 0x00BAFE10
void Asura_AnimationController_Animation::SetParametricStartTime(const float fTime)
{

    if (fTime > m_fParametricEndTime) {

        ASURA_ASSERT(false, "Start time is set beyond the end time.");

    } else {


        m_fParametricStartTime = fTime;
    }
}










// match: 0x00BAFEE0
void Asura_AnimationController_Animation::SetParametricEndTime(const float fTime)
{

    if (m_fParametricStartTime > fTime) {

        ASURA_ASSERT(false, "Start time is set beyond the end time.");

    } else {


        m_fParametricEndTime = fTime;
    }
}










// match: 0x00BAFFB0
void Asura_AnimationController_Animation::SetParametricTimer(const float fTime, bool bPlayToTime)
{

    if (fTime < 0.0f) {

        ASURA_ASSERTF(false, "Invalid time (%.6f) specified.", fTime);

    } else if (fTime > 1.0f) {

        ASURA_ASSERTF(false, "New time (%.6f) is beyond the end-time for this animation.", fTime);

    } else {


        m_fParametricTimer = fTime;
        UpdateAnimPlayed(false);
        if (!bPlayToTime) {

            m_fOldAnimPlayed = m_fAnimPlayed;
        }
    }
}









// match: 0x00BB0170
void Asura_AnimationController_Animation::SetParametricTargetTime(const float fTime)
{

    ASURA_ASSERTF(fTime >= m_fParametricTimer, "Target timer (%.6f) should be higher than the current timer (%.6f) for anim 0x%08x", fTime, m_fParametricTimer, m_uAnimationHash);

    m_fParametricTargetTime = fTime;
    m_bUseParametricTargetTime = 1;
}



// match: 0x00BB0290
bool Asura_AnimationController_Animation::GetMovementOffset(Asura_Vector_3 *pxOutputPos) const
{
    if (m_pxAsuraAnimation && m_pxAnimation) {

        return m_pxAnimation->GetMovementOffset(m_pxAsuraAnimation->GetSkin(0), GetParametricTimer(), pxOutputPos, IsMirrored());

    } else {

        return false;
    }
}
// match: 0x00BB0390
bool Asura_AnimationController_Animation::GetMovementOffset(Asura_Vector_3 *pxOutputPos, Asura_Quat *pxOutputQuat) const
{
    if (m_pxAsuraAnimation && m_pxAnimation) {

        return m_pxAnimation->GetMovementOffset(m_pxAsuraAnimation->GetSkin(0), GetParametricTimer(), pxOutputPos, pxOutputQuat, IsMirrored());

    } else {

        return false;
    }
}
// match: 0x00BB0440
bool Asura_AnimationController_Animation::GetVelocity(Asura_Vector_3 *pxOutputVel) const
{
    if (m_pxAsuraAnimation && m_pxAnimation) {

        return m_pxAnimation->GetVelocity(m_pxAsuraAnimation->GetSkin(0), GetParametricTimer(), GetDuration(), pxOutputVel, IsMirrored(), IsReversed());

    } else {

        return false;
    }
}
// match: 0x00BB05A0
bool Asura_AnimationController_Animation::GetAngularVelocity(Asura_Vector_3 *pxOutputAxis, float *pfOutputAngle) const
{
    if (m_pxAsuraAnimation && m_pxAnimation) {

        return m_pxAnimation->GetAngularVelocity(GetParametricTimer(), GetDuration(), pxOutputAxis, pfOutputAngle, IsMirrored(), IsReversed());

    } else {

        return false;
    }
}
// match: 0x00BB0660
bool Asura_AnimationController_Animation::GetPositionOfFlagStart(int iFlag, float &fParametricPosition) const
{

    if (m_pxAnimation == NULL) {


        return false;

    } else {

        return m_pxAnimation->GetPositionOfFlagStart(iFlag, fParametricPosition);
    }
}
// match: 0x00BB06E0
bool Asura_AnimationController_Animation::GetPositionOfFlagEnd(int iFlag, float &fParametricPosition) const
{

    if (m_pxAnimation == NULL) {


        return false;

    } else {

        return m_pxAnimation->GetPositionOfFlagEnd(iFlag, fParametricPosition);
    }
}






// match: 0x00BB0760
int Asura_AnimationController_Animation::GetFlagsForLastFrame() const
{

    if (m_pxAnimation == NULL) {


        return 0;

    } else {

        const Asura_Animation_Flag_Interval *pxInterval = m_pxAnimation->AnimationFlags;
        int iResult = 0;
        const bool bReversed = IsReversed();

        if (m_fOldAnimPlayed == m_fAnimPlayed) {


            for (int i = 0; i < m_pxAnimation->NumberOfAnimationFlags; ++i, ++pxInterval) {

                if (bReversed) {

                    if (!(pxInterval->m_uFlags & 4)) { continue; }

                } else {

                    if (!(pxInterval->m_uFlags & 2)) { continue; }
                }

                const float fIntervalStart = pxInterval->StartTime;
                const float fIntervalEnd = pxInterval->EndTime;
                const int iIntervalFlag = pxInterval->Flag;



                if (m_fAnimPlayed >= fIntervalStart && fIntervalEnd >= m_fAnimPlayed && fIntervalStart != fIntervalEnd)

                    iResult |= iIntervalFlag;

            }
        }
        else if (bReversed) {


            for (int i = 0; i < m_pxAnimation->NumberOfAnimationFlags; ++i, ++pxInterval) {

                if (!(pxInterval->m_uFlags & 4)) { continue; }

                const float fIntervalStart = pxInterval->StartTime;
                const float fIntervalEnd = pxInterval->EndTime;
                const int iIntervalFlag = pxInterval->Flag;




                if (fIntervalStart == fIntervalEnd && fIntervalStart == m_fAnimPlayed && !IsFinishing()) {




                    continue;
                }


                if (m_fAnimPlayed > m_fOldAnimPlayed) {



                    if (IntervalIntersects(fIntervalStart, fIntervalEnd, m_fOldAnimPlayed, m_fParametricStartTime) || IntervalIntersects(fIntervalStart, fIntervalEnd, m_fParametricEndTime, m_fAnimPlayed)) {

                        iResult |= iIntervalFlag;
                    }

                } else {


                    if (IntervalIntersects(fIntervalStart, fIntervalEnd, m_fAnimPlayed, m_fOldAnimPlayed)) {

                        iResult |= iIntervalFlag;
                    }
                }
            }
        }
        else {


            for (int i = 0; i < m_pxAnimation->NumberOfAnimationFlags; ++i, ++pxInterval) {

                if (!(pxInterval->m_uFlags & 2)) { continue; }

                const float fIntervalStart = pxInterval->StartTime;
                const float fIntervalEnd = pxInterval->EndTime;
                const int iIntervalFlag = pxInterval->Flag;




                if (fIntervalStart == fIntervalEnd && fIntervalStart == m_fAnimPlayed && !IsFinishing()) {




                    continue;
                }


                if (m_fOldAnimPlayed > m_fAnimPlayed) {



                    if (IntervalIntersects(fIntervalStart, fIntervalEnd, m_fOldAnimPlayed, m_fParametricEndTime) || IntervalIntersects(fIntervalStart, fIntervalEnd, m_fParametricStartTime, m_fAnimPlayed)) {

                        iResult |= iIntervalFlag;
                    }

                } else {


                    if (IntervalIntersects(fIntervalStart, fIntervalEnd, m_fOldAnimPlayed, m_fAnimPlayed)) {

                        iResult |= iIntervalFlag;
                    }
                }
            }
        }


        return iResult;
    }
}










// match: 0x00BB0C90
void Asura_AnimationController_Animation::PlaySoundsForLastFrame() const
{

    if (m_pxAnimation && GetCanPlaySounds()) {


        Asura_Vector_3 xBoneZeroPos;
        if (!m_pxAsuraAnimation->GetBoneLocation(0, &xBoneZeroPos, NULL, true)) {


            xBoneZeroPos = m_pxAsuraAnimation->GetPosition();
        }

        const Asura_Animation_Sound *pxSound = m_pxAnimation->m_pxAnimationSounds;





        const bool bPlayInstantSounds = (m_fOldAnimPlayed != m_fAnimPlayed);



        const bool bPlayLoopingSounds = IsPlaying();

        if (IsReversed()) {


            const float fStartAnimPlayed = 1.0f - m_fParametricStartTime;
            const float fEndAnimPlayed = 1.0f - m_fParametricEndTime;


            for (int i = 0; i < m_pxAnimation->m_iNumberOfAnimationSounds; ++i, ++pxSound) {

                if (!(pxSound->m_uFlags & 4)) { continue; }
                const int iSoundID = pxSound->m_iAnimSoundID;


                if (pxSound->m_fStartTime != pxSound->m_fEndTime) {

                    if (bPlayLoopingSounds) {


                        if (m_fAnimPlayed >= pxSound->m_fStartTime && pxSound->m_fEndTime >= m_fAnimPlayed) {

                            Asura_Vector_3 xSoundPos(xBoneZeroPos);
                            if (pxSound->m_uMarkerPoint) {

                                m_pxAsuraAnimation->GetCachedMarkerLocationFromHash(pxSound->m_uMarkerPoint, &xSoundPos, NULL, true, -1);
                            }

                            m_pxAsuraAnimation->PlayLoopedSound(iSoundID, *m_pxAnimation, pxSound->m_uFlags);
                        }
                    }

                } else {

                    if (bPlayInstantSounds) {

                        const float fTime = pxSound->m_fStartTime;


                        if (m_fAnimPlayed > m_fOldAnimPlayed) {



                            if ((m_fOldAnimPlayed >= fTime && fTime >= fEndAnimPlayed) || (fStartAnimPlayed >= fTime && fTime > m_fAnimPlayed)) {

                                Asura_Vector_3 xSoundPos(xBoneZeroPos);
                                if (pxSound->m_uMarkerPoint) {

                                    m_pxAsuraAnimation->GetCachedMarkerLocationFromHash(pxSound->m_uMarkerPoint, &xSoundPos, NULL, true, -1);
                                }

                                m_pxAsuraAnimation->PlaySound(iSoundID, *m_pxAnimation, xSoundPos, pxSound->m_uFlags);
                            }


                        } else {






                            if ((fTime > m_fAnimPlayed && m_fOldAnimPlayed >= fTime) || (fTime == m_fAnimPlayed && fTime == fEndAnimPlayed && !IsLooped())) {

                                Asura_Vector_3 xSoundPos(xBoneZeroPos);
                                if (pxSound->m_uMarkerPoint) {

                                    m_pxAsuraAnimation->GetCachedMarkerLocationFromHash(pxSound->m_uMarkerPoint, &xSoundPos, NULL, true, -1);
                                }

                                m_pxAsuraAnimation->PlaySound(iSoundID, *m_pxAnimation, xSoundPos, pxSound->m_uFlags);
                            }
                        }
                    }
                }
            }
        }
        else {


            for (int i = 0; i < m_pxAnimation->m_iNumberOfAnimationSounds; ++i, ++pxSound) {

                if (!(pxSound->m_uFlags & 2)) { continue; }

                const int iSoundID = pxSound->m_iAnimSoundID;


                if (pxSound->m_fStartTime != pxSound->m_fEndTime) {

                    if (bPlayLoopingSounds) {


                        if (m_fAnimPlayed >= pxSound->m_fStartTime && pxSound->m_fEndTime >= m_fAnimPlayed) {

                            Asura_Vector_3 xSoundPos(xBoneZeroPos);
                            if (pxSound->m_uMarkerPoint) {

                                m_pxAsuraAnimation->GetCachedMarkerLocationFromHash(pxSound->m_uMarkerPoint, &xSoundPos, NULL, true, -1);
                            }

                            m_pxAsuraAnimation->PlayLoopedSound(iSoundID, *m_pxAnimation, pxSound->m_uFlags);
                        }
                    }

                } else {

                    if (bPlayInstantSounds) {

                        const float fTime = pxSound->m_fStartTime;


                        if (m_fOldAnimPlayed > m_fAnimPlayed) {



                            if ((fTime >= m_fOldAnimPlayed && m_fParametricEndTime >= fTime) || (fTime >= m_fParametricStartTime && m_fAnimPlayed > fTime)) {

                                Asura_Vector_3 xSoundPos(xBoneZeroPos);
                                if (pxSound->m_uMarkerPoint) {

                                    m_pxAsuraAnimation->GetCachedMarkerLocationFromHash(pxSound->m_uMarkerPoint, &xSoundPos, NULL, true, -1);
                                }

                                m_pxAsuraAnimation->PlaySound(iSoundID, *m_pxAnimation, xSoundPos, pxSound->m_uFlags);
                            }

                        } else {






                            if ((fTime >= m_fOldAnimPlayed && m_fAnimPlayed > fTime) || (fTime == m_fAnimPlayed && fTime == m_fParametricEndTime && !IsLooped())) {


                                Asura_Vector_3 xSoundPos(xBoneZeroPos);
                                if (pxSound->m_uMarkerPoint) {

                                    m_pxAsuraAnimation->GetCachedMarkerLocationFromHash(pxSound->m_uMarkerPoint, &xSoundPos, NULL, true, -1);
                                }

                                m_pxAsuraAnimation->PlaySound(iSoundID, *m_pxAnimation, xSoundPos, pxSound->m_uFlags);
                            }
                        }
                    }
                }
            }
        }
    }
}













// match: 0x00BB15C0
void Asura_AnimationController_Animation::PrintDebugInfo(unsigned int &uRow, unsigned int &uCol, float &fAlpha, const Asura_AnimationController_Group *pxParentGroup, const char *szFilename) const
{

    Asura_Primitive_Render::SetRenderParams(0.0f, 0xA9FE0D4F, false);

    const float fScaledAlpha = fAlpha * 0.9f + 0.1f;
    const Asura_RGBA xFadedColour(0xFFBBBBBB);

    Asura_RGBA xColour1(0xFF20D041);
    xColour1 *= fScaledAlpha;
    xColour1 += xFadedColour * (1.0f - fScaledAlpha);
    xColour1.m_fA = 1.0f;
    const unsigned int uAnimControllerTextBaseColour = xColour1.ToUIntARGB(false);

    Asura_RGBA xColour2(0xFF60DE04);
    xColour2 *= fScaledAlpha;
    xColour2 += xFadedColour * (1.0f - fScaledAlpha);
    xColour2.m_fA = 1.0f;
    const unsigned int uAnimTextBaseColour = xColour2.ToUIntARGB(false);


    const char *szAnimFilename = (m_pxAnimation && m_pxAnimation->GetName()) ? m_pxAnimation->GetName() : "*No Animation*";

    if (m_szName == NULL) {

        if (szFilename == NULL) {



            Asura_Vector_2 xRenderPos1(uCol * Asura_Primitive_Render::GetDebugFontWidth(), uRow++ * Asura_Primitive_Render::GetDebugFontHeight());
            xRenderPos1.y -= Asura_Animation_System::GetDebugInfoScreenOffset() * Asura_Viewport::GetHeight();

            if (Asura_Animation_System::GetPrintFullDebugInfo()) {

                Asura_Primitive_Render::DrawTextScreenAbs(xRenderPos1, uAnimControllerTextBaseColour, "Anim-Controller: Pri = %d, Flags = %08X, Delta = %s, Anim = 0x%08x, Current State = %s, Next State = %s", m_uPriority, m_uControllerFlags, m_bIsDeltaAnimation ? "true" : "false", m_uControllerHash, s_aszStateString[m_eCurrentState], s_aszStateString[m_eNewState]);

                Asura_Vector_2 xRenderPos2((uCol + 2) * Asura_Primitive_Render::GetDebugFontWidth(), uRow * Asura_Primitive_Render::GetDebugFontHeight());
                xRenderPos2.y -= Asura_Animation_System::GetDebugInfoScreenOffset() * Asura_Viewport::GetHeight();

                Asura_Primitive_Render::DrawTextScreenAbs(xRenderPos2, uAnimTextBaseColour, "Anim: 0x%08x \"%s\": PTime %1.2f", m_uAnimationHash, szAnimFilename, Asura_Maths::FtoD(GetParametricTimer()));

            } else {

                Asura_Primitive_Render::DrawTextScreenAbs(xRenderPos1, uAnimTextBaseColour, "Anim: \"%s\": PTime %1.2f", szAnimFilename, Asura_Maths::FtoD(GetParametricTimer()));
            }


        } else {

            for (unsigned int uItr = 0; uItr < uCol; ++uItr) {

                __Asura_LogfileOutput(szFilename, " ");
            }
            __Asura_LogfileOutput(szFilename, "Anim-Controller: Pri = %d, Flags = %08X, Delta = %s, Anim = 0x%08x, Current State = %s, Next State = %s\n", m_uPriority, m_uControllerFlags, m_bIsDeltaAnimation ? "true" : "false", m_uControllerHash, s_aszStateString[m_eCurrentState], s_aszStateString[m_eNewState]);
            for (unsigned int uItr = 0; uItr < uCol + 2; ++uItr) {

                __Asura_LogfileOutput(szFilename, " ");
            }
            __Asura_LogfileOutput(szFilename, "Anim: 0x%08x \"%s\": PTime %1.2f", m_uAnimationHash, szAnimFilename, Asura_Maths::FtoD(GetParametricTimer()));
        }

    } else {

        if (szFilename == NULL) {



            Asura_Vector_2 xRenderPos1(uCol * Asura_Primitive_Render::GetDebugFontWidth(), uRow++ * Asura_Primitive_Render::GetDebugFontHeight());
            xRenderPos1.y -= Asura_Animation_System::GetDebugInfoScreenOffset() * Asura_Viewport::GetHeight();

            if (Asura_Animation_System::GetPrintFullDebugInfo()) {

                Asura_Primitive_Render::DrawTextScreenAbs(xRenderPos1, uAnimControllerTextBaseColour, "Anim-Controller: Pri = %d, Flags = %08X, Delta = %s, Anim = 0x%08x \"%s\", Current State = %s, Next State = %s", m_uPriority, m_uControllerFlags, m_bIsDeltaAnimation ? "true" : "false", m_uControllerHash, m_szName, s_aszStateString[m_eCurrentState], s_aszStateString[m_eNewState]);

                Asura_Vector_2 xRenderPos2((uCol + 2) * Asura_Primitive_Render::GetDebugFontWidth(), uRow * Asura_Primitive_Render::GetDebugFontHeight());
                xRenderPos2.y -= Asura_Animation_System::GetDebugInfoScreenOffset() * Asura_Viewport::GetHeight();

                Asura_Primitive_Render::DrawTextScreenAbs(xRenderPos2, uAnimTextBaseColour, "Anim: 0x%08x \"%s\": PTime %1.2f", m_uAnimationHash, szAnimFilename, Asura_Maths::FtoD(GetParametricTimer()));

            } else {

                Asura_Primitive_Render::DrawTextScreenAbs(xRenderPos1, uAnimTextBaseColour, "Anim: \"%s\": PTime %1.2f", szAnimFilename, Asura_Maths::FtoD(GetParametricTimer()));
            }


        } else {

            for (unsigned int uItr = 0; uItr < uCol; ++uItr) {

                __Asura_LogfileOutput(szFilename, " ");
            }
            __Asura_LogfileOutput(szFilename, "Pri = %d, Flags = %08X, Delta = %s, Anim = 0x%08x: \"%s\", Current State = %s, Next State = %s\n", m_uPriority, m_uControllerFlags, m_bIsDeltaAnimation ? "true" : "false", m_uControllerHash, m_szName, s_aszStateString[m_eCurrentState], s_aszStateString[m_eNewState]);
            for (unsigned int uItr = 0; uItr < uCol + 2; ++uItr) {

                __Asura_LogfileOutput(szFilename, " ");
            }
            __Asura_LogfileOutput(szFilename, "Animation 0x%08x \"%s\": PTime %1.2f", m_uAnimationHash, szAnimFilename, Asura_Maths::FtoD(GetParametricTimer()));
        }
    }

    if (m_pxAnimation) {

        const unsigned int uNumBones = m_pxAnimation->GetNumberOfBones();
        unsigned int uX = uCol + 37 + Asura_StringUtil::GetLength(szAnimFilename);

        char szTemp[10] = {0};

        if (szFilename == NULL) {


            if (Asura_Animation_System::GetPrintFullDebugInfo()) {

                Asura_Vector_2 xRenderPos(uX * Asura_Primitive_Render::GetDebugFontWidth(), uRow * Asura_Primitive_Render::GetDebugFontHeight());
                xRenderPos.y -= Asura_Animation_System::GetDebugInfoScreenOffset() * Asura_Viewport::GetHeight();

                Asura_Primitive_Render::DrawTextScreenAbs(xRenderPos, uAnimTextBaseColour, ", Bones:");
            }


        } else {

            __Asura_LogfileOutput(szFilename, ", Bones: ");
        }
        uX += 9;

        for (unsigned int u = 0; u < uNumBones; ++u) {

            if (m_pxAnimation->BoneAnims && m_pxAnimation->BoneAnims[u].NumberOfKeyFrames > 0) {

                const unsigned int uNext = u + 1;


                for (unsigned int v = uNext; u < v && v <= uNumBones; ++v) {

                    if (v == uNumBones || m_pxAnimation->BoneAnims[v].NumberOfKeyFrames <= 0) {

                        if (v == uNext) {

                            Asura_PrintfToBfr(szTemp, "%d", 10, true, u);

                        } else {

                            Asura_PrintfToBfr(szTemp, "%d-%d", 10, true, u, v - 1);
                        }


                        u = v;
                        v = uNumBones + 1;
                    }
                }


                if (szFilename == NULL) {


                    if (Asura_Animation_System::GetPrintFullDebugInfo()) {

                        Asura_Vector_2 xRenderPos(uX * Asura_Primitive_Render::GetDebugFontWidth(), uRow * Asura_Primitive_Render::GetDebugFontHeight());
                        xRenderPos.y -= Asura_Animation_System::GetDebugInfoScreenOffset() * Asura_Viewport::GetHeight();

                        Asura_Primitive_Render::DrawTextScreenAbs(xRenderPos, uAnimTextBaseColour, szTemp);
                    }


                } else {

                    __Asura_LogfileOutput(szFilename, "%s ", szTemp);
                }

                uX += Asura_StringUtil::GetLength(szTemp) + 1;
            }
        }
    }

    if (szFilename == NULL) {

        ++uRow;

    } else {

        __Asura_LogfileOutput(szFilename, "\n");
    }
}









// match: 0x00BB2830
float Asura_AnimationController_Animation::GetAdjustedAnimPlayed() const
{
    if (m_uControllerFlags & 0x10000) {

        const float fAnimPlayed = Asura_Maths::FloatMod(m_fAnimPlayed, 1.0f);
        return (fAnimPlayed < 0.0f) ? fAnimPlayed + 1.0f : fAnimPlayed;

    } else {

        return Asura_Maths::ClampToRange(m_fAnimPlayed, 0.0f, 1.0f);
    }
}







// match: 0x00BB2940
Asura_AnimationController *Asura_AnimationController_Animation::Duplicate(Asura_Animation *pxDestAnimation) const
{

    Asura_AnimationController_Group *pxParentGroup = pxDestAnimation->GetControllerGroupFromHash(m_uParentControllerHash);


    Asura_AnimationBlend *pxBlend = (m_pxBlendToPreviousController != NULL) ? m_pxBlendToPreviousController->Duplicate() : NULL;


    Asura_AnimationController_Animation *pxNewAnimController = pxDestAnimation->CreateControllerAnimation(m_uControllerHash, m_uControllerFlags, m_uPriority, m_uAnimationHash, pxBlend, pxParentGroup);


    pxNewAnimController->m_szName = m_szName;
    pxNewAnimController->m_fDuration = m_fDuration;
    pxNewAnimController->m_fOneOverDuration = m_fOneOverDuration;
    pxNewAnimController->m_fTimeDelay = m_fTimeDelay;
    pxNewAnimController->m_fParametricStartTime = m_fParametricStartTime;
    pxNewAnimController->m_fParametricEndTime = m_fParametricEndTime;
    pxNewAnimController->m_fParametricTimer = m_fParametricTimer;
    pxNewAnimController->m_fParametricTargetTime = m_fParametricTargetTime;
    pxNewAnimController->m_fAnimPlayed = m_fAnimPlayed;
    pxNewAnimController->m_fOldAnimPlayed = m_fOldAnimPlayed;
    pxNewAnimController->m_fTimeUntilFinished = m_fTimeUntilFinished;
    pxNewAnimController->m_uControllerAnimationFlags = m_uControllerAnimationFlags;

    return pxNewAnimController;
}










// match: 0x00BB2B60
void Asura_AnimationController_Animation::InitialiseBoneReferenceTable(const Asura_Hierarchy_Skin *pxSkin)
{
    if (GetAnimation() && pxSkin) {

        m_pxBoneReferenceTable = Asura_Animation_System::GetBoneLookupTable(pxSkin, GetAnimation());
    }
}






// match: 0x00BB2C20
void Asura_AnimationController_Animation::SetEmptyAnimationAsDelta()
{
    if (m_pxAnimation == NULL) {

        m_bIsDeltaAnimation = 1;

    } else {

        ASURA_ASSERT(false, "Animation cannot be set to a delta because its not empty.");
    }
}








// match: 0x00BB2CF0
Asura_AnimationController_RuntimeGeneratedAnimation::Asura_AnimationController_RuntimeGeneratedAnimation(const unsigned int uControllerHash, const unsigned int uInitialFlags, const unsigned int uPriority)
    : PARENT(uControllerHash, uInitialFlags, uPriority, 0), m_pxInternalAnimation(NULL) {
}
// match: 0x00BB2DE0
Asura_AnimationController_RuntimeGeneratedAnimation::~Asura_AnimationController_RuntimeGeneratedAnimation()
{


    ASURA_ASSERT(!m_pxInternalAnimation || (m_pxInternalAnimation->GetHashID() == ASURA_HASH_ID_UNSET), "Runtime-generated animation has a non-zero hash ID, this may lead to necessary data being destroyed.");
    delete m_pxInternalAnimation;
}






// match: 0x00BB2F00
bool Asura_AnimationController_RuntimeGeneratedAnimation::GenerateAnimationFromTweenStore(const Asura_Hierarchy_Tween &xTweenStore, const Asura_Animation &xParentAnim, Asura_Vector_3 &xCompassPosition, Asura_Quat &xCompassOrientation, const Asura_AnimationFromPose_RootPosAndOriFunctor *pxPosAndOriFunctor, const char *szNewAnimName)
{
    ASURA_ASSERT(!m_pxInternalAnimation, "Creating runtime-generated animation twice.");

    m_pxInternalAnimation = new Asura_Hierarchy_Anim;
    if (m_pxInternalAnimation) {

        m_pxInternalAnimation->Name = szNewAnimName;



        m_pxInternalAnimation->m_uHashID = ASURA_HASH_ID_UNSET;

        const unsigned int uBoneCount = xTweenStore.GetNumberOfBones();
        m_pxInternalAnimation->Initialise(uBoneCount, 0.0f, false);

        for (unsigned int uBoneIndex = 0; uBoneIndex < uBoneCount; ++uBoneIndex) {

            if (xTweenStore.IsBoneDataValid(uBoneIndex)) {

                m_pxInternalAnimation->BoneAnims[uBoneIndex].Initialise(1, false);
            }
        }


        if (!pxPosAndOriFunctor || !pxPosAndOriFunctor->CalculatePosAndOri(xCompassPosition, xCompassOrientation, xTweenStore, xParentAnim)) {

            xCompassPosition = xParentAnim.GetPosition();
            xCompassOrientation = xParentAnim.GetOrientQuat();
        }


        Asura_Vector_3 xZeroBonePosition;
        xTweenStore.GetBoneData(0).GetPosition(xZeroBonePosition);
        Asura_Quat xZeroBoneQuat;
        xTweenStore.GetBoneData(0).GetOrientation(xZeroBoneQuat);
        Asura_Vector_3 xZeroBonePositionRelative;
        Asura_Quat xZeroBoneQuatRelative;

        if (xTweenStore.IsPositionDataInWorldspace()) {


            Asura_Quat xInverseCompassOri = xCompassOrientation;
            xInverseCompassOri.Invert();

            xZeroBonePositionRelative = xZeroBonePosition - xCompassPosition;
            xZeroBonePositionRelative = xInverseCompassOri.RotateVector(xZeroBonePositionRelative);

            xZeroBoneQuatRelative = xInverseCompassOri * xZeroBoneQuat;

        } else {

            xZeroBonePositionRelative = xZeroBonePosition;
            xZeroBoneQuatRelative = xZeroBoneQuat;
        }


        m_pxInternalAnimation->AddBoneKeyFrame(xZeroBonePositionRelative, xZeroBoneQuatRelative, 0.0f, 0, 0);


        Asura_Quat xBoneParentOriInverse;
        Asura_Quat xBoneRelativeOri;
        Asura_Vector_3 xBoneRelativePos;

        const Asura_Hierarchy_Skin *pxSkin = xParentAnim.GetSkin(0);

        for (unsigned int uBoneIndex = 1; uBoneIndex < uBoneCount; ++uBoneIndex) {

            if (xTweenStore.IsBoneDataValid(uBoneIndex)) {


                const Asura_Hierarchy_TweenStore_BoneData &xCurrentBone = xTweenStore.GetBoneData(uBoneIndex);
                xCurrentBone.GetOrientation(xBoneRelativeOri);
                xCurrentBone.GetPosition(xBoneRelativePos);

                if (xTweenStore.IsPositionDataInWorldspace() && pxSkin != NULL) {


                    const int iParentBoneIndex = pxSkin->ParentBone[uBoneIndex];

                    ASURA_ASSERT(iParentBoneIndex >= 0, "Invalid Parent Bone Index");

                    if (iParentBoneIndex >= 0) {



                        const Asura_Hierarchy_TweenStore_BoneData &xParentBone = xTweenStore.GetBoneData(iParentBoneIndex);
                        xParentBone.GetOrientation(xBoneParentOriInverse);
                        xBoneParentOriInverse.Invert();


                        xBoneRelativeOri = xBoneParentOriInverse * xBoneRelativeOri;
                        Asura_Vector_3 xParentBonePos;
                        xParentBone.GetPosition(xParentBonePos);
                        xBoneRelativePos -= xParentBonePos;
                        xBoneRelativePos = xBoneParentOriInverse.RotateVector(xBoneRelativePos);


                        ASURA_ASSERT(static_cast<int>(uBoneIndex) < m_pxInternalAnimation->GetBoneArraySize(), "Bone index out of range");
                    }
                }

                if (static_cast<int>(uBoneIndex) < m_pxInternalAnimation->GetBoneArraySize()) {



                    m_pxInternalAnimation->AddBoneKeyFrame(xBoneRelativePos, xBoneRelativeOri, 0.0f, 0, uBoneIndex);
                }
            }
        }
    }



    m_pxInternalAnimation->MakeCompressedKeyFrames();



    m_pxAnimation = m_pxInternalAnimation;

    return m_pxAnimation != NULL;
}
