#include "GUIMenu/Asura_GUIMenu_Includes.h"
#include "GUIMenu/Asura_GUIMenu_Root.h"
#include "GUIMenu/Asura_GUIMenu_System.h"
#include "GUIMenu/Asura_GUIMenu_Menu_Page.h"
#include "GUIMenu/Asura_GUIMenu_Animator.h"
#include "GUIMenu/Asura_GUIMenu_Modifier.h"
#include "GUIMenu/Asura_GUIMenu_Message.h"
#include "GUIMenu/Asura_GUIMenu_Allocators.h"
#include "GUIMenu/Asura_GUIMenu_CommandManager.h"
#include "GUIMenu/Asura_GUIMenu_Element_Base.h"
#include "GUIMenu/Asura_GUIMenu_Element_Text.h"
#include "GUIMenu/Asura_GUIMenu_Element_StatusText.h"
#include "GUIMenu/Asura_GUIMenu_Element_Image.h"
#include "GUIMenu/Asura_GUIMenu_Element_Path.h"
#include "GUIMenu/Asura_GUIMenu_Element_Animation.h"
#include "GUIMenu/Asura_GUIMenu_Element_FMV.h"
#include "GUIMenu/Asura_GUIMenu_Element_Custom.h"
#include "GUIMenu/Asura_GUIMenu_Widget_Base.h"
#include "GUIMenu/Asura_GUIMenu_Widget_Group.h"
#include "GUIMenu/Asura_GUIMenu_Widget_Button.h"
#include "GUIMenu/Asura_GUIMenu_Widget_CheckBox.h"
#include "GUIMenu/Asura_GUIMenu_Widget_Slider.h"
#include "GUIMenu/Asura_GUIMenu_Widget_ProgressBar.h"
#include "GUIMenu/Asura_GUIMenu_Widget_ListBox.h"
#include "GUIMenu/Asura_GUIMenu_Widget_TextListBox.h"
#include "GUIMenu/Asura_GUIMenu_Widget_ListView.h"
#include "GUIMenu/Asura_GUIMenu_Widget_TextBox.h"
#include "GUIMenu/Asura_GUIMenu_Widget_AnimatingImage.h"
#include "GUIMenu/Asura_GUIMenu_Widget_Grid.h"
#include "GUIMenu/Asura_GUIMenu_Widget_DropDown.h"
#include "GUIMenu/Asura_GUIMenu_Widget_Numeric.h"
#include "GUIMenu/Asura_Profiling_GUIMenu.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_Maths.h"
#include "Core/Asura_String.h"
#include "Rendering/Asura_Colour.h"
#include "Debugging/Asura_DebugOverlay.h"
#include "Rendering/Asura_Render.h"
#include "Sound/Asura_Dialogue.h"
#include "Sound/Asura_Dialogue_System.h"
#include "Sound/Asura_Dynamic_Music_System.h"
// guess: ASURA_GUIMENU_MAX_DISPLAY_CONDITIONS: the bound the display-condition assert names
#define ASURA_GUIMENU_MAX_DISPLAY_CONDITIONS 2
























































































































































































































































// match: 0x00FA64B0
// Asura_GUIMenu_Root::ReadStyleFragsFromChunckStream
void Asura_GUIMenu_Root::ReadStyleFragsFromChunckStream(Asura_Chunk_Stream &xStream, unsigned int uChunkVersion)
{
    int iStyleFlagCount;
    int i;
    bool bFlag;
    xStream >> iStyleFlagCount;
    if (iStyleFlagCount == 0) {

        return;
    }

    i = 0;
    for (; i < iStyleFlagCount; i = i + 1) {
        bFlag = false;
        xStream >> bFlag;




    }
}















































































































































































// match: 0x00FA65B0
// Asura_GUIMenu_Root::Asura_GUIMenu_Root
Asura_GUIMenu_Root::Asura_GUIMenu_Root()
    : m_usType(0), m_usContainerPartsCount(0), m_usMaxContainerPartsCount(0), m_ucScalingFlags(0), m_ppxContainerParts(NULL), m_uHashName(0u), m_eTranslucencyMode(ASURA_TRANSLUCENCY_NORMAL), m_uFlags(0u), m_xScaledWorldBounds(0.0f, 0.0f, 0.0f, 0.0f), m_xUnscaledLocalBounds(0.0f, 0.0f, 0.0f, 0.0f), m_ppxModifiers(NULL), m_ppxAnimators(NULL), m_ucModifierCount(0), m_ucMaxModifierCount(0), m_ucAnimatorCount(0), m_ucMaxAnimatorCount(0), m_uHashID(0u), m_pxParent(NULL)
{
    m_fHideTimer = 0.0f;
    m_pxOwnerMenu = NULL;
    m_pxFunctions = NULL;
    m_uConditionsTriggered = 0u;
    m_fPageTurnScale = 1.0f;
    m_bPageTurning = false;
    m_xColour.FromUIntRGBA(0xFFFFFFFF);
    m_aePosMode[0] = POS_NORMAL;
    m_aePosMode[1] = POS_NORMAL;
    m_xPosOrigin.Zero();
    m_pxTriggers = NULL;








}


// match: 0x00FA69F0
// Asura_GUIMenu_Root::~Asura_GUIMenu_Root
Asura_GUIMenu_Root::~Asura_GUIMenu_Root()
{
    unsigned int i;

    m_xName.MakeNull();


    if (m_ppxContainerParts != NULL) {

        i = 0u;
        for (; i < m_usContainerPartsCount; i = i + 1) {
            delete m_ppxContainerParts[i];
        }
        delete[] m_ppxContainerParts;
        m_ppxContainerParts = NULL;
        m_usContainerPartsCount = 0;
        m_usMaxContainerPartsCount = 0;
    }
    if (m_ppxModifiers != NULL) {
        i = 0u;
        for (; i < m_ucModifierCount; i = i + 1) {
            delete m_ppxModifiers[i];
            m_ppxModifiers[i] = NULL;
        }
        delete[] m_ppxModifiers;
        m_ppxModifiers = NULL;
        m_ucMaxModifierCount = 0;
        m_ucModifierCount = 0;
    }
    if (m_ppxAnimators != NULL) {

        i = 0u;
        for (; i < m_ucAnimatorCount; i = i + 1) {
            delete m_ppxAnimators[i];
            m_ppxAnimators[i] = NULL;
        }
        delete[] m_ppxAnimators;
        m_ppxAnimators = NULL;
        m_ucMaxAnimatorCount = 0;
        m_ucAnimatorCount = 0;
    }
    delete m_pxTriggers;
    if (m_pxFunctions != NULL) {
        delete m_pxFunctions;
    }















}















// match: 0x00FA7010
// Asura_GUIMenu_Root::Copy
void Asura_GUIMenu_Root::Copy(const Asura_GUIMenu_Root *pxSource)
{
    ASURA_ASSERTF(GetType()==pxSource->GetType(), "Copy source (%u) should have the same type identifier as this (%u)", pxSource->GetType(), GetType());
    SetUnscaledLocalBounds(pxSource->GetUnscaledLocalBounds());
    m_xScaledWorldBounds = pxSource->GetScaledWorldBounds();
    pxSource->GetScaledWorldBounds();
    SetFlags(pxSource->GetFlags());
    SetColour(pxSource->GetColour());
    SetTranslucencyMode(pxSource->GetTranslucencyMode());
    m_xDisplayConditions.Copy(&pxSource->m_xDisplayConditions);
    CopyModifiers(*pxSource);
    CopyAnimators(*pxSource);
    m_aePosMode[0] = pxSource->m_aePosMode[0];
    m_aePosMode[1] = pxSource->m_aePosMode[1];
    m_xPosOrigin.x = pxSource->m_xPosOrigin.x;
    m_xPosOrigin.y = pxSource->m_xPosOrigin.y;
    SetScalingFlags(pxSource->GetScalingFlags());
    if (m_pxTriggers != NULL) {
        m_pxTriggers->Reset();
    }
    if (pxSource->m_pxTriggers != NULL) {
        if (m_pxTriggers == NULL) {
            m_pxTriggers = new Asura_GUIMenu_Trigger_Collection;
        }
        m_pxTriggers->Copy(pxSource->m_pxTriggers);
    }

    if (pxSource->m_pxFunctions != NULL) {

        if (m_pxFunctions == NULL) {

            AllocateFunctions();
        }

        m_pxFunctions->m_uPopulationIndex = pxSource->m_pxFunctions->m_uPopulationIndex;
        m_pxFunctions->m_uVisibilityIndex = pxSource->m_pxFunctions->m_uVisibilityIndex;

        m_pxFunctions->m_xPopulationFunction.Copy(&pxSource->m_pxFunctions->m_xPopulationFunction);
        m_pxFunctions->m_xVisibilityFunction.Copy(&pxSource->m_pxFunctions->m_xVisibilityFunction);
    }
    m_fPageTurnScale = pxSource->m_fPageTurnScale;
    m_bPageTurning = pxSource->m_bPageTurning;
} // pdbx: the closing brace's line entry is line 653












// pdbx: overlap: the first line entry of Asura_GUIMenu_Root::CopySpecial is line 656, but line 654 is the first free one
// match: 0x00FA74C0
// Asura_GUIMenu_Root::CopySpecial
void Asura_GUIMenu_Root::CopySpecial(const Asura_GUIMenu_Root *pxSource, Asura_GUIMenu_Root::Copy_Special eCopyType)
{
    unsigned int i;
    if (eCopyType == COPY_ANIMATORS) {
        if (m_ppxAnimators != NULL) {

            i = 0u;
            for (; i < m_ucAnimatorCount; i = i + 1) {
                delete m_ppxAnimators[i];
                m_ppxAnimators[i] = NULL;
            }
            m_ucAnimatorCount = 0;
        }
        CopyAnimators(*pxSource);
        return;
    }
    if (eCopyType == COPY_MODIFIERS) {
        if (m_ppxModifiers != NULL) {
            i = 0u;
            for (; i < m_ucModifierCount; i = i + 1) {
                delete m_ppxModifiers[i];
                m_ppxModifiers[i] = NULL;
            }
            m_ucModifierCount = 0;
        }
        CopyModifiers(*pxSource);
        return;
    }
    if (eCopyType == COPY_DISP_CONDS) {
        m_xDisplayConditions.Copy(&pxSource->m_xDisplayConditions);
        return;
    }
    if (eCopyType == COPY_POSITIONS) {
        SetUnscaledLocalBounds(pxSource->GetUnscaledLocalBounds());
        m_xScaledWorldBounds = pxSource->GetScaledWorldBounds();
        pxSource->GetScaledWorldBounds();
        ChangeFlag(2u, pxSource->GetFlag(2u));
        ChangeFlag(1u, pxSource->GetFlag(1u));
        ChangeFlag(4u, pxSource->GetFlag(4u));
        ChangeFlag(8u, pxSource->GetFlag(8u));
        ChangeFlag(16u, pxSource->GetFlag(16u));
        ChangeFlag(32u, pxSource->GetFlag(32u));
        ChangeFlag(1024u, pxSource->GetFlag(1024u));
        ChangeFlag(64u, pxSource->GetFlag(64u));
        ChangeFlag(128u, pxSource->GetFlag(128u));

        m_aePosMode[0] = pxSource->m_aePosMode[0];
        m_aePosMode[1] = pxSource->m_aePosMode[1];
        m_xPosOrigin.x = pxSource->m_xPosOrigin.x;
        m_xPosOrigin.y = pxSource->m_xPosOrigin.y;
        SetScalingFlags(pxSource->GetScalingFlags());
        return;
    }
    if (eCopyType == COPY_MAIN) {

        SetColour(pxSource->GetColour());
        SetTranslucencyMode(pxSource->GetTranslucencyMode());
        return;
    }
    if (eCopyType == COPY_TRIGGERS) {

        if (m_pxTriggers != NULL) {


            m_pxTriggers->Reset();
        }

        if (pxSource->m_pxTriggers != NULL) {



            if (m_pxTriggers == NULL) {

                m_pxTriggers = new Asura_GUIMenu_Trigger_Collection;
            }

            m_pxTriggers->Copy(pxSource->m_pxTriggers);

        }
    }
} // pdbx: the closing brace's line entry is line 741







// match: 0x00FA79F0
// Asura_GUIMenu_Root::GetDisplayConditionCountIncludingChildren
unsigned int Asura_GUIMenu_Root::GetDisplayConditionCountIncludingChildren()
{
    unsigned int uCount;
    unsigned int i;
    uCount = GetDisplayConditionCount();
    i = 0u;
    for (; i < m_usContainerPartsCount; i = i + 1) {
        uCount = m_ppxContainerParts[i]->GetDisplayConditionCountIncludingChildren() + uCount;
    }
    return uCount;
}

// match: 0x00FA7AD0
// Asura_GUIMenu_Root::ApplyDisplayConditionSettings
void Asura_GUIMenu_Root::ApplyDisplayConditionSettings()
{
    unsigned int i;
    bool bShouldBeHiddenByConditionVar;
    bShouldBeHiddenByConditionVar = m_xDisplayConditions.IsConditionMet() == 0;
    if (bShouldBeHiddenByConditionVar != IsHiddenByConditionVar()) {

        SetHiddenByConditionVar(bShouldBeHiddenByConditionVar);
        SetRenderingDisabledFlag(bShouldBeHiddenByConditionVar, false);
    }

    if (!bShouldBeHiddenByConditionVar && m_ppxContainerParts != NULL) {



        i = 0u;
        for (; i < m_usContainerPartsCount; i = i + 1) {
            m_ppxContainerParts[i]->ApplyDisplayConditionSettings();


        }
    }
} // pdbx: the closing brace's line entry is line 780
// match: 0x00FA7BE0
// Asura_GUIMenu_Root::SetRenderingDisabledFlag
void Asura_GUIMenu_Root::SetRenderingDisabledFlag(bool bDisableRendering, bool bNoAnims)
{
    if (bNoAnims) {

        ChangeFlag(256u, bDisableRendering);

        return;
    }
    if (!IsRenderingDisabled()) {
        if (m_fHideTimer > 0.0f && !bDisableRendering) {
            m_fHideTimer = 0.0f;


            ProcessTriggerEvent(Asura_GUIMenu_Trigger::EXIT_HIDE, true);
            ChangeFlag(256u, false);
            return;
        }
        if (!IsRenderingDisabled() && bDisableRendering && 0.0f >= m_fHideTimer) {


            m_fHideTimer = GetTriggerAnimationDuration(Asura_GUIMenu_Trigger::ENTER_HIDE);
            ProcessTriggerEvent(Asura_GUIMenu_Trigger::ENTER_HIDE, true);

            if (0.0f >= m_fHideTimer) {


                ChangeFlag(256u, true);


            }
        }
    }
} // pdbx: the closing brace's line entry is line 814
// pdbx: overlap: the first line entry of Asura_GUIMenu_Root::InitialiseHideAnimations is line 819, but line 816 is the first free one
// match: 0x00FA7D90
// Asura_GUIMenu_Root::InitialiseHideAnimations
void Asura_GUIMenu_Root::InitialiseHideAnimations()
{
    unsigned int i;
    bool bShouldBeHiddenByConditionVar;
    unsigned int u;
    const Asura_GUIMenu_Trigger_Collection *pxTriggers;
    const Asura_GUIMenu_Trigger *pxTrigger;
    bShouldBeHiddenByConditionVar = m_xDisplayConditions.IsConditionMet() == 0;
    if (bShouldBeHiddenByConditionVar != IsHiddenByConditionVar()) {
        SetHiddenByConditionVar(bShouldBeHiddenByConditionVar);
        SetRenderingDisabledFlag(bShouldBeHiddenByConditionVar, false);
    }
    if (IsHiddenByConditionVar()) {
        m_fHideTimer = 0.0f;
        ChangeFlag(256u, true);
        u = 0u;
        for (; u < m_ucAnimatorCount; u = u + 1) {
            if (!m_ppxAnimators[u]->IsLooping()) {

                if (m_ppxAnimators[u]->GetSequence()) {

                    pxTriggers = m_ppxAnimators[u]->GetSequence()->GetTriggerCollection();

                    pxTrigger = pxTriggers->GetConstTrigger(Asura_GUIMenu_Trigger::ENTER_HIDE);

                    if (pxTrigger != NULL) {

                        if (pxTrigger->IsActionSet(Asura_GUIMenu_Trigger::PLAY_ANIMATION_FORWARD)) {

                            m_ppxAnimators[u]->ProcessTriggerEvent(Asura_GUIMenu_Trigger::ENTER_HIDE);
                            m_ppxAnimators[u]->Finish();
                        } else {
                            if (pxTrigger->IsActionSet(Asura_GUIMenu_Trigger::PLAY_ANIMATION_BACKWARD)) {

                                m_ppxAnimators[u]->ProcessTriggerEvent(Asura_GUIMenu_Trigger::ENTER_HIDE);
                                m_ppxAnimators[u]->Start();
                            }
                        }
                    }
                }
            }
        }
    }

    if (m_ppxContainerParts != NULL) {

        i = 0u;
        for (; i < m_usContainerPartsCount; i = i + 1) {
            m_ppxContainerParts[i]->InitialiseHideAnimations();

        }
    }
} // pdbx: the closing brace's line entry is line 871
// pdbx: overlap: the first line entry of Asura_GUIMenu_Root::VisibilityCallback is line 874, but line 872 is the first free one
// match: 0x00FA8050
// Asura_GUIMenu_Root::VisibilityCallback
void Asura_GUIMenu_Root::VisibilityCallback(const wchar_t *wszOutput)
{
    static unsigned char ucIgnore;
    if (wszOutput != NULL && *wszOutput == 49) {
        Asura_GUIMenu_Root::s_bVisibileFromCallback = true;
        return;
    }
    if (wszOutput != NULL && *wszOutput == 48) {
        Asura_GUIMenu_Root::s_bVisibileFromCallback = false;
        return;
    }
    AsuraAssert_CheckForInitialise();
    if (ucIgnore != g_ucAssertIgnoreCounter && (1 & 1) != 0) {
        if (Asura_AssertFired("c:\\sourcecode\\asura_root\\asura\\independent\\guimenu\\asura_guimenu_root.cpp", 874 + 11, "0", "unhandled data from visibility command", &ucIgnore)) {
        }
    }
} // pdbx: the closing brace's line entry is line 887
// pdbx: overlap: the first line entry of Asura_GUIMenu_Root::IsParentPageTransitioningOut is line 890, but line 892 is the first free one
// match: 0x00FA8130
// Asura_GUIMenu_Root::IsParentPageTransitioningOut
bool Asura_GUIMenu_Root::IsParentPageTransitioningOut() const
{
    Asura_GUIMenu_Menu_Page *pxPage;
    unsigned int uPageState;
    pxPage = FindOwnerMenu();
    if (pxPage != NULL) {
        uPageState = pxPage->GetState();
        if (uPageState != 0x100000) {
            if (uPageState == 0x40000) {
                return true;
            }
        }
    }
    return false;
} // pdbx: the closing brace's line entry is line 906
// pdbx: overlap: the first line entry of Asura_GUIMenu_Root::UpdateHiddenByConditionVar is line 909, but line 910 is the first free one
// match: 0x00FA81C0
// Asura_GUIMenu_Root::UpdateHiddenByConditionVar
bool Asura_GUIMenu_Root::UpdateHiddenByConditionVar(bool bSetRenderingDisabledFlag)
{
    bool bShouldBeHiddenByConditionVar;
    char acBuffer[12];
    const char *szCommand;
    if (IsParentPageTransitioningOut()) {
        return false;
    }
    bShouldBeHiddenByConditionVar = m_xDisplayConditions.IsConditionMet() == 0;
    if (m_pxFunctions != NULL) {
        if (!m_pxFunctions->m_xVisibilityFunction.IsBlank()) {



            if (m_pxFunctions->m_xVisibilityFunction.m_xConsoleCmdArgs.IsBlank()) {

                Asura_PrintfToBfr(acBuffer, "%u", 12, true, m_pxFunctions->m_uVisibilityIndex);
                szCommand = acBuffer;

            } else {

                szCommand = m_pxFunctions->m_xVisibilityFunction.m_xConsoleCmdArgs.GetString();
            }

            Asura_GUIMenu_Root::s_bVisibileFromCallback = false;



            Asura_GUIMenu_Root::s_pxPopulationObject = this;

            if (m_pxFunctions->m_xVisibilityFunction.Execute(szCommand, Asura_GUIMenu_Root::VisibilityCallback)) {

                bShouldBeHiddenByConditionVar |= !Asura_GUIMenu_Root::s_bVisibileFromCallback;

            } else {

                Asura_GUIMenu_Root::s_bVisibileFromCallback = false;
            }
        }
    }

    if (bShouldBeHiddenByConditionVar != IsHiddenByConditionVar()) {

        SetHiddenByConditionVar(bShouldBeHiddenByConditionVar);
        if (bSetRenderingDisabledFlag) {

            SetRenderingDisabledFlag(bShouldBeHiddenByConditionVar, false);
        }
        return true;
    }

    return false;
}

// match: 0x00FA8400
// Asura_GUIMenu_Root::Update
void Asura_GUIMenu_Root::Update(float fElapsedTime)
{
    UpdateHiddenByConditionVar(true);
    if ((IsHiddenByConditionVar() == true && !IsRenderingDisabled()) || m_fHideTimer > 0.0f) {
        m_fHideTimer -= fElapsedTime;
        if (0.0f >= m_fHideTimer) {
            m_fHideTimer = 0.0f;
            ChangeFlag(256, true);
        }
    }
    if (m_pxFunctions != NULL && !m_pxFunctions->m_xPopulationFunction.IsBlank()) {
        Asura_GUIMenu_Root::s_pxPopulationObject = this;
        void (__cdecl *pfnPopulationCallback)(const wchar_t *) = GetStaticPopulationCallback();
        if (pfnPopulationCallback != NULL && !IsParentPageTransitioningOut()) {
            char acBuffer[12];
            const char *szCommand;
            if (m_pxFunctions->m_xPopulationFunction.m_xConsoleCmdArgs.IsBlank()) {
                Asura_PrintfToBfr(acBuffer, "%u", 12, true, m_pxFunctions->m_uPopulationIndex);
                szCommand = acBuffer;
            } else {
                szCommand = m_pxFunctions->m_xPopulationFunction.m_xConsoleCmdArgs.GetString();
            }
            m_pxFunctions->m_bPopulationResult = m_pxFunctions->m_xPopulationFunction.Execute(szCommand, pfnPopulationCallback);
            if (!m_pxFunctions->m_bPopulationResult) {
                pfnPopulationCallback(NULL);
            }
        }
    }
    for (unsigned int u = 0; u < m_ucAnimatorCount; u++) {
        m_ppxAnimators[u]->UpdateStartCondition();
        m_ppxAnimators[u]->UpdateConditionTriggers();
    }
    if (m_pxTriggers != NULL) {
        unsigned int uConditionsThisFrame = m_pxTriggers->EvaluateConditionalTriggers();
        if (uConditionsThisFrame != m_uConditionsTriggered) {
            unsigned int uNewlyTriggered;
            if ((uNewlyTriggered = ~m_uConditionsTriggered & uConditionsThisFrame) != 0) {
                unsigned int uBit = 1;
                for (unsigned int i = Asura_GUIMenu_Trigger::CONDITION_VAR_1; i <= Asura_GUIMenu_Trigger::CONDITION_VAR_4; i++, uBit <<= 1) {
                    if (uNewlyTriggered & uBit) {
                        ProcessTriggerEvent(static_cast<Asura_GUIMenu_Trigger::Event_Type>(i), false);
                    }
                }
            }
            m_uConditionsTriggered = uConditionsThisFrame;
        }
    }
    if (!IsHiddenByConditionVar() && m_ppxContainerParts != NULL) {
        for (unsigned int u = 0; u < m_usContainerPartsCount; u++) {
            m_ppxContainerParts[u]->Update(fElapsedTime);
        }




































































    }
}
// pdbx: overlap: the first line entry of Asura_GUIMenu_Root::GetUnscaledLocalPos is line 1094, but line 1092 is the first free one
// match: 0x00FA8830
// Asura_GUIMenu_Root::GetUnscaledLocalPos
Asura_Vector_2 Asura_GUIMenu_Root::GetUnscaledLocalPos() const
{
    return m_xUnscaledLocalBounds.GetTopLeft();
} // pdbx: the closing brace's line entry is line 1096
// pdbx: overlap: the first line entry of Asura_GUIMenu_Root::SetUnscaledLocalPos is line 1101, but line 1099 is the first free one
// match: 0x00FA8890
// Asura_GUIMenu_Root::SetUnscaledLocalPos
void Asura_GUIMenu_Root::SetUnscaledLocalPos(const Asura_Vector_2 &xPos)
{
    m_xUnscaledLocalBounds.Displace(xPos - m_xUnscaledLocalBounds.GetTopLeft());
} // pdbx: the closing brace's line entry is line 1103
// pdbx: overlap: the first line entry of Asura_GUIMenu_Root::GetScaledWorldPos is line 1108, but line 1106 is the first free one
// match: 0x00FA8910
// Asura_GUIMenu_Root::GetScaledWorldPos
Asura_Vector_2 Asura_GUIMenu_Root::GetScaledWorldPos() const
{
    return m_xScaledWorldBounds.GetTopLeft();
} // pdbx: the closing brace's line entry is line 1110
// pdbx: overlap: the first line entry of Asura_GUIMenu_Root::FindSelectableWidgetAtPos is line 1115, but line 1113 is the first free one
// match: 0x00FA8970
// Asura_GUIMenu_Root::FindSelectableWidgetAtPos
Asura_GUIMenu_Widget_Base *Asura_GUIMenu_Root::FindSelectableWidgetAtPos(const Asura_Vector_2 &xPos)
{
    int i;
    Asura_GUIMenu_Widget_Base *pxWidget;
    i = m_usContainerPartsCount - 1;
    for (; i >= 0; i = i - 1) {
        pxWidget = m_ppxContainerParts[i]->FindSelectableWidgetAtPos(xPos);
        if (pxWidget != NULL) {




            return pxWidget;
        }

    }
    return NULL;
}
// pdbx: overlap: the first line entry of Asura_GUIMenu_Root::PageTurnElementExistsAtPos is line 1137, but line 1134 is the first free one
// match: 0x00FA8A30
// Asura_GUIMenu_Root::PageTurnElementExistsAtPos
bool Asura_GUIMenu_Root::PageTurnElementExistsAtPos(const Asura_Vector_2 &xPos)
{
    int i;
    if (m_bPageTurning) {
        if (ContainsPos(xPos)) {
            return true;
        }
    }
    i = m_usContainerPartsCount - 1;
    for (; i >= 0; i = i - 1) {
        if (m_ppxContainerParts[i] != NULL) {
            if (m_ppxContainerParts[i]->PageTurnElementExistsAtPos(xPos)) {
                return true;
            }
        }
    }
    return false;
} // pdbx: the closing brace's line entry is line 1150
// pdbx: overlap: the first line entry of Asura_GUIMenu_Root::ContainsPos is line 1155, but line 1155 is the first free one
// match: 0x00FA8B20
// Asura_GUIMenu_Root::ContainsPos
bool Asura_GUIMenu_Root::ContainsPos(const Asura_Vector_2 &xPos) const
{
    return m_xScaledWorldBounds.Contains(xPos);
} // pdbx: the closing brace's line entry is line 1157
// pdbx: overlap: the first line entry of Asura_GUIMenu_Root::GetCropRectForChildren is line 1160, but line 1162 is the first free one
// match: 0x00FA8B80
// Asura_GUIMenu_Root::GetCropRectForChildren
bool Asura_GUIMenu_Root::GetCropRectForChildren(Asura_Bounding_Rectangle &xBounds) const
{
    if (m_pxParent != NULL) {
        return m_pxParent->GetCropRectForChildren(xBounds);
    }
    return false;
} // pdbx: the closing brace's line entry is line 1166
// pdbx: overlap: the first line entry of Asura_GUIMenu_Root::GetColour is line 1175, but line 1172 is the first free one
// match: 0x00FA8C10
// Asura_GUIMenu_Root::GetColour
const Asura_RGBA &Asura_GUIMenu_Root::GetColour() const
{
    return m_xColour;
} // pdbx: the closing brace's line entry is line 1177



// match: 0x00FA8C50
// Asura_GUIMenu_Root::SetColour
void Asura_GUIMenu_Root::SetColour(float fRed, float fGreen, float fBlue, float fAlpha)
{
    m_xColour.m_fR = fRed;
    m_xColour.m_fG = fGreen;
    m_xColour.m_fB = fBlue;
    m_xColour.m_fA = fAlpha;
}

// match: 0x00FA8CD0
// Asura_GUIMenu_Root::SetColour
void Asura_GUIMenu_Root::SetColour(const Asura_RGBA &xColour)
{
    SetColour(xColour.m_fR, xColour.m_fG, xColour.m_fB, xColour.m_fA);
}

// match: 0x00FA8D60
// Asura_GUIMenu_Root::SetColour
void Asura_GUIMenu_Root::SetColour(const Asura_RGBA *pxColour)
{
    static unsigned char ucIgnore;
    ASURA_ASSERT(pxColour != NULL, "Asura_GUIMenu_Root::SetColour - Asura_RGBA* pxColour == NULL");
    SetColour(pxColour->m_fR, pxColour->m_fG, pxColour->m_fB, pxColour->m_fA);
} // pdbx: the closing brace's line entry is line 1204
// match: 0x00FA8E40
// Asura_GUIMenu_Root::SetColour
void Asura_GUIMenu_Root::SetColour(unsigned int uRGBAColourValue)
{
    SetColourFromRGBA(uRGBAColourValue);
}

// match: 0x00FA8EA0
// Asura_GUIMenu_Root::SetColourFromRGBA
void Asura_GUIMenu_Root::SetColourFromRGBA(unsigned int uRGBAColourValue)
{
    m_xColour.FromUIntRGBA(uRGBAColourValue);
}

// match: 0x00FA8F00
// Asura_GUIMenu_Root::SetColourFromARGB
void Asura_GUIMenu_Root::SetColourFromARGB(unsigned int uARGBColourValue)
{
    m_xColour.FromUIntARGB(uARGBColourValue);
}



// match: 0x00FA8F60
// Asura_GUIMenu_Root::ChangeFlag
void Asura_GUIMenu_Root::ChangeFlag(unsigned int uNewFlag, bool bTF)
{
    // pdbx: partial lift (4 of 15 instructions unrecognised)
    if (bTF) {
        m_uFlags = m_uFlags | uNewFlag;

        return;
    }
    // unrec +0x003C: or eax, 0xffffffff
    // unrec +0x003F: sub eax, dword ptr [ebp + 8]
    // unrec +0x0045: and eax, dword ptr [ecx + 0x44]
    // unrec +0x004B: mov dword ptr [edx + 0x44], eax
} // pdbx: the closing brace's line entry is line 1241
// pdbx: overlap: the first line entry of Asura_GUIMenu_Root::GetFlag is line 1246, but line 1243 is the first free one
// match: 0x00FA8FD0
// Asura_GUIMenu_Root::GetFlag
bool Asura_GUIMenu_Root::GetFlag(unsigned int uFlag) const
{
    return (m_uFlags & uFlag) != 0;
} // pdbx: the closing brace's line entry is line 1248
// pdbx: overlap: the first line entry of Asura_GUIMenu_Root::GetFlags is line 1253, but line 1250 is the first free one
// match: 0x00FA9020
// Asura_GUIMenu_Root::GetFlags
unsigned int Asura_GUIMenu_Root::GetFlags() const
{
    return m_uFlags;
} // pdbx: the closing brace's line entry is line 1255
// pdbx: overlap: the first line entry of Asura_GUIMenu_Root::ToggleFlag is line 1260, but line 1257 is the first free one
// match: 0x00FA9060
// Asura_GUIMenu_Root::ToggleFlag
void Asura_GUIMenu_Root::ToggleFlag(unsigned int uFlag)
{
    m_uFlags = m_uFlags ^ uFlag;
} // pdbx: the closing brace's line entry is line 1262
// pdbx: overlap: the first line entry of Asura_GUIMenu_Root::FindOwnerMenu is line 1267, but line 1264 is the first free one
// match: 0x00FA90B0
// Asura_GUIMenu_Root::FindOwnerMenu
Asura_GUIMenu_Menu_Page *Asura_GUIMenu_Root::FindOwnerMenu() const
{
    Asura_GUIMenu_Root *pxOwnerMenu;
    if (m_pxOwnerMenu == NULL) {
        pxOwnerMenu = NULL;
        pxOwnerMenu = GetParentObject();

        if (pxOwnerMenu != NULL) {

            while (pxOwnerMenu->GetParentObject()) {

                pxOwnerMenu = pxOwnerMenu->GetParentObject();
            }
        }

        if (pxOwnerMenu != NULL) {
            if (pxOwnerMenu->GetType() == 1) {



                m_pxOwnerMenu = static_cast<Asura_GUIMenu_Menu_Page *>(pxOwnerMenu);
            }
        }
    }

    return m_pxOwnerMenu;
}

// match: 0x00FA9180
// Asura_GUIMenu_Root::SetName
void Asura_GUIMenu_Root::SetName(const Asura_String &xName)
{
    SetName(xName.GetString());
}
// pdbx: overlap: the first line entry of Asura_GUIMenu_Root::SetName is line 1304, but line 1301 is the first free one
// match: 0x00FA91F0
// Asura_GUIMenu_Root::SetName
void Asura_GUIMenu_Root::SetName(const char *szName)
{
    ASURA_ASSERT(szName && *szName, "Asura_GUIMenu_Widget_Base::SetName - szName is blank/null");
    m_xName = szName;

    m_uHashName = Asura_GetHashID(szName);
}



// match: 0x00FA92D0
// Asura_GUIMenu_Root::ForceGenerateAllSubIDs
void Asura_GUIMenu_Root::ForceGenerateAllSubIDs()
{
    unsigned int i;

    GenerateHashID();

    i = 0u;
    for (; i < m_usContainerPartsCount; i = i + 1) {
        m_ppxContainerParts[i]->ForceGenerateAllSubIDs();
    }
}


// match: 0x00FA9380
// Asura_GUIMenu_Root::GenerateHashID
void Asura_GUIMenu_Root::GenerateHashID()
{

    SetID(Asura_GetHashID(GenerateFullyQualifiedName().GetString()));

























}



// match: 0x00FA9410
// Asura_GUIMenu_Root::GenerateFullyQualifiedName
const Asura_String Asura_GUIMenu_Root::GenerateFullyQualifiedName() const
{
    Asura_GUIMenu_Root *pxParent;
    pxParent = GetParentObjectForIDGeneration();
    Asura_String xActual("");
    Asura_String xTemp;
    while (pxParent != NULL) {

        xTemp = xActual;

        xActual = pxParent->GetNameAsChar();
        xActual += "/";

        xActual += xTemp;

        pxParent = pxParent->GetParentObjectForIDGeneration();
    }

    xActual += m_xName;

    return xActual;
}

































// match: 0x00FA9590
// Asura_GUIMenu_Root::SetID
void Asura_GUIMenu_Root::SetID(unsigned int uHashID)
{
    if (m_pxParent != NULL && uHashID != m_uHashID) {

        m_pxParent->ChildIDChanged(m_uHashID, uHashID);
    }

    m_uHashID = uHashID;
}

// match: 0x00FA9650
// Asura_GUIMenu_Root::TextInputEnded
void Asura_GUIMenu_Root::TextInputEnded(bool Cancelled)
{
    static unsigned char ucIgnore;
    AsuraAssert_CheckForInitialise();
    if (ucIgnore != g_ucAssertIgnoreCounter && (1 & 1) != 0) {
        if (Asura_AssertFired("c:\\sourcecode\\asura_root\\asura\\independent\\guimenu\\asura_guimenu_root.cpp", 1437 + 1, "false", "should be handled by derived class", &ucIgnore)) {
        }
    }
} // pdbx: the closing brace's line entry is line 1439
// pdbx: overlap: the first line entry of Asura_GUIMenu_Root::FindContainerObject is line 1444, but line 1444 is the first free one
// match: 0x00FA9700
// Asura_GUIMenu_Root::FindContainerObject
Asura_GUIMenu_Root *Asura_GUIMenu_Root::FindContainerObject(const unsigned int uHashID) const
{
    Asura_GUIMenu_Root *pxObject;
    unsigned int u;
    Asura_GUIMenu_Root *pxTemp;
    pxObject = NULL;
    u = 0u;
    for (; u < m_usContainerPartsCount; u = u + 1) {
        if (m_ppxContainerParts[u] != NULL) {
            if (m_ppxContainerParts[u]->GetID() == uHashID) {
                pxObject = m_ppxContainerParts[u];
                break;
            }
            pxTemp = m_ppxContainerParts[u]->FindContainerObject(uHashID);
            if (pxTemp != NULL) {
                pxObject = pxTemp;
                break;
            }
        }
    }
    return pxObject;
} // pdbx: the closing brace's line entry is line 1467
// pdbx: overlap: the first line entry of Asura_GUIMenu_Root::AddToThisContainer is line 1472, but line 1469 is the first free one
// match: 0x00FA97F0
// Asura_GUIMenu_Root::AddToThisContainer
bool Asura_GUIMenu_Root::AddToThisContainer(Asura_GUIMenu_Root *pxObject)
{
    bool bRet;
    bRet = false;
    ASURA_ASSERT(pxObject != NULL, "Asura_GUIMenu_Root::AddToThisContainer - Asura_GUIMenu_Root* pxObject == NULL");
    CheckAndExpandContainerIfNecessary();


    if (m_usContainerPartsCount < m_usMaxContainerPartsCount) {

        m_ppxContainerParts[m_usContainerPartsCount] = pxObject;
        m_usContainerPartsCount = static_cast<unsigned short>(m_usContainerPartsCount + 1);
        pxObject->SetParentObject(this);
        bRet = true;
    }

    return bRet;
}

// match: 0x00FA9900
// Asura_GUIMenu_Root::GetContainerItem
Asura_GUIMenu_Root *Asura_GUIMenu_Root::GetContainerItem(unsigned int uIndex) const
{
    Asura_GUIMenu_Root *pxItem;
    pxItem = NULL;
    if (uIndex < m_usContainerPartsCount) {
        pxItem = m_ppxContainerParts[uIndex];
    }

    return pxItem;
}

// match: 0x00FA9970
// Asura_GUIMenu_Root::MoveItemToIndex
bool Asura_GUIMenu_Root::MoveItemToIndex(Asura_GUIMenu_Root *pxObject, unsigned int uIndex)
{





    int uCurrentIndex = -1;

    for (unsigned int u = 0; u < m_usContainerPartsCount; u++) {

        if (m_ppxContainerParts[u] != NULL) {

            if (m_ppxContainerParts[u] == pxObject) {

                uCurrentIndex = u;
            }
        }
    }


    if (uCurrentIndex == -1) {
        return false;
    }
    if (uCurrentIndex == static_cast<int>(uIndex)) {
        return true;
    }
    int iDirection = 1;

    if (uCurrentIndex > static_cast<int>(uIndex)) {


        iDirection = -1;
    }

    int uFirstIndex = uCurrentIndex + iDirection;
    int uLastIndex = uIndex + iDirection;

    for (int i = uFirstIndex; i != uLastIndex; i += iDirection) {

        int iMoveTo = i - iDirection;

        m_ppxContainerParts[iMoveTo] = m_ppxContainerParts[i];
    }

    m_ppxContainerParts[uIndex] = pxObject;

    return true;
}

// match: 0x00FA9AC0
// Asura_GUIMenu_Root::RemoveFromThisContainer
bool Asura_GUIMenu_Root::RemoveFromThisContainer(Asura_GUIMenu_Root *pxObject)
{
    // pdbx: partial lift (1 of 43 instructions unrecognised)
    bool bCopy;
    unsigned int i;
    bCopy = false;
    i = 0u;
    for (; i < m_usContainerPartsCount; i = i + 1) {
        if (m_ppxContainerParts[i] == pxObject) {

            m_ppxContainerParts[i] = NULL;
            bCopy = true;
            continue;
        }

        if (bCopy) {

            // unrec +0x008A: mov dword ptr [eax + edx*4 - 4], ecx
        }
    }

    if (bCopy) {
        m_usContainerPartsCount = static_cast<unsigned short>(m_usContainerPartsCount - 1);
    }
    return bCopy;
}







// match: 0x00FA9BB0
// Asura_GUIMenu_Root::IsContainerFull
bool Asura_GUIMenu_Root::IsContainerFull()
{

    CheckAndExpandContainerIfNecessary();

    return false;
}

// match: 0x00FA9C10
// Asura_GUIMenu_Root::CheckAndExpandContainerIfNecessary
void Asura_GUIMenu_Root::CheckAndExpandContainerIfNecessary()
{
    if (m_usContainerPartsCount >= m_usMaxContainerPartsCount) {

        ExpandContainerArraySpace();
    }
}

// match: 0x00FA9C80
// Asura_GUIMenu_Root::IsContainerEmpty
bool Asura_GUIMenu_Root::IsContainerEmpty()
{
    return m_usContainerPartsCount == 0;
}
































// match: 0x00FA9CD0
// Asura_GUIMenu_Root::FindContainerItemByLocalNameHash
Asura_GUIMenu_Root *Asura_GUIMenu_Root::FindContainerItemByLocalNameHash(unsigned int uHashLocalName, bool bRecurseChildren) const
{
    Asura_GUIMenu_Root *pxFoundItem;
    unsigned int u;
    Asura_GUIMenu_Root *pxItem;
    pxFoundItem = NULL;
    u = 0u;
    for (; u < GetContainerCount(); u = u + 1) {
        pxItem = GetContainerItem(u);
        if (pxItem->m_uHashName == uHashLocalName) {
            pxFoundItem = pxItem;
            break;
        }
        if (bRecurseChildren) {

            pxFoundItem = pxItem->FindContainerItemByLocalNameHash(uHashLocalName, true);
            if (pxFoundItem != NULL) {

                break;
            }
        }
    }

    return pxFoundItem;
}

// match: 0x00FA9DB0
// Asura_GUIMenu_Root::SetUnscaledLocalBounds
void Asura_GUIMenu_Root::SetUnscaledLocalBounds(const Asura_Bounding_Rectangle &xBounds)
{
    m_xUnscaledLocalBounds = xBounds;















}

// match: 0x00FA9E10
// Asura_GUIMenu_Root::Translate
void Asura_GUIMenu_Root::Translate(const Asura_Vector_2 &xOffset)
{
    static const float fEpsilon = 0.01f;


    if (Asura_Maths::Abs(xOffset.x) > fEpsilon || Asura_Maths::Abs(xOffset.y) > fEpsilon) {


        m_xScaledWorldBounds.Displace(xOffset);


        const unsigned int uChildMax = GetResizeChildCount();

        Asura_GUIMenu_Root *pxChild = NULL;

        for (unsigned int u = 0; u < uChildMax; u++) {

            pxChild = GetResizeChild(u);


            ASURA_ASSERTF(pxChild, "GUI Menu Resize(): '%s' contains NULL child object", GenerateFullyQualifiedName().GetString());

            if (pxChild) {

                pxChild->Translate(xOffset);
            }
        }
    }
}
// pdbx: overlap: the first line entry of Asura_GUIMenu_Root::SetScaledWorldBounds is line 1735, but line 1749 is the first free one
// match: 0x00FAA0D0
// Asura_GUIMenu_Root::SetScaledWorldBounds
void Asura_GUIMenu_Root::SetScaledWorldBounds(const Asura_Bounding_Rectangle &xBounds)
{
    Asura_Bounding_Rectangle xScaledBounds;
    if (Asura_GUIMenu_System::HasVirtualResolution()) {
        xScaledBounds.MinX = xBounds.MinX;
        xScaledBounds.MinY = xBounds.MinY;
        xScaledBounds.MaxX = xBounds.MaxX;
        xScaledBounds.MaxY = xBounds.MaxY;
        xScaledBounds.MinX = xScaledBounds.MinX / Asura_GUIMenu_System::GetVirtualScreenScale().x;
        Asura_GUIMenu_System::GetVirtualScreenScale();
        xScaledBounds.MaxX = xScaledBounds.MaxX / Asura_GUIMenu_System::GetVirtualScreenScale().x;
        Asura_GUIMenu_System::GetVirtualScreenScale();
        xScaledBounds.MinY = xScaledBounds.MinY / Asura_GUIMenu_System::GetVirtualScreenScale().y;
        Asura_GUIMenu_System::GetVirtualScreenScale();
        xScaledBounds.MaxY = xScaledBounds.MaxY / Asura_GUIMenu_System::GetVirtualScreenScale().y;
        Asura_GUIMenu_System::GetVirtualScreenScale();
        Resize(xScaledBounds);
        return;
    }
    Resize(xBounds);
} // pdbx: the closing brace's line entry is line 1749
// pdbx: overlap: the first line entry of Asura_GUIMenu_Root::Resize is line 1752, but line 1773 is the first free one
// match: 0x00FAA230
// Asura_GUIMenu_Root::Resize
void Asura_GUIMenu_Root::Resize(const Asura_Bounding_Rectangle &xBounds)
{

    m_xScaledWorldBounds = xBounds;
    if (Asura_GUIMenu_System::HasVirtualResolution()) {

        m_xScaledWorldBounds.MinX *= Asura_GUIMenu_System::GetVirtualScreenScale().x;
        m_xScaledWorldBounds.MaxX *= Asura_GUIMenu_System::GetVirtualScreenScale().x;
        m_xScaledWorldBounds.MinY *= Asura_GUIMenu_System::GetVirtualScreenScale().y;
        m_xScaledWorldBounds.MaxY *= Asura_GUIMenu_System::GetVirtualScreenScale().y;
    }
    bool bHasVirtualSize = false;
    const Asura_GUIMenu_Menu_Page *pxParentMenu = NULL;
    if (GetType() == ASURA_GUIMENU_TYPEID_MENUPAGE) {

        pxParentMenu = static_cast<const Asura_GUIMenu_Menu_Page *>(this);
    } else {


        pxParentMenu = FindOwnerMenu();
    }

    Asura_Vector_2 xPageTurnOffset(0.0f, 0.0f);

    Asura_Vector_2 xVirtualScale(1.0f, 1.0f);
    if (pxParentMenu) {

        if (pxParentMenu->HasVirtualSize()) {

            bHasVirtualSize = true;





            xVirtualScale.x = pxParentMenu->GetVirtualSize().x / pxParentMenu->GetUnscaledLocalBounds().GetWidth();
            xVirtualScale.y = pxParentMenu->GetVirtualSize().y / pxParentMenu->GetUnscaledLocalBounds().GetHeight();
        }


        if (ShouldApplyPageTurnOffset() && pxParentMenu != this) {

            xPageTurnOffset.x = pxParentMenu->GetPageTurnOffset() * m_fPageTurnScale;

            if (Asura_GUIMenu_System::HasVirtualResolution()) {

                const float fRecip = 1.0f / Asura_GUIMenu_System::GetVirtualScreenScale().x;
                xPageTurnOffset.x *= fRecip;
            }
            m_xScaledWorldBounds.Displace(xPageTurnOffset);
        }
    }


    Asura_Vector_2 xParentScale(1.0f, 1.0f);

    if (m_xUnscaledLocalBounds.GetWidth() > 0.0f) {

        xParentScale.x = xBounds.GetWidth() / (m_xUnscaledLocalBounds.GetWidth() * xVirtualScale.x);
    }

    if (m_xUnscaledLocalBounds.GetHeight() > 0.0f) {

        xParentScale.y = xBounds.GetHeight() / (m_xUnscaledLocalBounds.GetHeight() * xVirtualScale.y);
    }



    const unsigned int uChildMax = GetResizeChildCount();

    for (unsigned int u = 0; u < uChildMax; u++) {

        Asura_GUIMenu_Root *pxChild = GetResizeChild(u);


        ASURA_ASSERTF(pxChild, "GUI Menu Resize(): '%s' contains NULL child object", GenerateFullyQualifiedName().GetString());


        if (pxChild) {

            Asura_Bounding_Rectangle xChildQuad = pxChild->GetUnscaledLocalBounds();
            if (bHasVirtualSize) {

                xChildQuad.MinX *= xVirtualScale.x;
                xChildQuad.MaxX *= xVirtualScale.x;
                xChildQuad.MinY *= xVirtualScale.y;
                xChildQuad.MaxY *= xVirtualScale.y;
            }
            Asura_Vector_2 xAnchor = xChildQuad.GetTopLeft();
            xAnchor.x += xChildQuad.GetWidth() * pxChild->GetPosOrigin().x;
            xAnchor.y += xChildQuad.GetHeight() * pxChild->GetPosOrigin().y;
            xChildQuad.Displace(Asura_Maths::ZeroVector2 - xAnchor);

            for (unsigned int uAxis = 0; uAxis < 2; uAxis++) {

                switch (pxChild->GetPosMode(uAxis)) {
                default:


                    ASURA_ASSERT(0, "unhandled guimenu pos mode");



                case POS_NORMAL:
                    break;


                case POS_CENTRE:
                    xAnchor[uAxis] += (xBounds.GetDimension()[uAxis] - m_xUnscaledLocalBounds.GetDimension()[uAxis] * xVirtualScale[uAxis]) * 0.5f;
                    break;


                case POS_FAR:
                    xAnchor[uAxis] += xBounds.GetDimension()[uAxis] - m_xUnscaledLocalBounds.GetDimension()[uAxis] * xVirtualScale[uAxis];
                    break;


                case POS_RELATIVE:
                    xAnchor[uAxis] *= xParentScale[uAxis];
                    break;


                case POS_RELATIVE_ALTAXIS:
                    xAnchor[uAxis] *= xParentScale[1 - uAxis];
                    break;
                }

            }


            Asura_Vector_2 xChildDimensionScale = pxChild->GetRelativeDimensionScale(xParentScale);

            xChildQuad.MinX *= xChildDimensionScale.x;
            xChildQuad.MaxX *= xChildDimensionScale.x;
            xChildQuad.MinY *= xChildDimensionScale.y;
            xChildQuad.MaxY *= xChildDimensionScale.y;

            xChildQuad.Displace(xAnchor);
            Asura_Vector_2 xChildPosOffset = GetChildPosOffset();
            if (Asura_GUIMenu_System::HasVirtualResolution()) {

                xChildPosOffset.x /= Asura_GUIMenu_System::GetVirtualScreenScale().x;
                xChildPosOffset.y /= Asura_GUIMenu_System::GetVirtualScreenScale().y;
            }
            xChildQuad.Displace(xBounds.GetTopLeft() + xChildPosOffset);

            xChildQuad.Displace(xPageTurnOffset);

            pxChild->Resize(xChildQuad);
        }
    }

}
// pdbx: overlap: the first line entry of Asura_GUIMenu_Root::IsChildObjectBeingScaled is line 1910, but line 1914 is the first free one
// match: 0x00FAAED0
// Asura_GUIMenu_Root::IsChildObjectBeingScaled
bool Asura_GUIMenu_Root::IsChildObjectBeingScaled()
{
    Asura_GUIMenu_Element_Base *pxChildElement;
    Asura_GUIMenu_Root *pxChildRoot;
    unsigned int u;
    bool bRetValue;
    bRetValue = false;
    pxChildRoot = NULL;
    pxChildElement = NULL;
    u = 0u;
    for (; u < m_usContainerPartsCount; u = u + 1) {
        pxChildRoot = m_ppxContainerParts[u];
        bRetValue = m_ppxContainerParts[u]->IsChildObjectBeingScaled();
        if (!bRetValue) {
            if (pxChildRoot->GetType() >= 1000) {
                if (pxChildRoot->GetType() <= 1999) {
                    pxChildElement = static_cast<Asura_GUIMenu_Element_Base *>(pxChildRoot);
                    if (pxChildElement->GetScalingFlags()) {
                        bRetValue = true;
                        break;
                    }
                }
            }
        } else {
            break;
        }
    }
    return bRetValue;
} // pdbx: the closing brace's line entry is line 1944


// pdbx: overlap: the first line entry of Asura_GUIMenu_Root::RenderDebugBounds is line 1949, but line 1946 is the first free one
// match: 0x00FAAFF0
// Asura_GUIMenu_Root::RenderDebugBounds
void Asura_GUIMenu_Root::RenderDebugBounds()
{
    unsigned int u;
    Asura_Render::Render2DLine(m_xScaledWorldBounds.MinX, m_xScaledWorldBounds.MinY, m_xScaledWorldBounds.MaxX, m_xScaledWorldBounds.MinY, 0xFFFFFFFF);
    Asura_Render::Render2DLine(m_xScaledWorldBounds.MaxX, m_xScaledWorldBounds.MinY, m_xScaledWorldBounds.MaxX, m_xScaledWorldBounds.MaxY, 0xFFFFFFFF);
    Asura_Render::Render2DLine(m_xScaledWorldBounds.MinX, m_xScaledWorldBounds.MaxY, m_xScaledWorldBounds.MaxX, m_xScaledWorldBounds.MaxY, 0xFFFFFFFF);
    Asura_Render::Render2DLine(m_xScaledWorldBounds.MinX, m_xScaledWorldBounds.MinY, m_xScaledWorldBounds.MinX, m_xScaledWorldBounds.MaxY, 0xFFFFFFFF);
    u = 0u;
    for (; u < m_usContainerPartsCount; u = u + 1) {
        m_ppxContainerParts[u]->RenderDebugBounds();
    }
}
// pdbx: overlap: the first line entry of Asura_GUIMenu_Root::RenderDebugBounds is line 1964, but line 1961 is the first free one
// match: 0x00FAB170
// Asura_GUIMenu_Root::RenderDebugBounds
void Asura_GUIMenu_Root::RenderDebugBounds(unsigned int uColor)
{
    Asura_Render::Render2DLine(m_xScaledWorldBounds.MinX, m_xScaledWorldBounds.MinY, m_xScaledWorldBounds.MaxX, m_xScaledWorldBounds.MinY, uColor);
    Asura_Render::Render2DLine(m_xScaledWorldBounds.MaxX, m_xScaledWorldBounds.MinY, m_xScaledWorldBounds.MaxX, m_xScaledWorldBounds.MaxY, uColor);
    Asura_Render::Render2DLine(m_xScaledWorldBounds.MinX, m_xScaledWorldBounds.MaxY, m_xScaledWorldBounds.MaxX, m_xScaledWorldBounds.MaxY, uColor);
    Asura_Render::Render2DLine(m_xScaledWorldBounds.MinX, m_xScaledWorldBounds.MinY, m_xScaledWorldBounds.MinX, m_xScaledWorldBounds.MaxY, uColor);
} // pdbx: the closing brace's line entry is line 1969






































































































































































































































































































































































































































































































































































// match: 0x00FAB2C0
// Asura_GUIMenu_Root::ReadFromChunkStream
void Asura_GUIMenu_Root::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_GUIMenu_Root *pxParentObject, unsigned int uChunkVersion)
{
    // pdbx: partial lift (9 of 735 instructions unrecognised)
    unsigned int uLocalChunkVersion;
    int iDisplayConditionThreshold;
    unsigned int uDisplayCondition;
    char acName[256];
    unsigned int uTransMode;
    float fTemp;
    unsigned int uInternalDisplayConditionCount;
    unsigned int u;
    unsigned int uHashInheritanceID;
    unsigned int uInheritanceFlags;
    unsigned int uStyleChildEditableDataFlags;
    unsigned int uToolsFlags;
    unsigned int uStyleUseLocalFlags;
    unsigned int uStyleHashID;
    unsigned char ucModifierCount;
    unsigned int uTempCount;
    unsigned char ucAnimatorCount;
    char acComment[1024];
    unsigned int uNumComments;
    unsigned int uAnchor_Right;
    unsigned int uAnchor_Top;
    unsigned int uAnchor_Bottom;
    unsigned int uAnchor_Left;
    unsigned int uTemp;
    unsigned int uScalingFlags;
    bool bHasTriggers;
    bool bHasFunctions;
    uLocalChunkVersion = ReadVersionNumber(xStream);
    if (CheckVersionNumber(uLocalChunkVersion, ASURA_GUIMENU_CHUNK_TYPE_ROOT, xStream.GetFileHandle())) {
        SetParentObject(pxParentObject);
        xStream.ReadString(acName, 256);
        SetName(acName);
        xStream >> m_xColour;
        xStream >> m_xColour.m_fG;
        xStream >> m_xColour.m_fB;
        xStream >> m_xColour.m_fA;
        if (uLocalChunkVersion >= 20u) {
            xStream >> m_xUnscaledLocalBounds;
            xStream >> m_xUnscaledLocalBounds.MaxX;
            xStream >> m_xUnscaledLocalBounds.MinY;
            xStream >> m_xUnscaledLocalBounds.MaxY;
        } else {
            Asura_Vector_2 xLocalPos;
            xStream >> xLocalPos;
            // unrec +0x0150: call 0xaf3131
            xStream >> fTemp;
            m_xUnscaledLocalBounds.Displace(xLocalPos);
        }
        xStream >> m_uHashID;
        xStream >> m_uFlags;
        if (uLocalChunkVersion <= 6u && uLocalChunkVersion != 6u) {
            m_uFlags = m_uFlags | 1024;
        }
        iDisplayConditionThreshold = 0;
        uDisplayCondition = 0u;
        if (uLocalChunkVersion == 0u) {
            xStream >> iDisplayConditionThreshold;
            xStream >> uDisplayCondition;
        } else {
            if (uLocalChunkVersion <= 22u) {

                uInternalDisplayConditionCount = 0u;
                xStream >> uInternalDisplayConditionCount;

                ASURA_ASSERT(uInternalDisplayConditionCount <= ASURA_GUIMENU_MAX_DISPLAY_CONDITIONS, "Asura_GUIMenu_Root::ReadFromChunkStream - Display condition count is bigger than the storage array.");

                u = 0u;
                for (; u < uInternalDisplayConditionCount; u = u + 1) {
                    xStream >> iDisplayConditionThreshold;
                    xStream >> uDisplayCondition;
                }
            }
        }


        uTransMode = 0u;

        xStream >> uTransMode;
        m_eTranslucencyMode = static_cast<ASURA_TRANSLUCENCY_MODE>(uTransMode);




        if (m_eTranslucencyMode == ASURA_TRANSLUCENCY_ADD) {

            m_eTranslucencyMode = ASURA_TRANSLUCENCY_GLOWING;
        }




        if (uLocalChunkVersion >= 2u && uLocalChunkVersion < 9u) {



            xStream >> uHashInheritanceID;
            xStream >> uInheritanceFlags;
        }




        if (uLocalChunkVersion <= 21u) {

            if (uLocalChunkVersion >= 3u) {



                xStream >> uStyleChildEditableDataFlags;
                xStream >> uToolsFlags;
            }















            if (uLocalChunkVersion >= 4u) {



                xStream >> uStyleHashID;
                xStream >> uStyleUseLocalFlags;
            }
        }












        if (uLocalChunkVersion >= 22u) {








            xStream >> uToolsFlags;
            xStream >> uStyleHashID;

            ReadStyleFragsFromChunckStream(xStream, uLocalChunkVersion);
        }






        if (uLocalChunkVersion >= 5u) {

            if (uLocalChunkVersion >= 10u) {

                m_xDisplayConditions.ReadFromChunkStream(xStream);

            } else {



                m_xDisplayConditions.m_uNumConditionVars = 1u;
                m_xDisplayConditions.m_pxConditionVars = new Asura_GUIMenu_ConditionVar[1];




                m_xDisplayConditions.m_pxConditionVars->ReadFromChunkStream(xStream);
                if (m_xDisplayConditions.m_pxConditionVars->IsVarBlank()) {
                    if (m_xDisplayConditions.m_pxConditionVars->IsCmdBlank()) {
                        delete[] m_xDisplayConditions.m_pxConditionVars;


                        m_xDisplayConditions.m_pxConditionVars = NULL;
                        m_xDisplayConditions.m_uNumConditionVars = 0u;
                    }
                }
            }
        }
        if (uLocalChunkVersion >= 6u) {
            if (uLocalChunkVersion <= 17u) {
                xStream >> uTempCount;
                ucModifierCount = static_cast<unsigned char>(uTempCount);
            } else {
                xStream >> ucModifierCount;
            }

            if (ucModifierCount > 0) {



                AllocateModifierArraySpace(ucModifierCount);

                u = 0;
                for (; u < ucModifierCount; u = static_cast<unsigned char>(u + 1)) {
                    m_ppxModifiers[u] = new Asura_GUIMenu_Modifier;
                    m_ppxModifiers[u]->ReadFromChunkStream(xStream);
                }

                m_ucModifierCount = ucModifierCount;
            }
        }

        if (uLocalChunkVersion >= 8u) {


            if (uLocalChunkVersion <= 17u) {


                xStream >> uTempCount;
                ucAnimatorCount = static_cast<unsigned char>(uTempCount);

            } else {

                xStream >> ucAnimatorCount;
            }

            if (ucAnimatorCount > 0) {



                AllocateAnimatorArraySpace(ucAnimatorCount);

                u = 0;
                for (; u < ucAnimatorCount; u = static_cast<unsigned char>(u + 1)) {
                    m_ppxAnimators[u] = new Asura_GUIMenu_Animator;
                    m_ppxAnimators[u]->ReadFromChunkStream(xStream);
                }

                m_ucAnimatorCount = ucAnimatorCount;
            }


































            if (uLocalChunkVersion == 12u) {

                xStream.ReadString(acComment, 1024);
                xStream.ReadString(acName, 256);
            }








            if (uLocalChunkVersion >= 13u) {



                xStream >> uNumComments;

                u = 0u;
                for (; u < uNumComments; u = u + 1) {





                    Asura_GUIMenu_ToolComment xTemp;
                    xTemp.ReadFromChunkStream(xStream);

                }
            }

            if (uLocalChunkVersion == 14u) {



                uAnchor_Left = 1u;
                uAnchor_Right = 2u;
                uAnchor_Top = 4u;
                uAnchor_Bottom = 8u;



                xStream >> uTemp;
                xStream >> uTemp;

                // unrec +0x07CB: je 0xfabae5

                // unrec +0x07D6: je 0xfabaa4

                m_aePosMode[0] = POS_CENTRE;
                // unrec +0x07E2: jmp 0xfabab9
                // unrec +0x07ED: je 0xfabab9

                m_aePosMode[0] = POS_FAR;


                // unrec +0x0802: je 0xfabad0

                m_aePosMode[1] = POS_CENTRE;
                // unrec +0x080E: jmp 0xfabae5
                // unrec +0x0819: je 0xfabae5

                m_aePosMode[1] = POS_FAR;
            }



            if (uLocalChunkVersion >= 15u) {


                xStream >> uTemp;
                m_aePosMode[0] = static_cast<Asura_GUIMenu_Anchoring_Flag>(uTemp);
                xStream >> uTemp;
                m_aePosMode[1] = static_cast<Asura_GUIMenu_Anchoring_Flag>(uTemp);
                xStream >> m_xPosOrigin;

            } else {

                if (GetFlag(16384u)) {

                    m_aePosMode[0] = POS_RELATIVE;
                    m_aePosMode[1] = POS_RELATIVE;
                }
            }
        }
    }

    if (pxParentObject != NULL) {

        pxParentObject->AddToThisContainer(this);
    }

    if (uLocalChunkVersion < 15u) {

        ChangeFlag(16384u, false);
    }





































    if (uLocalChunkVersion >= 16u) {

        if (uLocalChunkVersion <= 22u) {

            uScalingFlags = 0u;
            xStream >> uScalingFlags;

            m_ucScalingFlags = static_cast<unsigned char>(uScalingFlags);

        } else {

            xStream >> m_ucScalingFlags;
        }

        if (uLocalChunkVersion < 20u) {






            if (uLocalChunkVersion <= 16u) {
                // unrec +0x0933: je 0xfabc65
            }
            if (GetScalingFlag(ASURA_GUIMENU_ELEMENT_FLAG_SCALE_DIMENSION_X_TO_PARENTX)) {
                m_aePosMode[0] = POS_RELATIVE;
            } else {
                if (GetScalingFlag(ASURA_GUIMENU_ELEMENT_FLAG_SCALE_DIMENSION_X_TO_PARENTY)) {

                    m_aePosMode[0] = POS_RELATIVE_ALTAXIS;
                }
            }
            if (GetScalingFlag(ASURA_GUIMENU_ELEMENT_FLAG_SCALE_DIMENSION_Y_TO_PARENTY)) {

                m_aePosMode[1] = POS_RELATIVE;
            } else {
                if (GetScalingFlag(ASURA_GUIMENU_ELEMENT_FLAG_SCALE_DIMENSION_Y_TO_PARENTX)) {

                    m_aePosMode[1] = POS_RELATIVE_ALTAXIS;
                }
            }







            SetScalingFlags(GetScalingFlags() & 0xFFFFFF0F);
        }
    }

    if (uLocalChunkVersion >= 19u) {




        xStream.Skip(4u);
    }


    if (uLocalChunkVersion >= 21u) {


        bHasTriggers = false;
        xStream >> bHasTriggers;

        if (bHasTriggers) {

            if (m_pxTriggers == NULL) {

                m_pxTriggers = new Asura_GUIMenu_Trigger_Collection;
            }
            if (m_pxTriggers != NULL) {

                m_pxTriggers->ReadFromChunkStream(xStream);
            }
        }
    }

    if (uLocalChunkVersion >= 24u) {

        bHasFunctions = false;

        xStream >> bHasFunctions;

        if (bHasFunctions) {

            AllocateFunctions();

            m_pxFunctions->m_xPopulationFunction.ReadFromChunkStream(xStream);
            m_pxFunctions->m_xVisibilityFunction.ReadFromChunkStream(xStream);

            xStream >> m_pxFunctions->m_uPopulationIndex;
            xStream >> m_pxFunctions->m_uVisibilityIndex;
        }
    }

    if (uLocalChunkVersion >= 27u) {

        xStream >> m_fPageTurnScale;
        xStream >> m_bPageTurning;



























    }
}

// match: 0x00FAC500
// Asura_GUIMenu_Root::ReadVersionNumber
unsigned int Asura_GUIMenu_Root::ReadVersionNumber(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;

    xStream >> uVersion;

    return uVersion;
}

// match: 0x00FAC5A0
// Asura_GUIMenu_Root::ReadLocalChunkHeader
unsigned int Asura_GUIMenu_Root::ReadLocalChunkHeader(Asura_Chunk_Stream &xStream, unsigned int &uType)
{
    unsigned int uChunkVersion;

    xStream >> uChunkVersion;
    xStream >> uType;

    if (!CheckVersionNumber(uChunkVersion, static_cast<Asura_GUIMenu_Object_Type>(uType), xStream.GetFileHandle())) {


        uChunkVersion = 0xFFFFFFFF;
        uType = 0u;
    }

    return uChunkVersion;
}

// match: 0x00FAC6A0
// Asura_GUIMenu_Root::CheckVersionNumber
bool Asura_GUIMenu_Root::CheckVersionNumber(const unsigned int uChunkVersion, Asura_GUIMenu_Root::Asura_GUIMenu_Object_Type eType, const int iFileHandle)
{
    // pdbx: partial lift (1 of 43 instructions unrecognised)
    bool bRet;
    unsigned int uCurrentVersion;
    bRet = true;
    uCurrentVersion = GetChunkVersionNumber(eType);
    if (uChunkVersion > uCurrentVersion) {
        bRet = false;
    }
    if (!bRet) {













        ASURA_ASSERTF(false, "Unrecognised GUI Menu ROOT chunk version '%u'", uChunkVersion);









    }
    return bRet;
} // pdbx: the closing brace's line entry is line 3137
// pdbx: overlap: the first line entry of Asura_GUIMenu_Root::ReadAllChildObjects is line 3142, but line 3140 is the first free one
// match: 0x00FAC7A0
// Asura_GUIMenu_Root::ReadAllChildObjects
bool Asura_GUIMenu_Root::ReadAllChildObjects(Asura_Chunk_Stream &xStream, Asura_GUIMenu_Root *pxParent)
{
    unsigned int u;
    unsigned int uContainerCount;
    xStream >> uContainerCount;
    AllocateContainerArraySpace(static_cast<unsigned short>(uContainerCount));
    u = 0u;
    for (; u < uContainerCount; u = u + 1) {
        ReadChildObject(xStream, pxParent);
    }
    return true;
}


// match: 0x00FAC890
// Asura_GUIMenu_Root::ReadChildObject
bool Asura_GUIMenu_Root::ReadChildObject(Asura_Chunk_Stream &xStream, Asura_GUIMenu_Root *pxParent)
{
    unsigned int uType = 0;
    unsigned int uChunkVersion;
    Asura_String xMenuName;
    Asura_RGBA xColour;
    Asura_Vector_3 xPos;
    Asura_GUIMenu_Root *pxObject = NULL;

    uChunkVersion = ReadLocalChunkHeader(xStream, uType);

    switch (uType) {

    case ASURA_GUIMENU_TYPEID_MENUPAGE:
        pxObject = Asura_GUIMenu_CreateMenuPage();
        break;

    case ASURA_GUIMENU_TYPEID_ELEMENT_IMAGE:
        pxObject = Asura_GUIMenu_CreateImageElement();
        break;

    case ASURA_GUIMENU_TYPEID_ELEMENT_TEXT:
        pxObject = Asura_GUIMenu_CreateTextElement();
        break;

    case ASURA_GUIMENU_TYPEID_ELEMENT_PATH:
        pxObject = Asura_GUIMenu_CreatePathElement();
        break;

    case ASURA_GUIMENU_TYPEID_ELEMENT_ANIMATION:
        pxObject = Asura_GUIMenu_CreateAnimationElement();
        break;

    case ASURA_GUIMENU_TYPEID_ELEMENT_STATUSTEXT:
        pxObject = Asura_GUIMenu_CreateStatusTextElement();
        break;

    case ASURA_GUIMENU_TYPEID_ELEMENT_FMV:
        pxObject = Asura_GUIMenu_CreateFMV();
        break;

    case ASURA_GUIMENU_TYPEID_ELEMENT_CUSTOM:
        pxObject = Asura_GUIMenu_CreateCustom();
        break;

    case ASURA_GUIMENU_TYPEID_WIDGET_BUTTON:
        pxObject = Asura_GUIMenu_CreateButtonWidget();
        break;

    case ASURA_GUIMENU_TYPEID_WIDGET_CHECKBOX:
        pxObject = Asura_GUIMenu_CreateCheckBoxWidget();
        break;

    case ASURA_GUIMENU_TYPEID_WIDGET_SLIDER:
        pxObject = Asura_GUIMenu_CreateSliderWidget();
        break;

    case ASURA_GUIMENU_TYPEID_WIDGET_TEXTBOX:
        pxObject = Asura_GUIMenu_CreateTextBoxWidget();
        break;

    case ASURA_GUIMENU_TYPEID_WIDGET_TEXTLISTBOX:
        pxObject = Asura_GUIMenu_CreateTextListBoxWidget();
        break;

    case ASURA_GUIMENU_TYPEID_WIDGET_GROUP:
        pxObject = Asura_GUIMenu_CreateGroupWidget();
        break;

    case ASURA_GUIMENU_TYPEID_WIDGET_ANIMATINGIMAGE:
        pxObject = Asura_GUIMenu_CreateAnimImageWidget();
        break;

    case ASURA_GUIMENU_TYPEID_WIDGET_PROGRESSBAR:
        pxObject = Asura_GUIMenu_CreateProgressBarWidget();
        break;

    case ASURA_GUIMENU_TYPEID_WIDGET_NUMERIC:
        pxObject = Asura_GUIMenu_CreateNumericWidget();
        break;

    case ASURA_GUIMENU_TYPEID_WIDGET_LISTBOX:
        pxObject = Asura_GUIMenu_CreateListBoxWidget();
        break;

    case ASURA_GUIMENU_TYPEID_WIDGET_LISTBOXENTRY:
        ASURA_ASSERT(false, "LISTBOX ENTRIES SHOULD NOT BE PART OF A CONTAINER GROUP!");
        pxObject = new Asura_GUIMenu_Widget_ListBoxEntry;
        break;

    case ASURA_GUIMENU_TYPEID_WIDGET_LISTVIEW:
        pxObject = Asura_GUIMenu_CreateListViewWidget();
        break;

    case ASURA_GUIMENU_TYPEID_WIDGET_DROPDOWN:
        pxObject = Asura_GUIMenu_CreateDropDownWidget();
        break;

    case ASURA_GUIMENU_TYPEID_WIDGET_GRID:
        pxObject = Asura_GUIMenu_CreateGridWidget();
        break;

    case ASURA_GUIMENU_TYPEID_WIDGET_CAROUSEL: {

        pxObject = Asura_GUIMenu_CreateListBoxWidget();
        Asura_GUIMenu_Widget_ListBox *pxList = static_cast<Asura_GUIMenu_Widget_ListBox *>(pxObject);
        pxList->SetCarousel(true);
        break;
    }

    default:
        ASURA_ASSERT(0, "Asura_Chunk_GUIMenu::ReadChunkData - Unknown GUIMenu object type");
    }


    if (pxObject != NULL) {

        pxObject->ReadFromChunkStream(xStream, pxParent, uChunkVersion);
    }
    return true;
}






































































































































































































































































































































































































































































































































// match: 0x00FACE20
// Asura_GUIMenu_Root::GetChunkVersionNumber
unsigned int Asura_GUIMenu_Root::GetChunkVersionNumber(Asura_GUIMenu_Root::Asura_GUIMenu_Object_Type eType) const
{
    // pdbx: partial lift (24 of 81 instructions unrecognised)
    unsigned int uCurrentVersion;
    uCurrentVersion = 0xFFFFFFFF;
    if (eType <= ASURA_GUIMENU_TYPEID_WIDGET_BUTTON) {
        if (eType != ASURA_GUIMENU_TYPEID_WIDGET_BUTTON) {
            if (eType <= ASURA_GUIMENU_TYPEID_ELEMENT_IMAGE) {
                if (eType != ASURA_GUIMENU_TYPEID_ELEMENT_IMAGE) {
                    if (eType != ASURA_GUIMENU_TYPEID_MENUPAGE) {
                        // unrec +0x0078: jmp 0xfad00e
                        if (eType - 1002 <= 5) {
                            // unrec +0x00A2: jmp dword ptr [edx*4 + 0xfad01c]
                            if (eType - 1002 <= ASURA_GUIMENU_CHUNK_TYPE_ROOT) {
                                if (eType - 1002 != ASURA_GUIMENU_CHUNK_TYPE_ROOT) {
                                    if (eType - 1002 - 2002 <= 12) {
                                        // unrec +0x00E9: jmp dword ptr [ecx*4 + 0xfad034]
                                        if (eType - 1002 - 2002 != ASURA_GUIMENU_CHUNK_TYPE_ELEMENT_BASE) {
                                            if (eType - 1002 - 2002 != ASURA_GUIMENU_CHUNK_TYPE_WIDGET_BASE) {
                                                // unrec +0x0110: jmp 0xfad00e
                                                uCurrentVersion = 15u;
                                                // unrec +0x011C: jmp 0xfad00e
                                                uCurrentVersion = 5u;
                                                // unrec +0x0128: jmp 0xfad00e
                                                uCurrentVersion = 12u;
                                                // unrec +0x0134: jmp 0xfad00e
                                                uCurrentVersion = 1u;
                                                // unrec +0x0140: jmp 0xfad00e
                                                uCurrentVersion = 5u;
                                                // unrec +0x014C: jmp 0xfad00e
                                                uCurrentVersion = 5u;
                                                // unrec +0x0158: jmp 0xfad00e
                                                uCurrentVersion = 1u;
                                                // unrec +0x0164: jmp 0xfad00e

                                                uCurrentVersion = 0u;
                                                // unrec +0x0170: jmp 0xfad00e


                                                uCurrentVersion = 5u;
                                                // unrec +0x0179: jmp 0xfad00e


                                                uCurrentVersion = 2u;
                                                // unrec +0x0182: jmp 0xfad00e


                                                uCurrentVersion = 3u;
                                                // unrec +0x018B: jmp 0xfad00e


                                                uCurrentVersion = 6u;
                                                // unrec +0x0194: jmp 0xfad00e


                                                uCurrentVersion = 10u;
                                                // unrec +0x019D: jmp 0xfad00e


                                                uCurrentVersion = 2u;
                                                // unrec +0x01A6: jmp 0xfad00e


                                                uCurrentVersion = 0u;
                                                // unrec +0x01AF: jmp 0xfad00e


                                                uCurrentVersion = 1u;
                                                // unrec +0x01B8: jmp 0xfad00e


                                                uCurrentVersion = 4u;
                                                // unrec +0x01C1: jmp 0xfad00e


                                                uCurrentVersion = 1u;
                                                // unrec +0x01CA: jmp 0xfad00e


                                                uCurrentVersion = 1u;
                                                // unrec +0x01D3: jmp 0xfad00e


                                                uCurrentVersion = 27u;
                                                // unrec +0x01DC: jmp 0xfad00e


                                                uCurrentVersion = 5u;
                                            } else {


                                                uCurrentVersion = 3u;
                                            }





                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return uCurrentVersion;
} // pdbx: the closing brace's line entry is line 3899
// pdbx: overlap: the first line entry of Asura_GUIMenu_Root::GetTypeName is line 3902, but line 3909 is the first free one
// match: 0x00FAD100
// Asura_GUIMenu_Root::GetTypeName
const char *Asura_GUIMenu_Root::GetTypeName(Asura_GUIMenu_Root::Asura_GUIMenu_Object_Type eType) const
{
    // pdbx: partial lift (28 of 89 instructions unrecognised)
    const char *pcRtn;
    pcRtn = NULL;
    if (eType <= ASURA_GUIMENU_TYPEID_WIDGET_BUTTON) {
        if (eType != ASURA_GUIMENU_TYPEID_WIDGET_BUTTON) {
            if (eType <= ASURA_GUIMENU_TYPEID_ELEMENT_IMAGE) {
                if (eType != ASURA_GUIMENU_TYPEID_ELEMENT_IMAGE) {
                    if (eType != ASURA_GUIMENU_TYPEID_MENUPAGE) {
                        // unrec +0x0078: jmp 0xfad317
                        if (eType - 1002 <= 5) {
                            // unrec +0x00A2: jmp dword ptr [edx*4 + 0xfad32c]
                            if (eType - 1002 <= ASURA_GUIMENU_CHUNK_TYPE_ROOT) {
                                if (eType - 1002 != ASURA_GUIMENU_CHUNK_TYPE_ROOT) {
                                    if (eType - 1002 - 2002 <= 13) {
                                        // unrec +0x00E9: jmp dword ptr [ecx*4 + 0xfad344]
                                        if (eType - 1002 - 2002 != ASURA_GUIMENU_CHUNK_TYPE_ELEMENT_BASE) {
                                            if (eType - 1002 - 2002 != ASURA_GUIMENU_CHUNK_TYPE_WIDGET_BASE) {
                                                // unrec +0x0110: jmp 0xfad317
                                                pcRtn = "ASURA_GUIMENU_TYPEID_MENUPAGE";
                                                // unrec +0x011C: jmp 0xfad31e
                                                pcRtn = "ASURA_GUIMENU_TYPEID_ELEMENT_IMAGE";
                                                // unrec +0x0128: jmp 0xfad31e
                                                pcRtn = "ASURA_GUIMENU_TYPEID_ELEMENT_TEXT";
                                                // unrec +0x0134: jmp 0xfad31e
                                                pcRtn = "ASURA_GUIMENU_TYPEID_ELEMENT_PATH";
                                                // unrec +0x0140: jmp 0xfad31e
                                                pcRtn = "ASURA_GUIMENU_TYPEID_ELEMENT_ANIMATION";
                                                // unrec +0x014C: jmp 0xfad31e
                                                pcRtn = "ASURA_GUIMENU_TYPEID_ELEMENT_STATUSTEXT";
                                                // unrec +0x0158: jmp 0xfad31e
                                                pcRtn = "ASURA_GUIMENU_TYPEID_ELEMENT_FMV";
                                                // unrec +0x0164: jmp 0xfad31e
                                                pcRtn = "ASURA_GUIMENU_TYPEID_ELEMENT_CUSTOM";
                                                // unrec +0x0170: jmp 0xfad31e
                                                pcRtn = "ASURA_GUIMENU_TYPEID_WIDGET_BUTTON";
                                                // unrec +0x017C: jmp 0xfad31e
                                                pcRtn = "ASURA_GUIMENU_TYPEID_WIDGET_CHECKBOX";
                                                // unrec +0x0188: jmp 0xfad31e
                                                pcRtn = "ASURA_GUIMENU_TYPEID_WIDGET_SLIDER";
                                                // unrec +0x0194: jmp 0xfad31e
                                                pcRtn = "ASURA_GUIMENU_TYPEID_WIDGET_TEXTBOX";
                                                // unrec +0x01A0: jmp 0xfad31e
                                                pcRtn = "ASURA_GUIMENU_TYPEID_WIDGET_TEXTLISTBOX";
                                                // unrec +0x01A9: jmp 0xfad31e
                                                pcRtn = "ASURA_GUIMENU_TYPEID_WIDGET_GROUP";
                                                // unrec +0x01B2: jmp 0xfad31e
                                                pcRtn = "ASURA_GUIMENU_TYPEID_WIDGET_ANIMATINGIMAGE";
                                                // unrec +0x01BB: jmp 0xfad31e
                                                pcRtn = "ASURA_GUIMENU_TYPEID_WIDGET_PROGRESSBAR";
                                                // unrec +0x01C4: jmp 0xfad31e
                                                pcRtn = "ASURA_GUIMENU_TYPEID_WIDGET_NUMERIC";
                                                // unrec +0x01CD: jmp 0xfad31e
                                                pcRtn = "ASURA_GUIMENU_TYPEID_WIDGET_LISTBOX";
                                                // unrec +0x01D6: jmp 0xfad31e
                                                pcRtn = "ASURA_GUIMENU_TYPEID_WIDGET_LISTBOXENTRY";
                                                // unrec +0x01DF: jmp 0xfad31e
                                                pcRtn = "ASURA_GUIMENU_TYPEID_WIDGET_LISTVIEW";
                                                // unrec +0x01E8: jmp 0xfad31e
                                                pcRtn = "ASURA_GUIMENU_TYPEID_WIDGET_DROPDOWN";
                                                // unrec +0x01F1: jmp 0xfad31e
                                                pcRtn = "ASURA_GUIMENU_TYPEID_WIDGET_GRID";
                                                // unrec +0x01FA: jmp 0xfad31e
                                                pcRtn = "ASURA_GUIMENU_CHUNK_TYPE_ROOT";
                                                // unrec +0x0203: jmp 0xfad31e
                                                pcRtn = "ASURA_GUIMENU_CHUNK_TYPE_ELEMENT_BASE";
                                            } else {
                                                pcRtn = "ASURA_GUIMENU_CHUNK_TYPE_WIDGET_BASE";
                                                // unrec +0x0215: jmp 0xfad31e
                                                pcRtn = "unknown";
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return pcRtn;
} // pdbx: the closing brace's line entry is line 3939
// pdbx: overlap: the first line entry of Asura_GUIMenu_Root::AllocateContainerArraySpace is line 3942, but line 3996 is the first free one
// match: 0x00FAD420
// Asura_GUIMenu_Root::AllocateContainerArraySpace
void Asura_GUIMenu_Root::AllocateContainerArraySpace(unsigned short usMaxContainerCount)
{
    unsigned int u;
    ASURA_ASSERT(m_ppxContainerParts == NULL, "Asura_GUIMenu_Root::AllocateContainerArraySpace - container array is already allocated.  Ignoring new request.");
    if (usMaxContainerCount > 0 && m_ppxContainerParts == NULL) {
        m_usMaxContainerPartsCount = usMaxContainerCount;
        m_ppxContainerParts = new Asura_GUIMenu_Root *[m_usMaxContainerPartsCount];
        m_usContainerPartsCount = 0;
        u = 0u;
        for (; u < m_usMaxContainerPartsCount; u = u + 1) {
            m_ppxContainerParts[u] = NULL;
        }
    }
} // pdbx: the closing brace's line entry is line 3960
// pdbx: overlap: the first line entry of Asura_GUIMenu_Root::ExpandContainerArraySpace is line 3965, but line 4013 is the first free one
// match: 0x00FAD590
// Asura_GUIMenu_Root::ExpandContainerArraySpace
void Asura_GUIMenu_Root::ExpandContainerArraySpace()
{
    Asura_GUIMenu_Root **ppxContainerParts;
    unsigned short usNewSize;
    unsigned int u;
    if (m_usContainerPartsCount == m_usMaxContainerPartsCount) {
        usNewSize = static_cast<unsigned short>(m_usMaxContainerPartsCount + 5);
        ppxContainerParts = new Asura_GUIMenu_Root *[usNewSize];
        ASURA_ASSERT(ppxContainerParts != NULL, "Out of memory!");
        if (ppxContainerParts != NULL) {
            u = 0u;
            for (; u < usNewSize; u = u + 1) {
                ppxContainerParts[u] = NULL;
            }
            if (m_ppxContainerParts != NULL) {
                Asura_Mem::Copy(ppxContainerParts, m_ppxContainerParts, m_usMaxContainerPartsCount << 2);
                delete[] m_ppxContainerParts;
            }
            m_usMaxContainerPartsCount = usNewSize;
            m_ppxContainerParts = ppxContainerParts;
        }
    }
} // pdbx: the closing brace's line entry is line 3995
// pdbx: overlap: the first line entry of Asura_GUIMenu_Root::AllocateModifierArraySpace is line 4001, but line 4039 is the first free one
// match: 0x00FAD760
// Asura_GUIMenu_Root::AllocateModifierArraySpace
void Asura_GUIMenu_Root::AllocateModifierArraySpace(unsigned char ucMaxModifierCount)
{
    unsigned int u;
    ASURA_ASSERT(m_ppxModifiers == NULL, "Asura_GUIMenu_Root::AllocateModifierArraySpace - Modifier array is already allocated.  Ignoring new request.");
    if (ucMaxModifierCount > 0 && m_ppxModifiers == NULL) {
        m_ucMaxModifierCount = ucMaxModifierCount;
        m_ppxModifiers = new Asura_GUIMenu_Modifier *[m_ucMaxModifierCount];
        m_ucModifierCount = 0;
        u = 0u;
        for (; u < m_ucMaxModifierCount; u = u + 1) {
            m_ppxModifiers[u] = NULL;
        }
    }
} // pdbx: the closing brace's line entry is line 4017
// pdbx: overlap: the first line entry of Asura_GUIMenu_Root::AllocateAnimatorArraySpace is line 4022, but line 4056 is the first free one
// match: 0x00FAD8E0
// Asura_GUIMenu_Root::AllocateAnimatorArraySpace
void Asura_GUIMenu_Root::AllocateAnimatorArraySpace(unsigned char ucMaxAnimatorCount)
{
    unsigned int u;
    ASURA_ASSERT(m_ppxAnimators == NULL, "Asura_GUIMenu_Root::AllocateAnimatorArraySpace - Animator array is already allocated.  Ignoring new request.");
    if (ucMaxAnimatorCount > 0 && m_ppxAnimators == NULL) {
        m_ucMaxAnimatorCount = ucMaxAnimatorCount;
        m_ppxAnimators = new Asura_GUIMenu_Animator *[m_ucMaxAnimatorCount];
        m_ucAnimatorCount = 0;
        u = 0u;
        for (; u < m_ucMaxAnimatorCount; u = u + 1) {
            m_ppxAnimators[u] = NULL;
        }
    }
} // pdbx: the closing brace's line entry is line 4040
// pdbx: overlap: the first line entry of Asura_GUIMenu_Root::IsActionEnabled is line 4045, but line 4073 is the first free one
// match: 0x00FADA60
// Asura_GUIMenu_Root::IsActionEnabled
bool Asura_GUIMenu_Root::IsActionEnabled(unsigned int uFlags)
{
    return GetFlag(uFlags);
} // pdbx: the closing brace's line entry is line 4047
// pdbx: overlap: the first line entry of Asura_GUIMenu_Root::GetType is line 4052, but line 4080 is the first free one
// match: 0x00FADAC0
// Asura_GUIMenu_Root::GetType
unsigned short Asura_GUIMenu_Root::GetType() const
{
    return m_usType;
} // pdbx: the closing brace's line entry is line 4054
// pdbx: overlap: the first line entry of Asura_GUIMenu_Root::IsWidget is line 4059, but line 4087 is the first free one
// match: 0x00FADB00
// Asura_GUIMenu_Root::IsWidget
bool Asura_GUIMenu_Root::IsWidget() const
{
    unsigned int uType;
    uType = GetType();
    if (uType >= 2000u && uType <= 3999u) {
    } else {
    }
    return false;
} // pdbx: the closing brace's line entry is line 4063
// pdbx: overlap: the first line entry of Asura_GUIMenu_Root::GetTranslucencyMode is line 4068, but line 4099 is the first free one
// match: 0x00FADB90
// Asura_GUIMenu_Root::GetTranslucencyMode
ASURA_TRANSLUCENCY_MODE Asura_GUIMenu_Root::GetTranslucencyMode() const
{
    return m_eTranslucencyMode;
} // pdbx: the closing brace's line entry is line 4070
// pdbx: overlap: the first line entry of Asura_GUIMenu_Root::SetTranslucencyMode is line 4075, but line 4106 is the first free one
// match: 0x00FADBD0
// Asura_GUIMenu_Root::SetTranslucencyMode
void Asura_GUIMenu_Root::SetTranslucencyMode(ASURA_TRANSLUCENCY_MODE eTransMode)
{
    m_eTranslucencyMode = eTransMode;
} // pdbx: the closing brace's line entry is line 4077
// pdbx: overlap: the first line entry of Asura_GUIMenu_Root::GetModifierCount is line 4084, but line 4113 is the first free one
// match: 0x00FADC20
// Asura_GUIMenu_Root::GetModifierCount
unsigned char Asura_GUIMenu_Root::GetModifierCount() const
{
    return m_ucModifierCount;
} // pdbx: the closing brace's line entry is line 4086
// pdbx: overlap: the first line entry of Asura_GUIMenu_Root::GetModifier is line 4100, but line 4120 is the first free one
// match: 0x00FADC60
// Asura_GUIMenu_Root::GetModifier
Asura_GUIMenu_Modifier *Asura_GUIMenu_Root::GetModifier(unsigned int uIndex) const
{
    Asura_GUIMenu_Modifier *pxMod;
    pxMod = NULL;
    if (uIndex < m_ucMaxModifierCount) {
        pxMod = m_ppxModifiers[uIndex];
    }
    return pxMod;
} // pdbx: the closing brace's line entry is line 4109
// pdbx: overlap: the first line entry of Asura_GUIMenu_Root::AddModifier is line 4114, but line 4132 is the first free one
// match: 0x00FADCD0
// Asura_GUIMenu_Root::AddModifier
bool Asura_GUIMenu_Root::AddModifier(unsigned int uStateToModify, ASURA_GUIMENU_MODIFY_TYPE eModifyType, unsigned int uData)
{
    int iIndex;
    bool bSuccess;
    bSuccess = false;
    iIndex = CreateModifier(uStateToModify, eModifyType);
    if (iIndex != -1) {
        m_ppxModifiers[iIndex]->SetData(uData);
        bSuccess = true;
    }
    return bSuccess;
} // pdbx: the closing brace's line entry is line 4125
// pdbx: overlap: the first line entry of Asura_GUIMenu_Root::AddModifier is line 4130, but line 4147 is the first free one
// match: 0x00FADD60
// Asura_GUIMenu_Root::AddModifier
bool Asura_GUIMenu_Root::AddModifier(unsigned int uStateToModify, ASURA_GUIMENU_MODIFY_TYPE eModifyType, int iData)
{
    int iIndex;
    bool bSuccess;
    bSuccess = false;
    iIndex = CreateModifier(uStateToModify, eModifyType);
    if (iIndex != -1) {
        m_ppxModifiers[iIndex]->SetData(iData);
        bSuccess = true;
    }
    return bSuccess;
} // pdbx: the closing brace's line entry is line 4141
// pdbx: overlap: the first line entry of Asura_GUIMenu_Root::AddModifier is line 4146, but line 4162 is the first free one
// match: 0x00FADDF0
// Asura_GUIMenu_Root::AddModifier
bool Asura_GUIMenu_Root::AddModifier(unsigned int uStateToModify, ASURA_GUIMENU_MODIFY_TYPE eModifyType, float fData)
{
    int iIndex;
    bool bSuccess;
    bSuccess = false;
    iIndex = CreateModifier(uStateToModify, eModifyType);
    if (iIndex != -1) {
        m_ppxModifiers[iIndex]->SetData(fData);
        bSuccess = true;
    }
    return bSuccess;
} // pdbx: the closing brace's line entry is line 4157
// pdbx: overlap: the first line entry of Asura_GUIMenu_Root::AddModifier is line 4162, but line 4177 is the first free one
// match: 0x00FADE90
// Asura_GUIMenu_Root::AddModifier
bool Asura_GUIMenu_Root::AddModifier(unsigned int uStateToModify, ASURA_GUIMENU_MODIFY_TYPE eModifyType, Asura_RGBA &xColourData)
{
    int iIndex;
    bool bSuccess;
    bSuccess = false;
    iIndex = CreateModifier(uStateToModify, eModifyType);
    if (iIndex != -1) {
        m_ppxModifiers[iIndex]->SetData(xColourData);
        bSuccess = true;
    }
    return bSuccess;
} // pdbx: the closing brace's line entry is line 4173
// pdbx: overlap: the first line entry of Asura_GUIMenu_Root::AddModifier is line 4178, but line 4192 is the first free one
// match: 0x00FADF20
// Asura_GUIMenu_Root::AddModifier
bool Asura_GUIMenu_Root::AddModifier(unsigned int uStateToModify, ASURA_GUIMENU_MODIFY_TYPE eModifyType, Asura_Vector_2 &xVector2)
{
    int iIndex;
    bool bSuccess;
    bSuccess = false;
    iIndex = CreateModifier(uStateToModify, eModifyType);
    if (iIndex != -1) {
        m_ppxModifiers[iIndex]->SetData(xVector2);
        bSuccess = true;
    }
    return bSuccess;
} // pdbx: the closing brace's line entry is line 4189
// pdbx: overlap: the first line entry of Asura_GUIMenu_Root::AddModifier is line 4194, but line 4207 is the first free one
// match: 0x00FADFB0
// Asura_GUIMenu_Root::AddModifier
bool Asura_GUIMenu_Root::AddModifier(unsigned int uStateToModify, ASURA_GUIMENU_MODIFY_TYPE eModifyType, wchar_t *pwszUnicodeString)
{
    int iIndex;
    bool bSuccess;
    bSuccess = false;
    iIndex = CreateModifier(uStateToModify, eModifyType);
    if (iIndex != -1) {
        m_ppxModifiers[iIndex]->SetData(pwszUnicodeString);
        bSuccess = true;
    }
    return bSuccess;
} // pdbx: the closing brace's line entry is line 4205
// pdbx: overlap: the first line entry of Asura_GUIMenu_Root::AddModifier is line 4210, but line 4222 is the first free one
// match: 0x00FAE040
// Asura_GUIMenu_Root::AddModifier
bool Asura_GUIMenu_Root::AddModifier(unsigned int uStateToModify, ASURA_GUIMENU_MODIFY_TYPE eModifyType, char *pcCharString)
{
    int iIndex;
    bool bSuccess;
    bSuccess = false;
    iIndex = CreateModifier(uStateToModify, eModifyType);
    if (iIndex != -1) {
        m_ppxModifiers[iIndex]->SetData(pcCharString);
        bSuccess = true;
    }
    return bSuccess;
} // pdbx: the closing brace's line entry is line 4221
// pdbx: overlap: the first line entry of Asura_GUIMenu_Root::AddModifier is line 4226, but line 4237 is the first free one
// match: 0x00FAE0D0
// Asura_GUIMenu_Root::AddModifier
bool Asura_GUIMenu_Root::AddModifier(unsigned int uStateToModify, ASURA_GUIMENU_MODIFY_TYPE eModifyType, Asura_GUIMenu_UV_Set &xUVSet)
{
    int iIndex;
    bool bSuccess;
    bSuccess = false;
    iIndex = CreateModifier(uStateToModify, eModifyType);
    if (iIndex != -1) {
        m_ppxModifiers[iIndex]->SetData(xUVSet);
        bSuccess = true;
    }
    return bSuccess;
} // pdbx: the closing brace's line entry is line 4237
// pdbx: overlap: the first line entry of Asura_GUIMenu_Root::CopyModifier is line 4242, but line 4252 is the first free one
// match: 0x00FAE160
// Asura_GUIMenu_Root::CopyModifier
bool Asura_GUIMenu_Root::CopyModifier(Asura_GUIMenu_Modifier *pxModifier)
{
    int iIndex;
    bool bSuccess;
    bSuccess = false;
    iIndex = CreateModifier(pxModifier->GetStateBeingModified(), pxModifier->GetModifyType());
    if (iIndex != -1) {
        m_ppxModifiers[iIndex]->Copy(pxModifier);
        bSuccess = true;
    }
    return bSuccess;
} // pdbx: the closing brace's line entry is line 4253
// pdbx: overlap: the first line entry of Asura_GUIMenu_Root::CreateModifier is line 4258, but line 4267 is the first free one
// match: 0x00FAE200
// Asura_GUIMenu_Root::CreateModifier
int Asura_GUIMenu_Root::CreateModifier(unsigned int uStateToModify, ASURA_GUIMENU_MODIFY_TYPE eModifyType)
{
    int iRetIndex;
    iRetIndex = -1;
    if (m_ucModifierCount < m_ucMaxModifierCount && m_ppxModifiers != NULL) {
        m_ppxModifiers[m_ucModifierCount] = new Asura_GUIMenu_Modifier;
        m_ppxModifiers[m_ucModifierCount]->SetStateToModify(uStateToModify);
        m_ppxModifiers[m_ucModifierCount]->SetModifyType(eModifyType);
        iRetIndex = m_ucModifierCount;
        m_ucModifierCount = static_cast<unsigned char>(m_ucModifierCount + 1);
    }
    return iRetIndex;
} // pdbx: the closing brace's line entry is line 4273















// match: 0x00FAE410
// Asura_GUIMenu_Root::FindModifier
Asura_GUIMenu_Modifier *Asura_GUIMenu_Root::FindModifier(ASURA_GUIMENU_MODIFY_TYPE eType)
{
    int iModifierCount;
    int n;
    Asura_GUIMenu_Modifier *pxModifier;
    iModifierCount = GetModifierCount();
    n = 0;
    for (; n < iModifierCount; n = n + 1) {
        pxModifier = GetModifier(n);
        if (pxModifier->GetModifyType() == eType) {
            return pxModifier;
        }
    }

    return NULL;
}
// pdbx: overlap: the first line entry of Asura_GUIMenu_Root::CopyModifiers is line 4319, but line 4316 is the first free one
// match: 0x00FAE4C0
// Asura_GUIMenu_Root::CopyModifiers
void Asura_GUIMenu_Root::CopyModifiers(const Asura_GUIMenu_Root &xSource)
{
    unsigned char ucModifierCount;
    unsigned int i;
    unsigned char u;
    if (m_ppxModifiers != NULL) {
        i = 0u;
        for (; i < m_ucModifierCount; i = i + 1) {
            if (m_ppxModifiers[i] != NULL) {
            } else {
            }
            m_ppxModifiers[i] = NULL;
        }
        m_ucModifierCount = 0;

        operator delete[](m_ppxModifiers);
        m_ppxModifiers = NULL;
        m_ucMaxModifierCount = 0;
    }





    ucModifierCount = static_cast<unsigned char>(xSource.GetModifierCount());


    AllocateModifierArraySpace(ucModifierCount);


    u = 0;
    for (; u < ucModifierCount; u = static_cast<unsigned char>(u + 1)) {
        ASURA_ASSERT(!m_ppxModifiers[u], "already got Modifier - memory leak");
        m_ppxModifiers[u] = new Asura_GUIMenu_Modifier;
        m_ppxModifiers[u]->operator=(*xSource.GetModifier(u));
    }

    m_ucModifierCount = ucModifierCount;
}


// match: 0x00FAE750
// Asura_GUIMenu_Root::GetAnimator
Asura_GUIMenu_Animator *Asura_GUIMenu_Root::GetAnimator(unsigned int uIndex) const
{
    ASURA_ASSERT(uIndex < m_ucAnimatorCount, "invalid index");
    return m_ppxAnimators[uIndex];
}
// pdbx: overlap: the first line entry of Asura_GUIMenu_Root::GetAnimatorBySequenceHash is line 4370, but line 4367 is the first free one
// match: 0x00FAE810
// Asura_GUIMenu_Root::GetAnimatorBySequenceHash
const Asura_GUIMenu_Animator *Asura_GUIMenu_Root::GetAnimatorBySequenceHash(unsigned int uHash) const
{
    unsigned int i;
    i = 0u;
    for (; i < m_ucAnimatorCount; i = i + 1) {
        if (m_ppxAnimators[i]->GetSequenceHash() == uHash) {
            return m_ppxAnimators[i];
        }
    }
    return NULL;
} // pdbx: the closing brace's line entry is line 4379
// pdbx: overlap: the first line entry of Asura_GUIMenu_Root::GetAnimatorBySequenceHash is line 4382, but line 4381 is the first free one
// match: 0x00FAE8C0
// Asura_GUIMenu_Root::GetAnimatorBySequenceHash
Asura_GUIMenu_Animator *Asura_GUIMenu_Root::GetAnimatorBySequenceHash(unsigned int uHash)
{
    return const_cast<Asura_GUIMenu_Animator *>(static_cast<const Asura_GUIMenu_Root *>(this)->GetAnimatorBySequenceHash(uHash));
} // pdbx: the closing brace's line entry is line 4384
// pdbx: overlap: the first line entry of Asura_GUIMenu_Root::GetLongestAnimatorDuration is line 4391, but line 4388 is the first free one
// match: 0x00FAE920
// Asura_GUIMenu_Root::GetLongestAnimatorDuration
float Asura_GUIMenu_Root::GetLongestAnimatorDuration(unsigned int uStateFlags) const
{
    float fLongestDuration;
    unsigned int u;
    fLongestDuration = 0.0f;
    u = 0u;
    for (; u < m_ucAnimatorCount; u = u + 1) {
        if (!m_ppxAnimators[u]->IsLooping()) {
            if (m_ppxAnimators[u]->GetStateFlags() == uStateFlags) {
                fLongestDuration = Asura_Maths::Max<float>(fLongestDuration, m_ppxAnimators[u]->GetDelay() + m_ppxAnimators[u]->GetDuration());
            }
        }
    }
    u = 0u;
    for (; u < m_usContainerPartsCount; u = u + 1) {
        fLongestDuration = Asura_Maths::Max<float>(fLongestDuration, m_ppxContainerParts[u]->GetLongestAnimatorDuration(uStateFlags));
    }
    return fLongestDuration;
}
// pdbx: overlap: the first line entry of Asura_GUIMenu_Root::GetTransitionDuration is line 4413, but line 4410 is the first free one
// match: 0x00FAEBC0
// Asura_GUIMenu_Root::GetTransitionDuration
float Asura_GUIMenu_Root::GetTransitionDuration(unsigned int uStateFlag) const
{
    // pdbx: partial lift (6 of 163 instructions unrecognised)
    float fLongestDuration;
    Asura_GUIMenu_Trigger::Event_Type eEventType;
    static unsigned char ucIgnore;
    unsigned int u;
    const Asura_GUIMenu_Trigger_Collection *pxTriggers;
    const Asura_GUIMenu_Trigger *pxTrigger;
    fLongestDuration = 0.0f;
    if (IsRenderingDisabled()) {
        return fLongestDuration;
    }
    eEventType = Asura_GUIMenu_Trigger::EVENT_INVALID;
    if (uStateFlag <= 0x80000) {
        if (uStateFlag != 0x80000) {
            if (uStateFlag != 0x20000) {
                if (uStateFlag != 0x40000) {
                    // unrec +0x0088: jmp 0xfaec7c
                    if (uStateFlag != 0x100000) {
                        // unrec +0x0096: jmp 0xfaec7c
                        eEventType = Asura_GUIMenu_Trigger::ON_TRANS_IN;
                        // unrec +0x009F: jmp 0xfaecd0
                        eEventType = Asura_GUIMenu_Trigger::ON_TRANS_OUT;
                        // unrec +0x00A8: jmp 0xfaecd0
                        eEventType = Asura_GUIMenu_Trigger::ON_TRANS_BACK_IN;
                    } else {
                        eEventType = Asura_GUIMenu_Trigger::ON_TRANS_BACK_OUT;
                        // unrec +0x00BA: jmp 0xfaecd0
                        ASURA_ASSERT(false, "Unknown Transition state passed to Asura_GUIMenu_Root::GetTransitionDuration");
                        return 0.0f;
                    }
                    u = 0u;
                    for (; u < m_ucAnimatorCount; u = u + 1) {
                        if (!m_ppxAnimators[u]->IsLooping()) {
                            if (m_ppxAnimators[u]->GetSequence()) {
                                pxTriggers = m_ppxAnimators[u]->GetSequence()->GetTriggerCollection();
                                pxTrigger = pxTriggers->GetConstTrigger(eEventType);



                                if (pxTrigger != NULL) {
                                    if (!pxTrigger->IsActionSet(Asura_GUIMenu_Trigger::PLAY_ANIMATION_FORWARD)) {
                                        if (pxTrigger->IsActionSet(Asura_GUIMenu_Trigger::PLAY_ANIMATION_BACKWARD)) {
                                            fLongestDuration = Asura_Maths::Max<float>(fLongestDuration, m_ppxAnimators[u]->GetDelay() + m_ppxAnimators[u]->GetDuration());
                                        }

                                        // unrec +0x0206: jmp 0xfaecd9

                                        u = 0u;
                                        for (; u < m_usContainerPartsCount; u = u + 1) {
                                            fLongestDuration = Asura_Maths::Max<float>(fLongestDuration, m_ppxContainerParts[u]->GetTransitionDuration(uStateFlag));
                                        }

                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return fLongestDuration;
} // pdbx: the closing brace's line entry is line 4469
// pdbx: overlap: the first line entry of Asura_GUIMenu_Root::GetTriggerAnimationDuration is line 4472, but line 4478 is the first free one
// match: 0x00FAEF40
// Asura_GUIMenu_Root::GetTriggerAnimationDuration
float Asura_GUIMenu_Root::GetTriggerAnimationDuration(Asura_GUIMenu_Trigger::Event_Type eEventType) const
{
    // pdbx: partial lift (1 of 117 instructions unrecognised)
    float fLongestDuration;
    unsigned int u;
    const Asura_GUIMenu_Trigger_Collection *pxTriggers;
    const Asura_GUIMenu_Trigger *pxTrigger;
    fLongestDuration = 0.0f;
    if (IsRenderingDisabled()) {
        return fLongestDuration;
    }
    u = 0u;
    for (; u < m_ucAnimatorCount; u = u + 1) {
        if (!m_ppxAnimators[u]->IsLooping()) {
            if (m_ppxAnimators[u]->GetSequence()) {
                pxTriggers = m_ppxAnimators[u]->GetSequence()->GetTriggerCollection();
                pxTrigger = pxTriggers->GetConstTrigger(eEventType);
                if (pxTrigger != NULL) {
                    if (!pxTrigger->IsActionSet(Asura_GUIMenu_Trigger::PLAY_ANIMATION_FORWARD)) {
                        if (pxTrigger->IsActionSet(Asura_GUIMenu_Trigger::PLAY_ANIMATION_BACKWARD)) {
                            fLongestDuration = Asura_Maths::Max<float>(fLongestDuration, m_ppxAnimators[u]->GetDelay() + m_ppxAnimators[u]->GetDuration());
                        }
                        // unrec +0x013E: jmp 0xfaef91
                        u = 0u;
                        for (; u < m_usContainerPartsCount; u = u + 1) {
                            fLongestDuration = Asura_Maths::Max<float>(fLongestDuration, m_ppxContainerParts[u]->GetTriggerAnimationDuration(eEventType));
                        }
                    }
                }
            }
        }
    }
    return fLongestDuration;
} // pdbx: the closing brace's line entry is line 4507
// pdbx: overlap: the first line entry of Asura_GUIMenu_Root::RecurseInitialiseAnimators is line 4510, but line 4515 is the first free one
// match: 0x00FAF1D0
// Asura_GUIMenu_Root::RecurseInitialiseAnimators
void Asura_GUIMenu_Root::RecurseInitialiseAnimators(bool bInitMenuPage)
{
    unsigned int u;
    m_uConditionsTriggered = 0u;
    if (Asura_GUIMenu_Animator_Sequence::UseOldAnimStateFlags()) {
        u = 0u;
        for (; u < m_ucAnimatorCount; u = u + 1) {
            m_ppxAnimators[u]->Initialise(bInitMenuPage);
        }
        u = 0u;
        for (; u < m_usContainerPartsCount; u = u + 1) {
            m_ppxContainerParts[u]->RecurseInitialiseAnimators(bInitMenuPage);
        }
        return;
    }
    ProcessTriggerEvent(Asura_GUIMenu_Trigger::ON_MENU_PAGE_INIT, true);
} // pdbx: the closing brace's line entry is line 4531





















// match: 0x00FAF2F0
// Asura_GUIMenu_Root::AddAnimator
Asura_GUIMenu_Animator *Asura_GUIMenu_Root::AddAnimator(const Asura_GUIMenu_Animator &xAnimator)
{
    Asura_GUIMenu_Animator *pxNewAnimator;
    if (m_ucAnimatorCount < m_ucMaxAnimatorCount && m_ppxAnimators != NULL) {
        pxNewAnimator = new Asura_GUIMenu_Animator(xAnimator);

        m_ppxAnimators[m_ucAnimatorCount] = pxNewAnimator;
        m_ucAnimatorCount = static_cast<unsigned char>(m_ucAnimatorCount + 1);
        return pxNewAnimator;
    }
    return NULL;
}
// pdbx: overlap: the first line entry of Asura_GUIMenu_Root::CopyAnimators is line 4573, but line 4570 is the first free one
// match: 0x00FAF410
// Asura_GUIMenu_Root::CopyAnimators
void Asura_GUIMenu_Root::CopyAnimators(const Asura_GUIMenu_Root &xSource)
{
    unsigned int i;
    if (m_ppxAnimators != NULL) {

        for (i = 0; i < m_ucAnimatorCount; i++) {

            delete m_ppxAnimators[i];
            m_ppxAnimators[i] = NULL;
        }

        m_ucAnimatorCount = 0;


        delete[] m_ppxAnimators;
        m_ppxAnimators = NULL;
        m_ucMaxAnimatorCount = 0;
    }


    const unsigned int uAnimatorCount = xSource.GetAnimatorCount();


    AllocateAnimatorArraySpace(static_cast<unsigned char>(uAnimatorCount));

    ASURA_ASSERT(!m_ucAnimatorCount, "already got animators - need to destroy them");

    for (unsigned int u = 0; u < uAnimatorCount; u++) {

        ASURA_ASSERT(!m_ppxAnimators[u], "already got animator - memory leak");

        AddAnimator(*xSource.GetAnimator(u));
    }

    ASURA_ASSERT(GetAnimatorCount() == uAnimatorCount, "Source animator count does not match targets count");
}
// pdbx: overlap: the first line entry of Asura_GUIMenu_Root::FixupBoundsFromChildren is line 4612, but line 4613 is the first free one
// match: 0x00FAF6E0
// Asura_GUIMenu_Root::FixupBoundsFromChildren
void Asura_GUIMenu_Root::FixupBoundsFromChildren()
{
    Asura_Bounding_Rectangle xBounds;
    unsigned int u;
    Asura_GUIMenu_Root *pxRootItem;
    Asura_Bounding_Rectangle xChildBounds;
    xBounds.MinX = GetUnscaledLocalBounds().MinX;
    xBounds.MinY = GetUnscaledLocalBounds().MinY;
    xBounds.MaxX = GetUnscaledLocalBounds().MaxX;
    xBounds.MaxY = GetUnscaledLocalBounds().MaxY;
    GetUnscaledLocalBounds();
    Asura_Vector_2 xLocalPos = xBounds.GetTopLeft();
    u = 0u;
    for (; u < m_usContainerPartsCount; u = u + 1) {
        pxRootItem = m_ppxContainerParts[u];
        pxRootItem->FixupBoundsFromChildren();
        xChildBounds.MinX = pxRootItem->GetUnscaledLocalBounds().MinX;
        xChildBounds.MinY = pxRootItem->GetUnscaledLocalBounds().MinY;
        xChildBounds.MaxX = pxRootItem->GetUnscaledLocalBounds().MaxX;
        xChildBounds.MaxY = pxRootItem->GetUnscaledLocalBounds().MaxY;
        pxRootItem->GetUnscaledLocalBounds();
        xChildBounds.Displace(GetChildPosOffset() + xLocalPos);
        xBounds.Set(xChildBounds.GetTopLeft());
        xBounds.Set(xChildBounds.GetBottomRight());
    }
    SetUnscaledLocalBounds(xBounds);
    if (xLocalPos != xBounds.GetTopLeft()) {
        u = 0u;
        for (; u < m_usContainerPartsCount; u = u + 1) {
            pxRootItem = m_ppxContainerParts[u];
            Asura_Vector_2 xChildLocalPos = pxRootItem->GetUnscaledLocalPos();
            xChildLocalPos -= xBounds.GetTopLeft() - xLocalPos;
            pxRootItem->SetUnscaledLocalPos(xChildLocalPos);
        }
    }
} // pdbx: the closing brace's line entry is line 4649

// pdbx: overlap: the first line entry of Asura_GUIMenu_Root::GetScalingFlag is line 4654, but line 4652 is the first free one
// match: 0x00FAFB90
// Asura_GUIMenu_Root::GetScalingFlag
bool Asura_GUIMenu_Root::GetScalingFlag(Asura_GUIMenu_Root::Asura_GUIMenu_Scaling_Flag eFlag) const
{
    return (m_ucScalingFlags & eFlag) != 0;
} // pdbx: the closing brace's line entry is line 4656
// pdbx: overlap: the first line entry of Asura_GUIMenu_Root::SetScalingFlag is line 4661, but line 4659 is the first free one
// match: 0x00FAFBE0
// Asura_GUIMenu_Root::SetScalingFlag
void Asura_GUIMenu_Root::SetScalingFlag(Asura_GUIMenu_Root::Asura_GUIMenu_Scaling_Flag eFlagsToSet, const bool bFlagSet)
{
    if (bFlagSet) {
        m_ucScalingFlags = static_cast<unsigned char>(m_ucScalingFlags | eFlagsToSet);
        return;
    }
    m_ucScalingFlags = static_cast<unsigned char>(m_ucScalingFlags & ~eFlagsToSet);
}




// match: 0x00FAFC50
// Asura_GUIMenu_Root::GetRelativeDimensionScale
Asura_Vector_2 Asura_GUIMenu_Root::GetRelativeDimensionScale(const Asura_Vector_2 &xParentScale) const
{
    Asura_Vector_2 xScale(1.0f, 1.0f);


    if (GetScalingFlag(ASURA_GUIMENU_ELEMENT_FLAG_SCALE_DIMENSION_X_TO_PARENTX)) {

        xScale.x = xParentScale.x;
    } else {
        if (GetScalingFlag(ASURA_GUIMENU_ELEMENT_FLAG_SCALE_DIMENSION_X_TO_PARENTY)) {

            xScale.x = xParentScale.y;
        }
    }

    if (GetScalingFlag(ASURA_GUIMENU_ELEMENT_FLAG_SCALE_DIMENSION_Y_TO_PARENTY)) {

        xScale.y = xParentScale.y;
    } else {
        if (GetScalingFlag(ASURA_GUIMENU_ELEMENT_FLAG_SCALE_DIMENSION_Y_TO_PARENTX)) {

            xScale.y = xParentScale.x;
        }
    }
    return xScale;
}

// match: 0x00FAFDA0
// Asura_GUIMenu_Root::ApplyScalingFlagsToChildren
void Asura_GUIMenu_Root::ApplyScalingFlagsToChildren()
{

    const unsigned int uChildMax = GetResizeChildCount();

    for (unsigned int u = 0; u < uChildMax; u++) {

        Asura_GUIMenu_Root *pxChild = GetResizeChild(u);


        ASURA_ASSERTF(pxChild, "GUI Menu: '%s' contains NULL child object", GenerateFullyQualifiedName().GetString());


        if (pxChild) {

            pxChild->SetScalingFlags(GetScalingFlags());
            pxChild->ApplyScalingFlagsToChildren();
        }
    }
}
// pdbx: overlap: the first line entry of Asura_GUIMenu_Root::ApplyAnchoringFlagsToChildren is line 4725, but line 4740 is the first free one
// match: 0x00FAFFA0
// Asura_GUIMenu_Root::ApplyAnchoringFlagsToChildren
void Asura_GUIMenu_Root::ApplyAnchoringFlagsToChildren()
{

    const unsigned int uChildMax = GetResizeChildCount();

    for (unsigned int u = 0; u < uChildMax; u++) {

        Asura_GUIMenu_Root *pxChild = GetResizeChild(u);


        ASURA_ASSERTF(pxChild, "GUI Menu: '%s' contains NULL child object", GenerateFullyQualifiedName().GetString());


        if (pxChild) {

            pxChild->SetPosMode(0, GetPosMode(0));
            pxChild->SetPosMode(1, GetPosMode(1));
            pxChild->ApplyAnchoringFlagsToChildren();
        }
    }
}

































































































































// match: 0x00FB0210
// Asura_GUIMenu_ToolComment::ReadFromChunkStream
void Asura_GUIMenu_ToolComment::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    char acBuffer[1024];

    xStream >> uVersion;

    xStream.ReadString(acBuffer, 1024);



    xStream.ReadString(acBuffer, 1024);



    xStream.ReadString(acBuffer, 1024);



}





















// match: 0x00FB0330
// Asura_GUIMenu_Root::ProcessTriggerEvent
void Asura_GUIMenu_Root::ProcessTriggerEvent(Asura_GUIMenu_Trigger::Event_Type eEvent, bool bPassToChildren)
{


    if (eEvent == Asura_GUIMenu_Trigger::EVENT_INVALID) {

        return;
    }

    if (m_pxTriggers) {


        const Asura_GUIMenu_Trigger_Collection *pxTriggers = m_pxTriggers;

        Asura_GUIMenu_Trigger::Action_Type eAction = Asura_GUIMenu_Trigger::MAX_ACTION_TYPES;
        unsigned int uActionSet = pxTriggers->GetActionSet(eEvent);

        while ((eAction = Asura_GUIMenu_Trigger::GetAction(uActionSet)) != Asura_GUIMenu_Trigger::MAX_ACTION_TYPES) {



            if (eAction == Asura_GUIMenu_Trigger::PLAY_SOUND_EVENT) {


                const Asura_GUIMenu_Trigger *pxTrigger = pxTriggers->GetConstTrigger(eEvent);

                if (pxTrigger && pxTrigger->GetPlaySoundEventHash()) {

                    Asura_GUIMenu_System::PlaySoundEvent(pxTrigger->GetPlaySoundEventHash(), this);
                }
            }
            else if (eAction == Asura_GUIMenu_Trigger::STOP_ALL_SOUND_EVENTS) {

                Asura_GUIMenu_System::KillAllSoundEventsForOwner(this);
            }
            else if (eAction == Asura_GUIMenu_Trigger::PLAY_DYNAMIC_MUSIC_TRIGGER) {


                const Asura_GUIMenu_Trigger *pxTrigger = pxTriggers->GetConstTrigger(eEvent);

                if (pxTrigger && pxTrigger->GetDynamicMusicTriggerHash()) {

                    Asura_Dynamic_Music_System::ActivateTrigger(pxTrigger->GetDynamicMusicTriggerHash(), NULL);
                }
            }
            else if (eAction == Asura_GUIMenu_Trigger::PLAY_DIALOGUE_EVENT) {

                const Asura_GUIMenu_Trigger *pxTrigger = pxTriggers->GetConstTrigger(eEvent);

                const Asura_Dialogue_Event *pxEvent = Asura_Dialogue_Storage::FindEvent(pxTrigger->GetDialogueEventHash());
                ASURA_ASSERTF(pxEvent, "Failed to find dialogue event 0x%X in gui menu trigger", pxTrigger->GetDialogueEventHash());
                if (pxEvent) {


                    Asura_Dialogue_System::PlayEvent(pxEvent, 999, NULL);
                }
            }
        }
    }




    const bool bConditionTrigger = (eEvent >= Asura_GUIMenu_Trigger::CONDITION_VAR_1 && eEvent <= Asura_GUIMenu_Trigger::CONDITION_VAR_4);
    if (!bConditionTrigger) {

        Asura_GUIMenu_Animator *pxAnimator;

        for (unsigned int i = 0; i < GetAnimatorCount(); i++) {

            pxAnimator = GetAnimator(i);

            if (pxAnimator) {

                pxAnimator->ProcessTriggerEvent(eEvent);
            }
        }
    }

    if (bPassToChildren) {

        for (unsigned short i = 0; i < m_usContainerPartsCount; i++) {


            if (m_ppxContainerParts[i]) {

                m_ppxContainerParts[i]->ProcessTriggerEvent(eEvent, true);
            }
        }
    }


}
// pdbx: overlap: the first line entry of Asura_GUIMenu_Root::AllocateFunctions is line 5016, but line 5014 is the first free one
// match: 0x00FB0710
// Asura_GUIMenu_Root::AllocateFunctions
void Asura_GUIMenu_Root::AllocateFunctions()
{
    if (m_pxFunctions == NULL) {
        m_pxFunctions = new Asura_GUIMenu_Root_Functions;
        m_pxFunctions->m_uPopulationIndex = 0u;
        m_pxFunctions->m_uVisibilityIndex = 0u;
        m_pxFunctions->m_bPopulationResult = false;
    }
} // pdbx: the closing brace's line entry is line 5025
// pdbx: overlap: the first line entry of Asura_GUIMenu_Root::GetPopulationFunction is line 5028, but line 5026 is the first free one
// match: 0x00FB0870
// Asura_GUIMenu_Root::GetPopulationFunction
Asura_GUIMenu_ConsoleCmd *Asura_GUIMenu_Root::GetPopulationFunction()
{
    if (m_pxFunctions == NULL) {
        return NULL;
    }
    return &m_pxFunctions->m_xPopulationFunction;
} // pdbx: the closing brace's line entry is line 5035
// pdbx: overlap: the first line entry of Asura_GUIMenu_Root::GetVisibilityFunction is line 5038, but line 5036 is the first free one
// match: 0x00FB08D0
// Asura_GUIMenu_Root::GetVisibilityFunction
Asura_GUIMenu_ConsoleCmd *Asura_GUIMenu_Root::GetVisibilityFunction()
{
    if (m_pxFunctions == NULL) {
        return NULL;
    }
    return &m_pxFunctions->m_xVisibilityFunction;
} // pdbx: the closing brace's line entry is line 5045
// pdbx: overlap: the first line entry of Asura_GUIMenu_Root::GetPopulationIndex is line 5048, but line 5046 is the first free one
// match: 0x00FB0930
// Asura_GUIMenu_Root::GetPopulationIndex
unsigned int Asura_GUIMenu_Root::GetPopulationIndex()
{
    if (m_pxFunctions == NULL) {
        return 0u;
    }
    return m_pxFunctions->m_uPopulationIndex;
} // pdbx: the closing brace's line entry is line 5055
// pdbx: overlap: the first line entry of Asura_GUIMenu_Root::GetVisibilityIndex is line 5058, but line 5056 is the first free one
// match: 0x00FB0990
// Asura_GUIMenu_Root::GetVisibilityIndex
unsigned int Asura_GUIMenu_Root::GetVisibilityIndex()
{
    if (m_pxFunctions == NULL) {
        return 0u;
    }
    return m_pxFunctions->m_uVisibilityIndex;
} // pdbx: the closing brace's line entry is line 5065
// pdbx: overlap: the first line entry of Asura_GUIMenu_Root::SetPopulationIndex is line 5068, but line 5066 is the first free one
// match: 0x00FB09F0
// Asura_GUIMenu_Root::SetPopulationIndex
void Asura_GUIMenu_Root::SetPopulationIndex(unsigned int uIndex)
{
    if (m_pxFunctions == NULL) {
        return;
    }
    m_pxFunctions->m_uPopulationIndex = uIndex;
} // pdbx: the closing brace's line entry is line 5075
// pdbx: overlap: the first line entry of Asura_GUIMenu_Root::SetVisibilityIndex is line 5078, but line 5076 is the first free one
// match: 0x00FB0A50
// Asura_GUIMenu_Root::SetVisibilityIndex
void Asura_GUIMenu_Root::SetVisibilityIndex(unsigned int uIndex)
{
    if (m_pxFunctions == NULL) {
        return;
    }
    m_pxFunctions->m_uVisibilityIndex = uIndex;
} // pdbx: the closing brace's line entry is line 5085
// pdbx: overlap: the first line entry of Asura_GUIMenu_Root::GetPopulationResult is line 5088, but line 5086 is the first free one
// match: 0x00FB0AB0
// Asura_GUIMenu_Root::GetPopulationResult
bool Asura_GUIMenu_Root::GetPopulationResult()
{
    if (m_pxFunctions == NULL) {
        return false;
    }
    return m_pxFunctions->m_bPopulationResult;
} // pdbx: the closing brace's line entry is line 5095
// pdbx: overlap: the first line entry of Asura_GUIMenu_Root::GetPageTurnLimitsRecursive is line 5098, but line 5096 is the first free one
// match: 0x00FB0B10
// Asura_GUIMenu_Root::GetPageTurnLimitsRecursive
void Asura_GUIMenu_Root::GetPageTurnLimitsRecursive(float &fMinX, float &fMaxX)
{
    unsigned short i;
    i = 0;
    for (; i < m_usContainerPartsCount; i = static_cast<unsigned short>(i + 1)) {
        if (m_ppxContainerParts[i] != NULL) {
            m_ppxContainerParts[i]->GetPageTurnLimitsRecursive(fMinX, fMaxX);
        }
    }
    if (m_bPageTurning) {
        fMinX = Asura_Maths::Min<float>(m_xUnscaledLocalBounds.MinX, fMinX);
        fMaxX = Asura_Maths::Max<float>(m_xUnscaledLocalBounds.MaxX, fMaxX);
    }
} // pdbx: the closing brace's line entry is line 5111

// pdbx: globals the PDB places in Asura_GUIMenu_Root.obj (their lines are not recorded):
//   0x01A2E8F8  Asura_GUIMenu_Root::ConvertOldStyleFlagsMappings g_axConvertRootStyleFlags[9];
//   0x01BAADE0  bool Asura_GUIMenu_Root::s_bVisibileFromCallback;
//   0x01BAADE4  Asura_GUIMenu_Root *Asura_GUIMenu_Root::s_pxPopulationObject;

// pdbx: functions the PDB places in Asura_GUIMenu_Root.obj whose lines are in other files (or that have none):
//   0x00FAF9D0  Asura_Bounding_Rectangle::GetBottomRight  c:\sourcecode\asura_root\asura\independent\core\asura_maths.h:1157
//   0x00FAEB10  Asura_GUIMenu_Animator::GetDelay  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_animator.h:331
//   0x00FA8010  Asura_GUIMenu_Animator::GetSequence  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_animator.h:348
//   0x00FAAE90  Asura_GUIMenu_Menu_Page::GetPageTurnOffset  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_menu_page.h:314
//   0x00FAE370  Asura_GUIMenu_Modifier::SetStateToModify  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_modifier.h:132
//   0x00FAE3C0  Asura_GUIMenu_Modifier::SetModifyType  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_modifier.h:138
//   0x00FAC480  Asura_GUIMenu_ToolComment::Asura_GUIMenu_ToolComment  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_root.h:209
//   0x00FAC4C0  Asura_GUIMenu_ToolComment::~Asura_GUIMenu_ToolComment  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_root.h:210
//   0x00FA6900  Asura_GUIMenu_Root::HandleMessage  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_root.h:496
//   0x00FA7430  Asura_GUIMenu_Root::SetFlags  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_root.h:585
//   0x00FA7A90  Asura_GUIMenu_Root::GetDisplayConditionCount  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_root.h:597
//   0x00FA6940  Asura_GUIMenu_Root::Whisper  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_root.h:692
//   0x00FB01C0  Asura_GUIMenu_Root::SetPosMode  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_root.h:805
//   0x00FAADC0  Asura_GUIMenu_Root::GetPosMode  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_root.h:806
//   0x00FAAE10  Asura_GUIMenu_Root::GetPosOrigin  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_root.h:807
//   0x00FA7480  Asura_GUIMenu_Root::GetScalingFlags  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_root.h:819
//   0x00FAAE50  Asura_GUIMenu_Root::ShouldApplyPageTurnOffset  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_root.h:852
//   0x00FACDC0  Asura_GUIMenu_Widget_ListBox::SetCarousel  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_widget_listbox.h:343
//   0x00FA6810  Asura_RGBA::FromUIntRGBA  c:\sourcecode\asura_root\asura\independent\rendering\asura_colour.h:181
//   0x00FAEB50  Asura_Maths::Max<float>  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:57
//   0x00FB0C10  Asura_Maths::Min<float>  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:63
//   0x00FAA070  Asura_Maths::Abs  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:68
//   0x00FAFA40  Asura_Vector_2::operator!=  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:504
//   0x00FAFAD0  Asura_Bounding_Rectangle::Set  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:1417
//   0x00FA6980  Asura_GUIMenu_Root::`scalar deleting destructor'  (no line entries)
//   0x00FA6DF0  Asura_GUIMenu_Modifier::`scalar deleting destructor'  (no line entries)
//   0x00FA6E60  Asura_GUIMenu_Animator::`scalar deleting destructor'  (no line entries)
//   0x00FA6ED0  Asura_GUIMenu_Trigger_Collection::`scalar deleting destructor'  (no line entries)
//   0x00FA6F40  Asura_GUIMenu_Root_Functions::`scalar deleting destructor'  (no line entries)
//   0x00FA6FB0  Asura_GUIMenu_Root_Functions::~Asura_GUIMenu_Root_Functions  (no line entries)
//   0x00FB0810  Asura_GUIMenu_Root_Functions::Asura_GUIMenu_Root_Functions  (no line entries)
