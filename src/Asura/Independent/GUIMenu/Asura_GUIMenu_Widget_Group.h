#pragma once

#include "GUIMenu/Asura_GUIMenu_Widget_Base.h"

class Asura_Chunk_Stream;
class Asura_GUIMenu_Root;
class Asura_Vector_2;









































// vtable: 0x019705D8
class Asura_GUIMenu_Widget_Group : public Asura_GUIMenu_Widget_Base {
public:
    Asura_GUIMenu_Widget_Group();
    virtual ~Asura_GUIMenu_Widget_Group();
    virtual void Render(unsigned int uState);
    virtual Asura_GUIMenu_Widget_Base *FindSelectableWidgetAtPos(const Asura_Vector_2 &xPos);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_GUIMenu_Root *pxParentObject, unsigned int uChunkVersion);
    Asura_GUIMenu_Widget_Base *FindBestWidget() const;
    // match: 0x00FCBD90
    // Asura_GUIMenu_Widget_Group::EnableTemplateGroup
    void EnableTemplateGroup(bool bEnable) { m_bTemplateGroup = bEnable; }
    // match: 0x00FCD920
    // Asura_GUIMenu_Widget_Group::IsTemplateGroup
    bool IsTemplateGroup() { return m_bTemplateGroup; }
    // match: 0x00FCF270
    // Asura_GUIMenu_Widget_Group::CreatedFromTemplate
    void CreatedFromTemplate(bool bCreated) { m_bCreatedFromTemplate = bCreated; }
    // match: 0x00FCDA20
    // Asura_GUIMenu_Widget_Group::HasBeenCreatedFromTemplate
    bool HasBeenCreatedFromTemplate() { return m_bCreatedFromTemplate; }
protected:
    virtual void SetupDefaultElements();
    typedef Asura_GUIMenu_Widget_Base PARENT;
private:
    /* 0x00FC */ unsigned int m_uLinkedID;
    /* 0x0100 */ bool m_bTemplateGroup;
    /* 0x0101 */ bool m_bCreatedFromTemplate;
};
