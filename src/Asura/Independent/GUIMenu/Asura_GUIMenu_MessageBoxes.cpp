#include "GUIMenu/Asura_GUIMenu_MessageBoxes.h"
#include "GUIMenu/Asura_GUIMenu_System.h"
#include "GUIMenu/Asura_GUIMenu_Menu_Page.h"
#include "GUIMenu/Asura_GUIMenu_Widget_Base.h"
#include "Interface/Asura_CommandConsole.h"
#include "Core/Asura_Timers.h"
#include "Core/Asura_Hash.h"
#include "Core/Asura_HashedLocalisedText.h"

// data: 0x01BAAD08
unsigned int Asura_GUIMenu_MessageBox_System::s_uActiveFlags = 0;
// data: 0x01BAAD0C
bool Asura_GUIMenu_MessageBox_System::s_bIsVisibleButton_Yes = false;
// data: 0x01BAAD0D
bool Asura_GUIMenu_MessageBox_System::s_bIsVisibleButton_No = false;
// data: 0x01BAAD0E
bool Asura_GUIMenu_MessageBox_System::s_bIsVisibleButton_Confirm = false;
// data: 0x01BAAD0F
bool Asura_GUIMenu_MessageBox_System::s_bIsVisibleNumericInput = false;
// data: 0x01BAAD10
bool Asura_GUIMenu_MessageBox_System::s_bIsVisibleTextInput = false;
// data: 0x01BAAD11
bool Asura_GUIMenu_MessageBox_System::s_bIsVisibleActivity = false;
// data: 0x01BAAD12
bool Asura_GUIMenu_MessageBox_System::s_bHideAllBoxesTemporarily = false;
// data: 0x01BAAD13
static bool g_bErrorCreatingMessageBoxes = false;
// data: 0x01BAAD14
unsigned int Asura_GUIMenu_MessageBox_System::s_uStatusTextButton_Yes = 0;
// data: 0x01BAAD18
unsigned int Asura_GUIMenu_MessageBox_System::s_uStatusTextButton_No = 0;
// data: 0x01BAAD1C
unsigned int Asura_GUIMenu_MessageBox_System::s_uStatusTextButton_Confirm = 0;
// data: 0x01BAAD20
unsigned int Asura_GUIMenu_MessageBox_System::s_uLastOpenedMenuHash = 0;
// data: 0x01A2E870
unsigned int Asura_GUIMenu_MessageBox_System::s_uMessageBoxPageHash = 0x9B39AC64u;
// data: 0x01BAAD24
int Asura_GUIMenu_MessageBox_System::s_iNumeric = 0;
// data: 0x01BAAD28
wchar_t Asura_GUIMenu_MessageBox_System::s_awcTextInputBuffer[32];
// data: 0x01BAAD7C
Asura_LinkList<Asura_GUIMenu_MessageBox *> Asura_GUIMenu_MessageBox_System::s_xActiveMessageBoxes;





















// match: 0x00F9F4E0
Asura_GUIMenu_MessageBox::Asura_GUIMenu_MessageBox(unsigned int uFlags, Asura_GUIMenu_MessageBox::PRIORITY ePriority, unsigned int uDefaultTextHash, const char *szName)
: m_uPriority(ePriority)
, m_uTimeOpened(0)
, m_uDefaultTextHash(uDefaultTextHash)
, m_uDefaultPageHash(0x33155Fu)
, m_bDeleteOnClose(false)
, m_uNameHash(0)
{
    SetFlags(uFlags);
    if (szName != NULL) {
        m_uNameHash = Asura_GetHashID(szName);
    }

    bool bResult = false;
    if (!GetList().Contains(this)) {
        bResult = GetList().PushBack(this);
    }













    ASURA_ASSERT(bResult, "Error adding messagebox to list");

    if (!bResult) {
        g_bErrorCreatingMessageBoxes = true;
    }
}




// match: 0x00F9F7E0
Asura_GUIMenu_MessageBox::~Asura_GUIMenu_MessageBox()
{
    if (IsOpen()) {
        Close();
    }

    bool bResult = false;
    unsigned int uItem;
    if (GetList().FindIndex(this, uItem)) {
        bResult = GetList().EraseIndex(uItem);
    }











    ASURA_ASSERT(bResult, "Error removing messagebox from list");
}

// match: 0x00F9F930
Asura_GUIMenu_MessageBox::RETURN_VALUE Asura_GUIMenu_MessageBox::OnClickOK()
{
    return RETV_JUST_CLOSE_MSGBOX;
}

// match: 0x00F9F970
Asura_GUIMenu_MessageBox::RETURN_VALUE Asura_GUIMenu_MessageBox::OnClickCancel()
{
    return RETV_JUST_CLOSE_MSGBOX;
}

// match: 0x00F9F9B0
Asura_GUIMenu_MessageBox::RETURN_VALUE Asura_GUIMenu_MessageBox::OnUpdate()
{
    return RETV_CONTINUE_UPDATING;
}

// match: 0x00F9F9F0
bool Asura_GUIMenu_MessageBox::OnPopulate()
{
    bool bResult = false;
    if (m_uDefaultTextHash != 0) {
        const wchar_t *wszText = Asura_HashedLocalisedText::GetString(m_uDefaultPageHash, m_uDefaultTextHash);
        if (wszText != NULL) {
            Asura_CommandConsole::PrintRaw(wszText);
            bResult = true;
        }
    }
    return bResult;
}

// match: 0x00F9FA90
bool Asura_GUIMenu_MessageBox::OnPopulateNumericLabel()
{
    return false;
}
// match: 0x00F9FAD0
bool Asura_GUIMenu_MessageBox::SetFlags(unsigned int uFlags)
{

    bool bResult = true;
    if ((uFlags & STYLE_ACTIVITY) && (uFlags & BUTTON_MASK) && (uFlags & BUTTON_MASK) != BUTTON_CANCEL) {

        ASURA_ASSERT(false, "Can't show buttons other than cancel with activity style");
        bResult = false;
    }
    if ((uFlags & BUTTON_MASK) & ((uFlags & BUTTON_MASK) - 1)) {


        ASURA_ASSERT(false, "Must only set one button flag");
        bResult = false;
    }
    if ((uFlags & STYLE_MASK) & ((uFlags & STYLE_MASK) - 1)) {


        ASURA_ASSERT(false, "Must only set one style flag");
        bResult = false;
    }
    if (bResult) {
        m_uFlags = uFlags;
    }
    return bResult;
}

// match: 0x00F9FCC0
bool Asura_GUIMenu_MessageBox::ShouldOpen()
{
    return false;
}

// match: 0x00F9FD00
bool Asura_GUIMenu_MessageBox::IsOpen()
{
    return Asura_GUIMenu_MessageBox_System::IsOnActiveList(this);
}

// match: 0x00F9FD60
bool Asura_GUIMenu_MessageBox::Open(bool bDeleteOnClose)
{
    bool bResult = true;
    if (Asura_GUIMenu_MessageBox_System::AddMessageBoxToActiveList(this)) {
        m_bDeleteOnClose = bDeleteOnClose;
        m_uTimeOpened = Asura_Timers::GetMSecsSinceStart();
        bResult = true;
        OnOpen();
    }
    return bResult;
}

// match: 0x00F9FE10
bool Asura_GUIMenu_MessageBox::Close()
{
    if (Asura_GUIMenu_MessageBox_System::RemoveMessageBoxFromActiveList(this)) {
        OnClose();
        if (m_bDeleteOnClose) {
            delete this;
        }
        return true;
    }
    return false;
}

// match: 0x00F9FF00
void Asura_GUIMenu_MessageBox::Update()
{
    if (!IsOpen() && ShouldOpen()) {
        Open(false);
    }
}

// match: 0x00F9FF90
void Asura_GUIMenu_MessageBox::UpdateAll()
{
    Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_GUIMenu_MessageBox *> > xIt = GetList().BeginIteration();
    for (; xIt.IsIterating(); xIt.Next()) {
        Asura_GUIMenu_MessageBox *pxMessageBox = xIt.GetData();
        pxMessageBox->Update();
    }
}






// match: 0x00FA0060
void Asura_GUIMenu_MessageBox_System::Initialise()
{

    ASURA_ASSERT(!g_bErrorCreatingMessageBoxes, "Failed to create some message boxes.  Its likely that the list has reached capacity");
    Asura_GUIMenu_MessageBox::GetList();
}

// match: 0x00FA0110
void Asura_GUIMenu_MessageBox_System::Shutdown()
{
    RemoveAllMessageBoxesFromActiveList();
    s_uLastOpenedMenuHash = 0;
}

// match: 0x00FA0170
void Asura_GUIMenu_MessageBox_System::AddConsoleCmdsAndVars()
{
    Asura_CommandConsole_Restrictions xHideFromDVS(4u);
    Asura_CommandConsole::AddCmd(L"GUIMenu.Messagebox.Open", ConsoleCmd_Open).SetArgumentClass(0x8EB15C54u);
    Asura_CommandConsole::AddCmd(L"GUIMenu.Messagebox.PopulateDialog", ConsoleCmd_PopulateDialog);
    Asura_CommandConsole::AddCmd(L"GUIMenu.Messagebox.PopulateNumericLabel", ConsoleCmd_PopulateNumericLabel);
    Asura_CommandConsole::AddCmd(L"GUIMenu.Messagebox.AcceptXButtonYes", ConsoleCmd_AcceptXButtonYes);
    Asura_CommandConsole::AddCmd(L"GUIMenu.Messagebox.AcceptXButtonNo", ConsoleCmd_AcceptXButtonNo);
    Asura_CommandConsole::AddCmd(L"GUIMenu.Messagebox.AcceptXButtonConfirm", ConsoleCmd_AcceptXButtonYes);
    Asura_CommandConsole::AddVar(L"GUIMenu.Messagebox.VisibleButtonYes", &s_bIsVisibleButton_Yes);
    Asura_CommandConsole::AddVar(L"GUIMenu.Messagebox.VisibleButtonNo", &s_bIsVisibleButton_No);
    Asura_CommandConsole::AddVar(L"GUIMenu.Messagebox.VisibleButtonConfirm", &s_bIsVisibleButton_Confirm);
    Asura_CommandConsole::AddVar(L"GUIMenu.Messagebox.VisibleNumericInput", &s_bIsVisibleNumericInput);
    Asura_CommandConsole::AddVar(L"GUIMenu.Messagebox.VisibleTextInput", &s_bIsVisibleTextInput);
    Asura_CommandConsole::AddVar(L"GUIMenu.Messagebox.VisibleActivity", &s_bIsVisibleActivity);
    Asura_CommandConsole::AddVar(L"GUIMenu.Messagebox.TextInput", s_awcTextInputBuffer, 32u);
    Asura_CommandConsole::AddVar(L"GUIMenu.Messagebox.NumericInput", &s_iNumeric, (-2147483647 - 1), 0x7FFFFFFF);
    Asura_CommandConsole::AddVar(L"GUIMenu.Messagebox.StatusTextButtonYes", &s_uStatusTextButton_Yes, 0u, 100u);
    Asura_CommandConsole::AddVar(L"GUIMenu.Messagebox.StatusTextButtonNo", &s_uStatusTextButton_No, 0u, 100u);
    Asura_CommandConsole::AddVar(L"GUIMenu.Messagebox.StatusTextButtonConfirm", &s_uStatusTextButton_Confirm, 0u, 100u);
}

// match: 0x00FA03F0
bool Asura_GUIMenu_MessageBox_System::IsMsgBoxMenuPageOpen()
{
    return Asura_GUIMenu_System::IsMenuPageOpenByID(s_uMessageBoxPageHash);
}














// match: 0x00FA0440
void Asura_GUIMenu_MessageBox_System::CloseMsgBoxMenuPage()
{
    bool bSucceeded = Asura_GUIMenu_System::CloseMenuPage(s_uMessageBoxPageHash, false);





    ASURA_ASSERTF(bSucceeded, "Failed to close menu page: 0x%08x", s_uMessageBoxPageHash);
}

// match: 0x00FA0520
void Asura_GUIMenu_MessageBox_System::CloseLastOpenedMenu()
{
    if (s_uLastOpenedMenuHash != 0) {
        Asura_GUIMenu_System::CloseMenuPage(s_uLastOpenedMenuHash, false);
        s_uLastOpenedMenuHash = 0;
    }
}
// match: 0x00FA0590
void Asura_GUIMenu_MessageBox_System::ReopenLastOpenedMenu()
{
    ASURA_ASSERT(false, "Not Supported");
}












// match: 0x00FA0630
void Asura_GUIMenu_MessageBox_System::OpenMsgBoxMenuPage()
{
    s_uLastOpenedMenuHash = Asura_GUIMenu_System::GetFocusedMenuHashID();
    bool bSucceeded = Asura_GUIMenu_System::OpenMenuPage(s_uMessageBoxPageHash, true, true);
    s_uActiveFlags = 0;
    s_bIsVisibleButton_Yes = false;
    s_bIsVisibleButton_No = false;
    s_bIsVisibleButton_Confirm = false;
    s_uStatusTextButton_Yes = 0;
    s_uStatusTextButton_No = 0;


















    ASURA_ASSERTF(bSucceeded, "Failed to open page: 0x%08x.", s_uMessageBoxPageHash);
}
// match: 0x00FA0760
void Asura_GUIMenu_MessageBox_System::MakeCorrectWidgetsVisible()
{

    if (s_xActiveMessageBoxes.Size() == 0) {
        return;
    }
    const Asura_GUIMenu_MessageBox *pxFirstMessageBox = s_xActiveMessageBoxes.Front()->Data();
    if (pxFirstMessageBox == NULL) {


        ASURA_ASSERT(false, "Asura_GUIMenu_MsgBoxes::MakeCorrectButtonsVisible ... MessageBoxList is corrupted. First entry doesn't have any data.");
        return;
    }
    const unsigned int uFlags = pxFirstMessageBox->GetFlags();
    const unsigned int uButtons = uFlags & Asura_GUIMenu_MessageBox::BUTTON_MASK;
    if (uFlags != s_uActiveFlags) {
        switch (uButtons) {
        case Asura_GUIMenu_MessageBox::BUTTON_NOBUTTONS: {
            s_bIsVisibleButton_Yes = false;
            s_bIsVisibleButton_No = false;
            s_bIsVisibleButton_Confirm = false;
            break; }
        case Asura_GUIMenu_MessageBox::BUTTON_OK: {
            s_bIsVisibleButton_Yes = false;
            s_bIsVisibleButton_No = false;
            s_bIsVisibleButton_Confirm = true;
            s_uStatusTextButton_Confirm = 0;
            break; }
        case Asura_GUIMenu_MessageBox::BUTTON_CONTINUE: {
            s_bIsVisibleButton_Yes = false;
            s_bIsVisibleButton_No = false;
            s_bIsVisibleButton_Confirm = true;
            s_uStatusTextButton_Confirm = 1;
            break; }
        case Asura_GUIMenu_MessageBox::BUTTON_ACCEPTCANCEL: {
            s_bIsVisibleButton_Yes = true;
            s_bIsVisibleButton_No = true;
            s_bIsVisibleButton_Confirm = false;
            s_uStatusTextButton_Yes = 1;
            s_uStatusTextButton_No = 1;
            break; }
        case Asura_GUIMenu_MessageBox::BUTTON_YESNO: {
            s_bIsVisibleButton_Yes = true;
            s_bIsVisibleButton_No = true;
            s_bIsVisibleButton_Confirm = false;
            s_uStatusTextButton_Yes = 0;
            s_uStatusTextButton_No = 0;
            break; }
        case Asura_GUIMenu_MessageBox::BUTTON_CANCEL: {
            s_bIsVisibleButton_Yes = false;
            s_bIsVisibleButton_No = true;
            s_bIsVisibleButton_Confirm = false;
            s_uStatusTextButton_Yes = 0;
            s_uStatusTextButton_No = 1;
            break; }
        default: {























            ASURA_ASSERT(false, "invalid value in switch inside Asura_GUIMenu_MsgBoxes::MakeCorrectButtonsVisible function");
            break; }
        }
        s_bIsVisibleTextInput = (pxFirstMessageBox->GetFlags() & Asura_GUIMenu_MessageBox::STYLE_TEXT_ENTRY) != 0;
        s_bIsVisibleNumericInput = (pxFirstMessageBox->GetFlags() & Asura_GUIMenu_MessageBox::STYLE_NUMERIC) != 0;
        s_bIsVisibleActivity = (pxFirstMessageBox->GetFlags() & Asura_GUIMenu_MessageBox::STYLE_ACTIVITY) != 0;
        SelectWidget();
    }
    s_uActiveFlags = pxFirstMessageBox->GetFlags();
}

// match: 0x00FA0B10
bool Asura_GUIMenu_MessageBox_System::IsOnActiveList(Asura_GUIMenu_MessageBox *pxMessageBox)
{
    return s_xActiveMessageBoxes.Find(pxMessageBox) != NULL;
}

// match: 0x00FA0B70
bool Asura_GUIMenu_MessageBox_System::AddMessageBoxToActiveList(Asura_GUIMenu_MessageBox *pxMessageBoxToAdd)
{
    if (IsOnActiveList(pxMessageBoxToAdd)) {
        if (!IsMsgBoxMenuPageOpen()) {
            OpenMsgBoxMenuPage();
        }
        return false;
    }

    s_xActiveMessageBoxes.Insert(pxMessageBoxToAdd, CompareEntityDataPriority);

    if (!IsMsgBoxMenuPageOpen()) {
        OpenMsgBoxMenuPage();
    }

    MakeCorrectWidgetsVisible();
    return true;
}

// match: 0x00FA0C20
bool Asura_GUIMenu_MessageBox_System::RemoveMessageBoxFromActiveList(Asura_GUIMenu_MessageBox *pxMessageBoxToRemove)
{
    if (IsOnActiveList(pxMessageBoxToRemove)) {
        s_xActiveMessageBoxes.Remove(pxMessageBoxToRemove);
        if (s_xActiveMessageBoxes.Size() == 0) {
            CloseMsgBoxMenuPage();
        } else {
            MakeCorrectWidgetsVisible();
        }
        return true;
    }
    return false;
}

// match: 0x00FA0CB0
void Asura_GUIMenu_MessageBox_System::RemoveAllMessageBoxesFromActiveList()
{
    PriorityListItem *pxItem = s_xActiveMessageBoxes.Front();
    while (pxItem != NULL) {
        PriorityListItem *pxCurrentElement = pxItem;
        pxItem = pxItem->Next();
        Asura_GUIMenu_MessageBox *pxMessageBox = pxCurrentElement->Data();
        s_xActiveMessageBoxes.Remove(pxMessageBox);
    }
}





















// match: 0x00FA0D80
int Asura_GUIMenu_MessageBox_System::CompareEntityDataPriority(Asura_GUIMenu_MessageBox *const &pxLED, Asura_GUIMenu_MessageBox *const &pxRED)
{
    ASURA_ASSERT(pxRED && pxLED, "Should never happen");
    return (pxRED && pxLED) ? (pxRED->GetPriority() - pxLED->GetPriority()) : 0;
}
// match: 0x00FA0EC0
void Asura_GUIMenu_MessageBox_System::SelectWidget()
{

    Asura_GUIMenu_Menu_Page *pxPage = Asura_GUIMenu_System::GetMenuPageByID(s_uMessageBoxPageHash);
    if (pxPage != NULL) {
        if (pxPage->SelectBestWidget()) {
            Asura_GUIMenu_Root *pxActive = pxPage->GetActiveWidget();






            ASURA_ASSERT(pxActive && pxActive->IsWidget(), "sanity check");
            if (pxActive != NULL && pxActive->IsWidget()) {
                Asura_GUIMenu_Widget_Base *pxActiveWidget = static_cast<Asura_GUIMenu_Widget_Base *>(pxActive);
                pxActiveWidget->SetAsFocusedObject(true);
            }
        }
    }
}



// match: 0x00FA1080
bool Asura_GUIMenu_MessageBox_System::ConsoleCmd_Open(const char *szArg, bool bInterrogate, bool bHelp)
{
    if (bHelp || bInterrogate) {
        return true;
    } else {
        Asura_GUIMenu_MessageBox *pxBoxToOpen = NULL;
        const unsigned int szHashToFind = Asura_GetHashID(szArg);
        if (szHashToFind != 0) {
            Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_GUIMenu_MessageBox *> > xIterator = Asura_GUIMenu_MessageBox::GetList().BeginIteration();
            while (!xIterator.IsDone()) {
                Asura_GUIMenu_MessageBox *pxCurrent = xIterator.GetData();
                if (pxCurrent->GetNameHash() == szHashToFind) {
                    pxBoxToOpen = pxCurrent;
                    break;
                }
                xIterator.Next();
            }
        }








        ASURA_ASSERTF(pxBoxToOpen, "Couldn't find messagebox named %s to open", szArg);
        if (pxBoxToOpen != NULL) {

            ASURA_ASSERTF(!pxBoxToOpen->IsOpen(), "messagebox named %s is already open", szArg);
            if (!pxBoxToOpen->IsOpen()) {
                pxBoxToOpen->Open(false);
            }
        }
    }
    return true;
}

// match: 0x00FA1310
bool Asura_GUIMenu_MessageBox_System::ConsoleCmd_PopulateDialog(unsigned int uElementIndex, bool bInterrogate, bool bHelp)
{
    if (bHelp || bInterrogate || s_xActiveMessageBoxes.Size() == 0) {
        return true;
    } else {
        Asura_GUIMenu_MessageBox *pxMessageBox = s_xActiveMessageBoxes.Front()->Data();
        if (uElementIndex == 0 && pxMessageBox != NULL) {
            return pxMessageBox->OnPopulate();
        }
    }
    return false;
}

// match: 0x00FA13D0
bool Asura_GUIMenu_MessageBox_System::ConsoleCmd_PopulateNumericLabel(unsigned int uElementIndex, bool bInterrogate, bool bHelp)
{
    if (bHelp || bInterrogate || s_xActiveMessageBoxes.Size() == 0) {
        return true;
    } else {
        Asura_GUIMenu_MessageBox *pxMessageBox = s_xActiveMessageBoxes.Front()->Data();
        if (uElementIndex == 0 && pxMessageBox != NULL) {
            return pxMessageBox->OnPopulateNumericLabel();
        }
    }
    return false;
}












// match: 0x00FA1490
void Asura_GUIMenu_MessageBox_System::Update()
{
    if (s_bHideAllBoxesTemporarily) {
        return;
    }
    if (s_uMessageBoxPageHash == 0) {
        return;
    }
    Asura_GUIMenu_MessageBox::UpdateAll();
    if (s_xActiveMessageBoxes.Size() == 0) {
        if (IsMsgBoxMenuPageOpen() && !Asura_GUIMenu_System::IsMenuPageClosingByID(s_uMessageBoxPageHash)) {
            CloseMsgBoxMenuPage();
        }
        return;
    }
    if (!IsMsgBoxMenuPageOpen()) {
        OpenMsgBoxMenuPage();
        if (!IsMsgBoxMenuPageOpen()) {
            return;
        }
        SelectWidget();
    }
    if (Asura_GUIMenu_System::GetFocusedMenuHashID() != s_uMessageBoxPageHash) {
        s_uLastOpenedMenuHash = Asura_GUIMenu_System::GetFocusedMenuHashID();
        if (Asura_GUIMenu_System::SetFocusedMenuByID(s_uMessageBoxPageHash)) { } // RULE-EXCEPTION: R17, the original empty if (compiled-out body): the call is emitted alone and the later ucIgnore scopes need it
    }

    PriorityListItem *pxItem = s_xActiveMessageBoxes.Front();
    while (pxItem != NULL) {
        PriorityListItem *pxCurrentElement = pxItem;
        pxItem = pxItem->Next();
        Asura_GUIMenu_MessageBox *pxMessageBox = pxCurrentElement->Data();
        if (pxMessageBox != NULL) {
            unsigned int uReturnValue = pxMessageBox->OnUpdate();
            switch (uReturnValue) {
            case Asura_GUIMenu_MessageBox::RETV_CONTINUE_UPDATING:
                break;
            case Asura_GUIMenu_MessageBox::RETV_JUST_CLOSE_MSGBOX:







































                ASURA_ASSERT(!pxMessageBox->ShouldOpen(), "ShouldOpen returning true while OnUpdate returns CLOSE - logic of derived (project) messagebox must be faulty cause this");
                if (!pxMessageBox->ShouldOpen()) {
                    pxMessageBox->Close();
                }
                break;
            case Asura_GUIMenu_MessageBox::RETV_CLOSE_MSGBOX_CLOSE_PREVIOUS_MENU:
                pxMessageBox->Close();
                CloseLastOpenedMenu();
                break;
            case Asura_GUIMenu_MessageBox::RETV_CLOSE_MSGBOX_REOPEN_PREVIOUS_MENU:
                pxMessageBox->Close();
                ReopenLastOpenedMenu();
                break;
            case Asura_GUIMenu_MessageBox::RETV_CLOSE_MSGBOX_AND_WIPE_ALL_OTHER_MSGBOXES:
                pxMessageBox->Close();
                CloseMsgBoxMenuPage();
                return;
            }
        }
    }

    MakeCorrectWidgetsVisible();
}



// match: 0x00FA1760
bool Asura_GUIMenu_MessageBox_System::ConsoleCmd_AcceptXButtonYes(bool bHelp)
{
    if (bHelp) {
        return true;
    }
    if (s_xActiveMessageBoxes.Size() == 0) {
        if (IsMsgBoxMenuPageOpen()) {
            CloseMsgBoxMenuPage();
            ReopenLastOpenedMenu();
        }
    } else {
        unsigned int uReturnValue = Asura_GUIMenu_MessageBox::RETV_CLOSE_MSGBOX_REOPEN_PREVIOUS_MENU;
        Asura_GUIMenu_MessageBox *pxFirstMessageBox = s_xActiveMessageBoxes.Front()->Data();




        ASURA_ASSERT(pxFirstMessageBox, "");
        if (pxFirstMessageBox != NULL) {
            uReturnValue = pxFirstMessageBox->OnClickOK();
            switch (uReturnValue) {
            case Asura_GUIMenu_MessageBox::RETV_CONTINUE_UPDATING:
                break;
            case Asura_GUIMenu_MessageBox::RETV_JUST_CLOSE_MSGBOX:
                if (!pxFirstMessageBox->ShouldOpen()) {
                    pxFirstMessageBox->Close();
                }
                break;
            case Asura_GUIMenu_MessageBox::RETV_CLOSE_MSGBOX_CLOSE_PREVIOUS_MENU:
                pxFirstMessageBox->Close();
                CloseLastOpenedMenu();
                break;
            case Asura_GUIMenu_MessageBox::RETV_CLOSE_MSGBOX_REOPEN_PREVIOUS_MENU:
                pxFirstMessageBox->Close();
                ReopenLastOpenedMenu();
                break;
            case Asura_GUIMenu_MessageBox::RETV_CLOSE_MSGBOX_AND_WIPE_ALL_OTHER_MSGBOXES:
                pxFirstMessageBox->Close();
                CloseMsgBoxMenuPage();
                break;
            }
        }
    }
    return true;
}


















// match: 0x00FA1950
bool Asura_GUIMenu_MessageBox_System::ConsoleCmd_AcceptXButtonNo(bool bHelp)
{
    if (bHelp) {
        return true;
    }
    if (s_xActiveMessageBoxes.Size() == 0) {
        if (IsMsgBoxMenuPageOpen()) {
            CloseMsgBoxMenuPage();
            ReopenLastOpenedMenu();
        }
    } else {
        unsigned int uReturnValue = Asura_GUIMenu_MessageBox::RETV_CLOSE_MSGBOX_REOPEN_PREVIOUS_MENU;
        Asura_GUIMenu_MessageBox *pxFirstMessageBox = s_xActiveMessageBoxes.Front()->Data();




        ASURA_ASSERT(pxFirstMessageBox, "");
        if (pxFirstMessageBox != NULL) {
            uReturnValue = pxFirstMessageBox->OnClickCancel();
            switch (uReturnValue) {
            case Asura_GUIMenu_MessageBox::RETV_CONTINUE_UPDATING:
                break;
            case Asura_GUIMenu_MessageBox::RETV_JUST_CLOSE_MSGBOX:
                if (!pxFirstMessageBox->ShouldOpen()) {
                    pxFirstMessageBox->Close();
                }
                break;
            case Asura_GUIMenu_MessageBox::RETV_CLOSE_MSGBOX_CLOSE_PREVIOUS_MENU:
                pxFirstMessageBox->Close();
                CloseLastOpenedMenu();
                break;
            case Asura_GUIMenu_MessageBox::RETV_CLOSE_MSGBOX_REOPEN_PREVIOUS_MENU:
                pxFirstMessageBox->Close();
                ReopenLastOpenedMenu();
                break;
            case Asura_GUIMenu_MessageBox::RETV_CLOSE_MSGBOX_AND_WIPE_ALL_OTHER_MSGBOXES:
                pxFirstMessageBox->Close();
                CloseMsgBoxMenuPage();
                break;
            }
        }
    }
    return true;
}



















// match: 0x00FA1B40
void Asura_GUIMenu_MessageBox_System::FreezeGameAndWaitForResponse()
{
    ASURA_ASSERT(false, "Not Implemented");
}

// match: 0x00FA1BE0
void Asura_GUIMenu_MessageBox_System::CloseAllMessageBoxes()
{
    if (IsAnyMsgBoxOpen()) {
        RemoveAllMessageBoxesFromActiveList();
        CloseMsgBoxMenuPage();
    }
}

// match: 0x00FA1CD0
void Asura_GUIMenu_MessageBox_System::HideAllMessageBoxesTemporarily(bool bHide)
{
    if (bHide) {
        if (IsMsgBoxMenuPageOpen()) {
            CloseMsgBoxMenuPage();
        }
    } else if (IsAnyMsgBoxOpen() && !IsMsgBoxMenuPageOpen()) {
        OpenMsgBoxMenuPage();
        MakeCorrectWidgetsVisible();
    }
    s_bHideAllBoxesTemporarily = bHide;
}

// match: 0x00FA1D70
void Asura_GUIMenu_MessageBox_System::SetTextInputBuffer(const wchar_t *wszText)
{
    Asura_PrintfToBfr(s_awcTextInputBuffer, L"%s", 32u, true, wszText);
}
