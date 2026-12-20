#pragma once

#include "GUIMenu/Asura_GUIMenu_Widget_Base.h"
#include "GUIMenu/Asura_GUIMenu_CommandConsole.h"
#include "GUIMenu/Asura_GUIMenu_CommandManager.h"
#include "Rendering/asura_colour.h"
#include "Core/Asura_String.h"

class Asura_GUIMenu_Element_Text;
class Asura_GUIMenu_Element_Image;
class Asura_GUIMenu_Element_Path;

// vtable: 0x01972490
class Asura_GUIMenu_Widget_TextListBox : public Asura_GUIMenu_Widget_Base {
    enum Asura_GUIMenu_Inherit_Flag_Widget_ListBox_Type_Deprecated {
        ASURA_GUIMENU_WIDGET_TEXTLISTBOX_LOCAL_FLAG_WIDTH_DEP = 65536,
        ASURA_GUIMENU_WIDGET_TEXTLISTBOX_LOCAL_FLAG_HEIGHT_DEP = 131072,
        ASURA_GUIMENU_WIDGET_TEXTLISTBOX_LOCAL_FLAG_MAX_ALLOWED_ENTRIES_DEP = 262144,
        ASURA_GUIMENU_WIDGET_TEXTLISTBOX_LOCAL_FLAG_MAX_DISPLAY_ENTRIES_DEP = 524288,
        ASURA_GUIMENU_WIDGET_TEXTLISTBOX_LOCAL_FLAG_RENDER_FLAGS_DEP = 1048576,
        ASURA_GUIMENU_WIDGET_TEXTLISTBOX_LOCAL_FLAG_FLASH_DETAILS_DEP = 2097152,
        ASURA_GUIMENU_WIDGET_TEXTLISTBOX_LOCAL_FLAG_CONTROL_REPEAT_DEP = 4194304,
        ASURA_GUIMENU_WIDGET_TEXTLISTBOX_LOCAL_FLAG_FONT_DEP = 8388608,
        ASURA_GUIMENU_WIDGET_TEXTLISTBOX_LOCAL_FLAG_POPULATION_FUNCTION_DEP = 16777216,
        ASURA_GUIMENU_WIDGET_TEXTLISTBOX_LOCAL_FLAG_COMMAND_MANAGER_DEP = 33554432,
        ASURA_GUIMENU_WIDGET_TEXTLISTBOX_INHERIT_FLAG_MAX_DEP = (-2147483647 - 1),
    };
public:
    Asura_GUIMenu_Widget_TextListBox();
    virtual ~Asura_GUIMenu_Widget_TextListBox();
    virtual void Update(float fElapsedTime);
    virtual void Render(unsigned int uFlags);
    virtual void Copy(const Asura_GUIMenu_Root *pxCopy);
    virtual void Resize(const Asura_Bounding_Rectangle &rxBounds);
    virtual unsigned int ProcessInputActivity(const Asura_GUIMenu_Input &rxInput);
    virtual Asura_GUIMenu_Widget_Base *FindSelectableWidgetAtPos(const Asura_Vector_2 &rxPos);
    virtual Asura_GUIMenu_Root *GetResizeChild(const unsigned int uIndex);
    virtual unsigned int GetResizeChildCount() const;
    virtual bool OnInit(const Asura_Message_GUIMenu_Notify *pxNotify);
    virtual bool OnDeInit(const Asura_Message_GUIMenu_Notify *pxNotify);
    virtual bool OnDataChange(const Asura_Message_GUIMenu_Notify *pxNotify);
    virtual bool OnDataRequest(const Asura_Message_GUIMenu_Notify *pxNotify);
    virtual bool OnClicked(const Asura_Message_GUIMenu_Notify *pxNotify);
    virtual bool OnRollIn(const Asura_Message_GUIMenu_Notify *pxNotify);
    virtual bool OnRollOut(const Asura_Message_GUIMenu_Notify *pxNotify);
    virtual bool OnEnable(const Asura_Message_GUIMenu_Notify *pxNotify);
    unsigned int GetSelectedIndex() const;
    unsigned int *GetSelectedIndexPtr();
    void SetSelectedIndex(unsigned int uIndex, bool bNotify);
    void SetMaxAllowedEntries(unsigned int uMaxAllowed);
    unsigned int GetMaxAllowedEntries() const;
    void SetMaxDisplayedEntries(unsigned int uMaxDisplayed);
    unsigned int GetMaxDisplayedEntries() const;
    // match: 0x00FEF3A0
    void SetEntryHeight(float fHeight) { m_fEntryGapY = fHeight; }
    float GetEntryHeight();
    virtual void FocusOnSelected(); // vtable +0xD8
    virtual void SetUnscaledLocalBounds(const Asura_Bounding_Rectangle &rxBounds);
    void SetFontByName(const Asura_String &rxFontName);
    void SetFontByName(const char *pszFontName);
    const Asura_String GetFontName() const;
    // match: 0x00FECE70
    void SetFontScale(const float fScale) { m_fFontScale = fScale; }
    // match: 0x00FECEC0
    float GetFontScale() const { return m_fFontScale; }
    bool GetTextRenderFlag(unsigned int uFlag) const;
    void SetTextRenderFlag(unsigned int uFlag, bool bValue);
    unsigned int GetTextRenderFlags() const;
    // match: 0x00FECF00
    void SetTextRenderFlags(unsigned int uFlags) { m_uTextRenderFlags = uFlags; }
    // match: 0x00FECF50
    float GetTextScrollRate() const { return m_fTextScrollRate; }
    // match: 0x00FECF90
    void SetTextScrollRate(float fScrollRate) { m_fTextScrollRate = fScrollRate; }
    const Asura_GUIMenu_Element_Image *GetDecImage() const;
    void SetDecImage(Asura_GUIMenu_Element_Image *pxImage);
    const Asura_GUIMenu_Element_Image *GetIncImage() const;
    void SetIncImage(Asura_GUIMenu_Element_Image *pxImage);
    const Asura_GUIMenu_Element_Path *GetScrollBar() const;
    void SetScrollBar(Asura_GUIMenu_Element_Path *pxScrollBar);
    const Asura_RGBA GetFlashColour() const;
    void SetFlashColour(float fR, float fG, float fB, float fA);
    void SetFlashColour(unsigned int uColour);
    void SetFlashTime(float fTime);
    float GetFlashTime() const;
    // match: 0x00FEEA20
    unsigned int GetEntryCount() const { return m_uEntryCount; }
    void StartDecrementFlash();
    void StartIncrementFlash();
    // match: 0x00FECFE0
    float GetInitialControlRepeatDelay() const { return m_fInitialRepeatDelay; }
    // match: 0x00FED020
    void SetInitialControlRepeatDelay(float fDelay) { m_fInitialRepeatDelay = fDelay; }
    // match: 0x00FED070
    float GetSecondaryControlRepeatDelay() const { return m_fSecondaryRepeatDelay; }
    // match: 0x00FED0B0
    void SetSecondaryControlRepeatDelay(float fDelay) { m_fSecondaryRepeatDelay = fDelay; }
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &rxStream, Asura_GUIMenu_Root *pxParent, unsigned int uVersion);
    virtual bool RemoveFromThisContainer(Asura_GUIMenu_Root *pxChild);
protected:
    virtual void SetupDefaultElements();
    void AddTextElement(const wchar_t *pwszText);
    static void AddTextElementCallback(const wchar_t *pwszText);
    void ClearAllEntries();
    void UpdateEntryObjectBounds();
    void CheckAndClipObjectBounds(const Asura_Bounding_Rectangle &rxBounds, Asura_Bounding_Rectangle &rxClippedBounds);
private:
    void AllocateEntryList(unsigned int uMaxAllowed, unsigned int uMaxDisplayed);
    void DeAllocateEntryList();
    void UpdateIcons();
    void UpdateFlashingElements();
    bool HandleInputAutoRepeat(bool bActive);
    /* 0x00FC */ float m_fElapsedTime;
    /* 0x0100 */ unsigned int m_uButtonRepeatPhase;
    /* 0x0104 */ float m_fCurrentRepeatDelay;
    /* 0x0108 */ float m_fInitialRepeatDelay;
    /* 0x010C */ float m_fSecondaryRepeatDelay;
    /* 0x0110 */ Asura_GUIMenu_Element_Text *m_pxEntries;
    /* 0x0114 */ Asura_Bounding_Rectangle *m_pxBoundingRects;
    /* 0x0118 */ Asura_GUIMenu_Element_Image *m_pxDecImage;
    /* 0x011C */ Asura_GUIMenu_Element_Image *m_pxIncImage;
    /* 0x0120 */ Asura_GUIMenu_Element_Path *m_pxScrollBar;
    /* 0x0124 */ bool m_bDragging;
    /* 0x0128 */ Asura_RGBA m_xFlashColour;
    /* 0x0138 */ float m_fDecFlashTimerCountdown;
    /* 0x013C */ float m_fIncFlashTimerCountdown;
    /* 0x0140 */ float m_fFlashTimerStartVal;
    /* 0x0144 */ unsigned int m_uEntryCount;
    /* 0x0148 */ unsigned int m_uSelectedIndex;
    /* 0x014C */ unsigned int m_uOldSelectedIndex;
    /* 0x0150 */ float m_fDisplayListOffsetY;
    /* 0x0154 */ float m_fDisplayTargetOffsetY;
    /* 0x0158 */ float m_fMoveDir;
    /* 0x015C */ unsigned int m_uMaxAllowedEntries;
    /* 0x0160 */ unsigned int m_uMaxDisplayedEntries;
    /* 0x0164 */ float m_fEntryGapY;
    /* 0x0168 */ Asura_String m_xFontName;
    /* 0x0174 */ float m_fFontScale;
    /* 0x0178 */ float m_fTextScrollRate;
    /* 0x017C */ unsigned int m_uTextRenderFlags;
    /* 0x0180 */ bool m_bDirtyRect;
    /* 0x0181 */ bool m_bFadeUp;
    /* 0x0184 */ float m_fFadeAmount;
    /* 0x0188 */ Asura_GUIMenu_ConsoleVar m_xInitValueVar;
    /* 0x01A8 */ Asura_GUIMenu_ButtonSettings_Manager m_xCommandManager;
    /* 0x01B0 */ Asura_GUIMenu_ConsoleCmd m_xPopulationFunction;
    static Asura_GUIMenu_Widget_TextListBox *s_pxThis;
    typedef Asura_GUIMenu_Widget_Base PARENT;
};
