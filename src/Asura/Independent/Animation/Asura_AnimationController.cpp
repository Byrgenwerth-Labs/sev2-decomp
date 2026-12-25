#include "Animation/Asura_AnimationController.h"
#include "Animation/Asura_AnimationBlend.h"
#include "Animation/Asura_Animation_System.h"
#include "Animation/Asura_Hierarchy.h"
#include "Debugging/Asura_LogFile.h"
#include "Rendering/Asura_Primitive_Render.h"
#include "Rendering/Asura_Viewport.h"
#include "Animation/Asura_Hierarchy_Tween.h"
#include "Entity/Container/Asura_ContainerState.h"









































// match: 0x00BA7220
Asura_AnimationController::Asura_AnimationController(const unsigned int uControllerHash, const unsigned int uInitialFlags, const unsigned int uPriority)
    : m_szName(NULL)
    , m_pxAsuraAnimation(NULL)
    , m_uControllerHash(uControllerHash)
    , m_uParentControllerHash(0)
    , m_uControllerFlags(uInitialFlags)
    , m_uPriority(uPriority)
    , m_pxBlendToNextController(NULL)
    , m_pxBlendToPreviousController(NULL)
{

}









// match: 0x00BA73E0
Asura_AnimationController::~Asura_AnimationController()
{
    Asura_AnimationBlend *pxBlend = m_pxBlendToNextController;
    while (pxBlend != NULL) {
        Asura_AnimationController *pxController = pxBlend->DelinkNextController();
        delete pxBlend;
        pxBlend = NULL;

        if (pxController != NULL) {
            pxBlend = pxController->DelinkNextBlend();
            delete pxController;
        }
    }
}
















// match: 0x00BA7540
void Asura_AnimationController::ReplaceBlendToNextController(Asura_AnimationBlend *pxNewBlend)
{
    ASURA_ASSERT(pxNewBlend, "No replacement blend");
    if (pxNewBlend == NULL) {
        return;
    }

    if (m_pxBlendToNextController != NULL) {
        Asura_AnimationController *pxNextController = m_pxBlendToNextController->GetNextController();
        m_pxBlendToPreviousController->PreDestructionShutdown();

        m_pxBlendToNextController->SetNextController(NULL);
        m_pxBlendToNextController->SetPreviousController(NULL);

        delete m_pxBlendToNextController;

        pxNewBlend->SetNextController(pxNextController);
        pxNewBlend->SetPreviousController(this);
        SetBlendToNextController(pxNewBlend);
        pxNextController->SetBlendToPreviousController(pxNewBlend);
    } else {








        ASURA_ASSERT(!pxNewBlend->GetNextController() && !pxNewBlend->GetPreviousController(), "Expected replacement blend to be unconnected to any controllers");
        delete pxNewBlend;
    }
}







// match: 0x00BA79A0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Asura_AnimationController::ReplaceBlendToPreviousController(Asura_AnimationBlend *pxNewBlend)
{
    if (m_pxBlendToPreviousController != NULL) {
        Asura_AnimationController *pxPreviousController = m_pxBlendToPreviousController->GetPreviousController();
        m_pxBlendToPreviousController->PreDestructionShutdown();

        m_pxBlendToPreviousController->SetNextController(NULL);
        m_pxBlendToPreviousController->SetPreviousController(NULL);

        delete m_pxBlendToPreviousController;

        pxNewBlend->SetNextController(this);
        pxNewBlend->SetPreviousController(pxPreviousController);
        pxPreviousController->SetBlendToNextController(pxNewBlend);
        SetBlendToPreviousController(pxNewBlend);
    } else {










        ASURA_ASSERT(!pxNewBlend->GetNextController() && !pxNewBlend->GetPreviousController(), "Expected replacement blend to be unconnected to any controllers");
        delete pxNewBlend;
    }
}





















// match: 0x00BA7BD0
void Asura_AnimationController::PrintDebugInfo(unsigned int &uRow, unsigned int &uCol, float &fAlpha, const Asura_AnimationController_Group *pxParentGroup, const char *szFilename) const
{
    Asura_Primitive_Render::SetRenderParams(0.0f, 0xA9FE0D4F, false);

    if (m_szName == NULL) {
        if (szFilename == NULL) {
            Asura_Vector_2 xRenderPos(uCol * Asura_Primitive_Render::GetDebugFontWidth(), (uRow++) * Asura_Primitive_Render::GetDebugFontHeight());
            xRenderPos.y -= Asura_Animation_System::GetDebugInfoScreenOffset() * Asura_Viewport::GetHeight();
            if (Asura_Animation_System::GetPrintFullDebugInfo()) {
                Asura_Primitive_Render::DrawTextScreenAbs(xRenderPos, 0xFFFFFFFF, "Controller: Pri %d, Controller 0x%08x", m_uPriority, m_uControllerHash);
            } else {
                Asura_Primitive_Render::DrawTextScreenAbs(xRenderPos, 0xFFFFFFFF, "Controller: 0x%08x", m_uControllerHash);
            }
        } else {
            for (unsigned int uItr = 0; uItr < uCol; ++uItr) {
                ASURA_LOGFILE_OUTPUT(szFilename, " ");
            }
            ASURA_LOGFILE_OUTPUT(szFilename, "Controller: Pri %d, Controller 0x%08x\n", m_uPriority, m_uControllerHash);
        }
    } else {
        if (szFilename == NULL) {
            Asura_Vector_2 xRenderPos(uCol * Asura_Primitive_Render::GetDebugFontWidth(), (uRow++) * Asura_Primitive_Render::GetDebugFontHeight());
            xRenderPos.y -= Asura_Animation_System::GetDebugInfoScreenOffset() * Asura_Viewport::GetHeight();
            if (Asura_Animation_System::GetPrintFullDebugInfo()) {
                Asura_Primitive_Render::DrawTextScreenAbs(xRenderPos, 0xFFFFFFFF, "Controller: Pri %d, Controller 0x%08x \"%s\"", m_uPriority, m_uControllerHash, m_szName);
            } else {
                Asura_Primitive_Render::DrawTextScreenAbs(xRenderPos, 0xFFFFFFFF, "Controller: \"%s\"", m_szName);
            }
        } else {
            for (unsigned int uItr = 0; uItr < uCol; ++uItr) {
                ASURA_LOGFILE_OUTPUT(szFilename, " ");
            }
            ASURA_LOGFILE_OUTPUT(szFilename, "Controller: Pri %d, Controller 0x%08x \"%s\"\n", m_uPriority, m_uControllerHash, m_szName);
        }
    }
}






























// match: 0x00BA8000
Asura_AnimationBlend *Asura_AnimationController::DelinkNextBlend()
{
    Asura_AnimationBlend *pxBlend = m_pxBlendToNextController;
    m_pxBlendToNextController = NULL;
    return pxBlend;
}

// match: 0x00BA8050
void Asura_AnimationController::SetControllerFlags(unsigned int uFlags)
{
    m_uControllerFlags = uFlags;
}
