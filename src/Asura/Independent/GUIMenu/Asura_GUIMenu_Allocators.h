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

class Asura_GUIMenu_Menu_Page;
class Asura_GUIMenu_Root;

Asura_GUIMenu_Menu_Page *Asura_GUIMenu_CreateMenuPage();
Asura_GUIMenu_Root *Asura_GUIMenu_CreateTextElement();
Asura_GUIMenu_Root *Asura_GUIMenu_CreateStatusTextElement();
Asura_GUIMenu_Root *Asura_GUIMenu_CreateFMV();
Asura_GUIMenu_Root *Asura_GUIMenu_CreateCustom();
Asura_GUIMenu_Root *Asura_GUIMenu_CreateImageElement();
Asura_GUIMenu_Root *Asura_GUIMenu_CreatePathElement();
Asura_GUIMenu_Root *Asura_GUIMenu_CreateAnimationElement();
Asura_GUIMenu_Root *Asura_GUIMenu_CreateButtonWidget();
Asura_GUIMenu_Root *Asura_GUIMenu_CreateCheckBoxWidget();
Asura_GUIMenu_Root *Asura_GUIMenu_CreateAnimImageWidget();
Asura_GUIMenu_Root *Asura_GUIMenu_CreateGroupWidget();
Asura_GUIMenu_Root *Asura_GUIMenu_CreateTextListBoxWidget();
Asura_GUIMenu_Root *Asura_GUIMenu_CreateNumericWidget();
Asura_GUIMenu_Root *Asura_GUIMenu_CreateProgressBarWidget();
Asura_GUIMenu_Root *Asura_GUIMenu_CreateSliderWidget();
Asura_GUIMenu_Root *Asura_GUIMenu_CreateTextBoxWidget();
Asura_GUIMenu_Root *Asura_GUIMenu_CreateListBoxWidget();
Asura_GUIMenu_Root *Asura_GUIMenu_CreateListViewWidget();
Asura_GUIMenu_Root *Asura_GUIMenu_CreateDropDownWidget();
Asura_GUIMenu_Root *Asura_GUIMenu_CreateGridWidget();
