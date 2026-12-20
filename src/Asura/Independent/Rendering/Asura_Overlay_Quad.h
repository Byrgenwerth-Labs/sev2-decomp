#pragma once

#include "Rendering/Asura_RenderStates.h"

class Asura_Overlay_Quad {
public:
    // match: 0x00CF0650
    // Asura_Overlay_Quad::Asura_Overlay_Quad
    Asura_Overlay_Quad()
        : m_eTextureOp(ASURA_TEXTUREOP_SINGLE_PASS)
        , m_bGouraudShaded(false)
        , m_bNonRotated(false)
    {
    }

    float X[4];
    float Y[4];
    float U[4];
    float V[4];
    union {
        unsigned int Colour;
        unsigned int GouraudColour[4];
    };
    int TextureIndex;
    ASURA_TRANSLUCENCY_MODE TranslucencyMode;
    ASURA_TEXTUREOP_ID m_eTextureOp;
    bool m_bGouraudShaded;
    bool m_bNonRotated;

    void SetRectUV(float tlu, float tlv, float du, float dv);
    void SetRectXY(float tlx, float tly, float dx, float dy);
    void SetClippedRectXY(float fX, float fY, float fWidth, float fHeight, float fMinX, float fMinY, float fMaxX, float fMaxY);
    void SetRotatedRectXY(float fX, float fY, float fWidth, float fHeight, float fTheta);
    void SetGouraudColour(unsigned int uGouraudColourTL, unsigned int uGouraudColourTR, unsigned int uGouraudColourBL, unsigned int uGouraudColourBR);
    void Render(bool bResetGouraudAndRotated = true);

private:
    void Platform_Render();
};
