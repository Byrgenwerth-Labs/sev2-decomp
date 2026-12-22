#include "Animation/Asura_Hierarchy.h"
#include "Animation/Asura_Animation.h"
#include "Core/Memory/Asura_Mem.h"
#include "Debugging/Asura_CPUProfile_Renderer.h"
#include "Interface/Asura_CommandConsole.h"
#include "Rendering/Asura_Render.h"
#include "Rendering/Asura_SortedRender.h"

// data: 0x01A2C450
bool Asura_Hierarchy_System::s_bBoneUpdatesEnabled = true;
// data: 0x01A2C451
bool Asura_Hierarchy_System::s_bHierarchyInstancingEnabled = true;
// data: 0x01A2C454
int Asura_Hierarchy_System::s_iMultipleStripInstancingThreshold = 2;
// data: 0x01A42248
bool Asura_Hierarchy_System::s_bJustRenderForCurCam = false;
// data: 0x01A42249
bool Asura_Hierarchy_System::s_bNoCulling = false;

























































// match: 0x00BC6CF0
void Asura_Hierarchy_Anim::GetRelativeBonePosition(int iBone, float fTimer, Asura_Vector_3 *pxOutputPos, Asura_Quat *pxOutputQuat, Asura_Cached_KeyFrame *pxCachedKeyFrame) const
{
    if (iBone < 0 || iBone >= GetBoneArraySize()) {

        ASURA_ASSERT(false, "Invalid bone index");
        return;
    }

    const int iNumberOfKeyFrames = GetNumberOfKeyFrames(iBone);
    if (iNumberOfKeyFrames == 1) {
        if (pxOutputQuat != NULL) {
            SlowGetKeyFrameQuat(*pxOutputQuat, iBone, 0);
        }
        if (pxOutputPos != NULL) {
            *pxOutputPos = GetKeyFramePosition(iBone, 0);
        }
        return;
    }

    const unsigned short *usCompressedTimeKeyFrames = GetCompressedTimeKeyFrames();
    const unsigned int uBoneFirstKeyframeIndex = GetBoneFirstKeyframeIndex(iBone);

    if (pxCachedKeyFrame != NULL) {
        Asura_Mem::PreFetchData(pxCachedKeyFrame, 144);

        bool bCacheIsValid = false;
        if (fTimer >= pxCachedKeyFrame->m_fTime1 && pxCachedKeyFrame->m_fTime2 >= fTimer) {
            bCacheIsValid = true;
        } else if (fTimer >= pxCachedKeyFrame->m_fTime2 && pxCachedKeyFrame->m_fTime3 >= fTimer) {
            pxCachedKeyFrame->m_iIndex1++;
            pxCachedKeyFrame->m_xQuat1 = pxCachedKeyFrame->m_xQuat2;
            GetKeyFrameQuat(pxCachedKeyFrame->m_xQuat2, iBone, pxCachedKeyFrame->m_iIndex1 + 1);
            pxCachedKeyFrame->m_xPos1 = pxCachedKeyFrame->m_xPos2;
            pxCachedKeyFrame->m_xPos2 = GetKeyFramePosition(iBone, pxCachedKeyFrame->m_iIndex1 + 1);
            pxCachedKeyFrame->m_fTime1 = pxCachedKeyFrame->m_fTime2;
            pxCachedKeyFrame->m_fTime2 = pxCachedKeyFrame->m_fTime3;
            if (pxCachedKeyFrame->m_iIndex1 + 2 < iNumberOfKeyFrames) {
                pxCachedKeyFrame->m_fTime3 = FastGetCompressedKeyFrameTime(usCompressedTimeKeyFrames, uBoneFirstKeyframeIndex, pxCachedKeyFrame->m_iIndex1 + 2);
            } else {
                pxCachedKeyFrame->m_fTime3 = 1.0f;
            }
            bCacheIsValid = true;
        }

        if (bCacheIsValid) {
            const float fTimeSlice = Asura_Maths::ClampToRange((fTimer - pxCachedKeyFrame->m_fTime1) / (pxCachedKeyFrame->m_fTime2 - pxCachedKeyFrame->m_fTime1), 0.0f, 1.0f);
            if (pxOutputQuat != NULL) {
                pxOutputQuat->Slerp(pxCachedKeyFrame->m_xQuat1, pxCachedKeyFrame->m_xQuat2, fTimeSlice);
            }
            if (pxOutputPos != NULL) {
                *pxOutputPos = (pxCachedKeyFrame->m_xPos1 * (1.0f - fTimeSlice)) + (pxCachedKeyFrame->m_xPos2 * fTimeSlice);
            }
            return;
        }
    }

    int iFrame = 0;
    int iNextFrame = iNumberOfKeyFrames - 1;
    float fFrameTimeOfQuat0 = 0.0f;
    float fFrameTimeOfQuat1 = 1.0f;

    while (true) {
        int iMiddle = (iFrame + iNextFrame) >> 1;
        if (iMiddle == iFrame) {
            break;
        }

        float fMiddleFrameTime = FastGetCompressedKeyFrameTime(usCompressedTimeKeyFrames, uBoneFirstKeyframeIndex, iMiddle);
        if (fMiddleFrameTime > fTimer) {
            iNextFrame = iMiddle;
            fFrameTimeOfQuat1 = fMiddleFrameTime;
        } else {
            iFrame = iMiddle;
            fFrameTimeOfQuat0 = fMiddleFrameTime;
        }
    }

    const float fTimeSlice = Asura_Maths::ClampToRange((fTimer - fFrameTimeOfQuat0) / (fFrameTimeOfQuat1 - fFrameTimeOfQuat0), 0.0f, 1.0f);

    if (pxCachedKeyFrame != NULL) {
        pxCachedKeyFrame->m_iIndex1 = iFrame;
        GetKeyFrameQuat(pxCachedKeyFrame->m_xQuat1, iBone, iFrame);
        GetKeyFrameQuat(pxCachedKeyFrame->m_xQuat2, iBone, iNextFrame);
        if (pxOutputQuat != NULL) {
            pxOutputQuat->Slerp(pxCachedKeyFrame->m_xQuat1, pxCachedKeyFrame->m_xQuat2, fTimeSlice);
        }

        pxCachedKeyFrame->m_xPos1 = GetKeyFramePosition(iBone, iFrame);
        pxCachedKeyFrame->m_xPos2 = GetKeyFramePosition(iBone, iNextFrame);
        if (pxOutputPos != NULL) {
            *pxOutputPos = (pxCachedKeyFrame->m_xPos1 * (1.0f - fTimeSlice)) + (pxCachedKeyFrame->m_xPos2 * fTimeSlice);
        }

        pxCachedKeyFrame->m_fTime1 = FastGetCompressedKeyFrameTime(usCompressedTimeKeyFrames, uBoneFirstKeyframeIndex, iFrame);
        pxCachedKeyFrame->m_fTime2 = FastGetCompressedKeyFrameTime(usCompressedTimeKeyFrames, uBoneFirstKeyframeIndex, iNextFrame);
        if (iNextFrame + 1 < iNumberOfKeyFrames) {
            pxCachedKeyFrame->m_fTime3 = FastGetCompressedKeyFrameTime(usCompressedTimeKeyFrames, uBoneFirstKeyframeIndex, iNextFrame + 1);
        } else {
            pxCachedKeyFrame->m_fTime3 = 1.0f;
        }
        return;
    }

    if (pxOutputQuat != NULL) {
        Asura_Quat xQuat1;
        Asura_Quat xQuat2;
        GetKeyFrameQuat(xQuat1, iBone, iFrame);
        GetKeyFrameQuat(xQuat2, iBone, iNextFrame);
        pxOutputQuat->Slerp(xQuat1, xQuat2, fTimeSlice);
    }

    if (pxOutputPos != NULL) {
        const Asura_Vector_3 &xPos1 = GetKeyFramePosition(iBone, iFrame);
        const Asura_Vector_3 &xPos2 = GetKeyFramePosition(iBone, iNextFrame);
        *pxOutputPos = (xPos1 * (1.0f - fTimeSlice)) + (xPos2 * fTimeSlice);
    }
}
































































// match: 0x00BC7A10
bool Asura_Hierarchy_Anim::GetMovementOffset(const Asura_Hierarchy_Skin *pxSkin, float fTimer, Asura_Vector_3 *pxOutput, bool bMirrored) const
{
    if (!m_bHasMovementData) {
        return false;
    }
    if (pxOutput == NULL) {
        return false;
    }

    GetRelativeBonePosition(GetMovementBoneIndex(), fTimer, pxOutput, NULL, NULL);
    if (pxOutput != NULL && pxSkin != NULL) {
        *pxOutput *= GetMovementScale(pxSkin);
    }
    if (bMirrored && pxOutput != NULL) {
        pxOutput->x = -pxOutput->x;
    }

    return true;
}






// match: 0x00BC7B70
bool Asura_Hierarchy_Anim::GetMovementOffset(const Asura_Hierarchy_Skin *pxSkin, float fTimer, Asura_Vector_3 *pxOutputPos, Asura_Quat *pxOutputQuat, bool bMirrored) const
{
    if (!m_bHasMovementData) {
        return false;
    }

    GetRelativeBonePosition(GetMovementBoneIndex(), fTimer, pxOutputPos, pxOutputQuat, NULL);
    if (pxOutputPos != NULL && pxSkin != NULL) {
        *pxOutputPos *= GetMovementScale(pxSkin);
    }
    if (bMirrored) {
        if (pxOutputPos != NULL) {
            pxOutputPos->x = -pxOutputPos->x;
        }
        if (pxOutputQuat != NULL) {
            pxOutputQuat->y = -pxOutputQuat->y;
            pxOutputQuat->z = -pxOutputQuat->z;
        }
    }

    return true;
}





// match: 0x00BC7CA0
bool Asura_Hierarchy_Anim::GetVelocity(const Asura_Hierarchy_Skin *pxSkin, float fTimer, float fDuration, Asura_Vector_3 *pxOutput, bool bMirrored, bool bReversed) const
{
    if (!m_bHasMovementData) return false;
    if (pxOutput == NULL) return false;
    if (fDuration == 0.0f) return false;


    ASURA_ASSERT(fTimer>= 0.0f && fTimer<= 1.0f, "");
    if (0.0f > fTimer) {
        fTimer = 0.0f;
    }
    if (fTimer > 1.0f) {
        fTimer = 1.0f;
    }

    int iFrame;
    int iNextFrame;
    int iBone = GetMovementBoneIndex();
    int iNumberOfKeyFrames = GetNumberOfKeyFrames(iBone);
    if (iNumberOfKeyFrames == 1) {
        pxOutput->Zero();
        return true;
    }

    const unsigned short *usCompressedTimeKeyFrames = GetCompressedTimeKeyFrames();
    const unsigned int uBoneFirstKeyframeIndex = GetBoneFirstKeyframeIndex(iBone);

    float fTime0 = FastGetCompressedKeyFrameTime(usCompressedTimeKeyFrames, uBoneFirstKeyframeIndex, 0);
    float fTime1 = FastGetCompressedKeyFrameTime(usCompressedTimeKeyFrames, uBoneFirstKeyframeIndex, 1);

    for (iFrame = 0, iNextFrame = iFrame + 1; iFrame < iNumberOfKeyFrames - 2; ++iFrame, ++iNextFrame, fTime1 = FastGetCompressedKeyFrameTime(usCompressedTimeKeyFrames, uBoneFirstKeyframeIndex, iNextFrame)) {
        if (fTime1 > fTimer) {
            break;
        }
        fTime0 = fTime1;
    }

    const Asura_Vector_3 &p1 = GetKeyFramePosition(iBone, iFrame);
    const Asura_Vector_3 &p2 = GetKeyFramePosition(iBone, iNextFrame);

    *pxOutput = (p2 - p1) / ((fTime1 - fTime0) * fDuration);
    if (pxSkin != NULL) {
        *pxOutput *= GetMovementScale(pxSkin);
    }
    if (bReversed) {
        *pxOutput = *pxOutput * -1.0f;
    }
    if (bMirrored) {
        pxOutput->x = -pxOutput->x;
    }

    return true;
}










// match: 0x00BC7FF0
bool Asura_Hierarchy_Anim::GetAngularVelocity(float fTimer, float fDuration, Asura_Vector_3 *pxOutputAxis, float *pfOutputAngle, bool bMirrored, bool bReversed) const
{
    if (!m_bHasMovementData) return false;
    if (pxOutputAxis == NULL || pfOutputAngle == NULL) return false;
    if (fDuration == 0.0f) return false;


    ASURA_ASSERT(fTimer>= 0.0f && fTimer<= 1.0f, "");
    if (0.0f > fTimer) {
        fTimer = 0.0f;
    }
    if (fTimer > 1.0f) {
        fTimer = 1.0f;
    }

    int iFrame;
    int iNextFrame;
    int iBone = GetMovementBoneIndex();
    int iNumberOfKeyFrames = GetNumberOfKeyFrames(iBone);
    if (iNumberOfKeyFrames == 1) {
        *pxOutputAxis = Asura_Vector_3(0.0f, 1.0f, 0.0f);
        *pfOutputAngle = 0.0f;
        return true;
    }

    const unsigned short *usCompressedTimeKeyFrames = GetCompressedTimeKeyFrames();
    const unsigned int uBoneFirstKeyframeIndex = GetBoneFirstKeyframeIndex(iBone);

    float fTime0 = FastGetCompressedKeyFrameTime(usCompressedTimeKeyFrames, uBoneFirstKeyframeIndex, 0);
    float fTime1 = FastGetCompressedKeyFrameTime(usCompressedTimeKeyFrames, uBoneFirstKeyframeIndex, 1);

    for (iFrame = 0, iNextFrame = iFrame + 1; iFrame < iNumberOfKeyFrames - 2; ++iFrame, ++iNextFrame, fTime1 = FastGetCompressedKeyFrameTime(usCompressedTimeKeyFrames, uBoneFirstKeyframeIndex, iNextFrame)) {
        if (fTime1 > fTimer) {
            break;
        }
        fTime0 = fTime1;
    }

    Asura_Quat xQuat1;
    Asura_Quat xQuat2;
    GetKeyFrameQuat(xQuat1, iBone, iFrame);
    GetKeyFrameQuat(xQuat2, iBone, iNextFrame);

    xQuat1.Invert();
    Asura_Quat xQuatDiff = xQuat1 * xQuat2;
    *pfOutputAngle = xQuatDiff.ToRotation(*pxOutputAxis);
    *pfOutputAngle = *pfOutputAngle / ((fTime1 - fTime0) * fDuration);
    if (bReversed) {
        *pfOutputAngle = -*pfOutputAngle;
    }
    if (bMirrored) {
        pxOutputAxis->y = -pxOutputAxis->y;
        pxOutputAxis->z = -pxOutputAxis->z;
    }

    return true;
}






























































































// match: 0x00BC8410
void Asura_Hierarchy_System::Render(Asura_Animation *pxAnimation, unsigned int uCamVisFlags, unsigned int uRenderFlags)
{
    ASURA_ASSERT(pxAnimation, "");
    if (!Asura_Render::IsSystemEnabled(ASURA_RENDER_SYSTEM_OBJECTS)) {
        return;
    }

    if (Asura_SortedRender::IsActive()) {
        Asura_SortedRender::AddAnimation(pxAnimation, uCamVisFlags, uRenderFlags);
    }
    else
    {
        bool bUseInstancing = Asura_SortedRender::IsObjectInstanced();
        int iStripNumber = Asura_SortedRender::GetCurrentInstanceStrip();

        pxAnimation->UpdateLighting(uRenderFlags);

        if (pxAnimation->GetSkin()->IsSkinnedModel()) {
            if (Asura_CPUProfile_Renderer::IsDetailedEntityRender()) {
                Asura_CPUProfile_Renderer::SetName(37, "Entity Render - Render Skin");
                Asura_CPUProfile_Renderer::StartProfile(37);
            }

            Project_RenderSkin(pxAnimation, uCamVisFlags, uRenderFlags);

            if (bUseInstancing) {
                if (iStripNumber == 0) {
                    Asura_Render::AddToSmoothSkinsRendered(1);
                }
            } else {
                Asura_Render::AddToSmoothSkinsRendered(1);
            }

            if (Asura_CPUProfile_Renderer::IsDetailedEntityRender()) {
                Asura_CPUProfile_Renderer::StopProfile(37);
            }
            return;
        }

        if (Asura_CPUProfile_Renderer::IsDetailedEntityRender()) {
            Asura_CPUProfile_Renderer::SetName(38, "Entity Render - Render Hierarchy");
            Asura_CPUProfile_Renderer::StartProfile(38);
        }

        Project_RenderHierarchy(pxAnimation, uCamVisFlags, uRenderFlags);

        if (bUseInstancing) {
            if (iStripNumber == 0) {
                Asura_Render::AddToHierarchiesRendered(1);
            }
        } else {
            Asura_Render::AddToHierarchiesRendered(1);
        }

        if (Asura_CPUProfile_Renderer::IsDetailedEntityRender()) {
            Asura_CPUProfile_Renderer::StopProfile(38);
        }
    }
}

































// match: 0x00BC87E0
void Asura_Hierarchy_System::Initialise()
{
    Project_Initialise();
    Platform_Initialise();

    Asura_CommandConsole::AddVar(L"Entity.Instancing.Enabled", &s_bHierarchyInstancingEnabled);
    Asura_CommandConsole::AddVar(L"Entity.Instancing.MultipleStripInstancingThreshold", &s_iMultipleStripInstancingThreshold, 2, 10);
}

// match: 0x00BC8860
void Asura_Hierarchy_System::Shutdown()
{
    Project_Shutdown();
    Platform_Shutdown();
}
// match: 0x00BC88B0
void Asura_Hierarchy_System::Reset()
{
    Project_Reset();
    Platform_Reset();
}
