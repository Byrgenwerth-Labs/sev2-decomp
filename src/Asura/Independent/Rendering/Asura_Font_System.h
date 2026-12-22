#pragma once

#include "Core/Asura_Maths.h"
#include "Rendering/Asura_DF_Font_Settings.h"
#include "Rendering/Asura_RenderStates.h"
#include "Rendering/Asura_Render.h"
class Asura_Font;
class Asura_Font_Special_Effects;

struct Asura_Font_Glyph {
    enum { INVALID_KERNING_IDX = 65535 };
    float u;
    float v;
    float width;
    float u_DF;
    float width_DF;
    wchar_t wcThisChar;
    unsigned short usKerningIndex;
};
union Asura_Font_KerningData {
    unsigned short usCount;
    wchar_t wFollowingChar;
    short sKernAmount;
};

class Asura_Font_GlyphPage {
public:
    char m_acTextureFileName[100];
    int m_iFontTextureIndex;
    Asura_Font_Glyph *m_pxGlyphArray;
    wchar_t m_wcRangeMin;
    wchar_t m_wcRangeMax;
    unsigned int m_uTexWidth;
    unsigned int m_uTexHeight;
    unsigned int m_uNumChars;
    // match: 0x00C2A950
    Asura_Font_GlyphPage()
    {
        m_pxGlyphArray = NULL;
    }
    // match: 0x00C2AB20
    ~Asura_Font_GlyphPage()
    {
        if (m_pxGlyphArray != NULL) {
            delete[] m_pxGlyphArray;
        }
    }
};

class Asura_Font_System {
public:
    class Render_Effects_Glyph_Data {
    public:
        const Asura_Font *m_pxFont;
        const wchar_t *m_wszString;
        wchar_t m_wCurChar;
        Asura_Bounding_Rectangle m_xClipPixelRect;
        float m_fX;
        float m_fY;
        float m_fScale;
        float m_fGlyphScale;
        unsigned int m_uFormat;
        const Asura_Font_GlyphPage *m_pxGlyphPage;
        const Asura_Font_Glyph *m_pxThisGlyph;
        unsigned int m_uColour;
        unsigned int m_uCharCount;
        unsigned int m_uStringLength;
        unsigned int m_uStartLinePos;
        unsigned int m_uEndLinePos;
        bool m_bRenderCursor;
        bool m_bGlyphRequiresProjectRender;
        const Asura_Font_Special_Effects *m_pxSpecialEffectsSettings;
    };
    static void Print(const float, const float, const unsigned int, const unsigned int, const wchar_t *, ...);
    static void Print(const float, const float, const unsigned int, const unsigned int, const char *, ...);
    static void Print(const float, const float, const float, const unsigned int, const unsigned int, const wchar_t *, ...);
    static void Print(const float, const float, const float, const unsigned int, const unsigned int, const char *, ...);
    static bool Print(const Asura_Bounding_Rectangle &, const float, const float, const float, const float, const unsigned int, const unsigned int, const char *, ...);
    static bool Print(const Asura_Bounding_Rectangle &, const float, const float, const float, const float, const unsigned int, const unsigned int, const wchar_t *, ...);
    static bool PrintShortString(const char *, const Asura_Bounding_Rectangle *, float, float, float, float, unsigned int, unsigned int);
    static bool PrintLongString(const wchar_t *, const Asura_Bounding_Rectangle *, float, float, const float, float, const unsigned int, const unsigned int, const int *, const Asura_Bounding_Rectangle *);
    static bool PrintSpecialEffectsString(const wchar_t *, const Asura_Bounding_Rectangle *, float, float, const float, float, const unsigned int, const unsigned int, const Asura_Font_Special_Effects *);
    static bool DefaultRenderSpecialEffects(Asura_Font_System::Render_Effects_Glyph_Data *);
    static void SetSpecialEffectsCallback(bool (__cdecl *)(Asura_Font_System::Render_Effects_Glyph_Data *));
    static bool PrintChar(const Asura_Bounding_Rectangle *, float, float, const float, const unsigned int, const Asura_Font_Glyph *, const Asura_Font_GlyphPage *);
    static bool Project_PrintChar(const Asura_Bounding_Rectangle *, const float, const float, float, const unsigned int, const wchar_t);
    static const wchar_t *FindSplitPoint(const wchar_t *, float, float, float &, int &);
    static void SetFont(int);
    static void SetFontToDefault();
    static int GetFontHandle(const char *);
    static int GetFontHandle(const unsigned int);
    static void SetDefaultFontHandle(int);
    static float GetFontScale(int);
    static bool IsFontLoaded(const char *);
    static bool IsFontLoaded(const unsigned int);
    static bool DoesFontHandleExist(int iFontHandle);
    static int GetCurrentFontHandle() { return s_iCurrentFontHandle; } // match: 0x0103F9A0
    static void SetStartGlyph(int, int);
    static float GetFontHeight();
    static void SetPixelSpacing(float);
    static void Initialise();
    static void Shutdown();
    static void Reset();
    static float GetWidthOfChar(char, float);
    static float GetWidthOfChar(wchar_t, float);
    static float GetWidthOfString(const char *, float, unsigned int);
    static float GetWidthOfString(const wchar_t *, float, unsigned int);
    static float GetHeightOfText(const wchar_t *, const Asura_Bounding_Rectangle *, const float, float, const unsigned int);
    static float GetWidthOfText(const wchar_t *, const Asura_Bounding_Rectangle *, float, const unsigned int);
    static bool StoreFontDetails(Asura_Font *);
    static bool StoreKerningData(Asura_Font_KerningData *, unsigned int);
    static const Asura_Font *GetFont(int iFontHandle);
    static void DestroyFont(int);
    static void SetFontSRGB(bool bSRGB);
    static bool GetFontSRGB();
    static float GetNextLinesYCoordinate();
    static float GetLastPrintedXCoordinate();
    static float GetMaxPrintedXCoordinate();
    static void SetUsePlatformYScaleFactor(bool);
    static void SetCharacterPixelSpacing(float);
    static float GetCharacterPixelSpacing();
    static void SetCharacterProportionalSpacing(float);
    static float GetCharacterProportionalSpacing();
    static ASURA_TRANSLUCENCY_MODE SetTranslucencyMode(ASURA_TRANSLUCENCY_MODE);
    static void DoUnitTests();
    static unsigned int s_uStringColour;
    static unsigned int s_uCharacterColour;
    static unsigned int s_uCharacterFormat;
    static float s_fShadowOffsetX;
    static float s_fShadowOffsetY;
    static void SetDFSettings(const Asura_DF_Font_Settings &xSettings);

private:
    static float GetCharSpacing(wchar_t, wchar_t, float);
    static float Project_GetCharSpacing(wchar_t, wchar_t, float);
    static float GetInlinedScaleFactor(const wchar_t *);
    static void GetPixelClipRectAndScaleOffsets(Asura_Bounding_Rectangle &, float &, float &, const Asura_Bounding_Rectangle *, const unsigned int);
    static float GetWidthOfChar_Unscaled(wchar_t, float);
    static const wchar_t *FindSplitPoint_Unscaled(const wchar_t *, float, float, float *, int *, bool *);
    static float GetTextHeight(const wchar_t *, const unsigned int, const float, const float, const float, const float);
    static float GetTextWidth(const wchar_t *, const unsigned int, const float, const float);
    static float GetPlatformYScaleFactor();
    static int FindFontInternal(const char *);
    static int FindFontInternal(const unsigned int);
    static int s_iCurrentFontHandle;
    static int s_iDefaultFontHandle;
    static int ConsoleRemoveFont(int, bool, bool);
    static Asura_Font *s_apxFontStorage[6];
    static bool s_bAnyFontHasLoaded;
    static float s_fPixelSpacing;
    static float s_fProportionalSpacing;
    static float s_fLastPrintedYHeight;
    static float s_fLastPrintedXCoord;
    static float s_fMaxPrintedXCoord;
    static bool s_bIsFontSRGB;
    static void Project_Initialise();
    static void Project_Shutdown();
    static float Project_GetWidthOfChar(wchar_t, float);
    // match: 0x011556B0
    static bool IsRomajiCharacter(wchar_t wcChar)
    {
        return (wcChar >= L'A' && wcChar <= L'Z') ||
               (wcChar >= L'a' && wcChar <= L'z') ||
               (wcChar >= L'0' && wcChar <= L'9') ||
               (wcChar >= 0xFF21 && wcChar <= 0xFF3A) ||
               (wcChar >= 0xFF41 && wcChar <= 0xFF5A) ||
               (wcChar >= 0xFF10 && wcChar <= 0xFF19);
    }
    static bool s_bNextGlyphRequiresProjectRender;
    static bool s_bUsePlatformYScaleFactor;
    static ASURA_TRANSLUCENCY_MODE s_eTranslucencyMode;
    static bool (__cdecl *s_pfnRenderSpecialEffectCharacterCallback)(Asura_Font_System::Render_Effects_Glyph_Data *);
    static Asura_DF_Font_Settings s_xDFFontSettings;

public:
    static const Asura_Font_Glyph *Project_GetGlyphData(wchar_t, unsigned int, const Asura_Font_GlyphPage **, bool);
    static wchar_t Project_GetUnsupportedGlyphReplacementCharacter();
};

class Asura_Font {
    friend class Asura_Chunk_Font;
    friend class Asura_Font_System;
public:
    int FillFontData(Asura_Font *);
    const Asura_Font_Glyph *GetGlyphData(wchar_t, unsigned int, const Asura_Font_GlyphPage **, bool, bool) const;
    float GetFontHeight() const;
    bool IsValidCharacter(wchar_t) const;
    bool IsDistanceFieldFont() const;

    float m_fFontHeight;
    Asura_Font_GlyphPage *m_pxGlyphPages;
    unsigned int m_uNumGlyphPages;
    char m_szFileName[100];
    float m_fFontScale;
    Asura_Font_KerningData *m_pxKerningData;
    unsigned int m_uNumKerningDataEntries;
    bool m_bIsDistanceFieldFont;

private:
    Asura_Font();
    ~Asura_Font();
};


































































































// match: 0x00F8FD30
inline const Asura_Font *Asura_Font_System::GetFont(int iFontHandle) { return s_apxFontStorage[iFontHandle]; }
// match: 0x0101DB80
inline bool Asura_Font_System::DoesFontHandleExist(int iFontHandle) { return iFontHandle != -1 && s_apxFontStorage[iFontHandle] != NULL; }


































// match: 0x00F8F170
inline void Asura_Font_System::SetDFSettings(const Asura_DF_Font_Settings &xSettings) { s_xDFFontSettings.Copy(xSettings); }






















































































































// match: 0x00F8FD70
inline bool Asura_Font::IsDistanceFieldFont() const { return m_bIsDistanceFieldFont; }

// match: 0x00FB1CE0
inline void Asura_Font_System::SetFontSRGB(bool bSRGB) { s_bIsFontSRGB = bSRGB; }
// match: 0x00FB1D20
inline bool Asura_Font_System::GetFontSRGB() { return s_bIsFontSRGB; }

// guess: the header of the Print format flags; no line information names it
enum ASURA_TEXTFORMAT_ID {
    ASURA_TEXTFORMAT_DEFAULT = 0,
    ASURA_TEXTFORMAT_RELATIVEPOSITION = 1,
    ASURA_TEXTFORMAT_LEFTJUSTIFIED = 2,
    ASURA_TEXTFORMAT_CENTREJUSTIFIED = 4,
    ASURA_TEXTFORMAT_RIGHTJUSTIFIED = 8,
    ASURA_TEXTFORMAT_CAMERARELATIVEPOSITION = 16,
    ASURA_TEXTFORMAT_VERTICALBOTTOMJUSTIFIED = 32,
    ASURA_TEXTFORMAT_VERTICALCENTREJUSTIFIED = 64,
    ASURA_TEXTFORMAT_WORDWRAP = 128,
    ASURA_TEXTFORMAT_RELATIVETORECT = 256,
    ASURA_TEXTFORMAT_CAPITALISED = 512,
    ASURA_TEXTFORMAT_DONTRENDER = 1024,
    ASURA_TEXTFORMAT_FULLYJUSTIFIED = 2048,
    ASURA_TEXTFORMAT_FORMATSTRING = 4096,
    ASURA_TEXTFORMAT_DROPSHADOWS = 8192,
    ASURA_TEXTFORMAT_LIGHTDROPSHADOWS = 16384,
    ASURA_TEXTFORMAT_STARTONPIXELBOUNDARY = 65536,
};
