#pragma once

#include "GUIMenu/Asura_GUIMenu_MessageBoxes.h"

// pdbx: 0x24923, 32 bytes, vtable 0x01A0FCDC
class Sniper2_GUIMenu_MessageBox_Leaderboards : public Asura_GUIMenu_MessageBox {
public:
    Sniper2_GUIMenu_MessageBox_Leaderboards();
    virtual ~Sniper2_GUIMenu_MessageBox_Leaderboards();
protected:
    virtual Asura_GUIMenu_MessageBox::RETURN_VALUE OnUpdate();
    virtual Asura_GUIMenu_MessageBox::RETURN_VALUE OnClickOK();
    virtual bool OnPopulate();
    virtual void OnOpen();
    virtual bool ShouldOpen();
};
