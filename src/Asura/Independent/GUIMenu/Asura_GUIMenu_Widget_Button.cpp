







































#include "GUIMenu/Asura_GUIMenu_Widget_Button.h"
#include "GUIMenu/Asura_GUIMenu_System.h"
#include "GUIMenu/Asura_GUIMenu_Menu_Page.h"
#include "GUIMenu/Asura_GUIMenu_CommandManager.h"
#include "GUIMenu/Asura_Profiling_GUIMenu.h"
#include "GUIMenu/Asura_GUIMenu_Message.h"
#include "GUIMenu/Asura_GUIMenu_Animator.h"
#include "GUIMenu/Asura_GUIMenu_Audio.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Debugging/Asura_DebugText.h"
#include "Core/Asura_Time_System.h"

// data: 0x01A2EAF0
static Asura_GUIMenu_Root::ConvertOldStyleFlagsMappings g_axConvertButtonStyleFlags[3] = {
    { 0x00010000, Asura_GUIMenu_Root::ASURA_GUIMENU_WIDGET_BUTTON_STYLE_FLAG_LINKTO },
    { 0x00020000, Asura_GUIMenu_Root::ASURA_GUIMENU_WIDGET_BUTTON_STYLE_FLAG_FLAGS },
    { 0x00000000, Asura_GUIMenu_Root::ASURA_GUIMENU_STYLE_MAX_FLAGS },
};












// match: 0x00FC4510
Asura_GUIMenu_Widget_Button::Asura_GUIMenu_Widget_Button()
    : m_uButtonFlags(1u)
{
    m_fMinTimeBeforeActive = 0.0f;
    m_fTimeBeforeAutoclick = 0.0f;
    m_fButtonVisibleTime = 0.0f;
    m_usType = 2001;







}



// match: 0x00FC4660
Asura_GUIMenu_Widget_Button::~Asura_GUIMenu_Widget_Button()
{

}



// match: 0x00FC46D0
unsigned int Asura_GUIMenu_Widget_Button::ProcessInputActivity(const Asura_GUIMenu_Input &xInput)
{
    if (IsHiddenByConditionVar() == true) {
        return 0;
    }
    int iActionButtonIndex = -1;
    unsigned int uButtonsTrapped = 0u;
    const unsigned int uButtonPresses = xInput.m_uButtonPresses;
    uButtonsTrapped = ProcessNavigationInput(uButtonPresses);
    if (uButtonsTrapped == 0u) {
        for (unsigned int u = 0u; u <= 13u; ++u) {
            unsigned int uAcceptType = 1 << u;
            if (uButtonPresses & uAcceptType) {
                iActionButtonIndex = uAcceptType;
                uButtonsTrapped |= uAcceptType;
            }
        }
    }
    if (xInput.m_bUseCursor) {
        if (ContainsPos(xInput.m_xCursorPos)) {
            if (uButtonPresses & 0x40000000) {
                iActionButtonIndex = 0x40000000;
                uButtonsTrapped |= 0x40000000;
            }
        }
    }
    if (iActionButtonIndex != -1) {
        if (IsSelectable()) {
            DoClickActions(uButtonsTrapped);
        }
    }
    return uButtonsTrapped;
} // pdbx: the closing brace's line entry is line 142













// match: 0x00FC4850
void Asura_GUIMenu_Widget_Button::Update(float fElapsedTime)
{



    const Asura_GUIMenu_Menu_Page *pxMenuPage = FindOwnerMenu();
    ASURA_ASSERT(pxMenuPage && pxMenuPage->GetType() == Asura_GUIMenu_Root::ASURA_GUIMENU_TYPEID_MENUPAGE, "");
    if (pxMenuPage == NULL) {
        return;
    }
    float fMenuActiveTime = pxMenuPage->GetTimeFocused();
    bool bHiddenByTimer = m_fMinTimeBeforeActive > fMenuActiveTime;
    m_xDisplayConditions.SetForceHidden(bHiddenByTimer);
    Asura_GUIMenu_Root::Update(fElapsedTime);
    if (!IsRenderingDisabled()) {
        m_fButtonVisibleTime += fElapsedTime;
    } else {
        m_fButtonVisibleTime = 0.0f;
    }
    if (IsHiddenByConditionVar() == true) {
        return;
    }
    if (pxMenuPage != NULL) {
        if (pxMenuPage->CanRecieveInput() == true && IsButtonFlagSet(2u) && m_fButtonVisibleTime >= m_fTimeBeforeAutoclick && Asura_GUIMenu_System::GetFocusedMenuHashID() == pxMenuPage->GetID()) {
            if (GetCurrentState() != ASURA_GUIMENU_WIDGET_STATE_CLICKED) {
                DoClickActions(16u);
                Asura_GUIMenu_Debug_Event_Log::RecordEvent(0xFFFFFFFFu, "Auto-click (%s)", GetNameAsChar());
            }
            return;
        }
        if (IsSelectable() && Asura_GUIMenu_System::GetFocusedMenuHashID() == pxMenuPage->GetID() && IsButtonFlagSet(16u)) {
            Asura_GUIMenu_Menu_Page *pxPage = FindOwnerMenu();
            if (pxPage->GetActiveWidgetHash() != GetID()) {
                unsigned int uAcceptType = 0u;
                unsigned int uButtonPresses = Asura_GUIMenu_System::GetCurrentButtonPresses();
                unsigned int uAcceptButtons = 0u;
                for (unsigned int u = 0u; u <= 13u; ++u) {
                    uAcceptType = 1 << u;
                    if (uButtonPresses & uAcceptType) {
                        uAcceptButtons |= uAcceptType;
                    }
                }
                if (uAcceptButtons != 0u) {
                    DoClickActions(uAcceptButtons);
                    return;
                }
            }
        }
    }
    switch (GetCurrentState()) {
    case ASURA_GUIMENU_WIDGET_STATE_DEFAULT:
        break;
    case ASURA_GUIMENU_WIDGET_STATE_ROLL_ON:
        SetCurrentState(ASURA_GUIMENU_WIDGET_STATE_HILIGHTED);
        break;
    case ASURA_GUIMENU_WIDGET_STATE_HILIGHTED:
        if (!IsSelectable()) {
            for (unsigned int u = 0u; u < 4u; ++u) {
                unsigned int uExitHash = GetNavExitID(static_cast<Asura_GUIMenu_Navigation_Exit>(u));
                if (uExitHash != 0u) {
                    Asura_GUIMenu_System::DispatchMessageA(uExitHash, GetID(), 4u, 0u, 0u);
                    Asura_GUIMenu_System::DispatchMessageA(this, GetID(), 5u, 0u, 0u);
                    break;
                }
            }
        }
        break;
    case ASURA_GUIMENU_WIDGET_STATE_CLICKED:
        SetCurrentState(ASURA_GUIMENU_WIDGET_STATE_HILIGHTED);
        break;
    case ASURA_GUIMENU_WIDGET_STATE_ROLL_OFF:
        SetCurrentState(ASURA_GUIMENU_WIDGET_STATE_DEFAULT);
        break;
    case ASURA_GUIMENU_WIDGET_STATE_DISABLED:
        break;
    default:
        break;
    }
} // pdbx: the closing brace's line entry is line 296
// pdbx: overlap: the first line entry of Asura_GUIMenu_Widget_Button::Copy is line 301, but line 307 is the first free one

// match: 0x00FC4E20
void Asura_GUIMenu_Widget_Button::Copy(const Asura_GUIMenu_Root *pxSource)
{
    Asura_GUIMenu_Widget_Base::Copy(pxSource);
    const Asura_GUIMenu_Widget_Button *pxSourceButton = static_cast<const Asura_GUIMenu_Widget_Button *>(pxSource);
    SetButtonFlags(pxSourceButton->GetButtonFlags());
    m_xCommandManager.Copy(&pxSourceButton->m_xCommandManager);
    m_fMinTimeBeforeActive = pxSourceButton->m_fMinTimeBeforeActive;
    m_fTimeBeforeAutoclick = pxSourceButton->m_fTimeBeforeAutoclick;
} // pdbx: the closing brace's line entry is line 311
// pdbx: overlap: the first line entry of Asura_GUIMenu_Widget_Button::CopySpecial is line 314, but line 321 is the first free one

// match: 0x00FC4EE0
void Asura_GUIMenu_Widget_Button::CopySpecial(const Asura_GUIMenu_Root *pxSource, Asura_GUIMenu_Root::Copy_Special eCopyType)
{
    Asura_GUIMenu_Widget_Base::CopySpecial(pxSource, eCopyType);
    if (pxSource->GetType() == 2001) {
        const Asura_GUIMenu_Widget_Button *pxSourceButton = static_cast<const Asura_GUIMenu_Widget_Button *>(pxSource);
        if (eCopyType == Asura_GUIMenu_Root::COPY_MAIN) {
            SetButtonFlags(pxSourceButton->GetButtonFlags());
            m_xCommandManager.Copy(&pxSourceButton->m_xCommandManager);
            m_fMinTimeBeforeActive = pxSourceButton->m_fMinTimeBeforeActive;
            m_fTimeBeforeAutoclick = pxSourceButton->m_fTimeBeforeAutoclick;
        }
    }
} // pdbx: the closing brace's line entry is line 331
// pdbx: overlap: the first line entry of Asura_GUIMenu_Widget_Button::OnInit is line 337, but line 340 is the first free one

// match: 0x00FC4FC0
bool Asura_GUIMenu_Widget_Button::OnInit(const Asura_Message_GUIMenu_Notify *pxMessage)
{
    Asura_GUIMenu_Widget_Base::OnInit(pxMessage);
    m_fButtonVisibleTime = 0.0f;
    m_xDisplayConditions.SetForceHidden(m_fMinTimeBeforeActive > 0.0f);
    ApplyDisplayConditionSettings();
    return true;
} // pdbx: the closing brace's line entry is line 346
// pdbx: overlap: the first line entry of Asura_GUIMenu_Widget_Button::OnDeInit is line 351, but line 351 is the first free one

// match: 0x00FC5080
bool Asura_GUIMenu_Widget_Button::OnDeInit(const Asura_Message_GUIMenu_Notify *pxMessage)
{
    m_fButtonVisibleTime = 0.0f;
    m_xDisplayConditions.SetForceHidden(false);
    return true;
} // pdbx: the closing brace's line entry is line 356
// pdbx: overlap: the first line entry of Asura_GUIMenu_Widget_Button::OnDataChange is line 361, but line 360 is the first free one

// match: 0x00FC5100
bool Asura_GUIMenu_Widget_Button::OnDataChange(const Asura_Message_GUIMenu_Notify *pxMessage)
{
    return true;
} // pdbx: the closing brace's line entry is line 363
// pdbx: overlap: the first line entry of Asura_GUIMenu_Widget_Button::OnDataRequest is line 368, but line 367 is the first free one

// match: 0x00FC5140
bool Asura_GUIMenu_Widget_Button::OnDataRequest(const Asura_Message_GUIMenu_Notify *pxMessage)
{
    return true;
} // pdbx: the closing brace's line entry is line 370
// pdbx: overlap: the first line entry of Asura_GUIMenu_Widget_Button::OnClicked is line 375, but line 374 is the first free one

// match: 0x00FC5180
bool Asura_GUIMenu_Widget_Button::OnClicked(const Asura_Message_GUIMenu_Notify *pxMessage)
{
    if (!IsSelectable()) {
        return false;
    }
    DoClickActions(pxMessage->uData);
    return true;
} // pdbx: the closing brace's line entry is line 383
// pdbx: overlap: the first line entry of Asura_GUIMenu_Widget_Button::DoClickActions is line 386, but line 385 is the first free one

// match: 0x00FC5200
void Asura_GUIMenu_Widget_Button::DoClickActions(unsigned int uButton)
{
    Asura_GUIMenu_Menu_Page *pxPage = FindOwnerMenu();
    if (Asura_GUIMenu_System::GetPageHandledInputHash()) {
        if (pxPage != NULL && pxPage->GetID() != Asura_GUIMenu_System::GetPageHandledInputHash()) {
            return;
        }
    }
    Asura_GUIMenu_System::SetPageHandledInputHash(pxPage->GetID());
    if (pxPage != NULL && pxPage->IsSuppressingInputWhileMenuCloses()) {
        return;
    }
    if (uButton & 0x40000000) {
        uButton = 16u;
    }
    Asura_GUIMenu_ButtonSettings *pxSettings = m_xCommandManager.GetButtonSettingsDataFromKeyPress(uButton);
    if (pxSettings == NULL) {
        return;
    }
    SetCurrentState(ASURA_GUIMENU_WIDGET_STATE_CLICKED);
    bool bCloseMenu = false;
    bool bSoundEffectAlreadyPlayed = false;
    bCloseMenu = UseHotLink(pxSettings, bSoundEffectAlreadyPlayed);
    if (IsButtonFlagSet(2u) == true) {
        bSoundEffectAlreadyPlayed = true;
    }
    m_xCommandManager.Execute(uButton, !bSoundEffectAlreadyPlayed, this);
    if (bCloseMenu) {
        Asura_GUIMenu_Root *pxOwnerMenuOfThis = Asura_GUIMenu_System::FindParentMenuOfObjectID(GetID());
        if (pxOwnerMenuOfThis != NULL) {
            Asura_GUIMenu_System::CloseMenuPage(pxOwnerMenuOfThis->GetID(), false);
        }
    }
} // pdbx: the closing brace's line entry is line 443
// pdbx: overlap: the first line entry of Asura_GUIMenu_Widget_Button::OnRollIn is line 449, but line 449 is the first free one

// match: 0x00FC5480
bool Asura_GUIMenu_Widget_Button::OnRollIn(const Asura_Message_GUIMenu_Notify *pxMessage)
{
    Asura_GUIMenu_Widget_Base::OnRollIn(pxMessage);
    SetCurrentState(ASURA_GUIMENU_WIDGET_STATE_ROLL_ON);
    return true;
} // pdbx: the closing brace's line entry is line 455
// pdbx: overlap: the first line entry of Asura_GUIMenu_Widget_Button::OnRollOut is line 460, but line 458 is the first free one

// match: 0x00FC54F0
bool Asura_GUIMenu_Widget_Button::OnRollOut(const Asura_Message_GUIMenu_Notify *pxMessage)
{
    Asura_GUIMenu_Widget_Base::OnRollOut(pxMessage);
    SetCurrentState(ASURA_GUIMENU_WIDGET_STATE_ROLL_OFF);
    return true;
} // pdbx: the closing brace's line entry is line 466

// match: 0x00FC5560
bool Asura_GUIMenu_Widget_Button::OnEnable(const Asura_Message_GUIMenu_Notify *pxMessage)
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























































































































// match: 0x00FC5640
// stop: relocation CRC mismatch (0x15F3B36D vs 0x606AB739) on second ASURA_ASSERTF ucIgnore scope and $LN labels; 100% byte-identical (1814 bytes)
bool Asura_GUIMenu_Widget_Button::UseHotLink(Asura_GUIMenu_ButtonSettings *pxSettings, bool &bIsSoundEffectPlayed)
{
    bIsSoundEffectPlayed = false;

    unsigned int uHashHotLink = pxSettings->GetHotLink();

    if (uHashHotLink != 0u) {
        Asura_GUIMenu_Root *pxHotLinkObject = Asura_GUIMenu_System::FindRootObjectByID(uHashHotLink);

        ASURA_ASSERTF(pxHotLinkObject, "Failed to find hotlinked menu (ID: 0x%X)", uHashHotLink);
        if (pxHotLinkObject != NULL) {
            Asura_GUIMenu_Menu_Page *pxOwnerMenuOfThis = Asura_GUIMenu_System::FindParentMenuOfObjectID(GetID());
            Asura_GUIMenu_Menu_Page *pxOwnerMenuOfHotLink = Asura_GUIMenu_System::FindParentMenuOfObjectID(uHashHotLink);
            if (pxOwnerMenuOfThis != NULL && !pxOwnerMenuOfThis->CanRecieveInput()) {
                return false;
            }
            if (pxHotLinkObject->GetType() != 1) {
                if (pxOwnerMenuOfThis == pxOwnerMenuOfHotLink) {
                    Asura_GUIMenu_System::DispatchMessageA(pxHotLinkObject, GetID(), 4u, 0u, 0u);
                    unsigned int uRollOutWidgetHash = GetID();
                    if (pxOwnerMenuOfThis != NULL && pxOwnerMenuOfThis->GetType() == 1 && (GetButtonFlags() & 2)) {
                        uRollOutWidgetHash = pxOwnerMenuOfThis->GetActiveWidgetHash();
                    }
                    if (uHashHotLink != uRollOutWidgetHash && uRollOutWidgetHash != 0u) {
                        Asura_GUIMenu_System::DispatchMessageA(uRollOutWidgetHash, uRollOutWidgetHash, 5u, 0u, 0u);
                    }
                }
                Asura_GUIMenu_Menu_Page *pxHotLinkMenu = pxOwnerMenuOfHotLink;
                PlayHotLinkSoundEffect();
                bIsSoundEffectPlayed = true;
                bool bControlFocus = true;
                bool bSetBackLink = !DontSetBackLink() && !DuplicateBackLink();
                Asura_GUIMenu_System::OpenMenuPageOnWidget(pxHotLinkMenu->GetID(), uHashHotLink, bControlFocus, bSetBackLink);
                Asura_GUIMenu_Menu_Page *pxOwnerMenu = pxOwnerMenuOfThis;
                if (DuplicateBackLink()) {
                    unsigned int uBackMenu = 0u;
                    unsigned int uBackWidget = 0u;
                    pxOwnerMenu->GetBackMenuAndWidgetHash(uBackMenu, uBackWidget, true);
                    pxHotLinkMenu->SetBackMenuHash(uBackMenu, uBackWidget);
                }
                if (IsButtonFlagSet(1u) == true) {
                    bool bClose = pxOwnerMenuOfThis != NULL;
                    if (bClose == true) {
                        Asura_GUIMenu_System::DeferOpeningMenuPage(pxHotLinkMenu, pxOwnerMenu, false);
                    }
                    return bClose;
                }
            } else if (pxOwnerMenuOfThis != pxHotLinkObject) {
                Asura_GUIMenu_Menu_Page *pxHotLinkMenu = static_cast<Asura_GUIMenu_Menu_Page *>(pxHotLinkObject);
                PlayHotLinkSoundEffect();
                bIsSoundEffectPlayed = true;
                bool bControlFocus = true;
                bool bSetBackLink = !DontSetBackLink() && !DuplicateBackLink();
                Asura_GUIMenu_System::OpenMenuPage(uHashHotLink, bControlFocus, bSetBackLink);
                Asura_GUIMenu_Menu_Page *pxOwnerMenu = pxOwnerMenuOfThis;
                if (DuplicateBackLink()) {
                    unsigned int uBackMenu = 0u;
                    unsigned int uBackWidget = 0u;
                    pxOwnerMenu->GetBackMenuAndWidgetHash(uBackMenu, uBackWidget, true);
                    pxHotLinkMenu->SetBackMenuHash(uBackMenu, uBackWidget);
                }
                if (IsButtonFlagSet(1u) == true) {
                    bool bClose = pxOwnerMenuOfThis != NULL;
                    if (bClose == true) {
                        Asura_GUIMenu_System::DeferOpeningMenuPage(pxHotLinkMenu, pxOwnerMenu, false);
                    }
                    return bClose;
                }
            } else {










































                ASURA_ASSERTF(false, "Asura_GUIMenu_Widget_Button::UseHotLink - The hotlink set in %s on Menu Page %s is set to activate the same menu page.  This will do nothing.", GetNameAsChar(), pxOwnerMenuOfThis->GetNameAsChar());
            }
        }
    } else if (IsButtonFlagSet(32u)) {
        Asura_GUIMenu_Menu_Page *pxOwnerMenu = Asura_GUIMenu_System::FindParentMenuOfObjectID(GetID());
        if (pxOwnerMenu != NULL && pxOwnerMenu->CanBackOutOfThisMenu()) {
            bool bIsCodeUpdate = false;
            const Asura_GUIMenu_Modifier *pxModifier = FindModifier(ASURA_GUIMENU_MODIFY_DISABLE_GLOBAL_AUDIO);
            if (!pxModifier || !(pxModifier->GetIntData() & 4)) {
                Asura_GUIMenu_Audio::Play(ASURA_GUIMENU_AUDIO_TYPE_ON_CANCEL);
            }
            unsigned int uMenuHash;
            unsigned int uWidgetHash;
            pxOwnerMenu->GetBackMenuAndWidgetHash(uMenuHash, uWidgetHash, false);
            Asura_GUIMenu_Menu_Page *pxPageToBackInto = NULL;
            if (uMenuHash != 0u) {
                pxPageToBackInto = Asura_GUIMenu_System::GetMenuPageByID(uMenuHash);
                if (pxPageToBackInto != NULL && (pxPageToBackInto->GetMenuPageFlags() & 0x10)) {
                    bIsCodeUpdate = true;
                }
                if (bIsCodeUpdate) {
                    Asura_GUIMenu_System::InitMenuPageData(uMenuHash, true);
                } else {
                    Asura_GUIMenu_System::OpenMenuPageOnWidget(uMenuHash, uWidgetHash, true, false);
                }
            }
            pxOwnerMenu->EnableBackTransitionMode();
            if (pxPageToBackInto != NULL) {
                pxPageToBackInto->EnableBackTransitionMode();
            }
            pxOwnerMenu->ClearBackMenuHash();
            if (pxOwnerMenu->ShouldCloseMenuOnBackAction()) {
                if (pxOwnerMenu->GetMenuPageFlags() & 0x10) {
                    Asura_GUIMenu_System::DeInitMenuPageData(GetID());
                } else {
                    Asura_GUIMenu_System::CloseMenuPage(GetID(), false);
                }
            }
            if (pxPageToBackInto != NULL) {
                Asura_GUIMenu_System::DeferOpeningMenuPage(pxPageToBackInto, pxOwnerMenu, false);
            }
            return true;
        }
    } else if (IsButtonFlagSet(1u) == true) {
        Asura_GUIMenu_Root *pxOwnerMenuOfThis = Asura_GUIMenu_System::FindParentMenuOfObjectID(GetID());
        if (pxOwnerMenuOfThis != NULL) {
            PlayHotLinkSoundEffect();
            bIsSoundEffectPlayed = true;
            return true;
        }
    }
    return false;
} // pdbx: the closing brace's line entry is line 700
// pdbx: overlap: the first line entry of Asura_GUIMenu_Widget_Button::PlayHotLinkSoundEffect is line 704, but line 715 is the first free one

// match: 0x00FC5F20
void Asura_GUIMenu_Widget_Button::PlayHotLinkSoundEffect()
{
    if (!IsButtonFlagSet(2u)) {
        const Asura_GUIMenu_Modifier *pxModifier = FindModifier(ASURA_GUIMENU_MODIFY_DISABLE_GLOBAL_AUDIO);
        if (TrapBackKeyPress()) {
            if (!pxModifier || !(pxModifier->GetIntData() & 4)) {
                Asura_GUIMenu_Audio::Play(ASURA_GUIMENU_AUDIO_TYPE_ON_CANCEL);
            }
        } else {
            if (!pxModifier || !(pxModifier->GetIntData() & 2)) {
                Asura_GUIMenu_Audio::Play(ASURA_GUIMENU_AUDIO_TYPE_ON_ACCEPT);
            }
        }
    }
} // pdbx: the closing brace's line entry is line 727
// pdbx: overlap: the first line entry of Asura_GUIMenu_Widget_Button::IsButtonFlagSet is line 732, but line 737 is the first free one

// match: 0x00FC5FF0
bool Asura_GUIMenu_Widget_Button::IsButtonFlagSet(unsigned int uButtonFlag) const
{
    return (m_uButtonFlags & uButtonFlag) != 0;
} // pdbx: the closing brace's line entry is line 734
// pdbx: overlap: the first line entry of Asura_GUIMenu_Widget_Button::DontSetBackLink is line 737, but line 744 is the first free one

// match: 0x00FC6040
bool Asura_GUIMenu_Widget_Button::DontSetBackLink() const
{
    return IsButtonFlagSet(4u);
} // pdbx: the closing brace's line entry is line 739
// pdbx: overlap: the first line entry of Asura_GUIMenu_Widget_Button::DuplicateBackLink is line 742, but line 751 is the first free one

// match: 0x00FC60A0
bool Asura_GUIMenu_Widget_Button::DuplicateBackLink() const
{
    return IsButtonFlagSet(64u);
} // pdbx: the closing brace's line entry is line 744
// pdbx: overlap: the first line entry of Asura_GUIMenu_Widget_Button::TrapBackKeyPress is line 747, but line 758 is the first free one

// match: 0x00FC6100
bool Asura_GUIMenu_Widget_Button::TrapBackKeyPress() const
{
    return IsButtonFlagSet(8u);
} // pdbx: the closing brace's line entry is line 749
// pdbx: overlap: the first line entry of Asura_GUIMenu_Widget_Button::SetButtonFlag is line 755, but line 765 is the first free one

// match: 0x00FC6160
void Asura_GUIMenu_Widget_Button::SetButtonFlag(unsigned int uButtonFlag, bool bTrueOrFalse)
{
    if (bTrueOrFalse) {
        m_uButtonFlags |= uButtonFlag;
    } else {
        m_uButtonFlags &= (0xFFFFFFFFu - uButtonFlag);
    }
} // pdbx: the closing brace's line entry is line 764
// pdbx: overlap: the first line entry of Asura_GUIMenu_Widget_Button::GetButtonFlags is line 769, but line 780 is the first free one

// match: 0x00FC61E0
unsigned int Asura_GUIMenu_Widget_Button::GetButtonFlags() const
{
    return m_uButtonFlags;
} // pdbx: the closing brace's line entry is line 771
// pdbx: overlap: the first line entry of Asura_GUIMenu_Widget_Button::GetButtonFlagsAsPtr is line 776, but line 787 is the first free one

// match: 0x00FC6220
unsigned int *Asura_GUIMenu_Widget_Button::GetButtonFlagsAsPtr()
{
    return &m_uButtonFlags;
} // pdbx: the closing brace's line entry is line 778
// pdbx: overlap: the first line entry of Asura_GUIMenu_Widget_Button::SetButtonFlags is line 782, but line 794 is the first free one

// match: 0x00FC6260
void Asura_GUIMenu_Widget_Button::SetButtonFlags(unsigned int uButtonFlags)
{
    m_uButtonFlags = uButtonFlags;
} // pdbx: the closing brace's line entry is line 784











// match: 0x00FC62B0
void Asura_GUIMenu_Widget_Button::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_GUIMenu_Root *pxParentObject, unsigned int uChunkVersion)
{
    unsigned int uHashLinkToObject;
    Asura_GUIMenu_ButtonSettings *pxSetttings;
    Asura_GUIMenu_ActionButtonCommand *pxAction;
    unsigned int uButtonPress;
    unsigned int uNonSelectedButtonPress;
    Asura_GUIMenu_ButtonSettings *pxButtonSettings;
    Asura_GUIMenu_Widget_Base::ReadFromChunkStream(xStream, pxParentObject, 0xFFFFFFFFu);
    ReadAllChildObjects(xStream, this);
    uHashLinkToObject = 0u;
    if (uChunkVersion <= 4u) {
        xStream >> uHashLinkToObject;
    }
    xStream >> m_uButtonFlags;


    if (uChunkVersion == 1u) {

        m_xCommandManager.SetButtonSettingsCount(1u);

        pxSetttings = m_xCommandManager.GetButtonSettingsData(0u);
        pxAction = pxSetttings->m_xCommands.GetActionButtonCommandData(0u);
        if (pxAction != NULL) {

            pxAction->m_xCommand.ReadFromChunkStream(xStream);
        }
    }


    if (uChunkVersion >= 2u) {

        m_xCommandManager.ReadFromChunkStream(xStream);
    }

    if (uChunkVersion >= 3u) {

        xStream >> m_fMinTimeBeforeActive;
        xStream >> m_fTimeBeforeAutoclick;
    }

    if (uChunkVersion >= 4u) {
        if (uChunkVersion == 4u) {






            xStream >> uButtonPress;
            xStream >> uNonSelectedButtonPress;


            pxButtonSettings = m_xCommandManager.GetButtonSettingsDataFromKeyPress(uButtonPress);
            if (pxButtonSettings == NULL) {


                pxButtonSettings = m_xCommandManager.AddButtonSettingsData(uButtonPress);


                if (uButtonPress != 16u) {

                    SetButtonFlag(16u, true);
                }
            }

            if (pxButtonSettings != NULL) {


                pxButtonSettings->m_uHashLinkToObject = uHashLinkToObject;


            }
        }
    }
} // pdbx: the closing brace's line entry is line 886


















































// match: 0x00FC6530
void Asura_GUIMenu_Widget_Button::RenderFunctionalAdditionalInfo(unsigned int &uRow, unsigned int uCol)
{
    unsigned int uTextColour = 0xFF0000FF;
    Asura_String xStrFlags("");
    if (IsButtonFlagSet(2u)) {
        xStrFlags += "(Auto-Click) ";
    }
    if (IsButtonFlagSet(1u)) {
        xStrFlags += "(Close On Click) ";
    }
    if (IsButtonFlagSet(8u)) {
        xStrFlags += "(Trap Back KeyPress) ";
    }
    if (IsButtonFlagSet(32u)) {
        xStrFlags += "(Go Back) ";
    }
    if (!xStrFlags.IsBlank()) {
        Asura_DebugText::AddTextBlock(uCol, uRow, uTextColour, 0, "%s", xStrFlags.GetString());
        ++uRow;
    }

    uTextColour = 0xFF00FFFF;
    if (m_fMinTimeBeforeActive > 0.0f) {
        const Asura_GUIMenu_Menu_Page *pxMenuPage = FindOwnerMenu();
        if (pxMenuPage != NULL) {
            float fTimeRemaining = Asura_Maths::Max<float>(0.0f, m_fMinTimeBeforeActive - pxMenuPage->GetTimeFocused());
            Asura_DebugText::AddTextBlock(uCol, uRow, uTextColour, 0, "Time Before Active (%f)  Time Remaining = %f", m_fMinTimeBeforeActive, fTimeRemaining);
            ++uRow;
        }
    }

    if (IsButtonFlagSet(2u)) {
        float fTimeRemaining = Asura_Maths::Max<float>(0.0f, m_fTimeBeforeAutoclick - m_fButtonVisibleTime);
        Asura_DebugText::AddTextBlock(uCol, uRow, uTextColour, 0, "Auto-Click Time (%f) Time Remaining = %f", m_fTimeBeforeAutoclick, fTimeRemaining);
        ++uRow;
    }

    for (unsigned int u = 0u; u < m_xCommandManager.GetButtonSettingsCount(); ++u) {
        Asura_GUIMenu_ButtonSettings *pxSettings = m_xCommandManager.GetButtonSettingsData(u);
        unsigned int uHotLinkID = pxSettings->GetHotLink();
        uTextColour = 0xFFFFFF00;
        if (uHotLinkID == 0u) { // RULE-EXCEPTION: R17, target emits jne+jmp from empty if/else (commented-out debug log)
        } else {
            Asura_GUIMenu_Root *pxHotLinkObject = Asura_GUIMenu_System::FindRootObjectByID(uHotLinkID);
            if (pxHotLinkObject != NULL) {
                Asura_String xName;
                Asura_GUIMenu_System::DebugNameBuilder(pxHotLinkObject, xName);
                Asura_DebugText::AddTextBlock(uCol, uRow++, uTextColour, 0, "%s : Hotlink = (%s)", pxSettings->GetKeyPressName(), xName.GetString());
            } else {
                Asura_DebugText::AddTextBlock(uCol, uRow++, uTextColour, 0, "%s : Hotlink not found", pxSettings->GetKeyPressName());
            }
        }
        uTextColour = 0xFF5EE1FF;
        for (unsigned int i = 0u; i < pxSettings->m_xCommands.GetActionButtonCount(); ++i) {
            Asura_GUIMenu_ActionButtonCommand *pxCommand = pxSettings->m_xCommands.GetActionButtonCommandData(i);
            if (pxCommand != NULL) {
                if (pxCommand->m_xCommand.m_xConsoleCmdArgs.IsBlank()) {
                    Asura_DebugText::AddTextBlock(uCol, uRow++, uTextColour, 0, "%s()", pxCommand->m_xCommand.GetName().GetString());
                } else {
                    Asura_DebugText::AddTextBlock(uCol, uRow++, uTextColour, 0, "%s(%s)", pxCommand->m_xCommand.GetName().GetString(), pxCommand->m_xCommand.m_xConsoleCmdArgs.GetString());
                }
            }
        }
    }
}



// match: 0x00FC6B70
void Asura_GUIMenu_Widget_Button::SetupDefaultElements()
{
}

// pdbx: globals the PDB places in Asura_GUIMenu_Widget_Button.obj (their lines are not recorded):
//   0x01A2EAF0  Asura_GUIMenu_Root::ConvertOldStyleFlagsMappings g_axConvertButtonStyleFlags[3];

// pdbx: functions the PDB places in Asura_GUIMenu_Widget_Button.obj whose lines are in other files (or that have none):
//   0x00FC4D00  Asura_GUIMenu_ConditionVarManager::SetForceHidden  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_commandconsole.h:316
//   0x00FC5400  Asura_GUIMenu_System::SetPageHandledInputHash  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_system.h:310
//   0x00FC5440  Asura_GUIMenu_System::GetPageHandledInputHash  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_system.h:311
//   0x00FC4DE0  Asura_GUIMenu_System::GetCurrentButtonPresses  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_system.h:383
//   0x00FC4D50  Asura_GUIMenu_Widget_Base::SetCurrentState  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_widget_base.h:214
//   0x00FC5600  Asura_GUIMenu_Widget_Base::IsFocusedObject  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_widget_base.h:223
//   0x00FC6BB0  Asura_Maths::Max<float>  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:57
//   0x00FC45F0  Asura_GUIMenu_Widget_Button::`scalar deleting destructor'  (no line entries)
