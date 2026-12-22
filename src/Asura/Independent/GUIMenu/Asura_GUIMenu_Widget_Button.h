#pragma once

#include "GUIMenu/Asura_GUIMenu_CommandConsole.h"
#include "GUIMenu/Asura_GUIMenu_CommandManager.h"
#include "GUIMenu/Asura_GUIMenu_Root.h"
#include "GUIMenu/Asura_GUIMenu_Widget_Base.h"
#include "GUIMenu/Asura_GUIMenu_Menu_Page.h"
class Asura_Chunk_Stream;
class Asura_GUIMenu_Menu_Page;
struct Asura_Message_GUIMenu_Notify;

// vtable: 0x0196FB98
class Asura_GUIMenu_Widget_Button : public Asura_GUIMenu_Widget_Base {
public:
    Asura_GUIMenu_Widget_Button();
    virtual ~Asura_GUIMenu_Widget_Button();
    virtual void Update(float fElapsedTime);
    virtual void Copy(const Asura_GUIMenu_Root *pxSource);
    virtual void CopySpecial(const Asura_GUIMenu_Root *pxSource, Asura_GUIMenu_Root::Copy_Special eCopyType);
    virtual bool OnInit(const Asura_Message_GUIMenu_Notify *pxMessage);
    virtual bool OnDeInit(const Asura_Message_GUIMenu_Notify *pxMessage);
    virtual bool OnDataChange(const Asura_Message_GUIMenu_Notify *pxMessage);
    virtual bool OnDataRequest(const Asura_Message_GUIMenu_Notify *pxMessage);
    virtual bool OnClicked(const Asura_Message_GUIMenu_Notify *pxMessage);
    virtual bool OnRollIn(const Asura_Message_GUIMenu_Notify *pxMessage);
    virtual bool OnRollOut(const Asura_Message_GUIMenu_Notify *pxMessage);
    virtual bool OnEnable(const Asura_Message_GUIMenu_Notify *pxMessage);
    bool IsButtonFlagSet(unsigned int uButtonFlag) const;
    bool DontSetBackLink() const;
    bool DuplicateBackLink() const;
    bool TrapBackKeyPress() const;
    void SetButtonFlag(unsigned int uButtonFlag, bool bTrueOrFalse);
    unsigned int GetButtonFlags() const;
    void SetButtonFlags(unsigned int uButtonFlags);
    unsigned int *GetButtonFlagsAsPtr();
    // match: 0x00F9A530
    bool DoesButtonHaveActionCommands() { return m_xCommandManager.GetButtonSettingsCount() > 0; }
    virtual unsigned int ProcessInputActivity(const Asura_GUIMenu_Input &xInput);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_GUIMenu_Root *pxParentObject, unsigned int uChunkVersion);
    virtual void RenderFunctionalAdditionalInfo(unsigned int &uRow, unsigned int uCol);
protected:
    virtual void SetupDefaultElements();
    bool UseHotLink(Asura_GUIMenu_ButtonSettings *pxSettings, bool &bIsSoundEffectPlayed);
    void DoClickActions(unsigned int uButton);
    void PlayHotLinkSoundEffect();
    /* 0x00FC */ unsigned int m_uButtonFlags;
    /* 0x0100 */ Asura_GUIMenu_ButtonSettings_Manager m_xCommandManager;
    /* 0x0108 */ float m_fMinTimeBeforeActive;
    /* 0x010C */ float m_fTimeBeforeAutoclick;
    /* 0x0110 */ float m_fButtonVisibleTime;
public:
    typedef Asura_GUIMenu_Widget_Base PARENT;
};
// guess: Asura_GUIMenu_Menu_Widget_Match: read by 2 modules; narrowest common header (8 readers)
// pdbx: 0xEFBB, 8 bytes
struct Asura_GUIMenu_Menu_Widget_Match {
    /* 0x0000 */ const Asura_GUIMenu_Menu_Page *pxMenuPage;
    /* 0x0004 */ Asura_GUIMenu_Widget_Base *pxWidgetBase;
};
