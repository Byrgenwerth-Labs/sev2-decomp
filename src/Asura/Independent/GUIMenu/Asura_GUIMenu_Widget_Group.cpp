#include "GUIMenu/Asura_GUIMenu_Includes.h"
#include "GUIMenu/Asura_GUIMenu_Widget_Group.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"

























// match: 0x00FCF900
// Asura_GUIMenu_Widget_Group::Asura_GUIMenu_Widget_Group
Asura_GUIMenu_Widget_Group::Asura_GUIMenu_Widget_Group()
{
    m_usType = ASURA_GUIMENU_TYPEID_WIDGET_GROUP;
    SetCanBeSelectable(false);
    m_uLinkedID = 0;
    m_bTemplateGroup = false;
    m_bCreatedFromTemplate = false;
}




// match: 0x00FCFA70
// Asura_GUIMenu_Widget_Group::~Asura_GUIMenu_Widget_Group
Asura_GUIMenu_Widget_Group::~Asura_GUIMenu_Widget_Group()
{
}






// match: 0x00FCFAD0
// Asura_GUIMenu_Widget_Group::Render
void Asura_GUIMenu_Widget_Group::Render(unsigned int uState)
{
    if (IsRenderingDisabled()) {
        return;
    }

    const unsigned int uContainerCount = GetContainerCount();
    for (unsigned int u = 0; u < uContainerCount; ++u) {
        if (m_ppxContainerParts[u]->IsWidget()) {
            m_ppxContainerParts[u]->Render(uState);
        } else {
            m_ppxContainerParts[u]->Render(uState | ASURA_GUIMENU_WIDGET_STATE_DEFAULT);
        }
    }
}










// match: 0x00FCFC00
// Asura_GUIMenu_Widget_Group::FindSelectableWidgetAtPos
Asura_GUIMenu_Widget_Base *Asura_GUIMenu_Widget_Group::FindSelectableWidgetAtPos(const Asura_Vector_2 &xPos)
{
    if (IsRenderingDisabled()) {
        return NULL;
    } else {
        return Asura_GUIMenu_Root::FindSelectableWidgetAtPos(xPos);
    }
}








// match: 0x00FCFC70
// Asura_GUIMenu_Widget_Group::ReadFromChunkStream
void Asura_GUIMenu_Widget_Group::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_GUIMenu_Root *pxParentObject, unsigned int uChunkVersion)
{
    PARENT::ReadFromChunkStream(xStream, pxParentObject, 0xFFFFFFFFu);

    SetCanBeSelectable(false);

    if (uChunkVersion >= 1) {
        xStream >> m_uLinkedID;
    }

    if (uChunkVersion >= 2) {
        xStream >> m_bTemplateGroup;
    }

    ReadAllChildObjects(xStream, this);
}





























































// match: 0x00FCFD30
// Asura_GUIMenu_Widget_Group::SetupDefaultElements
void Asura_GUIMenu_Widget_Group::SetupDefaultElements()
{
}

// match: 0x00FCFD70
// Asura_GUIMenu_Widget_Group::FindBestWidget
Asura_GUIMenu_Widget_Base *Asura_GUIMenu_Widget_Group::FindBestWidget() const
{
    Asura_GUIMenu_Widget_Base *pxBestWidget = NULL;

    const unsigned int uContainerCount = GetContainerCount();
    for (unsigned int i = 0; i < uContainerCount; ++i) {
        unsigned int uType = m_ppxContainerParts[i]->GetType();

        if (uType >= ASURA_GUIMENU_TYPEID_WIDGET_BEGIN && uType <= ASURA_GUIMENU_TYPEID_PROJECT_SPECIFIC_WIDGET_END) {
            Asura_GUIMenu_Widget_Base *pxWidget = static_cast<Asura_GUIMenu_Widget_Base *>(m_ppxContainerParts[i]);
            bool bIsNotSelectable = !pxWidget->IsSelectable();

            Asura_GUIMenu_Root *pxParent = pxWidget->GetParentObject();
            while (pxParent != NULL) {
                if (pxParent->IsWidget()) {
                    Asura_GUIMenu_Widget_Base *pxParentWidget = static_cast<Asura_GUIMenu_Widget_Base *>(pxParent);
                    bIsNotSelectable |= pxParentWidget->IsHiddenByConditionVar();
                }
                pxParent = pxParent->GetParentObject();
            }

            if (!bIsNotSelectable) {
                if (pxWidget->GetContainerCount() > 0) {
                    if (pxBestWidget != NULL) {
                        if (pxWidget->GetType() == ASURA_GUIMENU_TYPEID_WIDGET_BUTTON) {
                            if (pxBestWidget->GetType() == ASURA_GUIMENU_TYPEID_WIDGET_BUTTON) {
                                unsigned int uNumLinksBestWidget = 0;
                                unsigned int uNumLinksNewWidget = 0;
                                for (unsigned int u = 0; u < ASURA_GUIMENU_UI_NAV_EXIT_MAX; ++u) {
                                    if (pxBestWidget->GetNavExitID(static_cast<Asura_GUIMenu_Navigation_Exit>(u))) {
                                        ++uNumLinksBestWidget;
                                    }
                                    if (pxWidget->GetNavExitID(static_cast<Asura_GUIMenu_Navigation_Exit>(u))) {
                                        ++uNumLinksNewWidget;
                                    }
                                }
                                if (uNumLinksNewWidget > uNumLinksBestWidget) {
                                    pxBestWidget = pxWidget;
                                }
                            } else {
                                pxBestWidget = pxWidget;
                            }
                        }
                    } else {
                        pxBestWidget = pxWidget;
                    }
                }
            }
        }
    }
    return pxBestWidget;
}
