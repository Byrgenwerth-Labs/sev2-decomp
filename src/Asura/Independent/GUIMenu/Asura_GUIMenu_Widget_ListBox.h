#pragma once

#include "Collections/Asura_Collection_Vector.h"
#include "Collections/Deprecated/Asura_HashTree.h"
#include "GUIMenu/Asura_GUIMenu_Animator.h"
#include "GUIMenu/Asura_GUIMenu_CommandConsole.h"
#include "GUIMenu/Asura_GUIMenu_CommandManager.h"
#include "GUIMenu/Asura_GUIMenu_Widget_Base.h"
#include "Rendering/asura_colour.h"
#include "GUIMenu/Asura_GUIMenu_Element_Base.h"
class Asura_Bounding_Rectangle;
class Asura_Chunk_Stream;
class Asura_GUIMenu_Element_Base;
class Asura_GUIMenu_Element_Image;
class Asura_GUIMenu_Element_Path;
class Asura_GUIMenu_ImageDesc;
class Asura_GUIMenu_Input;
class Asura_GUIMenu_Root;
class Asura_GUIMenu_Widget_ListBox;
struct Asura_Message_GUIMenu_Notify;
class Asura_String;
class Asura_Vector_2;
class Asura_GUIMenu_Element_Text;
class Asura_GUIMenu_Element_Animation;













































































































// vtable: 0x019706E0
class Asura_GUIMenu_Widget_ListBoxEntry : public Asura_GUIMenu_Widget_Base {
    typedef Asura_GUIMenu_Widget_Base PARENT;
public:
    Asura_GUIMenu_Widget_ListBoxEntry();
    virtual ~Asura_GUIMenu_Widget_ListBoxEntry();
    virtual bool AddToThisContainer(Asura_GUIMenu_Root *pxObject);
    virtual bool RemoveFromThisContainer(Asura_GUIMenu_Root *pxObject);
    virtual void ChildIDChanged(unsigned int uOldID, unsigned int uNewID);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_GUIMenu_Root *pxParentObject, unsigned int uChunkVersion);
    virtual Asura_GUIMenu_Root *GetParentObjectForIDGeneration() const;


    // match: 0x00FD0090
    virtual bool OnDeInit(const Asura_Message_GUIMenu_Notify *pxMessage) { return false; }
    bool IsEntryTemplate() const;
    bool IsDefaultEntryTemplate() const;
    bool PopulateElements(unsigned int uEntry, const Asura_GUIMenu_Widget_ListBoxEntry &xTemplate);
    void SetParentListBox(Asura_GUIMenu_Widget_ListBox *pxParent);

    // match: 0x00FD0E10
    bool HasDataChanged() const { return m_bDataChanged; }
    static void AddTextElementCallback(const wchar_t *wszPopulationData);
    void AddTextElement(const wchar_t *pwszTextString);
    static void AddImageElementOldCallback(const wchar_t *wszPopulationData);
    static void AddImageElementCallback(const Asura_GUIMenu_ImageDesc &xImageDesc);
    void AddImageElement(const Asura_GUIMenu_ImageDesc &xImageDesc);
    static void AddAnimElementCallback(const wchar_t *wszPopulationData);
    void AddAnimElement(const wchar_t *pwszAnimString);
    virtual bool ShouldUpdateDisplayArea() const;
    virtual const Asura_Bounding_Rectangle &CalculateDisplayArea();
    virtual bool GetCropRectForChildren(Asura_Bounding_Rectangle &xBounds) const;
protected:
    static void VisibilityCallback(const wchar_t *wszOutput);










    // match: 0x00FD00D0
    virtual void SetupDefaultElements() { }
    bool ShouldUsePopulationFunction(const Asura_GUIMenu_ConsoleCmd *pxPopFunction) const;
    Asura_GUIMenu_ConsoleCmd *GetPopulationFunctionForItem(unsigned int uItem) const;
    Asura_GUIMenu_Element_Base *GetElementToPopulate(Asura_GUIMenu_Element_Base *pxTemplateElement);
    Asura_GUIMenu_ConsoleCmd *GetVisibilityFunctionForItem(unsigned int uItem) const;
    bool IsDifferent(const wchar_t *pwszTextString) const;
    bool IsDifferent(const unsigned int uSkinID, const unsigned int uAnimID, const unsigned int uAnimFlags) const;
    bool IsDifferent(const Asura_GUIMenu_ImageDesc &xImageDesc) const;
    /* 0x00FC */ Asura_GUIMenu_Widget_ListBox *m_pxParentListBox;
    /* 0x0100 */ Asura_Bounding_Rectangle m_xDisplayAreaInPixels;
    /* 0x0110 */ bool m_bDataChanged;
    static Asura_GUIMenu_Widget_ListBoxEntry *s_pxPopulationEntry;
    static const Asura_GUIMenu_Widget_ListBoxEntry *s_pxPopulationTemplate;
    static unsigned int s_uPopulationItem;
    static bool s_bVisibileFromCallback;
};






























// vtable: 0x01970A78
class Asura_GUIMenu_Widget_ListBox : public Asura_GUIMenu_Widget_Base {
public:
    enum Asura_GUIMenu_Inherit_Flag_Widget_ListBox_Type_Deprecated {
        ASURA_GUIMENU_WIDGET_LISTBOX_LOCAL_FLAG_WIDTH_DEP = 65536,
        ASURA_GUIMENU_WIDGET_LISTBOX_LOCAL_FLAG_HEIGHT_DEP = 131072,
        ASURA_GUIMENU_WIDGET_LISTBOX_LOCAL_FLAG_MAX_ALLOWED_ENTRIES_DEP = 262144,
        ASURA_GUIMENU_WIDGET_LISTBOX_LOCAL_FLAG_MAX_DISPLAY_ENTRIES_DEP = 524288,
        ASURA_GUIMENU_WIDGET_LISTBOX_LOCAL_FLAG_CONTROL_REPEAT_DEP = 4194304,
        ASURA_GUIMENU_WIDGET_LISTBOX_LOCAL_FLAG_FLASH_DETAILS_DEP = 8388608,
        ASURA_GUIMENU_WIDGET_LISTBOX_LOCAL_FLAG_OFFSET_VECTOR_DEP = 16777216,
    };
    typedef Asura_GUIMenu_Widget_Base PARENT;
    Asura_GUIMenu_Widget_ListBox();
    virtual ~Asura_GUIMenu_Widget_ListBox();
    virtual void Update(float fElapsedTime);
    virtual void Render(unsigned int uState);
    virtual void Copy(const Asura_GUIMenu_Root *pxSource);
    virtual unsigned int ProcessInputActivity(const Asura_GUIMenu_Input &xInput);
    virtual void SetUnscaledLocalBounds(const Asura_Bounding_Rectangle &xBounds);
    virtual Asura_GUIMenu_Widget_Base *FindSelectableWidgetAtPos(const Asura_Vector_2 &xPos);
    virtual Asura_GUIMenu_Root *GetResizeChild(const unsigned int u);
    virtual unsigned int GetResizeChildCount() const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_GUIMenu_Root *pxParentObject, unsigned int uChunkVersion);
    virtual bool OnInit(const Asura_Message_GUIMenu_Notify *pxMessage);
    virtual bool OnDeInit(const Asura_Message_GUIMenu_Notify *pxMessage);
    virtual bool OnDataChange(const Asura_Message_GUIMenu_Notify *pxMessage);
    virtual bool OnDataRequest(const Asura_Message_GUIMenu_Notify *pxMessage);
    virtual bool OnClicked(const Asura_Message_GUIMenu_Notify *pxMessage);
    virtual bool OnRollIn(const Asura_Message_GUIMenu_Notify *pxMessage);
    virtual bool OnRollOut(const Asura_Message_GUIMenu_Notify *pxMessage);
    virtual bool OnEnable(const Asura_Message_GUIMenu_Notify *pxMessage);
    virtual void SetName(const Asura_String &xName);
    virtual void SetName(const char *szName);
    void FocusOnSelected(bool bUpdateImmediately);
    Asura_GUIMenu_ConsoleCmd *AddPopulationFunction(unsigned int uItem);
    void RemovePopulationFunction(unsigned int uItem);
    void RemapPopulationFunction(unsigned int uOldID, unsigned int uNewID);
    Asura_GUIMenu_ConsoleCmd *AddVisibilityFunction(unsigned int uItem);
    void RemoveVisibilityFunction(unsigned int uItem);
    void RemapVisibilityFunction(unsigned int uOldID, unsigned int uNewID);



    // match: 0x00FD95B0
    const Asura_GUIMenu_Widget_ListBoxEntry *GetDefaultEntryTemplate() const { return *m_xEntryTemplates.GetFront(); }
    Asura_GUIMenu_Widget_ListBoxEntry *GetDefaultEntryTemplate() { return *m_xEntryTemplates.GetFront(); } // match: 0x00FB4250
    // match: 0x00FD4630
    const Asura_GUIMenu_Widget_ListBoxEntry *GetEntryTemplate(unsigned int uTemplateIndex) const { return m_xEntryTemplates[uTemplateIndex]; }
    // match: 0x00FD0220
    Asura_GUIMenu_Widget_ListBoxEntry *GetEntryTemplate(unsigned int uTemplateIndex) { return m_xEntryTemplates[uTemplateIndex]; }  // pdbx: line 274
    unsigned int GetNumEntryTemplates() const { return m_xEntryTemplates.GetSize(); } // match: 0x00FD0280
    const Asura_GUIMenu_Widget_ListBoxEntry *GetEntryTemplateFromEntryIndex(unsigned int uEntry) const;
    unsigned int GetEntryTemplateIndexFromEntryIndex(unsigned int uEntry) const;
    const Asura_GUIMenu_Widget_ListBoxEntry *GetEntryTemplateFromEntryIndex_Cached(unsigned int uEntry) const;
    unsigned int *GetSelectedIndexPtr();



    // match: 0x00FC8470
    unsigned int GetSelectedIndex() const { return m_uSelectedIndex; }
    unsigned int GetMaxAllowedEntries() const;
    const Asura_Vector_2 &GetOffsetVector() const;
    unsigned int GetEntryCount() const;
    float GetEntryOffset() const;
    float GetDisplayOffset() const;
    float GetMaxListOffset() const;
    float GetInitialControlRepeatDelay();
    float GetSecondaryControlRepeatDelay();
    Asura_GUIMenu_ConsoleCmd *GetPopulationFunctionForItem(unsigned int uItem); Asura_GUIMenu_ConsoleCmd *GetVisibilityFunctionForItem(unsigned int uItem);
    // match: 0x00FD5DE0
    float GetListEntrySpacing() const { return m_fListEntrySpacing; }
    bool IsSingleItemListBox() const;

    // match: 0x00FD2630
    bool GetTextEffectsOnFirstEntryOnly() { return m_bTextEffectsOnFirstEntryOnly; }
    // match: 0x00FD52F0
    bool HasDataChanged() const { return m_bEntryDataChanged || m_bDirtyRect || m_uEntryCountLastFrame != m_uEntryCount; }
    void SetSelectedIndex(unsigned int uSelected);
    void SetMaxAllowedEntries(unsigned int uMaxEntries);
    void SetOffsetVector(const Asura_Vector_2 &xOffsetVector);
    void UpdateEntryOffset();
    void SetBounds(const Asura_Bounding_Rectangle &);
    void SetInitialControlRepeatDelay(float);
    void SetSecondaryControlRepeatDelay(float);
    void SetListEntrySpacing(float fSpacing);
    const Asura_GUIMenu_Element_Image *GetDecImage() const;
    const Asura_GUIMenu_Element_Image *GetIncImage() const;
    const Asura_GUIMenu_Element_Path *GetScrollBar() const;


    // match: 0x00FC89C0
    void ShouldUpdateConsoleVar(bool bUpdate) { m_bUpdateConsoleVar = bUpdate; }
    // match: 0x00FC84B0
    void SetDropDown(bool bDropDown) { m_bDropDown = bDropDown; }  // pdbx: line 318
    void SetDecImage(Asura_GUIMenu_Element_Image *pxDecImage); void SetIncImage(Asura_GUIMenu_Element_Image *pxIncImage); void SetScrollBar(Asura_GUIMenu_Element_Path *pxScrollBar);
    // match: 0x00FD4150
    const Asura_RGBA GetFlashColour() const { return m_xFlashColour; }  // pdbx: line 323
    // match: 0x00FD65B0
    float GetFlashTime() const { return m_fFlashTimerStartVal; }
    // match: 0x00FD5E20
    void SetFlashColour(Asura_RGBA xColour) { m_xFlashColour = xColour; }
    // match: 0x00FD5E80
    void SetFlashTime(float fFlashTime) { m_fFlashTimerStartVal = fFlashTime; }  // pdbx: line 327
    void StartDecrementFlash();
    void StartIncrementFlash();











    // match: 0x00FACDC0
    void SetCarousel(bool bCarousel) { m_bCarousel = bCarousel; }
    bool GetCarousel() const;
    virtual bool RemoveFromThisContainer(Asura_GUIMenu_Root *pxObject);
    virtual const Asura_Bounding_Rectangle &CalculateDisplayArea();

    // match: 0x00FD5ED0
    void SetEntryDisplayAreaPadding(const Asura_Vector_2 &xPadding) { m_xEntryDisplayAreaPaddingPixels = xPadding; }  // pdbx: line 350
    // match: 0x00FD1C90
    const Asura_Vector_2 &GetEntryDisplayAreaPadding() const { return m_xEntryDisplayAreaPaddingPixels; }
    // match: 0x00FD5F30
    void SetListDisplayAreaPadding(const Asura_Vector_2 &xPadding) { m_xListDisplayAreaPaddingPixels = xPadding; }
    // match: 0x00FD5BB0
    const Asura_Vector_2 &GetListDisplayAreaPadding() const { return m_xListDisplayAreaPaddingPixels; }  // pdbx: line 354
    virtual void ProcessTriggerEvent(Asura_GUIMenu_Trigger::Event_Type eEvent, bool bPassToChildren);
    void FixForScrollbar();

    // match: 0x00FC8500
    bool IsDraggingScrollbar() { return m_bDragging; }
    // match: 0x00FC8540
    Asura_GUIMenu_ConsoleVar *GetCurrentValueVar() { return &m_xCurrentValueVar; }
    typedef bool (__cdecl *EntryEnabledCallback)(int);
    void SetEntryEnabledCallback(bool (__cdecl *)(int));
    void ClearEntryEnabledCallback();




    // match: 0x00FD41B0
    bool IsEntryEnabled(int iIndex) const {
        return m_pfnEntryEnabledCallback ? m_pfnEntryEnabledCallback(iIndex) : true;
    }
    virtual float GetTriggerAnimationDuration(Asura_GUIMenu_Trigger::Event_Type eEventType) const;
protected:
    static void ShouldUpdateCallback(const wchar_t *wszOutput);
    static void EntryTemplateCallback(const wchar_t *wszOutput);
    static bool s_bShouldUpdate;
    static unsigned int s_uEntryTemplateCallbackResult;





    // match: 0x00FD33F0
    virtual void SetupDefaultElements() { }
    void ClearAllEntries();
    void AllocateEntryList(unsigned int uNewListSize);
    void DeallocateEntryList();
    void DeallocateEntryTemplates();
    bool HandleInputAutoRepeat(bool bHeldValue);
    void UpdateEntryPositions();
    void UpdateIcons();
    void UpdateFlashingElements();
    float CalculateElementOffset(unsigned int uElement) const;
    float GetElementSize(unsigned int uElement) const;
    void UpdateDisplayScrollOffset();
    bool CacheEntryTemplateIndices();
    bool ValidateIndex(bool bDec);
    /* 0x00FC */ float m_fElapsedTime;
    /* 0x0100 */ unsigned int m_uButtonRepeatPhase;
    /* 0x0104 */ float m_fCurrentRepeatDelay;
    /* 0x0108 */ float m_fInitialRepeatDelay;
    /* 0x010C */ float m_fSecondaryRepeatDelay;
    /* 0x0110 */ Asura_Collection_Vector<Asura_GUIMenu_Widget_ListBoxEntry *> m_xEntryTemplates;
    /* 0x0120 */ Asura_Collection_Vector<unsigned char> m_xEntryTemplateIndices;
    /* 0x0130 */ Asura_GUIMenu_Widget_ListBoxEntry *m_pxEntries;
    /* 0x0134 */ unsigned int m_uEntryCount;
    /* 0x0138 */ unsigned int m_uEntryCountLastFrame;
    /* 0x013C */ Asura_GUIMenu_Element_Image *m_pxDecImage;
    /* 0x0140 */ Asura_GUIMenu_Element_Image *m_pxIncImage;
    /* 0x0144 */ Asura_GUIMenu_Element_Path *m_pxScrollBar;
    /* 0x0148 */ bool m_bDragging;
    /* 0x014C */ float m_fDragDelta;
    /* 0x0150 */ Asura_RGBA m_xFlashColour;
    /* 0x0160 */ float m_fDecFlashTimerCountdown;
    /* 0x0164 */ float m_fIncFlashTimerCountdown;
    /* 0x0168 */ float m_fFlashTimerStartVal;
    /* 0x016C */ unsigned int m_uSelectedIndex;
    /* 0x0170 */ float m_fDisplayListOffset;
    /* 0x0174 */ float m_fPreDragDisplayOffset;
    /* 0x0178 */ float m_fPostDragVelocity;
    /* 0x017C */ float m_fDisplayTargetOffset;
    /* 0x0180 */ float m_fDisplayScrollOffset;
    /* 0x0184 */ float m_fMoveDir;
    /* 0x0188 */ unsigned int m_uMaxAllowedEntries;
    /* 0x018C */ float m_fEntryOffset;
    /* 0x0190 */ float m_fBoxSizeAgainstOffset;
    /* 0x0194 */ float m_fListEntrySpacing;
    /* 0x0198 */ bool m_bEntryDataChanged;
    /* 0x0199 */ bool m_bDirtyRect;
    /* 0x019A */ bool m_bDropDown;
    /* 0x019B */ bool m_bUpdateConsoleVar;
    union {
        /* 0x019C */ unsigned int m_uListBoxFlags;
        struct {
            /* 0x019C:0 */ unsigned int m_bLoopSelection : 1;
            /* 0x019C:1 */ unsigned int m_bCarousel : 1;
            /* 0x019C:2 */ unsigned int m_bAllowSubScroll : 1;
            /* 0x019C:3 */ unsigned int m_bIgnore1 : 1;
            /* 0x019C:4 */ unsigned int m_bIgnore2 : 1;
            /* 0x019C:5 */ unsigned int m_bUpdateEveryFrame : 1;
            /* 0x019C:6 */ unsigned int m_bOverrideCarouselOffset : 1;
            /* 0x019C:7 */ unsigned int m_uUnsedBits : 25;
        };
    };
    /* 0x01A0 */ unsigned int m_uCarouselOffsetOverride;
    /* 0x01A4 */ Asura_Bounding_Rectangle m_xDisplayAreaInPixels;
    /* 0x01B4 */ Asura_Vector_2 m_xEntryDisplayAreaPaddingPixels;
    /* 0x01BC */ Asura_Vector_2 m_xListDisplayAreaPaddingPixels;
    /* 0x01C4 */ Asura_Vector_2 m_xOffsetVector;
    /* 0x01CC */ bool m_bTextEffectsOnFirstEntryOnly;
    /* 0x01D0 */ Asura_GUIMenu_ConsoleVar m_xInitValueVar;
    /* 0x01F0 */ Asura_GUIMenu_ConsoleVar m_xCurrentValueVar;
    /* 0x0210 */ Asura_GUIMenu_ConsoleVar m_xProjectSpecificOffset;
    /* 0x0230 */ Asura_GUIMenu_ButtonSettings_Manager m_xCommandManager;
    /* 0x0238 */ Asura_TemplateHashTree<Asura_GUIMenu_ConsoleCmd> m_xPopulationFunctionTree;
    /* 0x0258 */ Asura_TemplateHashTree<Asura_GUIMenu_ConsoleCmd> m_xVisibilityFunctionTree;
    /* 0x0278 */ Asura_GUIMenu_ConsoleCmd m_xTemplateLookupFunction;
    /* 0x0294 */ Asura_GUIMenu_ConsoleCmd m_xSelectedTemplateLookupFunction;
    /* 0x02B0 */ Asura_GUIMenu_ConsoleCmd m_xAllowUpdateCommand;
    /* 0x02CC */ bool m_bUpdatedAtLeastOnce;
    /* 0x02CD */ bool m_bHasDragged;
    /* 0x02D0 */ bool (__cdecl *m_pfnEntryEnabledCallback)(int);
};
