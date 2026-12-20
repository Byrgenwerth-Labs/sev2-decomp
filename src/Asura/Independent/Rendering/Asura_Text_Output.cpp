#include <stdarg.h>
#include <string.h>

#include "Core/Asura_String.h"
#include "Core/Asura_TextureManagement.h"
#include "Rendering/Asura_Font_System.h"
#include "Rendering/Asura_Render.h"
#include "Rendering/Asura_Text_Output.h"

// data: 0x01A30040
int Asura_Text_Output::s_iSmallFontHandle = -1;
// data: 0x01A30044
int Asura_Text_Output::FontTextureIndex = -1;
// data: 0x01BE5D16
bool Asura_Text_Output::s_bDisableText = false;
















// match: 0x01170C10
// Asura_Text_Output::Initialise
void Asura_Text_Output::Initialise()
{
    FontTextureIndex = Asura_Texture_Management::AddTextureWithResetGroup(FontFilename, 1, NULL);
}

// match: 0x01170C70
// Asura_Text_Output::Shutdown
void Asura_Text_Output::Shutdown()
{
    Asura_Texture_Management::DestroyTexture(FontTextureIndex);
    FontTextureIndex = -1;
}

// match: 0x01170CD0
// Asura_Text_Output::IsInitialised
bool Asura_Text_Output::IsInitialised()
{
    return FontTextureIndex != -1;
}

// match: 0x01170D10
// Asura_Text_Output::LoadFonts
void Asura_Text_Output::LoadFonts()
{
    if (!Asura_Font_System::IsFontLoaded("\\fonts\\Arial_9")) {
        Asura_Texture_Management::LoadAsuraFileUsingResetGroup("Fonts\\Tools\\ToolsFont.asr", 1);
    }
    s_iSmallFontHandle = Asura_Font_System::GetFontHandle("\\fonts\\Arial_9");
}

// match: 0x01170D90
// Asura_Text_Output::Print
void Asura_Text_Output::Print(float x, float y, unsigned int colour, int formatflags, const char *string, ...)
{
    if (s_bDisableText) {
        return;
    }

    char buffer[255];
    char *stringPtr = buffer;

    {
        va_list ap;
        va_start(ap, string);
        Asura_PrintfToBfr(buffer, string, ap, 255, true);
        va_end(ap);
    }

    if (formatflags != 0) {
        float fWidth = WidthOfString(buffer, formatflags);
        if (formatflags & 1) {
            x -= fWidth;
        } else if (formatflags & 2) {
            x -= fWidth / 2.0f;
        }
    }

    x *= 10.0f;
    y *= 14.0f;

    if ((formatflags & 4) && (s_iSmallFontHandle != -1)) {
        unsigned int uFormat = 0x1000;
        x = static_cast<float>(Asura_Maths::FloatToInt(x));
        y = static_cast<float>(Asura_Maths::FloatToInt(y));
        Asura_Font_System::SetFont(s_iSmallFontHandle);
        Asura_Font_System::Print(x, y, colour, uFormat, "%s", buffer);
        return;
    }

    Asura_Render::Overlay.Colour = colour;
    Asura_Render::Overlay.TextureIndex = FontTextureIndex;
    Asura_Render::Overlay.TranslucencyMode = ASURA_TRANSLUCENCY_NORMAL;

    x = Asura_Maths::Round(x);
    y = Asura_Maths::Round(y);

    Asura_Render::Overlay.Y[0] = y;
    Asura_Render::Overlay.Y[1] = y;
    Asura_Render::Overlay.Y[2] = y + 14.0f;
    Asura_Render::Overlay.Y[3] = y + 14.0f;

    Asura_Render::CurrentStates.RequestWireFrameMode(false);

    while (*stringPtr) {
        char c = *stringPtr++;
        if (c != ' ') {
            float topLeftU = (((c & 0xF) << 4) + 1) / 256.0f;
            float topLeftV = (((c >> 4) << 4) + 1) / 256.0f;
            float delta = 0.0f;
            float deltaWidth = (10.0f / 256.0f) + delta;
            float deltaHeight = (14.0f / 256.0f) + delta;

            Asura_Render::Overlay.U[0] = topLeftU + delta;
            Asura_Render::Overlay.V[0] = topLeftV + delta;
            Asura_Render::Overlay.U[1] = topLeftU + deltaWidth;
            Asura_Render::Overlay.V[1] = topLeftV + delta;
            Asura_Render::Overlay.U[2] = topLeftU + deltaWidth;
            Asura_Render::Overlay.V[2] = topLeftV + deltaHeight;
            Asura_Render::Overlay.U[3] = topLeftU + delta;
            Asura_Render::Overlay.V[3] = topLeftV + deltaHeight;

            Asura_Render::Overlay.X[0] = x;
            Asura_Render::Overlay.X[3] = x;
            Asura_Render::Overlay.X[1] = x + 10.0f;
            Asura_Render::Overlay.X[2] = x + 10.0f;

            Asura_Render::Overlay.m_bNonRotated = true;
            Asura_Render::Overlay.Render(true);
        }
        x += 10.0f;
    }
}

// match: 0x01171380
// Asura_Text_Output::LengthOfString
int Asura_Text_Output::LengthOfString(const char *string, ...)
{
    char buffer[255];
    char *stringPtr = buffer;

    {
        va_list ap;
        va_start(ap, string);
        Asura_PrintfToBfr(buffer, string, ap, 255, true);
        va_end(ap);
    }

    int length = 0;
    while (*stringPtr++ != '\0') {
        length++;
    }
    return length + 1;
}

// match: 0x011714E0
// Asura_Text_Output::ConvertPixelsToPrintCoords
void Asura_Text_Output::ConvertPixelsToPrintCoords(float &x, float &y)
{
    x /= 10.0f;
    y /= 14.0f;
}

// match: 0x01171550
// stop: gate splices wrong strlen ILT thunk (tool gap; per-unit MATCH)
// Asura_Text_Output::WidthOfString
float Asura_Text_Output::WidthOfString(const char *pszString, int iFormat)
{
    if (pszString == NULL) {
        return 0.0f;
    }
    if ((iFormat & 4) && (s_iSmallFontHandle != -1)) {
        Asura_Font_System::SetFont(s_iSmallFontHandle);
        float fPixelWidth = Asura_Font_System::GetWidthOfString(pszString, 1.0f, 0xFFFFFFFF);
        return fPixelWidth / 10.0f;
    } else {
        return static_cast<float>(strlen(pszString));
    }
}

// match: 0x01171620
// Asura_Text_Output::HeightOfString
float Asura_Text_Output::HeightOfString(const char *pszString, int iFormat)
{
    if (pszString == NULL) {
        return 0.0f;
    } else {
        float fHeight = 1.0f;
        const char *pcCurrentCharacter = pszString;
        while (*pcCurrentCharacter != '\0') {
            if (*pcCurrentCharacter == '\n') {
                fHeight += 1.0f;
            }
            ++pcCurrentCharacter;
        }
        return fHeight;
    }
}

// match: 0x011716C0
// Asura_Text_Output::TrimStringToWidth
bool Asura_Text_Output::TrimStringToWidth(char *szString, float fMaxWidth, int iFormat, bool bAddEllipses)
{
    unsigned int uLen = Asura_StringUtil::GetLength(szString);
    if ((bAddEllipses && uLen < 4) || (!bAddEllipses && uLen < 2)) {
        return false;
    }

    uLen -= bAddEllipses ? 3 : 1;

    while (WidthOfString(szString, iFormat) > fMaxWidth) {
        if (uLen == 0) {
            return false;
        }

        if (bAddEllipses) {
            szString[uLen] = '.';
            szString[uLen + 1] = '.';
            szString[uLen + 2] = '.';
            szString[uLen + 3] = '\0';
        } else {
            szString[uLen] = '\0';
        }
        uLen--;
    }

    return true;
}
