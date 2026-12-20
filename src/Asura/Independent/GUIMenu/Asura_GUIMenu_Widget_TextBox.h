#pragma once

#include "GUIMenu/Asura_GUIMenu_Widget_Base.h"
#include "GUIMenu/Asura_GUIMenu_CommandConsole.h"

class Asura_GUIMenu_Element_Text;

// vtable: 0x019721A0
// pdbx: 0x24D21, 376 bytes
class Asura_GUIMenu_Widget_TextBox : public Asura_GUIMenu_Widget_Base {
    enum Asura_GUIMenu_Inherit_Flag_Widget_TextBox_Type_Deprecated {
        ASURA_GUIMENU_WIDGET_TEXTBOX_LOCAL_FLAG_TEXTENTRY_DETAILS_DEP = 65536,
        ASURA_GUIMENU_WIDGET_TEXTBOX_LOCAL_FLAG_TEXTENTRY_FLAGS_DEP = 131072,
        ASURA_GUIMENU_WIDGET_TEXTBOX_LOCAL_FLAG_TEXTENTRY_CMDS_DEP = 262144,
    };
public:
    Asura_GUIMenu_Widget_TextBox();
    virtual ~Asura_GUIMenu_Widget_TextBox();
    virtual void Update(float);
    virtual void Render(unsigned int);
    virtual void Copy(const Asura_GUIMenu_Root *);
    virtual void CopySpecial(const Asura_GUIMenu_Root *, Asura_GUIMenu_Root::Copy_Special);
    virtual Asura_GUIMenu_Widget_Base *FindSelectableWidgetAtPos(const Asura_Vector_2 &);
    virtual bool ContainsPos(const Asura_Vector_2 &) const;
    virtual unsigned int ProcessInputActivity(const Asura_GUIMenu_Input &);
    virtual bool OnInit(const Asura_Message_GUIMenu_Notify *);
    virtual bool OnDeInit(const Asura_Message_GUIMenu_Notify *);
    virtual bool OnDataChange(const Asura_Message_GUIMenu_Notify *);
    virtual bool OnDataRequest(const Asura_Message_GUIMenu_Notify *);
    virtual bool OnClicked(const Asura_Message_GUIMenu_Notify *);
    virtual bool OnRollIn(const Asura_Message_GUIMenu_Notify *);
    virtual bool OnRollOut(const Asura_Message_GUIMenu_Notify *);
    virtual bool OnEnable(const Asura_Message_GUIMenu_Notify *);
    virtual void TextInputEnded(bool);
    bool SetActiveText(unsigned int);
    unsigned int GetActiveTextHashID() const;
    void SetTextEntryMaxChars(unsigned int);
    // match: 0x00FEA160
    unsigned int GetTextEntryMaxChars() const { return m_uTextEntryMaxChars; }
    // match: 0x00FE9E30
    bool IsTextEntryBox() const { return m_uTextEntryMaxChars != 0u; }
    // match: 0x00FEA1A0
    bool IsPasswordField() const { return IsTextEntryBox() && m_bIsPasswordField; }
    // match: 0x00FEA230
    bool GetAllowBlankString() const { return m_bAllowBlankString; }
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &, Asura_GUIMenu_Root *, unsigned int);
    Asura_GUIMenu_ConsoleCmd &GetTextInputAcceptedCmd();
    // match: 0x00FEA270
    const Asura_GUIMenu_ConsoleCmd &GetTextInputAcceptedCmd() const { return m_xTextInputAccepted; }
    Asura_GUIMenu_ConsoleCmd &GetTextInputCancelledCmd();
    // match: 0x00FEA2B0
    const Asura_GUIMenu_ConsoleCmd &GetTextInputCancelledCmd() const { return m_xTextInputCancelled; }
    // match: 0x00FEA2F0
    bool GetClickToStartTextInput() const { return m_bClickToStartTextInput; }
    // match: 0x00FEA330
    bool GetClearOnStartTextInput() const { return m_bClearOnStartTextInput; }
    // match: 0x00FEA370
    bool GetClearOnAcceptTextInput() const { return m_bClearOnAcceptTextInput; }
    // match: 0x00FEA3B0
    bool GetClearOnCancelTextInput() const { return m_bClearOnCancelTextInput; }
    // match: 0x00FEA3F0
    bool GetShowCursorWhileSelected() const { return m_bShowCursorWhileSelected; }
    // match: 0x00FEA430
    bool GetClosesOnTextInputComplete() const { return m_bCloseMenuOnTextInputComplete; }
    // match: 0x00FEB7F0
    Asura_GUIMenu_ConsoleVar &GetConsoleVar() { return m_xConsoleVar; }
    // match: 0x00FEA470
    const Asura_GUIMenu_ConsoleVar &GetConsoleVar() const { return m_xConsoleVar; }
    virtual bool RemoveFromThisContainer(Asura_GUIMenu_Root *);
protected:
    virtual void SetupDefaultElements();
    void BuildDisplayParams();
    void StartTextInput();
private:
    /* 0x00FC */ float m_fOffsetYLimit;
    /* 0x0100 */ Asura_GUIMenu_Element_Text *m_pxActiveTextElement;
    /* 0x0104 */ unsigned int m_uActiveTextFlagBackup;
    /* 0x0108 */ wchar_t *m_wszTextEntryString;
    /* 0x010C */ unsigned int m_uTextEntryMaxChars;
    /* 0x0110 */ bool m_bIsPasswordField;
    /* 0x0111 */ bool m_bAllowBlankString;
    /* 0x0112 */ bool m_bCloseMenuOnTextInputComplete;
    /* 0x0113 */ bool m_bClickToStartTextInput;
    /* 0x0114 */ bool m_bClearOnStartTextInput;
    /* 0x0115 */ bool m_bClearOnAcceptTextInput;
    /* 0x0116 */ bool m_bClearOnCancelTextInput;
    /* 0x0117 */ bool m_bRestartTextEntryOnAccept;
    /* 0x0118 */ bool m_bShowCursorWhileSelected;
    /* 0x011C */ unsigned int m_uCursorPos;
    /* 0x0120 */ Asura_GUIMenu_ConsoleVar m_xConsoleVar;
    /* 0x0140 */ Asura_GUIMenu_ConsoleCmd m_xTextInputAccepted;
    /* 0x015C */ Asura_GUIMenu_ConsoleCmd m_xTextInputCancelled;
    typedef Asura_GUIMenu_Widget_Base PARENT;
};
