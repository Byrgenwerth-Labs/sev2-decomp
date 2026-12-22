#pragma once

#include "Core/Sniper2_Game_Core.h"
#include "GUIMenu/Asura_GUIMenu_MessageBoxes.h"

// guess: Sniper2_GUIMenu_MessageBox_Restart_Status: read by 5 modules; narrowest common header (5 readers)
// pdbx: 0xEAEF, 4 bytes
enum Sniper2_GUIMenu_MessageBox_Restart_Status {
    SNIPER2_RESTART_STATUS_RESPONSE = 0,
    SNIPER2_RESTART_STATUS_WAITINGFORPLAYER = 1,
};

// vtable: 0x01A103E4
class Sniper2_GUIMenu_MessageBox_Restart : public Asura_GUIMenu_MessageBox {
public:
    Sniper2_GUIMenu_MessageBox_Restart();
    // match: 0x017BF330
    virtual ~Sniper2_GUIMenu_MessageBox_Restart() {}

    bool Open(Sniper2_GUIMenu_MessageBox_Restart_Status eStatus, Sniper2_GameState_Action eAction);










    // match: 0x014F8650
    static Sniper2_GUIMenu_MessageBox_Restart &GetInstance() { return s_xRestartPromptMsgBox; }
protected:
    virtual Asura_GUIMenu_MessageBox::RETURN_VALUE OnUpdate();
    virtual Asura_GUIMenu_MessageBox::RETURN_VALUE OnClickOK();
    virtual Asura_GUIMenu_MessageBox::RETURN_VALUE OnClickCancel();
    virtual bool OnPopulate();
    virtual void OnOpen();
    virtual bool ShouldOpen();
    /* 0x0020 */ Sniper2_GUIMenu_MessageBox_Restart_Status m_eStatus;
    /* 0x0024 */ Sniper2_GameState_Action m_eAction;
    static Sniper2_GUIMenu_MessageBox_Restart s_xRestartPromptMsgBox;
    /* 0x0028 */ float m_fStartUpDelay;
    /* 0x002C */ float m_fLastServerTime;
public:
    typedef Asura_GUIMenu_MessageBox PARENT;
};
