#pragma once

#include "Collections/Asura_Collection_Vector.h"
#include "GUIMenu/Asura_GUIMenu_CommandConsole.h"
#include "GUIMenu/Asura_GUIMenu_Root.h"
#include "Rendering/Asura_Colour.h"

class Asura_Bounding_Rectangle;
class Asura_Chunk_Stream;
class Asura_GUIMenu_Widget_Base;
class Asura_GUIMenu_Widget_Button;
class Asura_GUIMenu_Widget_Group;
template <typename T> class Asura_LinkList;
struct Asura_Message_GUIMenu_Notify;
class Asura_Vector_2;
// vtable: 0x0196AE88
class Asura_GUIMenu_Menu_Page : public Asura_GUIMenu_Root {
public:
    enum DisplayPriority {
        HUD_LOW = 50,
        HUD_NORMAL = 60,
        HUD_HIGH = 70,
        BACKGROUND_LOW = 100,
        BACKGROUND_NORMAL = 200,
        BACKGROUND_HIGH = 300,
        LOW = 400,
        NORMAL = 500,
        HIGH = 600,
        POPUP_LOW = 700,
        POPUP_NORMAL = 800,
        POPUP_HIGH = 900,
        FOREGROUND_LOW = 1000,
        FOREGROUND_NORMAL = 1100,
        FOREGROUND_HIGH = 1200,
    };
    typedef Asura_GUIMenu_Root PARENT;
    Asura_GUIMenu_Menu_Page();
    virtual ~Asura_GUIMenu_Menu_Page();
    virtual bool HandleMessage(const Asura_Message_GUIMenu_Notify *pxMessage);
    virtual void Update(float fElapsedTime);
    virtual void Render(unsigned int uState);
    virtual void Copy(const Asura_GUIMenu_Root *pxSource);
    virtual void CopySpecial(const Asura_GUIMenu_Root *pxSource, Asura_GUIMenu_Root::Copy_Special eCopyType);
    // match: 0x00F97AF0
    virtual void Resize(const Asura_Bounding_Rectangle &xBounds) { Asura_GUIMenu_Root::Resize(xBounds); }
    virtual void Resize(const float fNewWidth, const float fNewHeight); // vtable +0xB4
    virtual unsigned int ProcessInputActivity(const Asura_GUIMenu_Input &xInput);
    virtual bool IsWidgetOnMenu(unsigned int uHashId); // vtable +0xB8
    virtual void ForceGenerateAllSubIDs();
    virtual bool Whisper(const Asura_Message_GUIMenu_Notify *pxNotify);
    virtual bool AddToThisContainer(Asura_GUIMenu_Root *pxObject);
    unsigned int GetStartupWidgetID() const;
    void ResetStartupWidgetID();
    void ValidateStartUpWidgets();
    unsigned int GetStartupOverrideWidgetID() const;
    void SetStartupOverrideWidgetID(unsigned int uHashStartupOverrideWidgetID);
    unsigned int GetActiveWidgetHash() const;
    // match: 0x00FA1040
    Asura_GUIMenu_Root *GetActiveWidget() { return m_pxActiveWidget; }
    // match: 0x0165B930
    const Asura_GUIMenu_Root *GetActiveWidget() const { return m_pxActiveWidget; }
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_GUIMenu_Root *pxParentObject, unsigned int uChunkVersion);
    // match: 0x00F98BA0
    const Asura_Vector_2 &GetVirtualSize() const { return m_xVirtualSize; }
    void GetUnscaledVirtualBounds(Asura_Bounding_Rectangle &xBounds) const;
    bool HasVirtualSize() const;
    void GetBackMenuAndWidgetHash(unsigned int &uOutMenuHash, unsigned int &uOutWidgetHash, bool bGetLocalOnly);
    unsigned int GetBackMenuHash(bool bGetLocalOnly) const;
    // match: 0x00F9A7B0
    void ClearBackMenuHash() { m_uHashBackWidgetID = 0u; m_uHashBackMenuID = 0u; }
    void SetBackMenuHash(unsigned int uBackMenuHash, unsigned int uBackWidgetHash);
    unsigned int *GetMenuPageFlagsPtr();
    // match: 0x00F98BE0
    void SetMenuPageFlags(unsigned int uFlags) { m_uMenuPageFlags = uFlags; }
    unsigned int GetMenuPageFlags() const;
    bool DoesMenuRenderWidescreenBars() const;
    bool CanBackIntoThisMenu() const;
    bool CanBackOutOfThisMenu() const;
    bool CanKeyPressBackOutOfThisMenu() const;
    bool ShouldCloseMenuOnBackAction() const;
    void BackOut();
    bool CanAutoResize();
    bool IsFadingOut() const;
    bool IsFadingIn() const;
    unsigned int GetState() const;
    const Asura_GUIMenu_ConsoleCmd *GetOnInitCommand() const;
    const Asura_GUIMenu_ConsoleCmd *GetOnDeInitCommand() const;
    const Asura_GUIMenu_ConsoleCmd *GetOnUpdateCommand() const;
    const Asura_GUIMenu_ConsoleCmd *GetOnBackCommand() const;
    void IncRefCount();
    void DecRefCount();
    unsigned int GetRefCount();
    float GetTimeActive() const;
    float GetTransitionAnimTime() const;
    float GetTimeFocused() const;
    bool ShouldPause() const;
    void AutoResize();
    bool SelectBestWidget();
    bool SelectWidget(unsigned int uWidgetHash);
    void DeselectActiveWidget();
    // match: 0x00F9A810
    void EnableBackTransitionMode() { m_bTransBack = true; }
    // match: 0x00F9C6F0
    bool IsBackTransitionModeEnabled() { return m_bTransBack; }
    void EnableCloseImediateMode();
    // match: 0x00F9C940
    bool IsCloseImediateModeEnabled() { return m_bCloseImediate; }
    Asura_GUIMenu_Menu_Page::DisplayPriority GetDisplayPriority() const;
    void SetDisplayPriority(Asura_GUIMenu_Menu_Page::DisplayPriority);
    static int ComparePriorities(Asura_GUIMenu_Menu_Page::DisplayPriority ePriorityA, Asura_GUIMenu_Menu_Page::DisplayPriority ePriorityB);
    static int CompareMenuPagePriorities(Asura_GUIMenu_Menu_Page *pxOne, Asura_GUIMenu_Menu_Page *pxTwo);
    static Asura_GUIMenu_Menu_Page::DisplayPriority GetMinRenderPriority();
    static void SetMinRenderPrioirty(Asura_GUIMenu_Menu_Page::DisplayPriority ePriority);
    void SetAllowedFocus(bool bAllowedFocus);
    bool GetAllowedFocus();
    bool IsLayerType();
    void SetLayerType(bool);
    unsigned int GetNumberLayers();
    Asura_LinkList<unsigned int> *GetLayerList();
    void AddLayer(unsigned int uLayerHashID);
    void AddLayer(Asura_GUIMenu_Menu_Page *pxPage);
    void RemoveLayer(unsigned int uLayerHashID);
    void RemoveLayer(Asura_GUIMenu_Menu_Page *pxPage);
    void ReplaceLayer(unsigned int uOldLayerHashID, unsigned int uNewLayerHashID);
    bool IsLayer(unsigned int uLayerHashID);
    bool IsLayer(Asura_GUIMenu_Menu_Page *pxPage);
    bool IsLayerRecursive(unsigned int uLayerHashID, int iDepth);
    bool IsLayerRecursive(Asura_GUIMenu_Menu_Page *pxPage, int iDepth);
    bool CanRecieveInput() const;
    bool CanRecieveInputWhenNotSelected() const;
    bool InitLayer(Asura_GUIMenu_Menu_Page *pxParentPage);
    bool DeInitLayer(Asura_GUIMenu_Menu_Page *pxParentPage);
    bool WillRender();
    bool IsRenderToTexture();
    // match: 0x0166CF70
    void EnableRenderToTexture(bool bEnable) { m_bRenderToTexture = bEnable; }
    Asura_RGBA GetClearColour();
    void SetClearColour(Asura_RGBA);
    Asura_Collection_Vector<unsigned int> *GetInitialWidgetList();
    // match: 0x00F98C30
    const Asura_Collection_Vector<unsigned int> *GetInitialWidgetListConst() const { return &m_xInitialWidgetList; }
    Asura_GUIMenu_Widget_Button *GetTrapBackKeyPressButton();
protected:
    Asura_GUIMenu_Widget_Button *GetTrapBackKeyPressButton(Asura_GUIMenu_Widget_Group *pxGroup);
public:
    void SuppressInputUntilClosed(Asura_GUIMenu_Menu_Page *pxPage);
    bool IsSuppressingInputWhileMenuCloses();
    // match: 0x00FAAE90
    float GetPageTurnOffset() const { return m_fPageTurnOffset; }
protected:
    void UpdateAllowPageTurn();
    bool ActiveWidgetPreventsBackKey();
    // match: 0x00F98760
    void SetState(unsigned int uState) { ProcessStateChangeTrigger(uState); m_uMenuState = uState; }
    virtual bool OnInit(const Asura_Message_GUIMenu_Notify *pxMessage); // vtable +0xBC
    virtual bool OnDeInit(const Asura_Message_GUIMenu_Notify *pxMessage); // vtable +0xC0
    // match: 0x00F97B50
    virtual bool OnDataChange(const Asura_Message_GUIMenu_Notify *) { return false; }
    virtual bool OnDataRequest(const Asura_Message_GUIMenu_Notify *pxMessage); // vtable +0xC8
    // match: 0x00F97B90
    virtual bool OnClicked(const Asura_Message_GUIMenu_Notify *) { return false; }
    // match: 0x00F97BD0
    virtual bool OnRollIn(const Asura_Message_GUIMenu_Notify *) { return false; }
    // match: 0x00F97C10
    virtual bool OnRollOut(const Asura_Message_GUIMenu_Notify *) { return false; }
    // match: 0x00F97C50
    virtual bool OnEnable(const Asura_Message_GUIMenu_Notify *) { return false; }
    virtual float GetLongestAnimatorDuration(unsigned int uStateFlags) const;
    virtual float GetTransitionDuration(unsigned int uStateFlag) const;
    void ProcessStateChangeTrigger(unsigned int uNewState);
    /* 0x00A8 */ Asura_GUIMenu_Root *m_pxActiveWidget;
    /* 0x00AC */ unsigned int m_uHashActiveWidget;
    /* 0x00B0 */ unsigned int m_uStartupWidgetOverride;
    /* 0x00B4 */ unsigned int m_uHashBackMenuID;
    /* 0x00B8 */ unsigned int m_uHashBackWidgetID;
    /* 0x00BC */ unsigned int m_uMenuPageFlags;
    /* 0x00C0 */ Asura_GUIMenu_ConsoleCmd m_xOnInitCommand;
    /* 0x00DC */ Asura_GUIMenu_ConsoleCmd m_xOnDeInitCommand;
    /* 0x00F8 */ Asura_GUIMenu_ConsoleCmd m_xOnUpdateCommand;
    /* 0x0114 */ Asura_GUIMenu_ConsoleCmd m_xOnBackCommand;
    /* 0x0130 */ Asura_Vector_2 m_xVirtualSize;
private:
    Asura_GUIMenu_Widget_Base *FindWidget(const unsigned int uHashWidgetID) const;
    Asura_GUIMenu_Widget_Base *FindBestWidget() const;
    void RemoveActiveWidget();
    /* 0x0138 */ unsigned int m_uMenuState;
    /* 0x013C */ float m_fStateTimer;
    /* 0x0140 */ float m_fFocusTimer;
    /* 0x0144 */ unsigned int m_uRefCount;
    /* 0x0148 */ bool m_bTransBack;
    /* 0x0149 */ bool m_bCloseImediate;
    /* 0x014C */ Asura_GUIMenu_Menu_Page::DisplayPriority m_eDisplayPriority;
    /* 0x0150 */ bool m_bAllowedFocus;
    /* 0x0154 */ Asura_LinkList<unsigned int> *m_pxLayerPages;
    /* 0x0158 */ bool m_bLayer;
    /* 0x0159 */ bool m_bRenderToTexture;
    /* 0x015C */ Asura_RGBA m_xClearColour;
    static Asura_GUIMenu_Menu_Page::DisplayPriority s_eMinRenderPriority;
    /* 0x016C */ Asura_Collection_Vector<unsigned int> m_xInitialWidgetList;
    /* 0x017C */ Asura_GUIMenu_Menu_Page *m_pxSuppressInputUntilMenuClosed;
    /* 0x0180 */ float m_fPageTurnOffset;
    /* 0x0184 */ float m_fPageTurnSnappedOffset;
    /* 0x0188 */ bool m_bPageTurning;
    /* 0x0189 */ bool m_bAllowPageTurnLeft;
    /* 0x018A */ bool m_bAllowPageTurnRight;
};






// match: 0x00F986E0
inline unsigned int Asura_GUIMenu_Menu_Page::GetState() const { return m_uMenuState; }












// match: 0x00FB6D30
inline void Asura_GUIMenu_Menu_Page::IncRefCount() { m_uRefCount = m_uRefCount + 1; }
// match: 0x00FB5270
inline unsigned int Asura_GUIMenu_Menu_Page::GetRefCount() { return m_uRefCount; }
// match: 0x00FB5220
inline void Asura_GUIMenu_Menu_Page::DecRefCount() { m_uRefCount = m_uRefCount - 1; }


// match: 0x00FB7CB0
inline bool Asura_GUIMenu_Menu_Page::ShouldPause() const { return (m_uMenuPageFlags & 64) != 0; }









// match: 0x00FB64B0
inline void Asura_GUIMenu_Menu_Page::EnableCloseImediateMode() { m_bCloseImediate = true; }

// match: 0x00FB89E0
inline Asura_GUIMenu_Menu_Page::DisplayPriority Asura_GUIMenu_Menu_Page::GetDisplayPriority() const { return m_eDisplayPriority; }

// match: 0x00F9A960
inline int Asura_GUIMenu_Menu_Page::ComparePriorities(Asura_GUIMenu_Menu_Page::DisplayPriority ePriorityA, Asura_GUIMenu_Menu_Page::DisplayPriority ePriorityB)
{
    if (ePriorityA == ePriorityB) return 0;
    if (ePriorityA < ePriorityB) return -1;
    return 1;
}






// match: 0x00FB8A70
inline void Asura_GUIMenu_Menu_Page::SetMinRenderPrioirty(Asura_GUIMenu_Menu_Page::DisplayPriority ePriority)
{
    Asura_GUIMenu_Menu_Page::s_eMinRenderPriority = ePriority;
}
// match: 0x00FB6270
inline void Asura_GUIMenu_Menu_Page::SetAllowedFocus(bool bAllowedFocus) { m_bAllowedFocus = bAllowedFocus; }

// match: 0x00F98720
inline bool Asura_GUIMenu_Menu_Page::IsLayerType() { return m_bLayer; }


// match: 0x00FB93B0
inline Asura_LinkList<unsigned int> *Asura_GUIMenu_Menu_Page::GetLayerList() { return m_pxLayerPages; }



















// match: 0x00FB9B90
inline bool Asura_GUIMenu_Menu_Page::IsRenderToTexture() { return m_bRenderToTexture; }

// match: 0x00FB1D60
inline Asura_RGBA Asura_GUIMenu_Menu_Page::GetClearColour() { return m_xClearColour; }

// match: 0x00FB6230
inline unsigned int Asura_GUIMenu_Menu_Page::GetActiveWidgetHash() const { return m_uHashActiveWidget; }
// match: 0x00FB8980
inline int Asura_GUIMenu_Menu_Page::CompareMenuPagePriorities(Asura_GUIMenu_Menu_Page *pxOne, Asura_GUIMenu_Menu_Page *pxTwo)
{
    return ComparePriorities(pxOne->GetDisplayPriority(), pxTwo->GetDisplayPriority());
}
// match: 0x00FB8B00
inline Asura_GUIMenu_Menu_Page::DisplayPriority Asura_GUIMenu_Menu_Page::GetMinRenderPriority() { return s_eMinRenderPriority; }
// match: 0x00FBC080
inline bool Asura_GUIMenu_Menu_Page::GetAllowedFocus() { return m_bAllowedFocus; }
