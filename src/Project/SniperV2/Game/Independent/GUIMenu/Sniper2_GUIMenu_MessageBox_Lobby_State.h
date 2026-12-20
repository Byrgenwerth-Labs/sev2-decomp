#pragma once

#include "GUIMenu/Asura_GUIMenu_MessageBoxes.h"
#include "Network/Online/Asura_Lobby.h"













// vtable: 0x01A0FDF4
// pdbx: 0x24926, 44 bytes, vtable 0x01A0FDF4
class Sniper2_GUIMenu_MessageBox_Lobby_State : public Asura_GUIMenu_MessageBox {
public:
    Sniper2_GUIMenu_MessageBox_Lobby_State();
    // match: 0x017BCF50
    virtual ~Sniper2_GUIMenu_MessageBox_Lobby_State() {}
    // match: 0x016578A0
    static Sniper2_GUIMenu_MessageBox_Lobby_State &GetInstance() { return s_xLobbyMsgBox; }

    void GetNDRText(const wchar_t *&wszText, int iError);
    bool IsStableState(int iState);
    bool IsLeavingLobby();

    virtual void OnOpen();
    virtual bool OnPopulate();
    virtual Asura_GUIMenu_MessageBox::RETURN_VALUE OnUpdate();
    virtual Asura_GUIMenu_MessageBox::RETURN_VALUE OnClickOK();
    virtual bool ShouldOpen();

private:
    /* 0x0020 */ ASURA_LOBBY_STATE m_eInitialLobbyState;
    /* 0x0024 */ int m_iInitialErrorCode;
    /* 0x0028 */ unsigned int m_uTimeOpened;

    static Sniper2_GUIMenu_MessageBox_Lobby_State s_xLobbyMsgBox;
};
