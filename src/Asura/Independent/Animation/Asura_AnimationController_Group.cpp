#include "Animation/Asura_AnimationController_Group.h"
#include "Animation/Asura_Animation.h"
#include "Animation/Asura_AnimationBlend.h"
#include "Animation/Asura_Animation_System.h"
#include "Animation/Asura_Hierarchy.h"
#include "Animation/Asura_Hierarchy_Tween.h"
#include "Core/Asura_Timers.h"
#include "Debugging/Asura_LogFile.h"
#include "Rendering/Asura_Colour.h"
#include "Rendering/Asura_Primitive_Render.h"
#include "Rendering/Asura_Viewport.h"

// data: 0x01A2C3E8
static unsigned int dbg_uGroupNumIndentationChars = 2;






































































// match: 0x00BB4150
Asura_AnimationController_Group::Asura_AnimationController_Group(const unsigned int uControllerHash, const unsigned int uInitialFlags, const unsigned int uPriority, Asura_AnimationController_Group *pxParentGroup)
    : Asura_AnimationController(uControllerHash, uInitialFlags, uPriority)
    , m_uGroupFlags(0)
    , m_pxTweenStore(NULL)
    , m_pxFirstChildController(NULL)
    , m_pxLastChildController(NULL)
    , m_uFrameNumberStamp(0)
{
    if (!(uInitialFlags & 0x40000)) {
        m_bNeedsToDeleteTweenStore = 1;


        m_pxTweenStore = new Asura_Hierarchy_Tween;
    } else {


        ASURA_ASSERT(pxParentGroup, "No parent group specified for group with AACG_FLAG_INHERIT_PARENT_TWEEN_STORE set");
        if (pxParentGroup != NULL) {
            m_pxTweenStore = &pxParentGroup->GetTweenStore();
        }
    }
}












// match: 0x00BB46D0
Asura_AnimationController_Group::~Asura_AnimationController_Group()
{
    m_pxAsuraAnimation->m_xControllerData.m_xControllerGroupContainer.Erase(m_uControllerHash);

    DestroyAllChildControllers();

    if (m_bNeedsToDeleteTweenStore) {
        delete m_pxTweenStore;
    }
}













// match: 0x00BB4880
bool Asura_AnimationController_Group::AddChildController(Asura_AnimationController &xController, Asura_AnimationBlend *pxBlend)
{
    ASURA_ASSERT(m_uNumChildControllers <= 100, "Sanity check: Too many child controllers in this group");

    if (!xController.GetBlendToNextController()) {
        xController.SetParentControllerHash(GetControllerHash());

        if (pxBlend == NULL) {
            Asura_AnimationController *pxCurrentController = m_pxFirstChildController;
            while (pxCurrentController != NULL) {
                Asura_AnimationBlend *pxNextBlend = pxCurrentController->GetBlendToNextController();
                Asura_AnimationController *pxNextController = (pxNextBlend == NULL) ? NULL : pxNextBlend->GetNextController();
                m_pxAsuraAnimation->DestroyController(pxCurrentController->GetControllerHash());
                pxCurrentController = pxNextController;
            }
            m_pxFirstChildController = &xController;
            m_pxLastChildController = &xController;
            ++m_uNumChildControllers;
            return true;
        } else {
            const unsigned int uPriority = xController.GetPriority();
            Asura_AnimationController *pxCurrentController = m_pxLastChildController;
            Asura_AnimationBlend *pxNextBlend = NULL;

            if (pxCurrentController == NULL) {
                m_pxFirstChildController = &xController;
                m_pxLastChildController = &xController;
                delete pxBlend;
                ++m_uNumChildControllers;
                return true;
            } else {
                do {
                    const unsigned int uCurrentPriority = pxCurrentController->GetPriority();
                    if (uPriority <= uCurrentPriority) {
                        pxCurrentController->SetBlendToNextController(pxBlend);
                        pxBlend->SetNextController(&xController);
                        xController.SetBlendToPreviousController(pxBlend);
                        pxBlend->SetPreviousController(pxCurrentController);

                        if (pxNextBlend == NULL) {
                            m_pxLastChildController = &xController;
                        } else {
                            xController.SetBlendToNextController(pxNextBlend);
                            pxNextBlend->SetPreviousController(&xController);
                        }

                        ++m_uNumChildControllers;
                        return true;
                    } else {
                        Asura_AnimationBlend *pxPreviousBlend = pxCurrentController->GetBlendToPreviousController();
                        Asura_AnimationController *pxPreviousController = (pxPreviousBlend == NULL) ? NULL : pxPreviousBlend->GetPreviousController();
                        pxNextBlend = pxPreviousBlend;
                        pxCurrentController = pxPreviousController;
                    }
                } while (pxCurrentController != NULL);

                delete pxBlend;











































                pxBlend = new Asura_AnimationBlend(1.0f);
                m_pxFirstChildController->SetBlendToPreviousController(pxBlend);
                pxBlend->SetPreviousController(&xController);
                xController.SetBlendToNextController(pxBlend);
                pxBlend->SetNextController(m_pxFirstChildController);
                m_pxFirstChildController = &xController;
                ++m_uNumChildControllers;
                return true;
            }
        }
    } else {






        ASURA_ASSERT(false, "Controller cannot be added to this group because its already linked to something else.");
        delete pxBlend;
        return false;
    }
}










// match: 0x00BB4FD0
bool Asura_AnimationController_Group::DestroyChildController(Asura_AnimationController *pxController)
{
    Asura_AnimationBlend *pxPreviousBlend = NULL;
    Asura_AnimationController *pxPreviousController = NULL;
    Asura_AnimationController *pxCurrentController = m_pxFirstChildController;

    while (pxCurrentController != NULL) {
        Asura_AnimationBlend *pxNextBlend = pxCurrentController->GetBlendToNextController();
        Asura_AnimationController *pxNextController = (pxNextBlend == NULL) ? NULL : pxNextBlend->GetNextController();

        if (pxCurrentController == pxController) {
            --m_uNumChildControllers;
            if (pxPreviousController == NULL) {
                m_pxFirstChildController = pxNextController;
                if (pxNextController == NULL) {
                    m_pxLastChildController = pxPreviousController;
                } else {
                    pxNextBlend->SetNextController(NULL);
                    pxNextController->SetBlendToPreviousController(pxPreviousBlend);
                }
                delete pxController;
                return true;
            } else {
                pxPreviousBlend->PreDestructionShutdown();
                pxPreviousController->SetBlendToNextController(pxNextBlend);
                if (pxNextBlend == NULL) {
                    m_pxLastChildController = pxPreviousController;
                } else {
                    pxNextBlend->SetPreviousController(pxPreviousController);
                }
                pxPreviousBlend->SetPreviousController(NULL);
                pxCurrentController->SetBlendToNextController(NULL);
                delete pxPreviousBlend;
                return true;
            }
        } else {
            pxPreviousBlend = pxNextBlend;
            pxPreviousController = pxCurrentController;
            pxCurrentController = pxNextController;
        }
    }

    return false;
}






































// match: 0x00BB5270
bool Asura_AnimationController_Group::DestroyAllChildControllers()
{
    delete m_pxFirstChildController;
    m_pxFirstChildController = NULL;
    m_pxLastChildController = NULL;
    m_uNumChildControllers = 0;
    m_bIsUsingSubsetOfBones = 0;
    return true;
}















// match: 0x00BB5370
bool Asura_AnimationController_Group::DestroyChildControllers(bool (__cdecl *pfnShouldDeleteCallback)(const Asura_AnimationController *))
{
    Asura_AnimationController *pxCurrentController = m_pxFirstChildController;
    while (pxCurrentController != NULL) {
        Asura_AnimationController *pxTempController = pxCurrentController;
        pxCurrentController = (pxCurrentController->GetBlendToNextController()) ? pxCurrentController->GetBlendToNextController()->GetNextController() : NULL;
        if (pfnShouldDeleteCallback(pxTempController)) {
            DestroyChildController(pxTempController);
        }
    }
    return true;
}














// match: 0x00BB5450
void Asura_AnimationController_Group::CloneTweenStore(const Asura_AnimationController_Group &xGroup)
{
    m_pxTweenStore->Copy(&xGroup.GetTweenStore());
}











// match: 0x00BB54F0
void Asura_AnimationController_Group::Deactivate()
{
    if (!(m_uControllerFlags & 0x20000)) {
        m_pxTweenStore->DeleteTweenStore();
    }
    Asura_AnimationController::Deactivate();
}











// match: 0x00BB5560
unsigned int Asura_AnimationController_Group::TweenBoundingBox(Asura_Bounding_Box &xBB)
{
    unsigned int uNumUpdated = 0;
    if (m_pxFirstChildController != NULL) {
        Asura_AnimationController *pxCurrentController = m_pxFirstChildController;
        while (pxCurrentController != NULL) {
            Asura_AnimationBlend *pxNextBlend = pxCurrentController->GetBlendToNextController();
            Asura_AnimationController *pxNextController = (pxNextBlend == NULL) ? NULL : pxNextBlend->GetNextController();
            if (pxCurrentController->IsActive()) {
                uNumUpdated += pxCurrentController->TweenBoundingBox(xBB);
            }
            pxCurrentController = pxNextController;
        }
    }
    return uNumUpdated;
}
























// match: 0x00BB5660
unsigned int Asura_AnimationController_Group::TweenVelocity(const Asura_Hierarchy_Skin &xSkin, const float fWeight, const bool bDeltasUseBlends, const bool bSlerpVelocity, Asura_AnimationController_Group *pxParentGroup)
{
    const unsigned int uNumberOfBones = xSkin.NumberOfBones;
    unsigned int uNumUpdated = 0;
    m_pxTweenStore->SetNumberOfBones(uNumberOfBones);

    if (m_pxFirstChildController != NULL) {
        float fPreviousWeight = 1.0f;
        bool bPreviousDeltasUseBlends = false;
        bool bPreviousSlerpVelocity = false;
        Asura_AnimationController *pxCurrentController = m_pxFirstChildController;
        while (pxCurrentController != NULL) {
            Asura_AnimationBlend *pxNextBlend = pxCurrentController->GetBlendToNextController();
            Asura_AnimationController *pxNextController = (pxNextBlend == NULL) ? NULL : pxNextBlend->GetNextController();
            if (pxCurrentController->IsActive()) {
                unsigned int uNumChildrenUpdated;
                if (fPreviousWeight > 0.0f) {
                    const bool bChildDeltasUseBlends = (bPreviousDeltasUseBlends || m_bDeltasUseBlends);
                    uNumChildrenUpdated = pxCurrentController->TweenVelocity(xSkin, fPreviousWeight, bChildDeltasUseBlends, bPreviousSlerpVelocity, this);
                } else {
                    uNumChildrenUpdated = 0;
                }
                uNumUpdated += uNumChildrenUpdated;
            }
            if (pxNextBlend != NULL) {
                fPreviousWeight = pxNextBlend->GetWeight();
                bPreviousDeltasUseBlends = pxNextBlend->GetDeltasUseBlends();
                bPreviousSlerpVelocity = pxNextBlend->GetSlerpVelocity();
            }
            pxCurrentController = pxNextController;
        }
    }

    if (pxParentGroup != NULL && uNumUpdated > 0) {
        Asura_Hierarchy_Tween &xToTweenStore = pxParentGroup->GetTweenStore();
        const bool bGroupDeltasUseBlends = (bDeltasUseBlends && m_pxBlendToPreviousController != NULL);
        const bool bBlendBoneData = m_pxTweenStore->IsBoneDataDelta(0) ? (xToTweenStore.IsBoneDataDelta(0) ? bGroupDeltasUseBlends : false) : true;
        if (bBlendBoneData) {
            m_pxTweenStore->BlendVelocityIntoTweenStore(fWeight, xToTweenStore, bSlerpVelocity);
            m_pxTweenStore->BlendAngularVelocityIntoTweenStore(fWeight, xToTweenStore);
            m_pxTweenStore->BlendMovementOffsetIntoTweenStore(fWeight, xToTweenStore);
        } else {
            m_pxTweenStore->AddVelocityIntoTweenStore(fWeight, xToTweenStore);
            m_pxTweenStore->AddAngularVelocityIntoTweenStore(fWeight, xToTweenStore);
            m_pxTweenStore->AddMovementOffsetIntoTweenStore(fWeight, xToTweenStore);
        }
        if (m_pxTweenStore->IsBlendError()) {
            xToTweenStore.SetBlendError(true);
        }
    }

    return uNumUpdated;
}


























































// match: 0x00BB64E0
unsigned int Asura_AnimationController_Group::TweenBoneData(const Asura_Hierarchy_Skin &xSkin, const unsigned int uFirstBone, const unsigned int uLODLastBone, const unsigned int uRealLastBone, const float fWeight, const bool bDeltasUseBlends, Asura_AnimationController_Group *pxParentGroup)
{
    const unsigned int uNumberOfBones = xSkin.NumberOfBones;
    unsigned int uNumUpdated = 0;
    m_pxTweenStore->SetNumberOfBones(uNumberOfBones);

    if (m_pxFirstChildController != NULL) {
        float fPreviousWeight = 1.0f;
        bool bPreviousBlendDeltasUseBlends = false;
        Asura_AnimationController *pxCurrentController = m_pxFirstChildController;
        while (pxCurrentController != NULL) {
            Asura_AnimationBlend *pxNextBlend = pxCurrentController->GetBlendToNextController();
            Asura_AnimationController *pxNextController = (pxNextBlend == NULL) ? NULL : pxNextBlend->GetNextController();
            if (pxCurrentController->IsActive()) {
                unsigned int uNumChildrenUpdated;
                if (fPreviousWeight > 0.0f) {
                    uNumChildrenUpdated = pxCurrentController->TweenBoneData(xSkin, uFirstBone, uLODLastBone, uRealLastBone, fPreviousWeight, (bPreviousBlendDeltasUseBlends || m_bDeltasUseBlends), this);
                } else {
                    uNumChildrenUpdated = 0;
                }
                uNumUpdated += uNumChildrenUpdated;
            }
            if (pxNextBlend != NULL) {
                fPreviousWeight = pxNextBlend->GetWeight();
                bPreviousBlendDeltasUseBlends = pxNextBlend->GetDeltasUseBlends();
            }
            pxCurrentController = pxNextController;
        }
    }

    if (pxParentGroup == NULL) {
        m_pxTweenStore->FillInvalidBoneDataWithRestPose(xSkin, uFirstBone, uRealLastBone);
        m_pxTweenStore->SetPositionDataValid(true);
        m_pxTweenStore->SetPositionDataInWorldspace(false);
    } else if (uNumUpdated > 0 && !(m_uControllerFlags & 0x40000)) {
        const bool bGroupDeltasUseBlends = (bDeltasUseBlends && m_pxBlendToPreviousController != NULL);
        Asura_Hierarchy_Tween &xToTweenStore = pxParentGroup->GetTweenStore();
        for (unsigned int uBone = uFirstBone; uBone <= uLODLastBone; ++uBone) {
            const bool bBlendBoneData = m_pxTweenStore->IsBoneDataDelta(uBone) ? (xToTweenStore.IsBoneDataDelta(uBone) ? bGroupDeltasUseBlends : false) : true;
            if (bBlendBoneData) {
                m_pxTweenStore->BlendBoneDataIntoTweenStore(xSkin, uBone, fWeight, xToTweenStore);
            } else {
                m_pxTweenStore->AddBoneDataIntoTweenStore(xSkin, uBone, fWeight, xToTweenStore);
            }
        }
        if (m_pxTweenStore->IsBlendError()) {
            xToTweenStore.SetBlendError(true);
        }
    }

    return uNumUpdated;
}























































// match: 0x00BB7560
bool Asura_AnimationController_Group::HandleMessage(const unsigned int uType, void *pvUserData)
{
    bool bHandledMessage = false;
    const bool bDestroyFromTweenMsg = (uType == DESTROY_FROM_TWEEN_IN_MSG);
    if (!((m_uControllerFlags & 0x10000) && (uType == DESTROY_MSG || bDestroyFromTweenMsg) && pvUserData == NULL)) {
        Asura_AnimationController *pxCurrentController = m_pxFirstChildController;
        while (pxCurrentController != NULL) {
            Asura_AnimationBlend *pxNextBlend = pxCurrentController->GetBlendToNextController();
            Asura_AnimationController *pxNextController = (pxNextBlend == NULL) ? NULL : pxNextBlend->GetNextController();
            bHandledMessage |= pxCurrentController->HandleMessage(uType, bDestroyFromTweenMsg ? NULL : pvUserData);
            if (bDestroyFromTweenMsg && pvUserData != NULL && pvUserData == pxNextController) {
                pxCurrentController = NULL;
            } else {
                pxCurrentController = pxNextController;
            }
        }
    }
    return bHandledMessage;
}






























// match: 0x00BB76C0
void Asura_AnimationController_Group::UpdateTimers(const float fTimeStep, bool bIgnoreTimerFrameStamp)
{
    const unsigned int uCurrentFrameNumber = Asura_Timers::GetFrameNumber();
    if (bIgnoreTimerFrameStamp || m_uFrameNumberStamp != uCurrentFrameNumber) {
        m_uFrameNumberStamp = Asura_Timers::GetFrameNumber();
        m_pxTweenStore->Invalidate();

        if (m_pxFirstChildController != NULL) {
            Asura_AnimationController *pxCurrentController = m_pxFirstChildController;
            bool bIsUsingSubsetOfBones = true;

            while (pxCurrentController != NULL) {
                Asura_AnimationBlend *pxNextBlend = pxCurrentController->GetBlendToNextController();
                Asura_AnimationController *pxNextController = (pxNextBlend == NULL) ? NULL : pxNextBlend->GetNextController();
                pxCurrentController->UpdateTimers(fTimeStep, bIgnoreTimerFrameStamp);
                bIsUsingSubsetOfBones &= pxCurrentController->IsUsingSubsetOfBones();

                if (pxNextBlend != NULL) {
                    pxNextBlend->Update(fTimeStep, *pxCurrentController);
                }

                if (pxCurrentController->IsReadyForDestruction()) {
                    m_pxAsuraAnimation->DestroyController(pxCurrentController->GetControllerHash());
                }

                pxCurrentController = pxNextController;
            }

            m_bIsUsingSubsetOfBones = bIsUsingSubsetOfBones;
        }
    }
}








































// match: 0x00BB79A0
bool Asura_AnimationController_Group::SetBlendWeights(const float *pfWeights, const unsigned int uNumWeights)
{
    if (uNumWeights == GetNumChildBlends()) {
        if (uNumWeights == 0) {
            return true;
        } else {
            Asura_AnimationController *pxCurrentController = m_pxFirstChildController;
            while (pxCurrentController != NULL) {
                Asura_AnimationBlend *pxNextBlend = pxCurrentController->GetBlendToNextController();
                Asura_AnimationController *pxNextController = (pxNextBlend == NULL) ? NULL : pxNextBlend->GetNextController();
                if (pxNextBlend != NULL) {
                    pxNextBlend->SetWeight(*pfWeights);
                    ++pfWeights;
                }
                pxCurrentController = pxNextController;
            }
            return true;
        }
    } else {
















        ASURA_ASSERT(false, "Mismatch between blend-weight counts for this group.");
        return false;
    }
}









// match: 0x00BB7B80
// stop: relocation CRC 0xA1A3029C vs 0x72CF0669 (data CRC and all instructions/referents identical; ucIgnore scope numbering)
bool Asura_AnimationController_Group::SetControllerWeights(const float *pfWeights, const unsigned int uNumControllers)
{
    if (uNumControllers == GetNumChildControllers()) {
        if (uNumControllers < 2) {
            return true;
        } else {
            Asura_AnimationController *pxCurrentController = m_pxLastChildController;
            const float *pfCurrentWeight = pfWeights + uNumControllers - 1;
            float fTotal = 0.0f;
            for (unsigned int u = 0; u < uNumControllers; ++u) {
                fTotal += pfWeights[u];
            }













            ASURA_ASSERT(Asura_Maths::Abs(fTotal - 1.0f) < 0.0001f, "Specified weights do not add up to 1.0f.");

            float fOneMinusCumulative = 1.0f;
            while (pxCurrentController != NULL) {
                Asura_AnimationBlend *pxPreviousBlend = pxCurrentController->GetBlendToPreviousController();
                if (pxPreviousBlend == NULL) {
                    break;
                }
                Asura_AnimationController *pxPreviousController = pxPreviousBlend->GetPreviousController();
                float fCurrentWeight = (fOneMinusCumulative <= 0.0f) ? 0.0f : (*pfCurrentWeight / fOneMinusCumulative);
                fOneMinusCumulative -= *pfCurrentWeight;
                pxPreviousBlend->SetWeight(fCurrentWeight);
                pxCurrentController = pxPreviousController;
                --pfCurrentWeight;
            }
            return true;
        }
    } else {












        ASURA_ASSERT(false, "Mismatch between blend-weight counts for this group.");
        return false;
    }
}










// match: 0x00BB7E80
bool Asura_AnimationController_Group::GetAngularVelocity(Asura_Vector_3 &xOutputAxis, float &fOutputAngle) const
{
    return m_pxTweenStore->GetAngularVelocity(xOutputAxis, fOutputAngle);
}










// match: 0x00BB7F70
bool Asura_AnimationController_Group::GetMovementOffset(Asura_Vector_3 *pxOutputPos, Asura_Quat *pxOutputQuat) const
{
    return m_pxTweenStore->GetMovementOffset(pxOutputPos, pxOutputQuat);
}










// match: 0x00BB8080
bool Asura_AnimationController_Group::GetVelocity(Asura_Vector_3 &xOutput) const
{
    return m_pxTweenStore->GetVelocity(xOutput);
}












// match: 0x00BB8160
// stop: relocation CRC 0x4860E41E vs 0xBC4A0F33 (data CRC 0xBACECEA7 and all instructions/referents identical; internal $LN label numbering)
void Asura_AnimationController_Group::PrintDebugInfo(unsigned int &uRow, unsigned int &uCol, float &fAlpha, const Asura_AnimationController_Group *pxParentGroup, const char *szFilename) const
{
    float fOriginalFade = fAlpha;
    Asura_Primitive_Render::SetRenderParams(0.0f, 0xA9FE0D4F, false);
    float fScaledAlpha = fAlpha * 0.9f + 0.1f;
    Asura_RGBA xFadedColour(0xFFBBBBBB);
    Asura_RGBA xColour(0xFF0E93D8);
    xColour *= fScaledAlpha;
    xColour += xFadedColour * (1.0f - fScaledAlpha);
    xColour.m_fA = 1.0f;
    unsigned int uGroupColour = xColour.ToUIntARGB(false);
    Asura_AnimationController *pxController = m_pxFirstChildController;

    if (m_szName == NULL) {
        if (szFilename == NULL) {
            Asura_Vector_2 xRenderPos(uCol * Asura_Primitive_Render::GetDebugFontWidth(), uRow * Asura_Primitive_Render::GetDebugFontHeight());
            xRenderPos.y -= Asura_Animation_System::GetDebugInfoScreenOffset() * Asura_Viewport::GetHeight();
            if (Asura_Animation_System::GetPrintFullDebugInfo()) {
                Asura_Primitive_Render::DrawTextScreenAbs(xRenderPos, uGroupColour, "Group: Pri = %d, Flags = %08X, Delta = %s, Group = 0x%08x", m_uPriority, m_uControllerFlags, AreAllBonesUsingDeltas() ? "true" : "false", m_uControllerHash);
            } else {
                Asura_Primitive_Render::DrawTextScreenAbs(xRenderPos, uGroupColour, "Group: 0x%08x", m_uControllerHash);
            }
        } else {
            for (unsigned int uItr = 0; uItr < uCol; ++uItr) {
                __Asura_LogfileOutput(szFilename, " ");
            }
            __Asura_LogfileOutput(szFilename, "Group: Pri = %d, Flags = %08X, Delta = %s, Group = 0x%08x\n", m_uPriority, m_uControllerFlags, AreAllBonesUsingDeltas() ? "true" : "false", m_uControllerHash);
        }
    } else {
        if (szFilename == NULL) {
            Asura_Vector_2 xRenderPos(uCol * Asura_Primitive_Render::GetDebugFontWidth(), uRow * Asura_Primitive_Render::GetDebugFontHeight());
            xRenderPos.y -= Asura_Animation_System::GetDebugInfoScreenOffset() * Asura_Viewport::GetHeight();
            if (Asura_Animation_System::GetPrintFullDebugInfo()) {
                Asura_Primitive_Render::DrawTextScreenAbs(xRenderPos, uGroupColour, "Group: Pri = %d, Flags = %08X, Delta = %s, Group = 0x%08x \"%s\"", m_uPriority, m_uControllerFlags, AreAllBonesUsingDeltas() ? "true" : "false", m_uControllerHash, m_szName);
            } else {
                Asura_Primitive_Render::DrawTextScreenAbs(xRenderPos, uGroupColour, "Group: \"%s\"", m_szName);
            }
        } else {
            for (unsigned int uItr = 0; uItr < uCol; ++uItr) {
                __Asura_LogfileOutput(szFilename, " ");
            }
            __Asura_LogfileOutput(szFilename, "Group: Pri = %d, Flags = %08X, Delta = %s, Group = 0x%08x \"%s\"\n", m_uPriority, m_uControllerFlags, AreAllBonesUsingDeltas() ? "true" : "false", m_uControllerHash, m_szName);
        }
    }

    uCol += dbg_uGroupNumIndentationChars;
    uRow++;

    unsigned int uStartRow = uRow;
    unsigned int uRowOfLastChild = uStartRow;

    while (pxController != NULL) {
        float fAboveBlendFade = fAlpha;
        Asura_AnimationBlend *pxNextBlend = pxController->GetBlendToNextController();
        if (pxNextBlend != NULL) {
            if (!pxNextBlend->IsAdditiveBlend(this) && !(pxNextBlend->GetNextController()->GetControllerFlags() & 0x40000)) {
                fAboveBlendFade = 1.0f - pxNextBlend->GetWeight();
            }
        }
        fAboveBlendFade *= fOriginalFade;

        if (szFilename == NULL) {
            uRowOfLastChild = uRow;
            float fFontHeight = Asura_Primitive_Render::GetDebugFontHeight();
            float fFontWidth = Asura_Primitive_Render::GetDebugFontWidth();
            Asura_Vector_2 xLineStart((uCol - 1) * fFontWidth - fFontWidth * 0.5f, uRow * fFontHeight + fFontHeight * 0.5f);
            xLineStart.y -= Asura_Animation_System::GetDebugInfoScreenOffset() * Asura_Viewport::GetHeight();
            Asura_Vector_2 xLineEnd(uCol * fFontWidth - fFontWidth * 0.5f, uRow * fFontHeight + fFontHeight * 0.5f);
            xLineEnd.y -= Asura_Animation_System::GetDebugInfoScreenOffset() * Asura_Viewport::GetHeight();
            Asura_Primitive_Render::DrawLineScreen(xLineStart, xLineEnd, 0xFFFFFFFF);
        }

        pxController->PrintDebugInfo(uRow, uCol, fAboveBlendFade, this, szFilename);

        if (pxNextBlend != NULL) {
            fAlpha *= fOriginalFade;
            pxNextBlend->PrintDebugInfo(uRow, uCol, fAlpha, this, szFilename);
        }
        pxController = (pxNextBlend != NULL) ? pxNextBlend->GetNextController() : NULL;
    }

    fAlpha = fOriginalFade;
    if (szFilename == NULL) {
        float fFontHeight = Asura_Primitive_Render::GetDebugFontHeight();
        float fFontWidth = Asura_Primitive_Render::GetDebugFontWidth();
        Asura_Vector_2 xLineStart((uCol - 1) * fFontWidth - fFontWidth * 0.5f, uStartRow * fFontHeight);
        xLineStart.y -= Asura_Animation_System::GetDebugInfoScreenOffset() * Asura_Viewport::GetHeight();
        Asura_Vector_2 xLineEnd((uCol - 1) * fFontWidth - fFontWidth * 0.5f, (uRowOfLastChild + 1) * fFontHeight - fFontHeight * 0.5f);
        xLineEnd.y -= Asura_Animation_System::GetDebugInfoScreenOffset() * Asura_Viewport::GetHeight();
        Asura_Primitive_Render::DrawLineScreen(xLineStart, xLineEnd, 0xFFFFFFFF);
    }
    uCol -= dbg_uGroupNumIndentationChars;
}





















































// match: 0x00BB90C0
Asura_AnimationController *Asura_AnimationController_Group::Duplicate(Asura_Animation *pxDestAnimation) const
{
    Asura_AnimationController_Group *pxParentGroup = pxDestAnimation->GetControllerGroupFromHash(m_uParentControllerHash);
    Asura_AnimationBlend *pxBlend = (m_pxBlendToPreviousController != NULL) ? m_pxBlendToPreviousController->Duplicate() : NULL;
    Asura_AnimationController_Group *pxNewGroup = pxDestAnimation->CreateControllerGroup(m_uControllerHash, m_uControllerFlags, m_uPriority, pxBlend, pxParentGroup);
    pxNewGroup->CloneTweenStore(*this);
    pxNewGroup->m_szName = m_szName;
    pxNewGroup->m_uFrameNumberStamp = m_uFrameNumberStamp;

    Asura_AnimationController *pxController = m_pxFirstChildController;
    while (pxController != NULL) {
        pxController->Duplicate(pxDestAnimation);
        const Asura_AnimationBlend *pxNextBlend = pxController->GetBlendToNextController();
        pxController = (pxNextBlend != NULL) ? pxNextBlend->GetNextController() : NULL;
    }
    return pxNewGroup;
}











// match: 0x00BB92D0
int Asura_AnimationController_Group::GetFlagsForLastFrame() const
{
    int iFlags = 0;
    const Asura_AnimationController *pxController = m_pxFirstChildController;
    while (pxController != NULL) {
        iFlags |= pxController->GetFlagsForLastFrame();
        const Asura_AnimationBlend *pxNextBlend = pxController->GetBlendToNextController();
        pxController = (pxNextBlend != NULL) ? pxNextBlend->GetNextController() : NULL;
    }
    return iFlags;
}
