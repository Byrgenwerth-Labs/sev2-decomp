#pragma once

#include "GUIMenu/Asura_GUIMenu_CommandConsole.h"

// guess: Asura_GUIMenu_Root_Functions: read by 1 modules; narrowest common header (3 readers)
// pdbx: 0xEF7A, 68 bytes
class Asura_GUIMenu_Root_Functions {
public:
    /* 0x0000 */ Asura_GUIMenu_ConsoleCmd m_xPopulationFunction;
    /* 0x001C */ Asura_GUIMenu_ConsoleCmd m_xVisibilityFunction;
    /* 0x0038 */ unsigned int m_uPopulationIndex;
    /* 0x003C */ unsigned int m_uVisibilityIndex;
    /* 0x0040 */ bool m_bPopulationResult;
};
