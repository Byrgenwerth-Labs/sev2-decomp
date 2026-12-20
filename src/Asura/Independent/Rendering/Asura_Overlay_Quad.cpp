#include "Rendering/Asura_Overlay_Quad.h"






















// match: 0x0115C4B0
// Asura_Overlay_Quad::SetRectUV
void Asura_Overlay_Quad::SetRectUV(float tlu, float tlv, float du, float dv)
{
    U[0] = tlu;
    V[0] = tlv;

    U[1] = tlu + du;
    V[1] = tlv;

    U[2] = tlu + du;
    V[2] = tlv + dv;

    U[3] = tlu;
    V[3] = tlv + dv;

}
// match: 0x0115C590
// Asura_Overlay_Quad::SetRectXY
void Asura_Overlay_Quad::SetRectXY(float tlx, float tly, float dx, float dy)
{
    X[0] = tlx;
    Y[0] = tly;

    X[1] = tlx + dx;
    Y[1] = tly;

    X[2] = tlx + dx;
    Y[2] = tly + dy;

    X[3] = tlx;
    Y[3] = tly + dy;

    m_bNonRotated = true;
}



// match: 0x0115C670
// Asura_Overlay_Quad::SetClippedRectXY
void Asura_Overlay_Quad::SetClippedRectXY(float fX, float fY, float fWidth, float fHeight, float fMinX, float fMinY, float fMaxX, float fMaxY)
{
    if ((fX >= fMinX) && (fY >= fMinY) && ((fX + fWidth) <= fMaxX) && ((fY + fHeight) <= fMaxY)) {
        SetRectXY(fX, fY, fWidth, fHeight);
        return;
    }

    float fXNew = fX;
    float fYNew = fY;
    float fWidthNew = fWidth;
    float fHeightNew = fHeight;

    if (fXNew < fMinX) {
        fXNew = fMinX;
        fWidthNew = (fX - fXNew) + fWidth;
    }

    if (fYNew < fMinY) {
        fYNew = fMinY;
        fHeightNew = (fY - fYNew) + fHeight;
    }

    if ((fXNew + fWidthNew) > fMaxX) {
        fWidthNew = fMaxX - fXNew;
    }

    if ((fYNew + fHeightNew) > fMaxY) {
        fHeightNew = fMaxY - fYNew;
    }

    if ((fWidthNew <= 0.0f) || (fHeightNew <= 0.0f)) {
        for (int ctr = 0; ctr < 4; ctr++) {
            U[ctr] = V[ctr] = X[ctr] = Y[ctr] = 0.0f;
        }
        return;
    }

    float fU, fV, fUWidth, fVWidth;
    fU = U[0];
    fUWidth = U[1] - U[0];

    fV = V[0];
    fVWidth = V[3] - V[0];

    float fUXGradient = fUWidth / fWidth;
    float fVYGradient = fVWidth / fHeight;

    if (fUXGradient == 0.0f) {
        fUXGradient = 1e-9f;
    }
    if (fVYGradient == 0.0f) {
        fVYGradient = 1e-9f;
    }

    float fUXOrigin = fX - (fU / fUXGradient);
    float fVYOrigin = fY - (fV / fVYGradient);

    fUWidth = fWidthNew * fUXGradient;
    fVWidth = fHeightNew * fVYGradient;
    fU = (fXNew - fUXOrigin) * fUXGradient;
    fV = (fYNew - fVYOrigin) * fVYGradient;

    SetRectUV(fU, fV, fUWidth, fVWidth);

    SetRectXY(fXNew, fYNew, fWidthNew, fHeightNew);
}


// match: 0x0115CAB0
// Asura_Overlay_Quad::SetRotatedRectXY
void Asura_Overlay_Quad::SetRotatedRectXY(float fX, float fY, float fWidth, float fHeight, float fTheta)
{
    float fHalfWidth = fWidth * 0.5f;
    float fHalfHeight = fHeight * 0.5f;
    float fSineTheta = Asura_Maths::Sine(fTheta);
    float fCosTheta = Asura_Maths::Cosine(fTheta);

    SetRectXY(-fHalfWidth, -fHalfHeight, fWidth, fHeight);

    for (unsigned int u = 0; u < 4; ++u) {
        float fNewX = (fCosTheta * X[u] + fX) - (fSineTheta * Y[u]);
        float fNewY = (fCosTheta * Y[u] + fY) + (fSineTheta * X[u]);

        X[u] = fNewX;
        Y[u] = fNewY;
    }

    m_bNonRotated = false;
}


// match: 0x0115CC70
// Asura_Overlay_Quad::SetGouraudColour
void Asura_Overlay_Quad::SetGouraudColour(unsigned int uGouraudColourTL, unsigned int uGouraudColourTR, unsigned int uGouraudColourBL, unsigned int uGouraudColourBR)
{
    m_bGouraudShaded = true;
    GouraudColour[0] = uGouraudColourTL;
    GouraudColour[1] = uGouraudColourTR;
    GouraudColour[2] = uGouraudColourBR;
    GouraudColour[3] = uGouraudColourBL;
}

// match: 0x0115CCE0
// Asura_Overlay_Quad::Render
void Asura_Overlay_Quad::Render(bool bResetGouraudAndRotated)
{
    Platform_Render();
    if (bResetGouraudAndRotated) {
        m_bGouraudShaded = false;
        m_bNonRotated = false;
        m_eTextureOp = ASURA_TEXTUREOP_SINGLE_PASS;
    }
}
