#pragma once

#include "GUIMenu/Asura_GUIMenu_Animator.h"
#include "GUIMenu/Asura_GUIMenu_Widget_Base.h"

class Asura_Chunk_Stream;
class Asura_GUIMenu_Input;
class Asura_GUIMenu_Root;
class Asura_GUIMenu_Widget_ListView_Type_Interface;
struct Asura_Message_GUIMenu_Notify;

// pdbx: 0x24E3C, 276 bytes, vtable 0x019710F0
class Asura_GUIMenu_Widget_ListView : public Asura_GUIMenu_Widget_Base {
public:
    enum ListViewTypeEnum {
        LISTVIEW_TYPE_LIST = 0,
        LISTVIEW_TYPE_DROPDOWN = 1,
        LISTVIEW_TYPE_CAROUSEL = 2,
        LISTVIEW_TYPE_GRID = 3,
        NUM_LISTVIEW_TYPES = 4,
    };
    Asura_GUIMenu_Widget_ListView();
    virtual ~Asura_GUIMenu_Widget_ListView();
    virtual void Copy(const Asura_GUIMenu_Root *pxSource);
    virtual void Update(float fElapsedTime);
    virtual void Render(unsigned int uState);
    virtual unsigned int ProcessInputActivity(const Asura_GUIMenu_Input &xInput);
    Asura_GUIMenu_Widget_ListView_Type_Interface *GetView() const;
    virtual bool OnInit(const Asura_Message_GUIMenu_Notify *pxMessage);
    virtual bool OnDeInit(const Asura_Message_GUIMenu_Notify *pxMessage);
    virtual bool OnDataRequest(const Asura_Message_GUIMenu_Notify *pxMessage);
    virtual bool OnClicked(const Asura_Message_GUIMenu_Notify *pxMessage);
    virtual bool OnEnable(const Asura_Message_GUIMenu_Notify *pxMessage);
protected:
    virtual void SetupDefaultElements();
public:
    typedef Asura_GUIMenu_Widget_Base PARENT;
private:
    static Asura_GUIMenu_Widget_ListView_Type_Interface *CreateViewInstance(Asura_GUIMenu_Widget_ListView &xListView, Asura_GUIMenu_Widget_ListView::ListViewTypeEnum eType);
    static void SetPopulationIndexesRecusive(Asura_GUIMenu_Root *pxRoot, int iIndex);
    virtual void ProcessTriggerEvent(Asura_GUIMenu_Trigger::Event_Type eEvent, bool bPassToChildren);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_GUIMenu_Root *pxParentObject, unsigned int uChunkVersion);
    /* 0x00FC */ Asura_GUIMenu_Widget_ListView_Type_Interface *m_pxView;
    /* 0x0100 */ bool m_bAreEntriesCreated;
    /* 0x0104 */ int m_iNumListEntries;
    /* 0x0108 */ int m_iSelectedIndex;
    /* 0x010C */ float m_fElapsedTime;
    /* 0x0110 */ bool m_bSelectionChanging;
};

// pdbx: 0x1DB73, 24 bytes, vtable 0x01971218
class Asura_GUIMenu_Widget_ListView_Type_Interface {
public:
    Asura_GUIMenu_Widget_ListView_Type_Interface(Asura_GUIMenu_Widget_ListView &xListView);
    virtual ~Asura_GUIMenu_Widget_ListView_Type_Interface(); // vtable +0x00
    virtual void Update() = 0; // vtable +0x04
    virtual void Render() = 0; // vtable +0x08
    virtual Asura_GUIMenu_Widget_ListView::ListViewTypeEnum GetType() const = 0; // vtable +0x0C
    virtual void Copy(const Asura_GUIMenu_Widget_ListView_Type_Interface *pxSource); // vtable +0x10
    virtual unsigned int ProcessInputActivity(const Asura_GUIMenu_Input &) = 0; // vtable +0x14
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &, Asura_GUIMenu_Root *, unsigned int) = 0; // vtable +0x18
    bool HandleInputAutoRepeat(bool bHeldValue);
protected:
    /* 0x0004 */ Asura_GUIMenu_Widget_ListView &m_xListView;
private:
    static const float s_fASURA_GUIMENU_WIDGET_LISTVIEW_CONTROL_INITIAL_REPEAT_DELAY;
    /* 0x0008 */ unsigned int m_uButtonRepeatPhase;
    /* 0x000C */ float m_fInitialRepeatDelay;
    /* 0x0010 */ float m_fCurrentRepeatDelay;
    /* 0x0014 */ float m_fSecondaryRepeatDelay;
};

// pdbx: 0x1DB84, 64 bytes, vtable 0x019711F4
class Asura_GUIMenu_Widget_ListView_List : public Asura_GUIMenu_Widget_ListView_Type_Interface {
public:
    enum ScrollingState {
        SCROLLING_STATE_NONE = 0,
        SCROLLING_STATE_UP = 1,
        SCROLLING_STATE_DOWN = 2,
    };
    Asura_GUIMenu_Widget_ListView_List(Asura_GUIMenu_Widget_ListView &xListView);
    virtual void Update();
    virtual void Render();
    virtual Asura_GUIMenu_Widget_ListView::ListViewTypeEnum GetType() const;
    virtual void Copy(const Asura_GUIMenu_Widget_ListView_Type_Interface *pxSource);
    virtual unsigned int ProcessInputActivity(const Asura_GUIMenu_Input &xInput);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_GUIMenu_Root *pxParentObject, unsigned int uChunkVersion);
    typedef Asura_GUIMenu_Widget_ListView_Type_Interface PARENT;
private:
    /* 0x0018 */ int m_iNumRows;
    /* 0x001C */ float m_fScrollOffset;
    /* 0x0020 */ Asura_GUIMenu_Widget_ListView_List::ScrollingState m_eScrollingState;
    /* 0x0028 */ __int64 m_xScrollStartTimeMS;
    /* 0x0030 */ __int64 m_xScrollTransitionTotalTimeMS;
    /* 0x0038 */ float m_fScrollTransitionStartValue;
    /* 0x003C */ float m_fScrollTransitionEndValue;
};

// pdbx: 0x1DB95, 24 bytes, vtable 0x019712A8
class Asura_GUIMenu_Widget_ListView_Dropdown : public Asura_GUIMenu_Widget_ListView_Type_Interface {
public:
    Asura_GUIMenu_Widget_ListView_Dropdown(Asura_GUIMenu_Widget_ListView &xListView);
    virtual void Update();
    virtual void Render();
    virtual Asura_GUIMenu_Widget_ListView::ListViewTypeEnum GetType() const;
    virtual void Copy(const Asura_GUIMenu_Widget_ListView_Type_Interface *pxSource);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_GUIMenu_Root *pxParentObject, unsigned int uChunkVersion);
    virtual unsigned int ProcessInputActivity(const Asura_GUIMenu_Input &xInput);
    typedef Asura_GUIMenu_Widget_ListView_Type_Interface PARENT;
};

// pdbx: 0x1DBA6, 24 bytes, vtable 0x019712CC
class Asura_GUIMenu_Widget_ListView_Carousel : public Asura_GUIMenu_Widget_ListView_Type_Interface {
public:
    Asura_GUIMenu_Widget_ListView_Carousel(Asura_GUIMenu_Widget_ListView &xListView);
    virtual void Update();
    virtual void Render();
    virtual Asura_GUIMenu_Widget_ListView::ListViewTypeEnum GetType() const;
    virtual void Copy(const Asura_GUIMenu_Widget_ListView_Type_Interface *pxSource);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_GUIMenu_Root *pxParentObject, unsigned int uChunkVersion);
    virtual unsigned int ProcessInputActivity(const Asura_GUIMenu_Input &xInput);
    typedef Asura_GUIMenu_Widget_ListView_Type_Interface PARENT;
};

// pdbx: 0x1DBB7, 72 bytes, vtable 0x019712F0
class Asura_GUIMenu_Widget_ListView_Grid : public Asura_GUIMenu_Widget_ListView_Type_Interface {
public:
    enum ScrollingState {
        SCROLLING_STATE_NONE = 0,
        SCROLLING_STATE_UP = 1,
        SCROLLING_STATE_DOWN = 2,
        SCROLLING_STATE_LEFT = 3,
        SCROLLING_STATE_RIGHT = 4,
    };
    Asura_GUIMenu_Widget_ListView_Grid(Asura_GUIMenu_Widget_ListView &xListView);
    virtual void Update();
    virtual void Render();
    virtual Asura_GUIMenu_Widget_ListView::ListViewTypeEnum GetType() const;
    virtual void Copy(const Asura_GUIMenu_Widget_ListView_Type_Interface *pxSource);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_GUIMenu_Root *pxParentObject, unsigned int uChunkVersion);
    virtual unsigned int ProcessInputActivity(const Asura_GUIMenu_Input &xInput);
    typedef Asura_GUIMenu_Widget_ListView_Type_Interface PARENT;
private:
    /* 0x0018 */ int m_iNumVisibleRows;
    /* 0x001C */ int m_iNumVisibleColumns;
    /* 0x0020 */ int m_iNumColumns;
    /* 0x0024 */ Asura_GUIMenu_Widget_ListView_Grid::ScrollingState m_eScrollingState;
    /* 0x0028 */ __int64 m_xScrollStartTimeMS;
    /* 0x0030 */ __int64 m_xScrollTransitionTotalTimeMS;
    /* 0x0038 */ float m_fScrollTransitionStartValue;
    /* 0x003C */ float m_fScrollTransitionEndValue;
    /* 0x0040 */ float m_fScrollOffsetX;
    /* 0x0044 */ float m_fScrollOffsetY;
};
