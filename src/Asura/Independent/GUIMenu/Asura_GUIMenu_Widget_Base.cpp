#include "GUIMenu/Asura_GUIMenu_Widget_Base.h"
#include "GUIMenu/Asura_GUIMenu_System.h"
#include "GUIMenu/Asura_GUIMenu_Audio.h"
#include "GUIMenu/Asura_GUIMenu_Modifier.h"
#include "GUIMenu/Asura_Profiling_GUIMenu.h"
#include "GUIMenu/Asura_GUIMenu_Menu_Page.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"

// data: 0x01A2EA88
static Asura_GUIMenu_Root::ConvertOldStyleFlagsMappings g_axConvertWidgetBaseStyleFlags[9] = {
    { 0x0100, Asura_GUIMenu_Root::ASURA_GUIMENU_WIDGET_BASE_STYLE_FLAG_NAVID_UP },
    { 0x0200, Asura_GUIMenu_Root::ASURA_GUIMENU_WIDGET_BASE_STYLE_FLAG_NAVID_DOWN },
    { 0x0400, Asura_GUIMenu_Root::ASURA_GUIMENU_WIDGET_BASE_STYLE_FLAG_NAVID_LEFT },
    { 0x0800, Asura_GUIMenu_Root::ASURA_GUIMENU_WIDGET_BASE_STYLE_FLAG_NAVID_RIGHT },
    { 0x1000, Asura_GUIMenu_Root::ASURA_GUIMENU_WIDGET_BASE_STYLE_FLAG_SELECTABLE },
    { 0x2000, Asura_GUIMenu_Root::ASURA_GUIMENU_WIDGET_BASE_STYLE_FLAG_ONROLLIN_COMMAND },
    { 0x4000, Asura_GUIMenu_Root::ASURA_GUIMENU_WIDGET_BASE_STYLE_FLAG_ONROLLOUT_COMMAND },
    { 0x8000, Asura_GUIMenu_Root::ASURA_GUIMENU_WIDGET_BASE_STYLE_FLAG_ISALWAYSSELECTABLE },
    { 0x0000, Asura_GUIMenu_Root::ASURA_GUIMENU_STYLE_MAX_FLAGS },
};










































































// match: 0x00FC24A0
Asura_GUIMenu_Widget_Base::Asura_GUIMenu_Widget_Base()
    : m_bSelectable(true),
      m_bCanBeSelectable(true),
      m_bIsAlwaysSelectable(false),
      m_bIsFocusedObject(false),
      m_uCurrentState(ASURA_GUIMENU_WIDGET_STATE_DEFAULT),
      m_bHasBeenThroughOnInit(false)
{
    unsigned int u;
    for (u = 0; u < ASURA_GUIMENU_UI_NAV_EXIT_MAX; ++u) {
        m_auHashNavID[u] = 0;
    }
}
// match: 0x00FC2880
Asura_GUIMenu_Widget_Base::~Asura_GUIMenu_Widget_Base()
{
    Asura_GUIMenu_System::RemoveWidgetFromSearchCache(GetID());
}

// match: 0x00FC2920
void Asura_GUIMenu_Widget_Base::Update(float fElapsedTime)
{
    Asura_GUIMenu_Root::Update(fElapsedTime);

    switch (m_uCurrentState) {
    case ASURA_GUIMENU_WIDGET_STATE_DEFAULT:
        break;
    case ASURA_GUIMENU_WIDGET_STATE_ROLL_ON:
        ProcessStateChangeTrigger(m_uCurrentState, ASURA_GUIMENU_WIDGET_STATE_HILIGHTED);
        m_uCurrentState = ASURA_GUIMENU_WIDGET_STATE_HILIGHTED;
        break;
    case ASURA_GUIMENU_WIDGET_STATE_HILIGHTED:
        break;
    case ASURA_GUIMENU_WIDGET_STATE_CLICKED:
        break;
    case ASURA_GUIMENU_WIDGET_STATE_ROLL_OFF:
        ProcessStateChangeTrigger(m_uCurrentState, ASURA_GUIMENU_WIDGET_STATE_DEFAULT);
        m_uCurrentState = ASURA_GUIMENU_WIDGET_STATE_DEFAULT;
        break;
    default:
        break;
    }
}





















// match: 0x00FC2A10
void Asura_GUIMenu_Widget_Base::Render(unsigned int uState)
{
    if (IsRenderingDisabled()) {
        return;
    }
    const unsigned int uContainerCount = GetContainerCount();
    for (unsigned int u = 0; u < uContainerCount; ++u) {
        if (m_ppxContainerParts[u]->IsActionEnabled(m_uCurrentState)) {





            ASURA_ASSERT(!(uState & m_uCurrentState), "widget state overlaps with parent");
            m_ppxContainerParts[u]->Render(uState | m_uCurrentState);
        }
    }
}

// match: 0x00FC2B90
void Asura_GUIMenu_Widget_Base::Copy(const Asura_GUIMenu_Root *pxSource)
{
    Asura_GUIMenu_Root::Copy(pxSource);
    const Asura_GUIMenu_Widget_Base *pxSourceWidget = static_cast<const Asura_GUIMenu_Widget_Base *>(pxSource);
    m_xOnRollInCommand.Copy(&pxSourceWidget->m_xOnRollInCommand);
    m_xOnRollOutCommand.Copy(&pxSourceWidget->m_xOnRollOutCommand);
    m_bCanBeSelectable = pxSourceWidget->m_bCanBeSelectable;
    m_bIsAlwaysSelectable = pxSourceWidget->m_bIsAlwaysSelectable;
}

// match: 0x00FC2C90
void Asura_GUIMenu_Widget_Base::CopySpecial(const Asura_GUIMenu_Root *pxSource, Asura_GUIMenu_Root::Copy_Special eCopyType)
{
    Asura_GUIMenu_Root::CopySpecial(pxSource, eCopyType);
    if (pxSource->IsWidget()) {
        const Asura_GUIMenu_Widget_Base *pxSourceWidget = static_cast<const Asura_GUIMenu_Widget_Base *>(pxSource);
        if (eCopyType == COPY_MAIN) {
            m_xOnRollInCommand.Copy(&pxSourceWidget->m_xOnRollInCommand);
            m_xOnRollOutCommand.Copy(&pxSourceWidget->m_xOnRollOutCommand);
            m_bCanBeSelectable = pxSourceWidget->m_bCanBeSelectable;
            m_bIsAlwaysSelectable = pxSourceWidget->m_bIsAlwaysSelectable;
        }
    }
}

// match: 0x00FC2DB0
unsigned int Asura_GUIMenu_Widget_Base::ProcessNavigationInput(unsigned int uButtonPresses)
{
    unsigned int uButtonsTrapped = 0;
    bool bNavigateChange = false;
    unsigned int uHashExitID = 0;

    if (uButtonPresses & 1) {
        uHashExitID = GetNavExitID(ASURA_GUIMENU_UI_NAV_EXIT_UP);
        if (uHashExitID != 0) {
            uButtonsTrapped |= 1;
        }
        bNavigateChange = true;
    } else if (uButtonPresses & 2) {
        uHashExitID = GetNavExitID(ASURA_GUIMENU_UI_NAV_EXIT_DOWN);
        if (uHashExitID != 0) {
            uButtonsTrapped |= 2;
        }
        bNavigateChange = true;
    } else if (uButtonPresses & 4) {
        uHashExitID = GetNavExitID(ASURA_GUIMENU_UI_NAV_EXIT_LEFT);
        if (uHashExitID != 0) {
            uButtonsTrapped |= 4;
        }
        bNavigateChange = true;
    } else if (uButtonPresses & 8) {
        uHashExitID = GetNavExitID(ASURA_GUIMENU_UI_NAV_EXIT_RIGHT);
        if (uHashExitID != 0) {
            uButtonsTrapped |= 8;
        }
        bNavigateChange = true;
    }

    if (uHashExitID != 0) {
        if (uHashExitID != GetID()) {
            Asura_GUIMenu_System::DispatchMessageA(uHashExitID, GetID(), 4, 0, uButtonsTrapped);
            Asura_GUIMenu_System::DispatchMessageA(this, GetID(), 5, 0, 0);
        }
    }
    if (bNavigateChange) {
        if (uHashExitID != 0) {
            const Asura_GUIMenu_Modifier *pxModifier = FindModifier(ASURA_GUIMENU_MODIFY_DISABLE_GLOBAL_AUDIO);
            if (!pxModifier || !(pxModifier->GetIntData() & 1)) {
                Asura_GUIMenu_Audio::Play(ASURA_GUIMENU_AUDIO_TYPE_ON_NAVIGATE);
            }
        } else if (GetNavExitID(ASURA_GUIMENU_UI_NAV_EXIT_UP) || GetNavExitID(ASURA_GUIMENU_UI_NAV_EXIT_DOWN) || GetNavExitID(ASURA_GUIMENU_UI_NAV_EXIT_LEFT) || GetNavExitID(ASURA_GUIMENU_UI_NAV_EXIT_RIGHT)) {
            const Asura_GUIMenu_Modifier *pxModifier = FindModifier(ASURA_GUIMENU_MODIFY_DISABLE_GLOBAL_AUDIO);
            if (!pxModifier || !(pxModifier->GetIntData() & 0x10)) {
                Asura_GUIMenu_Audio::Play(ASURA_GUIMENU_AUDIO_TYPE_FAILURE);
            }
        }
    }
    return uButtonsTrapped;
}

// match: 0x00FC3010
unsigned int Asura_GUIMenu_Widget_Base::ProcessInputActivity(const Asura_GUIMenu_Input &xInput)
{
    int iActionButtonIndex = -1;
    unsigned int uButtonsTrapped = 0;
    const unsigned int uButtonPresses = xInput.m_uButtonPresses;
    uButtonsTrapped = ProcessNavigationInput(uButtonPresses);

    if (uButtonsTrapped == 0) {
        for (unsigned int u = 0; u <= 13; ++u) {
            unsigned int uAcceptType = 1 << u;
            if (uButtonPresses & uAcceptType) {
                iActionButtonIndex = uAcceptType;
                uButtonsTrapped |= uAcceptType;
            }
        }
    }

    if (xInput.m_bUseCursor && ContainsPos(xInput.m_xCursorPos)) {
        if (uButtonPresses & 0x40000000) {
            iActionButtonIndex = 0x40000000;
            uButtonsTrapped |= 0x40000000;
        }
    }
    if (iActionButtonIndex != -1) {
        if (Asura_GUIMenu_System::IsDoingTextInput()) {
            Asura_GUIMenu_System::EndTextInput(true);
        }
        Asura_GUIMenu_System::DispatchMessageA(this, GetID(), 3, GetType(), uButtonsTrapped);
    }
    return uButtonsTrapped;
}

// match: 0x00FC3190
void Asura_GUIMenu_Widget_Base::SetHiddenByConditionVar(bool bTF)
{
    Asura_GUIMenu_Root::SetHiddenByConditionVar(bTF);
    SetSelectable(!bTF);
}

// match: 0x00FC3260
bool Asura_GUIMenu_Widget_Base::OnDeInit(const Asura_Message_GUIMenu_Notify *pxMessage)
{
    Asura_GUIMenu_Root *pxItem;
    const unsigned int uContainerCount = GetContainerCount();
    for (unsigned int u = 0; u < uContainerCount; ++u) {
        pxItem = m_ppxContainerParts[u];
        if (pxItem && pxItem->IsWidget()) {
            Asura_GUIMenu_System::DispatchMessageA(pxItem, GetID(), 8, 0, 0);
        }
    }
    return true;
}

// match: 0x00FC3330
bool Asura_GUIMenu_Widget_Base::HandleMessage(const Asura_Message_GUIMenu_Notify *pxMessage)
{
    bool bRet = false;
    Asura_GUIMenu_Widget_State eCurrentState = GetCurrentState();
    unsigned int uMessageType = pxMessage->uActionType & 0xFFFF;

    switch (uMessageType) {
    case 7:
        bRet = OnInit(pxMessage);
        break;
    case 8:
        bRet = OnDeInit(pxMessage);
        break;
    case 1:
        bRet = OnDataChange(pxMessage);
        break;
    case 2:
        bRet = OnDataRequest(pxMessage);
        break;
    case 3:
        if (eCurrentState != ASURA_GUIMENU_WIDGET_STATE_DISABLED) {
            bRet = OnClicked(pxMessage);
        }
        break;
    case 4:
        SetAsFocusedObject(true);
        if (eCurrentState != ASURA_GUIMENU_WIDGET_STATE_DISABLED) {
            bRet = OnRollIn(pxMessage);
        }
        break;
    case 5:
        SetAsFocusedObject(false);
        if (eCurrentState != ASURA_GUIMENU_WIDGET_STATE_DISABLED) {
            bRet = OnRollOut(pxMessage);
        }
        break;
    case 6:
        bRet = OnEnable(pxMessage);
        break;
    default:
        break;
    }

    return bRet;
}

















































































































// match: 0x00FC35A0
unsigned int Asura_GUIMenu_Widget_Base::GetNavExitID(Asura_GUIMenu_Navigation_Exit uExit) const
{
    unsigned int auHashIDs[64];
    return GetNavExitID_Internal(uExit, auHashIDs, 0);
}
// match: 0x00FC3640
// stop: relocation CRC: second ucIgnore (line 509) scope 22, ours 21 (+1 after assert #1), 26/26 lines exact; all if/for between asserts are braced and FindWidgetObjectByID matches elsewhere; none of 5 other builds has code in gap 503..508
unsigned int Asura_GUIMenu_Widget_Base::GetNavExitID_Internal(Asura_GUIMenu_Navigation_Exit uExit, unsigned int *puHashIds, unsigned int uCount) const
{
    unsigned int uHashExitID = 0;

    ASURA_ASSERT(uExit < ASURA_GUIMENU_UI_NAV_EXIT_MAX, "Asura_GUIMenu_Widget_Base::GetNavExitID - uExit >= ASURA_GUIMENU_UI_NAV_EXIT_MAX");

    uHashExitID = m_auHashNavID[uExit];

    if (uHashExitID != 0) {

        for (unsigned int u = 0; u < uCount; ++u) {

            if (uHashExitID == puHashIds[u]) {


                return 0;
            }
        }


        const Asura_GUIMenu_Widget_Base *pxWidgetBase = Asura_GUIMenu_System::FindWidgetObjectByID(uHashExitID);






        ASURA_ASSERTF(pxWidgetBase, "broken navigation link in widget %s on menu page %s", GetNameAsChar(), FindOwnerMenu() ? FindOwnerMenu()->GetNameAsChar() : "unknown");



        if (pxWidgetBase) {

            bool bSkipPastWidget = !pxWidgetBase->IsSelectable();
            { // PDB block +0x18B..+0x1D2, pxParent









                Asura_GUIMenu_Root *pxParent = pxWidgetBase->GetParentObject();
                while (pxParent) {

                    if (pxParent->IsWidget()) {

                        Asura_GUIMenu_Widget_Base *pxParentWidget = static_cast<Asura_GUIMenu_Widget_Base *>(pxParent);
                        bSkipPastWidget |= pxParentWidget->IsHiddenByConditionVar();
                    }
                    pxParent = pxParent->GetParentObject();
                } }
















            if (bSkipPastWidget) {

                if (uCount < 64) {

                    puHashIds[uCount++] = uHashExitID;
                    return pxWidgetBase->GetNavExitID_Internal(uExit, puHashIds, uCount);
                }
            }
        }
    }
    return uHashExitID;
}
// match: 0x00FC38F0


void Asura_GUIMenu_Widget_Base::SetNavExitID(Asura_GUIMenu_Navigation_Exit uExit, unsigned int hashExitID)
{
    ASURA_ASSERT(uExit < ASURA_GUIMENU_UI_NAV_EXIT_MAX, "Asura_GUIMenu_Widget_Base::GetNavExitID - uExit >= ASURA_GUIMENU_UI_NAV_EXIT_MAX");
    m_auHashNavID[uExit] = hashExitID;
}

// match: 0x00FC39B0
void Asura_GUIMenu_Widget_Base::SetNavExitIDs(unsigned int uHashUp, unsigned int uHashDown, unsigned int uHashLeft, unsigned int uHashRight)
{
    SetNavExitID(ASURA_GUIMENU_UI_NAV_EXIT_LEFT, uHashLeft);
    SetNavExitID(ASURA_GUIMENU_UI_NAV_EXIT_RIGHT, uHashRight);
    SetNavExitID(ASURA_GUIMENU_UI_NAV_EXIT_UP, uHashUp);
    SetNavExitID(ASURA_GUIMENU_UI_NAV_EXIT_DOWN, uHashDown);
}

// match: 0x00FC3A40
Asura_GUIMenu_Widget_Base *Asura_GUIMenu_Widget_Base::FindSelectableWidgetAtPos(const Asura_Vector_2 &xPos)
{
    if (IsSelectable()) {
        if (ContainsPos(xPos)) {
            for (unsigned int u = 0; u < GetContainerCount(); ++u) {
                if (m_ppxContainerParts[u]->ContainsPos(xPos)) {
                    return this;
                }
            }
        }
    }
    return Asura_GUIMenu_Root::FindSelectableWidgetAtPos(xPos);
}










// match: 0x00FC3B50
bool Asura_GUIMenu_Widget_Base::Whisper(const Asura_Message_GUIMenu_Notify *pxNotify)
{
    bool bMessageHandled = false;

    ASURA_ASSERT(pxNotify != NULL, "Asura_GUIMenu_Widget_Base::Whisper - Asura_Message_GUIMenu_Notify* pxNotify == NULL");
    if (pxNotify->uToID == GetID() || pxNotify->uToID == 0) {
        bMessageHandled = HandleMessage(pxNotify);
    }
    if (!bMessageHandled || pxNotify->uToID == 0) {
        const unsigned int uContainerCount = GetContainerCount();
        for (unsigned int u = 0; u < uContainerCount; ++u) {
            bMessageHandled = m_ppxContainerParts[u]->Whisper(pxNotify);
            if (bMessageHandled == true && pxNotify->uToID != 0) {
                break;
            }
        }
    }
    return bMessageHandled;
}

// match: 0x00FC3CE0
bool Asura_GUIMenu_Widget_Base::OnInit(const Asura_Message_GUIMenu_Notify *pxMessage)
{
    const unsigned int uContainerCount = GetContainerCount();
    for (unsigned int u = 0; u < uContainerCount; ++u) {
        if (m_ppxContainerParts[u] && m_ppxContainerParts[u]->IsWidget()) {
            Asura_GUIMenu_System::DispatchMessageA(m_ppxContainerParts[u], GetID(), 7, 0, 0);
        }
    }
    if (!m_bHasBeenThroughOnInit) {
        ProcessTriggerEvent(Asura_GUIMenu_Trigger::ENTER_STATE_DEFAULT, true);
        m_bHasBeenThroughOnInit = true;
    } else {
        ProcessStateChangeTrigger(m_uCurrentState, ASURA_GUIMENU_WIDGET_STATE_DEFAULT);
    }
    m_uCurrentState = ASURA_GUIMENU_WIDGET_STATE_DEFAULT;
    return false;
}

// match: 0x00FC3E30
void Asura_GUIMenu_Widget_Base::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_GUIMenu_Root *pxParentObject, unsigned int uChunkVersion)
{
    Asura_GUIMenu_Root::ReadFromChunkStream(xStream, pxParentObject, 0xFFFFFFFFu);
    unsigned int uLocalChunkVersion = ReadVersionNumber(xStream);
    if (CheckVersionNumber(uLocalChunkVersion, ASURA_GUIMENU_CHUNK_TYPE_WIDGET_BASE, xStream.GetFileHandle()) == true) {
        for (unsigned int u = 0; u < ASURA_GUIMENU_UI_NAV_EXIT_MAX; ++u) {
            xStream >> m_auHashNavID[u];
        }
        if (uLocalChunkVersion >= 2) {
            m_xOnRollInCommand.ReadFromChunkStream(xStream);
            m_xOnRollOutCommand.ReadFromChunkStream(xStream);
        }
        if (uLocalChunkVersion >= 1) {
            xStream >> m_bCanBeSelectable;
        }
        if (uLocalChunkVersion >= 3) {
            xStream >> m_bIsAlwaysSelectable;
        }
    }
    Asura_GUIMenu_System::AddLoadingWidgetToSearchCache(this);
}

// match: 0x00FC3FA0
void Asura_GUIMenu_Widget_Base::ProcessStateChangeTrigger(Asura_GUIMenu_Widget_State eOldState, Asura_GUIMenu_Widget_State eNewState)
{
    if (eOldState == eNewState) {
        return;
    }

    Asura_GUIMenu_Trigger::Event_Type eExitType = Asura_GUIMenu_Trigger::EVENT_INVALID;
    Asura_GUIMenu_Trigger::Event_Type eEnterType = Asura_GUIMenu_Trigger::EVENT_INVALID;

    switch (eOldState) {
    case ASURA_GUIMENU_WIDGET_STATE_DEFAULT:
        eExitType = Asura_GUIMenu_Trigger::EXIT_STATE_DEFAULT;
        break;
    case ASURA_GUIMENU_WIDGET_STATE_DISABLED:
        eExitType = Asura_GUIMenu_Trigger::EXIT_STATE_DISABLED;
        break;
    case ASURA_GUIMENU_WIDGET_STATE_CLICKED:
        eExitType = Asura_GUIMenu_Trigger::EXIT_STATE_CLICKED;
        break;
    case ASURA_GUIMENU_WIDGET_STATE_ROLL_ON:
        eExitType = Asura_GUIMenu_Trigger::EXIT_STATE_ROLL_ON;
        break;
    case ASURA_GUIMENU_WIDGET_STATE_ROLL_OFF:
        eExitType = Asura_GUIMenu_Trigger::EXIT_STATE_ROLL_OFF;
        break;
    case ASURA_GUIMENU_WIDGET_STATE_HILIGHTED:
        eExitType = Asura_GUIMenu_Trigger::EXIT_STATE_HILIGHT;
        break;
    case ASURA_GUIMENU_WIDGET_STATE_EDITING:
        eExitType = Asura_GUIMenu_Trigger::EXIT_STATE_EDITING;
        break;
    }

    switch (eNewState) {
    case ASURA_GUIMENU_WIDGET_STATE_DEFAULT:
        eEnterType = Asura_GUIMenu_Trigger::ENTER_STATE_DEFAULT;
        break;
    case ASURA_GUIMENU_WIDGET_STATE_DISABLED:
        eEnterType = Asura_GUIMenu_Trigger::ENTER_STATE_DISABLED;
        break;
    case ASURA_GUIMENU_WIDGET_STATE_CLICKED:
        eEnterType = Asura_GUIMenu_Trigger::ENTER_STATE_CLICKED;
        break;
    case ASURA_GUIMENU_WIDGET_STATE_ROLL_ON:
        eEnterType = Asura_GUIMenu_Trigger::ENTER_STATE_ROLL_ON;
        break;
    case ASURA_GUIMENU_WIDGET_STATE_ROLL_OFF:
        eEnterType = Asura_GUIMenu_Trigger::ENTER_STATE_ROLL_OFF;
        break;
    case ASURA_GUIMENU_WIDGET_STATE_HILIGHTED:
        eEnterType = Asura_GUIMenu_Trigger::ENTER_STATE_HILIGHT;
        break;
    case ASURA_GUIMENU_WIDGET_STATE_EDITING:
        eEnterType = Asura_GUIMenu_Trigger::ENTER_STATE_EDITING;
        break;
    }

    ProcessTriggerEvent(eExitType, true);
    ProcessTriggerEvent(eEnterType, true);
}

// match: 0x00FC41D0
bool Asura_GUIMenu_Widget_Base::GetCropRectForChildren(Asura_Bounding_Rectangle &xBounds) const
{
    if (GetParentObject() && GetParentObject()->GetCropRectForChildren(xBounds) == true) {
        xBounds.Clip(m_xScaledWorldBounds);
        return true;
    }
    xBounds = m_xScaledWorldBounds;
    return true;
}
