#include "GUIMenu/Asura_GUIMenu_Element_Text.h"
#include "GUIMenu/Asura_GUIMenu_Menu_Page.h"
#include "GUIMenu/Asura_GUIMenu_Modifier.h"
#include "GUIMenu/Asura_GUIMenu_Animator.h"
#include "GUIMenu/Asura_GUIMenu_System.h"
#include "GUIMenu/Asura_Profiling_GUIMenu.h"
#include "Rendering/Asura_Font_System.h"
#include "Rendering/Asura_Font_Special_Effects.h"
#include "Rendering/Asura_DF_Font_Settings.h"
#include "Rendering/Asura_Viewport.h"
#include "Core/Asura_Timers.h"
#include "Core/Asura_Maths.h"
#include "Core/Asura_Handle.h"
#include "Core/Asura_Hash.h"
#include "Core/Asura_String.h"
#include "Core/Asura_HashedLocalisedText.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"

// data: 0x01A2E770
Asura_GUIMenu_Root::ConvertOldStyleFlagsMappings g_axConvertTextStyleFlags[9] = {
    { 65536, Asura_GUIMenu_Root::ASURA_GUIMENU_ELEMENT_TEXT_STYLE_FLAG_FONT_SCALE },
    { 131072, Asura_GUIMenu_Root::ASURA_GUIMENU_ELEMENT_TEXT_STYLE_FLAG_TEXT },
    { 262144, Asura_GUIMenu_Root::ASURA_GUIMENU_ELEMENT_TEXT_STYLE_FLAG_FONT_NAME },
    { 524288, Asura_GUIMenu_Root::ASURA_GUIMENU_ELEMENT_TEXT_STYLE_FLAG_TEXT_ID },
    { 1048576, Asura_GUIMenu_Root::ASURA_GUIMENU_ELEMENT_TEXT_STYLE_FLAG_OFFSET_X },
    { 2097152, Asura_GUIMenu_Root::ASURA_GUIMENU_ELEMENT_TEXT_STYLE_FLAG_OFFSET_Y },
    { 4194304, Asura_GUIMenu_Root::ASURA_GUIMENU_ELEMENT_TEXT_STYLE_FLAG_RENDER_FLAGS },
    { 8388608, Asura_GUIMenu_Root::ASURA_GUIMENU_ELEMENT_TEXT_STYLE_FLAG_LINE_SPACING },
    { 0, Asura_GUIMenu_Root::ASURA_GUIMENU_STYLE_MAX_FLAGS },
};

// data: 0x01A2E7B8
const wchar_t *g_wszScrollPadText = L"  ---  ";















































// match: 0x00F924A0
Asura_GUIMenu_Element_Text::Asura_GUIMenu_Element_Text()
: m_xDisplayAreaInPixels(0.0f, 0.0f, 0.0f, 0.0f)
, m_pwszText(NULL)
, m_uMaxTextCharsInclNull(0)
, m_iFontID(-1)
, m_uFontNameHash(0)
, m_uTextID(0)
, m_uTextPageHash(0x33155Fu)
, m_uTextRenderFlags(128u)
, m_fOffsetX(0.0f)
, m_fOffsetY(0.0f)
, m_fFontScale(1.0f)
, m_fScrollRate(0.0f)
, m_fScrollOffset(0.0f)
, m_fLineSpacing(1.0f)
, m_iCursorPosition(-1)
, m_bIsScrolling(false)
, m_bIsScrollingInitialised(false)
, m_bShouldUpdateDisplayArea(true)
{
    m_usType = 1002;























    m_pxSpecialEffectsSettings = NULL;
    m_pxDFSettings = NULL;





    SetTextRenderFlag(32768u, true);


}



// match: 0x00F927A0
Asura_GUIMenu_Element_Text::~Asura_GUIMenu_Element_Text()
{
    ReleaseStringSpace();

    if (m_pxSpecialEffectsSettings != NULL) {

        delete m_pxSpecialEffectsSettings;
    }

    if (m_pxDFSettings != NULL) {

        delete m_pxDFSettings;
    }


}



// match: 0x00F928B0
void Asura_GUIMenu_Element_Text::SetEnableSpecialEffects(bool bEnable)
{
    if (bEnable == true && m_pxSpecialEffectsSettings == NULL) {

        m_pxSpecialEffectsSettings = new Asura_Font_Special_Effects;

    } else if (!bEnable && m_pxSpecialEffectsSettings != NULL) {

        delete m_pxSpecialEffectsSettings;
        m_pxSpecialEffectsSettings = NULL;
    }
}



// match: 0x00F92A10
void Asura_GUIMenu_Element_Text::Render(unsigned int uState)
{
    Asura_GUIMenu_Element_Base::Render(uState);
}

// match: 0x00F92A70
void Asura_GUIMenu_Element_Text::Render(unsigned int uState, const Asura_Bounding_Rectangle &xBounds)
{


    bool bIsUnclampedFromParent = false;







    if (m_iFontID == -1 && m_uFontNameHash != 0) {

        m_iFontID = Asura_Font_System::GetFontHandle(m_uFontNameHash);



        ASURA_ASSERTF(m_iFontID != ASURA_INVALID_HANDLE, "Couldn't find font to use for GUIMenu text element '%s' on page '%s'.", GetNameAsChar(), FindOwnerMenu() ? FindOwnerMenu()->GetNameAsChar() : "unknown");
    }



    Asura_Bounding_Rectangle xRect = xBounds;
    xRect.MinX = static_cast<float>(Asura_Maths::FloatToInt_Chop(xRect.MinX));
    xRect.MinY = static_cast<float>(Asura_Maths::FloatToInt_Chop(xRect.MinY));


    const wchar_t *wszText = GetResolvedText();
    float fFontScale = GetFontScale();
    float fOffsetX = GetOffsetX();
    float fOffsetY = GetOffsetY();
    unsigned int uRenderFlags = GetTextRenderFlags();
    float fScrollRate = GetScrollRate();
    float fLineSpacing = GetTextLineSpacing();
    const int *piCursorPos = (m_iCursorPosition >= 0) ? &m_iCursorPosition : NULL;

    unsigned int uCol = GetColour().ToUIntARGB(false);
    ASURA_TRANSLUCENCY_MODE eTransMode = GetTranslucencyMode();

    int iFontID = m_iFontID;

    bool bUsedDFfont = UsesDFFont();

    if (GetTextRenderFlag(32768u)) {

        if (m_xUnscaledLocalBounds.GetWidth() != 0.0f && m_xUnscaledLocalBounds.GetHeight() != 0.0f) {


            float fParentScale = m_xScaledWorldBounds.GetWidth() / m_xUnscaledLocalBounds.GetWidth();
            fParentScale = Asura_Maths::Min<float>(fParentScale, m_xScaledWorldBounds.GetHeight() / m_xUnscaledLocalBounds.GetHeight());
            fFontScale *= fParentScale;
        }
    }

    bool bUseClippingRect = false;

    Asura_Bounding_Rectangle xCropRect;
    if (GetParentObject() != NULL && GetParentObject()->GetCropRectForChildren(xCropRect) && m_bClipToParent && !bIsUnclampedFromParent) {

        bUseClippingRect = true;
    }












    ApplyModifierChanges(uState, xRect, xCropRect, fScrollRate, fOffsetX, fOffsetY, fFontScale, uCol, eTransMode, uRenderFlags, &wszText, iFontID);


    if (eTransMode == ASURA_TRANSLUCENCY_NORMAL || eTransMode == ASURA_TRANSLUCENCY_GLOWING) {


        if ((uCol & 0xFF000000) == 0) {

            return;
        }
    }

    ASURA_TRANSLUCENCY_MODE eOldMode = Asura_Font_System::SetTranslucencyMode(eTransMode);

    if (bUsedDFfont == true && m_pxDFSettings != NULL) {

        Asura_Font_System::SetDFSettings(*m_pxDFSettings);
    }

    if (wszText != NULL || piCursorPos != NULL) {


        if (iFontID != -1) {

            Asura_Font_System::SetFont(iFontID);
        }


        float fStringWidth = 0.0f;
        float fPadWidth = 0.0f;

        UpdateScrolling(fFontScale, xRect.GetWidth(), fScrollRate, fStringWidth, fPadWidth);

        if (IsScrolling()) {

            fOffsetX = -m_fScrollOffset;
        }






















        float fMaxX = static_cast<float>(Asura_Viewport::GetWidth());
        float fMaxY = static_cast<float>(Asura_Viewport::GetHeight());

        if (xRect.MinX < 0.0f && xRect.MaxX < 0.0f) {

            return;
        }

        if (xRect.MinX > fMaxX && xRect.MaxX > fMaxX) {

            return;
        }

        if (xRect.MinY < 0.0f && xRect.MaxY < 0.0f) {

            return;
        }

        if (xRect.MinY > fMaxY && xRect.MaxY > fMaxY) {

            return;
        }

        if (IsScrolling()) {

            uRenderFlags |= 256;

            uRenderFlags &= ~4u;


            Asura_Font_System::PrintLongString(wszText, &xRect, fOffsetX, fOffsetY, fLineSpacing, fFontScale, uCol, uRenderFlags, NULL, NULL);


            fOffsetX += fStringWidth;
            Asura_Font_System::PrintLongString(g_wszScrollPadText, &xRect, fOffsetX, fOffsetY, fLineSpacing, fFontScale, uCol, uRenderFlags, NULL, NULL);


            fOffsetX += fPadWidth;
            Asura_Font_System::PrintLongString(wszText, &xRect, fOffsetX, fOffsetY, fLineSpacing, fFontScale, uCol, uRenderFlags, NULL, NULL);

        } else {

            if (m_pxSpecialEffectsSettings != NULL) {

                if (m_pxSpecialEffectsSettings->GetLastFrameNum() + 1 < Asura_Timers::GetFrameNumber()) {


                    m_pxSpecialEffectsSettings->Start();
                }


                m_pxSpecialEffectsSettings->Update();
            }

            uRenderFlags |= 256;
            if (fOffsetX != 0.0f) {


                uRenderFlags &= ~128u;
            }

            if (bUsedDFfont == true && m_pxDFSettings != NULL && m_pxDFSettings->m_bDropShadow == true) {

                Asura_DF_Font_Settings xSpecialSettings;
                xSpecialSettings.Copy(*m_pxDFSettings);

                xSpecialSettings.m_fTolerance = 1.0f;
                xSpecialSettings.m_bOutline = false;

                xSpecialSettings.m_bOuterGlow = true;

                Asura_Bounding_Rectangle xShadowRect = xRect;
                Asura_Vector_2 xDisplace;
                xDisplace.x = xSpecialSettings.m_fDropShadowOffsetX * fFontScale;
                xDisplace.y = xSpecialSettings.m_fDropShadowOffsetY * fFontScale;

                xShadowRect.Displace(xDisplace);

                xSpecialSettings.m_fOuterGlowMin = xSpecialSettings.m_fDropShadowMin;
                xSpecialSettings.m_fOuterGlowMax = xSpecialSettings.m_fDropShadowMax;
                xSpecialSettings.m_xOuterGlowColour = xSpecialSettings.m_xDropShadowColour;

                Asura_Font_System::SetDFSettings(xSpecialSettings);

                if (m_pxSpecialEffectsSettings != NULL) {











                    Asura_Font_System::PrintSpecialEffectsString(wszText, &xShadowRect, fOffsetX, fOffsetY, fLineSpacing, fFontScale, uCol, uRenderFlags, m_pxSpecialEffectsSettings);

                } else {


                    Asura_Font_System::PrintLongString(wszText, &xShadowRect, fOffsetX, fOffsetY, fLineSpacing, fFontScale, uCol, uRenderFlags, piCursorPos, NULL);
                }


                Asura_Font_System::SetDFSettings(*m_pxDFSettings);
            }

            if (m_pxSpecialEffectsSettings != NULL) {











                Asura_Font_System::PrintSpecialEffectsString(wszText, &xRect, fOffsetX, fOffsetY, fLineSpacing, fFontScale, uCol, uRenderFlags, m_pxSpecialEffectsSettings);

            } else
            if (bUsedDFfont == true && m_pxDFSettings != NULL && m_pxDFSettings->m_bDrawEffectsMultipass == true && m_pxDFSettings->m_bOuterGlow == true) {

                Asura_DF_Font_Settings xSpecialSettings;
                xSpecialSettings.Copy(*m_pxDFSettings);


                xSpecialSettings.m_fTolerance = 1.0f;
                xSpecialSettings.m_bOutline = false;

                Asura_Font_System::SetDFSettings(xSpecialSettings);


                Asura_Font_System::PrintLongString(wszText, &xRect, fOffsetX, fOffsetY, fLineSpacing, fFontScale, uCol, uRenderFlags, piCursorPos, NULL);


                xSpecialSettings.m_fTolerance = m_pxDFSettings->m_fTolerance;
                xSpecialSettings.m_bOutline = m_pxDFSettings->m_bOutline;


                xSpecialSettings.m_bOuterGlow = false;
                Asura_Font_System::SetDFSettings(xSpecialSettings);

                if (bUseClippingRect == true) {


                    Asura_Font_System::PrintLongString(wszText, &xCropRect, fOffsetX, fOffsetY, fLineSpacing, fFontScale, uCol, uRenderFlags, piCursorPos, &xRect);

                } else {


                    Asura_Font_System::PrintLongString(wszText, &xRect, fOffsetX, fOffsetY, fLineSpacing, fFontScale, uCol, uRenderFlags, piCursorPos, NULL);
                }

            } else {

                if (bUseClippingRect == true) {


                    Asura_Font_System::PrintLongString(wszText, &xCropRect, fOffsetX, fOffsetY, fLineSpacing, fFontScale, uCol, uRenderFlags, piCursorPos, &xRect);

                } else {


                    Asura_Font_System::PrintLongString(wszText, &xRect, fOffsetX, fOffsetY, fLineSpacing, fFontScale, uCol, uRenderFlags, piCursorPos, NULL);
                }
            }
        }
    }


    Asura_Font_System::SetTranslucencyMode(eOldMode);

}


// match: 0x00F93D70
void Asura_GUIMenu_Element_Text::Copy(const Asura_GUIMenu_Root *pxSource)
{
    Asura_GUIMenu_Element_Base::Copy(pxSource);

    const Asura_GUIMenu_Element_Text *pxSourceText = static_cast<const Asura_GUIMenu_Element_Text *>(pxSource);





    m_uFontNameHash = pxSourceText->GetFontNameHash();



    SetTextPageHash(pxSourceText->GetTextPageHash());
    if (pxSourceText->GetText() != NULL) {

        SetText(pxSourceText->GetText());

    } else {

        SetTextID(pxSourceText->GetTextID());
    }
    SetFontScale(pxSourceText->GetFontScale());
    SetTextRenderFlags(pxSourceText->GetTextRenderFlags());
    SetOffsetX(pxSourceText->GetOffsetX());
    SetOffsetY(pxSourceText->GetOffsetY());
    SetScrollRate(pxSourceText->GetScrollRate());
    SetTextLineSpacing(pxSourceText->GetTextLineSpacing());

    SetEnableSpecialEffects(pxSourceText->AreSpecialEffectsEnabled());

    if (pxSourceText->GetSpecialEffectsSettings() != NULL) {

        m_pxSpecialEffectsSettings->Copy(pxSourceText->GetSpecialEffectsSettings());
    }

    if (pxSourceText->GetDFSettings() != NULL) {

        CreateDFSettings();
        m_pxDFSettings->Copy(*pxSourceText->GetDFSettings());
    }
}
// match: 0x00F94150
void Asura_GUIMenu_Element_Text::CopySpecial(const Asura_GUIMenu_Root *pxSource, Asura_GUIMenu_Root::Copy_Special eCopyType)
{
    Asura_GUIMenu_Root::CopySpecial(pxSource, eCopyType);


    if (pxSource->GetType() == 1002) {

        const Asura_GUIMenu_Element_Text *pxSourceText = static_cast<const Asura_GUIMenu_Element_Text *>(pxSource);

        if (eCopyType == COPY_MAIN) {





            m_uFontNameHash = pxSourceText->GetFontNameHash();



            SetTextPageHash(pxSourceText->GetTextPageHash());
            if (pxSourceText->GetText() != NULL) {

                SetText(pxSourceText->GetText());

            } else {

                SetTextID(pxSourceText->GetTextID());
            }
            SetFontScale(pxSourceText->GetFontScale());
            SetTextRenderFlags(pxSourceText->GetTextRenderFlags());
            SetOffsetX(pxSourceText->GetOffsetX());
            SetOffsetY(pxSourceText->GetOffsetY());
            SetScrollRate(pxSourceText->GetScrollRate());
            SetTextLineSpacing(pxSourceText->GetTextLineSpacing());

            SetEnableSpecialEffects(pxSourceText->AreSpecialEffectsEnabled());

            if (pxSourceText->GetSpecialEffectsSettings() != NULL) {

                m_pxSpecialEffectsSettings->Copy(pxSourceText->GetSpecialEffectsSettings());

            }
        } else if (eCopyType == COPY_DF_SETTINGS) {

            if (pxSourceText->GetDFSettings() != NULL) {

                CreateDFSettings();
                m_pxDFSettings->Copy(*pxSourceText->GetDFSettings());
            }
        }
    }
}


// match: 0x00F94360
bool Asura_GUIMenu_Element_Text::ContainsPos(const Asura_Vector_2 &xPos) const
{





    if (IsRenderingDisabled()) { return false; }

    Asura_Bounding_Rectangle xBounds = GetScaledWorldBounds();

    Asura_Font_System::SetFont(GetFontID());
    float fFontScale = GetFontScale();
    if (GetTextRenderFlag(32768u)) {

        if (m_xUnscaledLocalBounds.GetWidth() != 0.0f && m_xUnscaledLocalBounds.GetHeight() != 0.0f) {


            float fParentScale = m_xScaledWorldBounds.GetWidth() / m_xUnscaledLocalBounds.GetWidth();
            fParentScale = Asura_Maths::Min<float>(fParentScale, m_xScaledWorldBounds.GetHeight() / m_xUnscaledLocalBounds.GetHeight());
            fFontScale *= fParentScale;
        }
    }
    float fTextWidth = Asura_Font_System::GetWidthOfString(GetResolvedText(), fFontScale, 0xFFFFFFFFu);
    if (fTextWidth < xBounds.GetWidth()) {

        if (GetTextRenderFlags() & 8) {

            xBounds.MinX = xBounds.MaxX - fTextWidth;

        } else if (GetTextRenderFlags() & 4) {

            xBounds.MinX += (xBounds.GetWidth() - fTextWidth) / 2.0f;
            xBounds.MaxX = xBounds.MinX + fTextWidth;

        } else {

            xBounds.MaxX = xBounds.MinX + fTextWidth;
        }
    }

    return xBounds.Contains(xPos);



}


// match: 0x00F946C0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Asura_GUIMenu_Element_Text::SetText(const Asura_String &xText)
{
    wchar_t *pwszUnicodeString = new wchar_t[xText.GetLength() + 1];
    if (pwszUnicodeString != NULL) {


        Asura_PrintfToBfr(pwszUnicodeString, L"%S", xText.GetLength() + 1, true, xText.GetString());

        SetText(pwszUnicodeString);

        delete[] pwszUnicodeString;
    }
}


// match: 0x00F947D0
void Asura_GUIMenu_Element_Text::SetText(const wchar_t *wszTextString)
{
    ASURA_ASSERT(wszTextString != NULL, "Asura_GUIMenu_Element_Text::SetText - wszTextString == NULL.");

    if (wszTextString != NULL) {



        if (m_pxSpecialEffectsSettings != NULL && (m_pwszText == NULL || wcsicmp(wszTextString, m_pwszText) != 0)) {

            m_pxSpecialEffectsSettings->Stop();
        }

        AllocStringSpace(Asura_StringUtil::GetLength(wszTextString) + 1);
        wcscpy(m_pwszText, wszTextString);
    }

    SetShouldUpdateDisplayArea();
}


// match: 0x00F94980
void Asura_GUIMenu_Element_Text::ClearText()
{
    ReleaseStringSpace();

    if (m_pxSpecialEffectsSettings != NULL) {

        m_pxSpecialEffectsSettings->Stop();
    }

    SetShouldUpdateDisplayArea();
}


// match: 0x00F94A00
const wchar_t *Asura_GUIMenu_Element_Text::GetText() const
{
    return m_pwszText;
}


// match: 0x00F94A40
const wchar_t *Asura_GUIMenu_Element_Text::GetResolvedText() const
{
    if (m_pwszText != NULL) {

        return m_pwszText;

    } else if (GetTextID() != 0) {

        return Asura_HashedLocalisedText::GetString(m_uTextPageHash, GetTextID());
    }
    return NULL;
}


// match: 0x00F94AE0
bool Asura_GUIMenu_Element_Text::IsValidText() const
{
    return m_pwszText != NULL;
}
// match: 0x00F94B30
bool Asura_GUIMenu_Element_Text::IsBlank() const
{

    return (!IsValidText() || *GetText() == 0) && GetTextID() == 0;
}


// match: 0x00F94BD0
unsigned int Asura_GUIMenu_Element_Text::GetTextID() const
{
    return m_uTextID;
}


// match: 0x00F94C10
void Asura_GUIMenu_Element_Text::SetTextID(unsigned int uTextID)
{
    m_uTextID = uTextID;

    ReleaseStringSpace();

    if (m_pxSpecialEffectsSettings != NULL) {

        m_pxSpecialEffectsSettings->Stop();
    }
    SetShouldUpdateDisplayArea();
}



// match: 0x00F94CA0
const wchar_t *Asura_GUIMenu_Element_Text::GetTextUsingTextID() const
{
    return Asura_HashedLocalisedText::GetString(m_uTextPageHash, GetTextID());
}


// match: 0x00F94D10
void Asura_GUIMenu_Element_Text::SetTextPageHash(unsigned int uTextPageHash)
{
    m_uTextPageHash = uTextPageHash;

    SetShouldUpdateDisplayArea();
}


// match: 0x00F94D70
void Asura_GUIMenu_Element_Text::CreateDFSettings()
{
    if (m_pxDFSettings == NULL && UsesDFFont() == true) {



        m_pxDFSettings = new Asura_DF_Font_Settings;
    }

}
// match: 0x00F94E50
bool Asura_GUIMenu_Element_Text::UsesDFFont() const
{
    int iFontID = m_iFontID;
    if (iFontID == -1 && m_uFontNameHash != 0) {

        iFontID = GetFontID();
    }

    if (iFontID != -1) {

        const Asura_Font *pxFont = Asura_Font_System::GetFont(iFontID);

        if (pxFont != NULL) {

            return pxFont->IsDistanceFieldFont();
        }
    }

    return false;
}


// match: 0x00F94F00
void Asura_GUIMenu_Element_Text::SetFontByName(const char *szFontName)
{



    m_iFontID = -1;

    m_uFontNameHash = Asura_GetHashID(szFontName);

    SetShouldUpdateDisplayArea();
}









// match: 0x00F94F80
unsigned int Asura_GUIMenu_Element_Text::GetFontNameHash() const
{
    return m_uFontNameHash;
}


// match: 0x00F94FC0
void Asura_GUIMenu_Element_Text::SetFontScale(float fFontScale)
{
    m_fFontScale = fFontScale;

    SetShouldUpdateDisplayArea();
}
// match: 0x00F95030
float Asura_GUIMenu_Element_Text::GetFontScale() const
{

    return m_fFontScale;
}


// match: 0x00F95070
float *Asura_GUIMenu_Element_Text::GetFontScalePointer()
{
    return &m_fFontScale;
}


// match: 0x00F950B0
int Asura_GUIMenu_Element_Text::GetFontID() const
{

    if (m_iFontID == -1) {

        if (m_uFontNameHash != 0) {

            const_cast<Asura_GUIMenu_Element_Text *>(this)->m_iFontID = Asura_Font_System::GetFontHandle(m_uFontNameHash);



            ASURA_ASSERTF(m_iFontID != ASURA_INVALID_HANDLE, "Failed to find font for GUIMenu text element '%s' on page '%s'.", GetNameAsChar(), FindOwnerMenu() ? FindOwnerMenu()->GetNameAsChar() : "unknown");
        }
    }


    return m_iFontID;
}
































































































// match: 0x00F95220
bool Asura_GUIMenu_Element_Text::GetTextRenderFlag(unsigned int uFlag) const
{
    return (m_uTextRenderFlags & uFlag) != 0;
}


// match: 0x00F95270
unsigned int Asura_GUIMenu_Element_Text::GetTextRenderFlags() const
{
    return m_uTextRenderFlags;
}


// match: 0x00F952B0
void Asura_GUIMenu_Element_Text::SetTextRenderFlags(unsigned int uFlags)
{
    m_uTextRenderFlags = uFlags;
    SetShouldUpdateDisplayArea();
}


// match: 0x00F95310
void Asura_GUIMenu_Element_Text::SetTextLineSpacing(float fLineSpacing)
{
    m_fLineSpacing = fLineSpacing;
    SetShouldUpdateDisplayArea();
}


// match: 0x00F95380
void Asura_GUIMenu_Element_Text::SetTextRenderFlag(unsigned int uFlagsToSet, bool bFlagSet)
{
    if (bFlagSet) {

        m_uTextRenderFlags |= uFlagsToSet;

    } else {

        m_uTextRenderFlags &= ~uFlagsToSet;
    }

    SetShouldUpdateDisplayArea();
}














// match: 0x00F95420
void Asura_GUIMenu_Element_Text::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_GUIMenu_Root *pxParentObject, unsigned int uChunkVersion)
{

    char acName[1024];
    wchar_t wszName[1024];
    Asura_String xFontName;

    Asura_GUIMenu_Element_Base::ReadFromChunkStream(xStream, pxParentObject, 0xFFFFFFFFu);



    if (uChunkVersion < 6) {


        if (uChunkVersion < 4) {

            xStream.ReadString(acName, 1024);

        } else {



            unsigned int uCharCount;
            xStream >> uCharCount;

            wszName[0] = 0;

            for (unsigned int u = 0; u < uCharCount; u++) {

                xStream >> wszName[u];
                wszName[u + 1] = 0;
            }
        }

        if (uChunkVersion < 4) {

            Asura_PrintfToBfr(wszName, L"%S", 1024, true, acName);
        }

        if (wszName[0] != 0) {

            SetText(wszName);
        }
    }

    if (uChunkVersion >= 6) {

        xStream >> m_uTextPageHash;
    }

    if (uChunkVersion >= 2) {

        unsigned int uTextID;
        xStream >> uTextID;
        if (uTextID != 0) {

            SetTextID(uTextID);
        }
    }






    if (uChunkVersion >= 8) {

        xStream >> m_uFontNameHash;

    } else {

        xStream.ReadString(acName, 1024);
        m_uFontNameHash = Asura_GetHashID(acName);
    }




    if (uChunkVersion >= 1) {

        xStream >> m_fFontScale;
    }


    if (uChunkVersion >= 3) {

        xStream >> m_uTextRenderFlags;
    }

    if (uChunkVersion < 5) {


        m_uTextRenderFlags |= 128;
    }

    if (uChunkVersion >= 5) {

        xStream >> m_fScrollRate;
    }



    if (uChunkVersion >= 7) {

        xStream >> m_fLineSpacing;
    }












    if (uChunkVersion >= 10) {

        xStream >> m_fOffsetX;
        xStream >> m_fOffsetY;
    }


    ReadAllChildObjects(xStream, this);


    if (uChunkVersion >= 11) {


        bool bSpecialEffects;
        xStream >> bSpecialEffects;

        SetEnableSpecialEffects(bSpecialEffects);

        if (bSpecialEffects && m_pxSpecialEffectsSettings != NULL) {

            m_pxSpecialEffectsSettings->ReadFromChunkStream(xStream);
        }
    }





    if (uChunkVersion >= 12) {

        bool bUsesDFFont;
        xStream >> bUsesDFFont;

        if (bUsesDFFont == true) {

            CreateDFSettings();
            ASURA_ASSERTF(m_pxDFSettings, "Failed to create depth field font settings for text element '%s' (ID 0x%x). Text rendering may be broken.", GetNameAsChar(), GetID());
            if (m_pxDFSettings != NULL) {

                m_pxDFSettings->ReadFromChunkStream(xStream);

            } else {

                Asura_DF_Font_Settings xDummySettings;
                xDummySettings.ReadFromChunkStream(xStream);
            }
        }
    }
}





































































































































// match: 0x00F959F0
void Asura_GUIMenu_Element_Text::AllocStringSpace(unsigned int uSizeInUnicodeChars)
{

    if (m_uMaxTextCharsInclNull < uSizeInUnicodeChars) {

        ReleaseStringSpace();

        m_pwszText = new wchar_t[uSizeInUnicodeChars];
        m_uMaxTextCharsInclNull = uSizeInUnicodeChars;

    } else {

        ASURA_ASSERT(m_pwszText, "no buffer");
    }
}


// match: 0x00F95B20
void Asura_GUIMenu_Element_Text::ReleaseStringSpace()
{
    if (m_pwszText != NULL) {

        delete[] m_pwszText;
        m_pwszText = NULL;
        m_uMaxTextCharsInclNull = 0;
    }
}








// match: 0x00F95BC0
void Asura_GUIMenu_Element_Text::ApplyModifierChanges(unsigned int uStateToMatch, Asura_Bounding_Rectangle &xRect, Asura_Bounding_Rectangle &xJustificationRect, float &fScrollRate, float &fOffsetX, float &fOffsetY, float &fFontScale, unsigned int &uColour, ASURA_TRANSLUCENCY_MODE &eTranslucencyMode, unsigned int &uRenderFlags, const wchar_t **ppwszText, int &iFontID)
{
    unsigned int u;
    unsigned int uModifierCount = GetModifierCount();
    for (u = 0; u < uModifierCount; u++) {
        unsigned int uModifierState;
        Asura_GUIMenu_Modifier *pxMod = GetModifier(u);
        if (pxMod != NULL) {
            uModifierState = pxMod->GetStateBeingModified();
            if ((uModifierState & uStateToMatch) && pxMod->IsActivationConditionMet()) {
                switch (pxMod->GetModifyType()) {
                    case ASURA_GUIMENU_MODIFY_POSITION:
                    {
                        Asura_Vector_2 xDeltaPos = pxMod->GetVector2Data();
                        xRect.MinX += xDeltaPos.x;
                        xRect.MinY += xDeltaPos.y;
                        xRect.MaxX += xDeltaPos.x;
                        xRect.MaxY += xDeltaPos.y;
                        xJustificationRect.MinX += xDeltaPos.x;
                        xJustificationRect.MinY += xDeltaPos.y;
                        xJustificationRect.MaxX += xDeltaPos.x;
                        xJustificationRect.MaxY += xDeltaPos.y;
                    }
                    break;
                    case ASURA_GUIMENU_MODIFY_POSITION_RELATIVE:
                    {
                        Asura_Vector_2 xDims(Asura_Maths::ZeroVector2);
                        Asura_GUIMenu_Menu_Page *pxPage = FindOwnerMenu();
                        Asura_Vector_2 xDeltaPos = pxMod->GetVector2Data();
                        if (pxPage != NULL) {
                            xDims = pxPage->GetScaledWorldBounds().GetDimension();
                        }
                        xRect.MinX += xDeltaPos.x * xDims.x;
                        xRect.MinY += xDeltaPos.y * xDims.y;
                        xRect.MaxX += xDeltaPos.x * xDims.x;
                        xRect.MaxY += xDeltaPos.y * xDims.y;
                    }
                    break;
                    case ASURA_GUIMENU_MODIFY_COLOUR: {
                        uColour = pxMod->GetColourData().ToUIntARGB(false);
                        break; }
                    case ASURA_GUIMENU_MODIFY_TRANSLUCENCY_MODE: {
                        eTranslucencyMode = static_cast<ASURA_TRANSLUCENCY_MODE>(pxMod->GetIntData());
                        break; }
                    case ASURA_GUIMENU_MODIFY_WIDTH: {
                        xRect.MaxX = pxMod->GetFloatData() + xRect.MinX;
                        break; }
                    case ASURA_GUIMENU_MODIFY_HEIGHT: {
                        xRect.MaxY = pxMod->GetFloatData() + xRect.MinY;
                        break; }
                    case ASURA_GUIMENU_MODIFY_TEXT_STRING: {
                        *ppwszText = pxMod->GetUnicodeCharStringData();
                        break; }
                    case ASURA_GUIMENU_MODIFY_TEXT_OFFSET_X: {
                        fOffsetX = pxMod->GetFloatData();
                        break; }
                    case ASURA_GUIMENU_MODIFY_TEXT_OFFSET_Y: {
                        fOffsetY = pxMod->GetFloatData();
                        break; }
                    case ASURA_GUIMENU_MODIFY_TEXT_RENDER_FLAGS: {
                        uRenderFlags = pxMod->GetUIntData();
                        break; }
                    case ASURA_GUIMENU_MODIFY_TEXT_ID:
                    {
                        Asura_GUIMenu_TextPageAndID xTextPageAndID = pxMod->GetTextPageAndIDData();
                        *ppwszText = Asura_HashedLocalisedText::GetString(xTextPageAndID.m_uTextPageHash != 0 ? xTextPageAndID.m_uTextPageHash : m_uTextPageHash, xTextPageAndID.m_uTextID);
                    }
                    break;
                    case ASURA_GUIMENU_MODIFY_FONT_SCALE: {
                        fFontScale = pxMod->GetFloatData();
                        break; }
                    case ASURA_GUIMENU_MODIFY_FONT_NAME: {
                        iFontID = Asura_Font_System::GetFontHandle(pxMod->GetCharStringData());
                        break; }
                    case ASURA_GUIMENU_MODIFY_ALPHA_SCALED:
                    {
                        int iAlpha = uColour >> 24;
                        float fAlphaScale = pxMod->GetFloatData();


















































                        ASURA_ASSERT(fAlphaScale >= 0.0f && fAlphaScale <= 1.0f, "alpha scale out of range");
                        float fNewAlpha = static_cast<float>(iAlpha) * fAlphaScale;
                        iAlpha = Asura_Maths::FloatToInt(fNewAlpha);
                        ASURA_ASSERT(iAlpha >= 0 && iAlpha <= 255, "alpha out of range");
                        unsigned int uAlpha = iAlpha << 24;
                        uColour = (uColour & 0x00FFFFFF) | uAlpha;
                    }
                    break;
                    case ASURA_GUIMENU_MODIFY_TEXT_SCROLL_RATE: {
                        fScrollRate = pxMod->GetFloatData();
                        break; }
                    default: {







                        ASURA_ASSERT(false, "unhandled modify type");
                        break; }
                }
            }
        }
    }

    const Asura_GUIMenu_Root *pxElementItr = this;
    while (pxElementItr != NULL) {
        for (u = 0; u < pxElementItr->GetAnimatorCount(); u++) {
            Asura_GUIMenu_Animator *pxAnim = pxElementItr->GetAnimator(u);




            ASURA_ASSERT(pxAnim, "shouldn't fail");
            ApplyAnimatorChanges(pxAnim, uStateToMatch, xRect, fScrollRate, fOffsetX, fOffsetY, fFontScale, uColour, eTranslucencyMode, uRenderFlags, ppwszText, iFontID);
        }
        pxElementItr = pxElementItr->GetParentObject();
    }
}


// match: 0x00F96460
void Asura_GUIMenu_Element_Text::ApplyAnimatorChanges(Asura_GUIMenu_Animator *pxAnim, unsigned int uStateToMatch, Asura_Bounding_Rectangle &xRect, float &fScrollRate, float &fOffsetX, float &fOffsetY, float &fFontScale, unsigned int &uColour, ASURA_TRANSLUCENCY_MODE &eTranslucencyMode, unsigned int &uRenderFlags, const wchar_t **ppwszText, int &iFontID)
{

    ASURA_ASSERT(pxAnim, "null pointer");
    if (pxAnim->ShouldUseAnimator(uStateToMatch)) {

        switch (pxAnim->GetModifyType()) {

            case ASURA_GUIMENU_MODIFY_POSITION:
            {
                Asura_Vector_2 xPos = pxAnim->GetVector2Data();

                xRect.MinX += xPos.x;
                xRect.MinY += xPos.y;

                xRect.MaxX += xPos.x;
                xRect.MaxY += xPos.y;
                break;
            }

            case ASURA_GUIMENU_MODIFY_POSITION_RELATIVE:
            {
                Asura_Vector_2 xDims(Asura_Maths::ZeroVector2);
                Asura_GUIMenu_Menu_Page *pxPage = FindOwnerMenu();

                Asura_Vector_2 xPos = pxAnim->GetVector2Data();

                if (pxPage != NULL) {

                    xDims = pxPage->GetScaledWorldBounds().GetDimension();
                }

                xRect.MinX += xPos.x * xDims.x;
                xRect.MinY += xPos.y * xDims.y;

                xRect.MaxX += xPos.x * xDims.x;
                xRect.MaxY += xPos.y * xDims.y;
                break;
            }


            case ASURA_GUIMENU_MODIFY_COLOUR:
            {
                unsigned int uAnimColour = pxAnim->GetRGBAData().ToUIntARGB(false);



                uColour = (uColour & 0xFF000000) | (uAnimColour & 0x00FFFFFF);
                break;
            }

            case ASURA_GUIMENU_MODIFY_ALPHA_SCALED:
            {
                int iAlpha = uColour >> 24;
                float fAlphaScale = pxAnim->GetFloatData();
                ASURA_ASSERT(fAlphaScale >= 0.0f && fAlphaScale <= 1.0f, "alpha scale out of range");
                float fNewAlpha = static_cast<float>(iAlpha) * fAlphaScale;
                iAlpha = Asura_Maths::FloatToInt(fNewAlpha);
                ASURA_ASSERT(iAlpha >= 0 && iAlpha <= 255, "alpha out of range");
                unsigned int uAlpha = iAlpha << 24;
                uColour = (uColour & 0x00FFFFFF) | uAlpha;
                break;
            }

            case ASURA_GUIMENU_MODIFY_WIDTH_SCALED:
            {
                float fWidth = xRect.MaxX - xRect.MinX;
                fWidth = pxAnim->GetFloatData() * fWidth;
                xRect.MaxX = xRect.MinX + fWidth;
                break;
            }

            case ASURA_GUIMENU_MODIFY_HEIGHT_SCALED:
            {
                float fHeight = xRect.MaxY - xRect.MinY;
                fHeight = pxAnim->GetFloatData() * fHeight;
                xRect.MaxY = xRect.MinY + fHeight;
                break;
            }

            case ASURA_GUIMENU_MODIFY_SIZE_SCALE:
            {
                Asura_Vector_2 xPos = pxAnim->GetVector2Data();
                float fWidth = xRect.MaxX - xRect.MinX;
                fWidth *= xPos.x;
                xRect.MaxX = xRect.MinX + fWidth;
                float fHeight = xRect.MaxY - xRect.MinY;
                fHeight *= xPos.y;
                xRect.MaxY = xRect.MinY + fHeight;
                break;
            }

            case ASURA_GUIMENU_MODIFY_TEXT_OFFSET_X:
            {
                fOffsetX = pxAnim->GetFloatData();
                break;
            }

            case ASURA_GUIMENU_MODIFY_TEXT_OFFSET_Y:
            {
                fOffsetY = pxAnim->GetFloatData();
                break;
            }

            case ASURA_GUIMENU_MODIFY_TEXT_SCROLL_RATE:
            {
                fScrollRate = pxAnim->GetFloatData();
                break;
            }

            case ASURA_GUIMENU_MODIFY_FONT_SCALE:
            {
                fFontScale = pxAnim->GetFloatData() * fFontScale;
                break;
            }

            case ASURA_GUIMENU_MODIFY_TEXT_DF_RENDER_TOLERANCE:
            {
                if (m_pxDFSettings != NULL) {

                    m_pxDFSettings->m_fTolerance = pxAnim->GetFloatData();
                }

                break;
            }

            case ASURA_GUIMENU_MODIFY_TEXT_DF_DROPSHADOW_OFFSET:
            {
                if (m_pxDFSettings != NULL) {

                    Asura_Vector_2 xOffset = pxAnim->GetVector2Data();
                    m_pxDFSettings->m_fDropShadowOffsetX = xOffset.x;
                    m_pxDFSettings->m_fDropShadowOffsetY = xOffset.y;
                }

                break;
            }

            case ASURA_GUIMENU_MODIFY_TEXT_DF_DROPSHADOW_MINMAX:
            {
                if (m_pxDFSettings != NULL) {

                    Asura_Vector_2 xMinMax = pxAnim->GetVector2Data();
                    m_pxDFSettings->m_fDropShadowMin = xMinMax.x;
                    m_pxDFSettings->m_fDropShadowMax = xMinMax.y;
                }

                break;
            }

            case ASURA_GUIMENU_MODIFY_TEXT_DF_DROPSHADOW_COLOUR:
            {
                if (m_pxDFSettings != NULL) {

                    m_pxDFSettings->m_xDropShadowColour = pxAnim->GetRGBAData();
                }

                break;
            }

            case ASURA_GUIMENU_MODIFY_TEXT_DF_OUTERGLOW_MINMAX:
            {
                if (m_pxDFSettings != NULL) {

                    Asura_Vector_2 xMinMax = pxAnim->GetVector2Data();
                    m_pxDFSettings->m_fOuterGlowMin = xMinMax.x;
                    m_pxDFSettings->m_fOuterGlowMax = xMinMax.y;
                }

                break;
            }

            case ASURA_GUIMENU_MODIFY_TEXT_DF_OUTERGLOW_COLOUR:
            {
                if (m_pxDFSettings != NULL) {

                    m_pxDFSettings->m_xOuterGlowColour = pxAnim->GetRGBAData();
                }

                break;
            }

            case ASURA_GUIMENU_MODIFY_TEXT_DF_OUTERGLOW_INNERALPHA:
            {
                if (m_pxDFSettings != NULL) {

                    m_pxDFSettings->m_fInnerAlpha = pxAnim->GetFloatData();
                }

                break;
            }

            case ASURA_GUIMENU_MODIFY_TEXT_DF_OUTLINE_THICKNESS:
            {
                if (m_pxDFSettings != NULL) {

                    m_pxDFSettings->m_fOutlineHalfThickness = pxAnim->GetFloatData();
                }

                break;
            }

            case ASURA_GUIMENU_MODIFY_TEXT_DF_OUTLINE_COLOUR:
            {
                if (m_pxDFSettings != NULL) {

                    m_pxDFSettings->m_xOutlineColour = pxAnim->GetRGBAData();
                }
                break;
            }









            default:
            break;
        }
    } else {

        pxAnim->Start();
    }

}


// match: 0x00F96E10
void Asura_GUIMenu_Element_Text::UpdateScrolling(const float fFontScale, const float fRectWidth, const float fScrollRate, float &fStringWidth, float &fPadWidth)
{
    m_bIsScrolling = false;
    fStringWidth = 0.0f;
    fPadWidth = 0.0f;
    if (fScrollRate != 0.0f || m_fScrollOffset != 0.0f) {
        fStringWidth = Asura_Font_System::GetWidthOfString(GetResolvedText(), fFontScale, 0xFFFFFFFFu);
        float fParentScale = m_xScaledWorldBounds.GetWidth() / m_xUnscaledLocalBounds.GetWidth();
        if (fRectWidth >= fParentScale * m_fOffsetX + fStringWidth || fRectWidth < 1.0f) {
            m_fScrollOffset = 0.0f;
            return;
        }
        if (!m_bIsScrollingInitialised) {
            m_bIsScrollingInitialised = true;
            m_fScrollOffset = -(fParentScale * m_fOffsetX);
            return;
        }
        m_fScrollOffset += Asura_Timers::GetFrameTime() * fScrollRate * fParentScale;
        fPadWidth = Asura_Font_System::GetWidthOfString(g_wszScrollPadText, fFontScale, 0xFFFFFFFFu);
        m_fScrollOffset = Asura_Maths::FloatMod(m_fScrollOffset, fStringWidth + fPadWidth);
        m_bIsScrolling = true;
    }
}

















// match: 0x00F97130
const Asura_Bounding_Rectangle &Asura_GUIMenu_Element_Text::CalculateDisplayArea()
{

    if (ShouldUpdateDisplayArea()) {

        float fFontScale = GetFontScale();

        if (GetTextRenderFlag(32768u) && m_xUnscaledLocalBounds.GetWidth() != 0.0f && m_xUnscaledLocalBounds.GetHeight() != 0.0f) {




            float fParentScale = m_xScaledWorldBounds.GetWidth() / m_xUnscaledLocalBounds.GetWidth();
            fParentScale = Asura_Maths::Min<float>(fParentScale, m_xScaledWorldBounds.GetHeight() / m_xUnscaledLocalBounds.GetHeight());
            fFontScale *= fParentScale;
        }





        if (m_iFontID == -1 && m_uFontNameHash != 0) {
            if (Asura_Font_System::IsFontLoaded(m_uFontNameHash)) {
                m_iFontID = Asura_Font_System::GetFontHandle(m_uFontNameHash);
            }
        }
        int iFontID = m_iFontID;


        if (iFontID != -1) {

            Asura_Font_System::SetFont(iFontID);
        }


        m_xDisplayAreaInPixels.MinX = 0.0f;
        m_xDisplayAreaInPixels.MinY = 0.0f;

        m_xDisplayAreaInPixels.MaxX = Asura_Font_System::GetWidthOfText(GetResolvedText(), &GetScaledWorldBounds(), fFontScale, GetTextRenderFlags() | 256);
        m_xDisplayAreaInPixels.MaxY = Asura_Font_System::GetHeightOfText(GetResolvedText(), &GetScaledWorldBounds(), GetTextLineSpacing(), fFontScale, GetTextRenderFlags() | 256);


        Asura_Vector_2 xOffset;
        xOffset.Zero();

        CalculateTextAlignment(xOffset);

        xOffset.x = (GetScaledWorldBounds().GetWidth() - m_xDisplayAreaInPixels.GetWidth()) * xOffset.x;
        xOffset.y = (GetScaledWorldBounds().GetHeight() - m_xDisplayAreaInPixels.GetHeight()) * xOffset.y;


        m_xDisplayAreaInPixels.Displace(xOffset + GetScaledWorldPos());

        m_bShouldUpdateDisplayArea = false;
    }

    return m_xDisplayAreaInPixels;
}


// match: 0x00F97580
const Asura_Vector_2 &Asura_GUIMenu_Element_Text::CalculateTextAlignment(Asura_Vector_2 &xAlignment) const
{
    if (GetTextRenderFlag(4u)) {

        xAlignment.x = 0.5f;

    } else if (GetTextRenderFlag(8u)) {

        xAlignment.x = 1.0f;
    }

    if (GetTextRenderFlag(64u)) {

        xAlignment.y = 0.5f;

    } else if (GetTextRenderFlag(32u)) {

        xAlignment.y = 1.0f;
    }

    return xAlignment;
}


























// match: 0x00F97680
void Asura_GUIMenu_Element_Text::TextPopulationCallback(const wchar_t *wszOutput)
{
    Asura_GUIMenu_Root *pxPopulationObject = Asura_GUIMenu_Root::GetPopulationObject();

    if (pxPopulationObject->GetType() == 1002) {

        Asura_GUIMenu_Element_Text *pxText = static_cast<Asura_GUIMenu_Element_Text *>(pxPopulationObject);
        if (wszOutput != NULL) {

            pxText->SetText(wszOutput);

        } else {

            pxText->ReleaseStringSpace();
        }
    }
}

// match: 0x00F97710
bool Asura_GUIMenu_Element_Text::OnInit(const Asura_Message_GUIMenu_Notify *)
{
    m_bIsScrollingInitialised = false;
    m_fScrollOffset = 0.0f;
    return false;
}
