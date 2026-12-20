#pragma once

#include "GUIMenu/Asura_GUIMenu_MessageBoxes.h"

template <typename T> class Asura_Callback_Base;

// guess: Sniper2_GUIMenu_MessageBox_Generic: out-of-line functions in Sniper2_GUIMenu_MessageBox_Generic.cpp (7)
// pdbx: 0x2493B, 44 bytes, vtable 0x01A0FCB0
class Sniper2_GUIMenu_MessageBox_Generic : public Asura_GUIMenu_MessageBox {
public:
    typedef Asura_GUIMenu_MessageBox PARENT;
    static void OpenMsgBox(const unsigned int uTextID, const unsigned int uPageID, Asura_GUIMenu_MessageBox::PRIORITY ePriority, Asura_Callback_Base<void> *pxOnOKCallback, Asura_Callback_Base<void> *pxOnCancelCallback, Asura_GUIMenu_MessageBox::FLAGS eFlags, Asura_Callback_Base<void> *pxOnPopulateCallback);
    static bool IsMessageBoxOpen();
protected:
    static unsigned int s_iMessageBoxCount;
    static unsigned int s_iCloseFrame;
    Sniper2_GUIMenu_MessageBox_Generic(const unsigned int uTextID, const unsigned int uPageID, Asura_GUIMenu_MessageBox::PRIORITY ePriority, Asura_Callback_Base<void> *pxOnOKCallback, Asura_Callback_Base<void> *pxOnCancelCallback, Asura_GUIMenu_MessageBox::FLAGS eFlags, Asura_Callback_Base<void> *pxOnPopulateCallback);
    virtual ~Sniper2_GUIMenu_MessageBox_Generic();
    virtual Asura_GUIMenu_MessageBox::RETURN_VALUE OnClickOK();
    virtual Asura_GUIMenu_MessageBox::RETURN_VALUE OnClickCancel();
    virtual bool OnPopulate();
    /* 0x0020 */ Asura_Callback_Base<void> *m_pxOnOKCallback;
    /* 0x0024 */ Asura_Callback_Base<void> *m_pxOnCancelCallback;
    /* 0x0028 */ Asura_Callback_Base<void> *m_pxOnPopulateCallback;
};
