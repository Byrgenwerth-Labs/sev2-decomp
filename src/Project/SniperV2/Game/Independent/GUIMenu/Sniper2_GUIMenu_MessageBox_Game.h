#pragma once

#include "GUIMenu/Asura_GUIMenu_MessageBoxes.h"

// pdbx: 0x2493F, 36 bytes, vtable 0x01A0FA50
class Sniper2_GUIMenu_MessageBox_Game : public Asura_GUIMenu_MessageBox {
public:
    Sniper2_GUIMenu_MessageBox_Game();












    // match: 0x017BBC00
    virtual ~Sniper2_GUIMenu_MessageBox_Game() {}
    static Sniper2_GUIMenu_MessageBox_Game &GetInstance();
protected:
    virtual Asura_GUIMenu_MessageBox::RETURN_VALUE OnUpdate();
    virtual bool OnPopulate();
    virtual bool ShouldOpen();
    virtual void OnOpen();
    virtual Asura_GUIMenu_MessageBox::RETURN_VALUE OnClickOK();
private:
    bool IsEmptyGame();
    bool IsSyncing();
    bool IsEmptyLobby();
    /* 0x0020 */ float m_fMessageTimer;
    static Sniper2_GUIMenu_MessageBox_Game s_xGameMsgBox;
public:
    typedef Asura_GUIMenu_MessageBox PARENT;
};
