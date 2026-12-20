#pragma once

#include "Collections/Deprecated/Asura_HashTree.h"
#include "GUIMenu/Asura_GUIMenu_Root.h"
#include "GUIMenu/Asura_GUIMenu_Widget_Base.h"

class Asura_Chunk_Stream;
class Asura_GUIMenu_ConsoleCmd;
class Asura_GUIMenu_Widget_ListBox;
struct Asura_Message_GUIMenu_Notify;

// vtable: 0x01970198
// guess: Asura_GUIMenu_Widget_DropDown: out-of-line functions in Asura_GUIMenu_Widget_DropDown.cpp (31)
// pdbx: 0x24E45, 316 bytes, vtable 0x01970198
class Asura_GUIMenu_Widget_DropDown : public Asura_GUIMenu_Widget_Base {
public:
    Asura_GUIMenu_Widget_DropDown();
    virtual ~Asura_GUIMenu_Widget_DropDown();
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
    virtual void RenderFunctionalAdditionalInfo(unsigned int &uRow, unsigned int uCol);
    virtual bool AddToThisContainer(Asura_GUIMenu_Root *pxObject);
    virtual bool RemoveFromThisContainer(Asura_GUIMenu_Root *pxObject);
    virtual void ChildIDChanged(unsigned int uOldID, unsigned int uNewID);
    bool IsDropDownShown();
    Asura_GUIMenu_ConsoleCmd *GetPopulationFunctionForItem(unsigned int uItem);
    Asura_GUIMenu_ConsoleCmd *AddPopulationFunction(unsigned int uItem);
    void RemovePopulationFunction(unsigned int uItem);
    void RemapPopulationFunction(unsigned int uOldID, unsigned int uNewID);
    bool WillConstantlyUpdateVar();
    void ConstantlyUpdateVar(bool);
    typedef bool (__cdecl *IndexValidCallback)(int);
    void RegisterIndexValidCallback(bool (__cdecl *)(int));
    void UnregisterIndexValidCallback();
protected:
    static Asura_GUIMenu_Widget_DropDown *s_pxPopulationDropDown;
    static unsigned int s_uPopulationElementIndex;
    static void AddTextElementCallback(const wchar_t *wszPopulationData);
    static void AddImageElementCallback(const wchar_t *wszPopulationData);
    bool ShouldUsePopulationFunction(const Asura_GUIMenu_ConsoleCmd *pxPopFunction) const;
    void ShowDropDown(bool bShow);
    Asura_GUIMenu_Widget_ListBox *GetListBox();
    void DoClickActions(unsigned int uButton);
    virtual void SetupDefaultElements();
public:
    typedef Asura_GUIMenu_Widget_Base PARENT;
private:
    /* 0x00FC */ bool m_bShowDropDown;
    /* 0x0100 */ unsigned int m_uSelectedIndex;
    /* 0x0104 */ bool m_bInitialised;
    /* 0x0105 */ bool m_bConstantVarUpdate;
    /* 0x0108 */ Asura_TemplateHashTree<Asura_GUIMenu_ConsoleCmd> m_xPopulationFunctionTree;
    /* 0x0128 */ Asura_Bounding_Rectangle m_xOldScaledWorldBounds;
    /* 0x0138 */ bool (__cdecl *m_pfnValidIndexCallback)(int);
};
