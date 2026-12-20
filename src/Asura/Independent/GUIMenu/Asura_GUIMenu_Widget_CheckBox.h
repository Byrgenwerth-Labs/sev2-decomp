#pragma once

#include "GUIMenu/Asura_GUIMenu_Widget_Base.h"

class Asura_Chunk_Stream;
class Asura_GUIMenu_Input;
class Asura_GUIMenu_Root;
struct Asura_Message_GUIMenu_Notify;

// vtable: 0x0196FF80
class Asura_GUIMenu_Widget_CheckBox : public Asura_GUIMenu_Widget_Base {
public:
    enum Asura_GUIMenu_Inherit_Flag_Widget_CheckBox_Type_Deprecated {
        ASURA_GUIMENU_WIDGET_CHECKBOX_LOCAL_FLAG_FLAGS_DEP = 65536,
    };
    Asura_GUIMenu_Widget_CheckBox();
    virtual ~Asura_GUIMenu_Widget_CheckBox();
    virtual void Update(float fElapsedTime);
    virtual void Render(unsigned int uState);
    virtual void Copy(const Asura_GUIMenu_Root *pxSource);
    virtual void CopySpecial(const Asura_GUIMenu_Root *pxSource, Asura_GUIMenu_Root::Copy_Special eCopyType);
    virtual unsigned int ProcessInputActivity(const Asura_GUIMenu_Input &xInput);
    virtual bool OnInit(const Asura_Message_GUIMenu_Notify *pxMessage);
    virtual bool OnDeInit(const Asura_Message_GUIMenu_Notify *pxMessage);
    virtual bool OnDataChange(const Asura_Message_GUIMenu_Notify *pxMessage);
    virtual bool OnDataRequest(const Asura_Message_GUIMenu_Notify *pxMessage);
    virtual bool OnClicked(const Asura_Message_GUIMenu_Notify *pxMessage);
    virtual bool OnRollIn(const Asura_Message_GUIMenu_Notify *pxMessage);
    virtual bool OnRollOut(const Asura_Message_GUIMenu_Notify *pxMessage);
    virtual bool OnEnable(const Asura_Message_GUIMenu_Notify *pxMessage);
    bool IsCheckboxFlagSet(unsigned int uFlag) const;
    void SetCheckboxFlag(unsigned int uFlag, bool bTF);
    unsigned int GetCheckboxFlags() const;
    void SetCheckboxFlags(unsigned int uFlags);
    unsigned int *GetCheckboxFlagsAsPtr();
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_GUIMenu_Root *pxParentObject, unsigned int uChunkVersion);
    void InitFromConsoleVar();
    virtual void RenderFunctionalAdditionalInfo(unsigned int &uRow, unsigned int uCol);
protected:
    virtual void SetupDefaultElements();
private:
    void SetConsoleVar() const;
    typedef Asura_GUIMenu_Widget_Base PARENT;
    /* 0x00FC */ bool m_bIsOn;
    /* 0x0100 */ Asura_GUIMenu_ConsoleVar m_xConsoleVar;
    /* 0x0120 */ unsigned int m_uCheckboxFlags;
};
