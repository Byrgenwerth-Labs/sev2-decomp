#pragma once

#include "GUIMenu/Asura_GUIMenu_CommandConsole.h"
#include "GUIMenu/Asura_GUIMenu_Element_Base.h"

class Asura_Bounding_Rectangle;
class Asura_Chunk_Stream;
class Asura_GUIMenu_Root;

// guess: Asura_GUIMenu_Element_Custom: out-of-line functions in Asura_GUIMenu_Element_Custom.cpp (8)
// vtable: 0x01969D00
class Asura_GUIMenu_Element_Custom : public Asura_GUIMenu_Element_Base {
public:
    typedef Asura_GUIMenu_Element_Base PARENT;
    Asura_GUIMenu_Element_Custom();
    virtual ~Asura_GUIMenu_Element_Custom();
    virtual void Render(unsigned int uState);
    virtual void Render(unsigned int uState, const Asura_Bounding_Rectangle &xBounds);
    virtual void Copy(const Asura_GUIMenu_Root *pxSource);
    virtual void Update(float fElapsedTime);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_GUIMenu_Root *pxParentObject, unsigned int uChunkVersion);
    void RenderAllChildren();
    float GetUpdateElapsedTime();
    unsigned int GetRenderState();
    static Asura_GUIMenu_Element_Custom *GetCurrentCustomElement();
private:
    /* 0x00B0 */ Asura_GUIMenu_ConsoleCmd m_xRenderFunc;
    /* 0x00CC */ Asura_GUIMenu_ConsoleCmd m_xUpdateFunc;
    /* 0x00E8 */ float m_fUpdateElapsedTime;
    /* 0x00EC */ unsigned int m_uRenderState;
    static Asura_GUIMenu_Element_Custom *s_pxCurrentCustomElement;
};
