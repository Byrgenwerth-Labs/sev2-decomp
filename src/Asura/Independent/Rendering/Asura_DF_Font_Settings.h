#pragma once

#include "Rendering/Asura_Colour.h"

class Asura_Chunk_Stream;

struct Asura_DF_Font_Settings {
    Asura_DF_Font_Settings();
    void SetToDefaults();
    void Copy(const Asura_DF_Font_Settings &xSource);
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
