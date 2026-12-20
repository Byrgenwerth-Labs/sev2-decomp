#include "Rendering/Asura_DF_Font_Settings.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"














// match: 0x0114A770
void Asura_DF_Font_Settings::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;

    xStream >> uVersion;


    xStream >> m_fTolerance;


    xStream >> m_bAntiAlias;
    xStream >> m_fAntiAliasDistance;


    xStream >> m_bOuterGlow;
    xStream >> m_fOuterGlowMin;
    xStream >> m_fOuterGlowMax;

    xStream >> m_xOuterGlowColour.m_fR;
    xStream >> m_xOuterGlowColour.m_fG;
    xStream >> m_xOuterGlowColour.m_fB;
    xStream >> m_xOuterGlowColour.m_fA;

    xStream >> m_fInnerAlpha;


    xStream >> m_bOutline;
    xStream >> m_fOutlineHalfThickness;

    xStream >> m_xOutlineColour.m_fR;
    xStream >> m_xOutlineColour.m_fG;
    xStream >> m_xOutlineColour.m_fB;
    xStream >> m_xOutlineColour.m_fA;

    if (uVersion >= 1u) {

        xStream >> m_bDropShadow;
        xStream >> m_fDropShadowOffsetX;
        xStream >> m_fDropShadowOffsetY;
        xStream >> m_fDropShadowMin;
        xStream >> m_fDropShadowMax;

        xStream >> m_xDropShadowColour.m_fR;
        xStream >> m_xDropShadowColour.m_fG;
        xStream >> m_xDropShadowColour.m_fB;
        xStream >> m_xDropShadowColour.m_fA;
    }

    if (uVersion >= 2u) {

        xStream >> m_bDrawEffectsMultipass;
    }
}
