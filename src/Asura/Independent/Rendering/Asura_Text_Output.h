#pragma once

static const char *FontFilename = "\\tools\\font.dds";

class Asura_Text_Output {
public:
    static void Initialise();
    static void Shutdown();
    static bool IsInitialised();
    static void Print(float x, float y, unsigned int colour, int formatflags, const char *string, ...);
    static void ConvertPixelsToPrintCoords(float &x, float &y);
    static int LengthOfString(const char *string, ...);
    static float WidthOfString(const char *pszString, int iFormat);
    static float HeightOfString(const char *pszString, int iFormat);
    static int GetSmallFontHandle();
    static void LoadFonts();
    static bool TrimStringToWidth(char *szString, float fMaxWidth, int iFormat, bool bAddEllipses);
    static void SetDisableText(bool);

private:
    static int FontTextureIndex;
    static int s_iSmallFontHandle;
    static bool s_bDisableText;
};
