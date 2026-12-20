#pragma once

#include "Rendering/Asura_Colour.h"

class Asura_Chunk_Stream;

struct Asura_DF_Font_Settings {
    // match: 0x00F8ED90
    Asura_DF_Font_Settings()
    {
        SetToDefaults();
    }
    // match: 0x00F8EE10
    void SetToDefaults()
    {
        m_bOutline = false;
        m_bAntiAlias = true;
        m_bOuterGlow = false;
        m_fAntiAliasDistance = 0.05f;
        m_fOutlineHalfThickness = 0.015f;
        m_xOutlineColour = Asura_RGBA(0.0f, 0.0f, 0.0f, 1.0f);
        m_fOuterGlowMin = 0.3f;
        m_fOuterGlowMax = 0.5f;
        m_xOuterGlowColour = Asura_RGBA(0.0f, 0.0f, 0.0f, 1.0f);
        m_fInnerAlpha = 1.0f;
        m_fTolerance = 0.5f;
        m_bDrawEffectsMultipass = false;
        m_bDropShadow = false;
        m_fDropShadowOffsetX = 0.0f;
        m_fDropShadowOffsetY = 0.0f;
        m_fDropShadowMin = 0.3f;
        m_fDropShadowMax = 0.6f;
        m_xDropShadowColour = Asura_RGBA(0.0f, 0.0f, 0.0f, 1.0f);
    }
    // match: 0x00F8F000
    void Copy(const Asura_DF_Font_Settings &xSource)
    {
        m_bOutline = xSource.m_bOutline;
        m_bAntiAlias = xSource.m_bAntiAlias;
        m_bOuterGlow = xSource.m_bOuterGlow;
        m_fAntiAliasDistance = xSource.m_fAntiAliasDistance;
        m_fOutlineHalfThickness = xSource.m_fOutlineHalfThickness;
        m_xOutlineColour = xSource.m_xOutlineColour;
        m_fOuterGlowMin = xSource.m_fOuterGlowMin;
        m_fOuterGlowMax = xSource.m_fOuterGlowMax;
        m_xOuterGlowColour = xSource.m_xOuterGlowColour;
        m_fInnerAlpha = xSource.m_fInnerAlpha;
        m_fTolerance = xSource.m_fTolerance;
        m_bDrawEffectsMultipass = xSource.m_bDrawEffectsMultipass;
        m_bDropShadow = xSource.m_bDropShadow;
        m_fDropShadowOffsetX = xSource.m_fDropShadowOffsetX;
        m_fDropShadowOffsetY = xSource.m_fDropShadowOffsetY;
        m_fDropShadowMin = xSource.m_fDropShadowMin;
        m_fDropShadowMax = xSource.m_fDropShadowMax;
        m_xDropShadowColour = xSource.m_xDropShadowColour;
    }
    void ReadFromChunkStream(Asura_Chunk_Stream &);

    bool m_bOutline;
    bool m_bAntiAlias;
    bool m_bOuterGlow;
    float m_fAntiAliasDistance;
    float m_fOutlineHalfThickness;
    Asura_RGBA m_xOutlineColour;
    float m_fOuterGlowMin;
    float m_fOuterGlowMax;
    Asura_RGBA m_xOuterGlowColour;
    float m_fInnerAlpha;
    float m_fTolerance;
    bool m_bDrawEffectsMultipass;
    bool m_bDropShadow;
    float m_fDropShadowOffsetX;
    float m_fDropShadowOffsetY;
    float m_fDropShadowMin;
    float m_fDropShadowMax;
    Asura_RGBA m_xDropShadowColour;
};
