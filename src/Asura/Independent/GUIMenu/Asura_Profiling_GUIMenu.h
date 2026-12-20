#pragma once

// guess: Asura_Message_GUIMenu_Notify: read by 20 modules; narrowest common header (27 readers)
// pdbx: 0x18575, 20 bytes
struct Asura_Message_GUIMenu_Notify {
    /* 0x0000 */ unsigned int uActionType;
    /* 0x0004 */ unsigned int WidgetType;
    /* 0x0008 */ unsigned int uToID;
    /* 0x000C */ unsigned int uFromID;
    /* 0x0010 */ unsigned int uData;
};
