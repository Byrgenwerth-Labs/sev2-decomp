#include "Input/Asura_ControlMapping_CursorPosition.h"
#include "GUIMenu/Asura_GUIMenu_Root.h"
#include "GUIMenu/Asura_GUIMenu_System.h"














// match: 0x00FFC1E0
Asura_ControlMapping_CursorPosition::Asura_ControlMapping_CursorPosition(const Asura_Bounding_Rectangle &xRect, KeyHoldType eHoldType)
    : Asura_ControlMapping(1.0f),
      m_pxDynamicWidget(NULL),
      m_xRect(xRect),
      m_eHoldType(eHoldType),
      m_bWasPressed(false)
{



}


// match: 0x00FFC3D0
Asura_ControlMapping_CursorPosition::Asura_ControlMapping_CursorPosition(unsigned int uMenuPageHashID, unsigned int uMenuItemHashID,
                                                                       KeyHoldType eHoldType, const bool bDynamic)
    : Asura_ControlMapping(1.0f),
      m_pxDynamicWidget(NULL),
      m_eHoldType(eHoldType),
      m_bWasPressed(false)
{




    m_xRect.Reset();

    if (bDynamic) {

        m_pxDynamicWidget = Asura_GUIMenu_System::FindRootObjectOnMenuPage(uMenuPageHashID, uMenuItemHashID);

        if (m_pxDynamicWidget) {

            SetRectFromGUIMenuItem(*m_pxDynamicWidget);
        }
    }
    else {

        SetRectFromGUIMenuItem(uMenuPageHashID, uMenuItemHashID);
    }
}
// match: 0x00FFC4D0
void Asura_ControlMapping_CursorPosition::UpdateValue(const bool bActive, float &fValue)
{
    m_bActive = bActive;




    if (m_pxDynamicWidget) {

        SetRectFromGUIMenuItem(*m_pxDynamicWidget);
    }

    bool bPressed = false;














    switch (m_eHoldType) {

    case ON_PRESS: {

        fValue = bPressed ? 1.0f : 0.0f;
        break;
    }
    case ON_RELEASE: {

        fValue = !bPressed ? 1.0f : 0.0f;
        break;
    }
    case ON_DEBOUNCED_PRESS: {

        fValue = (bPressed && !m_bWasPressed) ? 1.0f : 0.0f;
        break;
    }
    case ON_DEBOUNCED_RELEASE: {

        fValue = (!bPressed && m_bWasPressed) ? 1.0f : 0.0f;
        break;
    }
    default: {

        ASURA_ASSERT(false, "unhandled case");
        break;
    }
    }

    m_bWasPressed = bPressed;
}
// match: 0x00FFC760
void Asura_ControlMapping_CursorPosition::SetRectFromGUIMenuItem(const Asura_GUIMenu_Root &xWidget)
{
    if (xWidget.IsRenderingDisabled()) {

        m_xRect.Reset();
    }
    else {

        m_xRect = xWidget.GetScaledWorldBounds();
    }
}
// match: 0x00FFC810
void Asura_ControlMapping_CursorPosition::SetRectFromGUIMenuItem(unsigned int uMenuPageHashID, unsigned int uMenuItemHashID)
{
    const Asura_GUIMenu_Root *pxWidget = Asura_GUIMenu_System::FindRootObjectOnMenuPage(uMenuPageHashID, uMenuItemHashID);

    if (!pxWidget) {

        ASURA_ASSERT(false, "Failed to find widget to use for \"Asura_ControlMapping_CursorPosition\".");
        m_xRect.Reset();
    }
    else {

        m_xRect = pxWidget->GetScaledWorldBounds();
    }
}
