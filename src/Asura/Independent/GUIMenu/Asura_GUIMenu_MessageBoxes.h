#pragma once

#include "Collections/Asura_Collection_Vector.h"
#include "Collections/Deprecated/Asura_LinkList.h"
#include "Core/Asura_ClassFactory.h"
#include "Core/Asura_Timers.h"

// vtable: 0x0196B448
// pdbx: 0x236CB, 32 bytes, vtable 0x0196B448
class Asura_GUIMenu_MessageBox {
    friend class Asura_GUIMenu_MessageBox_System;
public:
    enum FLAGS {
        BUTTON_NOBUTTONS = 0,
        BUTTON_OK = 1,
        BUTTON_CONTINUE = 2,
        BUTTON_ACCEPTCANCEL = 4,
        BUTTON_YESNO = 8,
        BUTTON_CANCEL = 16,
        BUTTON_MASK = 31,
        STYLE_TEXT_ENTRY = 32,
        STYLE_ACTIVITY = 64,
        STYLE_NUMERIC = 128,
        STYLE_MASK = 224,
    };
    enum PRIORITY {
        PRIORITY_VERY_LOW = 0,
        PRIORITY_LOW = 1,
        PRIORITY_MEDIUM = 2,
        PRIORITY_HIGH = 3,
        PRIORITY_VERY_HIGH = 4,
        PRIORITY_CRITICAL = 5,
    };
    enum RETURN_VALUE {
        RETV_CONTINUE_UPDATING = 0,
        RETV_JUST_CLOSE_MSGBOX = 1,
        RETV_CLOSE_MSGBOX_CLOSE_PREVIOUS_MENU = 2,
        RETV_CLOSE_MSGBOX_REOPEN_PREVIOUS_MENU = 3,
        RETV_CLOSE_MSGBOX_AND_WIPE_ALL_OTHER_MSGBOXES = 4,
    };
    Asura_GUIMenu_MessageBox(unsigned int uFlags, Asura_GUIMenu_MessageBox::PRIORITY ePriority, unsigned int uDefaultTextHash, const char *szName);
    virtual ~Asura_GUIMenu_MessageBox(); // vtable +0x00
    void Update();
    bool Close();
    bool Open(bool bDeleteOnClose);
    bool IsOpen();
    bool SetFlags(unsigned int uFlags);
    void SetDefaultText(unsigned int);
    // match: 0x017BC680
    void SetDefaultTextPage(unsigned int uDefaultPageHash) { m_uDefaultPageHash = uDefaultPageHash; }
    unsigned int GetDefaultText() const;
    unsigned int GetDefaultTextPage() const;
    // match: 0x017BDE60
    unsigned int GetTimeOpened() const { return m_uTimeOpened; }
    // match: 0x00FA0AD0
    unsigned int GetFlags() const { return m_uFlags; }
    // match: 0x00FA0E80
    unsigned int GetPriority() const { return m_uPriority; }
    // match: 0x00FA12D0
    unsigned int GetNameHash() const { return m_uNameHash; }
    static const int s_iMAX_MESSAGEBOXES;
protected:
    virtual Asura_GUIMenu_MessageBox::RETURN_VALUE OnClickOK(); // vtable +0x04
    virtual Asura_GUIMenu_MessageBox::RETURN_VALUE OnClickCancel(); // vtable +0x08
    virtual Asura_GUIMenu_MessageBox::RETURN_VALUE OnUpdate(); // vtable +0x0C
    virtual bool OnPopulate(); // vtable +0x10
    virtual bool OnPopulateNumericLabel(); // vtable +0x14
    // match: 0x00F9F660
    virtual void OnOpen() {} // vtable +0x18
    // match: 0x00F9F6A0
    virtual void OnClose() {} // vtable +0x1C
    virtual bool ShouldOpen(); // vtable +0x20
private:
    static void UpdateAll();
    /* 0x0004 */ unsigned int m_uFlags;
    /* 0x0008 */ unsigned int m_uPriority;
    /* 0x000C */ unsigned int m_uTimeOpened;
    /* 0x0010 */ unsigned int m_uDefaultTextHash;
    /* 0x0014 */ unsigned int m_uDefaultPageHash;
    /* 0x0018 */ bool m_bDeleteOnClose;
    /* 0x001C */ unsigned int m_uNameHash;
    // match: 0x00F9F6E0
    static Asura_Collection_Vector<Asura_GUIMenu_MessageBox *> &GetList() {
        static Asura_Collection_Vector<Asura_GUIMenu_MessageBox *> ls_xList(20, NULL);
        return ls_xList;
    }
};

// pdbx: 0x236CE, 1 bytes
class Asura_GUIMenu_MessageBox_System {
    friend class Asura_GUIMenu_MessageBox;
public:
    static const unsigned int uARG_CLASS_MESSAGEBOX;
    struct GUIHashes;
    static void Initialise();
    static void Shutdown();
    static void Update();
    static void AddConsoleCmdsAndVars();
    // match: 0x00FA1C40
    static bool IsAnyMsgBoxOpen() { return s_xActiveMessageBoxes.Size() > 0 || IsMsgBoxMenuPageOpen(); }
    // match: 0x01656490
    static unsigned int GetMessageBoxPageHashID() { return s_uMessageBoxPageHash; }
    // match: 0x016564D0
    static unsigned int GetLastOpenedMenuHashID() { return s_uLastOpenedMenuHash; }
    static void FreezeGameAndWaitForResponse();
    static void CloseAllMessageBoxes();
    static void HideAllMessageBoxesTemporarily(bool bHide);
    static void SetTextInputBuffer(const wchar_t *wszText);
    static const wchar_t *GetTextInputBuffer();
    static int &GetNumericInput();
    static void SetNumericLabelText(unsigned int);
    static void SetMenuPageHash(const unsigned int);
    typedef Asura_LinkList<Asura_GUIMenu_MessageBox *> PriorityList;
    typedef Asura_ListElt<Asura_GUIMenu_MessageBox *> PriorityListItem;
private:
    static void OpenMsgBoxMenuPage();
    static void CloseMsgBoxMenuPage();
    static bool IsMsgBoxMenuPageOpen();
    static void SelectWidget();
    static void MakeCorrectWidgetsVisible();
    static bool ConsoleCmd_Open(const char *szArg, bool bInterrogate, bool bHelp);
    static bool ConsoleCmd_PopulateDialog(unsigned int uElementIndex, bool bInterrogate, bool bHelp);
    static bool ConsoleCmd_PopulateNumericLabel(unsigned int uElementIndex, bool bInterrogate, bool bHelp);
    static bool ConsoleCmd_AcceptXButtonYes(bool bHelp);
    static bool ConsoleCmd_AcceptXButtonNo(bool bHelp);
    static bool IsOnActiveList(Asura_GUIMenu_MessageBox *pxMessageBox);
    static bool AddMessageBoxToActiveList(Asura_GUIMenu_MessageBox *pxMessageBoxToAdd);
    static bool RemoveMessageBoxFromActiveList(Asura_GUIMenu_MessageBox *pxMessageBoxToRemove);
    static void RemoveAllMessageBoxesFromActiveList();
    static int CompareEntityDataPriority(Asura_GUIMenu_MessageBox *const &pxLED, Asura_GUIMenu_MessageBox *const &pxRED);
    static void CloseLastOpenedMenu();
    static void ReopenLastOpenedMenu();
    static const unsigned int s_uMenuStateFadeIn;
    static const unsigned int s_uMenuStateFadeOut;
    static const unsigned int s_uMenuStateActive;
    static unsigned int s_uActiveFlags;
    static bool s_bIsVisibleButton_Yes;
    static bool s_bIsVisibleButton_No;
    static bool s_bIsVisibleButton_Confirm;
    static bool s_bIsVisibleTextInput;
    static bool s_bIsVisibleNumericInput;
    static bool s_bIsVisibleActivity;
    static unsigned int s_uStatusTextButton_Yes;
    static unsigned int s_uStatusTextButton_No;
    static unsigned int s_uStatusTextButton_Confirm;
    static bool s_bHideAllBoxesTemporarily;
    static unsigned int s_uLastOpenedMenuHash;
    static unsigned int s_uMessageBoxPageHash;
    static wchar_t s_awcTextInputBuffer[32];
    static int s_iNumeric;
    static Asura_LinkList<Asura_GUIMenu_MessageBox *> s_xActiveMessageBoxes;
};
