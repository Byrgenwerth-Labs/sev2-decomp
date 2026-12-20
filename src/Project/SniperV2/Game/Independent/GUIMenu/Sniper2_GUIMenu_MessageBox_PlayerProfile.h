#pragma once

#include "GUIMenu/Asura_GUIMenu_MessageBoxes.h"

// pdbx: 0x23705, 32 bytes, vtable 0x01A102B0
class Sniper2_GUIMenu_MessageBox_PlayerProfile : public Asura_GUIMenu_MessageBox {
public:
    Sniper2_GUIMenu_MessageBox_PlayerProfile();












    // match: 0x017BE9E0
    // stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
    virtual ~Sniper2_GUIMenu_MessageBox_PlayerProfile() {}
    void Open();
    static Sniper2_GUIMenu_MessageBox_PlayerProfile &GetInstance();
protected:
    virtual Asura_GUIMenu_MessageBox::RETURN_VALUE OnUpdate();
    virtual Asura_GUIMenu_MessageBox::RETURN_VALUE OnClickOK();
    virtual Asura_GUIMenu_MessageBox::RETURN_VALUE OnClickCancel();
    virtual bool OnPopulate();
    virtual void OnOpen();
    virtual bool ShouldOpen();
    static Sniper2_GUIMenu_MessageBox_PlayerProfile s_xPlayerProfileMsgBox;
};
