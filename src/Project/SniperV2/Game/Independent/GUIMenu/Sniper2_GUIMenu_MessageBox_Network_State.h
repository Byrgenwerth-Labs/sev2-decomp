#pragma once

#include "GUIMenu/Asura_GUIMenu_MessageBoxes.h"

// pdbx: 0x24919, 32 bytes, vtable 0x01A10244
class Sniper2_GUIMenu_MessageBox_Network_State : public Asura_GUIMenu_MessageBox {
public:
    Sniper2_GUIMenu_MessageBox_Network_State();












    // match: 0x017BE600
    virtual ~Sniper2_GUIMenu_MessageBox_Network_State() {}
    static Sniper2_GUIMenu_MessageBox_Network_State &GetInstance();
    const wchar_t *GetNDRText(unsigned int uStatus);
    virtual bool OnPopulate();
    virtual Asura_GUIMenu_MessageBox::RETURN_VALUE OnUpdate();
    virtual Asura_GUIMenu_MessageBox::RETURN_VALUE OnClickOK();
    virtual bool ShouldOpen();
private:
    static Sniper2_GUIMenu_MessageBox_Network_State s_xNetworkMsgBox;
};
