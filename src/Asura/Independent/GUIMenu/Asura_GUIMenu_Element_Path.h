#pragma once

#include "GUIMenu/Asura_GUIMenu_Element_Base.h"

template <typename T> class Asura_Graph;

// vtable: 0x0196A2F8
class Asura_GUIMenu_Element_Path : public Asura_GUIMenu_Element_Base {
public:
    Asura_GUIMenu_Element_Path();
    virtual ~Asura_GUIMenu_Element_Path();
    virtual void Update(float fElapsedTime);
    virtual void Render(unsigned int uState);
    // match: 0x00F8A1A0
    virtual void Render(unsigned int uState, const Asura_Bounding_Rectangle &xBounds) { }
    virtual void Copy(const Asura_GUIMenu_Root *pxSource);
    virtual void CopySpecial(const Asura_GUIMenu_Root *pxSource, Asura_GUIMenu_Root::Copy_Special eCopyType);
    Asura_Vector_2 GetCurrentPathPosition(float fOffset) const;
    void SetCurrentPathValue(float fPosition);
    // match: 0x00FCC250
    float GetCurrentPathValue() { return m_fPosition; }
    float GetPathValueNearestPosition(const Asura_Vector_2 &xPosition, const bool bClampToScreen) const;
    virtual Asura_Vector_2 GetChildPosOffset() const;
    void SetPointArray(const Asura_Vector_2 *pxPointArray, unsigned int uPointCount);
    unsigned int GetNumberOfPoints() const;
    Asura_Vector_2 GetPoint(unsigned int uPoint) const;
    Asura_Graph<Asura_Vector_2> *GetActiveGraphPointer();
    void SetActiveGraphPointer(Asura_Graph<Asura_Vector_2> *pxGraph);
    void FixUpForScrollbar();
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_GUIMenu_Root *pxParentObject, unsigned int uChunkVersion);
private:
    /* 0x00B0 */ Asura_Graph<Asura_Vector_2> *m_pxPath;
    /* 0x00B4 */ float m_fPosition;
    typedef Asura_GUIMenu_Element_Base PARENT;
};
