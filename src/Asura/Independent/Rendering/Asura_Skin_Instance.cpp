#include "Rendering/Asura_Skin_Instance.h"
#include "Animation/Asura_Animation.h"
#include "Animation/Asura_AnimationBlend.h"
#include "Animation/Asura_AnimationController_Animation.h"
#include "Animation/Asura_Animation_System.h"
#include "Animation/Asura_Hierarchy.h"
#include "Debugging/Asura_ScreenShot_System.h"
#include "Light/Asura_GI_Solution.h"
#include "Rendering/Asura_Colour.h"
#include "Rendering/Asura_Render.h"
#include "Rendering/Asura_SortedRender.h"
#include "Shadows/Asura_Shadow_System.h"

// data: 0x01A2FFF0
static float dbg_fForceShapeInstanceAlpha = -1.0f;






















































// match: 0x0116D090
Asura_Skin_Instance::Asura_Skin_Instance()
    : m_uIgnoreForThisPlayer(999), m_uRenderOnlyForThisPlayer(999)
{
    m_uFlags = 0;
    SetDefaultAmbientRGB();

    m_pxAnimation = NULL;
    m_pxParentAnimation = NULL;
    m_uAnimationControllerID = 0;

    m_xRotatedDisplacedBB.Reset();

    m_fAlpha = 1.0f;
    m_fAnimTimestep = -1.0f;
}


// match: 0x0116D250
Asura_Skin_Instance::~Asura_Skin_Instance()
{
    if (m_pxAnimation != NULL) {
        m_pxAnimation->SetParent(NULL);
        delete m_pxAnimation;
    }
}












// match: 0x0116D380
void Asura_Skin_Instance::SetAnimationPointer(Asura_Animation *pxAnimation)
{
    if (m_pxAnimation != pxAnimation && m_pxAnimation != NULL) {
        m_pxAnimation->SetParent(NULL);
        delete m_pxAnimation;
    }

    m_pxAnimation = pxAnimation;
    m_uAnimationControllerID = 0;
}













// match: 0x0116D470
void Asura_Skin_Instance::SetSkinAndAnimID(const unsigned int uSkinID, const unsigned int uAnimID, const int iAnimFlags, float fInitialAnimTime)
{
    const int iActualFlags = iAnimFlags | 1 | 8;

    if (m_pxAnimation != NULL) {
        unsigned int uCurrentSkinID = m_pxAnimation->GetSkinHashID(0);
        if (uCurrentSkinID != uSkinID) {
            if (uSkinID == 0) {
                delete m_pxAnimation;
                m_pxAnimation = NULL;
                m_uAnimationControllerID = 0;
            } else {
                m_pxAnimation->SetSkin(uSkinID, 0);
                const Asura_Hierarchy_Skin *pxNewSkin = m_pxAnimation->GetSkin(0);






                ASURA_ASSERT(pxNewSkin, "Failed to create skin");
                if (pxNewSkin != NULL && uAnimID != 0) {



                    Asura_AnimationBlend_Tween *pxBlend = new Asura_AnimationBlend_Tween(0.0f, false);
                    if (pxBlend != NULL) {
                        pxBlend->SetWeight(1.0f);
                    }
                    Asura_AnimationController_Animation *pxController = m_pxAnimation->CreateControllerAnimation(iActualFlags, 0, uAnimID, pxBlend, NULL);
                    if (pxController != NULL) {
                        pxController->SetTimeDelay(-fInitialAnimTime);
                        pxController->Play();
                        m_uAnimationControllerID = pxController->GetControllerHash();
                    }
                }
            }
        } else if (m_uAnimationControllerID != 0 && uAnimID != 0) {
            Asura_AnimationController_Animation *pxController = m_pxAnimation->GetControllerAnimationFromHash(m_uAnimationControllerID);
            if (pxController == NULL || pxController->GetAnimationHash() != uAnimID) {










                Asura_AnimationBlend_Tween *pxBlend = new Asura_AnimationBlend_Tween(0.2f, false);
                pxController = m_pxAnimation->CreateControllerAnimation(iActualFlags, 0, uAnimID, pxBlend, NULL);
                if (pxController != NULL) {
                    pxController->SetTimeDelay(-fInitialAnimTime);
                    pxController->Play();
                    m_uAnimationControllerID = pxController->GetControllerHash();
                }
            }
        }
    } else if (Asura_Animation_System::GetSkinByHash(uSkinID) != NULL) {





        m_pxAnimation = new Asura_Animation(uSkinID);
        if (m_pxAnimation != NULL && uAnimID != 0) {

            Asura_AnimationBlend_Tween *pxBlend = new Asura_AnimationBlend_Tween(0.0f, false);
            if (pxBlend != NULL) {
                pxBlend->SetWeight(1.0f);
            }
            Asura_AnimationController_Animation *pxController = m_pxAnimation->CreateControllerAnimation(iActualFlags, 0, uAnimID, pxBlend, NULL);
            if (pxController != NULL) {
                pxController->SetTimeDelay(-fInitialAnimTime);
                pxController->Play();
                m_uAnimationControllerID = pxController->GetControllerHash();
            }

            if (m_pxParentAnimation != NULL) {
                m_pxAnimation->SetParent(m_pxParentAnimation);
            }
        }
    } else {
        m_pxAnimation = NULL;
    }
}









// match: 0x0116DA20
void Asura_Skin_Instance::SetSkinID(unsigned int uSkinID, unsigned int uSkinIndex)
{
    ASURA_ASSERT(uSkinIndex<ASURA_ANIMATION_SKIN_COUNT, "Invalid skin index");
    if (m_pxAnimation == NULL) {





        ASURA_ASSERT(uSkinID==0, "Need to use SetSkinAndAnimID() first before subsequent skins can be set via SetSkinID()");
        return;
    }
    m_pxAnimation->SetSkin(uSkinID, uSkinIndex);
}











// match: 0x0116DB50
void Asura_Skin_Instance::ChangeAnimation(const unsigned int uAnimID, const int iAnimFlags, float fTweenDuration)
{
    ASURA_ASSERT(m_pxAnimation, "no skin/hierarchy");
    if (m_pxAnimation != NULL) {

        Asura_AnimationBlend_Tween *pxBlend = new Asura_AnimationBlend_Tween(fTweenDuration, false);
        if (pxBlend != NULL) {
            if (0.00001f > Asura_Maths::Abs(fTweenDuration)) {
                pxBlend->SetWeight(1.0f);
            }
        }
        const int iActualFlags = iAnimFlags | 1 | 8;
        Asura_AnimationController_Animation *pxController = m_pxAnimation->CreateControllerAnimation(iActualFlags, 0, uAnimID, pxBlend, NULL);
        if (pxController != NULL) {
            pxController->Play();
            m_uAnimationControllerID = pxController->GetControllerHash();
        }
    }
}














// match: 0x0116DD70
void Asura_Skin_Instance::ChangeAnimation(const unsigned int uAnimID, const int iAnimFlags, float fTweenDuration, float fStartPos, float fEndPos)
{
    ASURA_ASSERT(m_pxAnimation, "no skin/hierarchy");
    if (m_pxAnimation != NULL) {
        int iActualFlags = iAnimFlags | 1 | 0x10000;
        if ((iActualFlags & 2) == 0) {
            iActualFlags |= 8;
        }
        float fActualStartPos = fStartPos; float fActualEndPos = fEndPos;
        Asura_AnimationBlend_Tween *pxBlend = new Asura_AnimationBlend_Tween(fTweenDuration, false);
        if (pxBlend != NULL) {
            if (0.00001f > Asura_Maths::Abs(fTweenDuration)) {
                pxBlend->SetWeight(1.0f);
            }
        }
        if (fStartPos > fEndPos) {
            fActualStartPos = 1.0f - fActualStartPos;
            fActualEndPos = 1.0f - fActualEndPos;
            iActualFlags |= 0x20000;
        }
        Asura_AnimationController_Animation *pxController = m_pxAnimation->CreateControllerAnimation(iActualFlags, 0, uAnimID, pxBlend, NULL);
        if (pxController != NULL) {
            pxController->SetParametricTimer(fActualStartPos, true);
            if ((iAnimFlags & 0x10000) == 0) {
                pxController->SetParametricTargetTime(fActualEndPos);
            }
            pxController->Play();
            m_uAnimationControllerID = pxController->GetControllerHash();
        }
    }
}

















// match: 0x0116DFE0
void Asura_Skin_Instance::SetNewPosAndOri(const Asura_Vector_3 &xPos, const Asura_Matrix_3x3 &xOri)
{
    if (GetAnimation()) {
        GetAnimation()->SetPositionAndOrientation(xPos, xOri);
    }
}






































// match: 0x0116E060
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Asura_Skin_Instance::Render(unsigned int uCamVisFlags)
{
    if (!Asura_Render::IsSystemEnabled(ASURA_RENDER_SYSTEM_OBJECTS)) {
        return;
    }

    if (dbg_fForceShapeInstanceAlpha >= 0.0f) {
        m_fAlpha = dbg_fForceShapeInstanceAlpha;
    }

    Asura_Animation *const pxAnim = m_pxAnimation;
    if (pxAnim == NULL) {
        return;
    }

    unsigned int uRenderFlags = 0;
    if ((m_uFlags & 0x81) != 0) {
        uRenderFlags |= 0x4000000;
        if ((m_uFlags & 0x80) != 0) {
            pxAnim->SetRGB(0.5f, 0.5f, 0.5f, true);
        } else {
            unsigned int uRGB = ((m_uFlags & 0x20) != 0) ? 0 : m_uAmbientARGB;
            pxAnim->SetRGB(((uRGB >> 16) & 255) / 255.0f, ((uRGB >> 8) & 255) / 255.0f, (uRGB & 255) / 255.0f, true);
        }
    }

    if ((m_uFlags & 2) != 0) {
        uRenderFlags |= 0x40000000;
    }
    if ((m_uFlags & 4) != 0) {
        uRenderFlags |= 0x20000000;
    }
    if ((m_uFlags & 0x400) != 0) {
        uRenderFlags |= 0x8000000;
    }
    if ((m_uFlags & 0x800) != 0) {
        uRenderFlags |= 0x10000000;
    }
    if ((m_uFlags & 0x2000000) != 0) {
        uRenderFlags |= 0x2000000;
    }
    if ((m_uFlags & 0x1000000) != 0) {
        uRenderFlags |= 0x1000000;
    }

    float fOldAnimTimestep = m_fAnimTimestep;
    if (Asura_ScreenShot_System::ShouldFreezeFrame()) {
        m_fAnimTimestep = 0.0f;
    }

    pxAnim->SetAlpha(m_fAlpha, true);
    if ((m_uFlags & 0x200) != 0) {
        Asura_Vector_3 xPos(pxAnim->GetPosition());
        Asura_Matrix_3x3 xMat(pxAnim->GetOrientation());
        Asura_Vector_3 xPosOffset;
        Asura_Quat xQuatOffset;
        if (pxAnim->GetMovementOffset(&xPosOffset, &xQuatOffset)) {
            Asura_Matrix_3x3 xMatOffset;
            xQuatOffset.ToMatrix(xMatOffset);
            xPos = xPos + xPosOffset * xMat;
            xMat = xMat * xMatOffset;
        }
        pxAnim->SetPositionAndOrientation(xPos, xMat);
        pxAnim->Render(uRenderFlags, 0xFFFFFFFF);
    } else {
        pxAnim->Render(uRenderFlags, uCamVisFlags);
    }

    if (Asura_ScreenShot_System::ShouldFreezeFrame()) {
        m_fAnimTimestep = fOldAnimTimestep;
    }
}














































// match: 0x0116E540
void Asura_Skin_Instance::RenderShadow(const unsigned int uCamVisFlags)
{
    bool bNoShadow = (m_uFlags & 2) != 0;
    bool bNoCSMShadow = (m_uFlags & 4) != 0;
    if ((!bNoShadow || !bNoCSMShadow) && m_pxAnimation != NULL) {
        Asura_Shadow_System::RegisterShadowCaster(m_pxAnimation, (bNoShadow << 30) | (bNoCSMShadow << 29));
    }
}






















// match: 0x0116E600
bool Asura_Skin_Instance::LOSTest(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrient, const Asura_LOS_InputData *pxInput, Asura_LOS_OutputData *pxOutput)
{
    ASURA_ASSERT(pxInput && pxOutput, "NULL pointer");
    if (m_pxAnimation != NULL) {
        if ((m_uFlags & 0x200) != 0) {
            Asura_Vector_3 xPos(xPosition);
            Asura_Matrix_3x3 xMat(xOrient);
            Asura_Vector_3 xPosOffset;
            Asura_Quat xQuatOffset;
            if (m_pxAnimation->GetMovementOffset(&xPosOffset, &xQuatOffset)) {
                Asura_Matrix_3x3 xMatOffset;
                xQuatOffset.ToMatrix(xMatOffset);
                xPos = xPos + xPosOffset * xMat;
                xMat = xMat * xMatOffset;
            }
            return m_pxAnimation->LOSTest(xPos, xMat, pxInput, pxOutput);
        } else {
            return m_pxAnimation->LOSTest(xPosition, xOrient, pxInput, pxOutput);
        }
    }

    return false;
}









// match: 0x0116E8A0
int Asura_Skin_Instance::GetTextureIndex() const
{
    if (m_pxAnimation != NULL) {
        const Asura_Hierarchy_Skin *pxSkin = m_pxAnimation->GetSkin(0);
        if (pxSkin != NULL) {
            return pxSkin->Platform_GetTextureIndex();
        }
    }
    return -1;
}

// match: 0x0116E920
unsigned int Asura_Skin_Instance::GetSkinHashID() const
{
    if (m_pxAnimation != NULL) {
        const Asura_Hierarchy_Skin *pxSkin = m_pxAnimation->GetSkin(0);


        ASURA_ASSERT(pxSkin, "");
        if (pxSkin != NULL) {
            return pxSkin->m_uNameHashID;
        }
    }
    return 0;
}

// match: 0x0116EA00
unsigned int Asura_Skin_Instance::GetCurrentHierarchyAnimID() const
{
    if (m_pxAnimation != NULL && m_uAnimationControllerID != 0) {
        const Asura_AnimationController_Animation *pxController = m_pxAnimation->GetControllerAnimationFromHash(m_uAnimationControllerID);
        if (pxController != NULL) {
            return pxController->GetAnimationHash();
        }
    }
    return 0;
}


// match: 0x0116EA90
void Asura_Skin_Instance::SetAnimEndTime(const float fAnimEndTime)
{
    if (m_pxAnimation != NULL && m_uAnimationControllerID != 0) {
        Asura_AnimationController_Animation *pxController = m_pxAnimation->GetControllerAnimationFromHash(m_uAnimationControllerID);
        if (pxController != NULL) {
            pxController->SetParametricEndTime(fAnimEndTime);
        }
    }
}



// match: 0x0116EB30
float Asura_Skin_Instance::GetAnimEndTime() const
{
    if (m_pxAnimation != NULL && m_uAnimationControllerID != 0) {
        const Asura_AnimationController_Animation *pxController = m_pxAnimation->GetControllerAnimationFromHash(m_uAnimationControllerID);
        if (pxController != NULL) {
            return pxController->GetParametricEndTime();
        }
    }
    return 0.0f;
}


// match: 0x0116EC00
int Asura_Skin_Instance::GetAnimFlags() const
{
    if (m_pxAnimation != NULL && m_uAnimationControllerID != 0) {
        const Asura_AnimationController_Animation *pxController = m_pxAnimation->GetControllerAnimationFromHash(m_uAnimationControllerID);
        if (pxController != NULL) {
            return pxController->GetControllerFlags();
        }
    }
    return 0;
}


// match: 0x0116EC90
bool Asura_Skin_Instance::HasAnimFinished() const
{
    if (m_pxAnimation != NULL && m_uAnimationControllerID != 0) {
        const Asura_AnimationController_Animation *pxController = m_pxAnimation->GetControllerAnimationFromHash(m_uAnimationControllerID);
        if (pxController != NULL) {
            return pxController->IsFinished();
        }
    }
    return true;
}


// match: 0x0116ED30
bool Asura_Skin_Instance::GetMarkerLocationFromHash(unsigned int uMarkerHash, Asura_Vector_3 *pxOutputPosition, Asura_Matrix_3x3 *pxOutputOrient, bool bWorldSpace, int iAttachID, const bool bUseCachedData) const
{
    if (m_pxAnimation == NULL) {
        return false;
    }
    if (bUseCachedData) {
        return m_pxAnimation->GetCachedMarkerLocationFromHash(uMarkerHash, pxOutputPosition, pxOutputOrient, bWorldSpace, iAttachID);
    } else {
        return m_pxAnimation->GetMarkerLocationFromHash(uMarkerHash, pxOutputPosition, pxOutputOrient, bWorldSpace, iAttachID);
    }
}



// match: 0x0116EDF0
void Asura_Skin_Instance::UpdateLighting() const
{
    if ((m_uFlags & 0x81) != 0) {
        Asura_RGBA xColour;
        if ((m_uFlags & 0x80) != 0) {
            xColour.FromUIntARGB(0x808080);
        } else {
            xColour.FromUIntARGB(GetAmbientARGB());
        }
        Asura_GI_Solution::s_xSHForCurrentRender.Zero();
        Asura_GI_Solution::s_xSHForCurrentRender.m_afRedCoefficients[0] = xColour.m_fR;
        Asura_GI_Solution::s_xSHForCurrentRender.m_afGreenCoefficients[0] = xColour.m_fG;
        Asura_GI_Solution::s_xSHForCurrentRender.m_afBlueCoefficients[0] = xColour.m_fB;
    } else if (m_pxParentAnimation != NULL) {
        m_pxParentAnimation->UpdateLighting(0);
    } else {
        const bool bJustLightOnce = (m_uFlags & 0x100) != 0;
        if (!bJustLightOnce || !m_xLightingSolution.IsStaticValid()) {
            if (GetAnimation()) {
                m_xLightingSolution.SetPosition(GetAnimation()->GetPosition());
            }
        }

        bool bIncludeDynamicLights = !bJustLightOnce;
        if (!Asura_SortedRender::IsTransparentPass()) {
            bIncludeDynamicLights = false;
        }
        m_xLightingSolution.RecalculateLighting(true, bIncludeDynamicLights);
    }
}













// match: 0x0116F050
void Asura_Skin_Instance::InvalidateLighting()
{
    m_xLightingSolution.Reset();
}
// match: 0x0116F0B0
void Asura_Skin_Instance::SetParentAnimation(Asura_Animation *pxParentAnimation)
{
    if (m_pxAnimation != NULL) {


        ASURA_ASSERT(m_pxAnimation->GetParent() == m_pxParentAnimation, "Something else changing the parent animation??");
        m_pxAnimation->SetParent(pxParentAnimation);
    }
    m_pxParentAnimation = pxParentAnimation;
}
// match: 0x0116F190
void Asura_Skin_Instance::SetTextureAnimSequence(unsigned int uSequence)
{
    if (m_pxAnimation == NULL) {

        ASURA_ASSERT(0, "SetTextureAnimSequence only supported by animating shape instances");
        return;
    }
    m_pxAnimation->SetTextureAnimSequence(uSequence);
}
// match: 0x0116F260
void Asura_Skin_Instance::SetTextureAnimSpeed(float fSpeed)
{
    if (m_pxAnimation == NULL) {

        ASURA_ASSERT(0, "SetTextureAnimSpeed only supported by animating shape instances");
        return;
    }
    m_pxAnimation->SetTextureAnimSpeed(fSpeed);
}
