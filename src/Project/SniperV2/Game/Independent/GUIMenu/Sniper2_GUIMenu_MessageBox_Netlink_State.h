#pragma once

#include "GUIMenu/Asura_GUIMenu_MessageBoxes.h"

// pdbx: 0x2491C, 40 bytes, vtable 0x01A0FFC4
class Sniper2_GUIMenu_MessageBox_Netlink_State : public Asura_GUIMenu_MessageBox {
public:
    Sniper2_GUIMenu_MessageBox_Netlink_State();












    // match: 0x017BDB10
    // stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
    virtual ~Sniper2_GUIMenu_MessageBox_Netlink_State() {}
    static Sniper2_GUIMenu_MessageBox_Netlink_State &GetInstance();
    const wchar_t *GetNetlinkText(unsigned int uStatus);
    virtual bool OnPopulate();
    virtual Asura_GUIMenu_MessageBox::RETURN_VALUE OnUpdate();
    virtual Asura_GUIMenu_MessageBox::RETURN_VALUE OnClickOK();
    virtual void OnOpen();
    virtual bool ShouldOpen();
private:
    /* 0x0020 */ unsigned int m_uInitialNetlinkStatus;
    /* 0x0024 */ unsigned int m_uInitialNetlinkLevel;
    static Sniper2_GUIMenu_MessageBox_Netlink_State s_xNetlinkMsgBox;
};

// pdbx: 0x2491F, 32 bytes, vtable 0x01A1020C
class Sniper2_GUIMenu_MessageBox_Netlink_Prompt : public Asura_GUIMenu_MessageBox {
public:






    // match: 0x017BE3E0
    // stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
    Sniper2_GUIMenu_MessageBox_Netlink_Prompt() : Asura_GUIMenu_MessageBox(8u, Asura_GUIMenu_MessageBox::PRIORITY_MEDIUM, 0u, NULL) {}
    // match: 0x017BE4C0
    // stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
    virtual ~Sniper2_GUIMenu_MessageBox_Netlink_Prompt() {}
    static Sniper2_GUIMenu_MessageBox_Netlink_Prompt &GetInstance();
    virtual bool OnPopulate();
    virtual Asura_GUIMenu_MessageBox::RETURN_VALUE OnUpdate();
    virtual Asura_GUIMenu_MessageBox::RETURN_VALUE OnClickOK();
    virtual Asura_GUIMenu_MessageBox::RETURN_VALUE OnClickCancel();
    virtual void OnOpen();
    virtual bool ShouldOpen();
    static Sniper2_GUIMenu_MessageBox_Netlink_Prompt s_xNetlinkMsgBox;
};
