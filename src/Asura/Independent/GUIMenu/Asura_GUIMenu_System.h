#pragma once

#include "Core/Asura_Graph.h"
#include "Core/Asura_StringBuffer.h"
#include "Core/Asura_Time_System.h"
#include "Core/Asura_Timers.h"
#include "GUIMenu/Asura_GUIMenu_Animator.h"
#include "GUIMenu/Asura_GUIMenu_CommandConsole.h"
#include "GUIMenu/Asura_GUIMenu_Includes.h"
#include "GUIMenu/Asura_GUIMenu_Modifier.h"
#include "GUIMenu/Asura_GUIMenu_Root.h"
#include "GUIMenu/Asura_GUIMenu_Widget_Base.h"
#include "Input/Asura_ControlMap.h"
#include "Input/Asura_ControlMapping.h"
#include "Input/Asura_Input.h"
#include "Interface/Asura_CommandConsole.h"
#include "Interface/Asura_Cursor.h"
#include "Network/Asura_Message.h"
#include "Network/Asura_Network.h"

#define ASURA_GUIMENU_MAX_MENU_PAGES 160

class Asura_Bounding_Rectangle;
class Asura_ControlMap;
class Asura_GUIMenu_Element_Text;
class Asura_GUIMenu_Menu_Page;
struct Asura_GUIMenu_Menu_Widget_Match;
class Asura_GUIMenu_Root;
class Asura_GUIMenu_Widget_Base;
template <typename T> class Asura_LinkList;
class Asura_Mempool;
struct Asura_Message_GUIMenu_Notify;
class Asura_RGBA;
class Asura_String;
template <typename T> class Asura_TemplateHashTree;
class Asura_Vector_2;

// guess: Asura_GUIMenu_Action_BitShift: read by 83 modules; narrowest common header (83 readers)
// pdbx: 0xF0D0, 4 bytes
enum Asura_GUIMenu_Action_BitShift {
    ASURA_GUIMENU_ACTION_BITSHIFT_UP = 0,
    ASURA_GUIMENU_ACTION_BITSHIFT_DOWN = 1,
    ASURA_GUIMENU_ACTION_BITSHIFT_LEFT = 2,
    ASURA_GUIMENU_ACTION_BITSHIFT_RIGHT = 3,
    ASURA_GUIMENU_ACTION_BITSHIFT_ACCEPT = 4,
    ASURA_GUIMENU_ACTION_BITSHIFT_ALT_ACCEPT1 = 5,
    ASURA_GUIMENU_ACTION_BITSHIFT_ALT_ACCEPT2 = 6,
    ASURA_GUIMENU_ACTION_BITSHIFT_ALT_ACCEPT3 = 7,
    ASURA_GUIMENU_ACTION_BITSHIFT_ALT_ACCEPT4 = 8,
    ASURA_GUIMENU_ACTION_BITSHIFT_ALT_ACCEPT5 = 9,
    ASURA_GUIMENU_ACTION_BITSHIFT_ALT_ACCEPT6 = 10,
    ASURA_GUIMENU_ACTION_BITSHIFT_ALT_ACCEPT7 = 11,
    ASURA_GUIMENU_ACTION_BITSHIFT_ALT_ACCEPT8 = 12,
    ASURA_GUIMENU_ACTION_BITSHIFT_ALT_ACCEPT9 = 13,
    ASURA_GUIMENU_ACTION_BITSHIFT_CANCEL = 14,
    ASURA_GUIMENU_ACTION_BITSHIFT_UP_HELD = 15,
    ASURA_GUIMENU_ACTION_BITSHIFT_DOWN_HELD = 16,
    ASURA_GUIMENU_ACTION_BITSHIFT_LEFT_HELD = 17,
    ASURA_GUIMENU_ACTION_BITSHIFT_RIGHT_HELD = 18,
    ASURA_GUIMENU_ACTION_BITSHIFT_ACCEPT_HELD = 19,
    ASURA_GUIMENU_ACTION_BITSHIFT_ALT_ACCEPT1_HELD = 20,
    ASURA_GUIMENU_ACTION_BITSHIFT_ALT_ACCEPT2_HELD = 21,
    ASURA_GUIMENU_ACTION_BITSHIFT_ALT_ACCEPT3_HELD = 22,
    ASURA_GUIMENU_ACTION_BITSHIFT_ALT_ACCEPT4_HELD = 23,
    ASURA_GUIMENU_ACTION_BITSHIFT_ALT_ACCEPT5_HELD = 24,
    ASURA_GUIMENU_ACTION_BITSHIFT_ALT_ACCEPT6_HELD = 25,
    ASURA_GUIMENU_ACTION_BITSHIFT_ALT_ACCEPT7_HELD = 26,
    ASURA_GUIMENU_ACTION_BITSHIFT_ALT_ACCEPT8_HELD = 27,
    ASURA_GUIMENU_ACTION_BITSHIFT_ALT_ACCEPT9_HELD = 28,
    ASURA_GUIMENU_ACTION_BITSHIFT_CANCEL_HELD = 29,
    ASURA_GUIMENU_ACTION_BITSHIFT_CLICK = 30,
    ASURA_GUIMENU_ACTION_BITSHIFT_CLICK_HELD = 31,
};

// pdbx: 0xEFBD, 8 bytes
struct Asura_GUIMenu_Defered_Menu_Link {
    /* 0x0000 */ Asura_GUIMenu_Menu_Page *pxMenuPage;
    /* 0x0004 */ Asura_GUIMenu_Menu_Page *pxWaitForMenuPageToClose;
};
// vtable: 0x0196D668
class Asura_GUIMenu_RenderTargetData {
public:
    Asura_GUIMenu_RenderTargetData();
    // match: 0x00FB0D40
    virtual ~Asura_GUIMenu_RenderTargetData() {} // vtable +0x00
    const Asura_String *GetTextureRTName() const;
    void Shutdown() { Platform_Shutdown(); } // match: 0x00FB1370
    int GetTextureRTIndex() const;
    void SetTextureRTIndex(int);
    void SwitchToUsingRenderTarget() { Platform_SwitchToUsingRenderTarget(); } // match: 0x00FB1B10
    void SwitchToUsingPlaceHolderTexture() { Platform_SwitchToUsingPlaceHolderTexture(); } // match: 0x00FB1E30
    void SetRenderTarget(Asura_RGBA &xClearColour) { Platform_SetRenderTarget(xClearColour); } // match: 0x00FB1B70
    // match: 0x00FB1BE0
    void ResolveRenderTarget() { Platform_ResolveRenderTarget(); }
private:
    virtual void Platform_SwitchToUsingRenderTarget() = 0; // vtable +0x04
    virtual void Platform_SwitchToUsingPlaceHolderTexture() = 0; // vtable +0x08
    virtual void Platform_Shutdown() = 0; // vtable +0x0C
    virtual void Platform_SetRenderTarget(Asura_RGBA &) = 0; // vtable +0x10
    virtual void Platform_ResolveRenderTarget() = 0; // vtable +0x14
    /* 0x0004 */ int m_iTextureRTIndex;
};
// pdbx: 0x247C4, 1 bytes
class Asura_GUIMenu_System {
public:
    enum MenuControls {
        ASURA_GUIMENU_CONTROL_UP = 0,
        ASURA_GUIMENU_CONTROL_DOWN = 1,
        ASURA_GUIMENU_CONTROL_LEFT = 2,
        ASURA_GUIMENU_CONTROL_RIGHT = 3,
        ASURA_GUIMENU_CONTROL_ACCEPT = 4,
        ASURA_GUIMENU_CONTROL_ALT_ACCEPT1 = 5,
        ASURA_GUIMENU_CONTROL_ALT_ACCEPT2 = 6,
        ASURA_GUIMENU_CONTROL_ALT_ACCEPT3 = 7,
        ASURA_GUIMENU_CONTROL_ALT_ACCEPT4 = 8,
        ASURA_GUIMENU_CONTROL_ALT_ACCEPT5 = 9,
        ASURA_GUIMENU_CONTROL_ALT_ACCEPT6 = 10,
        ASURA_GUIMENU_CONTROL_ALT_ACCEPT7 = 11,
        ASURA_GUIMENU_CONTROL_ALT_ACCEPT8 = 12,
        ASURA_GUIMENU_CONTROL_ALT_ACCEPT9 = 13,
        ASURA_GUIMENU_CONTROL_CANCEL = 14,
        ASURA_GUIMENU_CONTROL_UP_HELD = 15,
        ASURA_GUIMENU_CONTROL_DOWN_HELD = 16,
        ASURA_GUIMENU_CONTROL_LEFT_HELD = 17,
        ASURA_GUIMENU_CONTROL_RIGHT_HELD = 18,
        ASURA_GUIMENU_CONTROL_ACCEPT_HELD = 19,
        ASURA_GUIMENU_CONTROL_ALT_ACCEPT1_HELD = 20,
        ASURA_GUIMENU_CONTROL_ALT_ACCEPT2_HELD = 21,
        ASURA_GUIMENU_CONTROL_ALT_ACCEPT3_HELD = 22,
        ASURA_GUIMENU_CONTROL_ALT_ACCEPT4_HELD = 23,
        ASURA_GUIMENU_CONTROL_ALT_ACCEPT5_HELD = 24,
        ASURA_GUIMENU_CONTROL_ALT_ACCEPT6_HELD = 25,
        ASURA_GUIMENU_CONTROL_ALT_ACCEPT7_HELD = 26,
        ASURA_GUIMENU_CONTROL_ALT_ACCEPT8_HELD = 27,
        ASURA_GUIMENU_CONTROL_ALT_ACCEPT9_HELD = 28,
        ASURA_GUIMENU_CONTROL_CANCEL_HELD = 29,
        ASURA_GUIMENU_CONTROL_DVS_ACTIVATE = 30,
        ASURA_GUIMENU_CONTROL_CLICK = 31,
        ASURA_GUIMENU_CONTROL_CLICK_HELD = 32,
        ASURA_GUIMENU_CONTROL_AXIS_H = 33,
        ASURA_GUIMENU_CONTROL_AXIS_V = 34,
        ASURA_GUIMENU_CONTROL_MOUSE_WHEEL_UP = 35,
        ASURA_GUIMENU_CONTROL_MOUSE_WHEEL_DOWN = 36,
        ASURA_GUIMENU_CONTROL_START_DRAG = 37,
        ASURA_GUIMENU_CONTROL_END_DRAG = 38,
        ASURA_GUIMENU_CONTROL_MAX = 39,
    };
    struct RenderUpdatePageData;
    struct SoundEventEntry;
    struct RenderUpdatePageData {
        /* 0x0000 */ Asura_GUIMenu_Menu_Page *m_pxPage;
        /* 0x0004 */ unsigned int m_uActivationCount;
        /* 0x0008 */ bool m_bInitialised;
        /* 0x0009 */ bool m_bAddedAsLayer;
        /* 0x000A */ bool m_bOpened;
        /* 0x000B */ bool m_bClosing;
        /* 0x000C */ Asura_GUIMenu_Menu_Page *m_pxWaitingForPageToClose;
        /* 0x0010 */ bool m_bHasBeenUpdatedAtLeastOnce;
        /* 0x0014 */ unsigned int m_uFrameAdded;
        /* 0x0018 */ unsigned int m_uFrameLastUpdated;
    };
    struct SoundEventEntry {
        /* 0x0000 */ unsigned int m_uSoundEventHashID;
        /* 0x0004 */ int m_iSoundEventHandle;
        /* 0x0008 */ void *m_pOwnerData;
    };
    typedef void __cdecl ProjectCallbackFunction();
    typedef void __cdecl ExternMessageOverrideCallbackFunction(const Asura_Message_GUIMenu_Notify *);
    static void Initialise();
    static void Reset();
    static void ResetRenderTargets();
    static void Shutdown();
    static void AddConsoleCmdsAndVars();
    static void Update();
    static void Render();
    static void RenderToTarget();
    static void RenderGUI(bool bRenderingToTexture);
    static void RenderWidescreenBars();
    static void EndFrame();
    static void Platform_RenderSafetyBorder();
    static Asura_GUIMenu_Root *Create(unsigned int uType, const Asura_Bounding_Rectangle &xRect, bool bAddToList);
    static Asura_GUIMenu_Element_Text *CreateTextElementArray(unsigned int uCount);
    static void IgnoreControlsThisUpdate() { s_bShouldUpdateControls = false; } // match: 0x00FB5BA0
    static void RegisterControlEntry(unsigned int uControllerIndex, Asura_GUIMenu_System::MenuControls eControl, int iKeyID, Asura_ControlMapping::KeyHoldType eHoldType, char *pcName);
    static void RegisterExternalMessageCallback(void (__cdecl *pfCallback)(const Asura_Message_GUIMenu_Notify *));
    static Asura_GUIMenu_Root *CreateTextElement(const wchar_t *pwszText, const Asura_String &xFontName, const Asura_Bounding_Rectangle &xRect, const Asura_RGBA *pxColour);
    static Asura_GUIMenu_Root *CreateTextElement(const Asura_String &xText, const Asura_String &xFontName, const Asura_Bounding_Rectangle &xRect, const Asura_RGBA *pxColour);
    static void SendMessageA(const Asura_Message_GUIMenu_Notify *pxMessage);
    static Asura_GUIMenu_Root *CreateStatusTextElement(const Asura_String &xFontName, const Asura_Bounding_Rectangle &xRect, const Asura_RGBA *pxColour);
    static Asura_GUIMenu_Root *CreateImageElement(const Asura_String &xTexture, const Asura_Bounding_Rectangle &xRect, const Asura_RGBA *pxColour);
    static Asura_GUIMenu_Root *CreatePathElement(const Asura_Vector_2 *pxPointArray, unsigned int uPointCount, const Asura_RGBA *pxColour);
    static Asura_GUIMenu_Root *CreateMenuPage(const Asura_String &xMenuName, float fPosX, float fPosY, float fWidth, float fHeight);
    static Asura_GUIMenu_Root *CreateMenuPage(const Asura_String &xMenuName, const Asura_Bounding_Rectangle &xBoundingRect);
    static bool DestroyMenuPage(unsigned int uMenuPageID, bool bForceDelete);
    static bool DestroyMenuPage(Asura_GUIMenu_Menu_Page *pxMenuPage, bool bForceDelete);
    static void DestroyAllMenuPages();
    static bool AddToMenuList(Asura_GUIMenu_Menu_Page *pxMenu);
    static Asura_GUIMenu_Menu_Page *GetMenuPageByIndex(unsigned int uIndex);
    static Asura_GUIMenu_Menu_Page *GetMenuPageByID(unsigned int uHashID);
    static bool RemoveFromMenuList(Asura_GUIMenu_Menu_Page *pxMenuPage);
    // match: 0x00F590B0
    static unsigned int GetCurrentMenuListCount() { return s_uMenuPageCount; }
    static Asura_GUIMenu_Root *FindRootObjectByID(unsigned int uHashID);
    static Asura_GUIMenu_Widget_Base *FindWidgetObjectByID(unsigned int uHashID);
    static Asura_GUIMenu_Menu_Page *FindParentMenuOfObjectID(unsigned int uHashID);
    static Asura_GUIMenu_Root *FindRootObjectOnMenuPage(unsigned int uMenuPageHashID, unsigned int uObjectHashID);
    static void SetMenuPageActiveByID(unsigned int uHashID, bool bTF);
    static void SetMenuPageActive(int iMenuPageIndex, bool bTF);
    static bool IsMenuPageActive(int iMenuPageIndex);
    static bool IsMenuPageHashActive(unsigned int uHashMenuPageID);
    static bool DoesMenuPageExist(unsigned int uHashID);
    static bool DoesWidgetExistOnMenuPage(unsigned int uHashMenuPageID, unsigned int uHashWidgetID);
    static bool AnyMenuPageHasFocus();
    static int FindExistingMenuPage(const unsigned int uNameHash);
    static int GetFocusedMenuIndex();
    static int SetFocusedMenuByID(unsigned int uHashID);
    static unsigned int GetFocusedMenuHashID();
    static Asura_GUIMenu_Menu_Page *GetFocusedMenu();
    // match: 0x00FC5400
    static void SetPageHandledInputHash(unsigned int uPageHash) { s_uPageHandlingInput = uPageHash; }
    // match: 0x00FC5440
    static unsigned int GetPageHandledInputHash() { return s_uPageHandlingInput; }
    static bool OpenMenuPage(unsigned int uHashMenuPage, float fWidth, float fHeight, bool bGiveControlFocus, bool bSetBackLink);
    static bool OpenMenuPage(unsigned int uHashMenuPage, bool bGiveControlFocus, bool bSetBackLink);
    static bool OpenMenuPageOnWidget(unsigned int uHashMenuPage, unsigned int uHashWidget, bool bGiveControlFocus, bool bSetBackLink);
    static bool CloseMenuPage(unsigned int uHashMenuPage, bool bCloseImmediate);
    static void CloseAllMenuPages(bool bCloseImmediate);
    static bool InitMenuPageData(unsigned int uMenuPageHash, bool bGiveControlFocus);
    static bool DeInitMenuPageData(unsigned int uHashMenuPage);
    static void FlagMenuPageAsCodeDrivenByID(unsigned int uHashID, bool bTF);
    static void FlagMenuPageAsCodeDriven(int iMenuPageIndex, bool bTF);
    static void LoadGenericAudioData();
    static const char *GetGenericAudioDataPath();
    static void LoadMenuText(const char *szFilename, unsigned int uTextPageHash, int iLang, bool bReload);
    static int GetCurrentLanguage();
    static void StartTextInput(unsigned int uID, wchar_t *wszBuffer, unsigned int uBufferMaxChars, unsigned int &uCursorPosition, bool bClear, const wchar_t *wszMessage);
    static bool IsDoingTextInput() { return s_uTextInputID != 0u; } // match: 0x00FB1860
    // match: 0x00FE9970
    static unsigned int GetIDOfTextInputWidget() { return s_uTextInputID; }
    static void EndTextInput(bool bCancelled);
    static void SetActiveWidgetConsoleVar(unsigned int uHash);
    static void SetFocusedPageConsoleVar(unsigned int uHash) { s_iConsoleVar_FocusedPage = uHash; } // match: 0x00FB5BE0
    static void InitTypeInstance(unsigned int uType, Asura_GUIMenu_Root *pxItem, const Asura_Bounding_Rectangle &xRect, bool bAddToList);
    static Asura_GUIMenu_Root *CreateCopy(Asura_GUIMenu_Root *pxDestParent, const Asura_GUIMenu_Root *pxSource, const char *const szDestName);
    static bool SetMenuPageDefaultPos(unsigned int uMenuPageID, Asura_Vector_2 &xPos);
    // match: 0x00FC4DE0
    static unsigned int GetCurrentButtonPresses() { return s_uButtonInput; }
    static void SetControlMapIndexToUse(unsigned int uControllerIndex);
    static unsigned int GetCurrentControlMapIndex();
    // match: 0x016905C0
    static Asura_ControlMap *GetCurrentControlMap() { return (s_uControlMapIndexInUse < Platform_GetNumControlMaps()) ? &s_pxMenuControlMaps[s_uControlMapIndexInUse] : NULL; }
    static void Platform_InitInputMappings();
    static void Platform_ShutdownInputMappings();
    static void Platform_BeginTextInput(const wchar_t *wszMessage, wchar_t *wszBuffer, unsigned int uBufferMaxChars, unsigned int &uCursorPosition, bool bClear);
    static void Platform_UpdateTextInput();
    static void Platform_BeginRender();
    static void Platform_RenderTextInput();
    static void Platform_EndRender();
    static bool Platform_IsTextInputFinished();
    static bool Platform_IsTextInputCancelled();
    static void Platform_EndTextInput();
    static bool Platform_ProcessMenuBackControls(unsigned int uButtonsPressed, unsigned int uButtonsTrapped);
    static bool Platform_InitialiseRenderTarget(const int iTextureRTIndex, unsigned int uWidth, unsigned int uHeight);
    static Asura_GUIMenu_Menu_Widget_Match *FastSearchForWidget(unsigned int uWidgetHash);
    static void AddWidgetToSearchCache(Asura_GUIMenu_Widget_Base *pxWidgetBase, const Asura_GUIMenu_Menu_Page *pxMenuOwner);
    static void AddLoadingWidgetToSearchCache(Asura_GUIMenu_Widget_Base *pxWidgetBase);
    static void ResetFastWidgetLookUpTree();
    static void SetLoadingMenu(const Asura_GUIMenu_Menu_Page *pxLoadingMenu) { s_pxLoadingMenu = pxLoadingMenu; } // match: 0x00F9BC50
    static void RemoveWidgetFromSearchCache(unsigned int uWidgetHash);
    static bool ShouldPause();
    static void SetUseCursor(bool);
    static bool GetUseCursor() { return s_bUseCursor; } // match: 0x00F9A4B0
    static void SetAllowCursorDeselect(bool);
    static bool GetAllowCursorDeselect() { return s_bAllowCursorDeselect; } // match: 0x00F9A4F0
    static void NotifyVideoModeChange();
    static bool ResizeMenuPage(unsigned int uMenuPageID, float fNewWidth, float fNewHeight);
    static void SetAutoMenuSizes(float fWidth, float fHeight);
    static const Asura_Vector_2 &GetAutoMenuSizes() { return s_xAutoMenuSizeDims; } // match: 0x00F9C130
    static void SetAutoMenuOffsets(float fXOffset, float fYOffset);
    static const Asura_Vector_2 &GetAutoMenuOffsets() { return s_xAutoMenuOffsetDims; } // match: 0x00F9C170
    static bool GetAutoMenuSizesSet() { return s_bAutoMenuSizesSet; } // match: 0x00F9C1B0
    static void SetVirtualResolution(float fWidth, float fHeight);
    static const Asura_Vector_2 &GetVirtualResolution();
    static bool HasVirtualResolution();
    static const Asura_Vector_2 &GetVirtualScreenScale();
    static void CalcWidescreenVirtualResolution(float fScreenWidth, float fScreenHeight);
    static Asura_Vector_2 GetAppropriateVirtualResolutionForWidescreen(float fScreenWidth, float fScreenHeight);
    static void SetProjectPostInitialiseCallback(void (__cdecl *const)());
    static void SetProjectPreResetCallback(void (__cdecl *const)());
    static void SetProjectPreShutdownCallback(void (__cdecl *const)());
    static void SetMenuPageOpenCallback(void (__cdecl *)(const char *));
    static void DisableLoadGenericAudioDataDuringInitialisation() { s_bLoadGenericAudioDataDuringInitialisation = false; } // match: 0x014E5890
    static void EnableLoadGenericAudioDataDuringInitialisation();
    // match: 0x00F73BF0
    static float GetFrameTime() { return Asura_Timers::GetFrameTime() * s_fMenuSystemSpeed; }
    static void SetSpeed(float);
    static float GetSpeed();
    static void EnableWidescreenBarsThisFrame() { s_bRenderWidescreenBarsThisFrame = true; } // match: 0x00F9ABC0
    static void InitialisePageLists();
    static void ResetPageLists();
    static void ShutdownPageLists();
    static void ProcessOpenEventRequest(Asura_GUIMenu_Menu_Page *pxPage);
    static void ProcessActivateEventRequest(Asura_GUIMenu_Menu_Page *pxPage);
    static void ProcessDeactivateEventRequest(Asura_GUIMenu_Menu_Page *pxPage);
    static void ProcessCloseEventRequest(Asura_GUIMenu_Menu_Page *pxPage);
    static Asura_GUIMenu_System::RenderUpdatePageData *AddMenuPageToRenderUpdateList(Asura_GUIMenu_Menu_Page *pxPage);
    static void AddMenuPageLayers(Asura_GUIMenu_Menu_Page *pxPage);
    static void RemoveMenuPageLayers(Asura_GUIMenu_Menu_Page *pxPage);
    static Asura_GUIMenu_Menu_Page *FindFirstActiveRenderToTexturePage();
    static void RemoveMenuPageFromRenderUpdateList(Asura_GUIMenu_Menu_Page *pxPage, bool bForce);
    static bool IsMenuPageInRenderUpdateList(const Asura_GUIMenu_Menu_Page *pxPage);
    static Asura_GUIMenu_System::RenderUpdatePageData *FindMenuPageInRenderUpdateList(const Asura_GUIMenu_Menu_Page *pxPage);
    static void CleanUpRenderUpdateList();
    static void DeferOpeningMenuPage(Asura_GUIMenu_Menu_Page *pxMenu, Asura_GUIMenu_Menu_Page *pxWaitToClose, bool bForced);
    static bool IsMenuPageDefered(Asura_GUIMenu_Menu_Page *pxMenu);
    static Asura_GUIMenu_Menu_Page *GetMenuPageWaitingToClose(Asura_GUIMenu_Menu_Page *pxMenu);
    static void DeferLayersOpeningMenuPage(Asura_GUIMenu_Menu_Page *pxMenu, Asura_GUIMenu_Menu_Page *pxWaitToClose);
    static void RenderFromList(bool bRenderToTexture);
    static void UpdateFromList(unsigned int uButtons);
    static void UpdateFocusedPageFromList();
    static Asura_GUIMenu_Menu_Page *GetNextFocusedPageFromList(Asura_GUIMenu_Menu_Page *pxPage);
    static bool RenderFunctionalShouldRender(Asura_GUIMenu_Root *pxRoot);
    static const char *RenderFunctionalType(Asura_GUIMenu_Root *pxRoot);
    static void RenderAnimatorInfo(Asura_GUIMenu_Root *pxRoot, unsigned int &uRow, unsigned int &uCol);
    static void RenderAnimatorInfo();
    static void RenderFunctionalInfo(Asura_GUIMenu_Root *pxRoot, unsigned int uLevel, unsigned int &uRow, unsigned int &uCol);
    static void RenderFunctionalInfo();
    static void RenderDebugOutput();
    static void DebugNameBuilder(Asura_GUIMenu_Root *pxRoot, Asura_String &xStrName);
    static int CompareMenuPagePriorities(Asura_GUIMenu_System::RenderUpdatePageData *const &pxOne, Asura_GUIMenu_System::RenderUpdatePageData *const &pxTwo);
    static void SetMenuPageMinRenderPriority(int iPriority);
    static int GetMenuPageMinRenderPriority();
    static bool DidGUIRenderAnythingThisFrame();
    static bool IsCurrentlyRenderingToTarget();
    static bool IsMenuPageOpen(const Asura_GUIMenu_Menu_Page *pxPage);
    static bool IsMenuPageOpenByID(unsigned int uHashID);
    static bool IsMenuPageClosing(const Asura_GUIMenu_Menu_Page *pxPage);
    static bool IsMenuPageClosingByID(unsigned int uHashID);
    static void InitSoundEntries();
    static void ResetSoundEntries();
    static void ShutdownSoundEntries();
    static void PlaySoundEvent(unsigned int uSoundEventHashID, void *pOwnerData);
    static void KillAllSoundEventsForOwner(void *pOwnerData);
    static void UpdateSoundEntries();
    static void EnableGUIMenuInput(bool);
    static bool IsActionRequested(Asura_GUIMenu_System::MenuControls eMapping);
    static void UpdateAction(unsigned int &uCurrentAction, Asura_GUIMenu_System::MenuControls eMapping, Asura_GUIMenu_Action_BitShift eBitShift);
    static void DispatchMessageA(Asura_GUIMenu_Root *pxRoot, unsigned int uFrom, unsigned int uActionType, unsigned int uWidgetType, unsigned int uData);
    static void DispatchMessageA(unsigned int uTo, unsigned int uFrom, unsigned int uActionType, unsigned int uWidgetType, unsigned int uData);
    static bool IsRenderingFunctionalInfo() { return s_bRenderFunctionalInfo; } // match: 0x00FBD4F0
    // match: 0x00F9BC90
    static void RequestCreationOfRenderTarget() { s_bNeedToUseRenderTarget = true; }
    static Asura_GUIMenu_RenderTargetData *GetRenderTarget();
    static void DestroyRenderTarget();
    static bool SuppressingInputOnAnyMenuPage();
protected:
    static void CreateRenderTarget();
    static void ClearLocalVariables();
    static void SendExternalMessage(const Asura_Message_GUIMenu_Notify *pxMessage);
    static void Handle_MenuPageUpdate(unsigned int uButtons);
    static unsigned int Handle_ControllerInput();
    static void GenerateUniqueMenuName();
    static void GenerateUniqueWidgetName(unsigned int uType);
    static void GenerateUniqueElementName(unsigned int uType);
    static bool Platform_ShouldUpdateControls();
    static bool Platform_ShouldRenderMenuPages();
    static unsigned int Platform_GetNumControlMaps();
    static void ReleaseAllMenuPages();
    static bool ConsoleCmd_PlayMusicTrack(const char *szMusicName, bool bInterrogate, bool bHelp);
    static bool ConsoleCmd_StopMusic(bool bHelp);
    static bool ConsoleCmd_OpenMenuPage(const char *szMenuName, bool bInterrogate, bool bHelp);
    static bool ConsoleCmd_ChangeMenuPage(const char *szMenuName, bool bInterrogate, bool bHelp);
private:
    static bool s_bInitialised;
    static bool s_bLoadGenericAudioDataDuringInitialisation;
    static Asura_ControlMap *s_pxMenuControlMaps;
    static unsigned int s_uControlMapIndexInUse;
    static bool s_bControlMapOnStack;
    static unsigned int s_uTextInputID;
    static float s_fLastHAxisValue;
    static float s_fLastVAxisValue;
    static bool s_bShouldUpdateControls;
    static unsigned int s_uButtonInput;
    static Asura_GUIMenu_Menu_Page *s_apxMenuPages[ASURA_GUIMENU_MAX_MENU_PAGES];
    static unsigned char s_aucMenuPageUsageFlags[ASURA_GUIMENU_MAX_MENU_PAGES];
    static unsigned int s_uMenuPageCount;
    static Asura_GUIMenu_Defered_Menu_Link s_axDeferedMenuPages[4];
    static int s_iSelectedMenuIndex;
    static Asura_StringBuffer<64> s_xUniqueName;
    static unsigned int s_uUniqueMenuNumber;
    static unsigned int s_uUniqueWidgetNumber;
    static unsigned int s_uUniqueElementNumber;
    static int s_iLanguage;
    static bool s_bAllowBack;
    static int s_iConsoleVar_ActiveWidget;
    static int s_iConsoleVar_LastActiveWidget;
    static int s_iConsoleVar_FocusedPage;
    static bool s_bConsoleVar_SuppressingInput;
    static bool s_bRenderDebugInfo;
    static bool s_bRenderDebugBounds;
    static bool s_bRenderSafetyBorder;
    static bool s_bRenderFunctionalInfo;
    static bool s_bRenderAnimatorInfo;
    static bool s_bRenderAnimatorInfoPlayingOnly;
    static void (__cdecl *s_pfMessageCallback)(const Asura_Message_GUIMenu_Notify *);
    static bool s_bUseCursor;
    static bool s_bAllowCursorDeselect;
    static bool s_bAutoMenuSizesSet;
    static Asura_Vector_2 s_xAutoMenuSizeDims;
    static Asura_Vector_2 s_xAutoMenuOffsetDims;
    static Asura_Vector_2 s_xVirtualResolution;
    static Asura_Vector_2 s_xVirtualScreenScale;
    static unsigned int s_uPageHandlingInput;
    static Asura_TemplateHashTree<Asura_GUIMenu_Menu_Widget_Match> s_xFastWidgetLookUpTree;
    static const Asura_GUIMenu_Menu_Page *s_pxLoadingMenu;
    static void (__cdecl *s_pfnProjectPostInitialiseCallback)();
    static void (__cdecl *s_pfnProjectPreResetCallback)();
    static void (__cdecl *s_pfnProjectPreShutdownCallback)();
    static void (__cdecl *s_pfnMenuPageOpenCallback)(const char *);
    static float s_fMenuSystemSpeed;
    static bool s_bRenderWidescreenBarsThisFrame;
    static Asura_LinkList<Asura_GUIMenu_System::RenderUpdatePageData *> s_xRenderUpdateMenuPages;
    static Asura_Mempool *s_pxRenderUpdateDataMempool;
    static bool s_bDidGUIRenderAnythingThisFrame;
public:
private:
    static Asura_GUIMenu_System::SoundEventEntry s_xSoundsEntries[30];
    static bool s_bGUIMenuInputEnabled;
    static int s_iMenuPageMinRenderPriority;
    static Asura_GUIMenu_RenderTargetData *s_pxRenderTarget;
    static bool s_bIsCurrentlyRenderingToTarget;
    static bool s_bNeedToUseRenderTarget;
    static int s_iOldCursorX;
    static int s_iOldCursorY;
};
// guess: Asura_GUIMenu_Debug_Event_Log: out-of-line functions in Asura_GUIMenu_System.cpp (2)
// pdbx: 0x1DBCE, 1 bytes
class Asura_GUIMenu_Debug_Event_Log {
public:
    struct Event_Log_Entry {
        /* 0x0000 */ __int64 uLogTime;
        /* 0x0008 */ int iFrameNumber;
        /* 0x000C */ Asura_StringBuffer<256> xLogStr;
        /* 0x010C */ unsigned int uColor;
    };
    static void RecordEvent(unsigned int uColor, const char *szString, ...);
    static void RenderLog(unsigned int uCol, unsigned int uRow);
private:
    static Asura_GUIMenu_Debug_Event_Log::Event_Log_Entry s_axLogEntry[20];
    static unsigned int s_uLogEntryCount;
    static unsigned int s_uNextLogEntry;
};
