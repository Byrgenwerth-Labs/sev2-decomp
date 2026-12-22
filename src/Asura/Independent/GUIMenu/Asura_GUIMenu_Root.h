#pragma once

#include "GUIMenu/Asura_GUIMenu_Animator.h"
#include "GUIMenu/Asura_GUIMenu_CommandConsole.h"
#include "GUIMenu/Asura_GUIMenu_Modifier.h"
#include "Rendering/Asura_Colour.h"
#include "Rendering/Asura_RenderStates.h"

class Asura_Bounding_Rectangle;
class Asura_Chunk_Stream;
class Asura_GUIMenu_Menu_Page;
class Asura_GUIMenu_Root_Functions;
struct Asura_GUIMenu_UV_Set;
class Asura_GUIMenu_Widget_Base;
struct Asura_Message_GUIMenu_Notify;
class Asura_String;
class Asura_Vector_2;

// pdbx: 0xEE34, 32 bytes
class Asura_GUIMenu_Input {
public:
    // match: 0x00F9A280
    Asura_GUIMenu_Input() : m_uButtonPresses(0u), m_xCursorPos(0.0f, 0.0f), m_bUseCursor(false), m_bIsDragging(false), m_bWasDragging(false), m_bDragReleased(false), m_xDragOrigin(0.0f, 0.0f) {  }
    // match: 0x00F9A340
    Asura_Vector_2 GetDrag() const { return (!m_bIsDragging && !m_bDragReleased) ? Asura_Maths::ZeroVector2 : (m_xCursorPos - m_xDragOrigin); }
    Asura_Vector_2 GetCursorVelocity() const { return m_xCursorVelocity; } // match: 0x00F9A400
    /* 0x0000 */ unsigned int m_uButtonPresses;
    /* 0x0004 */ Asura_Vector_2 m_xCursorPos;
    /* 0x000C */ Asura_Vector_2 m_xCursorVelocity;
    /* 0x0014 */ bool m_bUseCursor;
    /* 0x0015 */ bool m_bIsDragging;
    /* 0x0016 */ bool m_bWasDragging;
    /* 0x0017 */ bool m_bDragReleased;
    /* 0x0018 */ Asura_Vector_2 m_xDragOrigin;
};
// pdbx: 0xEE3C, 1 bytes
class Asura_GUIMenu_ToolComment {
public:








































































































































































    // match: 0x00FAC480
    Asura_GUIMenu_ToolComment() {}
    // match: 0x00FAC4C0
    ~Asura_GUIMenu_ToolComment() {}
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
};
// vtable: 0x0196C8F0
class Asura_GUIMenu_Root {
public:
    enum Copy_Special {
        COPY_INVALID = 0,
        COPY_ANIMATORS = 1,
        COPY_MODIFIERS = 2,
        COPY_DISP_CONDS = 3,
        COPY_POSITIONS = 4,
        COPY_MAIN = 5,
        COPY_TRIGGERS = 6,
        COPY_LAYERS = 7,
        COPY_DF_SETTINGS = 8,
    };
    enum Asura_GUIMenu_Object_Type {
        ASURA_GUIMENU_TYPEID_NONE = 0,
        ASURA_GUIMENU_TYPEID_MENUPAGE = 1,
        ASURA_GUIMENU_TYPEID_ELEMENT_BEGIN = 1000,
        ASURA_GUIMENU_TYPEID_ELEMENT_IMAGE = 1001,
        ASURA_GUIMENU_TYPEID_ELEMENT_TEXT = 1002,
        ASURA_GUIMENU_TYPEID_ELEMENT_PATH = 1003,
        ASURA_GUIMENU_TYPEID_ELEMENT_ANIMATION = 1004,
        ASURA_GUIMENU_TYPEID_ELEMENT_STATUSTEXT = 1005,
        ASURA_GUIMENU_TYPEID_ELEMENT_FMV = 1006,
        ASURA_GUIMENU_TYPEID_ELEMENT_CUSTOM = 1007,
        ASURA_GUIMENU_TYPEID_ELEMENT_END = 1999,
        ASURA_GUIMENU_TYPEID_WIDGET_BEGIN = 2000,
        ASURA_GUIMENU_TYPEID_WIDGET_BUTTON = 2001,
        ASURA_GUIMENU_TYPEID_WIDGET_CHECKBOX = 2002,
        ASURA_GUIMENU_TYPEID_WIDGET_SLIDER = 2003,
        ASURA_GUIMENU_TYPEID_WIDGET_TEXTBOX = 2004,
        ASURA_GUIMENU_TYPEID_WIDGET_TEXTLISTBOX = 2005,
        ASURA_GUIMENU_TYPEID_WIDGET_GROUP = 2006,
        ASURA_GUIMENU_TYPEID_WIDGET_ANIMATINGIMAGE = 2007,
        ASURA_GUIMENU_TYPEID_WIDGET_PROGRESSBAR = 2008,
        ASURA_GUIMENU_TYPEID_WIDGET_NUMERIC = 2009,
        ASURA_GUIMENU_TYPEID_WIDGET_LISTBOX = 2010,
        ASURA_GUIMENU_TYPEID_WIDGET_LISTBOXENTRY = 2011,
        ASURA_GUIMENU_TYPEID_WIDGET_CAROUSEL = 2012,
        ASURA_GUIMENU_TYPEID_WIDGET_DROPDOWN = 2013,
        ASURA_GUIMENU_TYPEID_WIDGET_GRID = 2014,
        ASURA_GUIMENU_TYPEID_WIDGET_LISTVIEW = 2015,
        ASURA_GUIMENU_TYPEID_WIDGET_END = 2999,
        ASURA_GUIMENU_TYPEID_PROJECT_SPECIFIC_WIDGET_BEGIN = 3000,
        ASURA_GUIMENU_TYPEID_PROJECT_SPECIFIC_WIDGET_END = 3999,
        ASURA_GUIMENU_TYPEID_PROJECT_SPECIFIC_ELEMENT_BEGIN = 4000,
        ASURA_GUIMENU_TYPEID_PROJECT_SPECIFIC_ELEMENT_END = 4999,
        ASURA_GUIMENU_CHUNK_TYPE_ROOT = 10001,
        ASURA_GUIMENU_CHUNK_TYPE_ELEMENT_BASE = 10002,
        ASURA_GUIMENU_CHUNK_TYPE_WIDGET_BASE = 10003,
    };
    enum Asura_GUIMenu_Style_Flags {
        ASURA_GUIMENU_STYLE_FLAG_POSITION = 0,
        ASURA_GUIMENU_STYLE_FLAG_COLOUR = 1,
        ASURA_GUIMENU_STYLE_FLAG_DISPLAY_CONDITIONS = 2,
        ASURA_GUIMENU_STYLE_FLAG_TRANSLUCENCY = 3,
        ASURA_GUIMENU_STYLE_FLAG_FLAGS = 4,
        ASURA_GUIMENU_STYLE_FLAG_ANCHOR = 5,
        ASURA_GUIMENU_STYLE_FLAG_SCALING = 6,
        ASURA_GUIMENU_STYLE_FLAG_PLATFORMS = 7,
        ASURA_GUIMENU_STYLE_FLAG_WIDTH = 8,
        ASURA_GUIMENU_STYLE_FLAG_HEIGHT = 9,
        ASURA_GUIMENU_ELEMENT_BASE_STYLE_FLAG_CLIP_TO_PARENT = 10,
        ASURA_GUIMENU_WIDGET_BASE_STYLE_FLAG_NAVID_UP = 11,
        ASURA_GUIMENU_WIDGET_BASE_STYLE_FLAG_NAVID_DOWN = 12,
        ASURA_GUIMENU_WIDGET_BASE_STYLE_FLAG_NAVID_LEFT = 13,
        ASURA_GUIMENU_WIDGET_BASE_STYLE_FLAG_NAVID_RIGHT = 14,
        ASURA_GUIMENU_WIDGET_BASE_STYLE_FLAG_SELECTABLE = 15,
        ASURA_GUIMENU_WIDGET_BASE_STYLE_FLAG_ONROLLIN_COMMAND = 16,
        ASURA_GUIMENU_WIDGET_BASE_STYLE_FLAG_ONROLLOUT_COMMAND = 17,
        ASURA_GUIMENU_WIDGET_BASE_STYLE_FLAG_ISALWAYSSELECTABLE = 18,
        ASURA_GUIMENU_ELEMENT_IMAGE_STYLE_FLAG_TEXTURE = 19,
        ASURA_GUIMENU_ELEMENT_IMAGE_STYLE_FLAG_UVS = 20,
        ASURA_GUIMENU_ELEMENT_IMAGE_STYLE_FLAG_ROTATION = 21,
        ASURA_GUIMENU_ELEMENT_IMAGE_STYLE_FLAG_SCALETOORIGIN = 22,
        ASURA_GUIMENU_ELEMENT_IMAGE_STYLE_FLAG_INVERT_X = 23,
        ASURA_GUIMENU_ELEMENT_IMAGE_STYLE_FLAG_INVERT_Y = 24,
        ASURA_GUIMENU_ELEMENT_IMAGE_STYLE_FLAG_POST_ROTATE_SCALE = 25,
        ASURA_GUIMENU_ELEMENT_IMAGE_STYLE_FLAG_TILE = 26,
        ASURA_GUIMENU_ELEMENT_IMAGE_STYLE_FLAG_IGNORETILEUV = 27,
        ASURA_GUIMENU_ELEMENT_IMAGE_STYLE_FLAG_GOURAUD_COLOURS = 28,
        ASURA_GUIMENU_ELEMENT_STATUSTEXT_STYLE_FLAG_FONT_SCALE = 29,
        ASURA_GUIMENU_ELEMENT_STATUSTEXT_STYLE_FLAG_FONT_NAME = 30,
        ASURA_GUIMENU_ELEMENT_STATUSTEXT_STYLE_FLAG_OFFSET_X = 31,
        ASURA_GUIMENU_ELEMENT_STATUSTEXT_STYLE_FLAG_OFFSET_Y = 32,
        ASURA_GUIMENU_ELEMENT_STATUSTEXT_STYLE_FLAG_RENDER_FLAGS = 33,
        ASURA_GUIMENU_ELEMENT_TEXT_STYLE_FLAG_FONT_SCALE = 34,
        ASURA_GUIMENU_ELEMENT_TEXT_STYLE_FLAG_TEXT = 35,
        ASURA_GUIMENU_ELEMENT_TEXT_STYLE_FLAG_FONT_NAME = 36,
        ASURA_GUIMENU_ELEMENT_TEXT_STYLE_FLAG_TEXT_ID = 37,
        ASURA_GUIMENU_ELEMENT_TEXT_STYLE_FLAG_OFFSET_X = 38,
        ASURA_GUIMENU_ELEMENT_TEXT_STYLE_FLAG_OFFSET_Y = 39,
        ASURA_GUIMENU_ELEMENT_TEXT_STYLE_FLAG_RENDER_FLAGS = 40,
        ASURA_GUIMENU_ELEMENT_TEXT_STYLE_FLAG_LINE_SPACING = 41,
        ASURA_GUIMENU_MENU_PAGE_STYLE_FLAG_WIDTH = 42,
        ASURA_GUIMENU_MENU_PAGE_STYLE_FLAG_HEIGHT = 43,
        ASURA_GUIMENU_MENU_PAGE_STYLE_FLAG_MENUPAGE_FLAGS = 44,
        ASURA_GUIMENU_MENU_PAGE_STYLE_FLAG_ONINIT = 45,
        ASURA_GUIMENU_MENU_PAGE_STYLE_FLAG_ONDEINIT = 46,
        ASURA_GUIMENU_MENU_PAGE_STYLE_FLAG_ONUPDATE = 47,
        ASURA_GUIMENU_MENU_PAGE_STYLE_FLAG_ONBACK = 48,
        ASURA_GUIMENU_WIDGET_ANIMIMAGE_STYLE_FLAG_FPS_SCALE = 49,
        ASURA_GUIMENU_WIDGET_ANIMIMAGE_STYLE_FLAG_FRAME_DATA = 50,
        ASURA_GUIMENU_WIDGET_ANIMIMAGE_STYLE_FLAG_SEQUENCE_DATA = 51,
        ASURA_GUIMENU_WIDGET_BUTTON_STYLE_FLAG_LINKTO = 52,
        ASURA_GUIMENU_WIDGET_BUTTON_STYLE_FLAG_FLAGS = 53,
        ASURA_GUIMENU_WIDGET_CHECKBOX_STYLE_FLAG_FLAGS = 54,
        ASURA_GUIMENU_WIDGET_LISTBOX_STYLE_FLAG_WIDTH = 55,
        ASURA_GUIMENU_WIDGET_LISTBOX_STYLE_FLAG_HEIGHT = 56,
        ASURA_GUIMENU_WIDGET_LISTBOX_STYLE_FLAG_MAX_ALLOWED_ENTRIES = 57,
        ASURA_GUIMENU_WIDGET_LISTBOX_STYLE_FLAG_MAX_DISPLAY_ENTRIES = 58,
        ASURA_GUIMENU_WIDGET_LISTBOX_STYLE_FLAG_CONTROL_REPEAT = 59,
        ASURA_GUIMENU_WIDGET_LISTBOX_STYLE_FLAG_FLASH_DETAILS = 60,
        ASURA_GUIMENU_WIDGET_LISTBOX_STYLE_FLAG_OFFSET_VECTOR = 61,
        ASURA_GUIMENU_WIDGET_NUMERIC_STYLE_FLAG_MINIMUM = 62,
        ASURA_GUIMENU_WIDGET_NUMERIC_STYLE_FLAG_MAXIMUM = 63,
        ASURA_GUIMENU_WIDGET_NUMERIC_STYLE_FLAG_STEP = 64,
        ASURA_GUIMENU_WIDGET_NUMERIC_STYLE_FLAG_FEEDBACK_DETAILS = 65,
        ASURA_GUIMENU_WIDGET_NUMERIC_STYLE_FLAG_FLASH_DETAILS = 66,
        ASURA_GUIMENU_WIDGET_NUMERIC_STYLE_FLAG_CONTROL_REPEAT = 67,
        ASURA_GUIMENU_WIDGET_PROGRESSBAR_STYLE_FLAG_MINIMUM = 68,
        ASURA_GUIMENU_WIDGET_PROGRESSBAR_STYLE_FLAG_MAXIMUM = 69,
        ASURA_GUIMENU_WIDGET_PROGRESSBAR_STYLE_FLAG_STEP = 70,
        ASURA_GUIMENU_WIDGET_PROGRESSBAR_STYLE_FLAG_OVERLAYS = 71,
        ASURA_GUIMENU_WIDGET_SLIDER_STYLE_NUM_STEPS = 72,
        ASURA_GUIMENU_WIDGET_SLIDER_STYLE_FLAGS = 73,
        ASURA_GUIMENU_WIDGET_TEXTBOX_STYLE_FLAG_TEXTENTRY_DETAILS = 74,
        ASURA_GUIMENU_WIDGET_TEXTBOX_STYLE_FLAG_TEXTENTRY_FLAGS = 75,
        ASURA_GUIMENU_WIDGET_TEXTBOX_STYLE_FLAG_TEXTENTRY_CMDS = 76,
        ASURA_GUIMENU_WIDGET_TEXTLISTBOX_STYLE_FLAG_WIDTH = 77,
        ASURA_GUIMENU_WIDGET_TEXTLISTBOX_STYLE_FLAG_HEIGHT = 78,
        ASURA_GUIMENU_WIDGET_TEXTLISTBOX_STYLE_FLAG_MAX_ALLOWED_ENTRIES = 79,
        ASURA_GUIMENU_WIDGET_TEXTLISTBOX_STYLE_FLAG_MAX_DISPLAY_ENTRIES = 80,
        ASURA_GUIMENU_WIDGET_TEXTLISTBOX_STYLE_FLAG_RENDER_FLAGS = 81,
        ASURA_GUIMENU_WIDGET_TEXTLISTBOX_STYLE_FLAG_FLASH_DETAILS = 82,
        ASURA_GUIMENU_WIDGET_TEXTLISTBOX_STYLE_FLAG_CONTROL_REPEAT = 83,
        ASURA_GUIMENU_WIDGET_TEXTLISTBOX_STYLE_FLAG_FONT = 84,
        ASURA_GUIMENU_WIDGET_TEXTLISTBOX_STYLE_FLAG_POPULATION_FUNCTION = 85,
        ASURA_GUIMENU_WIDGET_TEXTLISTBOX_STYLE_FLAG_COMMAND_MANAGER = 86,
        ASURA_GUIMENU_ELEMENT_STATUSTEXT_STYLE_FLAG_CONSOLE_VAR = 87,
        ASURA_GUIMENU_ELEMENT_STATUSTEXT_STYLE_FLAG_TEXT_LIST = 88,
        ASURA_GUIMENU_ELEMENT_TEXT_STYLE_FLAG_POPULATION = 89,
        ASURA_GUIMENU_ELEMENT_TEXT_STYLE_FLAG_VISIBILITY = 90,
        ASURA_GUIMENT_ELEMENT_TEXT_STYLE_FLAG_EFFECTS_SETTINGS = 91,
        ASURA_GUIMENT_ELEMENT_TEXT_STYLE_FLAG_DF_SETTINGS = 92,
        ASURA_GUIMENU_STYLE_FLAG_UNCLAMP_FROM_PARENT = 93,
        ASURA_GUIMENU_WIDGET_LISTVIEW_STYLE_FLAG_TYPE = 94,
        ASURA_GUIMENU_WIDGET_LISTVIEW_STYLE_FLAG_NUM_ROWS = 95,
        ASURA_GUIMENU_WIDGET_LISTVIEW_STYLE_FLAG_NUM_COLUMNS = 96,
        ASURA_GUIMENU_STYLE_MAX_FLAGS = 97,
    };
    enum Asura_GUIMenu_Anchoring_Flag {
        POS_NORMAL = 0,
        POS_CENTRE = 1,
        POS_FAR = 2,
        POS_RELATIVE = 3,
        POS_RELATIVE_ALTAXIS = 4,
        NUM_POS_MODES = 5,
    };
    enum Asura_GUIMenu_Scaling_Flag {
        ASURA_GUIMENU_ELEMENT_FLAG_SCALE_DIMENSION_X_TO_PARENTX = 1,
        ASURA_GUIMENU_ELEMENT_FLAG_SCALE_DIMENSION_X_TO_PARENTY = 2,
        ASURA_GUIMENU_ELEMENT_FLAG_SCALE_DIMENSION_Y_TO_PARENTX = 4,
        ASURA_GUIMENU_ELEMENT_FLAG_SCALE_DIMENSION_Y_TO_PARENTY = 8,
    };
    enum ASURA_GUIMENU_POSITION_MODE_AXIS {
        ASURA_GUIMENU_POSITION_MODE_AXIS_HORIZONTAL = 0,
        ASURA_GUIMENU_POSITION_MODE_AXIS_VERTICLE = 1,
        ASURA_GUIMENU_POSITION_MODE_AXIS_MAX = 2,
    };
    struct ConvertOldStyleFlagsMappings {
        /* 0x0000 */ unsigned int n_uOldFlag;
        /* 0x0004 */ Asura_GUIMenu_Root::Asura_GUIMenu_Style_Flags n_uNewFlag;
    };
private:
    Asura_GUIMenu_Root(const Asura_GUIMenu_Root &);
public:
    Asura_GUIMenu_Root();
private:
    Asura_GUIMenu_Root &operator=(const Asura_GUIMenu_Root &);
public:
    virtual ~Asura_GUIMenu_Root(); // vtable +0x00
    virtual void Render(unsigned int) = 0; // vtable +0x04





























































































    // match: 0x00F818C0
    virtual void Initialise() { RecurseInitialiseAnimators(false); } // vtable +0x08
    virtual void Update(float fElapsedTime); // vtable +0x0C
    virtual void Copy(const Asura_GUIMenu_Root *pxSource); // vtable +0x10
    // match: 0x00F7F6A0
    virtual unsigned int ProcessInputActivity(const Asura_GUIMenu_Input &xInput) { return 0; } // vtable +0x14
    // match: 0x00FA6900
    virtual bool HandleMessage(const Asura_Message_GUIMenu_Notify *pxMessage) { return false; } // vtable +0x18
    virtual void CopySpecial(const Asura_GUIMenu_Root *pxSource, Asura_GUIMenu_Root::Copy_Special eCopyType); // vtable +0x1C
    void ApplyDisplayConditionSettings();
    unsigned short GetType() const;
    bool IsWidget() const;
    Asura_Vector_2 GetUnscaledLocalPos() const;
    void SetUnscaledLocalPos(const Asura_Vector_2 &xPos);
    Asura_Vector_2 GetScaledWorldPos() const;







    // match: 0x00F7F6E0
    virtual Asura_Vector_2 GetChildPosOffset() const { return Asura_Maths::ZeroVector2; } // vtable +0x20

    // match: 0x00F7F740
    virtual const Asura_Bounding_Rectangle &GetScaledWorldBounds() const { return m_xScaledWorldBounds; } // vtable +0x24
    virtual void SetUnscaledLocalBounds(const Asura_Bounding_Rectangle &xBounds); // vtable +0x28

    // match: 0x00F8AB00
    const Asura_Bounding_Rectangle &GetUnscaledLocalBounds() const { return m_xUnscaledLocalBounds; }

    // match: 0x00F7F780
    virtual const Asura_Bounding_Rectangle &CalculateDisplayArea() { return GetScaledWorldBounds(); } // vtable +0x2C
    // match: 0x00F7F7E0
    virtual bool ShouldUpdateDisplayArea() const { return false; } // vtable +0x30
    // match: 0x00FD1C30
    bool IsExcludedFromDisplayArea() const { return GetFlag(0x10000); }
    virtual void Resize(const Asura_Bounding_Rectangle &xBounds); // vtable +0x34

    // match: 0x00F7F820
    virtual void Reposition(const Asura_Vector_2 &xPosition) { Translate(xPosition - GetScaledWorldPos()); } // vtable +0x38
    // match: 0x016FA9F0
    void Reposition(const float fX, const float fY) { Reposition(Asura_Vector_2(fX, fY)); }
    virtual void Translate(const Asura_Vector_2 &xOffset); // vtable +0x3C
    void SetScaledWorldBounds(const Asura_Bounding_Rectangle &xBounds);



    // match: 0x00F7F8B0
    virtual Asura_GUIMenu_Root *GetResizeChild(const unsigned int u) { return GetContainerItem(u); } // vtable +0x40
    // match: 0x00F7F910
    virtual unsigned int GetResizeChildCount() const { return GetContainerCount(); } // vtable +0x44
    void FixupBoundsFromChildren();
    virtual Asura_GUIMenu_Widget_Base *FindSelectableWidgetAtPos(const Asura_Vector_2 &xPos); // vtable +0x48
    bool PageTurnElementExistsAtPos(const Asura_Vector_2 &xPos);
    bool UpdateHiddenByConditionVar(bool bSetRenderingDisabledFlag);
    bool IsParentPageTransitioningOut() const;
    virtual bool ContainsPos(const Asura_Vector_2 &xPos) const; // vtable +0x4C
    virtual bool GetCropRectForChildren(Asura_Bounding_Rectangle &xBounds) const; // vtable +0x50
    const Asura_RGBA &GetColour() const;
    void SetColour(float fRed, float fGreen, float fBlue, float fAlpha);
    void SetColour(const Asura_RGBA &xColour);
    void SetColour(const Asura_RGBA *pxColour);
    void SetColour(unsigned int uRGBAColourValue);
    void SetColourFromRGBA(unsigned int uRGBAColourValue);
    void SetColourFromARGB(unsigned int uARGBColourValue);















    // match: 0x00F9B100
    void SetParentObject(Asura_GUIMenu_Root *pxParent) { m_pxParent = pxParent; }
    // match: 0x00F86F50
    Asura_GUIMenu_Root *GetParentObject() const { return m_pxParent; }
    // match: 0x00F7F970
    virtual Asura_GUIMenu_Root *GetParentObjectForIDGeneration() const { return m_pxParent; } // vtable +0x54
    Asura_GUIMenu_Menu_Page *FindOwnerMenu() const;
    void ChangeFlag(unsigned int uNewFlag, bool bTF);
    bool GetFlag(unsigned int uFlag) const;
    void ToggleFlag(unsigned int uFlag);
    unsigned int GetFlags() const;
    unsigned int *GetFlagsPtr();

    // match: 0x00FA7430
    void SetFlags(unsigned int uFlags) { m_uFlags = uFlags; }




    // match: 0x00F80A80
    bool IsRenderingDisabled() const { return (m_uFlags & 0x100) != 0; }
    void SetRenderingDisabledFlag(bool bDisableRendering, bool bNoAnims);
    // match: 0x00F83C60
    bool IsHiddenByConditionVar() const { return (m_uFlags & 512) != 0; }
    // match: 0x00F7F9B0
    virtual void SetHiddenByConditionVar(bool bTF) { ChangeFlag(512, bTF); } // vtable +0x58
    // match: 0x00FA7A90
    unsigned int GetDisplayConditionCount() { return m_xDisplayConditions.m_uNumConditionVars; }
    unsigned int GetDisplayConditionCountIncludingChildren();
    // match: 0x00FBB1D0
    Asura_GUIMenu_ConditionVarManager *GetDisplayConditions() { return &m_xDisplayConditions; }
    void InitialiseHideAnimations();
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_GUIMenu_Root *pxParentObject, unsigned int uChunkVersion); // vtable +0x5C
    unsigned int ReadVersionNumber(Asura_Chunk_Stream &xStream);
    unsigned int ReadLocalChunkHeader(Asura_Chunk_Stream &xStream, unsigned int &uType);
    bool CheckVersionNumber(const unsigned int uChunkVersion, Asura_GUIMenu_Root::Asura_GUIMenu_Object_Type eType, const int iFileHandle);
    bool ReadAllChildObjects(Asura_Chunk_Stream &xStream, Asura_GUIMenu_Root *pxParent);
    bool ReadChildObject(Asura_Chunk_Stream &xStream, Asura_GUIMenu_Root *pxParent);
    void ReadStyleFragsFromChunckStream(Asura_Chunk_Stream &xStream, unsigned int uChunkVersion);
    bool IsActionEnabled(unsigned int uFlags);






















































    // match: 0x00F813D0
    unsigned int GetID() const { return m_uHashID; }
    void SetID(unsigned int uHashID);
    // match: 0x00F7FA10
    virtual void ChildIDChanged(unsigned int uOldID, unsigned int uNewID) {} // vtable +0x60
    virtual void SetName(const Asura_String &xName); // vtable +0x68
    virtual void SetName(const char *szName); // vtable +0x64
    // match: 0x00F59070
    unsigned int GetNameHash() const { return m_uHashName; }
    void SetNameHash(const unsigned int);
    void GenerateHashID();
    virtual void ForceGenerateAllSubIDs(); // vtable +0x6C

    // match: 0x00F90DA0
    const char *GetNameAsChar() const { return m_xName.GetString(); }
    // match: 0x00FB9E20
    const Asura_String *GetNamePointer() const { return &m_xName; }
    bool HasName();
    const Asura_String GenerateFullyQualifiedName() const;







    // match: 0x00FA6940
    virtual bool Whisper(const Asura_Message_GUIMenu_Notify *pxNotify) { return false; } // vtable +0x70
    virtual void TextInputEnded(bool Cancelled); // vtable +0x74
    Asura_GUIMenu_Root *FindContainerObject(const unsigned int uHashID) const;
    virtual bool AddToThisContainer(Asura_GUIMenu_Root *pxObject); // vtable +0x78





    // match: 0x00F7FA50
    unsigned short GetContainerCount() const { return m_usContainerPartsCount; }
    Asura_GUIMenu_Root *GetContainerItem(unsigned int uIndex) const;
    bool MoveItemToIndex(Asura_GUIMenu_Root *pxObject, unsigned int uIndex);
    virtual bool RemoveFromThisContainer(Asura_GUIMenu_Root *pxObject); // vtable +0x7C
    virtual bool IsContainerFull(); // vtable +0x80
    void CheckAndExpandContainerIfNecessary();
    virtual bool IsContainerEmpty(); // vtable +0x84



    // match: 0x00F9E0B0
    Asura_GUIMenu_Root *FindContainerItemByID(unsigned int uHashID) const { return FindContainerObject(uHashID); }
    Asura_GUIMenu_Root *FindContainerItemByLocalNameHash(unsigned int uHashLocalName, bool bRecurseChildren) const;
    virtual ASURA_TRANSLUCENCY_MODE GetTranslucencyMode() const; // vtable +0x88
    virtual void SetTranslucencyMode(ASURA_TRANSLUCENCY_MODE eTransMode); // vtable +0x8C
    int CreateModifier(unsigned int uStateToModify, ASURA_GUIMENU_MODIFY_TYPE eModifyType);
    bool AddModifier(unsigned int uStateToModify, ASURA_GUIMENU_MODIFY_TYPE eModifyType, unsigned int uData);
    bool AddModifier(unsigned int uStateToModify, ASURA_GUIMENU_MODIFY_TYPE eModifyType, int iData);
    bool AddModifier(unsigned int uStateToModify, ASURA_GUIMENU_MODIFY_TYPE eModifyType, float fData);
    bool AddModifier(unsigned int uStateToModify, ASURA_GUIMENU_MODIFY_TYPE eModifyType, Asura_RGBA &xColourData);
    bool AddModifier(unsigned int uStateToModify, ASURA_GUIMENU_MODIFY_TYPE eModifyType, Asura_Vector_2 &xVector2);
    bool AddModifier(unsigned int uStateToModify, ASURA_GUIMENU_MODIFY_TYPE eModifyType, wchar_t *pwszUnicodeString);
    bool AddModifier(unsigned int uStateToModify, ASURA_GUIMENU_MODIFY_TYPE eModifyType, char *pcCharString);
    bool AddModifier(unsigned int uStateToModify, ASURA_GUIMENU_MODIFY_TYPE eModifyType, Asura_GUIMenu_UV_Set &xUVSet);
    bool CopyModifier(Asura_GUIMenu_Modifier *pxModifier);
    unsigned char GetModifierCount() const;
    Asura_GUIMenu_Modifier *GetModifier(unsigned int uIndex) const;
    void CopyModifiers(const Asura_GUIMenu_Root &xSource);
    Asura_GUIMenu_Modifier *FindModifier(ASURA_GUIMENU_MODIFY_TYPE eType);











































    // match: 0x00F89280
    unsigned char GetAnimatorCount() const { return m_ucAnimatorCount; }
    Asura_GUIMenu_Animator *GetAnimator(unsigned int uIndex) const;
    const Asura_GUIMenu_Animator *GetAnimatorBySequenceHash(unsigned int uHash) const;
    Asura_GUIMenu_Animator *GetAnimatorBySequenceHash(unsigned int uHash);
    virtual float GetLongestAnimatorDuration(unsigned int uStateFlags) const; // vtable +0x90
    virtual float GetTransitionDuration(unsigned int uStateFlag) const; // vtable +0x94
    virtual float GetTriggerAnimationDuration(Asura_GUIMenu_Trigger::Event_Type eEventType) const; // vtable +0x98
    void RecurseInitialiseAnimators(bool bInitMenuPage);
    Asura_GUIMenu_Animator *AddAnimator(const Asura_GUIMenu_Animator &xAnimator);
    void CopyAnimators(const Asura_GUIMenu_Root &xSource);

















    // match: 0x00FB01C0
    void SetPosMode(const unsigned int uAxis, Asura_GUIMenu_Root::Asura_GUIMenu_Anchoring_Flag eFlag) { m_aePosMode[uAxis] = eFlag; }
    // match: 0x00FAADC0
    Asura_GUIMenu_Root::Asura_GUIMenu_Anchoring_Flag GetPosMode(const unsigned int uAxis) const { return m_aePosMode[uAxis]; }
    // match: 0x00FAAE10
    const Asura_Vector_2 &GetPosOrigin() const { return m_xPosOrigin; }
    virtual Asura_Vector_2 GetRelativeDimensionScale(const Asura_Vector_2 &xParentScale) const; // vtable +0x9C
    virtual void ApplyScalingFlagsToChildren(); // vtable +0xA0
    virtual void ApplyAnchoringFlagsToChildren(); // vtable +0xA4
    bool GetScalingFlag(Asura_GUIMenu_Root::Asura_GUIMenu_Scaling_Flag eFlag) const;
    void SetScalingFlag(Asura_GUIMenu_Root::Asura_GUIMenu_Scaling_Flag eFlagsToSet, const bool bFlagSet);




    // match: 0x00FA7480
    unsigned char GetScalingFlags() const { return m_ucScalingFlags; }
    // match: 0x00F81E60
    void SetScalingFlags(const unsigned char uFlags) { m_ucScalingFlags = uFlags; }
    unsigned char *GetScalingFlagsPtr();
    void RenderDebugBounds();
    void RenderDebugBounds(unsigned int uColor);
    virtual void ProcessTriggerEvent(Asura_GUIMenu_Trigger::Event_Type eEvent, bool bPassToChildren); // vtable +0xA8
    Asura_GUIMenu_Trigger_Collection *GetEditiableTriggerCollection();












    // match: 0x00F7FA90
    virtual void RenderFunctionalAdditionalInfo(unsigned int &uRow, unsigned int uCol) {} // vtable +0xAC
    // match: 0x00FD25F0
    float GetHideTimer() { return m_fHideTimer; }
    Asura_GUIMenu_ConsoleCmd *GetPopulationFunction();
    Asura_GUIMenu_ConsoleCmd *GetVisibilityFunction();
    unsigned int GetPopulationIndex();
    unsigned int GetVisibilityIndex();
    void SetPopulationIndex(unsigned int uIndex);
    void SetVisibilityIndex(unsigned int uIndex);
    bool GetPopulationResult();


    // match: 0x00FAAE50
    bool ShouldApplyPageTurnOffset() const { return m_bPageTurning; }
    // match: 0x00F89B40
    static Asura_GUIMenu_Root *GetPopulationObject() { return s_pxPopulationObject; }
    void GetPageTurnLimitsRecursive(float &fMinX, float &fMaxX);
protected:
    void StoreBoundsToTempList();
    bool IsChildObjectBeingScaled();
    unsigned int GetChunkVersionNumber(Asura_GUIMenu_Root::Asura_GUIMenu_Object_Type eType) const;
    const char *GetTypeName(Asura_GUIMenu_Root::Asura_GUIMenu_Object_Type eType) const;
private:
    void AllocateContainerArraySpace(unsigned short usMaxContainerCount);
    void ExpandContainerArraySpace();
    void AllocateModifierArraySpace(unsigned char ucMaxModifierCount);
    void AllocateAnimatorArraySpace(unsigned char ucMaxAnimatorCount);
    void AllocateFunctions();
    static void VisibilityCallback(const wchar_t *wszOutput);















    // match: 0x00F7FAD0
    virtual void (__cdecl *GetStaticPopulationCallback())(const wchar_t *) { return NULL; } // vtable +0xB0
public:
protected:
    /* 0x0004 */ unsigned short m_usType;
    /* 0x0006 */ unsigned short m_usContainerPartsCount;
    /* 0x0008 */ unsigned short m_usMaxContainerPartsCount;
    /* 0x000A */ unsigned char m_ucScalingFlags;
    /* 0x000C */ Asura_RGBA m_xColour;
    /* 0x001C */ Asura_GUIMenu_Root **m_ppxContainerParts;
    /* 0x0020 */ unsigned int m_uHashName;
    /* 0x0024 */ Asura_String m_xName;
    /* 0x0030 */ ASURA_TRANSLUCENCY_MODE m_eTranslucencyMode;
    /* 0x0034 */ Asura_GUIMenu_ConditionVarManager m_xDisplayConditions;
    /* 0x0044 */ unsigned int m_uFlags;
    /* 0x0048 */ Asura_GUIMenu_Root::Asura_GUIMenu_Anchoring_Flag m_aePosMode[2];
    /* 0x0050 */ Asura_Vector_2 m_xPosOrigin;
    /* 0x0058 */ Asura_Bounding_Rectangle m_xScaledWorldBounds;
    /* 0x0068 */ Asura_Bounding_Rectangle m_xUnscaledLocalBounds;
private:
    /* 0x0078 */ Asura_GUIMenu_Modifier **m_ppxModifiers;
    /* 0x007C */ Asura_GUIMenu_Animator **m_ppxAnimators;
    /* 0x0080 */ unsigned char m_ucModifierCount;
    /* 0x0081 */ unsigned char m_ucMaxModifierCount;
    /* 0x0082 */ unsigned char m_ucAnimatorCount;
    /* 0x0083 */ unsigned char m_ucMaxAnimatorCount;
    /* 0x0084 */ unsigned int m_uHashID;
    /* 0x0088 */ Asura_GUIMenu_Root *m_pxParent;
    /* 0x008C */ Asura_GUIMenu_Trigger_Collection *m_pxTriggers;
    /* 0x0090 */ float m_fHideTimer;
    /* 0x0094 */ mutable Asura_GUIMenu_Menu_Page *m_pxOwnerMenu; // mutable: FindOwnerMenu() const caches it
    /* 0x0098 */ Asura_GUIMenu_Root_Functions *m_pxFunctions;
    /* 0x009C */ unsigned int m_uConditionsTriggered;
protected:
    /* 0x00A0 */ float m_fPageTurnScale;
    /* 0x00A4 */ bool m_bPageTurning;
private:
    static bool s_bVisibileFromCallback;
    static Asura_GUIMenu_Root *s_pxPopulationObject;
};
