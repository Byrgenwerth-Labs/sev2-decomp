#include "Rendering/Asura_Font_System.h"
#include "Rendering/Asura_Font_Special_Effects.h"
#include "Rendering/Asura_Render.h"
#include "Rendering/Asura_Colour.h"
#include "Rendering/Asura_Overlay_Quad.h"
#include "Rendering/Asura_DisplayLimits.h"
#include "Rendering/Asura_Viewport.h"
#include "Camera/Asura_Camera.h"
#include "Core/Asura_LocalisedText.h"
#include "Core/Asura_TextureManagement.h"
#include "Core/Asura_String.h"
#include "Core/Asura_Timers.h"
#include "Debugging/Asura_Assert.h"
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

// data: 0x01A2FE84
float Asura_Font_System::s_fShadowOffsetX = 1.5f;
// data: 0x01A2FE88
float Asura_Font_System::s_fShadowOffsetY = 1.5f;
// data: 0x01A2FE8C
bool Asura_Font_System::s_bUsePlatformYScaleFactor = true;
// data: 0x01A2FE8D
static bool dbg_bUseKerningData = true;
// data: 0x01A2FE90
ASURA_TRANSLUCENCY_MODE Asura_Font_System::s_eTranslucencyMode = static_cast<ASURA_TRANSLUCENCY_MODE>(1);
// data: 0x01A2FE94
bool (__cdecl *Asura_Font_System::s_pfnRenderSpecialEffectCharacterCallback)(Asura_Font_System::Render_Effects_Glyph_Data *) = Asura_Font_System::DefaultRenderSpecialEffects;
// data: 0x01A2FE98
static float dbg_fHeavyDropShadowAlpha = 160.0f;
// data: 0x01A2FE9C
static float dbg_fLightDropShadowAlpha = 64.0f;
// data: 0x01BD1D78
Asura_Font *Asura_Font_System::s_apxFontStorage[6];
// data: 0x01BD1D90
int Asura_Font_System::s_iCurrentFontHandle = 0;
// data: 0x01BD1D94
int Asura_Font_System::s_iDefaultFontHandle = 0;
// data: 0x01BD1D98
bool Asura_Font_System::s_bAnyFontHasLoaded = false;
// data: 0x01BD1D99
bool Asura_Font_System::s_bNextGlyphRequiresProjectRender = false;
// data: 0x01BD1D9A
bool Asura_Font_System::s_bIsFontSRGB = false;
// data: 0x01BD1D9B
static bool dbg_bUseExactPixelBoundaries = false;
// data: 0x01BD1D9C
float Asura_Font_System::s_fLastPrintedYHeight = 0.0f;
// data: 0x01BD1DA0
float Asura_Font_System::s_fLastPrintedXCoord = 0.0f;
// data: 0x01BD1DA4
float Asura_Font_System::s_fMaxPrintedXCoord = 0.0f;
// data: 0x01BD1DA8
float Asura_Font_System::s_fPixelSpacing = 0.0f;
// data: 0x01BD1DAC
float Asura_Font_System::s_fProportionalSpacing = 0.0f;
// data: 0x01BD1DB0
unsigned int Asura_Font_System::s_uCharacterColour = 0u;
// data: 0x01BD1DB4
unsigned int Asura_Font_System::s_uStringColour = 0u;
// data: 0x01BD1DB8
unsigned int Asura_Font_System::s_uCharacterFormat = 0u;







// data: 0x01BD1DD8
Asura_DF_Font_Settings Asura_Font_System::s_xDFFontSettings; // dynamic initializer 0x018C8970



























// match: 0x01156ED0
static bool CursorIsVisible()
{


    return ((Asura_Timers::GetMSecsSinceStart() >> 9) % 2) == 0;



}
// match: 0x01152FD0
static float AdjustCoordToWholePixel(float fStart, bool bForcePixelBoundary)
{
    if (dbg_bUseExactPixelBoundaries || bForcePixelBoundary) {
        fStart = static_cast<float>(Asura_Maths::FloatToInt_Chop((fStart > 0.0f) ? (fStart + 0.5f) : (fStart - 0.5f)));
    }
    return fStart;
}
// pdbx: overlap: the first line entry of Asura_Font_System::Initialise is line 132, but line 130 is the first free one
// match: 0x01152A60
// Asura_Font_System::Initialise
void Asura_Font_System::Initialise()
{
    Asura_Font_System::Project_Initialise();



}





// match: 0x01152AB0
// Asura_Font_System::Shutdown
void Asura_Font_System::Shutdown()
{









    Asura_Font_System::Reset();
    Asura_Font_System::Project_Shutdown();
}
// pdbx: overlap: the first line entry of Asura_Font_System::Reset is line 164, but line 161 is the first free one
// match: 0x01152B00
// Asura_Font_System::Reset
void Asura_Font_System::Reset()
{
    int i;
    i = 0;
    for (; i < 6; i = i + 1) {
        delete Asura_Font_System::s_apxFontStorage[i];
        Asura_Font_System::s_apxFontStorage[i] = NULL;
    }
    Asura_Font_System::s_bAnyFontHasLoaded = false;
}
// pdbx: overlap: the first line entry of Asura_Font_System::GetWidthOfChar is line 177, but line 176 is the first free one
// match: 0x01152BD0
// Asura_Font_System::GetWidthOfChar
float Asura_Font_System::GetWidthOfChar(char cChar, float fScale)
{
    wchar_t wChar;
    wChar = static_cast<wchar_t>(cChar & 255);
    return Asura_Font_System::GetWidthOfChar(wChar, fScale);
} // pdbx: the closing brace's line entry is line 180
// pdbx: overlap: the first line entry of Asura_Font_System::GetWidthOfChar is line 183, but line 185 is the first free one
// match: 0x01152C40
// Asura_Font_System::GetWidthOfChar
float Asura_Font_System::GetWidthOfChar(wchar_t wChar, float fScale)
{
    const Asura_Font *pxFont;
    pxFont = Asura_Font_System::s_apxFontStorage[Asura_Font_System::s_iCurrentFontHandle];
    if (pxFont != NULL) {
        return Asura_Font_System::GetWidthOfChar_Unscaled(wChar, fScale * pxFont->m_fFontScale);
    }
    return Asura_Font_System::GetWidthOfChar_Unscaled(wChar, fScale);
} // pdbx: the closing brace's line entry is line 191
// pdbx: overlap: the first line entry of Asura_Font_System::GetWidthOfChar_Unscaled is line 196, but line 197 is the first free one
// match: 0x01152CE0
// Asura_Font_System::GetWidthOfChar_Unscaled
float Asura_Font_System::GetWidthOfChar_Unscaled(wchar_t wChar, float fScale)
{
    float fWidth;
    const Asura_Font *pxFont;
    const Asura_Font_Glyph *pxThisGlyph;
    fWidth = Asura_Font_System::Project_GetWidthOfChar(wChar, fScale);
    if (0.0f >= fWidth) {
        fWidth = 0.0f;
        pxFont = Asura_Font_System::s_apxFontStorage[Asura_Font_System::s_iCurrentFontHandle];
        if (pxFont != NULL) {
            pxThisGlyph = pxFont->GetGlyphData(wChar, 0u, NULL, true, true);
            if (pxThisGlyph != NULL) {
                fWidth = pxThisGlyph->width * fScale;
            }
        }
    }
    return fWidth;
} // pdbx: the closing brace's line entry is line 214
// pdbx: overlap: the first line entry of Asura_Font_System::GetWidthOfString is line 217, but line 218 is the first free one
// match: 0x01152DC0
// stop: incomplete: partial lift
// Asura_Font_System::GetWidthOfString
float Asura_Font_System::GetWidthOfString(const char *szStr, float fScale, unsigned int uNumCharsToCount)
{
    // pdbx: partial lift (3 of 88 instructions unrecognised)
    float fCurrentWidth;
    float fMaxWidth;
    char cCurChar;
    char cPrevChar = 0;
    if (szStr == NULL) {
        return 0.0f;
    }
    fMaxWidth = 0.0f;
    fCurrentWidth = 0.0f;
    // unrec +0x0045: jmp 0x1152e19
    uNumCharsToCount = uNumCharsToCount - 1;
    szStr = szStr + 1;
    while (uNumCharsToCount != 0u) {
        cCurChar = *szStr;
        if (!cCurChar) {
            break;
        } else {
            if (cCurChar == '\n') {
                fMaxWidth = Asura_Maths::Max<float>(fCurrentWidth, fMaxWidth);
                fCurrentWidth = 0.0f;







            } else {



                if (fCurrentWidth != 0.0f) {

                    // unrec +0x00BD: mov cl, byte ptr [eax - 1]
                    // unrec +0x00C0: mov byte ptr [ebp - 0x29], cl
                    if (cPrevChar != '\n') {
                        fCurrentWidth = Asura_Font_System::GetCharSpacing(cPrevChar, cCurChar, fScale) + fCurrentWidth;
                        fCurrentWidth = AdjustCoordToWholePixel(fCurrentWidth, false);
                    }
                }

                fCurrentWidth = Asura_Font_System::GetWidthOfChar(cCurChar, fScale) + fCurrentWidth;
            }
        }
    }

    fMaxWidth = Asura_Maths::Max<float>(fCurrentWidth, fMaxWidth);

    return fMaxWidth;
}
// pdbx: overlap: the first line entry of Asura_Font_System::GetWidthOfString is line 277, but line 274 is the first free one
// match: 0x01153120
// stop: incomplete: partial lift
// Asura_Font_System::GetWidthOfString
float Asura_Font_System::GetWidthOfString(const wchar_t *wszStr, float fScale, unsigned int uNumCharsToCount)
{
    // pdbx: partial lift (3 of 85 instructions unrecognised)
    float fCurrentWidth;
    float fMaxWidth;
    wchar_t wCurChar;
    wchar_t wPrevChar = 0;
    if (wszStr == NULL) {
        return 0.0f;
    }
    fMaxWidth = 0.0f;
    fCurrentWidth = 0.0f;
    // unrec +0x0045: jmp 0x1153179
    uNumCharsToCount = uNumCharsToCount - 1;
    wszStr = wszStr + 1;
    while (uNumCharsToCount != 0u) {
        wCurChar = *wszStr;
        if (!wCurChar) {
            break;
        } else {
            if (wCurChar == 10) {
                fMaxWidth = Asura_Maths::Max<float>(fCurrentWidth, fMaxWidth);
                fCurrentWidth = 0.0f;
            } else {
                if (fCurrentWidth != 0.0f) {

                    // unrec +0x00BF: mov cx, word ptr [eax - 2]
                    // unrec +0x00C3: mov word ptr [ebp - 0x2c], cx
                    if (wPrevChar != 10) {
                        fCurrentWidth = Asura_Font_System::GetCharSpacing(wPrevChar, wCurChar, fScale) + fCurrentWidth;
                        fCurrentWidth = AdjustCoordToWholePixel(fCurrentWidth, false);
                    }
                }

                fCurrentWidth = Asura_Font_System::GetWidthOfChar(wCurChar, fScale) + fCurrentWidth;
            }
        }
    }
    fMaxWidth = Asura_Maths::Max<float>(fCurrentWidth, fMaxWidth);

    return fMaxWidth;
}


































































































































































































// match: 0x01153320
// stop: incomplete: partial lift
// Asura_Font_System::PrintChar
bool Asura_Font_System::PrintChar(const Asura_Bounding_Rectangle *pxPixelRect, float fStartX, float fStartY, const float fScale, const unsigned int uColour, const Asura_Font_Glyph *pxThisGlyph, const Asura_Font_GlyphPage *pxGlyphPage)
{
    // pdbx: partial lift (3 of 261 instructions unrecognised)
    float fTrueFontHeight;
    float fPlatformYScale;
    float fStartU;
    float fEndU;
    float fEndY;
    float fStartV;
    float fEndX;
    float fEndV;
    unsigned int uCharARGB;
    unsigned int uCharFormat;
    float fClip;
    unsigned int uShadowARGB;
    float fCharAlpha;
    float fShadowAlpha;
    if (pxThisGlyph != NULL) {
        if (pxGlyphPage == NULL) {
            return false;
        }
        fStartU = pxThisGlyph->u;
        fStartV = pxThisGlyph->v;
        fEndU = pxThisGlyph->width / pxGlyphPage->m_uTexWidth + fStartU;
        fTrueFontHeight = Asura_Font_System::s_apxFontStorage[Asura_Font_System::s_iCurrentFontHandle]->GetFontHeight();
        fEndV = fTrueFontHeight / pxGlyphPage->m_uTexHeight + fStartV;
        
        fPlatformYScale = 1.0f;
        fEndX = pxThisGlyph->width * fScale + fStartX;
        fEndY = fTrueFontHeight * fScale * fPlatformYScale + fStartY;
        Asura_Bounding_Rectangle xScreenRect = Asura_DisplayLimits::Platform_GetBoundingRectangle();
        if (pxPixelRect == NULL) {
            pxPixelRect = &xScreenRect;
        }
        if (pxPixelRect->MaxX > fStartX && pxPixelRect->MaxY > fStartY && fEndX > pxPixelRect->MinX && fEndY > pxPixelRect->MinY) {

            if (pxPixelRect->MinX > fStartX) {


                fClip = (pxPixelRect->MinX - fStartX) / (fEndX - fStartX);
                fStartU = (fEndU - fStartU) * fClip + fStartU;
                fStartX = pxPixelRect->MinX;
            }

            if (fEndX > pxPixelRect->MaxX) {


                fClip = (pxPixelRect->MaxX - fStartX) / (fEndX - fStartX);
                fEndU = (fEndU - fStartU) * fClip + fStartU;
                fEndX = pxPixelRect->MaxX;
            }
            if (pxPixelRect->MinY > fStartY) {


                fClip = (pxPixelRect->MinY - fStartY) / (fEndY - fStartY);
                fStartV = (fEndV - fStartV) * fClip + fStartV;
                fStartY = pxPixelRect->MinY;
            }

            if (fEndY > pxPixelRect->MaxY) {


                fClip = (pxPixelRect->MaxY - fStartY) / (fEndY - fStartY);
                fEndV = (fEndV - fStartV) * fClip + fStartV;
                fEndY = pxPixelRect->MaxY;
            }

            Asura_Render::Overlay.TextureIndex = pxGlyphPage->m_iFontTextureIndex;
            Asura_Render::Overlay.TranslucencyMode = Asura_Font_System::s_eTranslucencyMode;
            Asura_Render::Overlay.m_bNonRotated = true;
            Asura_Render::Overlay.m_bGouraudShaded = false;

            Asura_Render::Overlay.U[3] = fStartU;
            Asura_Render::Overlay.U[0] = Asura_Render::Overlay.U[3];
            Asura_Render::Overlay.V[1] = fStartV;
            Asura_Render::Overlay.V[0] = Asura_Render::Overlay.V[1];
            Asura_Render::Overlay.U[2] = fEndU;
            Asura_Render::Overlay.U[1] = Asura_Render::Overlay.U[2];
            Asura_Render::Overlay.V[3] = fEndV;
            Asura_Render::Overlay.V[2] = Asura_Render::Overlay.V[3];
            uCharARGB = Asura_Font_System::s_uCharacterColour;
            uCharFormat = Asura_Font_System::s_uCharacterFormat;
            // unrec +0x0387: je 0x11537fc
            uShadowARGB = 0u;


            fCharAlpha = (float)(uCharARGB >> 24 & 255);

            // unrec +0x03BC: je 0x11536f0
            // unrec +0x03CE: jmp 0x1153700
            fShadowAlpha = dbg_fHeavyDropShadowAlpha;
            fShadowAlpha = fCharAlpha / 255.0f * fShadowAlpha;
            uShadowARGB = Asura_Maths::FloatToInt_Near(fShadowAlpha) << 24 | uShadowARGB;

            Asura_Render::Overlay.Colour = uShadowARGB;

            Asura_Render::Overlay.Y[1] = fStartY + Asura_Font_System::s_fShadowOffsetX;
            Asura_Render::Overlay.Y[0] = Asura_Render::Overlay.Y[1];
            Asura_Render::Overlay.Y[3] = fEndY + Asura_Font_System::s_fShadowOffsetY;
            Asura_Render::Overlay.Y[2] = Asura_Render::Overlay.Y[3];
            Asura_Render::Overlay.X[3] = fStartX + Asura_Font_System::s_fShadowOffsetX;
            Asura_Render::Overlay.X[0] = Asura_Render::Overlay.X[3];
            Asura_Render::Overlay.X[2] = fEndX + Asura_Font_System::s_fShadowOffsetY;
            Asura_Render::Overlay.X[1] = Asura_Render::Overlay.X[2];
            Asura_Render::Overlay.Render(false);
            Asura_Render::Overlay.Colour = uCharARGB;
            Asura_Render::Overlay.Y[1] = fStartY;
            Asura_Render::Overlay.Y[0] = Asura_Render::Overlay.Y[1];
            Asura_Render::Overlay.Y[3] = fEndY;
            Asura_Render::Overlay.Y[2] = Asura_Render::Overlay.Y[3];
            Asura_Render::Overlay.X[3] = fStartX;
            Asura_Render::Overlay.X[0] = Asura_Render::Overlay.X[3];
            Asura_Render::Overlay.X[2] = fEndX;
            Asura_Render::Overlay.X[1] = Asura_Render::Overlay.X[2];
            Asura_Render::Overlay.Render(true);
            return true;
        }


    }
    return false;
} // pdbx: the closing brace's line entry is line 638


// match: 0x01153AD0
// Asura_Font_System::Print
void Asura_Font_System::Print(const float x, const float y, const unsigned int colour, const unsigned int format, const wchar_t *string, ...)
{
    wchar_t buffer[255];
    va_list ap;
    if (Asura_Font_System::s_bAnyFontHasLoaded && string != NULL) {
        if ((format & 0x1000) != 0) {
            va_start(ap, string);
            Asura_PrintfToBfr(buffer, string, ap, 255u, true);
            va_end(ap);
            string = buffer;
        }
        Asura_Font_System::PrintLongString(string, NULL, x, y, 1.0f, 1.0f, colour, format, NULL, NULL);
    }
}
// match: 0x01153C20
// Asura_Font_System::Print
void Asura_Font_System::Print(const float x, const float y, const float fScale, const unsigned int colour, const unsigned int format, const wchar_t *string, ...)
{
    wchar_t buffer[255];
    va_list ap;
    if (Asura_Font_System::s_bAnyFontHasLoaded && string != NULL) {
        if ((format & 0x1000) != 0) {
            va_start(ap, string);
            Asura_PrintfToBfr(buffer, string, ap, 255u, true);
            va_end(ap);
            string = buffer;
        }
        Asura_Font_System::PrintLongString(string, NULL, x, y, 1.0f, fScale, colour, format, NULL, NULL);
    }
}
// match: 0x01153D70
// Asura_Font_System::Print
void Asura_Font_System::Print(const float x, const float y, const unsigned int colour, const unsigned int format, const char *string, ...)
{
    char buffer[255];
    va_list ap;
    if (Asura_Font_System::s_bAnyFontHasLoaded && string != NULL) {
        if ((format & 0x1000) != 0) {
            va_start(ap, string);
            Asura_PrintfToBfr(buffer, string, ap, 255u, true);
            va_end(ap);
            string = buffer;
        }
        Asura_Font_System::PrintShortString(string, NULL, x, y, 1.0f, 1.0f, colour, format);
    }
}





// match: 0x01153EB0
// Asura_Font_System::PrintShortString
bool Asura_Font_System::PrintShortString(const char *szIn, const Asura_Bounding_Rectangle *pxRect, float fXOffset, float fYOffset, float fLineSpacing, float fScale, unsigned int uColour, unsigned int uFormat)
{
    wchar_t wszBfr[255];
    Asura_PrintfToBfr(wszBfr, L"%S", 255u, true, szIn);
    return Asura_Font_System::PrintLongString(wszBfr, pxRect, fXOffset, fYOffset, fLineSpacing, fScale, uColour, uFormat, NULL, NULL);
}
// match: 0x01153FC0
// Asura_Font_System::Print
void Asura_Font_System::Print(const float x, const float y, const float fScale, const unsigned int colour, const unsigned int format, const char *string, ...)
{
    char buffer[255];
    va_list ap;
    if (Asura_Font_System::s_bAnyFontHasLoaded && string != NULL) {
        if ((format & 0x1000) != 0) {
            va_start(ap, string);
            Asura_PrintfToBfr(buffer, string, ap, 255u, true);
            va_end(ap);
            string = buffer;
        }
        Asura_Font_System::PrintShortString(string, NULL, x, y, 1.0f, fScale, colour, format);
    }
}
// match: 0x01154100
// Asura_Font_System::Print
bool Asura_Font_System::Print(const Asura_Bounding_Rectangle &xRect, const float fXOffset, const float fYOffset, const float fLineSpacing, const float fScale, const unsigned int uColour, const unsigned int uFormat, const wchar_t *pcString, ...)
{
    wchar_t wszTempBuffer[255];
    va_list ap;
    if (!Asura_Font_System::s_bAnyFontHasLoaded || pcString == NULL) {
        return false;
    }
    if ((uFormat & 0x1000) != 0) {
        va_start(ap, pcString);
        Asura_PrintfToBfr(wszTempBuffer, pcString, ap, 255u, true);
        va_end(ap);
        pcString = wszTempBuffer;
    }
    return Asura_Font_System::PrintLongString(pcString, &xRect, fXOffset, fYOffset, fLineSpacing, fScale, uColour, uFormat | 256, NULL, NULL);
}
// pdbx: overlap: the first line entry of Asura_Font_System::GetInlinedScaleFactor is line 788, but line 785 is the first free one































































// match: 0x01154260
// stop: incomplete: partial lift
// Asura_Font_System::GetInlinedScaleFactor
float Asura_Font_System::GetInlinedScaleFactor(const wchar_t *pcString)
{
    if (pcString != NULL && *pcString == 0xE000) {
        const int iMaxScaleChars = 10;
        char szScale[iMaxScaleChars];
        pcString++;
        int iScaleChar = 0;
        while (true) {
            if (*pcString == 0xE000) {
                pcString++;
                break;
            } else if (iScaleChar < iMaxScaleChars - 1) {
                if (*pcString == 0) {





                    ASURA_ASSERT(false, "Expected ASURA_FONT_SIZE_SPECIAL_CHAR");
                    break;
                }
                szScale[iScaleChar++] = static_cast<char>(*pcString++);
            } else {
                break;
            }
        }
        szScale[iScaleChar] = '\0';
        float fScaleFactor;
        Asura_StringUtil::GetFloatValue(szScale, &fScaleFactor);
        return fScaleFactor;
    }
    return 1.0f;
}
// match: 0x01154450
// stop: incomplete: partial lift
// Asura_Font_System::GetPixelClipRectAndScaleOffsets
void Asura_Font_System::GetPixelClipRectAndScaleOffsets(Asura_Bounding_Rectangle &xClipPixelRect, float &fXOffset, float &fYOffset, const Asura_Bounding_Rectangle *pxClipRect, const unsigned int uFormat)
{
    // pdbx: partial lift (10 of 173 instructions unrecognised)
    const Asura_ViewingArea *pxViewArea;
    if (pxClipRect != NULL) {
        xClipPixelRect = *pxClipRect;
    }
    // unrec +0x0070: je 0x115455c
    if (pxClipRect != NULL) {
        xClipPixelRect.MinX = (float)Asura_Viewport::GetWidth() * xClipPixelRect.MinX;
        xClipPixelRect.MaxX = (float)Asura_Viewport::GetWidth() * xClipPixelRect.MaxX;
        xClipPixelRect.MinY = (float)Asura_Viewport::GetHeight() * xClipPixelRect.MinY;
        xClipPixelRect.MaxY = (float)Asura_Viewport::GetHeight() * xClipPixelRect.MaxY;
    }
    fXOffset = (float)Asura_Viewport::GetWidth() * fXOffset;
    fYOffset = (float)Asura_Viewport::GetHeight() * fYOffset;
    pxViewArea = Asura_Camera::GetViewingArea();
    // unrec +0x011A: je 0x1154703
    if (pxViewArea != NULL) {
        if (pxClipRect != NULL) {
            xClipPixelRect.MinX = (float)Asura_Viewport::GetWidth() * pxViewArea->m_fWidth * xClipPixelRect.MinX;
            xClipPixelRect.MinX = (float)Asura_Viewport::GetWidth() * pxViewArea->m_fXOffset + xClipPixelRect.MinX;
            xClipPixelRect.MaxX = (float)Asura_Viewport::GetWidth() * pxViewArea->m_fWidth * xClipPixelRect.MaxX;
            xClipPixelRect.MaxX = (float)Asura_Viewport::GetWidth() * pxViewArea->m_fXOffset + xClipPixelRect.MaxX;

            xClipPixelRect.MinY = (float)Asura_Viewport::GetHeight() * pxViewArea->m_fHeight * xClipPixelRect.MinY;
            xClipPixelRect.MinY = (float)Asura_Viewport::GetHeight() * pxViewArea->m_fYOffset + xClipPixelRect.MinY;

            xClipPixelRect.MaxY = (float)Asura_Viewport::GetHeight() * pxViewArea->m_fHeight * xClipPixelRect.MaxY;
            xClipPixelRect.MaxY = (float)Asura_Viewport::GetHeight() * pxViewArea->m_fYOffset + xClipPixelRect.MaxY;

            return;
        }
        fXOffset = (float)Asura_Viewport::GetWidth() * pxViewArea->m_fWidth * fXOffset;
        fXOffset = (float)Asura_Viewport::GetWidth() * pxViewArea->m_fXOffset + fXOffset;
        fYOffset = (float)Asura_Viewport::GetHeight() * pxViewArea->m_fHeight * fYOffset;
        fYOffset = (float)Asura_Viewport::GetHeight() * pxViewArea->m_fYOffset + fYOffset;

    }
}




// match: 0x011547D0
// Asura_Font_System::FindSplitPoint
const wchar_t *Asura_Font_System::FindSplitPoint(const wchar_t *wszString, float fWidthPixels, float fScale, float &fOutTextWidth, int &iOutNumWords)
{
    const Asura_Font *pxFont;
    pxFont = Asura_Font_System::s_apxFontStorage[Asura_Font_System::s_iCurrentFontHandle];
    if (pxFont != NULL) {
        fScale = fScale * pxFont->m_fFontScale;
    }

    return Asura_Font_System::FindSplitPoint_Unscaled(wszString, fWidthPixels, fScale, &fOutTextWidth, &iOutNumWords, NULL);
}





// match: 0x01154870
// stop: incomplete: partial lift
// Asura_Font_System::FindSplitPoint_Unscaled
const wchar_t *Asura_Font_System::FindSplitPoint_Unscaled(const wchar_t *wszString, float fMaxWidth, float fScale, float *pfLineWidth, int *piNumWordsInLine, bool *pbNeedHyphen)
{
    // pdbx: partial lift (10 of 594 instructions unrecognised)
    enum SPLIT {
        SPLIT_NEWLINE = 0,
        SPLIT_SPACE = 1,
        SPLIT_HYPHEN = 2,
        SPLIT_MIDWORD = 3,
        SPLIT_SINGLECHAR = 4
    };
    int iNumWords;
    float fSpacingForLastChar;
    const wchar_t *wszSplitPos;
    int iInWord;
    float fWidthForSplit;
    bool bJapanese;
    float fLineWidth;
    const wchar_t *wszCurPos;
    float fHyphenWidth;
    SPLIT eSplitType;
    wchar_t wCurChar;
    bool bNeedHyphen;
    float fCharWidth;
    float fStartOfCurChar;
    float fNewWidth;
    wchar_t wNextChar;
    wchar_t wFirstChar;
    static unsigned char ucIgnore;
    bJapanese = Asura_LocalisedText::GetCurrentLanguage() == ASURA_LT_L_JAPANESE;
    fHyphenWidth = Asura_Font_System::GetWidthOfChar_Unscaled(45, fScale);
    wszSplitPos = NULL;
    fWidthForSplit = 0.0f;
    eSplitType = SPLIT_MIDWORD;
    fLineWidth = 0.0f;
    iInWord = 0;
    iNumWords = 0;
    fSpacingForLastChar = 0.0f;
    wszCurPos = wszString;
    wCurChar = *wszCurPos;
    while (wCurChar) {
        if (wCurChar == 10) {
            wszSplitPos = wszCurPos + 1;
            fWidthForSplit = fLineWidth;
            eSplitType = SPLIT_NEWLINE;
            break;
        }
        fCharWidth = Asura_Font_System::GetWidthOfChar_Unscaled(wCurChar, fScale);


        fStartOfCurChar = AdjustCoordToWholePixel(fLineWidth + fSpacingForLastChar, false);
        fNewWidth = fStartOfCurChar + fCharWidth;
        if (fNewWidth > fMaxWidth) {

            if (wCurChar == 32) {



                wszSplitPos = wszCurPos + 1;
                fWidthForSplit = fLineWidth;
                eSplitType = SPLIT_SPACE;

                iNumWords = iNumWords + iInWord;
                iInWord = 0;
            }








            if (wszSplitPos == NULL) {







                wszSplitPos = wszString + 1;
                eSplitType = SPLIT_SINGLECHAR;

                wFirstChar = *wszString;
                fWidthForSplit = Asura_Font_System::GetWidthOfChar_Unscaled(wFirstChar, fScale);


                iInWord = wFirstChar != 32;
            }


            break;
        }

        if (bJapanese) {

            wNextChar = wszCurPos[1];










































































































            if (wNextChar != 12289 && wNextChar != 65292 && wNextChar != 65380 && wNextChar != 12290 && wNextChar != 65294 && wNextChar != 65377 && wNextChar != 33 && wNextChar != 63 && wNextChar != 65306 && wNextChar != 65307 && wNextChar != 65311 && wNextChar != 65281 && wNextChar != 12540 && wNextChar != 12301 && wNextChar != 8217 && wNextChar != 12303 && wNextChar != 41 && wNextChar != 93 && wNextChar != 125 && wNextChar != 12297 && wNextChar != 12299 && wNextChar != 12301 && wNextChar != 12309 && wNextChar != 65341 && wNextChar != 65373 && wNextChar != 65289 && wNextChar != 65379 && wNextChar != 8221 && wNextChar != 12305 && wNextChar != 37 && wNextChar != 176 && wNextChar != 8242 && wNextChar != 8243 && wNextChar != 8451 && wNextChar != 162 && wNextChar != 8240 && wNextChar != 65285 && wNextChar != 12293 && wNextChar != 12445 && wNextChar != 12446 && wNextChar != 12443 && wNextChar != 12444 && wNextChar != 12540 && wNextChar != 12541 && wNextChar != 12542 && wNextChar != 12539 && wNextChar != 12353 && wNextChar != 12355 && wNextChar != 12357 && wNextChar != 12359 && wNextChar != 12361 && wNextChar != 12423 && wNextChar != 12419 && wNextChar != 12421 && wNextChar != 12387 && wNextChar != 12423 && wNextChar != 12430 && wNextChar != 12449 && wNextChar != 12451 && wNextChar != 12453 && wNextChar != 12455 && wNextChar != 12457 && wNextChar != 12517 && wNextChar != 12483 && wNextChar != 12515 && wNextChar != 12526 && wNextChar != 12533 && wNextChar != 12534 && wNextChar != 65392 && wNextChar != 65438 && wNextChar != 65439 && wNextChar != 65381 && wNextChar != 65383 && wNextChar != 65384 && wNextChar != 65385 && wNextChar != 65386 && wNextChar != 65387 && wNextChar != 65388 && wNextChar != 65389 && wNextChar != 65390 && wNextChar != 65391 && wCurChar != 12300 && wCurChar != 12302 && wCurChar != 12296 && wCurChar != 40 && wCurChar != 91 && wCurChar != 123 && wCurChar != 36 && wCurChar != 65505 && wCurChar != 65378 && wCurChar != 65339 && wCurChar != 8216 && wCurChar != 12304 && wCurChar != 33135 && wCurChar != 8220 && wCurChar != 65509 && wCurChar != 165 && wCurChar != 65288 && wCurChar != 12298 && wCurChar != 65284 && wCurChar != 12308) {
                if (Asura_Font_System::IsRomajiCharacter(wCurChar)) {
                    if (!Asura_Font_System::IsRomajiCharacter(wNextChar) && fMaxWidth >= fNewWidth + fCharWidth) {
                        wszSplitPos = wszCurPos + 1;
                        fWidthForSplit = fLineWidth;
                        eSplitType = SPLIT_MIDWORD;
                        iNumWords = iNumWords + iInWord;
                        iInWord = 0;
                    }

                    // unrec +0x08FD: jmp 0x1155215



                    if (wCurChar == 32) {

                        wszSplitPos = wszCurPos + 1;
                        fWidthForSplit = fLineWidth;
                        eSplitType = SPLIT_SPACE;

                        iNumWords = iNumWords + iInWord;
                        iInWord = 0;
                    } else {
                        if (wCurChar == 45) {

                            wszSplitPos = wszCurPos + 1;
                            fWidthForSplit = fNewWidth;
                            eSplitType = SPLIT_HYPHEN;
                        }
                    }








                    if (fNewWidth != 0.0f && eSplitType == SPLIT_MIDWORD && fMaxWidth >= fNewWidth + fHyphenWidth) {





                        wszSplitPos = wszCurPos + 1;
                        fWidthForSplit = fNewWidth;
                    }



                    if (wCurChar != 32) {

                        iInWord = 1;
                    }

                    fLineWidth = fNewWidth;

                    wszCurPos = wszCurPos + 1;
                    wNextChar = *wszCurPos;
                    fSpacingForLastChar = Asura_Font_System::GetCharSpacing(wCurChar, wNextChar, fScale);
                    wCurChar = wNextChar;
                    // unrec +0x0A02: jmp 0x1154903
                    bNeedHyphen = false;


                    if (wCurChar) {


                        fLineWidth = fWidthForSplit;
                        wszCurPos = wszSplitPos;

                        ASURA_ASSERT(wszCurPos > wszString, "");









                        while (*wszCurPos == 32) {
                            wszCurPos = wszCurPos + 1;
                        }
                        if (eSplitType == SPLIT_MIDWORD && !bJapanese) {

                            bNeedHyphen = true;


                            // unrec +0x0AB1: movzx ecx, word ptr [eax - 2]
                            // unrec +0x0AB5: push ecx
                            // unrec +0x0AB6: call 0xb08504
                            // unrec +0x0ABE: fadd dword ptr [ebp - 0x44]
                            // unrec +0x0AC1: push ecx
                            // unrec +0x0AC2: fstp dword ptr [esp]
                            // unrec +0x0AC5: call 0x1152fd0
                            // unrec +0x0ACD: fstp dword ptr [ebp - 0x44]
                            fLineWidth = fLineWidth + fHyphenWidth;
                        }
                    }
                    if (wCurChar) {
                        if (eSplitType != SPLIT_SPACE) {
                            iNumWords = iNumWords + iInWord;
                        }
                        if (pfLineWidth != NULL) {
                            *pfLineWidth = fLineWidth;
                        }
                        if (piNumWordsInLine != NULL) {
                            *piNumWordsInLine = iNumWords;
                        }
                        if (pbNeedHyphen != NULL) {
                            
                            *pbNeedHyphen = bNeedHyphen;
                        }
                    }
                }
            }
        }
    }
    return wszCurPos;
} // pdbx: the closing brace's line entry is line 1211
// pdbx: overlap: the first line entry of Asura_Font_System::GetTextHeight is line 1220, but line 1226 is the first free one
// match: 0x011557A0
// stop: incomplete: partial lift
// Asura_Font_System::GetTextHeight
float Asura_Font_System::GetTextHeight(const wchar_t *wszString, const unsigned int uFormat, const float fCharacterHeight, const float fRectWidthPixels, const float fScale, const float fLineHeight)
{
    // pdbx: partial lift (1 of 63 instructions unrecognised)
    const wchar_t *wszCurrent;
    float fTextHeight = 0.0f;
    int iNumWords;
    float fLineWidth;
    bool bNeedHyphen;
    wszCurrent = wszString;
    if ((uFormat & 0x10) == 0) {

        fTextHeight = fCharacterHeight;

        while (*wszCurrent) { if (*wszCurrent == 10) fTextHeight += fLineHeight; wszCurrent++; }

        return fTextHeight;

    }
    fTextHeight = 0.0f;


    while (*wszCurrent) {






        wszCurrent = Asura_Font_System::FindSplitPoint_Unscaled(wszCurrent, fRectWidthPixels, fScale, &fLineWidth, &iNumWords, &bNeedHyphen);


        
        fTextHeight = fTextHeight + fLineHeight;
    }
    return fTextHeight;
}



// match: 0x01155970
// stop: incomplete: partial lift
// Asura_Font_System::GetTextWidth
float Asura_Font_System::GetTextWidth(const wchar_t *wszString, const unsigned int uFormat, const float fRectWidthPixels, const float fScale)
{
    // pdbx: partial lift (2 of 44 instructions unrecognised)
    const wchar_t *wszCurrent;
    float fSplitWidth;
    float fTextWidth = 0.0f;
    int iNumWords;
    float fLineWidth;
    bool bNeedHyphen;
    wszCurrent = wszString;
    // unrec +0x002C: jne 0x11559b0
    // unrec +0x003E: jmp 0x11559bd
    fSplitWidth = fRectWidthPixels;
    fTextWidth = 0.0f;
    while (*wszCurrent) {


        wszCurrent = Asura_Font_System::FindSplitPoint_Unscaled(wszCurrent, fSplitWidth, fScale, &fLineWidth, &iNumWords, &bNeedHyphen);


        fTextWidth = Asura_Maths::Max<float>(fTextWidth, fLineWidth);
    }


    return fTextWidth;
}













// match: 0x01155B00
// stop: incomplete: partial lift
// Asura_Font_System::PrintLongString
bool Asura_Font_System::PrintLongString(const wchar_t *pcString, const Asura_Bounding_Rectangle *pxClipRect, float fXOffset, float fYOffset, const float fLineSpacing, float fScale, const unsigned int uColour, const unsigned int uFormat, const int *piCursorPos, const Asura_Bounding_Rectangle *pxJustificationRect)
{
    // pdbx: partial lift (36 of 870 instructions unrecognised)
    const Asura_ViewingArea *pxViewArea;
    const Asura_Font *pxFont;
    float fPlatformYScale;
    float fCharacterHeight;
    const wchar_t *wszLeftToPrint;
    float fTextHeight = 0.0f;
    bool bStartOnPixelBoundary;
    bool bDrawnAnything;
    bool bDrawnCursor;
    float fGlyphScale;
    float fRectWidthPixels;
    float fRectHeightPixels;
    bool bStringEnded;
    float fLineHeight;
    float x;
    float y;
    const wchar_t *wszNextBit;
    static const wchar_t awcCursor[2];
    static unsigned char ucIgnore;
    float fUnadjustedX;
    float fUnadjustedY;
    int iNumWordsRemaining;
    float fStartX;
    float fWordSpacingRemaining;
    float fLineWidth;
    float fEndY;
    bool bPrintHyphen;
    float fSpacingForLastChar;
    bool bPrevCharWasSpace;
    const Asura_Font_GlyphPage *pxGlyphPage;
    const Asura_Font_Glyph *pxThisGlyph;
    wchar_t wCurChar;
    bool bSpace;
    float fAdditionalSpacing;
    int iCurrentPos;
    wchar_t wHyphen;
    Asura_Font_System::s_uCharacterColour = uColour;
    Asura_Font_System::s_uStringColour = Asura_Font_System::s_uCharacterColour;
    Asura_Font_System::s_uCharacterFormat = uFormat;
    bDrawnAnything = false;
    bDrawnCursor = true;
    if (piCursorPos != NULL) {
        bDrawnCursor = CursorIsVisible() == 0;
    }
    if (!Asura_Font_System::s_bAnyFontHasLoaded) {
        return false;
    }
    if (pcString == NULL) {
        if (piCursorPos != NULL) {
            if (bDrawnCursor) {
                return false;
            } else {
                pcString = awcCursor;
                bDrawnCursor = true;
            }
            fScale = Asura_Font_System::GetInlinedScaleFactor(pcString) * fScale;
            fGlyphScale = fScale;
            pxFont = Asura_Font_System::s_apxFontStorage[Asura_Font_System::s_iCurrentFontHandle];
            fScale = fScale * pxFont->m_fFontScale;
            
            fPlatformYScale = 1.0f;
            fCharacterHeight = pxFont->GetFontHeight() * fScale * fPlatformYScale;
            fLineHeight = fCharacterHeight * fLineSpacing;
            Asura_Bounding_Rectangle xClipPixelRect;
            Asura_Font_System::GetPixelClipRectAndScaleOffsets(xClipPixelRect, fXOffset, fYOffset, pxClipRect, uFormat);
            Asura_Bounding_Rectangle xJustificationPixelRect;
            if (pxJustificationRect != NULL) {
                Asura_Font_System::GetPixelClipRectAndScaleOffsets(xJustificationPixelRect, fXOffset, fYOffset, pxJustificationRect, uFormat);
            } else {
                xJustificationPixelRect.MinX = xClipPixelRect.MinX;
                xJustificationPixelRect.MinY = xClipPixelRect.MinY;
                xJustificationPixelRect.MaxX = xClipPixelRect.MaxX;
                xJustificationPixelRect.MaxY = xClipPixelRect.MaxY;
            }
            fRectWidthPixels = xJustificationPixelRect.MaxX - xJustificationPixelRect.MinX;
            fRectHeightPixels = xJustificationPixelRect.MaxY - xJustificationPixelRect.MinY;
            if (0.0f < fRectWidthPixels) {
                if (0.0f >= fRectHeightPixels) {
                    ASURA_ASSERT(fRectWidthPixels >= 0.f && fRectHeightPixels >= 0.f, "Invalid Rectangle");
                    return false;
                }
                fTextHeight = Asura_Font_System::GetTextHeight(pcString, uFormat, fCharacterHeight, fRectWidthPixels, fScale, fLineHeight);
                Asura_Font_System::s_fMaxPrintedXCoord = fXOffset;
                x = Asura_Font_System::s_fMaxPrintedXCoord;
                Asura_Font_System::s_fLastPrintedYHeight = fYOffset;
                y = Asura_Font_System::s_fLastPrintedYHeight;
                // unrec +0x02B6: je 0x1155dfc
                // unrec +0x02C0: je 0x1155dd2
                x = 0.0f;
                x = x + xJustificationPixelRect.MinX;
                y = y + xJustificationPixelRect.MinY;
                // unrec +0x0302: je 0x1155e5c
                // unrec +0x030C: je 0x1155e38


                y = (fRectHeightPixels - fTextHeight) * 0.5f + y;

                // unrec +0x0336: jmp 0x1155e5c

                y = y - 0.5f * fTextHeight;




                // unrec +0x0362: je 0x1155eb8


                // unrec +0x036C: je 0x1155e90

                y = fRectHeightPixels - fTextHeight + y;

                // unrec +0x038E: jmp 0x1155ea8

                y = y - fTextHeight;


                Asura_Font_System::s_fLastPrintedYHeight = y;





                
                bStartOnPixelBoundary = true;
                fUnadjustedX = x;
                fUnadjustedY = y;
                x = AdjustCoordToWholePixel(x, bStartOnPixelBoundary);
                y = AdjustCoordToWholePixel(y, bStartOnPixelBoundary);


                if (bStartOnPixelBoundary) {

                    if (fUnadjustedX >= xJustificationPixelRect.MinX && xJustificationPixelRect.MinX > x) {
                        x = x + 1.0f;
                    }
                    if (fUnadjustedY >= xJustificationPixelRect.MinY && xJustificationPixelRect.MinY > y) {
                        y = y + 1.0f;
                    }
                }


                wszLeftToPrint = pcString;
                wszNextBit = NULL;
                bStringEnded = false;

                while (!bStringEnded) {



















                    // unrec +0x04EE: je 0x1156002
                    // unrec +0x0500: jmp 0x1156012
                    wszNextBit = Asura_Font_System::FindSplitPoint_Unscaled(wszLeftToPrint, LargeFloat, fScale, &fLineWidth, &iNumWordsRemaining, &bPrintHyphen);
                    bStringEnded = *wszNextBit == 0;
                    fStartX = x;
                    y = AdjustCoordToWholePixel(y, false);
                    fEndY = y + fCharacterHeight;


                    // unrec +0x05A8: je 0x1156102


                    // unrec +0x05B2: je 0x11560de

                    fStartX = (fRectWidthPixels - fLineWidth) * 0.5f + fStartX;

                    // unrec +0x05DC: jmp 0x1156102

                    fStartX = fStartX - 0.5f * fLineWidth;





                    // unrec +0x0608: je 0x115614e


                    // unrec +0x0612: je 0x1156136

                    fStartX = fRectWidthPixels - fLineWidth + fStartX;

                    // unrec +0x0634: jmp 0x115614e

                    fStartX = fStartX - fLineWidth;



                    if (bStartOnPixelBoundary) {

                        fStartX = AdjustCoordToWholePixel(fStartX, bStartOnPixelBoundary);
                    }






                    // unrec +0x0681: je 0x11561c0
                    if (iNumWordsRemaining > 1 && !bStringEnded) {
                        // unrec +0x069D: movzx ecx, word ptr [eax - 2]
                        // unrec +0x06A1: cmp ecx, 0xa
                        // unrec +0x06A4: je 0x11561c0
                        fWordSpacingRemaining = fRectWidthPixels - fLineWidth;
                    } else {
                        fWordSpacingRemaining = 0.0f;


                        iNumWordsRemaining = 0;
                    }



                    if (xJustificationPixelRect.MaxY >= y && fEndY >= xJustificationPixelRect.MinY) {

                        bPrevCharWasSpace = false;
                        fSpacingForLastChar = 0.0f;


                        pxGlyphPage = NULL;
                        // unrec +0x071F: jmp 0x1156230
                        wszLeftToPrint = wszLeftToPrint + 1;
                        if (wszLeftToPrint >= wszNextBit) {
                            while (bStringEnded && !bDrawnCursor && xJustificationPixelRect.MaxX >= fStartX) {
                                wCurChar = *wszLeftToPrint;
                                if (wszLeftToPrint >= wszNextBit) {

                                    wCurChar = 95;
                                    bDrawnCursor = true;
                                }

                                if (wCurChar == 10) {





                                    continue;
                                }
















                                pxThisGlyph = pxFont->GetGlyphData(wCurChar, uFormat, &pxGlyphPage, true, true);
                                if (pxThisGlyph == NULL) {

                                    continue;
                                }

                                fStartX = fStartX + fSpacingForLastChar;




                                bSpace = wCurChar == 32;






                                if (bSpace && !bPrevCharWasSpace && fWordSpacingRemaining != 0.0f) {



                                    ASURA_ASSERT(iNumWordsRemaining, "");

                                    iNumWordsRemaining = iNumWordsRemaining - 1;


                                    if (iNumWordsRemaining > 1) {

                                        fAdditionalSpacing = (float)Asura_Maths::FloatToInt_Near(fWordSpacingRemaining / (float)iNumWordsRemaining);
                                        ASURA_ASSERT(fAdditionalSpacing <= fWordSpacingRemaining, "");

                                    } else {



                                        fAdditionalSpacing = (float)Asura_Maths::FloatToInt_Chop(fWordSpacingRemaining);
                                    }

                                    fStartX = fStartX + fAdditionalSpacing;
                                    fWordSpacingRemaining = fWordSpacingRemaining - fAdditionalSpacing;
                                }

                                bPrevCharWasSpace = bSpace;


                                fStartX = AdjustCoordToWholePixel(fStartX, false);
                                // unrec +0x09AF: jne 0x11565df

                                if (Asura_Font_System::s_bNextGlyphRequiresProjectRender) {

                                    bDrawnAnything = bDrawnAnything | Asura_Font_System::Project_PrintChar(&xClipPixelRect, fStartX, y, fGlyphScale, uColour, wCurChar);

                                } else {

                                    bDrawnAnything = bDrawnAnything | Asura_Font_System::PrintChar(&xClipPixelRect, fStartX, y, fScale, uColour, pxThisGlyph, pxGlyphPage);
                                }


                                if (piCursorPos != NULL && !bDrawnCursor) {

                                    iCurrentPos = wszLeftToPrint - pcString >> 1;
                                    if (iCurrentPos == *piCursorPos) {

                                        pxThisGlyph = pxFont->GetGlyphData(95, uFormat, &pxGlyphPage, true, true);
                                        if (pxThisGlyph != NULL) {

                                            Asura_Font_System::PrintChar(&xClipPixelRect, fStartX, y, fScale, uColour, pxThisGlyph, pxGlyphPage);
                                        }
                                        bDrawnCursor = true;
                                    }
                                }


                                fStartX = Asura_Font_System::GetWidthOfChar_Unscaled(wCurChar, fScale) + fStartX;





                                fSpacingForLastChar = Asura_Font_System::GetCharSpacing(wCurChar, wszLeftToPrint[1], fScale);
                            }

                            if (bPrintHyphen) {

                                wHyphen = 45;

                                pxThisGlyph = pxFont->GetGlyphData(wHyphen, uFormat, &pxGlyphPage, true, true);

                                // unrec +0x0B86: movzx edx, word ptr [ecx - 2]
                                // unrec +0x0B8A: push edx
                                // unrec +0x0B8B: call 0xb08504
                                // unrec +0x0B93: fadd dword ptr [ebp - 0x134]
                                // unrec +0x0B99: push ecx
                                // unrec +0x0B9A: fstp dword ptr [esp]
                                // unrec +0x0B9D: call 0x1152fd0
                                // unrec +0x0BA5: fstp dword ptr [ebp - 0x134]
                                // unrec +0x0BB3: jne 0x115674a
                                if (Asura_Font_System::s_bNextGlyphRequiresProjectRender) {
                                    bDrawnAnything = bDrawnAnything | Asura_Font_System::Project_PrintChar(&xClipPixelRect, fStartX, y, fGlyphScale, uColour, wHyphen);
                                } else {
                                    bDrawnAnything = bDrawnAnything | Asura_Font_System::PrintChar(&xClipPixelRect, fStartX, y, fScale, uColour, pxThisGlyph, pxGlyphPage);
                                }
                                fStartX = Asura_Font_System::GetWidthOfChar_Unscaled(wHyphen, fScale) + fStartX;
                            }
                            Asura_Font_System::s_fLastPrintedXCoord = fStartX;
                            if (fStartX > Asura_Font_System::s_fMaxPrintedXCoord) {
                                Asura_Font_System::s_fMaxPrintedXCoord = fStartX;
                            }
                            // unrec +0x0CA6: je 0x1156852




                            ASURA_ASSERT(fWordSpacingRemaining < 1.0f, "");








                            ASURA_ASSERT(iNumWordsRemaining <= 1, "");




                            y = y + fLineHeight;

                            wszLeftToPrint = wszNextBit;
                            // unrec +0x0D73: jmp 0x1155fd7


                            // unrec +0x0D7E: jne 0x1156890

                            Asura_Font_System::s_fLastPrintedYHeight = y;


                            pxViewArea = Asura_Camera::GetViewingArea();
                            // unrec +0x0DA1: je 0x11569a2
                            if (pxViewArea != NULL) {
                                Asura_Font_System::s_fLastPrintedYHeight = Asura_Font_System::s_fLastPrintedYHeight - (float)Asura_Viewport::GetHeight() * pxViewArea->m_fYOffset;
                                Asura_Font_System::s_fLastPrintedYHeight = Asura_Font_System::s_fLastPrintedYHeight / ((float)Asura_Viewport::GetHeight() * pxViewArea->m_fHeight);

                                Asura_Font_System::s_fLastPrintedXCoord = Asura_Font_System::s_fLastPrintedXCoord - (float)Asura_Viewport::GetWidth() * pxViewArea->m_fXOffset;
                                Asura_Font_System::s_fLastPrintedXCoord = Asura_Font_System::s_fLastPrintedXCoord / ((float)Asura_Viewport::GetWidth() * pxViewArea->m_fWidth);

                                Asura_Font_System::s_fMaxPrintedXCoord = Asura_Font_System::s_fMaxPrintedXCoord - (float)Asura_Viewport::GetWidth() * pxViewArea->m_fXOffset;
                                Asura_Font_System::s_fMaxPrintedXCoord = Asura_Font_System::s_fMaxPrintedXCoord / ((float)Asura_Viewport::GetWidth() * pxViewArea->m_fWidth);
                            }

                            // unrec +0x0EA8: je 0x1156a01

                            Asura_Font_System::s_fLastPrintedYHeight = Asura_Font_System::s_fLastPrintedYHeight / (float)Asura_Viewport::GetHeight();
                            Asura_Font_System::s_fLastPrintedXCoord = Asura_Font_System::s_fLastPrintedXCoord / (float)Asura_Viewport::GetWidth();
                            Asura_Font_System::s_fMaxPrintedXCoord = Asura_Font_System::s_fMaxPrintedXCoord / (float)Asura_Viewport::GetWidth();







                        }
                    }
                }
            }
        }
    }
    return bDrawnAnything;
} // pdbx: the closing brace's line entry is line 1755
// pdbx: overlap: the first line entry of Asura_Font_System::DefaultRenderSpecialEffects is line 1759, but line 1761 is the first free one
// match: 0x01156F30
// stop: incomplete: partial lift
// Asura_Font_System::DefaultRenderSpecialEffects
bool Asura_Font_System::DefaultRenderSpecialEffects(Asura_Font_System::Render_Effects_Glyph_Data *pxCharData)
{
    // pdbx: partial lift (22 of 387 instructions unrecognised)
    float fCharAge;
    bool bDrawnAnything;
    static unsigned char ucIgnore;
    float fBlinkRate;
    float fTime;
    int iBlink;
    unsigned int uNewColour;
    const Asura_Font *pxFont;
    const Asura_Font_GlyphPage *pxGlyphPage;
    const Asura_Font_Glyph *pxThisGlyph;
    wchar_t wCurChar;
    unsigned int encryptChar = 0u;
    bDrawnAnything = false;
    ASURA_ASSERT(pxCharData->m_pxSpecialEffectsSettings != NULL, "pxSpecialEffectsSettings == NULL");
    fCharAge = pxCharData->m_pxSpecialEffectsSettings->CalcCharacterAge(pxCharData->m_uCharCount, pxCharData->m_uStringLength, pxCharData->m_uStartLinePos, pxCharData->m_uEndLinePos);
    if (pxCharData->m_bRenderCursor) {
        if (!pxCharData->m_pxSpecialEffectsSettings->GetCursor()) {
            return bDrawnAnything;
        }
        if (pxCharData->m_uCharCount >= pxCharData->m_uStringLength) {
            // unrec +0x00E2: fxch st(1)
            // unrec +0x00E4: fcompi st(1)
            // unrec +0x00E6: fstp st(0)
            // unrec +0x00E8: jbe 0x1157036
            if (fCharAge > pxCharData->m_pxSpecialEffectsSettings->GetCursorStopTime()) {
                return bDrawnAnything;
            }
            fBlinkRate = pxCharData->m_pxSpecialEffectsSettings->GetCursorFlashTime();
            if (fBlinkRate > 0.0f) {
                fTime = pxCharData->m_pxSpecialEffectsSettings->GetTime();
                iBlink = (int)(fTime * 1000.0f) % (int)(fBlinkRate * 2.0f * 1000.0f);
                if (fBlinkRate * 1000.0f > (float)iBlink) {
                    return bDrawnAnything;
                }
            }
        }
    }





    if (!pxCharData->m_bRenderCursor) {
        if (pxCharData->m_pxSpecialEffectsSettings->GetTeletype()) {
            if (fCharAge > 0.0f) {
                uNewColour = pxCharData->m_uColour;

                if (!pxCharData->m_bRenderCursor) {

                    Asura_RGBA xColour(pxCharData->m_uColour);


                    xColour.m_fA = pxCharData->m_pxSpecialEffectsSettings->GetAlpha(fCharAge) * xColour.m_fA;

                    Asura_Font_System::s_uCharacterColour = xColour.ToUIntARGB(true);
                }






                if (pxCharData->m_wCurChar != 32 && !pxCharData->m_bRenderCursor) {
                    if (pxCharData->m_pxSpecialEffectsSettings->GetDecrypt()) {
                        // unrec +0x023D: fxch st(1)
                        // unrec +0x023F: fcompi st(1)
                        // unrec +0x0241: fstp st(0)
                        // unrec +0x0243: jbe 0x11573be
                        // unrec +0x0256: fxch st(1)
                        // unrec +0x0258: fcompi st(1)
                        // unrec +0x025A: fstp st(0)
                        // unrec +0x025C: jbe 0x11573be
                        pxFont = pxCharData->m_pxFont;
                        pxGlyphPage = pxCharData->m_pxGlyphPage;
                        pxThisGlyph = pxCharData->m_pxThisGlyph;
                        wCurChar = pxCharData->m_wCurChar;
                        // unrec +0x02A5: fnstcw word ptr [ebp - 0x15e]
                        // unrec +0x02AB: movzx eax, word ptr [ebp - 0x15e]
                        // unrec +0x02B2: or eax, 0xc00
                        // unrec +0x02B7: mov dword ptr [ebp - 0x164], eax
                        // unrec +0x02BD: fldcw word ptr [ebp - 0x164]
                        // unrec +0x02C3: fistp qword ptr [ebp - 0x16c]
                        // unrec +0x02C9: fldcw word ptr [ebp - 0x15e]
                        // unrec +0x02CF: mov edx, dword ptr [ebp - 0x16c]
                        // unrec +0x02D5: add esi, edx
                        // unrec +0x02D7: mov dword ptr [ebp - 0x98], esi
                        if (wCurChar >= 65 && wCurChar <= 90) {
                            encryptChar = encryptChar % 25;
                            wCurChar = static_cast<wchar_t>(encryptChar + 65);
                        } else {
                            if (wCurChar >= 97 && wCurChar <= 122) {
                                encryptChar = encryptChar % 25;
                                wCurChar = static_cast<wchar_t>(encryptChar + 97);
                            } else {
                                if (wCurChar >= 48 && wCurChar <= 57) {
                                    encryptChar = encryptChar % 10;
                                    wCurChar = static_cast<wchar_t>(encryptChar + 48);
                                } else {
                                    encryptChar = encryptChar % 25;
                                    wCurChar = static_cast<wchar_t>(encryptChar + 65);
                                }
                            }
                        }
                        pxThisGlyph = pxFont->GetGlyphData(wCurChar, pxCharData->m_uFormat, &pxGlyphPage, true, true);
                        if (pxThisGlyph == NULL) {
                            return bDrawnAnything;
                        }
                        if (pxCharData->m_bGlyphRequiresProjectRender) {


                            bDrawnAnything = bDrawnAnything | Asura_Font_System::Project_PrintChar(&pxCharData->m_xClipPixelRect, pxCharData->m_fX, pxCharData->m_fY, pxCharData->m_fGlyphScale, uNewColour, wCurChar);

                        } else {







                            bDrawnAnything = bDrawnAnything | Asura_Font_System::PrintChar(&pxCharData->m_xClipPixelRect, pxCharData->m_fX, pxCharData->m_fY, pxCharData->m_fScale, uNewColour, pxThisGlyph, pxGlyphPage);
                        }

                    } else {


                        if (pxCharData->m_bGlyphRequiresProjectRender) {






                            bDrawnAnything = bDrawnAnything | Asura_Font_System::Project_PrintChar(&pxCharData->m_xClipPixelRect, pxCharData->m_fX, pxCharData->m_fY, pxCharData->m_fGlyphScale, uNewColour, pxCharData->m_wCurChar);

                        } else {







                            bDrawnAnything = bDrawnAnything | Asura_Font_System::PrintChar(&pxCharData->m_xClipPixelRect, pxCharData->m_fX, pxCharData->m_fY, pxCharData->m_fScale, uNewColour, pxCharData->m_pxThisGlyph, pxCharData->m_pxGlyphPage);
                        }
                    }


                    Asura_Font_System::s_uCharacterColour = pxCharData->m_uColour;







                }
            }
        }
    }
    return bDrawnAnything;
} // pdbx: the closing brace's line entry is line 1925



// match: 0x011578B0
// stop: incomplete: partial lift
// Asura_Font_System::PrintSpecialEffectsString
bool Asura_Font_System::PrintSpecialEffectsString(const wchar_t *wszString, const Asura_Bounding_Rectangle *pxClipRect, float fXOffset, float fYOffset, const float fLineSpacing, float fScale, const unsigned int uColour, const unsigned int uFormat, const Asura_Font_Special_Effects *pxSpecialEffectsSettings)
{
    // pdbx: partial lift (66 of 889 instructions unrecognised)
    const Asura_ViewingArea *pxViewArea;
    const Asura_Font *pxFont;
    float fPlatformYScale;
    float fCharacterHeight;
    const wchar_t *wszLeftToPrint;
    float fTextHeight = 0.0f;
    bool bStartOnPixelBoundary;
    bool bDrawnAnything;
    unsigned int uCursorPos;
    float fRectWidthPixels;
    float fRectHeightPixels;
    bool bStringEnded;
    float fLineHeight;
    float x;
    float y;
    const wchar_t *wszNextBit;
    static unsigned char ucIgnore;
    float fUnadjustedX;
    float fUnadjustedY;
    unsigned int uLineLength;
    int iNumWordsRemaining;
    float fStartX;
    float fWordSpacingRemaining;
    float fLineWidth;
    float fEndY;
    bool bPrintHyphen;
    float fSpacingForLastChar;
    bool bPrevCharWasSpace;
    bool bSpace;
    float fAdditionalSpacing;
    wchar_t wHyphen;
    ASURA_ASSERT(pxSpecialEffectsSettings != NULL, "pxSpecialEffectsSettings is NULL");
    ASURA_ASSERT(s_pfnRenderSpecialEffectCharacterCallback != NULL, "s_pfnRenderSpecialEffectCharacterCallback is NULL");
    Asura_Font_System::Render_Effects_Glyph_Data xCharData;
    xCharData.m_wszString = wszString;
    xCharData.m_fScale = fScale;
    xCharData.m_uColour = uColour;
    xCharData.m_pxSpecialEffectsSettings = pxSpecialEffectsSettings;
    xCharData.m_uFormat = uFormat;
    xCharData.m_bRenderCursor = false;
    Asura_Font_System::s_uCharacterColour = uColour;
    Asura_Font_System::s_uStringColour = Asura_Font_System::s_uCharacterColour;
    Asura_Font_System::s_uCharacterFormat = uFormat;
    bDrawnAnything = false;
    if (pxSpecialEffectsSettings->GetTime() < pxSpecialEffectsSettings->GetDelayTime()) return false;
    if (Asura_Font_System::s_bAnyFontHasLoaded) {
        if (wszString == NULL) {
            return false;
        }
        xCharData.m_fScale = Asura_Font_System::GetInlinedScaleFactor(wszString) * xCharData.m_fScale;
        xCharData.m_fGlyphScale = xCharData.m_fScale;
        pxFont = Asura_Font_System::s_apxFontStorage[Asura_Font_System::s_iCurrentFontHandle];
        xCharData.m_pxFont = pxFont;
        xCharData.m_fScale = xCharData.m_fScale * pxFont->m_fFontScale;
        
        fPlatformYScale = 1.0f;
        fCharacterHeight = pxFont->GetFontHeight() * xCharData.m_fScale * fPlatformYScale;
        fLineHeight = fCharacterHeight * fLineSpacing;
        // unrec +0x01F9: call 0xb184b3
        fRectWidthPixels = xCharData.m_xClipPixelRect.MaxX - xCharData.m_xClipPixelRect.MinX;
        fRectHeightPixels = xCharData.m_xClipPixelRect.MaxY - xCharData.m_xClipPixelRect.MinY;
        if (0.0f < fRectWidthPixels) {
            if (0.0f >= fRectHeightPixels) {
                ASURA_ASSERT(fRectWidthPixels >= 0.f && fRectHeightPixels >= 0.f, "Invalid Rectangle");
                return false;
            }
            fTextHeight = Asura_Font_System::GetTextHeight(wszString, uFormat, fCharacterHeight, fRectWidthPixels, xCharData.m_fScale, fLineHeight);
            Asura_Font_System::s_fMaxPrintedXCoord = fXOffset;
            x = Asura_Font_System::s_fMaxPrintedXCoord;
            Asura_Font_System::s_fLastPrintedYHeight = fYOffset;
            y = Asura_Font_System::s_fLastPrintedYHeight;
            // unrec +0x0331: je 0x1157c27
            // unrec +0x033B: je 0x1157bfd
            x = 0.0f;
            x = x + xCharData.m_xClipPixelRect.MinX;
            y = y + xCharData.m_xClipPixelRect.MinY;

            // unrec +0x037D: je 0x1157c87

            // unrec +0x0387: je 0x1157c63


            y = (fRectHeightPixels - fTextHeight) * 0.5f + y;

            // unrec +0x03B1: jmp 0x1157c87

            y = y - 0.5f * fTextHeight;




            // unrec +0x03DD: je 0x1157ce3


            // unrec +0x03E7: je 0x1157cbb

            y = fRectHeightPixels - fTextHeight + y;

            // unrec +0x0409: jmp 0x1157cd3

            y = y - fTextHeight;


            Asura_Font_System::s_fLastPrintedYHeight = y;





            
            bStartOnPixelBoundary = true;
            fUnadjustedX = x;
            fUnadjustedY = y;
            x = AdjustCoordToWholePixel(x, bStartOnPixelBoundary);
            y = AdjustCoordToWholePixel(y, bStartOnPixelBoundary);

            if (bStartOnPixelBoundary) {

                if (fUnadjustedX >= xCharData.m_xClipPixelRect.MinX && xCharData.m_xClipPixelRect.MinX > x) {
                    x = x + 1.0f;
                }
                if (fUnadjustedY >= xCharData.m_xClipPixelRect.MinY && xCharData.m_xClipPixelRect.MinY > y) {
                    y = y + 1.0f;
                }
            }

            wszLeftToPrint = wszString;
            wszNextBit = NULL;
            bStringEnded = false;


            xCharData.m_uCharCount = 0u;
            xCharData.m_uStringLength = Asura_StringUtil::GetLength(wszString);

            uCursorPos = xCharData.m_uStringLength;

            if (pxSpecialEffectsSettings->GetTeletype()) {

                uCursorPos = pxSpecialEffectsSettings->GetNumChars() + 1;

                if (uCursorPos > xCharData.m_uStringLength) {

                    uCursorPos = xCharData.m_uStringLength;
                }
            }

            while (!bStringEnded) {



















                // unrec +0x05BD: je 0x1157e81
                // unrec +0x05CF: jmp 0x1157e91
                wszNextBit = Asura_Font_System::FindSplitPoint_Unscaled(wszLeftToPrint, LargeFloat, xCharData.m_fScale, &fLineWidth, &iNumWordsRemaining, &bPrintHyphen);
                uLineLength = wszNextBit - wszLeftToPrint >> 1;
                xCharData.m_uStartLinePos = wszLeftToPrint - wszString >> 1;
                xCharData.m_uEndLinePos = xCharData.m_uStartLinePos + uLineLength;
                bStringEnded = *wszNextBit == 0;

                fStartX = x;

                fEndY = y + fCharacterHeight;


                // unrec +0x068E: je 0x1157f98


                // unrec +0x0698: je 0x1157f74

                fStartX = (fRectWidthPixels - fLineWidth) * 0.5f + fStartX;

                // unrec +0x06C2: jmp 0x1157f98

                fStartX = fStartX - 0.5f * fLineWidth;





                // unrec +0x06EE: je 0x1157fe4


                // unrec +0x06F8: je 0x1157fcc

                fStartX = fRectWidthPixels - fLineWidth + fStartX;

                // unrec +0x071A: jmp 0x1157fe4

                fStartX = fStartX - fLineWidth;



                if (bStartOnPixelBoundary) {

                    fStartX = AdjustCoordToWholePixel(fStartX, bStartOnPixelBoundary);
                }





                // unrec +0x0767: je 0x1158056
                if (iNumWordsRemaining > 1 && !bStringEnded) {
                    // unrec +0x0783: movzx ecx, word ptr [eax - 2]
                    // unrec +0x0787: cmp ecx, 0xa
                    // unrec +0x078A: je 0x1158056
                    fWordSpacingRemaining = fRectWidthPixels - fLineWidth;
                } else {
                    fWordSpacingRemaining = 0.0f;


                    iNumWordsRemaining = 0;
                }



                if (xCharData.m_xClipPixelRect.MaxY >= y && fEndY >= xCharData.m_xClipPixelRect.MinY) {

                    bPrevCharWasSpace = false;
                    fSpacingForLastChar = 0.0f;


                    xCharData.m_pxGlyphPage = NULL;

                    for (; wszLeftToPrint < wszNextBit && xCharData.m_xClipPixelRect.MaxX >= fStartX; wszLeftToPrint = wszLeftToPrint + 1) {

                        xCharData.m_wCurChar = *wszLeftToPrint;

                        if (xCharData.m_wCurChar == 10) {





                            xCharData.m_uCharCount = xCharData.m_uCharCount + 1;
                            continue;
                        }

                        // unrec +0x086C: call 0xafcb0a
                        // unrec +0x0871: mov dword ptr [ebp - 0x24], eax
                        if (xCharData.m_pxThisGlyph == NULL) {
                            continue;
                        }

                        fStartX = fStartX + fSpacingForLastChar;




                        bSpace = xCharData.m_wCurChar == 32;






                        if (bSpace && !bPrevCharWasSpace && fWordSpacingRemaining != 0.0f) {



                            ASURA_ASSERT(iNumWordsRemaining, "");

                            iNumWordsRemaining = iNumWordsRemaining - 1;


                            if (iNumWordsRemaining > 1) {

                                fAdditionalSpacing = (float)Asura_Maths::FloatToInt_Near(fWordSpacingRemaining / (float)iNumWordsRemaining);
                                ASURA_ASSERT(fAdditionalSpacing <= fWordSpacingRemaining, "");

                            } else {



                                fAdditionalSpacing = (float)Asura_Maths::FloatToInt_Chop(fWordSpacingRemaining);
                            }

                            fStartX = fStartX + fAdditionalSpacing;
                            fWordSpacingRemaining = fWordSpacingRemaining - fAdditionalSpacing;
                        }

                        bPrevCharWasSpace = bSpace;


                        fStartX = AdjustCoordToWholePixel(fStartX, false);



                        // unrec +0x0A4B: jne 0x1158341

                        xCharData.m_fX = fStartX;
                        xCharData.m_fY = y;
                        xCharData.m_bGlyphRequiresProjectRender = Asura_Font_System::s_bNextGlyphRequiresProjectRender;

                        // unrec +0x0A79: call dword ptr [0x1a2fe94]
                        // unrec +0x0A7F: add esp, 4
                        // unrec +0x0A89: movzx ecx, al
                        // unrec +0x0A8C: or ebx, ecx
                        // unrec +0x0A8E: mov byte ptr [ebp - 0x61], bl
                        fStartX = Asura_Font_System::GetWidthOfChar_Unscaled(xCharData.m_wCurChar, xCharData.m_fScale) + fStartX;



                        fSpacingForLastChar = Asura_Font_System::GetCharSpacing(xCharData.m_wCurChar, wszLeftToPrint[1], xCharData.m_fScale);

                        xCharData.m_uCharCount = xCharData.m_uCharCount + 1;


                        if (pxSpecialEffectsSettings->GetCursor() && uCursorPos == xCharData.m_uCharCount) {


                            xCharData.m_wCurChar = 95;

                            // unrec +0x0B1F: call 0xafcb0a
                            // unrec +0x0B24: mov dword ptr [ebp - 0x24], eax

                            // unrec +0x0B39: movzx edx, word ptr [ecx - 2]
                            // unrec +0x0B3D: push edx
                            // unrec +0x0B3E: call 0xb08504
                            // unrec +0x0B46: fadd dword ptr [ebp - 0x160]
                            // unrec +0x0B4C: fstp dword ptr [ebp - 0x160]
                            // unrec +0x0B5A: jne 0x1158458
                            xCharData.m_fX = fStartX;
                            xCharData.m_fY = y;
                            xCharData.m_bGlyphRequiresProjectRender = Asura_Font_System::s_bNextGlyphRequiresProjectRender;
                            xCharData.m_bRenderCursor = true;
                            // unrec +0x0B8C: call dword ptr [0x1a2fe94]
                            // unrec +0x0B92: add esp, 4
                            // unrec +0x0B9C: movzx ecx, al
                            // unrec +0x0B9F: or ebx, ecx
                            // unrec +0x0BA1: mov byte ptr [ebp - 0x61], bl
                            xCharData.m_bRenderCursor = false;
                        }
                    }
                    if (bPrintHyphen) {
                        wHyphen = 45;
                        // unrec +0x0BDF: call 0xafcb0a
                        // unrec +0x0BE4: mov dword ptr [ebp - 0x24], eax
                        // unrec +0x0BFC: movzx edx, word ptr [ecx - 2]
                        // unrec +0x0C00: push edx
                        // unrec +0x0C01: call 0xb08504
                        // unrec +0x0C09: fadd dword ptr [ebp - 0x160]
                        // unrec +0x0C0F: fstp dword ptr [ebp - 0x160]
                        // unrec +0x0C1D: jne 0x115855e
                        
                        fStartX = Asura_Font_System::GetWidthOfChar_Unscaled(wHyphen, xCharData.m_fScale) + fStartX;
                    }
                    Asura_Font_System::s_fLastPrintedXCoord = fStartX;
                    if (fStartX > Asura_Font_System::s_fMaxPrintedXCoord) {
                        Asura_Font_System::s_fMaxPrintedXCoord = fStartX;
                    }
                    // unrec +0x0D0A: je 0x1158666

                    ASURA_ASSERT(fWordSpacingRemaining < 1.0f, "");








                    ASURA_ASSERT(iNumWordsRemaining <= 1, "");


                } else {

                    xCharData.m_uCharCount = xCharData.m_uCharCount + uLineLength;
                }


                y = y + fLineHeight;

                wszLeftToPrint = wszNextBit;
            }


            // unrec +0x0DF3: jne 0x11586b5

            Asura_Font_System::s_fLastPrintedYHeight = y;


            pxViewArea = Asura_Camera::GetViewingArea();
            // unrec +0x0E16: je 0x11587c7
            if (pxViewArea != NULL) {
                Asura_Font_System::s_fLastPrintedYHeight = Asura_Font_System::s_fLastPrintedYHeight - (float)Asura_Viewport::GetHeight() * pxViewArea->m_fYOffset;
                Asura_Font_System::s_fLastPrintedYHeight = Asura_Font_System::s_fLastPrintedYHeight / ((float)Asura_Viewport::GetHeight() * pxViewArea->m_fHeight);

                Asura_Font_System::s_fLastPrintedXCoord = Asura_Font_System::s_fLastPrintedXCoord - (float)Asura_Viewport::GetWidth() * pxViewArea->m_fXOffset;
                Asura_Font_System::s_fLastPrintedXCoord = Asura_Font_System::s_fLastPrintedXCoord / ((float)Asura_Viewport::GetWidth() * pxViewArea->m_fWidth);

                Asura_Font_System::s_fMaxPrintedXCoord = Asura_Font_System::s_fMaxPrintedXCoord - (float)Asura_Viewport::GetWidth() * pxViewArea->m_fXOffset;
                Asura_Font_System::s_fMaxPrintedXCoord = Asura_Font_System::s_fMaxPrintedXCoord / ((float)Asura_Viewport::GetWidth() * pxViewArea->m_fWidth);
            }

            // unrec +0x0F1D: je 0x1158826

            Asura_Font_System::s_fLastPrintedYHeight = Asura_Font_System::s_fLastPrintedYHeight / (float)Asura_Viewport::GetHeight();
            Asura_Font_System::s_fLastPrintedXCoord = Asura_Font_System::s_fLastPrintedXCoord / (float)Asura_Viewport::GetWidth();
            Asura_Font_System::s_fMaxPrintedXCoord = Asura_Font_System::s_fMaxPrintedXCoord / (float)Asura_Viewport::GetWidth();


        }
    }
    return bDrawnAnything;
} // pdbx: the closing brace's line entry is line 2374



// match: 0x01158DA0
// stop: incomplete: partial lift
// Asura_Font_System::GetHeightOfText
float Asura_Font_System::GetHeightOfText(const wchar_t *wszString, const Asura_Bounding_Rectangle *pxClipRect, const float fLineSpacing, float fScale, const unsigned int uFormat)
{
    // pdbx: partial lift (2 of 142 instructions unrecognised)
    const Asura_ViewingArea *pxViewArea;
    float fPlatformYScale;
    float fCharacterHeight;
    float fTextHeight = 0.0f;
    float fRectWidthPixels;
    float fRectHeightPixels;
    float fLineHeight;
    float fYOffset;
    float fXOffset;
    static unsigned char ucIgnore;
    if (Asura_Font_System::s_bAnyFontHasLoaded) {
        if (wszString == NULL) {
            return 0.0f;
        }
        fScale = Asura_Font_System::GetInlinedScaleFactor(wszString) * fScale;
        fScale = fScale * Asura_Font_System::s_apxFontStorage[Asura_Font_System::s_iCurrentFontHandle]->m_fFontScale;
        
        fPlatformYScale = 1.0f;
        fCharacterHeight = Asura_Font_System::s_apxFontStorage[Asura_Font_System::s_iCurrentFontHandle]->GetFontHeight() * fScale * fPlatformYScale;
        fLineHeight = fCharacterHeight * fLineSpacing;
        Asura_Bounding_Rectangle xClipPixelRect;
        fXOffset = 0.0f;
        fYOffset = 0.0f;
        Asura_Font_System::GetPixelClipRectAndScaleOffsets(xClipPixelRect, fXOffset, fYOffset, pxClipRect, uFormat);
        fRectWidthPixels = xClipPixelRect.MaxX - xClipPixelRect.MinX;
        fRectHeightPixels = xClipPixelRect.MaxY - xClipPixelRect.MinY;
        if (0.0f < fRectWidthPixels) {
            if (0.0f >= fRectHeightPixels) {
                ASURA_ASSERT(fRectWidthPixels >= 0.f && fRectHeightPixels >= 0.f, "Invalid Rectangle");
                return 0.0f;
            }
            fTextHeight = Asura_Font_System::GetTextHeight(wszString, uFormat, fCharacterHeight, fRectWidthPixels, fScale, fLineHeight);
            pxViewArea = Asura_Camera::GetViewingArea();
            // unrec +0x01DD: je 0x1158fc3
            if (pxViewArea != NULL) {
                fTextHeight = fTextHeight - (float)Asura_Viewport::GetHeight() * pxViewArea->m_fYOffset;
                fTextHeight = fTextHeight / ((float)Asura_Viewport::GetHeight() * pxViewArea->m_fHeight);
            }
            // unrec +0x0229: je 0x1158fe2
            fTextHeight = fTextHeight / (float)Asura_Viewport::GetHeight();
        }
    }
    return fTextHeight;
} // pdbx: the closing brace's line entry is line 2428

// match: 0x01159110
// stop: incomplete: partial lift
// Asura_Font_System::GetWidthOfText
float Asura_Font_System::GetWidthOfText(const wchar_t *wszString, const Asura_Bounding_Rectangle *pxClipRect, float fScale, const unsigned int uFormat)
{
    // pdbx: partial lift (6 of 112 instructions unrecognised)
    const Asura_Font *pxFont;
    float fYOffset;
    float fXOffset;
    static unsigned char ucIgnore;
    const Asura_ViewingArea *pxViewArea;
    float fTextWidth = 0.0f;
    float fScreenWidth;
    if (Asura_Font_System::s_bAnyFontHasLoaded && wszString != NULL) {
        pxFont = Asura_Font_System::s_apxFontStorage[Asura_Font_System::s_iCurrentFontHandle];
        fXOffset = 0.0f;
        fYOffset = 0.0f;
        Asura_Bounding_Rectangle xClipPixelRect;
        fScale = Asura_Font_System::GetInlinedScaleFactor(wszString) * fScale;
        fScale = fScale * pxFont->m_fFontScale;

        Asura_Font_System::GetPixelClipRectAndScaleOffsets(xClipPixelRect, fXOffset, fYOffset, pxClipRect, uFormat);


        if (xClipPixelRect.MinX < xClipPixelRect.MaxX) {
            if (xClipPixelRect.MinY >= xClipPixelRect.MaxY) {
                ASURA_ASSERT(false, "Invalid clip-rectangle");
                return 0.0f;


            } else {

                pxViewArea = Asura_Camera::GetViewingArea();
                fScreenWidth = (float)Asura_Viewport::GetWidth();

                // unrec +0x013C: push ecx
                // unrec +0x013D: fstp dword ptr [esp]
                // unrec +0x0148: call 0xb1aa9c
                // unrec +0x0150: fstp dword ptr [ebp - 0x5c]
                // unrec +0x0159: je 0x11592a6
                if (pxViewArea != NULL) {
                    fTextWidth = fTextWidth - pxViewArea->m_fXOffset * fScreenWidth;
                    fTextWidth = fTextWidth / (pxViewArea->m_fWidth * fScreenWidth);
                }
                // unrec +0x019C: je 0x11592bd

                fTextWidth = fTextWidth / fScreenWidth;



                return fTextWidth;
            }






        }
    }
    return 0.0f;
} // pdbx: the closing brace's line entry is line 2490





// match: 0x01159430
// Asura_Font_System::Print
bool Asura_Font_System::Print(const Asura_Bounding_Rectangle &xRect, const float fXOffset, const float fYOffset, const float fLineSpacing, const float fScale, const unsigned int uColour, const unsigned int uFormat, const char *string, ...)
{
    char buffer[255];
    wchar_t uniString[255];
    va_list ap;
    int i;
    if (Asura_Font_System::s_bAnyFontHasLoaded && string != NULL) {
        if ((uFormat & 0x1000) != 0) {
            va_start(ap, string);
            Asura_PrintfToBfr(buffer, string, ap, 255u, true);
            va_end(ap);
        } else {
            Asura_PrintfToBfr(buffer, "%s", 255u, true, string);
        }
        for (i = 0; i < 255; i++) {
            uniString[i] = static_cast<wchar_t>(buffer[i]);
        }
        return Asura_Font_System::Print(xRect, fXOffset, fYOffset, fLineSpacing, fScale, uColour, uFormat, uniString);
    }
    return false;
}
// pdbx: overlap: the first line entry of Asura_Font_System::GetFontHeight is line 2532, but line 2529 is the first free one
// match: 0x01159620
// Asura_Font_System::GetFontHeight
float Asura_Font_System::GetFontHeight()
{
    const Asura_Font *pxFont = Asura_Font_System::s_apxFontStorage[Asura_Font_System::s_iCurrentFontHandle];
    if (pxFont != NULL) {
        float fPlatformYScale = Asura_Font_System::s_bUsePlatformYScaleFactor ? Asura_Font_System::GetPlatformYScaleFactor() : 1.0f;
        return pxFont->GetFontHeight() * pxFont->m_fFontScale * fPlatformYScale;
    }
    return 0.0f;
}
// pdbx: overlap: the first line entry of Asura_Font_System::DestroyFont is line 2545, but line 2546 is the first free one





// match: 0x011596E0
// stop: CRC ucIgnore scope id differs (0 bytes differ)
// Asura_Font_System::DestroyFont
void Asura_Font_System::DestroyFont(int iFontHandle)
{
    const Asura_Font *pxFont;
    pxFont = Asura_Font_System::GetFont(iFontHandle);






    ASURA_ASSERT(pxFont->m_uNumGlyphPages == 1, "");
    const Asura_Font_GlyphPage &xFontGlyphPage = *pxFont->m_pxGlyphPages;

    Asura_Texture_Management::DestroyTexture(xFontGlyphPage.m_iFontTextureIndex);

    delete Asura_Font_System::s_apxFontStorage[iFontHandle];
    Asura_Font_System::s_apxFontStorage[iFontHandle] = NULL;
} // pdbx: the closing brace's line entry is line 2563









































































































































// match: 0x01159820
// stop: incomplete: partial lift
// Asura_Font_System::GetCharSpacing
float Asura_Font_System::GetCharSpacing(wchar_t wChar, wchar_t wNextChar, float fScale)
{
    // pdbx: partial lift (2 of 82 instructions unrecognised)
    float fSpacing;
    const Asura_Font *pxFont;
    const Asura_Font_KerningData *pxKerningData;
    const Asura_Font_Glyph *pxCurCharGlyph;
    unsigned int uIdx;
    unsigned int uNumKerningValues;
    float fKernAmount;
    fSpacing = 0.0f;
    pxFont = Asura_Font_System::s_apxFontStorage[Asura_Font_System::s_iCurrentFontHandle];
    
    pxKerningData = NULL;
    if (pxKerningData != NULL && dbg_bUseKerningData) {
        pxCurCharGlyph = pxFont->GetGlyphData(wChar, 0u, NULL, true, true);
        uIdx = pxCurCharGlyph->usKerningIndex;
        if (pxCurCharGlyph != NULL) {
            uIdx = pxCurCharGlyph->usKerningIndex;
            if (uIdx != 65535u) {
                // unrec +0x00B5: lea edx, [ecx + eax*2]
                // unrec +0x00B8: mov dword ptr [ebp - 0x20], edx
                uNumKerningValues = pxKerningData->usCount;
                pxKerningData = pxKerningData + 1;
                uNumKerningValues = uNumKerningValues - 1;
                while (uNumKerningValues != 0u) {
                    if (pxKerningData->wFollowingChar == wNextChar) {
                        fKernAmount = static_cast<float>(pxKerningData[1].sKernAmount);
                        fSpacing = fKernAmount * fScale + fSpacing;
                        break;
                    }

                    pxKerningData = pxKerningData + 2;
                }
            }
        }
    }

    fSpacing = Asura_Font_System::Project_GetCharSpacing(wChar, wNextChar, fScale) + fSpacing;

    return fSpacing;
}











// match: 0x011599E0
// stop: incomplete: partial lift
// Asura_Font_System::StoreFontDetails
bool Asura_Font_System::StoreFontDetails(Asura_Font *pxNewFont)
{








    ASURA_ASSERTF(FindFontInternal(pxNewFont->m_szFileName) == ASURA_INVALID_HANDLE, "Font '%s' already exists.", pxNewFont->m_szFileName);
    int iFree = -1;
    int i = 0;
    for (; i < 6; i = i + 1) {
        if (Asura_Font_System::s_apxFontStorage[i] == NULL) {
            iFree = i;
            break;
        }
    }
    if (iFree != -1) {
        Asura_Font_System::s_apxFontStorage[iFree] = pxNewFont;
        Asura_Font_System::s_bAnyFontHasLoaded = true;
        Asura_Font_System::s_iCurrentFontHandle = iFree;

        return true;

    }


    ASURA_ASSERT(false, "Too many fonts loaded. May need to increase ASURA_MAX_FONTS.");
    return false;
}
// pdbx: overlap: the first line entry of Asura_Font_System::StoreKerningData is line 2796, but line 2793 is the first free one





































// match: 0x01159B90
// Asura_Font_System::StoreKerningData
bool Asura_Font_System::StoreKerningData(Asura_Font_KerningData *pxKerningData, unsigned int uNumEntries)
{
    Asura_Font *pxFont;
    pxFont = Asura_Font_System::s_apxFontStorage[Asura_Font_System::s_iCurrentFontHandle];



    ASURA_ASSERT(!pxFont->m_pxKerningData, "");
    pxFont->m_pxKerningData = pxKerningData;
    pxFont->m_uNumKerningDataEntries = uNumEntries;
    return true;
}
// pdbx: overlap: the first line entry of Asura_Font_System::SetFont is line 2813, but line 2810 is the first free one


// match: 0x01159C60
// Asura_Font_System::SetFont
void Asura_Font_System::SetFont(int iFontHandle)
{
    if (iFontHandle != -1 && Asura_Font_System::s_apxFontStorage[iFontHandle] != NULL) {
        Asura_Font_System::s_iCurrentFontHandle = iFontHandle;
    } else {
        Asura_Font_System::s_iCurrentFontHandle = Asura_Font_System::s_iDefaultFontHandle;



        ASURA_ASSERT(false, "No font available for selection with that handle! Trying to revert to default font.");
    }
}
// match: 0x01159D30
// Asura_Font_System::SetFontToDefault
void Asura_Font_System::SetFontToDefault()
{
    Asura_Font_System::SetFont(Asura_Font_System::s_iDefaultFontHandle);
}
// match: 0x01159D80
// Asura_Font_System::SetDefaultFontHandle
void Asura_Font_System::SetDefaultFontHandle(int iFontHandle)
{
    if (iFontHandle != -1 && Asura_Font_System::s_apxFontStorage[iFontHandle] != NULL) {
        Asura_Font_System::s_iDefaultFontHandle = iFontHandle;
    } else {



        ASURA_ASSERT(false, "No font available for selection with that handle! Ignoring.");
    }
}
// match: 0x01159E50
// Asura_Font_System::GetFontScale
float Asura_Font_System::GetFontScale(int iFontHandle)
{
    if (iFontHandle != -1 && Asura_Font_System::s_apxFontStorage[iFontHandle] != NULL) {
        return Asura_Font_System::s_apxFontStorage[iFontHandle]->m_fFontScale;
    }
    return 1.0f;
}


// match: 0x01159EB0
// Asura_Font_System::GetFontHandle
int Asura_Font_System::GetFontHandle(const char *szName)
{
    int iIndex = Asura_Font_System::FindFontInternal(szName);

    ASURA_ASSERTF(ASURA_INVALID_HANDLE != iIndex, "font '%s' not loaded", szName);
    return iIndex;
}
// match: 0x01159F80
// Asura_Font_System::GetFontHandle
int Asura_Font_System::GetFontHandle(const unsigned int uFontNameHash)
{
    int iIndex = Asura_Font_System::FindFontInternal(uFontNameHash);

    ASURA_ASSERTF(ASURA_INVALID_HANDLE != iIndex, "font name hash'%x' not loaded", uFontNameHash);
    return iIndex;
}
// pdbx: overlap: the first line entry of Asura_Font_System::IsFontLoaded is line 2875, but line 2902 is the first free one
// match: 0x0115A050
// Asura_Font_System::IsFontLoaded
bool Asura_Font_System::IsFontLoaded(const char *szName)
{
    return Asura_Font_System::FindFontInternal(szName) != -1;
} // pdbx: the closing brace's line entry is line 2877
// pdbx: overlap: the first line entry of Asura_Font_System::IsFontLoaded is line 2880, but line 2909 is the first free one
// match: 0x0115A0B0
// Asura_Font_System::IsFontLoaded
bool Asura_Font_System::IsFontLoaded(const unsigned int uFontNameHash)
{
    return Asura_Font_System::FindFontInternal(uFontNameHash) != -1;
} // pdbx: the closing brace's line entry is line 2882
// pdbx: overlap: the first line entry of Asura_Font_System::FindFontInternal is line 2886, but line 2916 is the first free one
// match: 0x0115A110
// Asura_Font_System::FindFontInternal
int Asura_Font_System::FindFontInternal(const char *szName)
{
    // pdbx: partial lift (1 of 28 instructions unrecognised)
    int i;
    const Asura_Font *pxFont;
    i = 0;
    for (; i < 6; i = i + 1) {
        pxFont = Asura_Font_System::s_apxFontStorage[i];
        if (pxFont != NULL) {
            if (!stricmp(szName, pxFont->m_szFileName)) {
                return i;
            }
        }
    }
    return -1;
} // pdbx: the closing brace's line entry is line 2904
// pdbx: overlap: the first line entry of Asura_Font_System::FindFontInternal is line 2907, but line 2935 is the first free one
// match: 0x0115A1C0
// Asura_Font_System::FindFontInternal
int Asura_Font_System::FindFontInternal(const unsigned int uFontNameHash)
{
    // pdbx: partial lift (1 of 25 instructions unrecognised)
    unsigned int uFontHash;
    int i;
    const Asura_Font *pxFont;
    i = 0;
    for (; i < 6; i = i + 1) {
        pxFont = Asura_Font_System::s_apxFontStorage[i];
        if (pxFont != NULL) {
            uFontHash = Asura_GetHashID(pxFont->m_szFileName);
            if (uFontHash == uFontNameHash) {
                return i;
            }
        }
    }
    return -1;
} // pdbx: the closing brace's line entry is line 2925
// pdbx: overlap: the first line entry of Asura_Font_System::SetTranslucencyMode is line 2928, but line 2956 is the first free one
// match: 0x0115A270
// Asura_Font_System::SetTranslucencyMode
ASURA_TRANSLUCENCY_MODE Asura_Font_System::SetTranslucencyMode(ASURA_TRANSLUCENCY_MODE eNewMode)
{
    ASURA_TRANSLUCENCY_MODE eOldMode;
    eOldMode = Asura_Font_System::s_eTranslucencyMode;
    Asura_Font_System::s_eTranslucencyMode = eNewMode;
    return eOldMode;
} // pdbx: the closing brace's line entry is line 2932
// pdbx: overlap: the first line entry of Asura_Font::Asura_Font is line 2940, but line 2966 is the first free one
// match: 0x0115A2C0
// Asura_Font::Asura_Font
Asura_Font::Asura_Font()
{
    m_pxGlyphPages = NULL;
    m_pxKerningData = NULL;
    m_fFontScale = 1.0f;
    m_bIsDistanceFieldFont = false;
} // pdbx: the closing brace's line entry is line 2945
// pdbx: overlap: the first line entry of Asura_Font::~Asura_Font is line 2948, but line 2976 is the first free one
// match: 0x0115A330
// Asura_Font::~Asura_Font
Asura_Font::~Asura_Font()
{
    delete[] m_pxKerningData;
    delete[] m_pxGlyphPages;
}
// pdbx: overlap: the first line entry of Asura_Font::GetGlyphData is line 2954, but line 2986 is the first free one
// match: 0x0115A3F0
// stop: incomplete: partial lift
// Asura_Font::GetGlyphData
const Asura_Font_Glyph *Asura_Font::GetGlyphData(wchar_t wcThisChar, unsigned int uFormat, const Asura_Font_GlyphPage **ppxGlyphPage, bool bAssertIfUndefined, bool bReturnUnsupportedCharacterGlyph) const
{
    // pdbx: partial lift (11 of 220 instructions unrecognised)
    const Asura_Font_Glyph *pxThisGlyph;
    Asura_Font_GlyphPage *pxThisPage;
    unsigned int uSearchEnd;
    unsigned int uSearchStart;
    unsigned int uSearchPos;
    static unsigned char ucIgnore;
    bool bSetupOK;
    wchar_t wcUnsupportedCharacterGlyph;
    if (!wcThisChar) {
        return NULL;
    }
    pxThisGlyph = Asura_Font_System::Project_GetGlyphData(wcThisChar, uFormat, ppxGlyphPage, bAssertIfUndefined);
    if (pxThisGlyph != NULL) {
        return pxThisGlyph;
    }
    // unrec +0x0065: je 0x115a476
    if (wcThisChar >= 97 && wcThisChar <= 122) {
        wcThisChar = static_cast<wchar_t>(wcThisChar + 65504);
    }
    pxThisPage = m_pxGlyphPages;
    for (; pxThisPage < m_pxGlyphPages + m_uNumGlyphPages; pxThisPage = pxThisPage + 1) {
        if (wcThisChar >= pxThisPage->m_wcRangeMin && wcThisChar <= pxThisPage->m_wcRangeMax) {
            if (static_cast<unsigned int>(pxThisPage->m_wcRangeMax - pxThisPage->m_wcRangeMin + 1) != pxThisPage->m_uNumChars) {
                if (wcThisChar == pxThisPage->m_wcRangeMin) {
                    if (ppxGlyphPage != NULL) {
                        *ppxGlyphPage = pxThisPage;
                    }
                    return pxThisPage->m_pxGlyphArray + (wcThisChar - pxThisPage->m_wcRangeMin);
                } else {
                    if (wcThisChar == pxThisPage->m_wcRangeMax) {
                        if (ppxGlyphPage != NULL) {
                            *ppxGlyphPage = pxThisPage;
                        }
                        return pxThisPage->m_pxGlyphArray + (pxThisPage->m_uNumChars - 1);
                    } else {
                        uSearchStart = 0u;
                        uSearchEnd = pxThisPage->m_uNumChars - 1;
                        while (true) {
                            uSearchPos = (uSearchEnd + uSearchStart) >> 1;
                            if (pxThisPage->m_pxGlyphArray[uSearchPos].wcThisChar == wcThisChar) {
                                if (ppxGlyphPage != NULL) {
                                    *ppxGlyphPage = pxThisPage;
                                }
                                return &pxThisPage->m_pxGlyphArray[uSearchPos];
                            } else if (pxThisPage->m_pxGlyphArray[uSearchPos].wcThisChar > wcThisChar) {
                                uSearchEnd = uSearchPos;
                            } else {
                                uSearchStart = uSearchPos;
                            }
                            if (uSearchEnd - uSearchStart <= 1u) {
                                break;
                            }
                        }
                    }
                }
                // unrec +0x020E: jmp 0x115a481
                if (true) {
                    return NULL;
                }
                AsuraAssert_CheckForInitialise();
                if (ucIgnore != g_ucAssertIgnoreCounter && bAssertIfUndefined) {
                    bSetupOK = Asura_AssertfSetup("c:\\sourcecode\\asura_root\\asura\\independent\\rendering\\asura_font_system.cpp", 2954 + 81, "!bAssertIfUndefined", &ucIgnore);
                    
                }
                if (bReturnUnsupportedCharacterGlyph) {
                    wcUnsupportedCharacterGlyph = static_cast<wchar_t>(Asura_Font_System::Project_GetUnsupportedGlyphReplacementCharacter());
                    
                    return NULL;
                }
            }
        }
    }
    return NULL;
} // pdbx: the closing brace's line entry is line 3050
// pdbx: overlap: the first line entry of Asura_Font::GetFontHeight is line 3053, but line 3077 is the first free one
// match: 0x0115A7B0
// Asura_Font::GetFontHeight
float Asura_Font::GetFontHeight() const
{
    return m_fFontHeight;
} // pdbx: the closing brace's line entry is line 3055
// pdbx: overlap: the first line entry of Asura_Font::IsValidCharacter is line 3058, but line 3084 is the first free one
// match: 0x0115A7F0
// Asura_Font::IsValidCharacter
bool Asura_Font::IsValidCharacter(wchar_t wcThisChar) const
{
    switch (wcThisChar) {
    case L'\n':
    case L'\r':
        return true;
    }
    return GetGlyphData(wcThisChar, 0u, NULL, false, false) != NULL;
}

// pdbx: globals the PDB places in Asura_Font_System.obj (their lines are not recorded):
//   0x0199681C  const float LargeFloat;
//   0x01A2FE84  float Asura_Font_System::s_fShadowOffsetX;
//   0x01A2FE88  float Asura_Font_System::s_fShadowOffsetY;
//   0x01A2FE8C  bool Asura_Font_System::s_bUsePlatformYScaleFactor;
//   0x01A2FE8D  bool dbg_bUseKerningData;
//   0x01A2FE90  ASURA_TRANSLUCENCY_MODE Asura_Font_System::s_eTranslucencyMode;
//   0x01A2FE94  bool (__cdecl *Asura_Font_System::s_pfnRenderSpecialEffectCharacterCallback)(Asura_Font_System::Render_Effects_Glyph_Data *);
//   0x01A2FE98  float dbg_fHeavyDropShadowAlpha;
//   0x01A2FE9C  float dbg_fLightDropShadowAlpha;
//   0x01BD1D78  Asura_Font *Asura_Font_System::s_apxFontStorage[6];
//   0x01BD1D90  int Asura_Font_System::s_iCurrentFontHandle;
//   0x01BD1D94  int Asura_Font_System::s_iDefaultFontHandle;
//   0x01BD1D98  bool Asura_Font_System::s_bAnyFontHasLoaded;
//   0x01BD1D99  bool Asura_Font_System::s_bNextGlyphRequiresProjectRender;
//   0x01BD1D9A  bool Asura_Font_System::s_bIsFontSRGB;
//   0x01BD1D9B  bool dbg_bUseExactPixelBoundaries;
//   0x01BD1D9C  float Asura_Font_System::s_fLastPrintedYHeight;
//   0x01BD1DA0  float Asura_Font_System::s_fLastPrintedXCoord;
//   0x01BD1DA4  float Asura_Font_System::s_fMaxPrintedXCoord;
//   0x01BD1DA8  float Asura_Font_System::s_fPixelSpacing;
//   0x01BD1DAC  float Asura_Font_System::s_fProportionalSpacing;
//   0x01BD1DB0  unsigned int Asura_Font_System::s_uCharacterColour;
//   0x01BD1DB4  unsigned int Asura_Font_System::s_uStringColour;
//   0x01BD1DB8  unsigned int Asura_Font_System::s_uCharacterFormat;

// pdbx: functions the PDB places in Asura_Font_System.obj whose lines are in other files (or that have none):
//   0x01158CC0  Asura_Font_Special_Effects::GetDelayTime  c:\sourcecode\asura_root\asura\independent\rendering\asura_font_special_effects.h:71
//   0x01157630  Asura_Font_Special_Effects::GetTime  c:\sourcecode\asura_root\asura\independent\rendering\asura_font_special_effects.h:74
//   0x01158D00  Asura_Font_Special_Effects::GetNumChars  c:\sourcecode\asura_root\asura\independent\rendering\asura_font_special_effects.h:77
//   0x01157670  Asura_Font_Special_Effects::GetTeletype  c:\sourcecode\asura_root\asura\independent\rendering\asura_font_special_effects.h:91
//   0x011576B0  Asura_Font_Special_Effects::GetDecrypt  c:\sourcecode\asura_root\asura\independent\rendering\asura_font_special_effects.h:107
//   0x011576F0  Asura_Font_Special_Effects::GetDecryptTime  c:\sourcecode\asura_root\asura\independent\rendering\asura_font_special_effects.h:111
//   0x01157730  Asura_Font_Special_Effects::GetDecryptChangeCharTime  c:\sourcecode\asura_root\asura\independent\rendering\asura_font_special_effects.h:115
//   0x01157770  Asura_Font_Special_Effects::GetCursor  c:\sourcecode\asura_root\asura\independent\rendering\asura_font_special_effects.h:123
//   0x011577B0  Asura_Font_Special_Effects::GetCursorFlashTime  c:\sourcecode\asura_root\asura\independent\rendering\asura_font_special_effects.h:127
//   0x011577F0  Asura_Font_Special_Effects::GetCursorStopTime  c:\sourcecode\asura_root\asura\independent\rendering\asura_font_special_effects.h:131
//   0x011556B0  Asura_Font_System::IsRomajiCharacter  c:\sourcecode\asura_root\asura\independent\rendering\asura_font_system.h:415
//   0x0115A890  Asura_Maths::Max<float>  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:57
//   0x0115A900  Asura_Maths::Min<float>  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:63
//   0x011593D0  Asura_Maths::Abs  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:68
//   0x01157830  Asura_Maths::FloatToInt  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:274
//   0x01153A50  Asura_Maths::FloatToInt_Near  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:285
//   0x011530A0  Asura_Maths::FloatToInt_Chop  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:291
//   0x01158D40  Asura_Font_System::Render_Effects_Glyph_Data::Render_Effects_Glyph_Data  (no line entries)
