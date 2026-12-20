#pragma once

#include "Core/Asura_Maths.h"
#include "Input/Asura_ControlMapping.h"

class Asura_GUIMenu_Root;

























// vtable: 0x01973620
class Asura_ControlMapping_CursorPosition : public Asura_ControlMapping {
public:
    Asura_ControlMapping_CursorPosition(const Asura_Bounding_Rectangle &xRect, KeyHoldType eHoldType);
    Asura_ControlMapping_CursorPosition(unsigned int uMenuPageHashID, unsigned int uMenuItemHashID,
                                        KeyHoldType eHoldType, const bool bDynamic);


    // match: 0x00FFC290
    virtual void ResetValue() {}
    virtual void UpdateValue(const bool bActive, float &fValue);

    // match: 0x00FFC2D0
    virtual ASURA_CONTROL_MAPPING_TYPES GetType() const { return ASURA_CONTROL_MAPPING_CURSOR_POSITION; }

    void SetRectFromGUIMenuItem(unsigned int uMenuPageHashID, unsigned int uMenuItemHashID);
    void SetRectFromGUIMenuItem(const Asura_GUIMenu_Root &xWidget);
    const Asura_Bounding_Rectangle &GetRect() const;
    bool CursorDetected(const unsigned int) const;

protected:
    const Asura_GUIMenu_Root *m_pxDynamicWidget;
    Asura_Bounding_Rectangle m_xRect;
    KeyHoldType m_eHoldType;
    bool m_bWasPressed;
};
