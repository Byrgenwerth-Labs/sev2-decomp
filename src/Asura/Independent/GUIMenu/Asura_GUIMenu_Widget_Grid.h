#pragma once

#include "GUIMenu/Asura_GUIMenu_Animator.h"
#include "GUIMenu/Asura_GUIMenu_CommandManager.h"
#include "GUIMenu/Asura_GUIMenu_Root.h"
#include "GUIMenu/Asura_GUIMenu_Widget_Base.h"

class Asura_Bounding_Rectangle;
class Asura_Chunk_Stream;
class Asura_GUIMenu_Element_Path;
class Asura_GUIMenu_Widget_Group;
struct Asura_Message_GUIMenu_Notify;
class Asura_Vector_2;

// vtable: 0x01970450
// pdbx: 0x24E43, 372 bytes, vtable 0x01970450
class Asura_GUIMenu_Widget_Grid : public Asura_GUIMenu_Widget_Base {
public:
    Asura_GUIMenu_Widget_Grid();
    virtual ~Asura_GUIMenu_Widget_Grid();
    virtual void Render(unsigned int uState);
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
    virtual unsigned int ProcessInputActivity(const Asura_GUIMenu_Input &xInput);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_GUIMenu_Root *pxParentObject, unsigned int uChunkVersion);
    void SetTemplateGroup(Asura_GUIMenu_Widget_Group *pxGroup);
    void BuildTemplateGroups();
    void DeleteTemplateGroups();
    void SetSelectionIndex(int iSelectedIndex);
    void SetMaxColumns(unsigned int);
    unsigned int GetMaxColumns();
    void SetMaxRows(unsigned int);
    unsigned int GetMaxRows();
    virtual void ProcessTriggerEvent(Asura_GUIMenu_Trigger::Event_Type eEvent, bool bPassToChildren);
    Asura_GUIMenu_Widget_Group *GetTemplateGroup();
    Asura_GUIMenu_Element_Path *GetRowScrollbar();
    // match: 0x00FCD880
    void SetRowScrollbar(Asura_GUIMenu_Element_Path *pxPath) { m_pxRowScrollBar = pxPath; }
    Asura_GUIMenu_Element_Path *GetColumnScrollbar();
    // match: 0x00FCD8D0
    void SetColumnScrollbar(Asura_GUIMenu_Element_Path *pxPath) { m_pxColumnScrollBar = pxPath; }
    virtual bool RemoveFromThisContainer(Asura_GUIMenu_Root *pxObject);
protected:
    void CreateTemplateChildren(Asura_GUIMenu_Root *pxSourceRoot, Asura_GUIMenu_Root *pxDestRoot);
    void LayoutTemplateGroups();
    bool ProcessCellSelection(const unsigned int uButtonPresses);
    void DoClickActions(unsigned int uButton);
    virtual void SetupDefaultElements();
    bool IsCreatedFromTemplate(Asura_GUIMenu_Root *pxRoot) const;
    bool IsTemplateOrCreatedFromTemplate(Asura_GUIMenu_Root *pxRoot) const;
    void InitialisePopulationIndexes(Asura_GUIMenu_Root *pxRoot, int iIndex);
    bool GetPopulationResult(Asura_GUIMenu_Root *pxRoot);
    virtual void RenderFunctionalAdditionalInfo(unsigned int &uRow, unsigned int uCol);
    Asura_GUIMenu_Widget_Group *GetGroupFromIndex(unsigned int uIndex);
    int CalcIndexFromColumnRow(int iColumn, int iRow);
    bool CalcValidColumnRowFromIndex(int iIndex, int &iColumn, int &iRow);
    void MakeBestSelection(unsigned int uButtonDir);
    bool IsIndexValid(int iIndex);
    void CalculateOriginOffset(Asura_Bounding_Rectangle xCellBounds);
    void ForceSelectedIndexVisible(Asura_Bounding_Rectangle xCellBounds);
    bool UpdateScrollbar(Asura_GUIMenu_Element_Path *pxPath, Asura_Vector_2 xCursorPos);
    int GetNumItems() const;
public:
    typedef Asura_GUIMenu_Widget_Base PARENT;
private:
    /* 0x00FC */ Asura_GUIMenu_Widget_Group *m_pxGroupTemplate;
    /* 0x0100 */ unsigned int m_uGridColumnCount;
    /* 0x0104 */ unsigned int m_uGridRowCount;
    /* 0x0108 */ bool m_bSelectedItemAlwaysHilited;
    /* 0x0109 */ bool m_bRememberLastSelection;
    /* 0x010A */ bool m_bTemplateGroupBuilt;
    /* 0x010B */ bool m_bEnableScrolling;
    /* 0x010C */ Asura_GUIMenu_Widget_Group **m_ppxGroupEntrys;
    /* 0x0110 */ int m_iSelectedIndex;
    /* 0x0114 */ int m_iColumn;
    /* 0x0118 */ int m_iRow;
    /* 0x011C */ int m_iMaxItems;
    /* 0x0120 */ int m_iLastSelectedColumn;
    /* 0x0124 */ int m_iLastSelectedRow;
    /* 0x0128 */ Asura_Bounding_Rectangle m_xTemplateUnscaledBounds;
    /* 0x0138 */ Asura_Vector_2 m_xOrigin;
    /* 0x0140 */ Asura_Vector_2 m_xOriginPosOffset;
    /* 0x0148 */ Asura_Vector_2 m_xActualPosOffset;
    /* 0x0150 */ Asura_Vector_2 m_xSlope;
    /* 0x0158 */ Asura_GUIMenu_Element_Path *m_pxRowScrollBar;
    /* 0x015C */ Asura_GUIMenu_Element_Path *m_pxColumnScrollBar;
    /* 0x0160 */ float m_fDragDelta;
    /* 0x0164 */ Asura_GUIMenu_Element_Path *m_pxDraggingBar;
    /* 0x0168 */ Asura_GUIMenu_ButtonSettings_Manager m_xCommandManager;
    /* 0x0170 */ bool m_bUpdateSelectionPos;
};
