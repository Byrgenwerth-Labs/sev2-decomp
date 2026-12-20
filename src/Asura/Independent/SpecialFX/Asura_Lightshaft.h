#pragma once

#include "Core/Asura_TextureFlags.h"
#include "Rendering/Asura_Colour.h"

class Asura_Bounding_Box;
class Asura_LightShaft;
class Asura_Matrix_3x3;
class Asura_Vector_3;

// pdbx: 0x1278B, 4 bytes, vtable 0x0195C0F4
class Asura_LightShaftFunctor {
public:
    virtual ~Asura_LightShaftFunctor(); // vtable +0x00
    virtual void Execute(Asura_LightShaft &) = 0; // vtable +0x04
protected:
    Asura_LightShaftFunctor();
private:
    Asura_LightShaftFunctor(const Asura_LightShaftFunctor &);
    Asura_LightShaftFunctor &operator=(const Asura_LightShaftFunctor &);
};

// pdbx: 0x127AA, 220 bytes
class Asura_LightShaft {
public:
    Asura_LightShaft();
    void ResetToDefaults();
    void SetPosition(const Asura_Vector_3 &xInput);
    void SetOrientation(const Asura_Matrix_3x3 &xInput);
    void SetFade(float, float);
    int GetHandle();
    const Asura_Vector_3 &GetPosition() const;
    const Asura_Matrix_3x3 &GetOrient() const;
    const Asura_Bounding_Box &GetBoundingBox() const;
    float GetNearRadius() const;
    float GetNearDistance() const;
    float GetFarRadius() const;
    float GetFarDistance() const;
    const Asura_RGBA &GetNearColour() const;
    const Asura_RGBA &GetFarColour() const;
    int GetTextureIndex(int) const;
    float GetUScale(int) const;
    float GetUScrollRate(int) const;
    float GetDistanceFadeStart() const;
    float GetDistanceFadeDist() const;
    float GetCloseFadeStart() const;
    float GetCloseFadeDist() const;
    int GetCoronaTextureIndex() const;
    float GetCoronaSize() const;
    float GetCoronaDepth() const;
    float GetCoronaAngleRange() const;
    const Asura_RGBA &GetCoronaColour() const;
    bool GetEnable() const;
    const Asura_RGBA &GetInheritedColour() const;
    void SetEnable(bool bEnable);
    void SetInheritedColour(Asura_RGBA xCol);
    void UpdateBoundingBox();
    void Render();
    void SetPreRenderFunctor(Asura_LightShaftFunctor *pxFunctor);
private:
    /* 0x0000 */ int m_iHandle;
    /* 0x0004 */ Asura_Vector_3 m_xPos;
    /* 0x0010 */ Asura_Matrix_3x3 m_xOrient;
    /* 0x0034 */ float m_afRadii[2];
    /* 0x003C */ float m_afDistances[2];
    /* 0x0044 */ Asura_RGBA m_axColours[2];
    /* 0x0064 */ ASURA_TEXTURE_ID m_aiTextureIndices[2];
    /* 0x006C */ float m_afTextureUScales[2];
    /* 0x0074 */ float m_afTextureScrollRates[2];
    /* 0x007C */ float m_fDistFadeStart;
    /* 0x0080 */ float m_fDistFadeRange;
    /* 0x0084 */ float m_fCloseFadeStart;
    /* 0x0088 */ float m_fCloseFadeRange;
    /* 0x008C */ Asura_Bounding_Box m_xBB;
    /* 0x00A4 */ ASURA_TEXTURE_ID m_iCoronaTextureIndex;
    /* 0x00A8 */ float m_fCoronaSize;
    /* 0x00AC */ float m_fCoronaAngleRange;
    /* 0x00B0 */ float m_fCoronaDepth;
    /* 0x00B4 */ Asura_RGBA m_xCoronaColour;
    /* 0x00C4 */ bool m_bEnabled;
    /* 0x00C8 */ Asura_RGBA m_xInheritedColour;
    /* 0x00D8 */ Asura_LightShaftFunctor *m_pxPreRenderFunctor;
};
