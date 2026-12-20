#include "Asura_GUIMenu_Element_Custom.h"

// data: 0x01BAAC94
Asura_GUIMenu_Element_Custom *Asura_GUIMenu_Element_Custom::s_pxCurrentCustomElement = NULL;



















// match: 0x00F81EB0
Asura_GUIMenu_Element_Custom::Asura_GUIMenu_Element_Custom()
{
    m_usType = ASURA_GUIMENU_TYPEID_ELEMENT_CUSTOM;


}



// match: 0x00F81FB0
Asura_GUIMenu_Element_Custom::~Asura_GUIMenu_Element_Custom()
{

}



// match: 0x00F82030
void Asura_GUIMenu_Element_Custom::Copy(const Asura_GUIMenu_Root *pxSource)
{
    PARENT::Copy(pxSource);
}


// match: 0x00F82090
void Asura_GUIMenu_Element_Custom::Update(float fElapsedTime)
{


    PARENT::Update(fElapsedTime);

    if (!m_xUpdateFunc.IsBlank()) {

        s_pxCurrentCustomElement = this;
        m_fUpdateElapsedTime = fElapsedTime;
        m_xUpdateFunc.Execute(NULL, NULL);
    }
}


// match: 0x00F82140
void Asura_GUIMenu_Element_Custom::Render(unsigned int uState)
{
    PARENT::Render(uState);

    if (!m_xRenderFunc.IsBlank()) {

        s_pxCurrentCustomElement = this;
        m_uRenderState = uState;
        m_xRenderFunc.Execute(NULL, NULL);
    }
}

// match: 0x00F821E0
void Asura_GUIMenu_Element_Custom::Render(unsigned int uState, const Asura_Bounding_Rectangle &xBounds)
{

}



// match: 0x00F82220
void Asura_GUIMenu_Element_Custom::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_GUIMenu_Root *pxParentObject, unsigned int uChunkVersion)
{

    PARENT::ReadFromChunkStream(xStream, pxParentObject, 0xFFFFFFFF);

    m_xRenderFunc.ReadFromChunkStream(xStream);
    m_xUpdateFunc.ReadFromChunkStream(xStream);


    ReadAllChildObjects(xStream, this);
}
































// match: 0x00F822C0
void Asura_GUIMenu_Element_Custom::RenderAllChildren()
{

    for (unsigned int u = 0; u < GetContainerCount(); ++u) {

        Asura_GUIMenu_Root *pxItem = GetContainerItem(u);

        if (pxItem) {


            pxItem->Update(m_fUpdateElapsedTime);
            pxItem->Render(0);
        }
    }
}
