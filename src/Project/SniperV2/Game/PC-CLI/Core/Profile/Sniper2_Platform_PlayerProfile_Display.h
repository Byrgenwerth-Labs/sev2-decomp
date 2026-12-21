#pragma once

#include "Core/Profile/Sniper2_PlayerProfile_Display.h"
// vtable: 0x019DA6DC
class Sniper2_Platform_DisplaySettings : public Sniper2_DisplaySettings {
public:
    typedef Sniper2_DisplaySettings PARENT;

    // match: 0x015087B0
    virtual ~Sniper2_Platform_DisplaySettings() {}
    virtual void SetLocalToDefaults();
    virtual void ApplySettings();
};
