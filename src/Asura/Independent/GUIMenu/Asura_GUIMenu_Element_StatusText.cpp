
































































#include "GUIMenu/Asura_GUIMenu_Element_StatusText.h"
#include "GUIMenu/Asura_GUIMenu_Includes.h"
#include "GUIMenu/Asura_GUIMenu_Animator.h"
#include "GUIMenu/Asura_GUIMenu_Modifier.h"
#include "GUIMenu/Asura_GUIMenu_Menu_Page.h"
#include "Rendering/Asura_Font_System.h"
#include "Rendering/Asura_Font_Special_Effects.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_HashedLocalisedText.h"
#include "Core/Asura_Timers.h"

// data: 0x01A2E708
static Asura_GUIMenu_Root::ConvertOldStyleFlagsMappings g_axConvertStatusTextStyleFlags[] = {
    { 0x00010000, Asura_GUIMenu_Root::ASURA_GUIMENU_ELEMENT_STATUSTEXT_STYLE_FLAG_FONT_SCALE },
    { 0x00020000, Asura_GUIMenu_Root::ASURA_GUIMENU_ELEMENT_STATUSTEXT_STYLE_FLAG_FONT_NAME },
    { 0x00040000, Asura_GUIMenu_Root::ASURA_GUIMENU_ELEMENT_STATUSTEXT_STYLE_FLAG_OFFSET_X },
    { 0x00080000, Asura_GUIMenu_Root::ASURA_GUIMENU_ELEMENT_STATUSTEXT_STYLE_FLAG_OFFSET_Y },
    { 0x00100000, Asura_GUIMenu_Root::ASURA_GUIMENU_ELEMENT_STATUSTEXT_STYLE_FLAG_RENDER_FLAGS },
    { 0x00000000, Asura_GUIMenu_Root::ASURA_GUIMENU_STYLE_MAX_FLAGS }
};

// match: 0x00F8DD50
// Asura_GUIMenu_Element_StatusText::Asura_GUIMenu_Element_StatusText
Asura_GUIMenu_Element_StatusText::Asura_GUIMenu_Element_StatusText()
    : m_iCurrentConsoleVarValue(0)
    , m_iFontID(-1)
    , m_uFontNameHash(0u)
    , m_fOffsetX(0.0f)
    , m_fOffsetY(0.0f)
    , m_fFontScale(1.0f)
    , m_uTextRenderFlags(0u)
    , m_uTextInfoEntryCount(0u)
    , m_uMaxTextInfoEntryCount(0u)
    , m_pxTextInfoEntries(NULL)
    , m_uActiveTextPage(0u)
    , m_uActiveTextHash(0u)
    , m_xActiveTextColour(0u, 0u)
    , m_pxSpecialEffectsSettings(NULL)
{
    m_usType = 1005;
    m_pxDFSettings = NULL;
}


// match: 0x00F8DFC0
// Asura_GUIMenu_Element_StatusText::~Asura_GUIMenu_Element_StatusText
Asura_GUIMenu_Element_StatusText::~Asura_GUIMenu_Element_StatusText()
{
    if (m_pxTextInfoEntries != NULL) {
        delete[] m_pxTextInfoEntries;
        m_pxTextInfoEntries = NULL;

        m_uTextInfoEntryCount = 0u;
        m_uMaxTextInfoEntryCount = 0u;
    }

    if (m_pxSpecialEffectsSettings != NULL) {
        delete m_pxSpecialEffectsSettings;
    }
    if (m_pxDFSettings != NULL) {
        delete m_pxDFSettings;
    }
}











// match: 0x00F8E140
void Asura_GUIMenu_Element_StatusText::SetEnableSpecialEffects(bool bEnable)
{
    if (bEnable == true && m_pxSpecialEffectsSettings == NULL) {

        m_pxSpecialEffectsSettings = new Asura_Font_Special_Effects;
        return;
    }
    if (!bEnable && m_pxSpecialEffectsSettings != NULL) {
        delete m_pxSpecialEffectsSettings;
        m_pxSpecialEffectsSettings = NULL;
    }
}
// match: 0x00F8E2A0
void Asura_GUIMenu_Element_StatusText::Render(unsigned int uState) { Asura_GUIMenu_Element_Base::Render(uState); }




// match: 0x00F8E300
// stop: byte-identical, referent-identical; relocation CRC differs (internal scope/temp symbol numbering)
void Asura_GUIMenu_Element_StatusText::Render(unsigned int uState, const Asura_Bounding_Rectangle &xBounds)
{
    Asura_Bounding_Rectangle xRect = xBounds;
    const wchar_t *pwszText = NULL;
    float fFontScale = GetFontScale();
    if (GetTextRenderFlag(32768u)) {
        if (m_xUnscaledLocalBounds.GetWidth() != 0.0f && m_xUnscaledLocalBounds.GetHeight() != 0.0f) {
            float fParentScale = m_xScaledWorldBounds.GetWidth() / m_xUnscaledLocalBounds.GetWidth();
            fParentScale = Asura_Maths::Min<float>(fParentScale, m_xScaledWorldBounds.GetHeight() / m_xUnscaledLocalBounds.GetHeight());
            fFontScale = fFontScale * fParentScale;
        }
    }
    float fOffsetX = GetOffsetX();
    float fOffsetY = GetOffsetY();
    unsigned int uRenderFlags = GetTextRenderFlags();
    int iFontID;
    if (m_iFontID == -1 && m_uFontNameHash != 0u) {
        m_iFontID = Asura_Font_System::GetFontHandle(m_uFontNameHash);
    }


















    ASURA_ASSERT(m_iFontID != -1, "Asura_GUIMenu_Element_StatusText::Render - Font ID == -1");
    xRect.MinX = (float)Asura_Maths::FloatToInt_Chop(xRect.MinX);
    xRect.MinY = (float)Asura_Maths::FloatToInt_Chop(xRect.MinY);
    unsigned int uCol = m_xActiveTextColour.ToUIntARGB(false);
    ASURA_TRANSLUCENCY_MODE eTransMode = GetTranslucencyMode();
    bool bUsedDFfont = UsesDFFont();
    if (bUsedDFfont == true && m_pxDFSettings != NULL) {
        Asura_Font_System::SetDFSettings(*m_pxDFSettings);
    }
    if (m_uActiveTextPage != 0u && m_uActiveTextHash != 0u) {
        pwszText = Asura_HashedLocalisedText::GetString(m_uActiveTextPage, m_uActiveTextHash);
    }
    iFontID = m_iFontID;
    ApplyModifierChanges(uState, xRect, fOffsetX, fOffsetY, fFontScale, uCol, eTransMode, uRenderFlags, &pwszText, iFontID);

    ASURA_TRANSLUCENCY_MODE eOldMode = Asura_Font_System::SetTranslucencyMode(eTransMode);

    Asura_Font_System::SetFont(iFontID);

    if (pwszText != NULL && fFontScale != 0.0f) {
        if (fOffsetX != 0.0f) {
            uRenderFlags = uRenderFlags | 256;
        } else {
            uRenderFlags = uRenderFlags | 384;
        }

        if (m_pxSpecialEffectsSettings != NULL) {
            if (m_pxSpecialEffectsSettings->GetLastFrameNum() + 1 < Asura_Timers::GetFrameNumber()) {
                m_pxSpecialEffectsSettings->Start();
            }
            m_pxSpecialEffectsSettings->Update();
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
                Asura_Font_System::PrintSpecialEffectsString(pwszText, &xShadowRect, fOffsetX, fOffsetY, 1.0f, fFontScale, uCol, uRenderFlags, m_pxSpecialEffectsSettings);
            } else {
                Asura_Font_System::PrintLongString(pwszText, &xShadowRect, fOffsetX, fOffsetY, 1.0f, fFontScale, uCol, uRenderFlags, NULL, NULL);
            }

            Asura_Font_System::SetDFSettings(*m_pxDFSettings);
        }

        if (m_pxSpecialEffectsSettings != NULL) {
            Asura_Font_System::PrintSpecialEffectsString(pwszText, &xRect, fOffsetX, fOffsetY, 1.0f, fFontScale, uCol, uRenderFlags, m_pxSpecialEffectsSettings);
        } else {
            if (bUsedDFfont == true && m_pxDFSettings != NULL && m_pxDFSettings->m_bDrawEffectsMultipass == true && m_pxDFSettings->m_bOuterGlow == true) {
                Asura_DF_Font_Settings xSpecialSettings;
                xSpecialSettings.Copy(*m_pxDFSettings);

                xSpecialSettings.m_fTolerance = 1.0f;
                xSpecialSettings.m_bOutline = false;
                Asura_Font_System::SetDFSettings(xSpecialSettings);
                Asura_Font_System::PrintLongString(pwszText, &xRect, fOffsetX, fOffsetY, 1.0f, fFontScale, uCol, uRenderFlags, NULL, NULL);

                xSpecialSettings.m_fTolerance = m_pxDFSettings->m_fTolerance;
                xSpecialSettings.m_bOutline = m_pxDFSettings->m_bOutline;
                xSpecialSettings.m_bOuterGlow = false;
                Asura_Font_System::SetDFSettings(xSpecialSettings);
                Asura_Font_System::PrintLongString(pwszText, &xRect, fOffsetX, fOffsetY, 1.0f, fFontScale, uCol, uRenderFlags, NULL, NULL);
            } else {
                Asura_Font_System::PrintLongString(pwszText, &xRect, fOffsetX, fOffsetY, 1.0f, fFontScale, uCol, uRenderFlags, NULL, NULL);
            }
        }
    }

    Asura_Font_System::SetTranslucencyMode(eOldMode);
}

// match: 0x00F8F410
// Asura_GUIMenu_Element_StatusText::Update
void Asura_GUIMenu_Element_StatusText::Update(float fElapsedTime)
{
    Asura_GUIMenu_Element_Base::Update(fElapsedTime);
    const unsigned int uCount = GetTextEntryCount();

    m_xConsoleVar.Update();
    GetConsoleVar();

    m_uActiveTextPage = m_uActiveTextHash = 0u;
    for (unsigned int u = 0u; u < uCount; ++u) {
        Asura_GUIMenu_StatusText_Info *pxEntry = GetTextEntry(u);
        if (IsStatusConditionMet(pxEntry->m_xDisplayParams.m_eConditionCompare, pxEntry->m_xDisplayParams.m_iDisplayConditionThreshold, m_iCurrentConsoleVarValue)) {
            m_uActiveTextPage = pxEntry->m_uTextPage;
            m_uActiveTextHash = pxEntry->m_uTextID;
            m_xActiveTextColour = pxEntry->m_xColour;
            break;
        }
    }
}

// match: 0x00F8F5C0
// Asura_GUIMenu_Element_StatusText::Copy
void Asura_GUIMenu_Element_StatusText::Copy(const Asura_GUIMenu_Root *pxSource)
{
    Asura_GUIMenu_Element_Base::Copy(pxSource);
    const Asura_GUIMenu_Element_StatusText *pxSourceText = static_cast<const Asura_GUIMenu_Element_StatusText *>(pxSource);

    m_uFontNameHash = pxSourceText->GetFontNameHash();
    SetFontScale(pxSourceText->GetFontScale());
    SetTextRenderFlags(pxSourceText->GetTextRenderFlags());
    m_xConsoleVar.Copy(&pxSourceText->m_xConsoleVar);
    const unsigned int uTextEntryCount = pxSourceText->GetTextEntryCount();

    if (m_pxTextInfoEntries == NULL) {
        AllocateStatusTextArraySpace(uTextEntryCount);
    }

    for (unsigned int u = 0u; u < uTextEntryCount; ++u) {
        const Asura_GUIMenu_StatusText_Info *pxTextEntry = pxSourceText->GetTextEntry(u);
        if (pxTextEntry != NULL) {
            Asura_RGBA xCol(pxTextEntry->m_xColour);
            AddTextInfo(pxTextEntry->m_uTextPage, pxTextEntry->m_uTextID, pxTextEntry->m_xDisplayParams.m_eConditionCompare, pxTextEntry->m_xDisplayParams.m_iDisplayConditionThreshold, xCol);
        }
    }

    SetEnableSpecialEffects(pxSourceText->AreSpecialEffectsEnabled());

    if (pxSourceText->GetSpecialEffectsSettings()) {
        m_pxSpecialEffectsSettings->Copy(pxSourceText->GetSpecialEffectsSettings());
    }

    if (pxSourceText->GetDFSettings()) {
        CreateDFSettings();
        m_pxDFSettings->Copy(*pxSourceText->GetDFSettings());
    }
}

// match: 0x00F8F970
// Asura_GUIMenu_Element_StatusText::CopySpecial
void Asura_GUIMenu_Element_StatusText::CopySpecial(const Asura_GUIMenu_Root *pxSource, Asura_GUIMenu_Root::Copy_Special eCopyType)
{
    Asura_GUIMenu_Root::CopySpecial(pxSource, eCopyType);
    const Asura_GUIMenu_Element_StatusText *pxSourceText;
    if (pxSource->GetType() == 1001) {
        pxSourceText = static_cast<const Asura_GUIMenu_Element_StatusText *>(pxSource);
        if (eCopyType == Asura_GUIMenu_Root::COPY_MAIN) {
            m_uFontNameHash = pxSourceText->GetFontNameHash();
            SetFontScale(pxSourceText->GetFontScale());
            SetTextRenderFlags(pxSourceText->GetTextRenderFlags());
            m_xConsoleVar.Copy(&pxSourceText->m_xConsoleVar);
            const unsigned int uTextEntryCount = pxSourceText->GetTextEntryCount();

            if (m_pxTextInfoEntries == NULL) {
                AllocateStatusTextArraySpace(uTextEntryCount);
            }

            for (unsigned int u = 0u; u < uTextEntryCount; ++u) {
                const Asura_GUIMenu_StatusText_Info *pxTextEntry = pxSourceText->GetTextEntry(u);
                if (pxTextEntry != NULL) {
                    Asura_RGBA xCol(pxTextEntry->m_xColour);
                    AddTextInfo(pxTextEntry->m_uTextPage, pxTextEntry->m_uTextID, pxTextEntry->m_xDisplayParams.m_eConditionCompare, pxTextEntry->m_xDisplayParams.m_iDisplayConditionThreshold, xCol);
                }
            }

            SetEnableSpecialEffects(pxSourceText->AreSpecialEffectsEnabled());

            if (pxSourceText->GetSpecialEffectsSettings()) {
                m_pxSpecialEffectsSettings->Copy(pxSourceText->GetSpecialEffectsSettings());
            }
        }
    }
} // pdbx: the closing brace's line entry is line 514
// pdbx: overlap: the first line entry of Asura_GUIMenu_Element_StatusText::CreateDFSettings is line 519, but line 516 is the first free one










































































































































// match: 0x00F8FBA0
void Asura_GUIMenu_Element_StatusText::CreateDFSettings()
{
    if (m_pxDFSettings == NULL) {
        if (UsesDFFont() == true) {


            m_pxDFSettings = new Asura_DF_Font_Settings;

        }
    }
} // pdbx: the closing brace's line entry is line 527
// pdbx: overlap: the first line entry of Asura_GUIMenu_Element_StatusText::UsesDFFont is line 530, but line 528 is the first free one
// match: 0x00F8FC80
// Asura_GUIMenu_Element_StatusText::UsesDFFont
bool Asura_GUIMenu_Element_StatusText::UsesDFFont() const
{
    int iFontID;
    const Asura_Font *pxFont;
    iFontID = m_iFontID;
    if (iFontID == -1 && m_uFontNameHash != 0u) {
        iFontID = GetFontID();
    }
    if (iFontID != -1) {
        pxFont = Asura_Font_System::GetFont(iFontID);
        if (pxFont != NULL) {
            return pxFont->IsDistanceFieldFont();
        }
    }

    return false;
}

// match: 0x00F8FDB0
// Asura_GUIMenu_Element_StatusText::IsStatusConditionMet
bool Asura_GUIMenu_Element_StatusText::IsStatusConditionMet(Asura_GUIMenu_Display_Condition eCondition, int iHeldValue, int iValidate)
{
    bool bCondition = true;
    switch (eCondition) {
    case ASURA_GUIMENU_CONDITION_EQUAL:
        bCondition = (iValidate == iHeldValue);
        break;
    case ASURA_GUIMENU_CONDITION_NOT_EQUAL:
        bCondition = (iValidate != iHeldValue);
        break;
    case ASURA_GUIMENU_CONDITION_GREATER:
        bCondition = (iValidate > iHeldValue);
        break;
    case ASURA_GUIMENU_CONDITION_GREATER_EQUAL:
        bCondition = (iValidate >= iHeldValue);
        break;
    case ASURA_GUIMENU_CONDITION_LESS:
        bCondition = (iValidate < iHeldValue);
        break;
    case ASURA_GUIMENU_CONDITION_LESS_EQUAL:
        bCondition = (iValidate <= iHeldValue);
        break;
    default:
        bCondition = true;
        break;
    }
    return bCondition;
}

// match: 0x00F8FED0
// Asura_GUIMenu_Element_StatusText::SetFontByName
void Asura_GUIMenu_Element_StatusText::SetFontByName(const char *szFontName)
{



    m_iFontID = -1;

    m_uFontNameHash = Asura_GetHashID(szFontName);
}









// match: 0x00F8FF50
// Asura_GUIMenu_Element_StatusText::GetFontNameHash
unsigned int Asura_GUIMenu_Element_StatusText::GetFontNameHash() const
{
    return m_uFontNameHash;
}

// match: 0x00F8FF90
// Asura_GUIMenu_Element_StatusText::GetFontScale
float Asura_GUIMenu_Element_StatusText::GetFontScale() const
{
    return m_fFontScale;
}

// match: 0x00F8FFD0
// Asura_GUIMenu_Element_StatusText::GetFontScalePointer
float *Asura_GUIMenu_Element_StatusText::GetFontScalePointer()
{
    return &m_fFontScale;
}

// match: 0x00F90010
// Asura_GUIMenu_Element_StatusText::GetFontID
int Asura_GUIMenu_Element_StatusText::GetFontID() const
{
    return m_iFontID;
}
// match: 0x00F90050
// Asura_GUIMenu_Element_StatusText::GetOffsetX
float Asura_GUIMenu_Element_StatusText::GetOffsetX()
{
    return m_fOffsetX;
}

// match: 0x00F90090
// Asura_GUIMenu_Element_StatusText::GetOffsetY
float Asura_GUIMenu_Element_StatusText::GetOffsetY()
{
    return m_fOffsetY;
}















































































































// match: 0x00F900D0
// Asura_GUIMenu_Element_StatusText::GetTextRenderFlag
bool Asura_GUIMenu_Element_StatusText::GetTextRenderFlag(unsigned int uFlag) const
{
    return (m_uTextRenderFlags & uFlag) != 0;
}

// match: 0x00F90120
// Asura_GUIMenu_Element_StatusText::GetTextRenderFlags
unsigned int Asura_GUIMenu_Element_StatusText::GetTextRenderFlags() const
{
    return m_uTextRenderFlags;
}


// match: 0x00F90160
// Asura_GUIMenu_Element_StatusText::SetTextRenderFlag
void Asura_GUIMenu_Element_StatusText::SetTextRenderFlag(unsigned int uNewFlag, bool bFlagSet)
{
    if (bFlagSet) {
        m_uTextRenderFlags |= uNewFlag;
    } else {
        m_uTextRenderFlags &= (0xFFFFFFFF - uNewFlag);
    }
}
















// match: 0x00F901E0
void Asura_GUIMenu_Element_StatusText::SwapTextEntries(unsigned int uIndex1, unsigned int uIndex2)
{
    Asura_GUIMenu_StatusText_Info xEntry;

    ASURA_ASSERT(uIndex1 < GetTextEntryCount(), "Asura_GUIMenu_Element_StatusText::SwapTextEntries - Index 1 given is greater than amount contained.");
    ASURA_ASSERT(uIndex2 < GetTextEntryCount(), "Asura_GUIMenu_Element_StatusText::SwapTextEntries - Index 2 given is greater than amount contained.");
    if (uIndex1 < GetTextEntryCount() && uIndex2 < GetTextEntryCount()) {
        xEntry = m_pxTextInfoEntries[uIndex1];
        m_pxTextInfoEntries[uIndex1] = m_pxTextInfoEntries[uIndex2];
        m_pxTextInfoEntries[uIndex2] = xEntry;
    }
}
// match: 0x00F904C0
// Asura_GUIMenu_Element_StatusText::AddTextInfo
void Asura_GUIMenu_Element_StatusText::AddTextInfo(unsigned int uTextPage, unsigned int uTextID, Asura_GUIMenu_Display_Condition eCondition, int iDisplayThreshold, Asura_RGBA &xColour)
{
    if (m_uTextInfoEntryCount == m_uMaxTextInfoEntryCount) {
        ExpandStatusTextArraySpace();
    }

    m_pxTextInfoEntries[m_uTextInfoEntryCount].m_uTextPage = uTextPage;
    m_pxTextInfoEntries[m_uTextInfoEntryCount].m_uTextID = uTextID;
    m_pxTextInfoEntries[m_uTextInfoEntryCount].m_xDisplayParams.m_eConditionCompare = eCondition;
    m_pxTextInfoEntries[m_uTextInfoEntryCount].m_xDisplayParams.m_iDisplayConditionThreshold = iDisplayThreshold;
    m_pxTextInfoEntries[m_uTextInfoEntryCount].m_xColour = xColour;
    ++m_uTextInfoEntryCount;
}










// match: 0x00F90600
void Asura_GUIMenu_Element_StatusText::RemoveTextInfo(unsigned int uIndex)
{
    const unsigned int uCount = GetTextEntryCount();

    ASURA_ASSERT(uIndex < uCount, "Asura_GUIMenu_Element_StatusText::RemoveTextInfo - Index given is greater than amount contained.");
    if (uIndex < uCount) {
        for (unsigned int u = uIndex; u < uCount - 1; ++u) {
            m_pxTextInfoEntries[u] = m_pxTextInfoEntries[u + 1];
        }
        Asura_Mem::Set(&m_pxTextInfoEntries[uCount - 1], 0, sizeof(Asura_GUIMenu_StatusText_Info));
        --m_uTextInfoEntryCount;
    }
}







// match: 0x00F90760
Asura_GUIMenu_StatusText_Info *Asura_GUIMenu_Element_StatusText::GetTextEntry(unsigned int uIndex) const
{
    Asura_GUIMenu_StatusText_Info *pxEntry = NULL;

    ASURA_ASSERT(uIndex < GetTextEntryCount(), "Asura_GUIMenu_Element_StatusText::GetTextEntry - Index given is greater than amount contained.");

    if (uIndex < GetTextEntryCount()) {
        pxEntry = &m_pxTextInfoEntries[uIndex];
    }

    return pxEntry;
}















// match: 0x00F90840
void Asura_GUIMenu_Element_StatusText::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_GUIMenu_Root *pxParentObject, unsigned int uChunkVersion)
{
    Asura_GUIMenu_Element_Base::ReadFromChunkStream(xStream, pxParentObject, (unsigned int)-1);
    char acName[1024];
    if (uChunkVersion >= 2u) {
        xStream >> m_uFontNameHash;
    } else {
        xStream.ReadString(acName, 1024u);
        m_uFontNameHash = Asura_GetHashID(acName);
    }

    xStream >> m_fFontScale;
    xStream >> m_uTextRenderFlags;
    m_xConsoleVar.ReadFromChunkStream(xStream);

    unsigned int uStatusTextCount;
    xStream >> uStatusTextCount;
    AllocateStatusTextArraySpace(uStatusTextCount);

    for (unsigned int u = 0u; u < uStatusTextCount; ++u) {
        unsigned int uDispCompare;
        int iThreshold;
        Asura_RGBA xColour;
        unsigned int uTextPage;
        unsigned int uTextID;

        xStream >> uDispCompare;
        xStream >> iThreshold;
        if (uChunkVersion >= 1u) {
            xStream >> uTextPage;
        } else {
            uTextPage = 0x33155F;
        }
        xStream >> uTextID;
        xStream >> xColour.m_fR;
        xStream >> xColour.m_fG;
        xStream >> xColour.m_fB;
        xStream >> xColour.m_fA;

        AddTextInfo(uTextPage, uTextID, static_cast<Asura_GUIMenu_Display_Condition>(uDispCompare), iThreshold, xColour);
    }

    ReadAllChildObjects(xStream, this);

    if (uChunkVersion >= 3u) {
        bool bSpecialEffects;
        xStream >> bSpecialEffects;
        SetEnableSpecialEffects(bSpecialEffects);

        if (bSpecialEffects && m_pxSpecialEffectsSettings != NULL) {
            m_pxSpecialEffectsSettings->ReadFromChunkStream(xStream);
        }
    }

    if (uChunkVersion >= 4u) {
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
} // pdbx: the closing brace's line entry is line 1001




















































































































// match: 0x00F90E00
void Asura_GUIMenu_Element_StatusText::AllocateStatusTextArraySpace(unsigned int uMaxStatusTextCount)
{


    ASURA_ASSERT(m_pxTextInfoEntries == NULL, "Asura_GUIMenu_Element_StatusText::AllocateStatusTextArraySpace - container array is already allocated.  Ignoring new request.");

    if (uMaxStatusTextCount > 0u && m_pxTextInfoEntries == NULL) {

        m_uMaxTextInfoEntryCount = uMaxStatusTextCount;

        m_pxTextInfoEntries = new Asura_GUIMenu_StatusText_Info[m_uMaxTextInfoEntryCount];

        m_uTextInfoEntryCount = 0u;

        for (unsigned int u = 0u; u < m_uMaxTextInfoEntryCount; ++u) {
            Asura_Mem::Set(&m_pxTextInfoEntries[u], 0, sizeof(Asura_GUIMenu_StatusText_Info));
        }
    }
} // pdbx: the closing brace's line entry is line 1122


// match: 0x00F90FF0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Asura_GUIMenu_Element_StatusText::ExpandStatusTextArraySpace()
{
    if (m_uTextInfoEntryCount == m_uMaxTextInfoEntryCount) {
        unsigned int u;
        unsigned int uNewSize = m_uMaxTextInfoEntryCount + 5;



        Asura_GUIMenu_StatusText_Info *pxNewStatusTextInfo = new Asura_GUIMenu_StatusText_Info[uNewSize];
        ASURA_ASSERT(pxNewStatusTextInfo != NULL, "Out of memory!");

        if (pxNewStatusTextInfo != NULL) {
            for (u = 0u; u < uNewSize; ++u) {
                Asura_Mem::Set(&pxNewStatusTextInfo[u], 0, sizeof(Asura_GUIMenu_StatusText_Info));
            }

            if (m_pxTextInfoEntries != NULL) {
                Asura_Mem::Copy(pxNewStatusTextInfo, m_pxTextInfoEntries, m_uMaxTextInfoEntryCount * sizeof(Asura_GUIMenu_StatusText_Info));
                delete[] m_pxTextInfoEntries;
            }

            m_uMaxTextInfoEntryCount = uNewSize;
            m_pxTextInfoEntries = pxNewStatusTextInfo;
        }
    }
} // pdbx: the closing brace's line entry is line 1158

// match: 0x00F91230
// Asura_GUIMenu_Element_StatusText::GetConsoleVar
void Asura_GUIMenu_Element_StatusText::GetConsoleVar()
{
    m_xConsoleVar.GetIntValue(m_iCurrentConsoleVarValue);
}

// match: 0x00F912A0
// Asura_GUIMenu_Element_StatusText::SetConsoleVar
void Asura_GUIMenu_Element_StatusText::SetConsoleVar() const
{
    m_xConsoleVar.SetIntValue(m_iCurrentConsoleVarValue);
}









// match: 0x00F91310
// stop: byte-identical, referent-identical; relocation CRC differs (internal scope/temp symbol numbering)
void Asura_GUIMenu_Element_StatusText::ApplyModifierChanges(unsigned int uStateToMatch, Asura_Bounding_Rectangle &xRect, float &fOffsetX, float &fOffsetY, float &fFontScale, unsigned int &uColour, ASURA_TRANSLUCENCY_MODE &eTranslucencyMode, unsigned int &uRenderFlags, const wchar_t **ppwszText, int &iFontID)
{
    unsigned int u;
    unsigned int uModifierCount = GetModifierCount();
    unsigned int uModifierState;
    Asura_GUIMenu_Modifier *pxMod;
    for (u = 0u; u < uModifierCount; ++u) {
        pxMod = GetModifier(u);
        if (pxMod != NULL) {
            uModifierState = pxMod->GetStateBeingModified();
            if ((uModifierState & uStateToMatch) != 0) {
                if (pxMod->IsActivationConditionMet()) {
                    switch (pxMod->GetModifyType()) {
                    case ASURA_GUIMENU_MODIFY_POSITION: {
                        Asura_Vector_2 xDeltaPos = pxMod->GetVector2Data();
                        xRect.MinX += xDeltaPos.x;
                        xRect.MinY += xDeltaPos.y;
                        xRect.MaxX += xDeltaPos.x;
                        xRect.MaxY += xDeltaPos.y;
                        break;
                    }
                    case ASURA_GUIMENU_MODIFY_POSITION_RELATIVE: {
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
                        break;
                    }
                    case ASURA_GUIMENU_MODIFY_COLOUR:
                        uColour = pxMod->GetColourData().ToUIntARGB(false);
                        break;
                    case ASURA_GUIMENU_MODIFY_TRANSLUCENCY_MODE:
                        eTranslucencyMode = static_cast<ASURA_TRANSLUCENCY_MODE>(pxMod->GetIntData());
                        break;
                    case ASURA_GUIMENU_MODIFY_WIDTH:
                        xRect.MaxX = xRect.MinX + pxMod->GetFloatData();
                        break;
                    case ASURA_GUIMENU_MODIFY_HEIGHT:
                        xRect.MaxY = xRect.MinY + pxMod->GetFloatData();
                        break;
                    case ASURA_GUIMENU_MODIFY_TEXT_STRING:
                        *ppwszText = pxMod->GetUnicodeCharStringData();
                        break;
                    case ASURA_GUIMENU_MODIFY_TEXT_OFFSET_X:
                        fOffsetX = pxMod->GetFloatData();
                        break;
                    case ASURA_GUIMENU_MODIFY_TEXT_OFFSET_Y:
                        fOffsetY = pxMod->GetFloatData();
                        break;
                    case ASURA_GUIMENU_MODIFY_TEXT_RENDER_FLAGS:
                        uRenderFlags = pxMod->GetUIntData();
                        break;
                    case ASURA_GUIMENU_MODIFY_TEXT_ID: {
                        Asura_GUIMenu_TextPageAndID xTextPageAndID = pxMod->GetTextPageAndIDData();
                        *ppwszText = Asura_HashedLocalisedText::GetString(xTextPageAndID.m_uTextPageHash != 0u ? xTextPageAndID.m_uTextPageHash : m_uActiveTextPage, xTextPageAndID.m_uTextID);
                        break;
                    }
                    case ASURA_GUIMENU_MODIFY_FONT_SCALE:
                        fFontScale = pxMod->GetFloatData();
                        break;
                    case ASURA_GUIMENU_MODIFY_FONT_NAME:
                        iFontID = Asura_Font_System::GetFontHandle(pxMod->GetCharStringData());
                        break;
                    case ASURA_GUIMENU_MODIFY_ALPHA_SCALED: {
                        int iAlpha = uColour >> 24;
                        float fAlphaScale = pxMod->GetFloatData();


















































                        ASURA_ASSERT(fAlphaScale >= 0.0f && fAlphaScale <= 1.0f, "alpha scale out of range");
                        float fNewAlpha = (float)iAlpha * fAlphaScale;
                        iAlpha = Asura_Maths::FloatToInt(fNewAlpha);
                        ASURA_ASSERT(iAlpha >= 0 && iAlpha <= 255, "alpha out of range");
                        unsigned int uAlpha = iAlpha << 24;
                        uColour = (uColour & 0xFFFFFF) | uAlpha;
                        break;
                    }
                    default:




                        ASURA_ASSERT(false, "unhandled modify type");
                        break;
                    }
                }
            }
        }
    }

    const Asura_GUIMenu_Root *pxElementItr = this;
    while (pxElementItr != NULL) {
        for (u = 0u; u < pxElementItr->GetAnimatorCount(); ++u) {
            Asura_GUIMenu_Animator *pxAnim = pxElementItr->GetAnimator(u);



            ASURA_ASSERT(pxAnim, "shouldn't fail");
            ApplyAnimatorChanges(pxAnim, uStateToMatch, xRect, fOffsetX, fOffsetY, fFontScale, uColour, eTranslucencyMode, uRenderFlags, ppwszText, iFontID);
        }
        pxElementItr = pxElementItr->GetParentObject();
    }
}

// match: 0x00F91B30
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Asura_GUIMenu_Element_StatusText::ApplyAnimatorChanges(Asura_GUIMenu_Animator *pxAnim, unsigned int uStateToMatch, Asura_Bounding_Rectangle &xRect, float &fOffsetX, float &fOffsetY, float &fFontScale, unsigned int &uColour, ASURA_TRANSLUCENCY_MODE &eTranslucencyMode, unsigned int &uRenderFlags, const wchar_t **ppwszText, int &iFontID)
{

    ASURA_ASSERT(pxAnim, "null pointer");
    if (pxAnim->ShouldUseAnimator(uStateToMatch)) {
        switch (pxAnim->GetModifyType()) {
        case ASURA_GUIMENU_MODIFY_POSITION: {
            Asura_Vector_2 xPos = pxAnim->GetVector2Data();
            xRect.MinX += xPos.x;
            xRect.MinY += xPos.y;
            xRect.MaxX += xPos.x;
            xRect.MaxY += xPos.y;
            break;
        }
        case ASURA_GUIMENU_MODIFY_POSITION_RELATIVE: {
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
        case ASURA_GUIMENU_MODIFY_COLOUR: {
            unsigned int uAnimColour = pxAnim->GetRGBAData().ToUIntARGB(false);
            uColour = (uColour & 0xFF000000) | (uAnimColour & 0xFFFFFF);
            break;
        }
        case ASURA_GUIMENU_MODIFY_ALPHA_SCALED: {
            int iAlpha = uColour >> 24;
            float fAlphaScale = pxAnim->GetFloatData();



















            ASURA_ASSERT(fAlphaScale >= 0.0f && fAlphaScale <= 1.0f, "alpha scale out of range");
            float fNewAlpha = (float)iAlpha * fAlphaScale;
            iAlpha = Asura_Maths::FloatToInt(fNewAlpha);
            ASURA_ASSERT(iAlpha >= 0 && iAlpha <= 255, "alpha out of range");
            unsigned int uAlpha = iAlpha << 24;
            uColour = (uColour & 0xFFFFFF) | uAlpha;
            break;
        }
        case ASURA_GUIMENU_MODIFY_WIDTH_SCALED: {
            float fWidth = xRect.MaxX - xRect.MinX;
            fWidth *= pxAnim->GetFloatData();
            xRect.MaxX = xRect.MinX + fWidth;
            break;
        }
        case ASURA_GUIMENU_MODIFY_HEIGHT_SCALED: {
            float fHeight = xRect.MaxY - xRect.MinY;
            fHeight *= pxAnim->GetFloatData();
            xRect.MaxY = xRect.MinY + fHeight;
            break;
        }
        case ASURA_GUIMENU_MODIFY_TEXT_OFFSET_X:
            fOffsetX = pxAnim->GetFloatData();
            break;
        case ASURA_GUIMENU_MODIFY_TEXT_OFFSET_Y:
            fOffsetY = pxAnim->GetFloatData();
            break;
        case ASURA_GUIMENU_MODIFY_TEXT_DF_RENDER_TOLERANCE:
            if (m_pxDFSettings != NULL) {
                m_pxDFSettings->m_fTolerance = pxAnim->GetFloatData();
            }
            break;
        case ASURA_GUIMENU_MODIFY_TEXT_DF_DROPSHADOW_OFFSET:
            if (m_pxDFSettings != NULL) {
                Asura_Vector_2 xOffset = pxAnim->GetVector2Data();
                m_pxDFSettings->m_fDropShadowOffsetX = xOffset.x;
                m_pxDFSettings->m_fDropShadowOffsetY = xOffset.y;
            }
            break;
        case ASURA_GUIMENU_MODIFY_TEXT_DF_DROPSHADOW_MINMAX:
            if (m_pxDFSettings != NULL) {
                Asura_Vector_2 xMinMax = pxAnim->GetVector2Data();
                m_pxDFSettings->m_fDropShadowMin = xMinMax.x;
                m_pxDFSettings->m_fDropShadowMax = xMinMax.y;
            }
            break;
        case ASURA_GUIMENU_MODIFY_TEXT_DF_DROPSHADOW_COLOUR:
            if (m_pxDFSettings != NULL) {
                m_pxDFSettings->m_xDropShadowColour = pxAnim->GetRGBAData();
            }
            break;
        case ASURA_GUIMENU_MODIFY_TEXT_DF_OUTERGLOW_MINMAX:
            if (m_pxDFSettings != NULL) {
                Asura_Vector_2 xMinMax = pxAnim->GetVector2Data();
                m_pxDFSettings->m_fOuterGlowMin = xMinMax.x;
                m_pxDFSettings->m_fOuterGlowMax = xMinMax.y;
            }
            break;
        case ASURA_GUIMENU_MODIFY_TEXT_DF_OUTERGLOW_COLOUR:
            if (m_pxDFSettings != NULL) {
                m_pxDFSettings->m_xOuterGlowColour = pxAnim->GetRGBAData();
            }
            break;
        case ASURA_GUIMENU_MODIFY_TEXT_DF_OUTERGLOW_INNERALPHA:
            if (m_pxDFSettings != NULL) {
                m_pxDFSettings->m_fInnerAlpha = pxAnim->GetFloatData();
            }
            break;
        case ASURA_GUIMENU_MODIFY_TEXT_DF_OUTLINE_THICKNESS:
            if (m_pxDFSettings != NULL) {
                m_pxDFSettings->m_fOutlineHalfThickness = pxAnim->GetFloatData();
            }
            break;
        case ASURA_GUIMENU_MODIFY_TEXT_DF_OUTLINE_COLOUR:
            if (m_pxDFSettings != NULL) {
                m_pxDFSettings->m_xOutlineColour = pxAnim->GetRGBAData();
            }
            break;
        default:
            break;
        }
    } else {
        pxAnim->Start();
    }
}

// pdbx: globals the PDB places in Asura_GUIMenu_Element_StatusText.obj (their lines are not recorded):
//   0x01A2E708  Asura_GUIMenu_Root::ConvertOldStyleFlagsMappings g_axConvertStatusTextStyleFlags[6];

// pdbx: functions the PDB places in Asura_GUIMenu_Element_StatusText.obj whose lines are in other files (or that have none):
//   0x00F8F800  Asura_GUIMenu_Element_StatusText::SetFontScale  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_element_statustext.h:123
//   0x00F8F850  Asura_GUIMenu_Element_StatusText::SetTextRenderFlags  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_element_statustext.h:130
//   0x00F8F580  Asura_GUIMenu_Element_StatusText::GetTextEntryCount  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_element_statustext.h:135
//   0x00F8F8A0  Asura_GUIMenu_Element_StatusText::AreSpecialEffectsEnabled  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_element_statustext.h:140
//   0x00F8F8F0  Asura_GUIMenu_Element_StatusText::GetSpecialEffectsSettings  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_element_statustext.h:142
//   0x00F8F930  Asura_GUIMenu_Element_StatusText::GetDFSettings  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_element_statustext.h:146
//   0x00F90DA0  Asura_GUIMenu_Root::GetNameAsChar  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_root.h:679
//   0x00F8DEE0  Asura_RGBA::Asura_RGBA  c:\sourcecode\asura_root\asura\independent\rendering\asura_colour.h:37
//   0x00F8ED90  Asura_DF_Font_Settings::Asura_DF_Font_Settings  c:\sourcecode\asura_root\asura\independent\rendering\asura_df_font_settings.h:34
//   0x00F8EE10  Asura_DF_Font_Settings::SetToDefaults  c:\sourcecode\asura_root\asura\independent\rendering\asura_df_font_settings.h:40
//   0x00F8F000  Asura_DF_Font_Settings::Copy  c:\sourcecode\asura_root\asura\independent\rendering\asura_df_font_settings.h:62
//   0x00F8F3D0  Asura_Font_Special_Effects::GetLastFrameNum  c:\sourcecode\asura_root\asura\independent\rendering\asura_font_special_effects.h:67
//   0x00F8FD30  Asura_Font_System::GetFont  c:\sourcecode\asura_root\asura\independent\rendering\asura_font_system.h:302
//   0x00F8F170  Asura_Font_System::SetDFSettings  c:\sourcecode\asura_root\asura\independent\rendering\asura_font_system.h:340
//   0x00F8FD70  Asura_Font::IsDistanceFieldFont  c:\sourcecode\asura_root\asura\independent\rendering\asura_font_system.h:459
//   0x00F92430  Asura_Maths::Max<float>  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:57
//   0x00F923C0  Asura_Maths::Min<float>  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:63
//   0x00F8F1C0  Asura_Maths::Abs  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:68
//   0x00F8F220  Asura_Maths::FloatToInt  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:274
//   0x00F8F2A0  Asura_Maths::FloatToInt_Chop  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:291
//   0x00F8F320  Asura_Bounding_Rectangle::Displace  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:1478
//   0x00F8DF50  Asura_GUIMenu_Element_StatusText::`scalar deleting destructor'  (no line entries)
//   0x00F903C0  Asura_GUIMenu_StatusText_Info::Asura_GUIMenu_StatusText_Info  (no line entries)
//   0x00F90420  Asura_GUIMenu_StatusText_Info::operator=  (no line entries)
