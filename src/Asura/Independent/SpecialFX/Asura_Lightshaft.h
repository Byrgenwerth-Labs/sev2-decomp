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
    friend class Asura_LightShaft_System; friend class Asura_ClientEntity_LightShaft;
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


// match: 0x011E08C0
// Asura_LightShaft::Asura_LightShaft
inline Asura_LightShaft::Asura_LightShaft()
{
    ResetToDefaults();
}

// match: 0x011DF040
// Asura_LightShaft::ResetToDefaults
inline void Asura_LightShaft::ResetToDefaults()
{
    m_xPos = Asura_Vector_3(0.0f, 0.0f, 0.0f);
    m_xOrient.Identity();
    m_afDistances[0] = 0.0f;
    m_afDistances[1] = 10.0f;

    m_afRadii[0] = 0.0f;
    m_afRadii[1] = 2.5f;

    m_axColours[0] = Asura_RGBA(1.0f, 1.0f, 1.0f, 1.0f);
    m_axColours[1] = Asura_RGBA(0.0f, 0.0f, 0.0f, 1.0f);

    m_aiTextureIndices[0] = ASURA_TEXTURE_NONE;
    m_aiTextureIndices[1] = ASURA_TEXTURE_NONE;

    m_afTextureUScales[0] = 1.0f;
    m_afTextureUScales[1] = 1.0f;

    m_afTextureScrollRates[0] = 0.0f;
    m_afTextureScrollRates[1] = 0.0f;

    m_fDistFadeStart = 150.0f;
    m_fDistFadeRange = 10.0f;
    m_fCloseFadeStart = 0.0f;
    m_fCloseFadeRange = 10.0f;

    m_iCoronaTextureIndex = ASURA_TEXTURE_NONE;
    m_fCoronaSize = 3.0f;
    m_fCoronaAngleRange = 0.6f;
    m_fCoronaDepth = 2.0f;
    m_xCoronaColour = Asura_RGBA(1.0f, 1.0f, 1.0f, 1.0f);
    m_xInheritedColour = Asura_RGBA(1.0f, 1.0f, 1.0f, 1.0f);

    m_bEnabled = true;

    m_pxPreRenderFunctor = NULL;
}

// match: 0x011E1D00
// Asura_LightShaft::GetBoundingBox
inline const Asura_Bounding_Box &Asura_LightShaft::GetBoundingBox() const
{
    return m_xBB;
}

// match: 0x00DB47A0
inline void Asura_LightShaft::SetPosition(const Asura_Vector_3 &xInput) { m_xPos = xInput; }
// match: 0x00DB4800
inline void Asura_LightShaft::SetOrientation(const Asura_Matrix_3x3 &xInput) { m_xOrient = xInput; }

// match: 0x00DB3B30
inline void Asura_LightShaft::SetEnable(bool bEnable) { m_bEnabled = bEnable; }
// match: 0x00DB5010
inline void Asura_LightShaft::SetInheritedColour(Asura_RGBA xCol) { m_xInheritedColour = xCol; }
