#pragma once

#include "GUIMenu/Asura_GUIMenu_CommandConsole.h"
#include "GUIMenu/Asura_GUIMenu_Root.h"

class Asura_Bounding_Rectangle;
class Asura_Chunk_Stream;
struct Asura_Message_GUIMenu_Notify;
class Asura_Vector_2;

// guess: Asura_GUIMenu_Navigation_Exit: read by 85 modules; narrowest common header (85 readers)
// pdbx: 0xECDB, 4 bytes
enum Asura_GUIMenu_Navigation_Exit {
    ASURA_GUIMENU_UI_NAV_EXIT_LEFT = 0,
    ASURA_GUIMENU_UI_NAV_EXIT_RIGHT = 1,
    ASURA_GUIMENU_UI_NAV_EXIT_UP = 2,
    ASURA_GUIMENU_UI_NAV_EXIT_DOWN = 3,
    ASURA_GUIMENU_UI_NAV_EXIT_MAX = 4,
};

// guess: Asura_GUIMenu_Widget_State: read by 85 modules; narrowest common header (85 readers)
// pdbx: 0xEF0C, 4 bytes
enum Asura_GUIMenu_Widget_State {
    ASURA_GUIMENU_WIDGET_STATE_DEFAULT = 2,
    ASURA_GUIMENU_WIDGET_STATE_DISABLED = 1,
    ASURA_GUIMENU_WIDGET_STATE_CLICKED = 4,
    ASURA_GUIMENU_WIDGET_STATE_ROLL_ON = 8,
    ASURA_GUIMENU_WIDGET_STATE_ROLL_OFF = 16,
    ASURA_GUIMENU_WIDGET_STATE_HILIGHTED = 32,
    ASURA_GUIMENU_WIDGET_STATE_EDITING = 1024,
};
// vtable: 0x0196F890
class Asura_GUIMenu_Widget_Base : public Asura_GUIMenu_Root {
public:
    Asura_GUIMenu_Widget_Base();
    virtual ~Asura_GUIMenu_Widget_Base();
    virtual bool HandleMessage(const Asura_Message_GUIMenu_Notify *pxMessage);
    virtual void Update(float fElapsedTime);
    virtual void Render(unsigned int uState);
    virtual void Copy(const Asura_GUIMenu_Root *pxSource);
    virtual void CopySpecial(const Asura_GUIMenu_Root *pxSource, Asura_GUIMenu_Root::Copy_Special eCopyType);
    virtual unsigned int ProcessInputActivity(const Asura_GUIMenu_Input &xInput);
    virtual void SetHiddenByConditionVar(bool bTF);
    // match: 0x00F987D0
    bool IsSelectable() const { return m_bIsAlwaysSelectable || (m_bSelectable && m_bCanBeSelectable); }
    // match: 0x00FC3210
    void SetSelectable(bool bTF) { m_bSelectable = bTF; }
    void SetCanBeSelectable(bool bTF);
    void SetIsAlwaysSelectable(bool);
    unsigned int GetNavExitID(Asura_GUIMenu_Navigation_Exit uExit) const;
    void SetNavExitID(Asura_GUIMenu_Navigation_Exit uExit, unsigned int hashExitID);
    unsigned int GetNavExitID_Raw(Asura_GUIMenu_Navigation_Exit) const;
    virtual bool GetCropRectForChildren(Asura_Bounding_Rectangle &xBounds) const;
    virtual Asura_GUIMenu_Widget_Base *FindSelectableWidgetAtPos(const Asura_Vector_2 &xPos);
    virtual bool OnInit(const Asura_Message_GUIMenu_Notify *pxMessage); // vtable +0xB4
    virtual bool OnDeInit(const Asura_Message_GUIMenu_Notify *pxMessage); // vtable +0xB8
    // match: 0x00FC25B0
    virtual bool OnDataChange(const Asura_Message_GUIMenu_Notify *pxMessage) { return false; } // vtable +0xBC
    // match: 0x00FC25F0
    virtual bool OnDataRequest(const Asura_Message_GUIMenu_Notify *pxMessage) { return false; } // vtable +0xC0
    // match: 0x00FC2630
    virtual bool OnClicked(const Asura_Message_GUIMenu_Notify *pxMessage) { return false; } // vtable +0xC4
    // match: 0x00FC2670
    virtual bool OnRollIn(const Asura_Message_GUIMenu_Notify *pxMessage) { GetOnRollInCommand()->Execute(NULL, NULL); return true; } // vtable +0xC8
    // match: 0x00FC26E0
    virtual bool OnRollOut(const Asura_Message_GUIMenu_Notify *pxMessage) { GetOnRollOutCommand()->Execute(NULL, NULL); return true; } // vtable +0xCC
    // match: 0x00FC2750
    virtual bool OnEnable(const Asura_Message_GUIMenu_Notify *pxMessage) { return false; } // vtable +0xD0
    // match: 0x00FC2790
    const Asura_GUIMenu_ConsoleCmd *GetOnRollInCommand() const { return &m_xOnRollInCommand; }
    // match: 0x00FC27D0
    const Asura_GUIMenu_ConsoleCmd *GetOnRollOutCommand() const { return &m_xOnRollOutCommand; }
    void SetNavExitIDs(unsigned int uHashUp, unsigned int uHashDown, unsigned int uHashLeft, unsigned int uHashRight);
    virtual bool Whisper(const Asura_Message_GUIMenu_Notify *pxNotify);
    Asura_GUIMenu_Widget_State GetCurrentState() const;
    // match: 0x00FC4D50
    void SetCurrentState(Asura_GUIMenu_Widget_State eState) {
        if (eState != m_uCurrentState) {
            ProcessStateChangeTrigger(m_uCurrentState, eState);
        }
        m_uCurrentState = eState;
    }
    // match: 0x00FC5600
    bool IsFocusedObject() const { return m_bIsFocusedObject; }
    // match: 0x00FA0FF0
    void SetAsFocusedObject(bool bIsFocusedObject) { m_bIsFocusedObject = bIsFocusedObject; }
    void ProcessStateChangeTrigger(Asura_GUIMenu_Widget_State eOldState, Asura_GUIMenu_Widget_State eNewState);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_GUIMenu_Root *pxParentObject, unsigned int uChunkVersion);
protected:
    unsigned int ProcessNavigationInput(unsigned int uButtonPresses);
    virtual void SetupDefaultElements() = 0; // vtable +0xD4
private:
    unsigned int GetNavExitID_Internal(Asura_GUIMenu_Navigation_Exit uExit, unsigned int *puHashIds, unsigned int uCount) const;
protected:
    /* 0x00A8 */ Asura_GUIMenu_ConsoleCmd m_xOnRollInCommand;
    /* 0x00C4 */ Asura_GUIMenu_ConsoleCmd m_xOnRollOutCommand;
private:
    /* 0x00E0 */ bool m_bSelectable;
    /* 0x00E1 */ bool m_bCanBeSelectable;
    /* 0x00E2 */ bool m_bIsAlwaysSelectable;
    /* 0x00E3 */ bool m_bIsFocusedObject;
    /* 0x00E4 */ Asura_GUIMenu_Widget_State m_uCurrentState;
    /* 0x00E8 */ unsigned int m_auHashNavID[4];
    /* 0x00F8 */ bool m_bHasBeenThroughOnInit;
public:
    typedef Asura_GUIMenu_Root PARENT;
};




















































































// match: 0x00FCF9B0
// Asura_GUIMenu_Widget_Base::SetCanBeSelectable
inline void Asura_GUIMenu_Widget_Base::SetCanBeSelectable(bool bTF)
{
    m_bCanBeSelectable = bTF;
}













// match: 0x00FBB210
inline Asura_GUIMenu_Widget_State Asura_GUIMenu_Widget_Base::GetCurrentState() const { return m_uCurrentState; }
