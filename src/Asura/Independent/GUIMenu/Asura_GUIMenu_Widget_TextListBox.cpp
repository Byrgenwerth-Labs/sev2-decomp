#include "GUIMenu/Asura_GUIMenu_Widget_TextListBox.h"
#include "GUIMenu/Asura_GUIMenu_Element_Text.h"
#include "GUIMenu/Asura_GUIMenu_Element_Image.h"
#include "GUIMenu/Asura_GUIMenu_Element_Path.h"
#include "GUIMenu/Asura_GUIMenu_System.h"
#include "GUIMenu/Asura_GUIMenu_Audio.h"
#include "GUIMenu/Asura_Profiling_GUIMenu.h"
#include "Core/Asura_Timers.h"
#include "Core/Asura_Maths.h"
#include "Core/Asura_String.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"

// data: 0x01972480
static const float fASURA_GUIMENU_HIGHLIGHTFADEMAX = 1.0f;
// data: 0x01972484
static const float fASURA_GUIMENU_HIGHLIGHTFADEMIN = 0.5f;
// data: 0x01972488
static const float fASURA_GUIMENU_FADERATE = 1.0f;

// data: 0x01BACF70
Asura_GUIMenu_Widget_TextListBox *Asura_GUIMenu_Widget_TextListBox::s_pxThis = NULL;

// data: 0x01A2ED18
Asura_GUIMenu_Root::ConvertOldStyleFlagsMappings g_axConvertTextListBoxStyleFlags[11] = {
    { 65536, Asura_GUIMenu_Root::ASURA_GUIMENU_WIDGET_TEXTLISTBOX_STYLE_FLAG_WIDTH },
    { 131072, Asura_GUIMenu_Root::ASURA_GUIMENU_WIDGET_TEXTLISTBOX_STYLE_FLAG_HEIGHT },
    { 262144, Asura_GUIMenu_Root::ASURA_GUIMENU_WIDGET_TEXTLISTBOX_STYLE_FLAG_MAX_ALLOWED_ENTRIES },
    { 524288, Asura_GUIMenu_Root::ASURA_GUIMENU_WIDGET_TEXTLISTBOX_STYLE_FLAG_MAX_DISPLAY_ENTRIES },
    { 1048576, Asura_GUIMenu_Root::ASURA_GUIMENU_WIDGET_TEXTLISTBOX_STYLE_FLAG_RENDER_FLAGS },
    { 2097152, Asura_GUIMenu_Root::ASURA_GUIMENU_WIDGET_TEXTLISTBOX_STYLE_FLAG_FLASH_DETAILS },
    { 4194304, Asura_GUIMenu_Root::ASURA_GUIMENU_WIDGET_TEXTLISTBOX_STYLE_FLAG_CONTROL_REPEAT },
    { 8388608, Asura_GUIMenu_Root::ASURA_GUIMENU_WIDGET_TEXTLISTBOX_STYLE_FLAG_FONT },
    { 16777216, Asura_GUIMenu_Root::ASURA_GUIMENU_WIDGET_TEXTLISTBOX_STYLE_FLAG_POPULATION_FUNCTION },
    { 33554432, Asura_GUIMenu_Root::ASURA_GUIMENU_WIDGET_TEXTLISTBOX_STYLE_FLAG_COMMAND_MANAGER },
    { 0, Asura_GUIMenu_Root::ASURA_GUIMENU_STYLE_MAX_FLAGS },
};










// data: 0x01BACF7C
static const float fASURA_GUIMENU_FADEPERSECOND = (fASURA_GUIMENU_HIGHLIGHTFADEMAX - fASURA_GUIMENU_HIGHLIGHTFADEMIN) / fASURA_GUIMENU_FADERATE;































































// match: 0x00FEBCA0
Asura_GUIMenu_Widget_TextListBox::Asura_GUIMenu_Widget_TextListBox()
: m_fElapsedTime(0.0f)
, m_uButtonRepeatPhase(0)
, m_fCurrentRepeatDelay(0.0f)
, m_fInitialRepeatDelay(0.5f)
, m_fSecondaryRepeatDelay(0.2f)
, m_pxEntries(NULL)
, m_pxBoundingRects(NULL)
, m_pxDecImage(NULL)
, m_pxIncImage(NULL)
, m_pxScrollBar(NULL)
, m_bDragging(false)
, m_fDecFlashTimerCountdown(0.0f)
, m_fIncFlashTimerCountdown(0.0f)
, m_fFlashTimerStartVal(0.1f)
, m_uEntryCount(0)
, m_uSelectedIndex(0xFFFFFFFFu)
, m_uOldSelectedIndex(0xFFFFFFFFu)
, m_fDisplayListOffsetY(0.0f)
, m_fDisplayTargetOffsetY(0.0f)
, m_fMoveDir(0.0f)
, m_uMaxAllowedEntries(0)
, m_uMaxDisplayedEntries(1)
, m_fEntryGapY(0.0f)
, m_fFontScale(1.0f)
, m_fTextScrollRate(0.0f)
, m_uTextRenderFlags(0)
, m_bDirtyRect(false)
, m_bFadeUp(false)
, m_fFadeAmount(1.0f)
{
    m_usType = 2005;
    m_xFlashColour.Set(1.0f, 1.0f, 1.0f, 1.0f);
}

// match: 0x00FEC040
Asura_GUIMenu_Widget_TextListBox::~Asura_GUIMenu_Widget_TextListBox()
{
    DeAllocateEntryList();
}

// match: 0x00FEC0F0
void Asura_GUIMenu_Widget_TextListBox::Render(unsigned int uState)
{
    Asura_RGBA xTempColour;
    Asura_RGBA xOldColour;
    unsigned int uDecColBackup = 0xFFFFFFFFu;
    unsigned int uIncColBackup = 0xFFFFFFFFu;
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
    for (unsigned int u = 0; u < m_uEntryCount; u++) {
        if (u == m_uSelectedIndex && GetCurrentState() == ASURA_GUIMENU_WIDGET_STATE_HILIGHTED) {
            xTempColour = m_pxEntries[u].GetColour();
            xOldColour = xTempColour;
            Asura_RGBA xNewColour(m_xFlashColour);
            xNewColour.m_fA = m_fFadeAmount;
            m_pxEntries[u].SetColour(xNewColour);
            if (GetCurrentState() == ASURA_GUIMENU_WIDGET_STATE_HILIGHTED) {
                if (m_bFadeUp) {
                    m_fFadeAmount += Asura_Timers::GetFrameTime() * fASURA_GUIMENU_FADEPERSECOND;
                    if (m_fFadeAmount >= fASURA_GUIMENU_HIGHLIGHTFADEMAX) {
                        m_fFadeAmount = fASURA_GUIMENU_HIGHLIGHTFADEMAX;
                        m_bFadeUp = false;
                    }
                } else {
                    m_fFadeAmount -= Asura_Timers::GetFrameTime() * fASURA_GUIMENU_FADEPERSECOND;
                    if (m_fFadeAmount <= fASURA_GUIMENU_HIGHLIGHTFADEMIN) {
                        m_fFadeAmount = fASURA_GUIMENU_HIGHLIGHTFADEMIN;
                        m_bFadeUp = true;
                    }
                }
            }
        }
        m_pxEntries[u].Render(uState);
        if (u == m_uSelectedIndex && GetCurrentState() == ASURA_GUIMENU_WIDGET_STATE_HILIGHTED) {
            m_pxEntries[u].SetColour(&xOldColour);
        }
    }
}

// match: 0x00FEC650
void Asura_GUIMenu_Widget_TextListBox::Update(float fElapsedTime)
{
    m_fElapsedTime = fElapsedTime;

    Asura_GUIMenu_Widget_Base::Update(fElapsedTime);

    m_uOldSelectedIndex = m_uSelectedIndex;

    ClearAllEntries();
    s_pxThis = this;

    char acBuffer[12];
    for (unsigned int u = 0; u < m_uMaxAllowedEntries; u++) {
        Asura_PrintfToBfr(acBuffer, "%u", 12, true, u);
        m_xPopulationFunction.Execute(acBuffer, AddTextElementCallback);
    }
    s_pxThis = NULL;

    if (m_uEntryCount != 0 && m_uOldSelectedIndex != 0xFFFFFFFFu) {
        m_uSelectedIndex = Asura_Maths::Min<unsigned int>(m_uOldSelectedIndex, m_uEntryCount - 1);
    }

    if (GetCurrentState() != ASURA_GUIMENU_WIDGET_STATE_DISABLED) {
        UpdateEntryObjectBounds();

        if (m_fMoveDir != 0.0f) {
            m_bDirtyRect = true;
            m_fDisplayTargetOffsetY += 7.0f * fElapsedTime * m_fMoveDir;

            if (m_fMoveDir > 0.0f && m_fDisplayTargetOffsetY > m_fDisplayListOffsetY) {
                m_fDisplayTargetOffsetY = m_fDisplayListOffsetY;
                m_fMoveDir = 0.0f;
            }

            if (m_fMoveDir < 0.0f && m_fDisplayTargetOffsetY < m_fDisplayListOffsetY) {
                m_fDisplayTargetOffsetY = m_fDisplayListOffsetY;
                m_fMoveDir = 0.0f;
            }
        }
    }

    UpdateIcons();
    UpdateFlashingElements();
}

// match: 0x00FEC980
Asura_GUIMenu_Widget_Base *Asura_GUIMenu_Widget_TextListBox::FindSelectableWidgetAtPos(const Asura_Vector_2 &xPos)
{
    if (IsSelectable()) {
        for (unsigned int u = 0; u < m_uEntryCount; u++) {
            if ((m_fDisplayTargetOffsetY - 0.5f) < u && (m_fDisplayTargetOffsetY - 0.5f + m_uMaxDisplayedEntries) > u) {
                if (m_pxEntries[u].ContainsPos(xPos - m_pxBoundingRects[u].GetTopLeft())) {
                    return this;
                }
            }
        }
    }
    return Asura_GUIMenu_Widget_Base::FindSelectableWidgetAtPos(xPos);
}

// match: 0x00FECB50
Asura_GUIMenu_Root *Asura_GUIMenu_Widget_TextListBox::GetResizeChild(const unsigned int u)
{
    Asura_GUIMenu_Root *pxRtn = NULL;
    if (u < Asura_GUIMenu_Root::GetResizeChildCount()) {
        pxRtn = Asura_GUIMenu_Root::GetResizeChild(u);
    } else if (u < Asura_GUIMenu_Root::GetResizeChildCount() + m_uEntryCount) {
        pxRtn = &m_pxEntries[u - Asura_GUIMenu_Root::GetResizeChildCount()];
    }
    return pxRtn;
}

// match: 0x00FECC10
unsigned int Asura_GUIMenu_Widget_TextListBox::GetResizeChildCount() const
{
    return Asura_GUIMenu_Root::GetResizeChildCount() + m_uEntryCount;
}

// match: 0x00FECC70
void Asura_GUIMenu_Widget_TextListBox::Copy(const Asura_GUIMenu_Root *pxSource)
{
    Asura_GUIMenu_Widget_Base::Copy(pxSource);
    const Asura_GUIMenu_Widget_TextListBox *pxSourceTextListBox = static_cast<const Asura_GUIMenu_Widget_TextListBox *>(pxSource);
    SetInitialControlRepeatDelay(pxSourceTextListBox->GetInitialControlRepeatDelay());
    SetSecondaryControlRepeatDelay(pxSourceTextListBox->GetSecondaryControlRepeatDelay());
    SetTextScrollRate(pxSourceTextListBox->GetTextScrollRate());
    SetMaxDisplayedEntries(pxSourceTextListBox->GetMaxDisplayedEntries());
    SetFontByName(pxSourceTextListBox->GetFontName().GetString());
    SetFontScale(pxSourceTextListBox->GetFontScale());
    SetTextRenderFlags(pxSourceTextListBox->GetTextRenderFlags());
    m_xCommandManager.Copy(&pxSourceTextListBox->m_xCommandManager);
    m_xPopulationFunction.Copy(&pxSourceTextListBox->m_xPopulationFunction);
    SetFlashColour(pxSourceTextListBox->m_xFlashColour.ToUIntRGBA(false));
    SetFlashTime(pxSourceTextListBox->m_fFlashTimerStartVal);
    m_xInitValueVar.Copy(&pxSourceTextListBox->m_xInitValueVar);
    SetMaxAllowedEntries(pxSourceTextListBox->GetMaxAllowedEntries());
}

// match: 0x00FED100
void Asura_GUIMenu_Widget_TextListBox::Resize(const Asura_Bounding_Rectangle &xBounds)
{
    Asura_GUIMenu_Root::Resize(xBounds);
    for (unsigned int u = 0; u < m_uMaxAllowedEntries; u++) {
        m_pxEntries[u].SetTextRenderFlag(32768u, GetTextRenderFlag(32768u));
    }
}

// match: 0x00FED1C0
void Asura_GUIMenu_Widget_TextListBox::UpdateIcons()
{
    bool bDisableDisplayDec = false;
    bool bDisableDisplayInc = false;
    if (m_pxScrollBar != NULL) {
        if (m_fDisplayTargetOffsetY <= 0.0f) {
            bDisableDisplayDec = true;
        }
        if (m_fDisplayTargetOffsetY > static_cast<float>(m_uEntryCount) - static_cast<float>(m_uMaxDisplayedEntries + 1)) {
            bDisableDisplayInc = true;
        }
        float fVal = 0.0f;
        float fMax = static_cast<float>(m_uEntryCount) - static_cast<float>(m_uMaxDisplayedEntries);
        if (fMax >= 1.0f) {
            fVal = m_fDisplayTargetOffsetY / fMax;
        }
        m_pxScrollBar->SetCurrentPathValue(fVal);
    } else {
        if (m_uSelectedIndex == 0) {
            bDisableDisplayDec = true;
        }
        if (m_uSelectedIndex >= m_uMaxAllowedEntries - 1) {
            bDisableDisplayInc = true;
        }
    }
    if (m_pxDecImage != NULL) {
        m_pxDecImage->SetRenderingDisabledFlag(bDisableDisplayDec, false);
    }
    if (m_pxIncImage != NULL) {
        m_pxIncImage->SetRenderingDisabledFlag(bDisableDisplayInc, false);
    }
}

// match: 0x00FED3F0
void Asura_GUIMenu_Widget_TextListBox::UpdateFlashingElements()
{
    if (m_fDecFlashTimerCountdown > 0.0f) {
        m_fDecFlashTimerCountdown -= m_fElapsedTime;
    }

    if (m_fIncFlashTimerCountdown > 0.0f) {
        m_fIncFlashTimerCountdown -= m_fElapsedTime;
    }
}

// match: 0x00FED4B0
void Asura_GUIMenu_Widget_TextListBox::StartDecrementFlash()
{
    m_fDecFlashTimerCountdown = GetFlashTime();
}

// match: 0x00FED510
void Asura_GUIMenu_Widget_TextListBox::StartIncrementFlash()
{
    m_fIncFlashTimerCountdown = GetFlashTime();
}

// match: 0x00FED570
void Asura_GUIMenu_Widget_TextListBox::UpdateEntryObjectBounds()
{
    if (m_pxBoundingRects == NULL) {
        return;
    }
    if (m_bDirtyRect == true) {
        float fOffsetY = -m_fDisplayTargetOffsetY * m_fEntryGapY;
        float fTextHeightSum = 0.0f;
        Asura_Bounding_Rectangle xParentBounds = GetUnscaledLocalBounds();
        xParentBounds.Displace(xParentBounds.GetTopLeft() * -1.0f);
        for (unsigned int u = 0; u < m_uEntryCount; u++) {
            m_pxBoundingRects[u].MinX = 0.0f;
            m_pxBoundingRects[u].MinY = fOffsetY;
            m_pxBoundingRects[u].MaxX = GetUnscaledLocalBounds().GetWidth();
            m_pxBoundingRects[u].MaxY = fOffsetY + m_fEntryGapY;
            if (m_pxEntries[u].GetType() == 1002) {
                Asura_GUIMenu_Element_Text *pxTextElement = &m_pxEntries[u];
                pxTextElement->SetTextRenderFlag(32u, false);
                pxTextElement->SetTextRenderFlag(64u, false);
                if (m_pxBoundingRects[u].MinY < 0.0f) {
                    pxTextElement->SetOffsetY(m_pxBoundingRects[u].MinY);
                } else {
                    pxTextElement->SetOffsetY(0.0f);
                }
            }
            CheckAndClipObjectBounds(xParentBounds, m_pxBoundingRects[u]);
            m_pxEntries[u].SetUnscaledLocalBounds(m_pxBoundingRects[u]);
            fOffsetY += m_fEntryGapY;
            if (!m_pxEntries[u].IsBlank()) {
                fTextHeightSum += m_fEntryGapY;
            }
        }
        if ((GetTextRenderFlags() & (32 | 64)) && fTextHeightSum < GetUnscaledLocalBounds().GetHeight()) {
            Asura_Vector_2 xOffset(0.0f, GetUnscaledLocalBounds().GetHeight() - fTextHeightSum);
            if (GetTextRenderFlag(64u)) {
                xOffset.y *= 0.5f;
            }
            for (unsigned int u = 0; u < m_uEntryCount; u++) {
                m_pxBoundingRects[u].Displace(xOffset);
            }
        }
        SetScaledWorldBounds(GetScaledWorldBounds());
        m_bDirtyRect = false;
    }
}

// match: 0x00FEDAB0
void Asura_GUIMenu_Widget_TextListBox::CheckAndClipObjectBounds(const Asura_Bounding_Rectangle &xParentBounds, Asura_Bounding_Rectangle &xChildBounds)
{
    if (xChildBounds.MinY > xParentBounds.MaxY || xChildBounds.MaxY < xParentBounds.MinY || xChildBounds.MinX > xParentBounds.MaxX || xChildBounds.MaxX < xParentBounds.MinX) {
        xChildBounds.MinX = xChildBounds.MaxX = xChildBounds.MinY = xChildBounds.MaxY = 0.0f;
        return;
    }
    if (xChildBounds.MaxY > xParentBounds.MaxY) {
        xChildBounds.MaxY = xParentBounds.MaxY;
    }
    if (xChildBounds.MinY < xParentBounds.MinY) {
        xChildBounds.MinY = xParentBounds.MinY;
    }
    if (xChildBounds.MaxX > xParentBounds.MaxX) {
        xChildBounds.MaxX = xParentBounds.MaxX;
    }
    if (xChildBounds.MinX < xParentBounds.MinX) {
        xChildBounds.MinX = xParentBounds.MinX;
    }
}

// match: 0x00FEDC20
bool Asura_GUIMenu_Widget_TextListBox::HandleInputAutoRepeat(bool bHeldValue)
{
    bool bRetVal = bHeldValue;
    if (bHeldValue == true) {
        switch (m_uButtonRepeatPhase) {
        case 1:
            m_fCurrentRepeatDelay -= m_fElapsedTime;
            if (m_fCurrentRepeatDelay < 0.0f) {
                m_fCurrentRepeatDelay += m_fSecondaryRepeatDelay;
                m_uButtonRepeatPhase++;
            } else {
                bRetVal = false;
            }
            break;
        case 2:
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
        m_uButtonRepeatPhase = 0;
        m_fCurrentRepeatDelay = 0.0f;
    }
    return bRetVal;
}

// match: 0x00FEDE10
unsigned int Asura_GUIMenu_Widget_TextListBox::ProcessInputActivity(const Asura_GUIMenu_Input &xInput)
{
    unsigned int uButtonsTrapped = 0;
    const unsigned int uButtonPresses = xInput.m_uButtonPresses;
    unsigned int uMaxDisplayed = GetMaxDisplayedEntries();
    bool bUpPressed = (uButtonPresses & 32768) != 0;
    bool bDownPressed = (uButtonPresses & 0x10000) != 0;
    bool bUpScrolled = ((uButtonPresses & 1) != 0) && !bUpPressed;
    bool bDownScrolled = ((uButtonPresses & 2) != 0) && !bDownPressed;
    if (bUpPressed) {
        uButtonsTrapped |= 32768;
    }
    if (bDownPressed) {
        uButtonsTrapped |= 0x10000;
    }
    bool bPressed = bUpPressed | bDownPressed;
    if (!HandleInputAutoRepeat(bPressed)) {
        bUpPressed = false;
        bDownPressed = false;
    }
    if (xInput.m_bUseCursor && ContainsPos(xInput.m_xCursorPos)) {
        for (unsigned int u = 0; u < m_uEntryCount; u++) {
            if ((m_fDisplayTargetOffsetY - 0.5f) < u && (m_fDisplayTargetOffsetY - 0.5f + m_uMaxDisplayedEntries) > u) {
                if (m_pxEntries[u].ContainsPos(xInput.m_xCursorPos)) {
                    m_uSelectedIndex = u;
                    if (uButtonPresses & 0x40000000) {
                        uButtonsTrapped |= 0x40000000;
                        m_xCommandManager.Execute(16u, m_uSelectedIndex, true);
                    }
                    break;
                }
            }
        }
    }
    if (xInput.m_bUseCursor && (uButtonPresses & 0x40000000) && !(uButtonsTrapped & 0x40000000)) {
        if (m_pxScrollBar != NULL && m_pxScrollBar->ContainsPos(xInput.m_xCursorPos)) {
            uButtonsTrapped |= 0x40000000;
            m_bDragging = true;
        }
        if (m_pxDecImage != NULL && m_pxDecImage->ContainsPos(xInput.m_xCursorPos)) {
            uButtonsTrapped |= 0x40000000;
            if (m_fDisplayListOffsetY >= 1.0f) {
                m_fDisplayListOffsetY -= 1.0f;
                m_fMoveDir = -1.0f;
            }
        }
        if (m_pxIncImage != NULL && m_pxIncImage->ContainsPos(xInput.m_xCursorPos)) {
            uButtonsTrapped |= 0x40000000;
            float fMax = static_cast<float>(m_uEntryCount) - static_cast<float>(m_uMaxDisplayedEntries);
            if (m_fDisplayListOffsetY < fMax) {
                m_fDisplayListOffsetY += 1.0f;
                m_fMoveDir = 1.0f;
            }
        }
    }
    if (m_bDragging) {
        if (xInput.m_bUseCursor && (uButtonPresses & 0x80000000) && m_pxScrollBar != NULL) {
            float fPosition = m_pxScrollBar->GetPathValueNearestPosition(xInput.m_xCursorPos, true);
            float fMax = Asura_Maths::Max<float>(0.0f, static_cast<float>(m_uEntryCount) - static_cast<float>(m_uMaxDisplayedEntries));
            m_fDisplayListOffsetY = static_cast<float>(Asura_Maths::FloatToInt_Near(fPosition * fMax));
            m_fMoveDir = m_fDisplayListOffsetY - m_fDisplayTargetOffsetY;
        } else {
            m_bDragging = false;
        }
    }

    if (bUpPressed || bUpScrolled) {
        if (m_uSelectedIndex > 0) {
            if (!bUpScrolled) {
                m_uSelectedIndex--;
            }
            Asura_GUIMenu_Audio::Play(ASURA_GUIMENU_AUDIO_TYPE_ON_NAVIGATE);
            StartDecrementFlash();
            if (GetFlag(128u) == true) {
                Asura_GUIMenu_System::DispatchMessageA(0xFFFFFFFFu, GetID(), 1u, 2005u, m_uSelectedIndex);
            }
            if (m_uSelectedIndex < static_cast<unsigned int>(Asura_Maths::FloatToInt_Near(m_fDisplayListOffsetY)) || bUpScrolled) {
                m_bDirtyRect = true;
                m_fDisplayListOffsetY -= 1.0f;
                m_fMoveDir = -1.0f;
                if (m_fDisplayListOffsetY < 0.0f) {
                    m_fDisplayListOffsetY = 0.0f;
                }
                if (m_fDisplayTargetOffsetY < 0.0f) {
                    m_fDisplayTargetOffsetY = 0.0f;
                    m_fMoveDir = 0.0f;
                }
            }
        } else {
            Asura_GUIMenu_Audio::Play(ASURA_GUIMENU_AUDIO_TYPE_FAILURE);
        }
    } else if (bDownPressed || bDownScrolled) {
        if (m_uSelectedIndex < m_uEntryCount - 1) {
            if (!bDownScrolled) {
                m_uSelectedIndex++;
            }
            Asura_GUIMenu_Audio::Play(ASURA_GUIMENU_AUDIO_TYPE_ON_NAVIGATE);
            StartIncrementFlash();
            if (GetFlag(128u) == true) {
                Asura_GUIMenu_System::DispatchMessageA(0xFFFFFFFFu, GetID(), 1u, 2005u, m_uSelectedIndex);
            }
            if (m_uSelectedIndex >= static_cast<unsigned int>(Asura_Maths::FloatToInt_Near(m_fDisplayListOffsetY)) + GetMaxDisplayedEntries() || bDownScrolled) {
                m_bDirtyRect = true;
                m_fDisplayListOffsetY += 1.0f;
                m_fMoveDir = 1.0f;
                if (GetEntryCount() < uMaxDisplayed) {
                    m_fDisplayTargetOffsetY = 0.0f;
                    m_fDisplayListOffsetY = 0.0f;
                    m_fMoveDir = 0.0f;
                }
                if (m_fDisplayListOffsetY > static_cast<float>(GetEntryCount() - uMaxDisplayed)) {
                    m_fDisplayListOffsetY = static_cast<float>(GetEntryCount() - uMaxDisplayed);
                }
                if (m_fDisplayTargetOffsetY > static_cast<float>(GetEntryCount() - uMaxDisplayed)) {
                    m_fDisplayTargetOffsetY = static_cast<float>(GetEntryCount() - uMaxDisplayed);
                    m_fMoveDir = 0.0f;
                }
            }
        } else {
            Asura_GUIMenu_Audio::Play(ASURA_GUIMENU_AUDIO_TYPE_FAILURE);
        }
    } else {
        unsigned int uParentButtonsTrapped = Asura_GUIMenu_Widget_Base::ProcessInputActivity(xInput);
        uButtonsTrapped |= uParentButtonsTrapped;
    }
    return uButtonsTrapped;
}

// match: 0x00FEEA60
bool Asura_GUIMenu_Widget_TextListBox::OnInit(const Asura_Message_GUIMenu_Notify *pxMessage)
{
    Asura_GUIMenu_Widget_Base::OnInit(pxMessage);
    if (!m_xInitValueVar.IsBlank()) {
        int iInitVal;
        m_xInitValueVar.GetIntValue(iInitVal);
        m_uSelectedIndex = Asura_Maths::Min<unsigned int>(iInitVal, m_uEntryCount - 1);
        FocusOnSelected();
    }
    Asura_GUIMenu_System::DispatchMessageA(0xFFFFFFFFu, GetID(), 2u, 2005u, 0u);
    return true;
}

// match: 0x00FEEBB0
bool Asura_GUIMenu_Widget_TextListBox::OnDeInit(const Asura_Message_GUIMenu_Notify *)
{
    if (GetFlag(64u) == true) {
        Asura_GUIMenu_System::DispatchMessageA(0xFFFFFFFFu, GetID(), 1u, 2005u, m_uSelectedIndex);
    }
    return true;
}

// match: 0x00FEEC40
bool Asura_GUIMenu_Widget_TextListBox::OnDataChange(const Asura_Message_GUIMenu_Notify *pxMessage)
{
    if (pxMessage->uFromID != GetID() && pxMessage->WidgetType == 2005u) {
        switch ((pxMessage->uActionType >> 16) & 65535) {
        case 1:
            ClearAllEntries();
            break;
        case 2:
            Asura_GUIMenu_System::DispatchMessageA(0xFFFFFFFFu, GetID(), 1u, 2005u, m_uSelectedIndex);
            break;
        case 3:
            if (pxMessage->uData < m_uEntryCount) {
                m_uSelectedIndex = pxMessage->uData;
                FocusOnSelected();
            }
            break;
        }
    }
    return true;
}

// match: 0x00FEED80
void Asura_GUIMenu_Widget_TextListBox::FocusOnSelected()
{
    unsigned int uMaxDispEntries = GetMaxDisplayedEntries();
    m_bDirtyRect = true;
    m_fDisplayListOffsetY = static_cast<float>(m_uSelectedIndex);
    if (m_uSelectedIndex > m_uEntryCount - uMaxDispEntries) {
        m_fDisplayListOffsetY = static_cast<float>(m_uEntryCount - uMaxDispEntries);
    }
    if (m_uSelectedIndex < uMaxDispEntries) {
        m_fDisplayListOffsetY = 0.0f;
    }
    m_fDisplayTargetOffsetY = m_fDisplayListOffsetY;
}

// match: 0x00FEEEB0
bool Asura_GUIMenu_Widget_TextListBox::OnDataRequest(const Asura_Message_GUIMenu_Notify *pxMessage)
{
    if (pxMessage->uFromID != GetID()) {
        Asura_GUIMenu_System::DispatchMessageA(0xFFFFFFFFu, GetID(), 1u, 2005u, m_uSelectedIndex);
    }
    return true;
}

// match: 0x00FEEF40
bool Asura_GUIMenu_Widget_TextListBox::OnClicked(const Asura_Message_GUIMenu_Notify *pxMessage)
{
    unsigned int uButton = pxMessage->uData;
    if (uButton | 0x40000000) {
        uButton &= 0xBFFFFFFFu;
        uButton |= 16;
    }
    if (GetFlag(128u) == true && (uButton & 16)) {
        Asura_GUIMenu_System::DispatchMessageA(0xFFFFFFFFu, GetID(), 1u, 2005u, m_uSelectedIndex);
        Asura_GUIMenu_Audio::Play(ASURA_GUIMENU_AUDIO_TYPE_ON_NAVIGATE);
    }
    m_xCommandManager.Execute(uButton, m_uSelectedIndex, true);
    return true;
}

// match: 0x00FEF040
bool Asura_GUIMenu_Widget_TextListBox::OnRollIn(const Asura_Message_GUIMenu_Notify *)
{
    m_fFadeAmount = 1.0f;
    m_bFadeUp = false;
    SetCurrentState(ASURA_GUIMENU_WIDGET_STATE_ROLL_ON);
    return true;
}

// match: 0x00FEF0C0
bool Asura_GUIMenu_Widget_TextListBox::OnRollOut(const Asura_Message_GUIMenu_Notify *)
{
    m_fFadeAmount = 1.0f;
    m_bFadeUp = false;
    SetCurrentState(ASURA_GUIMENU_WIDGET_STATE_ROLL_OFF);
    return true;
}

// match: 0x00FEF140
bool Asura_GUIMenu_Widget_TextListBox::OnEnable(const Asura_Message_GUIMenu_Notify *pxMessage)
{
    Asura_GUIMenu_Widget_State eNewState;
    if (pxMessage->uData != 0) {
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

// match: 0x00FEF1E0
void Asura_GUIMenu_Widget_TextListBox::SetMaxAllowedEntries(unsigned int uMaxEntries)
{
    AllocateEntryList(uMaxEntries, GetMaxAllowedEntries());
    m_uMaxAllowedEntries = uMaxEntries;
    m_bDirtyRect = true;
}

// match: 0x00FEF260
void Asura_GUIMenu_Widget_TextListBox::SetSelectedIndex(unsigned int uSelected, bool bFocus)
{
    m_uSelectedIndex = uSelected;
    m_uOldSelectedIndex = uSelected;
    if (bFocus) {
        FocusOnSelected();
    }
}

// match: 0x00FEF2F0
void Asura_GUIMenu_Widget_TextListBox::SetMaxDisplayedEntries(unsigned int uMaxDisplayedEntries)
{
    m_uMaxDisplayedEntries = uMaxDisplayedEntries;
    SetEntryHeight(GetUnscaledLocalBounds().GetHeight() / m_uMaxDisplayedEntries);
}

// match: 0x00FEF3F0
void Asura_GUIMenu_Widget_TextListBox::SetFontByName(const char *szFontName)
{
    m_xFontName = szFontName;
}

// match: 0x00FEF450
const Asura_String Asura_GUIMenu_Widget_TextListBox::GetFontName() const
{
    return m_xFontName;
}

// match: 0x00FEF4B0
const Asura_GUIMenu_Element_Image *Asura_GUIMenu_Widget_TextListBox::GetDecImage() const
{
    return m_pxDecImage;
}

// match: 0x00FEF4F0
void Asura_GUIMenu_Widget_TextListBox::SetDecImage(Asura_GUIMenu_Element_Image *pxDecImage)
{
    m_pxDecImage = pxDecImage;
}

// match: 0x00FEF540
const Asura_GUIMenu_Element_Image *Asura_GUIMenu_Widget_TextListBox::GetIncImage() const
{
    return m_pxIncImage;
}

// match: 0x00FEF580
void Asura_GUIMenu_Widget_TextListBox::SetIncImage(Asura_GUIMenu_Element_Image *pxIncImage)
{
    m_pxIncImage = pxIncImage;
}

// match: 0x00FEF5D0
const Asura_GUIMenu_Element_Path *Asura_GUIMenu_Widget_TextListBox::GetScrollBar() const
{
    return m_pxScrollBar;
}

// match: 0x00FEF610
void Asura_GUIMenu_Widget_TextListBox::SetScrollBar(Asura_GUIMenu_Element_Path *pxScrollBar)
{
    m_pxScrollBar = pxScrollBar;
}

// match: 0x00FEF660
const Asura_RGBA Asura_GUIMenu_Widget_TextListBox::GetFlashColour() const
{
    return m_xFlashColour;
}

// match: 0x00FEF6C0
void Asura_GUIMenu_Widget_TextListBox::SetFlashColour(float fRed, float fGreen, float fBlue, float fAlpha)
{
    m_xFlashColour.m_fR = fRed;
    m_xFlashColour.m_fG = fGreen;
    m_xFlashColour.m_fB = fBlue;
    m_xFlashColour.m_fA = fAlpha;
}

// match: 0x00FEF750
void Asura_GUIMenu_Widget_TextListBox::SetFlashColour(unsigned int uRGBAColourValue)
{
    m_xFlashColour.FromUIntRGBA(uRGBAColourValue);
}

// match: 0x00FEF7B0
void Asura_GUIMenu_Widget_TextListBox::SetFlashTime(float fFlashTime)
{
    m_fFlashTimerStartVal = fFlashTime;
}

// match: 0x00FEF800
float Asura_GUIMenu_Widget_TextListBox::GetFlashTime() const
{
    return m_fFlashTimerStartVal;
}

// match: 0x00FEF840
unsigned int Asura_GUIMenu_Widget_TextListBox::GetMaxAllowedEntries() const
{
    return m_uMaxAllowedEntries;
}

// match: 0x00FEF880
unsigned int Asura_GUIMenu_Widget_TextListBox::GetMaxDisplayedEntries() const
{
    return m_uMaxDisplayedEntries;
}

// match: 0x00FEF8C0
void Asura_GUIMenu_Widget_TextListBox::SetUnscaledLocalBounds(const Asura_Bounding_Rectangle &xBounds)
{
    Asura_GUIMenu_Root::SetUnscaledLocalBounds(xBounds);
    SetEntryHeight(GetUnscaledLocalBounds().GetHeight() / m_uMaxDisplayedEntries);
}

// match: 0x00FEF970
void Asura_GUIMenu_Widget_TextListBox::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_GUIMenu_Root *pxParentObject, unsigned int uChunkVersion)
{
    float fWidth = 0.0f;
    float fHeight = 0.0f;
    float fFontScale = 1.0f;
    unsigned int uMaxAllowed;
    unsigned int uMaxDisplayed;
    char acName[256];
    Asura_GUIMenu_Widget_Base::ReadFromChunkStream(xStream, pxParentObject, 0xFFFFFFFFu);
    ReadAllChildObjects(xStream, this);
    if (uChunkVersion < 10) {
        xStream >> fWidth;
        xStream >> fHeight;
    }
    xStream >> uMaxAllowed;
    xStream >> uMaxDisplayed;
    xStream.ReadString(acName, 256);
    SetFontByName(acName);

    if (uChunkVersion >= 7) {
        xStream >> fFontScale;
    }
    if (uChunkVersion >= 1) {
        xStream >> m_uTextRenderFlags;
    }
    if (uChunkVersion >= 2) {
        m_xCommandManager.ReadFromChunkStream(xStream);
    }
    if (uChunkVersion >= 3) {
        m_xPopulationFunction.ReadFromChunkStream(xStream);
    }
    if (uChunkVersion >= 4) {
        unsigned int uHashDecID;
        unsigned int uHashIncID;
        xStream >> uHashDecID;
        xStream >> uHashIncID;

        Asura_GUIMenu_Root *pxTempRoot = FindContainerItemByID(uHashDecID);
        SetDecImage(static_cast<Asura_GUIMenu_Element_Image *>(pxTempRoot));

        pxTempRoot = FindContainerItemByID(uHashIncID);
        SetIncImage(static_cast<Asura_GUIMenu_Element_Image *>(pxTempRoot));

        xStream >> m_xFlashColour.m_fR;
        xStream >> m_xFlashColour.m_fG;
        xStream >> m_xFlashColour.m_fB;
        xStream >> m_xFlashColour.m_fA;

        xStream >> m_fFlashTimerStartVal;
    }
    if (uChunkVersion >= 5) {
        xStream >> m_fInitialRepeatDelay;
        xStream >> m_fSecondaryRepeatDelay;
    }
    if (uChunkVersion >= 6) {
        xStream >> m_fTextScrollRate;
    }
    if (uChunkVersion >= 8) {
        m_xInitValueVar.ReadFromChunkStream(xStream);
    }
    if (uChunkVersion >= 9) {
        unsigned int uHash;
        xStream >> uHash;
        Asura_GUIMenu_Root *pxTempRoot = FindContainerItemByID(uHash);
        SetScrollBar(static_cast<Asura_GUIMenu_Element_Path *>(pxTempRoot));
    }
    if (uChunkVersion < 10) {
        m_xUnscaledLocalBounds.MaxX = fWidth + m_xUnscaledLocalBounds.MinX;
        m_xUnscaledLocalBounds.MaxY = fHeight + m_xUnscaledLocalBounds.MinY;
    }
    SetMaxDisplayedEntries(uMaxDisplayed);
    SetMaxAllowedEntries(uMaxAllowed);
    SetFontScale(fFontScale);
}

// match: 0x00FEFE40
bool Asura_GUIMenu_Widget_TextListBox::RemoveFromThisContainer(Asura_GUIMenu_Root *pxObject)
{
    if (m_pxDecImage == pxObject) {
        m_pxDecImage = NULL;
    }
    if (m_pxIncImage == pxObject) {
        m_pxIncImage = NULL;
    }
    if (m_pxScrollBar == pxObject) {
        m_pxScrollBar = NULL;
    }
    return Asura_GUIMenu_Root::RemoveFromThisContainer(pxObject);
}

// match: 0x00FEFF00
void Asura_GUIMenu_Widget_TextListBox::ClearAllEntries()
{
    m_uSelectedIndex = 0xFFFFFFFFu;
    m_uEntryCount = 0;
}





































































































































































































































































































































































































































































































































































































































// match: 0x00FEFF60
void Asura_GUIMenu_Widget_TextListBox::AddTextElement(const wchar_t *pwszTextString)
{
    ASURA_ASSERT(!m_xFontName.IsBlank(), "Asura_GUIMenu_Widget_TextListBox::AddTextElement - No Font name specified.");
    ASURA_ASSERT(GetMaxAllowedEntries() > 0, "Asura_GUIMenu_Widget_TextListBox::AddTextElement - Max entries is zero.");
    if (m_uEntryCount < GetMaxAllowedEntries()) {
        Asura_GUIMenu_Element_Text *pxTextElement = &m_pxEntries[m_uEntryCount];
        m_uEntryCount++;
        pxTextElement->SetText(pwszTextString);
        if (m_uSelectedIndex == 0xFFFFFFFFu) {
            m_uSelectedIndex = 0;
        }
        m_bDirtyRect = true;
    }
}











// match: 0x00FF0110
void Asura_GUIMenu_Widget_TextListBox::AddTextElementCallback(const wchar_t *pwszTextString)
{
    ASURA_ASSERT(s_pxThis, "didn't set this pointer for callback");
    s_pxThis->AddTextElement(pwszTextString);
}

// match: 0x00FF01D0
bool Asura_GUIMenu_Widget_TextListBox::GetTextRenderFlag(unsigned int uFlag) const
{
    return (m_uTextRenderFlags & uFlag) != 0;
}

// match: 0x00FF0220
unsigned int Asura_GUIMenu_Widget_TextListBox::GetTextRenderFlags() const
{
    return m_uTextRenderFlags;
}

// match: 0x00FF0260
void Asura_GUIMenu_Widget_TextListBox::SetupDefaultElements()
{
}






// match: 0x00FF02A0
void Asura_GUIMenu_Widget_TextListBox::AllocateEntryList(unsigned int uNewListSize, unsigned int)
{
    Asura_GUIMenu_Element_Text *pxList = Asura_GUIMenu_System::CreateTextElementArray(uNewListSize);
    ASURA_ASSERT(pxList != NULL, "Asura_GUIMenu_Widget_TextListBox::AllocateEntryList - Failed to allocate text elements");

    Asura_Bounding_Rectangle *pxRects = new Asura_Bounding_Rectangle[uNewListSize];
    ASURA_ASSERT(pxRects != NULL, "Asura_GUIMenu_Widget_TextListBox::AllocateEntryList - Failed to allocate bounds list space");


    Asura_Mem::Set(pxRects, 0, uNewListSize * sizeof(Asura_Bounding_Rectangle));


    DeAllocateEntryList();


    ASURA_ASSERT(m_fEntryGapY > 0.0f, "invalid height - was SetMaxAllowedEntries() called before SetMaxDisplayedEntries()?");

    for (unsigned int u = 0; u < uNewListSize; u++) {
        pxList[u].SetFontByName(m_xFontName);
        pxList[u].SetTextRenderFlags(GetTextRenderFlags());
        pxList[u].SetColour(GetColour());
        pxList[u].SetScrollRate(m_fTextScrollRate);
        pxList[u].SetFontScale(GetFontScale());
        Asura_Bounding_Rectangle xBounds = pxList[u].GetUnscaledLocalBounds();
        xBounds.MaxX = xBounds.MinX + GetUnscaledLocalBounds().GetWidth();
        xBounds.MaxY = xBounds.MinY + m_fEntryGapY;
        pxList[u].SetUnscaledLocalBounds(xBounds);
        if (GetScalingFlag(ASURA_GUIMENU_ELEMENT_FLAG_SCALE_DIMENSION_X_TO_PARENTX)) {
            pxList[u].SetScalingFlag(ASURA_GUIMENU_ELEMENT_FLAG_SCALE_DIMENSION_X_TO_PARENTX, true);
            pxList[u].SetPosMode(0, POS_RELATIVE);
        } else if (GetScalingFlag(ASURA_GUIMENU_ELEMENT_FLAG_SCALE_DIMENSION_X_TO_PARENTY)) {
            pxList[u].SetScalingFlag(ASURA_GUIMENU_ELEMENT_FLAG_SCALE_DIMENSION_X_TO_PARENTY, true);
            pxList[u].SetPosMode(0, POS_RELATIVE_ALTAXIS);
        }
        if (GetScalingFlag(ASURA_GUIMENU_ELEMENT_FLAG_SCALE_DIMENSION_Y_TO_PARENTY)) {
            pxList[u].SetScalingFlag(ASURA_GUIMENU_ELEMENT_FLAG_SCALE_DIMENSION_Y_TO_PARENTY, true);
            pxList[u].SetPosMode(1, POS_RELATIVE);
        } else if (GetScalingFlag(ASURA_GUIMENU_ELEMENT_FLAG_SCALE_DIMENSION_Y_TO_PARENTX)) {
            pxList[u].SetScalingFlag(ASURA_GUIMENU_ELEMENT_FLAG_SCALE_DIMENSION_Y_TO_PARENTX, true);
            pxList[u].SetPosMode(1, POS_RELATIVE_ALTAXIS);
        }
    }
    m_pxEntries = pxList;
    m_pxBoundingRects = pxRects;
}
// match: 0x00FF07F0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Asura_GUIMenu_Widget_TextListBox::DeAllocateEntryList()
{
    if (m_pxEntries != NULL && m_pxBoundingRects != NULL) {
        ClearAllEntries();
        delete[] m_pxEntries;
        m_pxEntries = NULL;
        delete[] m_pxBoundingRects;
        m_pxBoundingRects = NULL;
    }
}

// match: 0x00FF0970
void Asura_GUIMenu_Widget_TextListBox::SetTextRenderFlag(unsigned int uFlagsToSet, bool bFlagSet)
{
    if (bFlagSet) {
        m_uTextRenderFlags |= uFlagsToSet;
    } else {
        m_uTextRenderFlags &= ~uFlagsToSet;
    }
}
