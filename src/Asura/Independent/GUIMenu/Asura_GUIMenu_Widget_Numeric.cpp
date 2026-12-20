#include "GUIMenu/Asura_GUIMenu_Widget_Numeric.h"

#include <float.h>

#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_Maths.h"
#include "Core/Asura_String.h"
#include "Core/Asura_StringBuffer.h"
#include "Core/Asura_Timers.h"
#include "Debugging/Asura_Assert.h"
#include "Debugging/Asura_Logfile.h"
#include "GUIMenu/Asura_GUIMenu_Audio.h"
#include "GUIMenu/Asura_GUIMenu_Element_Path.h"
#include "GUIMenu/Asura_GUIMenu_Includes.h"
#include "GUIMenu/Asura_GUIMenu_Message.h"
#include "GUIMenu/Asura_Profiling_GUIMenu.h"
#include "GUIMenu/Asura_GUIMenu_System.h"
#include "Interface/Asura_CommandConsole.h"
#include "Interface/Asura_Cursor.h"

// data: 0x01A2EBFC
static Asura_GUIMenu_Root::ConvertOldStyleFlagsMappings g_axConvertNumericStyleFlags[7] = {
    { 65536u, Asura_GUIMenu_Root::ASURA_GUIMENU_WIDGET_NUMERIC_STYLE_FLAG_MINIMUM },
    { 131072u, Asura_GUIMenu_Root::ASURA_GUIMENU_WIDGET_NUMERIC_STYLE_FLAG_MAXIMUM },
    { 262144u, Asura_GUIMenu_Root::ASURA_GUIMENU_WIDGET_NUMERIC_STYLE_FLAG_STEP },
    { 524288u, Asura_GUIMenu_Root::ASURA_GUIMENU_WIDGET_NUMERIC_STYLE_FLAG_FEEDBACK_DETAILS },
    { 1048576u, Asura_GUIMenu_Root::ASURA_GUIMENU_WIDGET_NUMERIC_STYLE_FLAG_FLASH_DETAILS },
    { 2097152u, Asura_GUIMenu_Root::ASURA_GUIMENU_WIDGET_NUMERIC_STYLE_FLAG_CONTROL_REPEAT },
    { 0u, Asura_GUIMenu_Root::ASURA_GUIMENU_STYLE_MAX_FLAGS }
};
























// match: 0x00FE0730
// Asura_GUIMenu_Widget_Numeric::Asura_GUIMenu_Widget_Numeric
Asura_GUIMenu_Widget_Numeric::Asura_GUIMenu_Widget_Numeric()
    : m_fElapsedTime(0.0f)
    , m_uButtonRepeatPhase(0u)
    , m_fCurrentRepeatDelay(0.0f)
    , m_fInitialRepeatDelay(0.5f)
    , m_fSecondaryRepeatDelay(0.200000003f)
    , m_fCurrentValue(0.0f)
    , m_fMinValue(0.0f)
    , m_fMaxValue(1.0f)
    , m_fStepValue(0.0f)
    , m_fDecFlashTimerCountdown(0.0f)
    , m_fIncFlashTimerCountdown(0.0f)
    , m_fFlashTimerStartVal(0.100000001f)
    , m_pxDecImage(NULL)
    , m_pxIncImage(NULL)
    , m_pxFeedbackText(NULL)
    , m_bDisplayAsInteger(false)
    , m_uFloatingPointPrecision(3u)
    , m_uNumericFlags(4u)
    , m_uClickState(0u)
    , m_bDragging(false)
{
    m_usType = 2009;
    m_xFlashColour.Set(1.0f, 1.0f, 1.0f, 1.0f);
}




// pdbx: overlap: the first line entry of Asura_GUIMenu_Widget_Numeric::~Asura_GUIMenu_Widget_Numeric is line 90, but line 101 is the first free one
// match: 0x00FE09F0
// Asura_GUIMenu_Widget_Numeric::~Asura_GUIMenu_Widget_Numeric
Asura_GUIMenu_Widget_Numeric::~Asura_GUIMenu_Widget_Numeric()
{
} // pdbx: the closing brace's line entry is line 92




// pdbx: overlap: the first line entry of Asura_GUIMenu_Widget_Numeric::Render is line 100, but line 107 is the first free one
// match: 0x00FE0A60
// Asura_GUIMenu_Widget_Numeric::Render
void Asura_GUIMenu_Widget_Numeric::Render(unsigned int uState)
{
    unsigned int uDecColBackup;
    unsigned int uIncColBackup;
    uDecColBackup = 0xFFFFFFFF;
    uIncColBackup = 0xFFFFFFFF;
    if (m_pxDecImage != NULL) {
        uDecColBackup = m_pxDecImage->GetColour().ToUIntRGBA(false);
        if (m_fDecFlashTimerCountdown > 0.0f) {
            Asura_RGBA xColour = GetFlashColour();
            m_pxDecImage->SetColour(&xColour);
        }
    }
    if (m_pxIncImage != NULL) {
        uIncColBackup = m_pxIncImage->GetColour().ToUIntRGBA(false);
        if (m_fIncFlashTimerCountdown > 0.0f) {
            Asura_RGBA xColour = GetFlashColour();
            m_pxIncImage->SetColour(&xColour);
        }
    }
    Asura_GUIMenu_Widget_Base::Render(uState);

    if (m_pxDecImage != NULL) {

        m_pxDecImage->SetColour(uDecColBackup);
    }

    if (m_pxIncImage != NULL) {

        m_pxIncImage->SetColour(uIncColBackup);
    }
}













// match: 0x00FE0CC0
// Asura_GUIMenu_Widget_Numeric::Update
void Asura_GUIMenu_Widget_Numeric::Update(float fElapsedTime)
{
    Asura_GUIMenu_Root::Update(fElapsedTime);
    m_fElapsedTime = fElapsedTime;

    switch (GetCurrentState()) {
    break;
    case ASURA_GUIMENU_WIDGET_STATE_ROLL_ON:
        if (IsNumericFlagSet(2u)) {
            SetCurrentState(ASURA_GUIMENU_WIDGET_STATE_EDITING);
        } else {
            SetCurrentState(ASURA_GUIMENU_WIDGET_STATE_HILIGHTED);
        }
        break;
        break;
    case ASURA_GUIMENU_WIDGET_STATE_CLICKED:
        SetCurrentState(ASURA_GUIMENU_WIDGET_STATE_HILIGHTED);
        break;
    case ASURA_GUIMENU_WIDGET_STATE_ROLL_OFF:
        SetCurrentState(ASURA_GUIMENU_WIDGET_STATE_DEFAULT);
        break;
    }

    const unsigned int uContainerCount = GetContainerCount();
    for (unsigned int u = 0u; u < uContainerCount; u++) {
        m_ppxContainerParts[u]->Update(fElapsedTime);
    }

    UpdateFlashingElements();
    UpdateFeedbackText();
}






















// pdbx: overlap: the first line entry of Asura_GUIMenu_Widget_Numeric::Copy is line 203, but line 200 is the first free one
// match: 0x00FE0E40
// Asura_GUIMenu_Widget_Numeric::Copy
void Asura_GUIMenu_Widget_Numeric::Copy(const Asura_GUIMenu_Root *pxSource)
{
    Asura_GUIMenu_Widget_Base::Copy(pxSource);
    const Asura_GUIMenu_Widget_Numeric *pxSourceNumeric = static_cast<const Asura_GUIMenu_Widget_Numeric *>(pxSource);
    SetMinAndMaxValue(pxSourceNumeric->m_fMinValue, pxSourceNumeric->m_fMaxValue);
    SetStepValue(pxSourceNumeric->m_fStepValue);
    if (pxSourceNumeric->IsFeedbackTextInteger()) {
        SetFeedbackTextAsInteger();
    }
    SetFeedbackTextFloatingPointPrecision(pxSourceNumeric->m_uFloatingPointPrecision);
    SetFlashColour(m_xFlashColour.m_fR, m_xFlashColour.m_fG, m_xFlashColour.m_fB, m_xFlashColour.m_fA);
    SetFlashTime(pxSourceNumeric->m_fFlashTimerStartVal);
    m_xConsoleVar.Copy(&pxSourceNumeric->m_xConsoleVar);
    SetNumericFlags(pxSourceNumeric->GetNumericFlags());

    unsigned int u;
    Asura_GUIMenu_Root *pxOrgItem;
    Asura_GUIMenu_Root *pxCopyItem;

    Asura_GUIMenu_Root *pxFeedbackTextRoot = pxSourceNumeric->GetFeedbackTextElement();
    if (pxFeedbackTextRoot != NULL) {
        unsigned int uHashFeedbackTextID = pxFeedbackTextRoot->GetID();
        for (u = 0u; u < pxSourceNumeric->GetContainerCount(); u++) {
            pxOrgItem = pxSourceNumeric->GetContainerItem(u);
            if (pxOrgItem->GetID() == uHashFeedbackTextID) {
                pxCopyItem = GetContainerItem(u);
                SetFeedbackTextElement(static_cast<Asura_GUIMenu_Element_Text *>(pxCopyItem));
            }
        }
    }

    Asura_GUIMenu_Root *pxDecImageRoot = pxSourceNumeric->GetDecrementImageElement();
    if (pxDecImageRoot != NULL) {
        unsigned int uHashID = pxDecImageRoot->GetID();
        for (u = 0u; u < pxSourceNumeric->GetContainerCount(); u++) {
            pxOrgItem = pxSourceNumeric->GetContainerItem(u);
            if (pxOrgItem->GetID() == uHashID) {
                pxCopyItem = GetContainerItem(u);
                SetDecrementImage(static_cast<Asura_GUIMenu_Element_Image *>(pxCopyItem));
            }
        }
    }

    Asura_GUIMenu_Root *pxIncImageRoot = pxSourceNumeric->GetIncrementImageElement();
    if (pxIncImageRoot != NULL) {
        unsigned int uHashID = pxIncImageRoot->GetID();
        for (u = 0u; u < pxSourceNumeric->GetContainerCount(); u++) {
            pxOrgItem = pxSourceNumeric->GetContainerItem(u);
            if (pxOrgItem->GetID() == uHashID) {
                pxCopyItem = GetContainerItem(u);
                SetIncrementImage(static_cast<Asura_GUIMenu_Element_Image *>(pxCopyItem));
            }
        }
    }
}





















// match: 0x00FE1250
// Asura_GUIMenu_Widget_Numeric::ProcessInputActivity
unsigned int Asura_GUIMenu_Widget_Numeric::ProcessInputActivity(const Asura_GUIMenu_Input &xInput)
{
    unsigned int uButtonsTrapped = 0u;
    const unsigned int uButtonPresses = xInput.m_uButtonPresses;
    Asura_GUIMenu_Widget_State eCurrentWidgetState = GetCurrentState();
    bool bDebouncedKeyPress = false;
    bool bRightPressed = false;
    bool bLeftPressed = false;
    bool bPathClickedOn = false;
    float fPathValue = 0.0f;
    bool bAllowFlash = true;

    if (m_bDragging == true) {
        if (!xInput.m_bUseCursor || (uButtonPresses & 0x80000000) == 0) {
            m_bDragging = false;
        }
    }

    switch (eCurrentWidgetState) {
    case ASURA_GUIMENU_WIDGET_STATE_EDITING:
        bLeftPressed = (uButtonPresses & 0x20004) != 0;
        bRightPressed = (uButtonPresses & 0x40008) != 0;
        bDebouncedKeyPress = (uButtonPresses & 12) != 0;
        if (bLeftPressed) {
            uButtonsTrapped |= 0x20004;
        }
        if (bRightPressed) {
            uButtonsTrapped |= 0x40008;
        }
        if (((uButtonPresses & 16) != 0 || (uButtonPresses & 16384) != 0) && !IsNumericFlagSet(2u)) {
            SetCurrentState(ASURA_GUIMENU_WIDGET_STATE_HILIGHTED);
            if ((uButtonPresses & 16) != 0) {
                uButtonsTrapped |= 16;
            } else {
                uButtonsTrapped |= 16384;
            }
        }
        if (IsNumericFlagSet(2u) == true) {
            uButtonsTrapped |= ProcessNavigationInput(uButtonPresses);
        }
        break;
    default:
        uButtonsTrapped |= ProcessNavigationInput(uButtonPresses);
        if ((uButtonPresses & 16) != 0 && eCurrentWidgetState != ASURA_GUIMENU_WIDGET_STATE_DISABLED) {
            SetCurrentState(ASURA_GUIMENU_WIDGET_STATE_EDITING);
            uButtonsTrapped |= 16;
        }
        break;
    }

    Asura_GUIMenu_Element_Path *pxPath = NULL;
    unsigned int u = 0u;
    while (u < m_usContainerPartsCount && pxPath == NULL) {
        if (m_ppxContainerParts[u] != NULL) {
            if (m_ppxContainerParts[u]->GetType() == 1003) {
                pxPath = static_cast<Asura_GUIMenu_Element_Path *>(m_ppxContainerParts[u]);
            }
        }
        u++;
    }

    if (xInput.m_bUseCursor && ((uButtonPresses & 0x40000000) != 0 || (uButtonPresses & 0x80000000) != 0)) {
        if (m_bDragging) {
            fPathValue = pxPath->GetPathValueNearestPosition(xInput.m_xCursorPos, true);
            bPathClickedOn = true;
        } else if (m_uClickState != 0u) {
            uButtonsTrapped |= 0x80000000;
            bRightPressed = static_cast<bool>(m_bClickOnInc);
            bLeftPressed = static_cast<bool>(m_bClickOnDec);
        } else if ((uButtonPresses & 0x40000000) != 0 || (uButtonPresses & 0x80000000) != 0) {
            if (pxPath != NULL && pxPath->ContainsPos(xInput.m_xCursorPos)) {
                fPathValue = pxPath->GetPathValueNearestPosition(xInput.m_xCursorPos, true);
                bPathClickedOn = true;
                m_bDragging = true;
            } else if ((uButtonPresses & 0x40000000) != 0) {
                if (m_pxDecImage != NULL && m_pxDecImage->ContainsPos(xInput.m_xCursorPos)) {
                    uButtonsTrapped |= 0x40000000;
                    m_bClickOnDec = 1;
                    bLeftPressed = static_cast<bool>(m_bClickOnDec);
                } else if (m_pxIncImage != NULL && m_pxIncImage->ContainsPos(xInput.m_xCursorPos)) {
                    uButtonsTrapped |= 0x40000000;
                    m_bClickOnInc = 1;
                    bRightPressed = static_cast<bool>(m_bClickOnInc);
                } else if (ContainsPos(xInput.m_xCursorPos)) {
                    uButtonsTrapped |= 0x40000000;
                    bRightPressed = true;
                    bAllowFlash = false;
                }
            }
        }
    } else {
        m_uClickState = 0u;
    }

    bool bPressed = bLeftPressed | bRightPressed | bPathClickedOn;
    if (bDebouncedKeyPress) {
        m_uButtonRepeatPhase = 0u;
        m_fCurrentRepeatDelay = 0.0f;
    }

    if (!HandleInputAutoRepeat(bPressed)) {
        bLeftPressed = false;
        bRightPressed = false;
        bPathClickedOn = false;
    }

    if (bLeftPressed) {
        Asura_CommandConsole_VarRepository::Var *pxVar = Asura_CommandConsole_VarRepository::Find(m_xConsoleVar.GetHash());
        UpdateRangeFromConsoleVar(pxVar);
        float fOldValue = m_fCurrentValue;
        m_fCurrentValue -= GetStepValue();
        if (m_fCurrentValue < GetMinimumValue()) {
            if (pxPath != NULL) {
                m_fCurrentValue = GetMinimumValue();
            } else {
                m_fCurrentValue = GetMaximumValue();
            }
        }
        if (m_fCurrentValue != fOldValue) {
            Asura_GUIMenu_Audio::Play(ASURA_GUIMENU_AUDIO_TYPE_ON_VALUE_CHANGE);
        }
        SetConsoleVar(pxVar);
        if (bAllowFlash) {
            StartDecrementFlash();
        }
    } else if (bRightPressed) {
        Asura_CommandConsole_VarRepository::Var *pxVar = Asura_CommandConsole_VarRepository::Find(m_xConsoleVar.GetHash());
        UpdateRangeFromConsoleVar(pxVar);
        float fOldValue = m_fCurrentValue;
        m_fCurrentValue += GetStepValue();
        if (m_fCurrentValue > GetMaximumValue()) {
            if (pxPath != NULL) {
                m_fCurrentValue = GetMaximumValue();
            } else {
                m_fCurrentValue = GetMinimumValue();
            }
        }
        if (m_fCurrentValue != fOldValue) {
            Asura_GUIMenu_Audio::Play(ASURA_GUIMENU_AUDIO_TYPE_ON_VALUE_CHANGE);
        }
        SetConsoleVar(pxVar);
        if (bAllowFlash) {
            StartIncrementFlash();
        }
    } else if (bPathClickedOn) {
        Asura_CommandConsole_VarRepository::Var *pxVar = Asura_CommandConsole_VarRepository::Find(m_xConsoleVar.GetHash());
        UpdateRangeFromConsoleVar(pxVar);
        float fOldValue = m_fCurrentValue;
        m_fCurrentValue = fPathValue;
        if (m_fCurrentValue > GetMaximumValue()) {
            m_fCurrentValue = GetMaximumValue();
        }
        if (m_fCurrentValue < GetMinimumValue()) {
            m_fCurrentValue = GetMinimumValue();
        }
        if (m_fCurrentValue != fOldValue) {
            Asura_GUIMenu_Audio::Play(ASURA_GUIMENU_AUDIO_TYPE_ON_VALUE_CHANGE);
        }
        SetConsoleVar(pxVar);
    }

    return uButtonsTrapped;
}











































































































// pdbx: overlap: the first line entry of Asura_GUIMenu_Widget_Numeric::HandleInputAutoRepeat is line 554, but line 558 is the first free one
// match: 0x00FE1C30
// Asura_GUIMenu_Widget_Numeric::HandleInputAutoRepeat
bool Asura_GUIMenu_Widget_Numeric::HandleInputAutoRepeat(bool bHeldValue)
{
    bool bRetVal = bHeldValue;
    if (bHeldValue == true) {
        switch (m_uButtonRepeatPhase) {
        case 1u:
            m_fCurrentRepeatDelay -= m_fElapsedTime;
            if (m_fCurrentRepeatDelay < 0.0f) {
                m_fCurrentRepeatDelay += m_fSecondaryRepeatDelay;
                m_uButtonRepeatPhase++;
            } else {
                bRetVal = false;
            }
            break;
        case 2u:
            m_fCurrentRepeatDelay -= m_fElapsedTime;
            if (m_fCurrentRepeatDelay < 0.0f) {
                m_fCurrentRepeatDelay += m_fSecondaryRepeatDelay;
            } else {
                bRetVal = false;
            }
            break;
        default:
            m_uButtonRepeatPhase++;
            m_fCurrentRepeatDelay = m_fInitialRepeatDelay;
            break;
        }
    } else {
        m_uButtonRepeatPhase = 0u;
        m_fCurrentRepeatDelay = 0.0f;
    }
    return bRetVal;
}























































































// match: 0x00FE1E20
// Asura_GUIMenu_Widget_Numeric::UpdateFlashingElements
void Asura_GUIMenu_Widget_Numeric::UpdateFlashingElements()
{
    if (m_fDecFlashTimerCountdown > 0.0f) {

        m_fDecFlashTimerCountdown = m_fDecFlashTimerCountdown - m_fElapsedTime;
    }

    if (m_fIncFlashTimerCountdown > 0.0f) {

        m_fIncFlashTimerCountdown = m_fIncFlashTimerCountdown - m_fElapsedTime;

    }
}

// match: 0x00FE1EE0
// Asura_GUIMenu_Widget_Numeric::UpdateFeedbackText
void Asura_GUIMenu_Widget_Numeric::UpdateFeedbackText()
{
    wchar_t awszText[64];
    wchar_t awszFormat[16];
    if (IsFeedbackTextInteger()) {
        if (IsNumericFlagSet(1u)) {
            switch (m_xConsoleVar.GetType()) {
            case Asura_CommandConsole_VarRepository::Var::TYPE_FLOAT:
                { m_xConsoleVar.GetFloatValue(m_fCurrentValue); }
                break;
            case Asura_CommandConsole_VarRepository::Var::TYPE_INT:
                {
                    int iVal = 0;
                    m_xConsoleVar.GetIntValue(iVal);
                    m_fCurrentValue = static_cast<float>(iVal);
                }
                break;
            case Asura_CommandConsole_VarRepository::Var::TYPE_INVALID:
                {


















                ASURA_ASSERTF(false, "Feedback text var is invalid. Either var doesn't exist or hasn't been created yet. :%s", GetNameAsChar());
                } break;
            default:
                {






                ASURA_ASSERTF(false, "Feedback text supports float or int types only at present :%s", GetNameAsChar());



                ASURA_ASSERTF(false, "This feedback assert has also been seen when a console var returns negative numbers and is used for feedback text. ");
                } break;
            }
        }
        if (m_pxFeedbackText != NULL) {
            Asura_PrintfToBfr(awszText, L"%d", 64u, true, Asura_Maths::FloatToInt(m_fCurrentValue));
        }
    } else {
        if (IsNumericFlagSet(1u)) {
            switch (m_xConsoleVar.GetType()) {
            case Asura_CommandConsole_VarRepository::Var::TYPE_FLOAT:
                { m_xConsoleVar.GetFloatValue(m_fCurrentValue); }
                break;
            case Asura_CommandConsole_VarRepository::Var::TYPE_INT:
                {
                    int iVal = 0;
                    m_xConsoleVar.GetIntValue(iVal);
                    m_fCurrentValue = static_cast<float>(iVal);
                }
                break;
            case Asura_CommandConsole_VarRepository::Var::TYPE_INVALID:
                {











                ASURA_ASSERTF(false, "Feedback text var is invalid. Either var doesn't exist or hasn't been created yet. :%s", GetNameAsChar());
                } break;
            default:
                {






                ASURA_ASSERTF(false, "Feedback text supports float or int types only at present :%s", GetNameAsChar());



                ASURA_ASSERTF(false, "This feedback assert has also been seen when a console var returns negative numbers and is used for feedback text. ");
                } break;
            }
        }
        if (m_pxFeedbackText != NULL) {
            Asura_PrintfToBfr(awszFormat, L"%c2.%df", 16u, true, '%', GetFeedbackTextFloatingPointPrecision());
            Asura_PrintfToBfr(awszText, awszFormat, 64u, true, Asura_Maths::FtoD(m_fCurrentValue));
        }
    }
    if (m_pxFeedbackText != NULL) {
        m_pxFeedbackText->SetText(awszText);
    }
}









// pdbx: overlap: the first line entry of Asura_GUIMenu_Widget_Numeric::GetFlashColour is line 815, but line 819 is the first free one
// match: 0x00FE25D0
// Asura_GUIMenu_Widget_Numeric::GetFlashColour
const Asura_RGBA Asura_GUIMenu_Widget_Numeric::GetFlashColour() const
{
    return m_xFlashColour;
} // pdbx: the closing brace's line entry is line 817
// pdbx: overlap: the first line entry of Asura_GUIMenu_Widget_Numeric::SetFlashColour is line 822, but line 826 is the first free one
// match: 0x00FE2630
// Asura_GUIMenu_Widget_Numeric::SetFlashColour
void Asura_GUIMenu_Widget_Numeric::SetFlashColour(float fRed, float fGreen, float fBlue, float fAlpha)
{
    m_xFlashColour.m_fR = fRed;
    m_xFlashColour.m_fG = fGreen;
    m_xFlashColour.m_fB = fBlue;
    m_xFlashColour.m_fA = fAlpha;
} // pdbx: the closing brace's line entry is line 827
// pdbx: overlap: the first line entry of Asura_GUIMenu_Widget_Numeric::SetFlashColour is line 832, but line 836 is the first free one
// match: 0x00FE26C0
// Asura_GUIMenu_Widget_Numeric::SetFlashColour
void Asura_GUIMenu_Widget_Numeric::SetFlashColour(unsigned int uRGBAColourValue)
{
    m_xFlashColour.FromUIntRGBA(uRGBAColourValue);
} // pdbx: the closing brace's line entry is line 834
// pdbx: overlap: the first line entry of Asura_GUIMenu_Widget_Numeric::GetInitialControlRepeatDelay is line 839, but line 843 is the first free one
// match: 0x00FE2720
// Asura_GUIMenu_Widget_Numeric::GetInitialControlRepeatDelay
float Asura_GUIMenu_Widget_Numeric::GetInitialControlRepeatDelay()
{
    return m_fInitialRepeatDelay;
} // pdbx: the closing brace's line entry is line 841
// pdbx: overlap: the first line entry of Asura_GUIMenu_Widget_Numeric::GetSecondaryControlRepeatDelay is line 846, but line 850 is the first free one
// match: 0x00FE2760
// Asura_GUIMenu_Widget_Numeric::GetSecondaryControlRepeatDelay
float Asura_GUIMenu_Widget_Numeric::GetSecondaryControlRepeatDelay()
{
    return m_fSecondaryRepeatDelay;
} // pdbx: the closing brace's line entry is line 848

// pdbx: overlap: the first line entry of Asura_GUIMenu_Widget_Numeric::OnInit is line 854, but line 857 is the first free one
// match: 0x00FE27A0
// Asura_GUIMenu_Widget_Numeric::OnInit
bool Asura_GUIMenu_Widget_Numeric::OnInit(const Asura_Message_GUIMenu_Notify *pxMessage)
{
    Asura_GUIMenu_Widget_Base::OnInit(pxMessage);
    InitFromConsoleVar();
    Asura_GUIMenu_System::DispatchMessageA(0xFFFFFFFFu, GetID(), 2u, 2009u, 0u);
    return true;
} // pdbx: the closing brace's line entry is line 862



// pdbx: overlap: the first line entry of Asura_GUIMenu_Widget_Numeric::OnDeInit is line 867, but line 867 is the first free one
// match: 0x00FE2830
// Asura_GUIMenu_Widget_Numeric::OnDeInit
bool Asura_GUIMenu_Widget_Numeric::OnDeInit(const Asura_Message_GUIMenu_Notify *pxMessage)
{
    Asura_CommandConsole_VarRepository::Var *pxVar;
    if (GetFlag(64u) == true) {
        pxVar = Asura_CommandConsole_VarRepository::Find(m_xConsoleVar.GetHash());
        UpdateRangeFromConsoleVar(pxVar);
        SetConsoleVar(pxVar);
        Asura_GUIMenu_System::DispatchMessageA(0xFFFFFFFFu, GetID(), 1u, 2009u, Asura_Maths::FloatToInt(m_fCurrentValue * 100.0f));
    }
    return true;
} // pdbx: the closing brace's line entry is line 879



// pdbx: overlap: the first line entry of Asura_GUIMenu_Widget_Numeric::OnDataChange is line 884, but line 881 is the first free one
// match: 0x00FE2920
// Asura_GUIMenu_Widget_Numeric::OnDataChange
bool Asura_GUIMenu_Widget_Numeric::OnDataChange(const Asura_Message_GUIMenu_Notify *pxMessage)
{
    bool bHandled;
    Asura_CommandConsole_VarRepository::Var *pxVar;
    bHandled = false;
    if (pxMessage->uFromID != GetID()) {
        if (pxMessage->WidgetType == 2009u) {
            switch ((pxMessage->uActionType >> 16) & 65535) {
            case 1u:
                pxVar = Asura_CommandConsole_VarRepository::Find(m_xConsoleVar.GetHash());
                UpdateRangeFromConsoleVar(pxVar);
                m_fCurrentValue = static_cast<float>(pxMessage->uData);
                SetConsoleVar(pxVar);
                break;
            default:
                break;
            }
        }






        bHandled = true;
    }


    return bHandled;
}



// match: 0x00FE2A30
// Asura_GUIMenu_Widget_Numeric::OnDataRequest
bool Asura_GUIMenu_Widget_Numeric::OnDataRequest(const Asura_Message_GUIMenu_Notify *pxMessage)
{
    bool bHandled;
    bHandled = false;
    if (pxMessage->uFromID != GetID()) {

        Asura_GUIMenu_System::DispatchMessageA(pxMessage->uFromID, GetID(), 1u, 2009u, Asura_Maths::FloatToInt(m_fCurrentValue * 1000.0f));
        bHandled = true;
    }

    return bHandled;

}

// match: 0x00FE2AF0
// Asura_GUIMenu_Widget_Numeric::OnClicked
bool Asura_GUIMenu_Widget_Numeric::OnClicked(const Asura_Message_GUIMenu_Notify *pxMessage)
{
    return true;
}

// match: 0x00FE2B30
// Asura_GUIMenu_Widget_Numeric::OnRollIn
bool Asura_GUIMenu_Widget_Numeric::OnRollIn(const Asura_Message_GUIMenu_Notify *pxMessage)
{
    SetCurrentState(ASURA_GUIMENU_WIDGET_STATE_ROLL_ON);
    return true;
}

// match: 0x00FE2B90
// Asura_GUIMenu_Widget_Numeric::OnRollOut
bool Asura_GUIMenu_Widget_Numeric::OnRollOut(const Asura_Message_GUIMenu_Notify *pxMessage)
{
    SetCurrentState(ASURA_GUIMENU_WIDGET_STATE_ROLL_OFF);
    return true;
}

// match: 0x00FE2BF0
// Asura_GUIMenu_Widget_Numeric::OnEnable
bool Asura_GUIMenu_Widget_Numeric::OnEnable(const Asura_Message_GUIMenu_Notify *pxMessage)
{
    Asura_GUIMenu_Widget_State eNewState;

    if (pxMessage->uData != 0u) {
        if (IsFocusedObject()) {
            eNewState = ASURA_GUIMENU_WIDGET_STATE_HILIGHTED;
        } else {
            eNewState = ASURA_GUIMENU_WIDGET_STATE_DEFAULT;
        }
    } else {

        eNewState = ASURA_GUIMENU_WIDGET_STATE_DISABLED;
    }

    SetCurrentState(eNewState);

    return true;
}


// match: 0x00FE2C90
// Asura_GUIMenu_Widget_Numeric::SetMaximumValue
void Asura_GUIMenu_Widget_Numeric::SetMaximumValue(float fMax)
{
    ASURA_ASSERT(fMax >= GetMinimumValue(), "Asura_GUIMenu_Widget_Numeric::SetMaximumValue - Max value specified is less than the minimum value.  This value will not be set.");
    if (fMax >= GetMinimumValue()) {

        m_fMaxValue = fMax;
    }

    if (m_fCurrentValue > m_fMaxValue) {

        m_fCurrentValue = m_fMaxValue;
    }
}


// match: 0x00FE2DA0
// Asura_GUIMenu_Widget_Numeric::SetMinimumValue
void Asura_GUIMenu_Widget_Numeric::SetMinimumValue(float fMin)
{
    ASURA_ASSERT(fMin <= GetMaximumValue(), "Asura_GUIMenu_Widget_Numeric::SetMinimumValue - Min value specified is greater than the maximum value.  This value will not be set.");
    if (fMin <= GetMaximumValue()) {
        m_fMinValue = fMin;
    }
    if (m_fCurrentValue < m_fMinValue) {
        m_fCurrentValue = m_fMinValue;
    }
}





// match: 0x00FE2EC0
// Asura_GUIMenu_Widget_Numeric::SetMinAndMaxValue
void Asura_GUIMenu_Widget_Numeric::SetMinAndMaxValue(float fMin, float fMax)
{
    ASURA_ASSERT(fMin<=fMax, "Asura_GUIMenu_Widget_Numeric::SetMinAndMaxValue - minimum should be less than maximum");
    m_fMinValue = Asura_Maths::Min<float>(fMin, fMax);
    m_fMaxValue = Asura_Maths::Max<float>(fMin, fMax);
} // pdbx: the closing brace's line entry is line 1019

// match: 0x00FE2FB0
// Asura_GUIMenu_Widget_Numeric::SetValue
void Asura_GUIMenu_Widget_Numeric::SetValue(const float fValue)
{
    m_fCurrentValue = Asura_Maths::ClampToRange<float>(fValue, m_fMinValue, m_fMaxValue);
}

// match: 0x00FE3030
// Asura_GUIMenu_Widget_Numeric::SetStepValue
void Asura_GUIMenu_Widget_Numeric::SetStepValue(float fStep)
{
    if (GetMaximumValue() == FLT_MAX || GetMinimumValue() == -FLT_MAX) {
        m_fStepValue = fStep;
        return;
    }
    float fRange = GetMaximumValue() - GetMinimumValue();





    ASURA_ASSERT(fStep <= fRange, "Asura_GUIMenu_Widget_Numeric::SetStepValue - Step specified is greater than the range given by Min & Max.");
    if (fStep <= fRange) {
        m_fStepValue = fStep;
    }
}

// pdbx: overlap: the first line entry of Asura_GUIMenu_Widget_Numeric::GetStepValue is line 1052, but line 1054 is the first free one
// match: 0x00FE3180
// Asura_GUIMenu_Widget_Numeric::GetStepValue
float Asura_GUIMenu_Widget_Numeric::GetStepValue() const
{
    return m_fStepValue;
} // pdbx: the closing brace's line entry is line 1054
// pdbx: overlap: the first line entry of Asura_GUIMenu_Widget_Numeric::AddStep is line 1059, but line 1061 is the first free one
// match: 0x00FE31C0
// Asura_GUIMenu_Widget_Numeric::AddStep
void Asura_GUIMenu_Widget_Numeric::AddStep()
{
} // pdbx: the closing brace's line entry is line 1060
// pdbx: overlap: the first line entry of Asura_GUIMenu_Widget_Numeric::SubstractStep is line 1065, but line 1067 is the first free one
// match: 0x00FE3200
// Asura_GUIMenu_Widget_Numeric::SubstractStep
void Asura_GUIMenu_Widget_Numeric::SubstractStep()
{
} // pdbx: the closing brace's line entry is line 1066
// pdbx: overlap: the first line entry of Asura_GUIMenu_Widget_Numeric::StartDecrementFlash is line 1071, but line 1073 is the first free one
// match: 0x00FE3240
// Asura_GUIMenu_Widget_Numeric::StartDecrementFlash
void Asura_GUIMenu_Widget_Numeric::StartDecrementFlash()
{
    m_fDecFlashTimerCountdown = GetFlashTime();
} // pdbx: the closing brace's line entry is line 1073
// pdbx: overlap: the first line entry of Asura_GUIMenu_Widget_Numeric::StartIncrementFlash is line 1078, but line 1080 is the first free one
// match: 0x00FE32A0
// Asura_GUIMenu_Widget_Numeric::StartIncrementFlash
void Asura_GUIMenu_Widget_Numeric::StartIncrementFlash()
{
    m_fIncFlashTimerCountdown = GetFlashTime();
} // pdbx: the closing brace's line entry is line 1080







// match: 0x00FE3300
// Asura_GUIMenu_Widget_Numeric::SetupDefaultElements
void Asura_GUIMenu_Widget_Numeric::SetupDefaultElements()
{
}



































































// match: 0x00FE3340
// Asura_GUIMenu_Widget_Numeric::SetDecrementImage
void Asura_GUIMenu_Widget_Numeric::SetDecrementImage(Asura_GUIMenu_Element_Image *pxDecImage)
{
    unsigned int u;
    Asura_GUIMenu_Root *pxItem;
    bool bFound = false;

    for (u = 0u; u < GetContainerCount(); u++) {
        pxItem = GetContainerItem(u);
        if (pxDecImage == pxItem) {
            bFound = true;
            break;
        }
    }

    if (bFound == true) {
        m_pxDecImage = pxDecImage;
    }
}






// match: 0x00FE3400
// Asura_GUIMenu_Widget_Numeric::SetIncrementImage
void Asura_GUIMenu_Widget_Numeric::SetIncrementImage(Asura_GUIMenu_Element_Image *pxIncImage)
{
    unsigned int u;
    Asura_GUIMenu_Root *pxItem;
    bool bFound = false;

    for (u = 0u; u < GetContainerCount(); u++) {
        pxItem = GetContainerItem(u);
        if (pxIncImage == pxItem) {
            bFound = true;
            break;
        }
    }

    if (bFound == true) {
        m_pxIncImage = pxIncImage;
    }
}






// match: 0x00FE34C0
// Asura_GUIMenu_Widget_Numeric::SetFeedbackTextElement
void Asura_GUIMenu_Widget_Numeric::SetFeedbackTextElement(Asura_GUIMenu_Element_Text *pxFeedbackText)
{
    unsigned int u;
    Asura_GUIMenu_Root *pxItem;
    bool bFound = false;

    ASURA_ASSERT(pxFeedbackText != NULL, "Asura_GUIMenu_Widget_Numeric::SetFeedbackTextElement - Passed value is null");

    for (u = 0u; u < GetContainerCount(); u++) {
        pxItem = GetContainerItem(u);
        if (pxFeedbackText == pxItem) {
            bFound = true;
            break;
        }
    }





    ASURA_ASSERT(bFound == true, "Asura_GUIMenu_Widget_Numeric::SetFeedbackTextElement - the passed image pointer is not a child of this widget");
    if (bFound == true) {
        m_pxFeedbackText = pxFeedbackText;
    }
}


// match: 0x00FE3640
// Asura_GUIMenu_Widget_Numeric::SetFeedbackTextAsInteger
void Asura_GUIMenu_Widget_Numeric::SetFeedbackTextAsInteger()
{
    m_bDisplayAsInteger = true;
}

// match: 0x00FE3690
// Asura_GUIMenu_Widget_Numeric::SetFeedbackTextAsFloatingPoint
void Asura_GUIMenu_Widget_Numeric::SetFeedbackTextAsFloatingPoint()
{
    m_bDisplayAsInteger = false;
}

// match: 0x00FE36E0
// Asura_GUIMenu_Widget_Numeric::IsFeedbackTextInteger
bool Asura_GUIMenu_Widget_Numeric::IsFeedbackTextInteger() const
{
    return m_bDisplayAsInteger;
}

// match: 0x00FE3720
// Asura_GUIMenu_Widget_Numeric::SetFeedbackTextFloatingPointPrecision
void Asura_GUIMenu_Widget_Numeric::SetFeedbackTextFloatingPointPrecision(unsigned int uPrecision)
{
    ASURA_ASSERT(uPrecision < ASURA_GUIMENU_WIDGET_NUMERIC_PRECISION_MAX, "Asura_GUIMenu_Widget_Numeric::SetFeedbackTextFloatingPointPrecision - Precision passed is invalid.");
    if (uPrecision < 6u) {

        m_uFloatingPointPrecision = uPrecision;
    }
}

// match: 0x00FE37E0
// Asura_GUIMenu_Widget_Numeric::GetFeedbackTextFloatingPointPrecision
unsigned int Asura_GUIMenu_Widget_Numeric::GetFeedbackTextFloatingPointPrecision() const
{
    return m_uFloatingPointPrecision;
}

// match: 0x00FE3820
// Asura_GUIMenu_Widget_Numeric::SetFlashTime
void Asura_GUIMenu_Widget_Numeric::SetFlashTime(float fFlashTime)
{
    m_fFlashTimerStartVal = fFlashTime;
}

// match: 0x00FE3870
// Asura_GUIMenu_Widget_Numeric::GetFlashTime
float Asura_GUIMenu_Widget_Numeric::GetFlashTime() const
{
    return m_fFlashTimerStartVal;
}

// match: 0x00FE38B0
// Asura_GUIMenu_Widget_Numeric::IsFeedbackTextFloatingPoint
bool Asura_GUIMenu_Widget_Numeric::IsFeedbackTextFloatingPoint() const
{
    return m_bDisplayAsInteger == 0;
}

// match: 0x00FE3900
// Asura_GUIMenu_Widget_Numeric::SetNumericFlags
void Asura_GUIMenu_Widget_Numeric::SetNumericFlags(unsigned int uNumericFlags)
{
    m_uNumericFlags = uNumericFlags;
}

// match: 0x00FE3950
// Asura_GUIMenu_Widget_Numeric::SetNumericFlag
void Asura_GUIMenu_Widget_Numeric::SetNumericFlag(unsigned int uNumericFlag, bool bTrueOrFalse)
{
    if (bTrueOrFalse) {
        m_uNumericFlags |= uNumericFlag;
    } else {
        m_uNumericFlags &= (0xFFFFFFFFu - uNumericFlag);
    }
}



// pdbx: overlap: the first line entry of Asura_GUIMenu_Widget_Numeric::GetNumericFlags is line 1325, but line 1322 is the first free one
// match: 0x00FE39D0
// Asura_GUIMenu_Widget_Numeric::GetNumericFlags
unsigned int Asura_GUIMenu_Widget_Numeric::GetNumericFlags() const
{
    return m_uNumericFlags;
} // pdbx: the closing brace's line entry is line 1327
// pdbx: overlap: the first line entry of Asura_GUIMenu_Widget_Numeric::GetNumericFlagsAsPtr is line 1332, but line 1329 is the first free one
// match: 0x00FE3A10
// Asura_GUIMenu_Widget_Numeric::GetNumericFlagsAsPtr
unsigned int *Asura_GUIMenu_Widget_Numeric::GetNumericFlagsAsPtr()
{
    return &m_uNumericFlags;
} // pdbx: the closing brace's line entry is line 1334
// pdbx: overlap: the first line entry of Asura_GUIMenu_Widget_Numeric::IsNumericFlagSet is line 1339, but line 1336 is the first free one
// match: 0x00FE3A50
// Asura_GUIMenu_Widget_Numeric::IsNumericFlagSet
bool Asura_GUIMenu_Widget_Numeric::IsNumericFlagSet(unsigned int uNumericFlag) const
{
    return (m_uNumericFlags & uNumericFlag) != 0;
} // pdbx: the closing brace's line entry is line 1341
// pdbx: overlap: the first line entry of Asura_GUIMenu_Widget_Numeric::ReadFromChunkStream is line 1346, but line 1343 is the first free one
// match: 0x00FE3AA0
// Asura_GUIMenu_Widget_Numeric::ReadFromChunkStream
void Asura_GUIMenu_Widget_Numeric::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_GUIMenu_Root *pxParentObject, unsigned int uChunkVersion)
{
    float fMax;
    float fMin;
    float fTemp;
    unsigned int uDisplayAsInt;
    unsigned int uPrecision;
    unsigned int uHashDecImage;
    unsigned int uHashIncImage;
    unsigned int uHashTextFeedback;
    Asura_GUIMenu_Root *pxTempRoot;
    Asura_GUIMenu_Widget_Base::ReadFromChunkStream(xStream, pxParentObject, 0xFFFFFFFFu);
    ReadAllChildObjects(xStream, this);
    fMax = 0.0f;
    xStream >> fMax;
    if (fMax == -2.14748365e+09f) {
        fMax = 2.14748365e+09f;
    }
    fMin = 0.0f;
    xStream >> fMin;
    SetMinAndMaxValue(fMin, fMax);
    fTemp = 0.0f;
    xStream >> fTemp;
    SetStepValue(fTemp);
    xStream >> m_xFlashColour.m_fR;
    xStream >> m_xFlashColour.m_fG;
    xStream >> m_xFlashColour.m_fB;
    xStream >> m_xFlashColour.m_fA;
    xStream >> m_fFlashTimerStartVal;



    xStream >> uDisplayAsInt;

    if (uDisplayAsInt == 1u) {

        SetFeedbackTextAsInteger();

    } else {

        SetFeedbackTextAsFloatingPoint();
    }


    xStream >> uPrecision;
    SetFeedbackTextFloatingPointPrecision(uPrecision);


    uHashDecImage = 0u;
    uHashIncImage = 0u;
    uHashTextFeedback = 0u;

    xStream >> uHashDecImage;
    xStream >> uHashIncImage;
    xStream >> uHashTextFeedback;

    pxTempRoot = NULL;

    if (uHashDecImage != 0u) {

        pxTempRoot = FindContainerItemByID(uHashDecImage);
        SetDecrementImage(static_cast<Asura_GUIMenu_Element_Image *>(pxTempRoot));
    }

    if (uHashIncImage != 0u) {

        pxTempRoot = FindContainerItemByID(uHashIncImage);
        SetIncrementImage(static_cast<Asura_GUIMenu_Element_Image *>(pxTempRoot));
    }

    if (uHashTextFeedback != 0u) {

        pxTempRoot = FindContainerItemByID(uHashTextFeedback);


        if (pxTempRoot != NULL) {

            SetFeedbackTextElement(static_cast<Asura_GUIMenu_Element_Text *>(pxTempRoot));

        } else {


            __Asura_OutputToDebugger("GUIMenu: no feedback text for numeric widget %s\n", GetNameAsChar());
        }
    }




    if (uChunkVersion >= 1u) {


        m_xConsoleVar.ReadFromChunkStream(xStream);
    }

    if (uChunkVersion >= 2u) {

        xStream >> m_fInitialRepeatDelay;
        xStream >> m_fSecondaryRepeatDelay;
    }

    if (uChunkVersion >= 3u) {

        xStream >> m_uNumericFlags;
    }

    if (uChunkVersion < 4u) {


        m_uNumericFlags = m_uNumericFlags | 4;
    }
}



































































































































































// match: 0x00FE3F00
// Asura_GUIMenu_Widget_Numeric::RemoveFromThisContainer
bool Asura_GUIMenu_Widget_Numeric::RemoveFromThisContainer(Asura_GUIMenu_Root *pxObject)
{
    if (m_pxDecImage == pxObject) {
        m_pxDecImage = NULL;
    }
    if (m_pxIncImage == pxObject) {
        m_pxIncImage = NULL;
    }
    if (m_pxFeedbackText == pxObject) {
        m_pxFeedbackText = NULL;
    }
    return Asura_GUIMenu_Root::RemoveFromThisContainer(pxObject);
} // pdbx: the closing brace's line entry is line 1632
// pdbx: overlap: the first line entry of Asura_GUIMenu_Widget_Numeric::InitFromConsoleVar is line 1639, but line 1637 is the first free one
// match: 0x00FE3FC0
// Asura_GUIMenu_Widget_Numeric::InitFromConsoleVar
void Asura_GUIMenu_Widget_Numeric::InitFromConsoleVar()
{
    if (m_xConsoleVar.GetName().IsBlank()) {
        return;
    }

    Asura_CommandConsole_VarRepository::Var *pxVar = Asura_CommandConsole_VarRepository::Find(m_xConsoleVar.GetHash());
    if (pxVar == NULL) {














        ASURA_ASSERTF(false, "failed to find console var %s", m_xConsoleVar.GetName().GetString());
        return;
    }

    m_xConsoleVar.Update();
    if (pxVar->GetType() == Asura_CommandConsole_VarRepository::Var::TYPE_INT) {
        if (IsNumericFlagSet(4u)) {
            SetMinAndMaxValue(static_cast<float>(pxVar->m_xData.iLowerLimit), static_cast<float>(pxVar->m_xData.iUpperLimit));
        }
        int iValue;
        m_xConsoleVar.GetIntValue(iValue);
        m_fCurrentValue = static_cast<float>(iValue);
    } else if (pxVar->GetType() == Asura_CommandConsole_VarRepository::Var::TYPE_FLOAT) {
        if (IsNumericFlagSet(4u)) {
            SetMinAndMaxValue(pxVar->m_xData.fLowerLimit, pxVar->m_xData.fUpperLimit);
        }
        m_xConsoleVar.GetFloatValue(m_fCurrentValue);
    } else {








        ASURA_ASSERTF(false, "console var %s for numerical widget is not int or float type", m_xConsoleVar.GetName().GetString());
    }
}


// pdbx: overlap: the first line entry of Asura_GUIMenu_Widget_Numeric::SetConsoleVar is line 1695, but line 1696 is the first free one
// match: 0x00FE42D0
// Asura_GUIMenu_Widget_Numeric::SetConsoleVar
void Asura_GUIMenu_Widget_Numeric::SetConsoleVar(Asura_CommandConsole_VarRepository::Var *pxVar) const
{
    if (pxVar == NULL) {
        return;
    }
    if (pxVar->GetType() == Asura_CommandConsole_VarRepository::Var::TYPE_INT) {
        m_xConsoleVar.SetIntValue((int)m_fCurrentValue);
        return;
    }
    if (pxVar->GetType() == Asura_CommandConsole_VarRepository::Var::TYPE_FLOAT) {
        m_xConsoleVar.SetFloatValue(m_fCurrentValue);
    }
} // pdbx: the closing brace's line entry is line 1709
// pdbx: overlap: the first line entry of Asura_GUIMenu_Widget_Numeric::UpdateRangeFromConsoleVar is line 1714, but line 1712 is the first free one



// match: 0x00FE4390
// Asura_GUIMenu_Widget_Numeric::UpdateRangeFromConsoleVar
void Asura_GUIMenu_Widget_Numeric::UpdateRangeFromConsoleVar(Asura_CommandConsole_VarRepository::Var *pxVar)
{
    if (pxVar == NULL) {
        return;
    }
    if (IsNumericFlagSet(4u)) {
        if (pxVar->GetType() == Asura_CommandConsole_VarRepository::Var::TYPE_INT) {
            SetMinAndMaxValue(static_cast<float>(pxVar->m_xData.iLowerLimit), static_cast<float>(pxVar->m_xData.iUpperLimit));
        } else if (pxVar->GetType() == Asura_CommandConsole_VarRepository::Var::TYPE_FLOAT) {
            SetMinAndMaxValue(pxVar->m_xData.fLowerLimit, pxVar->m_xData.fUpperLimit);
        } else {








            ASURA_ASSERTF(false, "console var %s for numerical widget is not int or float type", m_xConsoleVar.GetName().GetString());
        }
    }
}

// match: 0x00FE4510
// Asura_GUIMenu_Widget_Numeric::SetConsoleVarName
void Asura_GUIMenu_Widget_Numeric::SetConsoleVarName(char *pcVarName)
{
    m_xConsoleVar.SetName(pcVarName);
}

// pdbx: globals the PDB places in Asura_GUIMenu_Widget_Numeric.obj (their lines are not recorded):
//   0x01A2EBFC  Asura_GUIMenu_Root::ConvertOldStyleFlagsMappings g_axConvertNumericStyleFlags[7];

// pdbx: functions the PDB places in Asura_GUIMenu_Widget_Numeric.obj whose lines are in other files (or that have none):
//   0x00FE1BB0  Asura_GUIMenu_Widget_Numeric::GetMaximumValue  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_widget_numeric.h:105
//   0x00FE1BF0  Asura_GUIMenu_Widget_Numeric::GetMinimumValue  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_widget_numeric.h:106
//   0x00FE1190  Asura_GUIMenu_Widget_Numeric::GetFeedbackTextElement  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_widget_numeric.h:135
//   0x00FE11D0  Asura_GUIMenu_Widget_Numeric::GetIncrementImageElement  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_widget_numeric.h:136
//   0x00FE1210  Asura_GUIMenu_Widget_Numeric::GetDecrementImageElement  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_widget_numeric.h:137
//   0x00FE45B0  Asura_Maths::Max<float>  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:57
//   0x00FE4620  Asura_Maths::Min<float>  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:63
//   0x00FE0C40  Asura_Maths::FloatToInt  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:274
//   0x00FE2590  Asura_Maths::FtoD  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:305
//   0x00FE0980  Asura_GUIMenu_Widget_Numeric::`scalar deleting destructor'  (no line entries)
