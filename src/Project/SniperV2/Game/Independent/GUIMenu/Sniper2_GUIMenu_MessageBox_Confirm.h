#pragma once

#include "GUIMenu/Asura_GUIMenu_MessageBoxes.h"

// vtable: 0x01A0F954
class Sniper2_GUIMenu_MessageBox_Confirm : public Asura_GUIMenu_MessageBox {
public:
    Sniper2_GUIMenu_MessageBox_Confirm();











    // match: 0x017BB4E0
    // stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
    virtual ~Sniper2_GUIMenu_MessageBox_Confirm() {}
    void OpenConfirmGoingForward(unsigned int uNextMenuHashID, Asura_GUIMenu_MessageBox::FLAGS eFlags);
    void OpenConfirmGoingBack(Asura_GUIMenu_MessageBox::FLAGS eFlags);
    void OpenConfirmExecute(void (__cdecl *pfnExecute)(), void (__cdecl *pfnCancel)(), Asura_GUIMenu_MessageBox::FLAGS eFlags, bool bGoBack);
    // match: 0x014E6DC0
    void SetConfirmationText(unsigned int uConfirmationText) { m_uConfirmationText = uConfirmationText; }
    // match: 0x014E6E10
    static Sniper2_GUIMenu_MessageBox_Confirm &GetInstance() { return s_xConfirmPromptMsgBox; }
protected:
    virtual Asura_GUIMenu_MessageBox::RETURN_VALUE OnUpdate();
    virtual Asura_GUIMenu_MessageBox::RETURN_VALUE OnClickOK();
    virtual Asura_GUIMenu_MessageBox::RETURN_VALUE OnClickCancel();
    virtual bool OnPopulate();
    virtual void OnOpen();
    virtual bool ShouldOpen();
    void Reset();
    /* 0x0020 */ unsigned int m_uNextMenuHashID;
    /* 0x0024 */ unsigned int m_uConfirmationText;
    /* 0x0028 */ bool m_bGoBack;
    /* 0x002C */ void (__cdecl *m_pfnExecute)();
    /* 0x0030 */ void (__cdecl *m_pfnCancel)();
    static Sniper2_GUIMenu_MessageBox_Confirm s_xConfirmPromptMsgBox;
};
