#pragma once

#include "GUIMenu/Asura_GUIMenu_MessageBoxes.h"
// vtable: 0x01A10390
class Sniper2_GUIMenu_MessageBox_Quickmatch : public Asura_GUIMenu_MessageBox {
public:
    Sniper2_GUIMenu_MessageBox_Quickmatch();





    // match: 0x017BEE70
    virtual ~Sniper2_GUIMenu_MessageBox_Quickmatch() {}
    // match: 0x016684E0
    static Sniper2_GUIMenu_MessageBox_Quickmatch &GetInstance() { return s_xQuickmatchMsgBox; }
protected:
    virtual Asura_GUIMenu_MessageBox::RETURN_VALUE OnUpdate();
    virtual Asura_GUIMenu_MessageBox::RETURN_VALUE OnClickCancel();
    virtual bool OnPopulate();
    virtual void OnOpen();
    virtual void OnClose();
    virtual bool ShouldOpen();
    static Sniper2_GUIMenu_MessageBox_Quickmatch s_xQuickmatchMsgBox;
public:
};

// guess: Sniper2_Lobby_SearchSpace_Union: read by 1 modules; narrowest common header (4 readers)
// pdbx: 0x1450D, 4 bytes
union Sniper2_Lobby_SearchSpace_Union {
    /* 0x0000 */ int m_iSearchSpace;
    struct {
        /* 0x0000:0 */ unsigned int m_usGameVer : 16;
        /* 0x0000:16 */ unsigned int m_bRanked : 1;
        /* 0x0000:17 */ unsigned int m_bQuickmatch : 1;
        /* 0x0000:18 */ unsigned int m_xUnused : 14;
    };
};
