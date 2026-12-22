#include "FacialAnimation\Asura_FacialAnimation_AnimationHandler.h"
#include "Animation\Asura_Animation.h"
#include "Animation\Asura_AnimationController_Group.h"
#include "Animation\Asura_Hierarchy.h"
#include "Camera\Asura_Camera.h"
#include "FacialAnimation\Asura_FacialAnimation_BoneDataModifier.h"
#include "FacialAnimation\Asura_FacialAnimation_Face.h"
#include "FacialAnimation\Asura_FacialAnimation_FaceAnimation.h"
#include "FacialAnimation\Asura_FacialAnimation_System.h"
#include "Sound\Asura_Audio_System.h"
#include "Sound\Asura_Audio_Voice.h"
#include "Sound\Asura_Dialogue.h"



























































// match: 0x013D60E0
Asura_FacialAnimation_AnimationHandler::Asura_FacialAnimation_AnimationHandler(const unsigned int uFaceHash, const char *szAnimationGroupName, const unsigned int uAnimationGroupPriority, const unsigned int uParentAnimationGroupHash)
    : m_uFaceHash(uFaceHash)
    , m_pxBoneDataModifier(NULL)
    , m_szAnimationGroupName(szAnimationGroupName)
    , m_uAnimationGroupHash(0)
    , m_uAnimationGroupPriority(uAnimationGroupPriority)
    , m_uParentAnimationGroupHash(uParentAnimationGroupHash)
    , m_uNumMuscleGroupAnimations(0)
    , m_pfMuscleGroupAnimationWeights(NULL)
    , m_pfMuscleGroupAnimationBalances(NULL)
    , m_pfAnimationEyeValues(NULL)
    , m_bActive(false)
    , m_fExternalEyeLeftRight(0.0f)
    , m_fExternalEyeUpDown(0.0f)
    , m_fExternalEyeFocus(0.0f)
    , m_fExternalEyeClose(0.0f)
    , m_fExternalEyeSquint(0.0f)
    , m_fExternalEyeBalance(0.0f)
    , m_fLODRangeSq(LargeFloat)
{
}










// match: 0x013D62C0
Asura_FacialAnimation_AnimationHandler::~Asura_FacialAnimation_AnimationHandler()
{
    ASURA_ASSERT((m_uAnimationGroupHash == ASURA_HASH_ID_UNSET), "Facial-animation group hasn't been tidied up before destruction.");

    delete m_pxBoneDataModifier;
    delete[] m_pfMuscleGroupAnimationWeights;
    delete[] m_pfMuscleGroupAnimationBalances;
    delete[] m_pfAnimationEyeValues;
}










// match: 0x013D64A0
void Asura_FacialAnimation_AnimationHandler::OnActivation()
{
    ZeroWeightsAndBalances();
}










// match: 0x013D64F0
void Asura_FacialAnimation_AnimationHandler::OnDeactivation()
{




}






// match: 0x013D6530
unsigned int Asura_FacialAnimation_AnimationHandler::GetFaceAnimationHash(const Asura_Dialogue_Line &xLine) const
{

















    const unsigned int uFaceAnimationHash = xLine.GetFaceAnimationHash();

    return uFaceAnimationHash;

}







// match: 0x013D65D0
bool Asura_FacialAnimation_AnimationHandler::PlayFaceAnimation(const unsigned int uFaceAnimationHash, bool bLooped)
{

    if (uFaceAnimationHash == 0) {

        return false;

    } else {

        Asura_FacialAnimation_FaceAnimationInstance *pxFaceAnimationInstance = m_xFaceAnimationInstanceContainer.GetDataByHash(uFaceAnimationHash, true);

        if (pxFaceAnimationInstance == NULL) {

            const Asura_FacialAnimation_FaceAnimation *pxFaceAnimation = Asura_FacialAnimation_System::FindFaceAnimation(uFaceAnimationHash);

            if (pxFaceAnimation == NULL) {

                ASURA_ASSERT(false, "Failed to find face-animation to be played.");
                return false;

            } else {

                pxFaceAnimationInstance = m_xFaceAnimationInstanceContainer.AddNode(uFaceAnimationHash);

                if (pxFaceAnimationInstance == NULL) {

                    return false;

                } else {

                    pxFaceAnimationInstance->Initialise(uFaceAnimationHash, bLooped);
                    return true;
                }
            }

        } else {

            return false;
        }
    }
}











// match: 0x013D6720
bool Asura_FacialAnimation_AnimationHandler::PlayFaceAnimation(const Asura_Dialogue_Line &xDialogueLine, const int iSoundHandle)
{
    const unsigned int uFaceAnimationHash = GetFaceAnimationHash(xDialogueLine);


    if (uFaceAnimationHash == 0) {

        return false;

    } else {

        Asura_FacialAnimation_FaceAnimationInstance *pxFaceAnimationInstance = m_xFaceAnimationInstanceContainer.GetDataByHash(uFaceAnimationHash, true);

        if (pxFaceAnimationInstance == NULL) {

            pxFaceAnimationInstance = m_xFaceAnimationInstanceContainer.AddNode(uFaceAnimationHash);

            if (pxFaceAnimationInstance == NULL) {

                return false;

            } else {

                const unsigned int uSoundHash = xDialogueLine.GetSoundHash();

                pxFaceAnimationInstance->Initialise(uFaceAnimationHash, iSoundHandle, uSoundHash);
                return true;
            }

        } else {

            return false;
        }
    }
}


// match: 0x013D6800
void Asura_FacialAnimation_AnimationHandler::SetExternalEyeData(const float fLeftRight, const float fUpDown, const float fFocus, const float fClose, const float fSquint, const float fBalance)
{
    m_fExternalEyeLeftRight = fLeftRight;
    m_fExternalEyeUpDown = fUpDown;
    m_fExternalEyeFocus = fFocus;
    m_fExternalEyeClose = fClose;
    m_fExternalEyeSquint = fSquint;
    m_fExternalEyeBalance = fBalance;
}






// match: 0x013D68A0
void Asura_FacialAnimation_AnimationHandler::ZeroWeightsAndBalances()
{
    if (m_pfMuscleGroupAnimationWeights != NULL) {

        for (unsigned int u = 0; u < m_uNumMuscleGroupAnimations; u++) {

            m_pfMuscleGroupAnimationWeights[u] = 0.0f;
        }
    }

    if (m_pfMuscleGroupAnimationBalances != NULL) {

        for (unsigned int u = 0; u < m_uNumMuscleGroupAnimations; u++) {

            m_pfMuscleGroupAnimationBalances[u] = 0.0f;
        }
    }
    if (m_pfAnimationEyeValues != NULL) {

        for (unsigned int u = 0; u < 7; u++) {

            m_pfAnimationEyeValues[u] = 0.0f;
        }
        m_pfAnimationEyeValues[6] = 1.0f;
        m_pfAnimationEyeValues[4] = 1.0f;
    }
}










// match: 0x013D69F0
void Asura_FacialAnimation_AnimationHandler::SetActive(const bool bActive)
{
    if (!m_bActive && bActive) {

        OnActivation();

    } else if (m_bActive && !bActive) {

        OnDeactivation();
    }

    m_bActive = bActive;
}










// match: 0x013D6AB0
Asura_AnimationController_Group *Asura_FacialAnimation_AnimationHandler::CreateAnimationGroup(Asura_Animation &xAnimation)
{
    const Asura_FacialAnimation_Face *pxFace = Asura_FacialAnimation_System::FindFace(m_uFaceHash);

    if (pxFace == NULL) {

        ASURA_ASSERT(false, "Failed to find the face to use for facial-animation.");
        return NULL;

    } else {

        DestroyAnimationGroup(xAnimation);

        Asura_AnimationController_Group *pxNewGroup = pxFace->CreateAnimationGroup(m_szAnimationGroupName, m_uAnimationGroupPriority, m_uParentAnimationGroupHash, xAnimation);

        if (pxNewGroup == NULL) {

            return NULL;

        } else {

            m_uAnimationGroupHash = pxNewGroup->GetControllerHash();
            m_bActive = true;

            m_uNumMuscleGroupAnimations = pxFace->CalculateTotalNumMuscleGroupAnimations();
            m_pfMuscleGroupAnimationWeights = new float[m_uNumMuscleGroupAnimations];
            m_pfMuscleGroupAnimationBalances = new float[m_uNumMuscleGroupAnimations];

            if (pxFace->GetNumEyeBones()) {

                m_pfAnimationEyeValues = new float[7];
            }

            ZeroWeightsAndBalances();
            return pxNewGroup;
        }
    }
}










// match: 0x013D6D40
bool Asura_FacialAnimation_AnimationHandler::DestroyAnimationGroup(Asura_Animation &xAnimation)
{
    if (m_uAnimationGroupHash == 0) {

        return true;

    } else {

        const Asura_AnimationController_Group *pxFacialAnimationGroup = xAnimation.GetControllerGroupFromHash(m_uAnimationGroupHash);

        if (pxFacialAnimationGroup != NULL) {

            xAnimation.DestroyController(m_uAnimationGroupHash);
        }

        delete[] m_pfMuscleGroupAnimationWeights;
        delete[] m_pfMuscleGroupAnimationBalances;
        delete[] m_pfAnimationEyeValues;

        m_pfMuscleGroupAnimationWeights = NULL;
        m_pfMuscleGroupAnimationBalances = NULL;
        m_pfAnimationEyeValues = NULL;

        m_uAnimationGroupHash = 0;
        m_bActive = false;
        return true;
    }
}











// match: 0x013D6E80
void Asura_FacialAnimation_AnimationHandler::UpdateAnimation(const float fTimeStep, Asura_Animation &xAnimation)
{
    const Asura_FacialAnimation_Face *pxFace = Asura_FacialAnimation_System::FindFace(m_uFaceHash);

    if (pxFace == NULL) {

        ASURA_ASSERT(false, "Failed to find the face to use for facial-animation.");

    } else {



        Asura_AnimationController_Group *pxFacialAnimationGroup = (m_uAnimationGroupHash == 0) ? CreateAnimationGroup(xAnimation) : xAnimation.GetControllerGroupFromHash(m_uAnimationGroupHash);


            if (pxFacialAnimationGroup != NULL) {

                const bool bIsGroupActive = pxFacialAnimationGroup->IsActive();

                if (m_bActive && IsInLODRange(xAnimation)) {

                    const unsigned int uNumFaceAnimationInstances = m_xFaceAnimationInstanceContainer.GetNumberOfNodes();

                    if (uNumFaceAnimationInstances > 0) {


                        if (!bIsGroupActive) {

                            pxFacialAnimationGroup->Activate();
                        }

                        ZeroWeightsAndBalances();


                        for (FaceAnimationInstanceIterator xIterator(m_xFaceAnimationInstanceContainer); !xIterator.Done(); xIterator.Next()) {

                            Asura_FacialAnimation_FaceAnimationInstance *pxInstance = xIterator.GetCurrent();

                            if (pxInstance->Update(fTimeStep, m_pfMuscleGroupAnimationWeights, m_pfMuscleGroupAnimationBalances, m_pfAnimationEyeValues)) {



                                for (unsigned int u = 0; u < m_uNumMuscleGroupAnimations; u++) {


                                }
                            }


                            else {

                                const unsigned int uHash = xIterator.GetCurrentHash();

                                m_xFaceAnimationInstanceContainer.DeleteNodeByHash(uHash);
                            }
                        }
                    }
                    else {













                        if (bIsGroupActive) {

                            pxFacialAnimationGroup->Deactivate();
                        }
                    }



                    pxFace->UpdateAnimation(m_pfMuscleGroupAnimationWeights, m_pfMuscleGroupAnimationBalances, xAnimation, *pxFacialAnimationGroup);

                } else {


                    if (bIsGroupActive) {

                        pxFacialAnimationGroup->Deactivate();
                    }
                }
            }

            if (m_pxBoneDataModifier == NULL) {

                m_pxBoneDataModifier = new Asura_FacialAnimation_BoneDataModifier(&xAnimation, m_uFaceHash);
            }


            if (m_pfAnimationEyeValues != NULL) {

                float fTargetMix = m_pfAnimationEyeValues[6];


                float fEyeLeftRight = Asura_Maths::Lerp(m_pfAnimationEyeValues[0], m_fExternalEyeLeftRight, fTargetMix);
                float fEyeUpDown = Asura_Maths::Lerp(m_pfAnimationEyeValues[1], m_fExternalEyeUpDown, fTargetMix);
                float fEyeFocus = Asura_Maths::Lerp(m_pfAnimationEyeValues[2], m_fExternalEyeFocus, fTargetMix);


                float fEyeClose;
                if (Asura_Maths::Abs(m_pfAnimationEyeValues[3]) > Asura_Maths::Abs(m_fExternalEyeClose)) {

                    fEyeClose = m_pfAnimationEyeValues[3];

                } else {

                    fEyeClose = m_fExternalEyeClose;
                }

                float fEyeBalance;
                if (Asura_Maths::Abs(m_pfAnimationEyeValues[5]) > Asura_Maths::Abs(m_fExternalEyeBalance)) {

                    fEyeBalance = m_pfAnimationEyeValues[5];

                } else {

                    fEyeBalance = m_fExternalEyeBalance;
                }


                float fEyeSquint = Asura_Maths::Min<float>(m_pfAnimationEyeValues[4], m_fExternalEyeSquint);







                m_pxBoneDataModifier->SetAnimatedParameters(1.0f, fEyeLeftRight, fEyeUpDown, fEyeFocus, fEyeClose, fEyeSquint, fEyeBalance);
            }
    }

}











































// match: 0x013D7740
void Asura_FacialAnimation_AnimationHandler::DestroyBoneDataModifier()
{
    delete m_pxBoneDataModifier;
    m_pxBoneDataModifier = NULL;
}






// match: 0x013D7800
void Asura_FacialAnimation_AnimationHandler::SetManualTimerUpdate(unsigned int uFaceAnimationHash, bool bSet, float fTimer)
{
    Asura_FacialAnimation_FaceAnimationInstance *pxFaceAnimationInstance = m_xFaceAnimationInstanceContainer.GetDataByHash(uFaceAnimationHash, true);
    if (pxFaceAnimationInstance != NULL) {

        pxFaceAnimationInstance->SetManualTimerUpdate(bSet, fTimer);
    }

}
// match: 0x013D7880
bool Asura_FacialAnimation_AnimationHandler::IsInLODRange(const Asura_Animation &xAnimation)
{
    const float fVertFOV = Asura_Camera::GetVerticalFieldOfView();
    return (xAnimation.GetPosition() - *Asura_Camera::GetPosition()).MagnitudeSquared() * fVertFOV * fVertFOV < m_fLODRangeSq;
}








// match: 0x013D7940
Asura_FacialAnimation_FaceAnimationInstance::Asura_FacialAnimation_FaceAnimationInstance()
    : m_uFaceAnimationHash(0)
    , m_fTimePlayed(0.0f)
    , m_iSoundHandle(-1)
    , m_uSoundHash(0)
    , m_bManualTimerUpdate(false)
    , m_bLoopedAnim(false)
{
}






// match: 0x013D79D0
void Asura_FacialAnimation_FaceAnimationInstance::Initialise(const unsigned int uFaceAnimationHash, bool bLooped)
{
    m_uFaceAnimationHash = uFaceAnimationHash;
    m_fTimePlayed = 0.0f;
    m_iSoundHandle = -1;
    m_uSoundHash = 0;
    m_bLoopedAnim = bLooped;
}












// match: 0x013D7A50
void Asura_FacialAnimation_FaceAnimationInstance::Initialise(const unsigned int uFaceAnimationHash, const int iSoundHandle, const unsigned int uSoundHash)
{
    m_uFaceAnimationHash = uFaceAnimationHash;
    m_fTimePlayed = 0.0f;
    m_iSoundHandle = iSoundHandle;
    m_uSoundHash = uSoundHash;
    m_bLoopedAnim = false;
}













// match: 0x013D7AD0
bool Asura_FacialAnimation_FaceAnimationInstance::Update(const float fTimeStep, float *pfWeights, float *pfBalances, float *pfEyeValues)
{
    const Asura_FacialAnimation_FaceAnimation *pxFaceAnimation = Asura_FacialAnimation_System::FindFaceAnimation(m_uFaceAnimationHash);

    if (pxFaceAnimation == NULL) {

        ASURA_ASSERT(false, "Cannot find the face-animation to be updated.");
        return false;

    } else {



        bool bUpdate = (m_iSoundHandle == -1);

        if (m_iSoundHandle != -1) {

            const Asura_Audio_Voice *pxVoice = Asura_Audio_System::GetVoice(m_iSoundHandle);

            if (pxVoice != NULL && !pxVoice->IsPreparing()) {

                bUpdate = true;
            }
        }

        if (bUpdate && !m_bManualTimerUpdate) {

            m_fTimePlayed += fTimeStep;

            if (m_bLoopedAnim) {

                const float fAnimDuration = pxFaceAnimation->GetDuration();
                if (m_fTimePlayed > fAnimDuration) {


                    if (fAnimDuration != 0.0f) {


                        m_fTimePlayed = Asura_Maths::FloatMod(m_fTimePlayed, fAnimDuration);

                        m_fTimePlayed = Asura_Maths::ClampToRange<float>(m_fTimePlayed, 0.0f, fAnimDuration);

                    } else {

                        m_fTimePlayed = 0.0f;
                    }
                }
            }
        }

        bool bRet = pxFaceAnimation->Update(m_fTimePlayed, pfWeights, pfBalances, pfEyeValues);

        if (!bRet) {


            if (m_fTimePlayed >= pxFaceAnimation->GetDuration() && m_bLoopedAnim) {

                m_fTimePlayed = 0.0f;
                bRet = true;
            }
        }


        return bRet;
    }
}








// match: 0x013D7F50
void Asura_FacialAnimation_FaceAnimationInstance::SetManualTimerUpdate(bool bSet, float fTimer)
{
    m_bManualTimerUpdate = bSet;
    if (bSet) {
        m_fTimePlayed = fTimer;
    }
}
