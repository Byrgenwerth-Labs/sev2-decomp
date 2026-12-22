#pragma once

#include "GUIMenu/Asura_GUIMenu_Element_Base.h"

class Asura_Animation;
class Asura_Bounding_Rectangle;
class Asura_Chunk_Stream;
class Asura_Euler_3;
class Asura_GUIMenu_Root;
class Asura_RGBA;
class Asura_Vector_3;

// vtable: 0x01969AA8
class Asura_GUIMenu_Element_Animation : public Asura_GUIMenu_Element_Base {
public:
    typedef Asura_GUIMenu_Element_Base PARENT;
    Asura_GUIMenu_Element_Animation();
    virtual ~Asura_GUIMenu_Element_Animation();
    virtual void Update(float fElapsedTime);






































    // match: 0x00F7FB90
    virtual void Render(unsigned int uState) { PARENT::Render(uState); }
    virtual void Render(unsigned int uState, const Asura_Bounding_Rectangle &xBounds);
    virtual void Copy(const Asura_GUIMenu_Root *pxSource);
    void DeleteAnimation();
    void SetupAnimation();
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_GUIMenu_Root *pxParentObject, unsigned int uChunkVersion);
    unsigned int GetAnimFlags() const { return m_uAnimFlags; } // match: 0x00FD07F0
    unsigned int GetSkinID(unsigned int uSkinIndex) const;
    unsigned int GetAnimID() const { return m_uAnimID; } // match: 0x00FD0830
    Asura_Animation *GetAnim() const;
    const Asura_Vector_3 &GetCameraOffset() const;
    const Asura_Euler_3 &GetRotationSpeed() const;
    const Asura_Euler_3 &GetRenderOrient() const;
    const Asura_Vector_3 &GetSkinOffset() const;
    const Asura_Euler_3 &GetCameraOrient() const;
    void SetRotationSpeed(const Asura_Euler_3 &);
    void SetCameraOffset(const Asura_Vector_3 &);
    void SetRenderOrient(const Asura_Euler_3 &);
    void SetSkinOffset(const Asura_Vector_3 &);
    void SetCameraOrient(const Asura_Euler_3 &);
    void SetAmbient(const Asura_RGBA &xColour);
    void SetSkin(unsigned int uSkinID, unsigned int uSkinIndex);
    void SetAnim(unsigned int uAnimID, unsigned int uAnimFlags);
protected:
    void PlayAnim(unsigned int uAnimID, unsigned int uAnimFlags);
    /* 0x00B0 */ Asura_Animation *m_pxAnimation;
    /* 0x00B4 */ unsigned int m_uSkinID;
    /* 0x00B8 */ unsigned int m_uAnimID;
    /* 0x00BC */ unsigned int m_uAnimFlags;
    /* 0x00C0 */ float m_fFOVAngle;
    /* 0x00C4 */ float m_fZoomLevel;
    /* 0x00C8 */ Asura_Vector_3 m_xCameraOffset;
    /* 0x00D4 */ Asura_Euler_3 m_xRenderOrient;
    /* 0x00E0 */ Asura_Vector_3 m_xSkinOffset;
    /* 0x00EC */ Asura_Euler_3 m_xCameraOrient;
    /* 0x00F8 */ Asura_Euler_3 m_xRotationSpeed;
    /* 0x0104 */ bool m_bUseVerticalFOV;
    /* 0x0105 */ bool m_bStretch;
};
