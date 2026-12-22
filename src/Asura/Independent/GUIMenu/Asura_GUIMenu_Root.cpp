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

// data: 0x01A2E8F8
Asura_GUIMenu_Root::ConvertOldStyleFlagsMappings g_axConvertRootStyleFlags[9] = {
    { 1, Asura_GUIMenu_Root::ASURA_GUIMENU_STYLE_FLAG_POSITION },
    { 2, Asura_GUIMenu_Root::ASURA_GUIMENU_STYLE_FLAG_COLOUR },
    { 4, Asura_GUIMenu_Root::ASURA_GUIMENU_STYLE_FLAG_DISPLAY_CONDITIONS },
    { 8, Asura_GUIMenu_Root::ASURA_GUIMENU_STYLE_FLAG_TRANSLUCENCY },
    { 16, Asura_GUIMenu_Root::ASURA_GUIMENU_STYLE_FLAG_FLAGS },
    { 32, Asura_GUIMenu_Root::ASURA_GUIMENU_STYLE_FLAG_ANCHOR },
    { 64, Asura_GUIMenu_Root::ASURA_GUIMENU_STYLE_FLAG_SCALING },
    { 128, Asura_GUIMenu_Root::ASURA_GUIMENU_STYLE_FLAG_PLATFORMS },
    { 0, Asura_GUIMenu_Root::ASURA_GUIMENU_STYLE_MAX_FLAGS },
};

// data: 0x01BAADE0
bool Asura_GUIMenu_Root::s_bVisibileFromCallback;

// data: 0x01BAADE4
Asura_GUIMenu_Root *Asura_GUIMenu_Root::s_pxPopulationObject;





































































































































































































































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
    SetFlags(pxSource->GetFlags());
    SetColour(pxSource->GetColour());
    SetTranslucencyMode(pxSource->GetTranslucencyMode());

    m_xDisplayConditions.Copy(&pxSource->m_xDisplayConditions);

    CopyModifiers(*pxSource);
    CopyAnimators(*pxSource);

    m_aePosMode[0] = pxSource->m_aePosMode[0];
    m_aePosMode[1] = pxSource->m_aePosMode[1];
    m_xPosOrigin = pxSource->m_xPosOrigin;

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
}
// match: 0x00FA74C0
void Asura_GUIMenu_Root::CopySpecial(const Asura_GUIMenu_Root *pxSource, Asura_GUIMenu_Root::Copy_Special eCopyType)
{
    unsigned int i;

    if (eCopyType == COPY_ANIMATORS) {


        if (m_ppxAnimators != NULL) {

            for (i = 0; i < m_ucAnimatorCount; i++) {

                delete m_ppxAnimators[i];
                m_ppxAnimators[i] = NULL;
            }
            m_ucAnimatorCount = 0;
        }

        CopyAnimators(*pxSource);
    }
    else if (eCopyType == COPY_MODIFIERS) {

        if (m_ppxModifiers != NULL) {

            for (i = 0; i < m_ucModifierCount; i++) {

                delete m_ppxModifiers[i];
                m_ppxModifiers[i] = NULL;
            }
            m_ucModifierCount = 0;
        }

        CopyModifiers(*pxSource);
    }
    else if (eCopyType == COPY_DISP_CONDS) {

        m_xDisplayConditions.Copy(&pxSource->m_xDisplayConditions);
    }
    else if (eCopyType == COPY_POSITIONS) {


        SetUnscaledLocalBounds(pxSource->GetUnscaledLocalBounds());
        m_xScaledWorldBounds = pxSource->GetScaledWorldBounds();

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
        m_xPosOrigin = pxSource->m_xPosOrigin;

        SetScalingFlags(pxSource->GetScalingFlags());
    }
    else if (eCopyType == COPY_MAIN) {


        SetColour(pxSource->GetColour());
        SetTranslucencyMode(pxSource->GetTranslucencyMode());
    }
    else if (eCopyType == COPY_TRIGGERS) {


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
}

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
}
// match: 0x00FA7BE0
// Asura_GUIMenu_Root::SetRenderingDisabledFlag
void Asura_GUIMenu_Root::SetRenderingDisabledFlag(bool bDisableRendering, bool bNoAnims)
{
    if (bNoAnims) {

        ChangeFlag(256, bDisableRendering);

    }

    else if ((IsRenderingDisabled() || m_fHideTimer > 0.0f) && !bDisableRendering) {

        m_fHideTimer = 0.0f;


        ProcessTriggerEvent(Asura_GUIMenu_Trigger::EXIT_HIDE, true);
        ChangeFlag(256, false);
    }
    else if (!IsRenderingDisabled() && bDisableRendering && 0.0f >= m_fHideTimer) {



        m_fHideTimer = GetTriggerAnimationDuration(Asura_GUIMenu_Trigger::ENTER_HIDE);
        ProcessTriggerEvent(Asura_GUIMenu_Trigger::ENTER_HIDE, true);

        if (0.0f >= m_fHideTimer) {


            ChangeFlag(256, true);
        }
    }

}


// match: 0x00FA7D90
void Asura_GUIMenu_Root::InitialiseHideAnimations()
{
    bool bShouldBeHiddenByConditionVar = m_xDisplayConditions.IsConditionMet() == false;
    if (bShouldBeHiddenByConditionVar != IsHiddenByConditionVar()) {

        SetHiddenByConditionVar(bShouldBeHiddenByConditionVar);
        SetRenderingDisabledFlag(bShouldBeHiddenByConditionVar, false);
    }


    if (IsHiddenByConditionVar() == true) {

        m_fHideTimer = 0.0f;
        ChangeFlag(256, true);


        for (unsigned int u = 0; u < m_ucAnimatorCount; u++) {


            if (!m_ppxAnimators[u]->IsLooping()) {

                if (m_ppxAnimators[u]->GetSequence()) {

                    const Asura_GUIMenu_Trigger_Collection *pxTriggers = m_ppxAnimators[u]->GetSequence()->GetTriggerCollection();

                    const Asura_GUIMenu_Trigger *pxTrigger = pxTriggers->GetConstTrigger(Asura_GUIMenu_Trigger::ENTER_HIDE);

                    if (pxTrigger) {

                        if (pxTrigger->IsActionSet(Asura_GUIMenu_Trigger::PLAY_ANIMATION_FORWARD) == true) {

                            m_ppxAnimators[u]->ProcessTriggerEvent(Asura_GUIMenu_Trigger::ENTER_HIDE);
                            m_ppxAnimators[u]->Finish();
                        }
                        else if (pxTrigger->IsActionSet(Asura_GUIMenu_Trigger::PLAY_ANIMATION_BACKWARD) == true) {

                            m_ppxAnimators[u]->ProcessTriggerEvent(Asura_GUIMenu_Trigger::ENTER_HIDE);
                            m_ppxAnimators[u]->Start();
                        }
                    }
                }
            }
        }
    }
    unsigned int i;

    if (m_ppxContainerParts != NULL) {

        for (i = 0; i < m_usContainerPartsCount; i++) {

            m_ppxContainerParts[i]->InitialiseHideAnimations();
        }
    }
}
// match: 0x00FA8050
void Asura_GUIMenu_Root::VisibilityCallback(const wchar_t *wszOutput)
{
    if (wszOutput && wszOutput[0] == L'1') {

        Asura_GUIMenu_Root::s_bVisibileFromCallback = true;
    }
    else if (wszOutput && wszOutput[0] == L'0') {

        Asura_GUIMenu_Root::s_bVisibileFromCallback = false;
    }
    else {

        ASURA_ASSERT(0, "unhandled data from visibility command");
    }
}
// match: 0x00FA8130
bool Asura_GUIMenu_Root::IsParentPageTransitioningOut() const
{

    Asura_GUIMenu_Menu_Page *pxPage = FindOwnerMenu();

    if (pxPage) {

        unsigned int uPageState = pxPage->GetState();


        if (uPageState == 0x100000 || uPageState == 0x40000) {

            return true;
        }
    }

    return false;
}
// match: 0x00FA81C0
bool Asura_GUIMenu_Root::UpdateHiddenByConditionVar(bool bSetRenderingDisabledFlag)
{

    if (IsParentPageTransitioningOut() == true) {

        return false;
    }


    bool bShouldBeHiddenByConditionVar = m_xDisplayConditions.IsConditionMet() == false;

    if (m_pxFunctions && !m_pxFunctions->m_xVisibilityFunction.IsBlank()) {





        char acBuffer[12];
        const char *szCommand;

        if (m_pxFunctions->m_xVisibilityFunction.m_xConsoleCmdArgs.IsBlank()) {

            Asura_PrintfToBfr(acBuffer, "%u", 12, true, m_pxFunctions->m_uVisibilityIndex);
            szCommand = acBuffer;
        }
        else {

            szCommand = m_pxFunctions->m_xVisibilityFunction.m_xConsoleCmdArgs.GetString();
        }

        Asura_GUIMenu_Root::s_bVisibileFromCallback = false;



        Asura_GUIMenu_Root::s_pxPopulationObject = this;

        if (m_pxFunctions->m_xVisibilityFunction.Execute(szCommand, Asura_GUIMenu_Root::VisibilityCallback) == true) {

            bShouldBeHiddenByConditionVar |= !Asura_GUIMenu_Root::s_bVisibileFromCallback;
        }
        else {

            Asura_GUIMenu_Root::s_bVisibileFromCallback = false;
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
            }
            else {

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


            unsigned int uNewlyTriggered = ~m_uConditionsTriggered & uConditionsThisFrame;
            if (uNewlyTriggered) {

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


    if (!IsHiddenByConditionVar()) {

        if (m_ppxContainerParts != NULL) {

            for (unsigned int u = 0; u < m_usContainerPartsCount; u++) {

                m_ppxContainerParts[u]->Update(fElapsedTime);
            }
        }
    }
}

// match: 0x00FA8830
// Asura_GUIMenu_Root::GetUnscaledLocalPos
Asura_Vector_2 Asura_GUIMenu_Root::GetUnscaledLocalPos() const
{
    return m_xUnscaledLocalBounds.GetTopLeft();
}

// match: 0x00FA8890
// Asura_GUIMenu_Root::SetUnscaledLocalPos
void Asura_GUIMenu_Root::SetUnscaledLocalPos(const Asura_Vector_2 &xPos)
{
    m_xUnscaledLocalBounds.Displace(xPos - m_xUnscaledLocalBounds.GetTopLeft());
}

// match: 0x00FA8910
// Asura_GUIMenu_Root::GetScaledWorldPos
Asura_Vector_2 Asura_GUIMenu_Root::GetScaledWorldPos() const
{
    return m_xScaledWorldBounds.GetTopLeft();
}

// match: 0x00FA8970
// Asura_GUIMenu_Root::FindSelectableWidgetAtPos
Asura_GUIMenu_Widget_Base *Asura_GUIMenu_Root::FindSelectableWidgetAtPos(const Asura_Vector_2 &xPos)
{




    for (int i = m_usContainerPartsCount - 1; i >= 0; i--) {

        Asura_GUIMenu_Widget_Base *pxWidget = m_ppxContainerParts[i]->FindSelectableWidgetAtPos(xPos);
        if (pxWidget) {





            return pxWidget;
        }

    }
    return NULL;
}
// match: 0x00FA8A30
bool Asura_GUIMenu_Root::PageTurnElementExistsAtPos(const Asura_Vector_2 &xPos)
{
    if (m_bPageTurning && ContainsPos(xPos)) {

        return true;
    }
    for (int i = m_usContainerPartsCount - 1; i >= 0; i--) {

        if (m_ppxContainerParts[i] && m_ppxContainerParts[i]->PageTurnElementExistsAtPos(xPos)) {

            return true;
        }
    }
    return false;
}


// match: 0x00FA8B20
bool Asura_GUIMenu_Root::ContainsPos(const Asura_Vector_2 &xPos) const
{
    return m_xScaledWorldBounds.Contains(xPos);
}
// match: 0x00FA8B80
bool Asura_GUIMenu_Root::GetCropRectForChildren(Asura_Bounding_Rectangle &xBounds) const
{
    if (m_pxParent != NULL) {
        return m_pxParent->GetCropRectForChildren(xBounds);
    }
    return false;
}






// match: 0x00FA8C10
// Asura_GUIMenu_Root::GetColour
const Asura_RGBA &Asura_GUIMenu_Root::GetColour() const
{
    return m_xColour;
}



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
    ASURA_ASSERT(pxColour != NULL, "Asura_GUIMenu_Root::SetColour - Asura_RGBA* pxColour == NULL");
    SetColour(pxColour->m_fR, pxColour->m_fG, pxColour->m_fB, pxColour->m_fA);
}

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
    if (bTF) {

        m_uFlags |= uNewFlag;

    } else {

        m_uFlags &= 0xFFFFFFFF - uNewFlag;
    }
}


// match: 0x00FA8FD0
bool Asura_GUIMenu_Root::GetFlag(unsigned int uFlag) const
{
    return (m_uFlags & uFlag) != 0;
}

// match: 0x00FA9020
// Asura_GUIMenu_Root::GetFlags
unsigned int Asura_GUIMenu_Root::GetFlags() const
{
    return m_uFlags;
}

// match: 0x00FA9060
// Asura_GUIMenu_Root::ToggleFlag
void Asura_GUIMenu_Root::ToggleFlag(unsigned int uFlag)
{
    m_uFlags = m_uFlags ^ uFlag;
}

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
// match: 0x00FA91F0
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
    ASURA_ASSERT(false, "should be handled by derived class");
}


// match: 0x00FA9700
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
}




// match: 0x00FA97F0
// Asura_GUIMenu_Root::AddToThisContainer
bool Asura_GUIMenu_Root::AddToThisContainer(Asura_GUIMenu_Root *pxObject)
{
    bool bRet = false;

    ASURA_ASSERT(pxObject != NULL, "Asura_GUIMenu_Root::AddToThisContainer - Asura_GUIMenu_Root* pxObject == NULL");


    CheckAndExpandContainerIfNecessary();


    if (m_usContainerPartsCount < m_usMaxContainerPartsCount) {

        m_ppxContainerParts[m_usContainerPartsCount++] = pxObject;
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
    unsigned int i;
    bool bCopy = false;

    for (i = 0; i < m_usContainerPartsCount; i++) {


        if (m_ppxContainerParts[i] == pxObject) {

            m_ppxContainerParts[i] = NULL;
            bCopy = true;
            continue;
        }

        if (bCopy == true) {

            m_ppxContainerParts[i - 1] = m_ppxContainerParts[i];
        }
    }

    if (bCopy == true) {
        m_usContainerPartsCount--;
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

// match: 0x00FAA0D0
// Asura_GUIMenu_Root::SetScaledWorldBounds
void Asura_GUIMenu_Root::SetScaledWorldBounds(const Asura_Bounding_Rectangle &xBounds)
{
    if (Asura_GUIMenu_System::HasVirtualResolution()) {

        Asura_Bounding_Rectangle xScaledBounds = xBounds;
        xScaledBounds.MinX /= Asura_GUIMenu_System::GetVirtualScreenScale().x;
        xScaledBounds.MaxX /= Asura_GUIMenu_System::GetVirtualScreenScale().x;
        xScaledBounds.MinY /= Asura_GUIMenu_System::GetVirtualScreenScale().y;
        xScaledBounds.MaxY /= Asura_GUIMenu_System::GetVirtualScreenScale().y;
        Resize(xScaledBounds);

    } else {
        Resize(xBounds);
    }
}
// match: 0x00FAA230
// stop: incomplete: 2388 vs 2368 bytes (with the && assertf form)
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
    }
    else {

        pxParentMenu = FindOwnerMenu();
    }

    Asura_Vector_2 xPageTurnOffset(0.0f, 0.0f);

    Asura_Vector_2 xVirtualScale(1.0f, 1.0f);
    if (pxParentMenu) {

        if (pxParentMenu->HasVirtualSize()) {

            bHasVirtualSize = true;



            // guess: the relocation CRC needs one scope more before the first assert; which block it was is not known
            {
                xVirtualScale.x = pxParentMenu->GetVirtualSize().x / pxParentMenu->GetUnscaledLocalBounds().GetWidth();
                xVirtualScale.y = pxParentMenu->GetVirtualSize().y / pxParentMenu->GetUnscaledLocalBounds().GetHeight();
            }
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
            xAnchor.x += pxChild->GetPosOrigin().x * xChildQuad.GetWidth();
            xAnchor.y += pxChild->GetPosOrigin().y * xChildQuad.GetHeight();
            xChildQuad.Displace(Asura_Maths::ZeroVector2 - xAnchor);

            for (unsigned int uAxis = 0; uAxis < 2; uAxis++) {

                switch (pxChild->GetPosMode(uAxis)) {

                default:
                    {
                        ASURA_ASSERT(0, "unhandled guimenu pos mode");
                    }

                case POS_NORMAL:
                    {
                        break;
                    }
                case POS_CENTRE:
                    {
                        xAnchor[uAxis] += (xBounds.GetDimension()[uAxis] - m_xUnscaledLocalBounds.GetDimension()[uAxis] * xVirtualScale[uAxis]) * 0.5f;
                        break;
                    }
                case POS_FAR:
                    {
                        xAnchor[uAxis] += xBounds.GetDimension()[uAxis] - m_xUnscaledLocalBounds.GetDimension()[uAxis] * xVirtualScale[uAxis];
                        break;
                    }
                case POS_RELATIVE:
                    {
                        xAnchor[uAxis] *= xParentScale[uAxis];
                        break;
                    }
                case POS_RELATIVE_ALTAXIS:
                    {
                        xAnchor[uAxis] *= xParentScale[1 - uAxis];
                        break;
                    }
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




// match: 0x00FAAED0
bool Asura_GUIMenu_Root::IsChildObjectBeingScaled()
{
    unsigned int u;
    bool bRetValue = false;

    Asura_GUIMenu_Root *pxChildRoot = NULL;
    Asura_GUIMenu_Element_Base *pxChildElement = NULL;


    for (u = 0; u < m_usContainerPartsCount; u++) {

        pxChildRoot = m_ppxContainerParts[u];

        bRetValue = m_ppxContainerParts[u]->IsChildObjectBeingScaled();
        if (!bRetValue) {


            if (pxChildRoot->GetType() >= 1000 && pxChildRoot->GetType() <= 1999) {

                pxChildElement = static_cast<Asura_GUIMenu_Element_Base *>(pxChildRoot);

                if (pxChildElement->GetScalingFlags()) {

                    bRetValue = true;
                    break;
                }
            }

        } else {

            break;
        }
    }

    return bRetValue;
}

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

// match: 0x00FAB170
// Asura_GUIMenu_Root::RenderDebugBounds
void Asura_GUIMenu_Root::RenderDebugBounds(unsigned int uColor)
{
    Asura_Render::Render2DLine(m_xScaledWorldBounds.MinX, m_xScaledWorldBounds.MinY, m_xScaledWorldBounds.MaxX, m_xScaledWorldBounds.MinY, uColor);
    Asura_Render::Render2DLine(m_xScaledWorldBounds.MaxX, m_xScaledWorldBounds.MinY, m_xScaledWorldBounds.MaxX, m_xScaledWorldBounds.MaxY, uColor);
    Asura_Render::Render2DLine(m_xScaledWorldBounds.MinX, m_xScaledWorldBounds.MaxY, m_xScaledWorldBounds.MaxX, m_xScaledWorldBounds.MaxY, uColor);
    Asura_Render::Render2DLine(m_xScaledWorldBounds.MinX, m_xScaledWorldBounds.MinY, m_xScaledWorldBounds.MinX, m_xScaledWorldBounds.MaxY, uColor);
}







































































































































































































































































































































































































































































































































































// match: 0x00FAB2C0
void Asura_GUIMenu_Root::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_GUIMenu_Root *pxParentObject, unsigned int uChunkVersion)
{
    const unsigned int uLocalChunkVersion = ReadVersionNumber(xStream);

    if (CheckVersionNumber(uLocalChunkVersion, ASURA_GUIMENU_CHUNK_TYPE_ROOT, xStream.GetFileHandle()))
    {
        SetParentObject(pxParentObject);

        char acName[256];
        xStream.ReadString(acName, 256);
        SetName(acName);


        xStream >> m_xColour.m_fR;
        xStream >> m_xColour.m_fG;
        xStream >> m_xColour.m_fB;
        xStream >> m_xColour.m_fA;

        if (uLocalChunkVersion >= 20)
        {
            xStream >> m_xUnscaledLocalBounds.MinX;
            xStream >> m_xUnscaledLocalBounds.MaxX;
            xStream >> m_xUnscaledLocalBounds.MinY;
            xStream >> m_xUnscaledLocalBounds.MaxY;
        }
        else
        {
            Asura_Vector_2 xLocalPos;
            float fTemp;
            xStream >> xLocalPos.x;
            xStream >> xLocalPos.y;
            xStream >> fTemp;
            m_xUnscaledLocalBounds.Displace(xLocalPos);
        }


        xStream >> m_uHashID;


        xStream >> m_uFlags;


        if (uLocalChunkVersion <= 6)
        {
            if (m_uFlags & 32)
            {
                m_uFlags |= 1024;
            }
        }

        int iDisplayConditionThreshold = 0;
        unsigned int uDisplayCondition = 0;


        if (uLocalChunkVersion == 0)
        {
            xStream >> iDisplayConditionThreshold;
            xStream >> uDisplayCondition;
        }
        else
        {

            if (uLocalChunkVersion <= 22)
            {
                unsigned int uInternalDisplayConditionCount = 0;
                xStream >> uInternalDisplayConditionCount;

                ASURA_ASSERT(uInternalDisplayConditionCount <= ASURA_GUIMENU_MAX_DISPLAY_CONDITIONS, "Asura_GUIMenu_Root::ReadFromChunkStream - Display condition count is bigger than the storage array.");

                for (unsigned int u = 0; u < uInternalDisplayConditionCount; u++)
                {
                    xStream >> iDisplayConditionThreshold;
                    xStream >> uDisplayCondition;
                }
            }
        }


        unsigned int uTransMode = 0;

        xStream >> uTransMode;
        m_eTranslucencyMode = static_cast<ASURA_TRANSLUCENCY_MODE>(uTransMode);




        if (m_eTranslucencyMode == ASURA_TRANSLUCENCY_ADD)
        {
            m_eTranslucencyMode = ASURA_TRANSLUCENCY_GLOWING;
        }




        if (uLocalChunkVersion >= 2 && uLocalChunkVersion < 9)
        {
            unsigned int uHashInheritanceID;
            unsigned int uInheritanceFlags;
            xStream >> uHashInheritanceID;
            xStream >> uInheritanceFlags;
        }




        if (uLocalChunkVersion <= 21)
        {
            if (uLocalChunkVersion >= 3)
            {
                unsigned int uStyleChildEditableDataFlags;
                unsigned int uToolsFlags;
                xStream >> uStyleChildEditableDataFlags;
                xStream >> uToolsFlags;
            }















            if (uLocalChunkVersion >= 4)
            {
                unsigned int uStyleHashID;
                unsigned int uStyleUseLocalFlags;
                xStream >> uStyleHashID;
                xStream >> uStyleUseLocalFlags;
            }
        }












        if (uLocalChunkVersion >= 22)
        {
            unsigned int uStyleHashID;
            unsigned int uToolsFlags;





            xStream >> uToolsFlags;
            xStream >> uStyleHashID;

            ReadStyleFragsFromChunckStream(xStream, uLocalChunkVersion);
        }






        if (uLocalChunkVersion >= 5)
        {
            if (uLocalChunkVersion >= 10)
            {
                m_xDisplayConditions.ReadFromChunkStream(xStream);
            }
            else
            {


                m_xDisplayConditions.m_uNumConditionVars = 1;
                m_xDisplayConditions.m_pxConditionVars = new Asura_GUIMenu_ConditionVar[1];
                m_xDisplayConditions.m_pxConditionVars->ReadFromChunkStream(xStream);
                if (m_xDisplayConditions.m_pxConditionVars->IsVarBlank() && m_xDisplayConditions.m_pxConditionVars->IsCmdBlank())
                {
                    delete[] m_xDisplayConditions.m_pxConditionVars;
                    m_xDisplayConditions.m_pxConditionVars = NULL;
                    m_xDisplayConditions.m_uNumConditionVars = 0;
                }
            }
        }

        if (uLocalChunkVersion >= 6)
        {
            unsigned char ucModifierCount;
            if (uLocalChunkVersion <= 17)
            {
                unsigned int uTempCount;
                xStream >> uTempCount;
                ucModifierCount = static_cast<unsigned char>(uTempCount);
            }
            else
            {
                xStream >> ucModifierCount;
            }

            if (ucModifierCount > 0)
            {


                AllocateModifierArraySpace(ucModifierCount);

                for (unsigned char u = 0; u < ucModifierCount; u++)
                {
                    m_ppxModifiers[u] = new Asura_GUIMenu_Modifier;
                    m_ppxModifiers[u]->ReadFromChunkStream(xStream);
                }

                m_ucModifierCount = ucModifierCount;
            }
        }

        if (uLocalChunkVersion >= 8)
        {
            unsigned char ucAnimatorCount;
            if (uLocalChunkVersion <= 17)
            {
                unsigned int uTempCount;
                xStream >> uTempCount;
                ucAnimatorCount = static_cast<unsigned char>(uTempCount);
            }
            else
            {
                xStream >> ucAnimatorCount;
            }

            if (ucAnimatorCount > 0)
            {


                AllocateAnimatorArraySpace(ucAnimatorCount);

                for (unsigned char u = 0; u < ucAnimatorCount; u++)
                {
                    m_ppxAnimators[u] = new Asura_GUIMenu_Animator;
                    m_ppxAnimators[u]->ReadFromChunkStream(xStream);
                }

                m_ucAnimatorCount = ucAnimatorCount;
            }

































            char acComment[1024];
            if (uLocalChunkVersion == 12)
            {
                xStream.ReadString(acComment, 1024);
                xStream.ReadString(acName, 256);
            }








            if (uLocalChunkVersion >= 13)
            {
                unsigned int uNumComments;

                xStream >> uNumComments;

                for (unsigned int u = 0; u < uNumComments; u++)
                {





                    Asura_GUIMenu_ToolComment xTemp;
                    xTemp.ReadFromChunkStream(xStream);

                }
            }

            if (uLocalChunkVersion == 14)
            {


                const unsigned int uAnchor_Left = 1;
                const unsigned int uAnchor_Right = 2;
                const unsigned int uAnchor_Top = 4;
                const unsigned int uAnchor_Bottom = 8;


                unsigned int uTemp;
                xStream >> uTemp;
                xStream >> uTemp;

                if (m_uFlags & 32768)
                {
                    if (uTemp & (uAnchor_Left | uAnchor_Right))
                    {
                        m_aePosMode[0] = POS_CENTRE;
                    }
                    else if (uTemp & uAnchor_Right)
                    {
                        m_aePosMode[0] = POS_FAR;
                    }

                    if (uTemp & (uAnchor_Top | uAnchor_Bottom))
                    {
                        m_aePosMode[1] = POS_CENTRE;
                    }
                    else if (uTemp & uAnchor_Bottom)
                    {
                        m_aePosMode[1] = POS_FAR;
                    }
                }
            }

            if (uLocalChunkVersion >= 15)
            {
                unsigned int uTemp;
                xStream >> uTemp;
                m_aePosMode[0] = static_cast<Asura_GUIMenu_Anchoring_Flag>(uTemp);
                xStream >> uTemp;
                m_aePosMode[1] = static_cast<Asura_GUIMenu_Anchoring_Flag>(uTemp);
                xStream >> m_xPosOrigin;
            }
            else
            {
                if (GetFlag(16384))
                {
                    m_aePosMode[0] = POS_RELATIVE;
                    m_aePosMode[1] = POS_RELATIVE;
                }
            }
        }
    }

    if (pxParentObject != NULL)
    {
        pxParentObject->AddToThisContainer(this);
    }

    if (uLocalChunkVersion < 15)
    {
        ChangeFlag(16384, false);
    }





































    if (uLocalChunkVersion >= 16)
    {
        if (uLocalChunkVersion <= 22)
        {
            unsigned int uScalingFlags = 0;
            xStream >> uScalingFlags;

            m_ucScalingFlags = static_cast<unsigned char>(uScalingFlags);
        }
        else
        {
            xStream >> m_ucScalingFlags;
        }

        if (uLocalChunkVersion < 20)
        {





            if (uLocalChunkVersion > 16 || (GetScalingFlags() & 0x10))
            {
                if (GetScalingFlag(ASURA_GUIMENU_ELEMENT_FLAG_SCALE_DIMENSION_X_TO_PARENTX))
                {
                    m_aePosMode[0] = POS_RELATIVE;
                }
                else if (GetScalingFlag(ASURA_GUIMENU_ELEMENT_FLAG_SCALE_DIMENSION_X_TO_PARENTY))
                {
                    m_aePosMode[0] = POS_RELATIVE_ALTAXIS;
                }

                if (GetScalingFlag(ASURA_GUIMENU_ELEMENT_FLAG_SCALE_DIMENSION_Y_TO_PARENTY))
                {
                    m_aePosMode[1] = POS_RELATIVE;
                }
                else if (GetScalingFlag(ASURA_GUIMENU_ELEMENT_FLAG_SCALE_DIMENSION_Y_TO_PARENTX))
                {
                    m_aePosMode[1] = POS_RELATIVE_ALTAXIS;
                }
            }







            SetScalingFlags(GetScalingFlags() & 0xFFFFFF0F);
        }
    }

    if (uLocalChunkVersion >= 19)
    {



        xStream.Skip(4);
    }


    if (uLocalChunkVersion >= 21)
    {

        bool bHasTriggers = false;
        xStream >> bHasTriggers;

        if (bHasTriggers == true)
        {
            if (m_pxTriggers == NULL)
            {
                m_pxTriggers = new Asura_GUIMenu_Trigger_Collection;
            }
            if (m_pxTriggers != NULL)
            {
                m_pxTriggers->ReadFromChunkStream(xStream);
            }
        }
    }

    if (uLocalChunkVersion >= 24)
    {
        bool bHasFunctions = false;

        xStream >> bHasFunctions;

        if (bHasFunctions == true)
        {
            AllocateFunctions();

            m_pxFunctions->m_xPopulationFunction.ReadFromChunkStream(xStream);
            m_pxFunctions->m_xVisibilityFunction.ReadFromChunkStream(xStream);

            xStream >> m_pxFunctions->m_uPopulationIndex;
            xStream >> m_pxFunctions->m_uVisibilityIndex;
        }
    }

    if (uLocalChunkVersion >= 27)
    {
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











        // evidence: target ucIgnore is scope ?9 (ours ?8 without this block); relocation CRC requires it

        {

        ASURA_ASSERTF(false, "Unrecognised GUI Menu ROOT chunk version '%u'", uChunkVersion);

        }





    }
    return bRet;
}
// match: 0x00FAC7A0
bool Asura_GUIMenu_Root::ReadAllChildObjects(Asura_Chunk_Stream &xStream, Asura_GUIMenu_Root *pxParent)
{
    unsigned int uContainerCount;

    xStream >> uContainerCount;

    AllocateContainerArraySpace(static_cast<unsigned short>(uContainerCount));

    for (unsigned int u = 0; u < uContainerCount; u++) {

        ReadChildObject(xStream, pxParent);
    }

    return true;
}
// match: 0x00FAC890
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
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
    unsigned int uCurrentVersion = 0xFFFFFFFF;

    switch (eType) {

    case ASURA_GUIMENU_TYPEID_MENUPAGE:
        uCurrentVersion = 15;
        break;

    case ASURA_GUIMENU_TYPEID_ELEMENT_IMAGE:
        uCurrentVersion = 5;
        break;

    case ASURA_GUIMENU_TYPEID_ELEMENT_TEXT:
        uCurrentVersion = 12;
        break;

    case ASURA_GUIMENU_TYPEID_ELEMENT_PATH:
        uCurrentVersion = 1;
        break;

    case ASURA_GUIMENU_TYPEID_ELEMENT_ANIMATION:
        uCurrentVersion = 5;
        break;

    case ASURA_GUIMENU_TYPEID_ELEMENT_STATUSTEXT:
        uCurrentVersion = 5;
        break;

    case ASURA_GUIMENU_TYPEID_ELEMENT_FMV:
        uCurrentVersion = 1;
        break;

    case ASURA_GUIMENU_TYPEID_ELEMENT_CUSTOM:
        uCurrentVersion = 0;
        break;

    case ASURA_GUIMENU_TYPEID_WIDGET_BUTTON:
        uCurrentVersion = 5;
        break;

    case ASURA_GUIMENU_TYPEID_WIDGET_CHECKBOX:
        uCurrentVersion = 2;
        break;

    case ASURA_GUIMENU_TYPEID_WIDGET_SLIDER:
        uCurrentVersion = 3;
        break;

    case ASURA_GUIMENU_TYPEID_WIDGET_TEXTBOX:
        uCurrentVersion = 6;
        break;

    case ASURA_GUIMENU_TYPEID_WIDGET_TEXTLISTBOX:
        uCurrentVersion = 10;
        break;

    case ASURA_GUIMENU_TYPEID_WIDGET_GROUP:
        uCurrentVersion = 2;
        break;

    case ASURA_GUIMENU_TYPEID_WIDGET_ANIMATINGIMAGE:
        uCurrentVersion = 0;
        break;

    case ASURA_GUIMENU_TYPEID_WIDGET_PROGRESSBAR:
        uCurrentVersion = 1;
        break;

    case ASURA_GUIMENU_TYPEID_WIDGET_NUMERIC:
        uCurrentVersion = 4;
        break;

    case ASURA_GUIMENU_TYPEID_WIDGET_DROPDOWN:
        uCurrentVersion = 1;
        break;

    case ASURA_GUIMENU_TYPEID_WIDGET_GRID:
        uCurrentVersion = 1;
        break;

    case ASURA_GUIMENU_CHUNK_TYPE_ROOT:
        uCurrentVersion = 27;
        break;

    case ASURA_GUIMENU_CHUNK_TYPE_ELEMENT_BASE:
        uCurrentVersion = 5;
        break;

    case ASURA_GUIMENU_CHUNK_TYPE_WIDGET_BASE:
        uCurrentVersion = 3;
        break;

    default:
        break;
    }

    return uCurrentVersion;
}
// match: 0x00FAD100
const char *Asura_GUIMenu_Root::GetTypeName(Asura_GUIMenu_Root::Asura_GUIMenu_Object_Type eType) const
{
    const char *pcRtn = NULL;

    switch (eType) {

    case ASURA_GUIMENU_TYPEID_MENUPAGE: pcRtn = "ASURA_GUIMENU_TYPEID_MENUPAGE"; break;
    case ASURA_GUIMENU_TYPEID_ELEMENT_IMAGE: pcRtn = "ASURA_GUIMENU_TYPEID_ELEMENT_IMAGE"; break;
    case ASURA_GUIMENU_TYPEID_ELEMENT_TEXT: pcRtn = "ASURA_GUIMENU_TYPEID_ELEMENT_TEXT"; break;
    case ASURA_GUIMENU_TYPEID_ELEMENT_PATH: pcRtn = "ASURA_GUIMENU_TYPEID_ELEMENT_PATH"; break;
    case ASURA_GUIMENU_TYPEID_ELEMENT_ANIMATION: pcRtn = "ASURA_GUIMENU_TYPEID_ELEMENT_ANIMATION"; break;
    case ASURA_GUIMENU_TYPEID_ELEMENT_STATUSTEXT: pcRtn = "ASURA_GUIMENU_TYPEID_ELEMENT_STATUSTEXT"; break;
    case ASURA_GUIMENU_TYPEID_ELEMENT_FMV: pcRtn = "ASURA_GUIMENU_TYPEID_ELEMENT_FMV"; break;
    case ASURA_GUIMENU_TYPEID_ELEMENT_CUSTOM: pcRtn = "ASURA_GUIMENU_TYPEID_ELEMENT_CUSTOM"; break;
    case ASURA_GUIMENU_TYPEID_WIDGET_BUTTON: pcRtn = "ASURA_GUIMENU_TYPEID_WIDGET_BUTTON"; break;
    case ASURA_GUIMENU_TYPEID_WIDGET_CHECKBOX: pcRtn = "ASURA_GUIMENU_TYPEID_WIDGET_CHECKBOX"; break;
    case ASURA_GUIMENU_TYPEID_WIDGET_SLIDER: pcRtn = "ASURA_GUIMENU_TYPEID_WIDGET_SLIDER"; break;
    case ASURA_GUIMENU_TYPEID_WIDGET_TEXTBOX: pcRtn = "ASURA_GUIMENU_TYPEID_WIDGET_TEXTBOX"; break;
    case ASURA_GUIMENU_TYPEID_WIDGET_TEXTLISTBOX: pcRtn = "ASURA_GUIMENU_TYPEID_WIDGET_TEXTLISTBOX"; break;
    case ASURA_GUIMENU_TYPEID_WIDGET_GROUP: pcRtn = "ASURA_GUIMENU_TYPEID_WIDGET_GROUP"; break;
    case ASURA_GUIMENU_TYPEID_WIDGET_ANIMATINGIMAGE: pcRtn = "ASURA_GUIMENU_TYPEID_WIDGET_ANIMATINGIMAGE"; break;
    case ASURA_GUIMENU_TYPEID_WIDGET_PROGRESSBAR: pcRtn = "ASURA_GUIMENU_TYPEID_WIDGET_PROGRESSBAR"; break;
    case ASURA_GUIMENU_TYPEID_WIDGET_NUMERIC: pcRtn = "ASURA_GUIMENU_TYPEID_WIDGET_NUMERIC"; break;
    case ASURA_GUIMENU_TYPEID_WIDGET_LISTBOX: pcRtn = "ASURA_GUIMENU_TYPEID_WIDGET_LISTBOX"; break;
    case ASURA_GUIMENU_TYPEID_WIDGET_LISTBOXENTRY: pcRtn = "ASURA_GUIMENU_TYPEID_WIDGET_LISTBOXENTRY"; break;
    case ASURA_GUIMENU_TYPEID_WIDGET_LISTVIEW: pcRtn = "ASURA_GUIMENU_TYPEID_WIDGET_LISTVIEW"; break;
    case ASURA_GUIMENU_TYPEID_WIDGET_DROPDOWN: pcRtn = "ASURA_GUIMENU_TYPEID_WIDGET_DROPDOWN"; break;
    case ASURA_GUIMENU_TYPEID_WIDGET_GRID: pcRtn = "ASURA_GUIMENU_TYPEID_WIDGET_GRID"; break;
    case ASURA_GUIMENU_CHUNK_TYPE_ROOT: pcRtn = "ASURA_GUIMENU_CHUNK_TYPE_ROOT"; break;
    case ASURA_GUIMENU_CHUNK_TYPE_ELEMENT_BASE: pcRtn = "ASURA_GUIMENU_CHUNK_TYPE_ELEMENT_BASE"; break;
    case ASURA_GUIMENU_CHUNK_TYPE_WIDGET_BASE: pcRtn = "ASURA_GUIMENU_CHUNK_TYPE_WIDGET_BASE"; break;

    default:
        pcRtn = "unknown";
        break;
    }

    return pcRtn;
}
// match: 0x00FAD420
void Asura_GUIMenu_Root::AllocateContainerArraySpace(unsigned short usMaxContainerCount)
{
    unsigned int u;

    ASURA_ASSERT(m_ppxContainerParts == NULL, "Asura_GUIMenu_Root::AllocateContainerArraySpace - container array is already allocated.  Ignoring new request.");

    if (usMaxContainerCount > 0 && m_ppxContainerParts == NULL) {

        m_usMaxContainerPartsCount = usMaxContainerCount;

        m_ppxContainerParts = new Asura_GUIMenu_Root *[m_usMaxContainerPartsCount];

        m_usContainerPartsCount = 0;

        for (u = 0; u < m_usMaxContainerPartsCount; u++) {

            m_ppxContainerParts[u] = NULL;
        }
    }
}


// match: 0x00FAD590
void Asura_GUIMenu_Root::ExpandContainerArraySpace()
{
    if (m_usContainerPartsCount == m_usMaxContainerPartsCount) {

        unsigned short usNewSize = static_cast<unsigned short>(m_usMaxContainerPartsCount + 5);

        Asura_GUIMenu_Root **ppxContainerParts = new Asura_GUIMenu_Root *[usNewSize];
        ASURA_ASSERT(ppxContainerParts != NULL, "Out of memory!");

        if (ppxContainerParts != NULL) {

            for (unsigned int u = 0; u < usNewSize; u++) {

                ppxContainerParts[u] = NULL;
            }


            if (m_ppxContainerParts != NULL) {

                Asura_Mem::Copy(ppxContainerParts, m_ppxContainerParts, m_usMaxContainerPartsCount * sizeof(Asura_GUIMenu_Root *));


                delete[] m_ppxContainerParts;
            }

            m_usMaxContainerPartsCount = usNewSize;


            m_ppxContainerParts = ppxContainerParts;
        }
    }
}



// match: 0x00FAD760
void Asura_GUIMenu_Root::AllocateModifierArraySpace(unsigned char ucMaxModifierCount)
{
    ASURA_ASSERT(m_ppxModifiers == NULL, "Asura_GUIMenu_Root::AllocateModifierArraySpace - Modifier array is already allocated.  Ignoring new request.");

    if (ucMaxModifierCount > 0 && m_ppxModifiers == NULL) {

        m_ucMaxModifierCount = ucMaxModifierCount;

        m_ppxModifiers = new Asura_GUIMenu_Modifier *[m_ucMaxModifierCount];

        m_ucModifierCount = 0;

        for (unsigned int u = 0; u < m_ucMaxModifierCount; u++) {

            m_ppxModifiers[u] = NULL;
        }
    }
}


// match: 0x00FAD8E0
void Asura_GUIMenu_Root::AllocateAnimatorArraySpace(unsigned char ucMaxAnimatorCount)
{
    unsigned int u;

    ASURA_ASSERT(m_ppxAnimators == NULL, "Asura_GUIMenu_Root::AllocateAnimatorArraySpace - Animator array is already allocated.  Ignoring new request.");

    if (ucMaxAnimatorCount > 0 && m_ppxAnimators == NULL) {

        m_ucMaxAnimatorCount = ucMaxAnimatorCount;

        m_ppxAnimators = new Asura_GUIMenu_Animator *[m_ucMaxAnimatorCount];

        m_ucAnimatorCount = 0;

        for (u = 0; u < m_ucMaxAnimatorCount; u++) {

            m_ppxAnimators[u] = NULL;
        }
    }
}


// match: 0x00FADA60
bool Asura_GUIMenu_Root::IsActionEnabled(unsigned int uFlags)
{
    return GetFlag(uFlags);
}


// match: 0x00FADAC0
unsigned short Asura_GUIMenu_Root::GetType() const
{
    return m_usType;
}


// match: 0x00FADB00
bool Asura_GUIMenu_Root::IsWidget() const
{
    unsigned int uType = GetType();

    return uType >= ASURA_GUIMENU_TYPEID_WIDGET_BEGIN && uType <= ASURA_GUIMENU_TYPEID_PROJECT_SPECIFIC_WIDGET_END;
}


// match: 0x00FADB90
ASURA_TRANSLUCENCY_MODE Asura_GUIMenu_Root::GetTranslucencyMode() const
{
    return m_eTranslucencyMode;
}


// match: 0x00FADBD0
void Asura_GUIMenu_Root::SetTranslucencyMode(ASURA_TRANSLUCENCY_MODE eTransMode)
{
    m_eTranslucencyMode = eTransMode;
}




// match: 0x00FADC20
unsigned char Asura_GUIMenu_Root::GetModifierCount() const
{
    return m_ucModifierCount;
}











// match: 0x00FADC60
Asura_GUIMenu_Modifier *Asura_GUIMenu_Root::GetModifier(unsigned int uIndex) const
{
    Asura_GUIMenu_Modifier *pxMod;
    pxMod = NULL;
    if (uIndex < m_ucMaxModifierCount) {
        pxMod = m_ppxModifiers[uIndex];
    }
    return pxMod;
}




// match: 0x00FADCD0
bool Asura_GUIMenu_Root::AddModifier(unsigned int uStateToModify, ASURA_GUIMENU_MODIFY_TYPE eModifyType, unsigned int uData)
{
    bool bSuccess = false;

    int iIndex = CreateModifier(uStateToModify, eModifyType);
    if (iIndex != -1) {

        m_ppxModifiers[iIndex]->SetData(uData);
        bSuccess = true;
    }


    return bSuccess;
}

// match: 0x00FADD60
bool Asura_GUIMenu_Root::AddModifier(unsigned int uStateToModify, ASURA_GUIMENU_MODIFY_TYPE eModifyType, int iData)
{
    bool bSuccess = false;

    int iIndex = CreateModifier(uStateToModify, eModifyType);
    if (iIndex != -1) {

        m_ppxModifiers[iIndex]->SetData(iData);
        bSuccess = true;
    }


    return bSuccess;
}

// match: 0x00FADDF0
bool Asura_GUIMenu_Root::AddModifier(unsigned int uStateToModify, ASURA_GUIMENU_MODIFY_TYPE eModifyType, float fData)
{
    bool bSuccess = false;

    int iIndex = CreateModifier(uStateToModify, eModifyType);
    if (iIndex != -1) {

        m_ppxModifiers[iIndex]->SetData(fData);
        bSuccess = true;
    }


    return bSuccess;
}

// match: 0x00FADE90
bool Asura_GUIMenu_Root::AddModifier(unsigned int uStateToModify, ASURA_GUIMENU_MODIFY_TYPE eModifyType, Asura_RGBA &xColourData)
{
    bool bSuccess = false;

    int iIndex = CreateModifier(uStateToModify, eModifyType);
    if (iIndex != -1) {

        m_ppxModifiers[iIndex]->SetData(xColourData);
        bSuccess = true;
    }


    return bSuccess;
}

// match: 0x00FADF20
bool Asura_GUIMenu_Root::AddModifier(unsigned int uStateToModify, ASURA_GUIMENU_MODIFY_TYPE eModifyType, Asura_Vector_2 &xVector2)
{
    bool bSuccess = false;

    int iIndex = CreateModifier(uStateToModify, eModifyType);
    if (iIndex != -1) {

        m_ppxModifiers[iIndex]->SetData(xVector2);
        bSuccess = true;
    }


    return bSuccess;
}

// match: 0x00FADFB0
bool Asura_GUIMenu_Root::AddModifier(unsigned int uStateToModify, ASURA_GUIMENU_MODIFY_TYPE eModifyType, wchar_t *pwszUnicodeString)
{
    bool bSuccess = false;

    int iIndex = CreateModifier(uStateToModify, eModifyType);
    if (iIndex != -1) {

        m_ppxModifiers[iIndex]->SetData(pwszUnicodeString);
        bSuccess = true;
    }


    return bSuccess;
}

// match: 0x00FAE040
bool Asura_GUIMenu_Root::AddModifier(unsigned int uStateToModify, ASURA_GUIMENU_MODIFY_TYPE eModifyType, char *pcCharString)
{
    bool bSuccess = false;

    int iIndex = CreateModifier(uStateToModify, eModifyType);
    if (iIndex != -1) {

        m_ppxModifiers[iIndex]->SetData(pcCharString);
        bSuccess = true;
    }


    return bSuccess;
}

// match: 0x00FAE0D0
bool Asura_GUIMenu_Root::AddModifier(unsigned int uStateToModify, ASURA_GUIMENU_MODIFY_TYPE eModifyType, Asura_GUIMenu_UV_Set &xUVSet)
{
    bool bSuccess = false;

    int iIndex = CreateModifier(uStateToModify, eModifyType);
    if (iIndex != -1) {

        m_ppxModifiers[iIndex]->SetData(xUVSet);
        bSuccess = true;
    }


    return bSuccess;
}

// match: 0x00FAE160
bool Asura_GUIMenu_Root::CopyModifier(Asura_GUIMenu_Modifier *pxModifier)
{
    bool bSuccess = false;

    int iIndex = CreateModifier(pxModifier->GetStateBeingModified(), pxModifier->GetModifyType());
    if (iIndex != -1) {

        m_ppxModifiers[iIndex]->Copy(pxModifier);
        bSuccess = true;
    }


    return bSuccess;
}

// match: 0x00FAE200
int Asura_GUIMenu_Root::CreateModifier(unsigned int uStateToModify, ASURA_GUIMENU_MODIFY_TYPE eModifyType)
{
    int iRetIndex = -1;

    if (m_ucModifierCount < m_ucMaxModifierCount && m_ppxModifiers != NULL) {

        m_ppxModifiers[m_ucModifierCount] = new Asura_GUIMenu_Modifier;

        m_ppxModifiers[m_ucModifierCount]->SetStateToModify(uStateToModify);
        m_ppxModifiers[m_ucModifierCount]->SetModifyType(eModifyType);

        iRetIndex = m_ucModifierCount;
        m_ucModifierCount++;
    }

    return iRetIndex;
}

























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
// match: 0x00FAE4C0
void Asura_GUIMenu_Root::CopyModifiers(const Asura_GUIMenu_Root &xSource)
{
    unsigned int i;



    if (m_ppxModifiers != NULL) {

        for (i = 0; i < m_ucModifierCount; i++) {

            delete m_ppxModifiers[i];
            m_ppxModifiers[i] = NULL;
        }

        m_ucModifierCount = 0;


        delete[] m_ppxModifiers;
        m_ppxModifiers = NULL;
        m_ucMaxModifierCount = 0;
    }





    unsigned char ucModifierCount = static_cast<unsigned char>(xSource.GetModifierCount());


    AllocateModifierArraySpace(ucModifierCount);


    for (unsigned char u = 0; u < ucModifierCount; u++) {

        ASURA_ASSERT(!m_ppxModifiers[u], "already got Modifier - memory leak");
        m_ppxModifiers[u] = new Asura_GUIMenu_Modifier;
        *m_ppxModifiers[u] = *xSource.GetModifier(u);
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
// match: 0x00FAE810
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
}
// match: 0x00FAE8C0
Asura_GUIMenu_Animator *Asura_GUIMenu_Root::GetAnimatorBySequenceHash(unsigned int uHash)
{
    return const_cast<Asura_GUIMenu_Animator *>(static_cast<const Asura_GUIMenu_Root *>(this)->GetAnimatorBySequenceHash(uHash));
}



// match: 0x00FAE920
// Asura_GUIMenu_Root::GetLongestAnimatorDuration
float Asura_GUIMenu_Root::GetLongestAnimatorDuration(unsigned int uStateFlags) const
{
    float fLongestDuration = 0.0f;
    for (unsigned int u = 0; u < m_ucAnimatorCount; u++) {




        if (!m_ppxAnimators[u]->IsLooping() && m_ppxAnimators[u]->GetStateFlags() == uStateFlags) {

            fLongestDuration = Asura_Maths::Max<float>(fLongestDuration, m_ppxAnimators[u]->GetDuration() + m_ppxAnimators[u]->GetDelay());
        }
    }

    for (unsigned int u = 0; u < m_usContainerPartsCount; u++) {

        fLongestDuration = Asura_Maths::Max<float>(fLongestDuration, m_ppxContainerParts[u]->GetLongestAnimatorDuration(uStateFlags));
    }

    return fLongestDuration;
}
// match: 0x00FAEBC0
float Asura_GUIMenu_Root::GetTransitionDuration(unsigned int uStateFlag) const
{
    float fLongestDuration = 0.0f;

    if (IsRenderingDisabled() == true) {

        return fLongestDuration;
    }

    Asura_GUIMenu_Trigger::Event_Type eEventType = Asura_GUIMenu_Trigger::EVENT_INVALID;

    switch (uStateFlag) {

    case 0x20000:
        eEventType = Asura_GUIMenu_Trigger::ON_TRANS_IN;
        break;
    case 0x40000:
        eEventType = Asura_GUIMenu_Trigger::ON_TRANS_OUT;
        break;
    case 0x80000:
        eEventType = Asura_GUIMenu_Trigger::ON_TRANS_BACK_IN;
        break;
    case 0x100000:
        eEventType = Asura_GUIMenu_Trigger::ON_TRANS_BACK_OUT;
        break;
    default:
        ASURA_ASSERT(false, "Unknown Transition state passed to Asura_GUIMenu_Root::GetTransitionDuration");
        return 0.0f;
    }

    for (unsigned int u = 0; u < m_ucAnimatorCount; u++) {


        if (!m_ppxAnimators[u]->IsLooping()) {

            if (m_ppxAnimators[u]->GetSequence()) {

                const Asura_GUIMenu_Trigger_Collection *pxTriggers = m_ppxAnimators[u]->GetSequence()->GetTriggerCollection();

                const Asura_GUIMenu_Trigger *pxTrigger = pxTriggers->GetConstTrigger(eEventType);



                if (pxTrigger && (pxTrigger->IsActionSet(Asura_GUIMenu_Trigger::PLAY_ANIMATION_FORWARD) || pxTrigger->IsActionSet(Asura_GUIMenu_Trigger::PLAY_ANIMATION_BACKWARD))) {

                    fLongestDuration = Asura_Maths::Max<float>(fLongestDuration, m_ppxAnimators[u]->GetDuration() + m_ppxAnimators[u]->GetDelay());
                }
            }
        }
    }

    for (unsigned int u = 0; u < m_usContainerPartsCount; u++) {

        fLongestDuration = Asura_Maths::Max<float>(fLongestDuration, m_ppxContainerParts[u]->GetTransitionDuration(uStateFlag));
    }

    return fLongestDuration;
}
// match: 0x00FAEF40
float Asura_GUIMenu_Root::GetTriggerAnimationDuration(Asura_GUIMenu_Trigger::Event_Type eEventType) const
{
    float fLongestDuration = 0.0f;

    if (IsRenderingDisabled() == true) {

        return fLongestDuration;
    }

    for (unsigned int u = 0; u < m_ucAnimatorCount; u++) {


        if (!m_ppxAnimators[u]->IsLooping()) {

            if (m_ppxAnimators[u]->GetSequence()) {

                const Asura_GUIMenu_Trigger_Collection *pxTriggers = m_ppxAnimators[u]->GetSequence()->GetTriggerCollection();

                const Asura_GUIMenu_Trigger *pxTrigger = pxTriggers->GetConstTrigger(eEventType);



                if (pxTrigger && (pxTrigger->IsActionSet(Asura_GUIMenu_Trigger::PLAY_ANIMATION_FORWARD) || pxTrigger->IsActionSet(Asura_GUIMenu_Trigger::PLAY_ANIMATION_BACKWARD))) {

                    fLongestDuration = Asura_Maths::Max<float>(fLongestDuration, m_ppxAnimators[u]->GetDuration() + m_ppxAnimators[u]->GetDelay());
                }
            }
        }
    }

    for (unsigned int u = 0; u < m_usContainerPartsCount; u++) {

        fLongestDuration = Asura_Maths::Max<float>(fLongestDuration, m_ppxContainerParts[u]->GetTriggerAnimationDuration(eEventType));
    }

    return fLongestDuration;
}
// match: 0x00FAF1D0
void Asura_GUIMenu_Root::RecurseInitialiseAnimators(bool bInitMenuPage)
{


    m_uConditionsTriggered = 0;

    if (Asura_GUIMenu_Animator_Sequence::UseOldAnimStateFlags() == true) {

        for (unsigned int u = 0; u < m_ucAnimatorCount; u++) {

            m_ppxAnimators[u]->Initialise(bInitMenuPage);
        }

        for (unsigned int u = 0; u < m_usContainerPartsCount; u++) {

            m_ppxContainerParts[u]->RecurseInitialiseAnimators(bInitMenuPage);
        }

    } else {

        ProcessTriggerEvent(Asura_GUIMenu_Trigger::ON_MENU_PAGE_INIT, true);
    }
}

























// match: 0x00FAF2F0
// Asura_GUIMenu_Root::AddAnimator
Asura_GUIMenu_Animator *Asura_GUIMenu_Root::AddAnimator(const Asura_GUIMenu_Animator &xAnimator)
{
    if (m_ucAnimatorCount < m_ucMaxAnimatorCount && m_ppxAnimators != NULL) {

        Asura_GUIMenu_Animator *pxNewAnimator = new Asura_GUIMenu_Animator(xAnimator);

        m_ppxAnimators[m_ucAnimatorCount++] = pxNewAnimator;

        return pxNewAnimator;
    }
    return NULL;
}
// match: 0x00FAF410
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

// match: 0x00FAF6E0
// Asura_GUIMenu_Root::FixupBoundsFromChildren
void Asura_GUIMenu_Root::FixupBoundsFromChildren()
{


    Asura_Bounding_Rectangle xBounds = GetUnscaledLocalBounds();
    Asura_Vector_2 xLocalPos = xBounds.GetTopLeft();

    for (unsigned int u = 0; u < m_usContainerPartsCount; u++) {

        Asura_GUIMenu_Root *pxRootItem = m_ppxContainerParts[u];
        pxRootItem->FixupBoundsFromChildren();





        // evidence: PDB block +0x0087..+0x010E holds xChildBounds inside the pxRootItem block
        {

            Asura_Bounding_Rectangle xChildBounds = pxRootItem->GetUnscaledLocalBounds();
            xChildBounds.Displace(GetChildPosOffset() + xLocalPos);
            xBounds.Set(xChildBounds.GetTopLeft());
            xBounds.Set(xChildBounds.GetBottomRight());
        }
    }

    SetUnscaledLocalBounds(xBounds);

    if (xLocalPos != xBounds.GetTopLeft()) {

        for (unsigned int u = 0; u < m_usContainerPartsCount; u++) {

            Asura_GUIMenu_Root *pxRootItem = m_ppxContainerParts[u];
            Asura_Vector_2 xChildLocalPos = pxRootItem->GetUnscaledLocalPos();
            xChildLocalPos -= xBounds.GetTopLeft() - xLocalPos;
            pxRootItem->SetUnscaledLocalPos(xChildLocalPos);
        }
    }
}

// match: 0x00FAFB90
// Asura_GUIMenu_Root::GetScalingFlag
bool Asura_GUIMenu_Root::GetScalingFlag(Asura_GUIMenu_Root::Asura_GUIMenu_Scaling_Flag eFlag) const
{
    return (m_ucScalingFlags & eFlag) != 0;
}

// match: 0x00FAFBE0
// Asura_GUIMenu_Root::SetScalingFlag
void Asura_GUIMenu_Root::SetScalingFlag(Asura_GUIMenu_Root::Asura_GUIMenu_Scaling_Flag eFlagsToSet, const bool bFlagSet)
{
    if (bFlagSet) {

        m_ucScalingFlags |= eFlagsToSet;
    }
    else {

        m_ucScalingFlags &= ~eFlagsToSet;
    }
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

// match: 0x00FAFFA0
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
    char acBuffer[1024];
    unsigned int uVersion;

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

    if (bPassToChildren == true) {

        for (unsigned short i = 0; i < m_usContainerPartsCount; i++) {


            if (m_ppxContainerParts[i]) {

                m_ppxContainerParts[i]->ProcessTriggerEvent(eEvent, true);
            }
        }
    }


}
// match: 0x00FB0710
void Asura_GUIMenu_Root::AllocateFunctions()
{
    if (m_pxFunctions == NULL) {

        m_pxFunctions = new Asura_GUIMenu_Root_Functions;

        m_pxFunctions->m_uPopulationIndex = 0u;
        m_pxFunctions->m_uVisibilityIndex = 0u;
        m_pxFunctions->m_bPopulationResult = false;
    }
}
// match: 0x00FB0870
Asura_GUIMenu_ConsoleCmd *Asura_GUIMenu_Root::GetPopulationFunction()
{
    if (m_pxFunctions == NULL) {
        return NULL;
    }
    return &m_pxFunctions->m_xPopulationFunction;
}

// match: 0x00FB08D0
// Asura_GUIMenu_Root::GetVisibilityFunction
Asura_GUIMenu_ConsoleCmd *Asura_GUIMenu_Root::GetVisibilityFunction()
{
    if (m_pxFunctions == NULL) {
        return NULL;
    }
    return &m_pxFunctions->m_xVisibilityFunction;
}

// match: 0x00FB0930
// Asura_GUIMenu_Root::GetPopulationIndex
unsigned int Asura_GUIMenu_Root::GetPopulationIndex()
{
    if (m_pxFunctions == NULL) {
        return 0u;
    }
    return m_pxFunctions->m_uPopulationIndex;
}

// match: 0x00FB0990
// Asura_GUIMenu_Root::GetVisibilityIndex
unsigned int Asura_GUIMenu_Root::GetVisibilityIndex()
{
    if (m_pxFunctions == NULL) {
        return 0u;
    }
    return m_pxFunctions->m_uVisibilityIndex;
}

// match: 0x00FB09F0
// Asura_GUIMenu_Root::SetPopulationIndex
void Asura_GUIMenu_Root::SetPopulationIndex(unsigned int uIndex)
{
    if (m_pxFunctions == NULL) {
        return;
    }
    m_pxFunctions->m_uPopulationIndex = uIndex;
}

// match: 0x00FB0A50
// Asura_GUIMenu_Root::SetVisibilityIndex
void Asura_GUIMenu_Root::SetVisibilityIndex(unsigned int uIndex)
{
    if (m_pxFunctions == NULL) {
        return;
    }
    m_pxFunctions->m_uVisibilityIndex = uIndex;
}

// match: 0x00FB0AB0
// Asura_GUIMenu_Root::GetPopulationResult
bool Asura_GUIMenu_Root::GetPopulationResult()
{
    if (m_pxFunctions == NULL) {
        return false;
    }
    return m_pxFunctions->m_bPopulationResult;
}

// match: 0x00FB0B10
// Asura_GUIMenu_Root::GetPageTurnLimitsRecursive
void Asura_GUIMenu_Root::GetPageTurnLimitsRecursive(float &fMinX, float &fMaxX)
{
    for (unsigned short i = 0; i < m_usContainerPartsCount; i++) {

        if (m_ppxContainerParts[i] != NULL) {

            m_ppxContainerParts[i]->GetPageTurnLimitsRecursive(fMinX, fMaxX);
        }
    }
    if (m_bPageTurning) {

        fMinX = Asura_Maths::Min<float>(m_xUnscaledLocalBounds.MinX, fMinX);
        fMaxX = Asura_Maths::Max<float>(m_xUnscaledLocalBounds.MaxX, fMaxX);
    }
}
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
