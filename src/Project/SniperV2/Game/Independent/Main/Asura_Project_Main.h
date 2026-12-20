#pragma once

#include "Core/Sniper2_Core.h"






















class Asura_Project {
public:
    // match: 0x013E8550
    // Asura_Project::EarlyInitialise
    static void EarlyInitialise() { Sniper2_Core::EarlyInitialise(); }
    // match: 0x013E85A0
    // Asura_Project::LateInitialise
    static void LateInitialise() { Sniper2_Core::LateInitialise(); }
    // match: 0x013E7F00
    // Asura_Project::MainLoop
    static bool MainLoop() { return Sniper2_Core::MainLoop(); }
    // match: 0x013E87B0
    // Asura_Project::Shutdown
    static void Shutdown() { Sniper2_Core::Shutdown(); }
};
