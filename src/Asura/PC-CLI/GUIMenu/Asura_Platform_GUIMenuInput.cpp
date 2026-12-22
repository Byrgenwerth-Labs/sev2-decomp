#include "GUIMenu/Asura_GUIMenu_System.h"
#include "Input/Asura_ControlMap.h"


























// match: 0x013E7570
void Asura_GUIMenu_System::Platform_InitInputMappings()
{












    if (s_pxMenuControlMaps == NULL) {

        s_pxMenuControlMaps = new Asura_ControlMap[1];

        s_pxMenuControlMaps[0].CreateMappings(ASURA_GUIMENU_CONTROL_MAX);





















































    }
}


// match: 0x013E7720
void Asura_GUIMenu_System::Platform_ShutdownInputMappings()
{
    unsigned int u;

    if (s_pxMenuControlMaps != NULL) {
        for (u = 0; u < 1; u++) {
            s_pxMenuControlMaps[u].DeleteMappings();
        }

        delete[] s_pxMenuControlMaps;
        s_pxMenuControlMaps = NULL;
    }
}




// match: 0x013E7800
bool Asura_GUIMenu_System::Platform_ShouldUpdateControls()
{
    return true;
}


// match: 0x013E7830
bool Asura_GUIMenu_System::Platform_ShouldRenderMenuPages()
{
    return true;
}

// match: 0x013E7860
void Asura_GUIMenu_System::Platform_RenderSafetyBorder()
{
}


// match: 0x013E7890
unsigned int Asura_GUIMenu_System::Platform_GetNumControlMaps()
{
    return 1;
}






// match: 0x013E78D0
void Asura_GUIMenu_System::Platform_BeginTextInput(const wchar_t *wszMessage, wchar_t *wszBuffer, unsigned int uBufferMaxChars, unsigned int &uCursorPosition, bool bClear)
{
    ASURA_ASSERT(true, "GUIMenu text input has not been implemented on PC-CLI");
}
// match: 0x013E7970
void Asura_GUIMenu_System::Platform_UpdateTextInput() {
}
// match: 0x013E79A0
void Asura_GUIMenu_System::Platform_RenderTextInput() {
}

// match: 0x013E79D0
bool Asura_GUIMenu_System::Platform_IsTextInputFinished()
{
    return true;
}
// match: 0x013E7A00
bool Asura_GUIMenu_System::Platform_IsTextInputCancelled()
{
    return true;
}
// match: 0x013E7A30
void Asura_GUIMenu_System::Platform_EndTextInput() {
}

// match: 0x013E7A60
bool Asura_GUIMenu_System::Platform_ProcessMenuBackControls(unsigned int uButtonsPressed, unsigned int uButtonsTrapped)
{
    bool bRet = false;


    uButtonsPressed &= ((1 << ASURA_GUIMENU_ACTION_BITSHIFT_CANCEL) | (1 << ASURA_GUIMENU_ACTION_BITSHIFT_CANCEL_HELD));

    if (uButtonsPressed == ((1 << ASURA_GUIMENU_ACTION_BITSHIFT_CANCEL) | (1 << ASURA_GUIMENU_ACTION_BITSHIFT_CANCEL_HELD))) {

        if ((uButtonsTrapped & (1 << ASURA_GUIMENU_ACTION_BITSHIFT_CANCEL)) == 0) {

            bRet = true;
        }
    }


    return bRet;
}
