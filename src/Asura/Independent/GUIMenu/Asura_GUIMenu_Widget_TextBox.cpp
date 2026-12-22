#include "GUIMenu/Asura_GUIMenu_Widget_TextBox.h"
#include "GUIMenu/Asura_GUIMenu_Element_Text.h"
#include "GUIMenu/Asura_GUIMenu_System.h"
#include "GUIMenu/Asura_GUIMenu_Audio.h"
#include "GUIMenu/Asura_GUIMenu_Menu_Page.h"
#include "GUIMenu/Asura_Profiling_GUIMenu.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_String.h"
#include "Core/Asura_Maths.h"
#include "Core/Asura_HashedLocalisedText.h"
#include "Rendering/Asura_Font_System.h"






























































// data: 0x01A2ECDC
Asura_GUIMenu_Root::ConvertOldStyleFlagsMappings g_axConvertTextBoxStyleFlags[4] = {
    { 65536u, Asura_GUIMenu_Root::ASURA_GUIMENU_WIDGET_TEXTBOX_STYLE_FLAG_TEXTENTRY_DETAILS },
    { 131072u, Asura_GUIMenu_Root::ASURA_GUIMENU_WIDGET_TEXTBOX_STYLE_FLAG_TEXTENTRY_FLAGS },
    { 262144u, Asura_GUIMenu_Root::ASURA_GUIMENU_WIDGET_TEXTBOX_STYLE_FLAG_TEXTENTRY_CMDS },
    { 0u, Asura_GUIMenu_Root::ASURA_GUIMENU_STYLE_MAX_FLAGS },
};

// match: 0x00FE96A0
Asura_GUIMenu_Widget_TextBox::Asura_GUIMenu_Widget_TextBox()
    : m_fOffsetYLimit(0.0f)
    , m_pxActiveTextElement(NULL)
    , m_uActiveTextFlagBackup(0u)
    , m_wszTextEntryString(NULL)
    , m_uTextEntryMaxChars(0u)
    , m_bIsPasswordField(false)
    , m_bAllowBlankString(false)
    , m_bCloseMenuOnTextInputComplete(false)
    , m_bClickToStartTextInput(true)
    , m_bClearOnStartTextInput(true)
    , m_bClearOnAcceptTextInput(false)
    , m_bClearOnCancelTextInput(false)
    , m_bRestartTextEntryOnAccept(false)
    , m_bShowCursorWhileSelected(false)
    , m_uCursorPos(0u)
{
    m_usType = ASURA_GUIMENU_TYPEID_WIDGET_TEXTBOX;
}

// match: 0x00FE9890
Asura_GUIMenu_Widget_TextBox::~Asura_GUIMenu_Widget_TextBox()
{
    if (Asura_GUIMenu_System::GetIDOfTextInputWidget() == GetID()) {
        Asura_GUIMenu_System::EndTextInput(true);
    }

    delete[] m_wszTextEntryString;
}
// match: 0x00FE99B0
void Asura_GUIMenu_Widget_TextBox::Render(unsigned int uState)
{
    if (IsTextEntryBox() && m_wszTextEntryString != NULL) {





        ASURA_ASSERTF(m_pxActiveTextElement, "no active element in %s on %s", GetNameAsChar(), FindOwnerMenu() ? GetParentObject()->GetNameAsChar() : "unknown");
        if (m_pxActiveTextElement != NULL) {
            if (m_bIsPasswordField) {
                if (Asura_GUIMenu_System::GetIDOfTextInputWidget() == GetID()) {
                    const unsigned int uMAX_PASSWORD_LENGTH = 63u;
                    wchar_t awcBuffer[64];





                    ASURA_ASSERT(m_uTextEntryMaxChars <= uMAX_PASSWORD_LENGTH, "assuming limit on password length");
                    unsigned int uLen = Asura_StringUtil::GetLength(m_wszTextEntryString);
                    uLen = Asura_Maths::ClampToRange<unsigned int>(uLen, 0, uMAX_PASSWORD_LENGTH);
                    for (unsigned int u = 0u; u < uLen; ++u) {
                        awcBuffer[u] = L'*';
                    }
                    awcBuffer[uLen] = 0;
                    m_pxActiveTextElement->SetText(awcBuffer);
                } else {
                    if (*m_wszTextEntryString) {
                        m_pxActiveTextElement->SetText(L"********");
                    } else {
                        m_pxActiveTextElement->SetText(L"");
                    }
                }
            } else {
                if (m_bShowCursorWhileSelected && Asura_GUIMenu_System::GetIDOfTextInputWidget() == GetID()) {
                    m_pxActiveTextElement->SetCursorPosition(m_uCursorPos);
                } else {
                    m_pxActiveTextElement->DisableCursor();
                }

                if (*m_wszTextEntryString || m_bAllowBlankString) {
                    m_pxActiveTextElement->SetText(m_wszTextEntryString);
                } else {
                    m_pxActiveTextElement->SetTextID(m_pxActiveTextElement->GetTextID());
                }
            }
        }
    }

    Asura_GUIMenu_Widget_Base::Render(uState);
}

// match: 0x00FE9F20
void Asura_GUIMenu_Widget_TextBox::Update(float fElapsedTime)
{
    Asura_GUIMenu_Widget_Base::Update(fElapsedTime);
    BuildDisplayParams();
}

// match: 0x00FE9F90
void Asura_GUIMenu_Widget_TextBox::Copy(const Asura_GUIMenu_Root *pxSource)
{
    Asura_GUIMenu_Widget_Base::Copy(pxSource);
    const Asura_GUIMenu_Widget_TextBox *pxSourceTextBox = static_cast<const Asura_GUIMenu_Widget_TextBox *>(pxSource);
    if (pxSourceTextBox != NULL) {
        SetTextEntryMaxChars(pxSourceTextBox->GetTextEntryMaxChars());
        m_bIsPasswordField = pxSourceTextBox->IsPasswordField();
        m_bAllowBlankString = pxSourceTextBox->GetAllowBlankString();
        m_xConsoleVar.Copy(&pxSourceTextBox->GetConsoleVar());
        m_xTextInputAccepted.Copy(&pxSourceTextBox->GetTextInputAcceptedCmd());
        m_xTextInputCancelled.Copy(&pxSourceTextBox->GetTextInputCancelledCmd());
        m_bClickToStartTextInput = pxSourceTextBox->GetClickToStartTextInput();
        m_bCloseMenuOnTextInputComplete = pxSourceTextBox->GetClosesOnTextInputComplete();
        m_bShowCursorWhileSelected = pxSourceTextBox->GetShowCursorWhileSelected();
        m_bClearOnStartTextInput = pxSourceTextBox->GetClearOnStartTextInput();
        m_bClearOnAcceptTextInput = pxSourceTextBox->GetClearOnAcceptTextInput();
        m_bClearOnCancelTextInput = pxSourceTextBox->GetClearOnCancelTextInput();
    }
}

// match: 0x00FEA4B0
void Asura_GUIMenu_Widget_TextBox::CopySpecial(const Asura_GUIMenu_Root *pxSource, Asura_GUIMenu_Root::Copy_Special eCopyType)
{
    Asura_GUIMenu_Widget_Base::CopySpecial(pxSource, eCopyType);
    if (pxSource->GetType() == ASURA_GUIMENU_TYPEID_WIDGET_TEXTBOX) {
        const Asura_GUIMenu_Widget_TextBox *pxSourceTextBox = static_cast<const Asura_GUIMenu_Widget_TextBox *>(pxSource);
        if (eCopyType == Asura_GUIMenu_Root::COPY_MAIN) {
            SetTextEntryMaxChars(pxSourceTextBox->GetTextEntryMaxChars());
            m_bIsPasswordField = pxSourceTextBox->IsPasswordField();
            m_bAllowBlankString = pxSourceTextBox->GetAllowBlankString();
            m_xConsoleVar.Copy(&pxSourceTextBox->GetConsoleVar());
            m_xTextInputAccepted.Copy(&pxSourceTextBox->GetTextInputAcceptedCmd());
            m_xTextInputCancelled.Copy(&pxSourceTextBox->GetTextInputCancelledCmd());
            m_bClickToStartTextInput = pxSourceTextBox->GetClickToStartTextInput();
            m_bCloseMenuOnTextInputComplete = pxSourceTextBox->GetClosesOnTextInputComplete();
            m_bShowCursorWhileSelected = pxSourceTextBox->GetShowCursorWhileSelected();
            m_bClearOnStartTextInput = pxSourceTextBox->GetClearOnStartTextInput();
            m_bClearOnAcceptTextInput = pxSourceTextBox->GetClearOnAcceptTextInput();
            m_bClearOnCancelTextInput = pxSourceTextBox->GetClearOnCancelTextInput();
        }
    }
}

// match: 0x00FEA6A0
Asura_GUIMenu_Widget_Base *Asura_GUIMenu_Widget_TextBox::FindSelectableWidgetAtPos(const Asura_Vector_2 &xPos)
{
    if (IsSelectable()) {
        if (ContainsPos(xPos)) {
            return this;
        }
    }

    return Asura_GUIMenu_Widget_Base::FindSelectableWidgetAtPos(xPos);
}

// match: 0x00FEA740
bool Asura_GUIMenu_Widget_TextBox::ContainsPos(const Asura_Vector_2 &xPos) const
{
    if (IsRenderingDisabled()) {
        return false;
    }

    if (m_pxActiveTextElement == NULL) {
        return false;
    }

    Asura_Bounding_Rectangle xBounds = m_pxActiveTextElement->GetScaledWorldBounds();
    return xBounds.Contains(xPos);
}

// match: 0x00FEA850
bool Asura_GUIMenu_Widget_TextBox::OnInit(const Asura_Message_GUIMenu_Notify *pxMessage)
{
    if (IsTextEntryBox()) {
        unsigned int uBufferSize = m_xConsoleVar.GetStringBufferSize();
        if (uBufferSize > 1u && uBufferSize < m_uTextEntryMaxChars) {
            SetTextEntryMaxChars(uBufferSize - 1);
        }
        m_xConsoleVar.GetStringValue(m_wszTextEntryString, m_uTextEntryMaxChars);
    }

    Asura_GUIMenu_Widget_Base::OnInit(pxMessage);
    return true;
}

































// match: 0x00FEA930
bool Asura_GUIMenu_Widget_TextBox::OnDeInit(const Asura_Message_GUIMenu_Notify *pxMessage)
{
    if (IsTextEntryBox() && !m_bAllowBlankString && !*m_wszTextEntryString) {

        ASURA_ASSERT(m_pxActiveTextElement, "no active element");
        if (m_pxActiveTextElement != NULL) {


            ASURA_ASSERT(m_pxActiveTextElement->GetTextUsingTextID() && m_pxActiveTextElement->GetTextUsingTextID()[0], "no text");
            m_xConsoleVar.SetStringValue(m_pxActiveTextElement->GetTextUsingTextID());
        }
    }

    if (Asura_GUIMenu_System::GetIDOfTextInputWidget() == GetID()) {
        Asura_GUIMenu_System::EndTextInput(true);
    }

    return true;
}

// match: 0x00FEAB10
bool Asura_GUIMenu_Widget_TextBox::OnDataChange(const Asura_Message_GUIMenu_Notify *pxMessage)
{
    return true;
}

// match: 0x00FEAB50
bool Asura_GUIMenu_Widget_TextBox::OnDataRequest(const Asura_Message_GUIMenu_Notify *pxMessage)
{
    return true;
}

// match: 0x00FEAB90
bool Asura_GUIMenu_Widget_TextBox::OnClicked(const Asura_Message_GUIMenu_Notify *pxMessage)
{
    return true;
}

// match: 0x00FEABD0
bool Asura_GUIMenu_Widget_TextBox::OnRollIn(const Asura_Message_GUIMenu_Notify *pxMessage)
{
    if (IsTextEntryBox() && !m_bClickToStartTextInput) {
        StartTextInput();
    }

    if (GetCurrentState() != ASURA_GUIMENU_WIDGET_STATE_EDITING) {
        SetCurrentState(ASURA_GUIMENU_WIDGET_STATE_ROLL_ON);
    }

    return true;
}

// match: 0x00FEAC70
bool Asura_GUIMenu_Widget_TextBox::OnRollOut(const Asura_Message_GUIMenu_Notify *pxMessage)
{
    if (GetCurrentState() != ASURA_GUIMENU_WIDGET_STATE_EDITING) {
        SetCurrentState(ASURA_GUIMENU_WIDGET_STATE_ROLL_OFF);
    }

    return true;
}

// match: 0x00FEACE0
bool Asura_GUIMenu_Widget_TextBox::OnEnable(const Asura_Message_GUIMenu_Notify *pxMessage)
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

// match: 0x00FEAD80
void Asura_GUIMenu_Widget_TextBox::StartTextInput()
{
    if (Asura_GUIMenu_System::IsDoingTextInput()) {
        if (Asura_GUIMenu_System::GetIDOfTextInputWidget() != GetID()) {
            Asura_GUIMenu_System::EndTextInput(true);
        }
    }

    if (!Asura_GUIMenu_System::IsDoingTextInput()) {
        const wchar_t *wszMessage = m_pxActiveTextElement->GetTextUsingTextID();
        Asura_GUIMenu_System::StartTextInput(GetID(), m_wszTextEntryString, m_uTextEntryMaxChars, m_uCursorPos, m_bClearOnStartTextInput, wszMessage);
        SetCurrentState(ASURA_GUIMENU_WIDGET_STATE_EDITING);
    }
}

// match: 0x00FEAE80
void Asura_GUIMenu_Widget_TextBox::TextInputEnded(bool bCancelled)
{
    m_xConsoleVar.SetStringValue(m_wszTextEntryString);

    if (bCancelled) {
        m_xTextInputCancelled.Execute(NULL, NULL);
    } else {
        m_xTextInputAccepted.Execute(NULL, NULL);
    }

    m_xConsoleVar.GetStringValue(m_wszTextEntryString, m_uTextEntryMaxChars);

    if ((bCancelled && m_bClearOnCancelTextInput) || (!bCancelled && m_bClearOnAcceptTextInput)) {
        *m_wszTextEntryString = 0;
    }

    if (m_bCloseMenuOnTextInputComplete) {
        Asura_GUIMenu_Root *pxOwnerMenuOfThis = Asura_GUIMenu_System::FindParentMenuOfObjectID(GetID());
        if (pxOwnerMenuOfThis != NULL) {
            Asura_GUIMenu_System::CloseMenuPage(pxOwnerMenuOfThis->GetID(), false);
        }
    }

    if (!bCancelled && m_bRestartTextEntryOnAccept) {
        StartTextInput();
        return;
    }

    if (IsFocusedObject()) {
        SetCurrentState(ASURA_GUIMENU_WIDGET_STATE_HILIGHTED);
    } else {
        SetCurrentState(ASURA_GUIMENU_WIDGET_STATE_DEFAULT);
    }
}

// match: 0x00FEB040
unsigned int Asura_GUIMenu_Widget_TextBox::ProcessInputActivity(const Asura_GUIMenu_Input &xInput)
{
    unsigned int uButtonsTrapped = 0u;
    const unsigned int uButtonPresses = xInput.m_uButtonPresses;
    float fOffsetY = 0.0f;

    if (m_pxActiveTextElement != NULL) {
        if ((uButtonPresses & 0x80000) && !(uButtonPresses & 0x10)) {
            if (GetCurrentState() != ASURA_GUIMENU_WIDGET_STATE_DISABLED) {
                fOffsetY = m_pxActiveTextElement->GetOffsetY();

                if (uButtonPresses & 0x8000) {
                    uButtonsTrapped |= 0x8000;
                    fOffsetY += 1.0f;
                    if (fOffsetY > 0.0f) {
                        fOffsetY = 0.0f;
                    }
                } else if (uButtonPresses & 0x10000) {
                    uButtonsTrapped |= 0x10000;
                    fOffsetY -= 1.0f;
                    if (m_fOffsetYLimit >= fOffsetY) {
                        fOffsetY = m_fOffsetYLimit;
                    }
                }

                m_pxActiveTextElement->SetOffsetY(fOffsetY);
            }
        } else {
            bool bStartEdit = false;
            if (uButtonPresses & 0x10) {
                uButtonsTrapped |= 0x10;
                bStartEdit = true;
            } else if (xInput.m_bUseCursor && (uButtonPresses & 0x40000000) && ContainsPos(xInput.m_xCursorPos)) {
                uButtonsTrapped |= 0x40000000;
                bStartEdit = true;
            }

            if (bStartEdit) {
                Asura_GUIMenu_Audio::Play(ASURA_GUIMENU_AUDIO_TYPE_ON_ACCEPT);
                if (IsTextEntryBox()) {
                    StartTextInput();
                }
            }

            uButtonsTrapped |= ProcessNavigationInput(uButtonPresses);
        }
    }

    return uButtonsTrapped;
}

// match: 0x00FEB2B0
bool Asura_GUIMenu_Widget_TextBox::SetActiveText(unsigned int uHashTextElement)
{
    if (uHashTextElement == 0u) {
        m_pxActiveTextElement = NULL;
        return true;
    }

    unsigned int i;
    unsigned int uContainerCount;
    bool bRet = false;
    Asura_GUIMenu_Root *pxItem;
    uContainerCount = GetContainerCount();

    for (i = 0u; i < uContainerCount; ++i) {
        pxItem = GetContainerItem(i);
        if (pxItem->GetID() == uHashTextElement) {
            if (m_pxActiveTextElement != NULL) {
                m_pxActiveTextElement->ChangeFlag(m_uActiveTextFlagBackup, false);
            }

            if (pxItem->GetType() == ASURA_GUIMENU_TYPEID_ELEMENT_TEXT) {
                m_pxActiveTextElement = static_cast<Asura_GUIMenu_Element_Text *>(pxItem);
                m_uActiveTextFlagBackup = m_pxActiveTextElement->GetFlags();
                m_pxActiveTextElement->ChangeFlag(1087u, true);
                bRet = true;
                break;
            }
        }
    }

    return bRet;
}

// match: 0x00FEB420
unsigned int Asura_GUIMenu_Widget_TextBox::GetActiveTextHashID() const
{
    unsigned int uHashID = 0u;
    if (m_pxActiveTextElement != NULL) {
        uHashID = m_pxActiveTextElement->GetID();
    }
    return uHashID;
}























































































// match: 0x00FEB4A0
void Asura_GUIMenu_Widget_TextBox::SetTextEntryMaxChars(unsigned int uMaxChars)
{
    if (m_wszTextEntryString != NULL) {
        delete[] m_wszTextEntryString;
    }

    m_wszTextEntryString = new wchar_t[uMaxChars + 2];
    *m_wszTextEntryString = 0;
    m_uTextEntryMaxChars = uMaxChars;
}

// match: 0x00FEB5A0
void Asura_GUIMenu_Widget_TextBox::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_GUIMenu_Root *pxParentObject, unsigned int uChunkVersion)
{
    Asura_GUIMenu_Widget_Base::ReadFromChunkStream(xStream, pxParentObject, 0xFFFFFFFFu);

    ReadAllChildObjects(xStream, this);

    unsigned int uHashActiveText;
    xStream >> uHashActiveText;

    if (uChunkVersion >= 1u) {
        unsigned int uMaxTextEntryChars;
        xStream >> uMaxTextEntryChars;
        SetTextEntryMaxChars(uMaxTextEntryChars);
    }

    if (uChunkVersion >= 3u) {
        xStream >> m_bIsPasswordField;
    }

    if (uChunkVersion >= 4u) {
        xStream >> m_bAllowBlankString;
    }

    if (uChunkVersion >= 2u) {
        GetConsoleVar().ReadFromChunkStream(xStream);
    }

    if (uChunkVersion >= 5u) {
        m_xTextInputAccepted.ReadFromChunkStream(xStream);
        m_xTextInputCancelled.ReadFromChunkStream(xStream);
        xStream >> m_bCloseMenuOnTextInputComplete;
        xStream >> m_bClickToStartTextInput;
        xStream >> m_bShowCursorWhileSelected;
        xStream >> m_bClearOnStartTextInput;
        xStream >> m_bClearOnAcceptTextInput;
        xStream >> m_bClearOnCancelTextInput;
    }

    if (uChunkVersion >= 6u) {
        xStream >> m_bRestartTextEntryOnAccept;
    }

    SetActiveText(uHashActiveText);
}

// match: 0x00FEB830
bool Asura_GUIMenu_Widget_TextBox::RemoveFromThisContainer(Asura_GUIMenu_Root *pxObject)
{
    if (m_pxActiveTextElement == pxObject) {
        m_pxActiveTextElement = NULL;
    }
    return Asura_GUIMenu_Root::RemoveFromThisContainer(pxObject);
}

// match: 0x00FEB8B0
void Asura_GUIMenu_Widget_TextBox::SetupDefaultElements()
{
}








































































































































// match: 0x00FEB8F0
void Asura_GUIMenu_Widget_TextBox::BuildDisplayParams()
{
    const wchar_t *wszText = NULL;
    if (m_pxActiveTextElement != NULL && m_fOffsetYLimit >= 0.0f) {
        Asura_Bounding_Rectangle xTextBBox = m_pxActiveTextElement->GetUnscaledLocalBounds();
        const unsigned int uHashTextID = m_pxActiveTextElement->GetTextID();
        const unsigned int uTextPage = m_pxActiveTextElement->GetTextPageHash();

        if (uHashTextID != 0u) {
            wszText = Asura_HashedLocalisedText::GetString(uTextPage, uHashTextID);






            ASURA_ASSERTF(wszText, "missing text for %s on %s", GetNameAsChar(), FindOwnerMenu() ? FindOwnerMenu()->GetNameAsChar() : "unknown");
        } else {
            wszText = m_pxActiveTextElement->GetText();
        }

        if (wszText != NULL) {
            int iFontID = m_pxActiveTextElement->GetFontID();
            if (iFontID != -1) {
                Asura_Font_System::SetFont(iFontID);
                m_fOffsetYLimit = -Asura_Font_System::GetHeightOfText(wszText, &xTextBBox, 1.0f, 1.0f, 384u);
                if (m_fOffsetYLimit != 0.0f) {
                    m_fOffsetYLimit += xTextBBox.MaxY - xTextBBox.MinY;
                }
            }
        }
    }
}
