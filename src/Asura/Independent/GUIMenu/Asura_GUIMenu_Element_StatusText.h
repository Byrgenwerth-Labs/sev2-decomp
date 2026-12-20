#pragma once

#include "GUIMenu/Asura_GUIMenu_CommandConsole.h"
#include "GUIMenu/Asura_GUIMenu_Element_Base.h"
#include "GUIMenu/Asura_GUIMenu_Root.h"
#include "Rendering/Asura_RenderStates.h"
#include "Rendering/asura_colour.h"

class Asura_Bounding_Rectangle;
class Asura_Chunk_Stream;
struct Asura_DF_Font_Settings;
class Asura_Font_Special_Effects;
class Asura_GUIMenu_Animator;
class Asura_String;

struct Asura_GUIMenu_StatusText_Info {
    Asura_GUIMenu_Display_Condition_Params m_xDisplayParams;
    unsigned int m_uTextPage;
    unsigned int m_uTextID;
    Asura_RGBA m_xColour;
};

// pdbx: 0x24E38, 280 bytes, vtable 0x0196A598
class Asura_GUIMenu_Element_StatusText : public Asura_GUIMenu_Element_Base {
public:
    Asura_GUIMenu_Element_StatusText();
    virtual ~Asura_GUIMenu_Element_StatusText();
    virtual void Render(unsigned int uState);
    virtual void Render(unsigned int uState, const Asura_Bounding_Rectangle &xBounds);
    virtual void Copy(const Asura_GUIMenu_Root *pxSource);
    virtual void CopySpecial(const Asura_GUIMenu_Root *pxSource, Asura_GUIMenu_Root::Copy_Special eCopyType);
    virtual void Update(float fElapsedTime);
    bool IsStatusConditionMet(Asura_GUIMenu_Display_Condition eCondition, int iHeldValue, int iValidate);
    float GetOffsetX();
    void SetOffsetX(float);
    float GetOffsetY();
    void SetOffsetY(float);
    // match: 0x00FB4AE0
    void SetFontByName(const Asura_String &xFontName) { SetFontByName(xFontName.GetString()); }
    void SetFontByName(const char *szFontName);
    int GetFontID() const;
    unsigned int GetFontNameHash() const;
    // match: 0x00F8F800
    void SetFontScale(float fFontScale) { m_fFontScale = fFontScale; }
    float GetFontScale() const;
    float *GetFontScalePointer();
    bool GetTextRenderFlag(unsigned int uFlag) const;
    void SetTextRenderFlag(unsigned int uNewFlag, bool bFlagSet);
    unsigned int GetTextRenderFlags() const;
    // match: 0x00F8F850
    void SetTextRenderFlags(unsigned int uFlags) { m_uTextRenderFlags = uFlags; }
    void AddTextInfo(unsigned int uTextPage, unsigned int uTextID, Asura_GUIMenu_Display_Condition eCondition, int iDisplayThreshold, Asura_RGBA &xColour);
    void RemoveTextInfo(unsigned int uIndex);
    // match: 0x00F8F580
    unsigned int GetTextEntryCount() const { return m_uTextInfoEntryCount; }
    unsigned int GetMaxTextEntryCount() const;
    Asura_GUIMenu_StatusText_Info *GetTextEntry(unsigned int uIndex) const;
    void SetEnableSpecialEffects(bool bEnable);
    // match: 0x00F8F8A0
    bool AreSpecialEffectsEnabled() const { return m_pxSpecialEffectsSettings != NULL; }
    // match: 0x00F8F8F0
    Asura_Font_Special_Effects *GetSpecialEffectsSettings() const { return m_pxSpecialEffectsSettings; }
    void CreateDFSettings();
    bool UsesDFFont() const;
    // match: 0x00F8F930
    Asura_DF_Font_Settings *GetDFSettings() const { return m_pxDFSettings; }
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_GUIMenu_Root *pxParentObject, unsigned int uChunkVersion);
protected:
    void SwapTextEntries(unsigned int uIndex1, unsigned int uIndex2);
private:
    void AllocateStatusTextArraySpace(unsigned int uMaxStatusTextCount);
    void ExpandStatusTextArraySpace();
    void GetConsoleVar();
    void SetConsoleVar() const;
    void ApplyModifierChanges(unsigned int uStateToMatch, Asura_Bounding_Rectangle &xRect, float &fOffsetX, float &fOffsetY, float &fFontScale, unsigned int &uColour, ASURA_TRANSLUCENCY_MODE &eTranslucencyMode, unsigned int &uRenderFlags, const wchar_t **ppwszText, int &iFontID);
    void ApplyAnimatorChanges(Asura_GUIMenu_Animator *pxAnim, unsigned int uStateToMatch, Asura_Bounding_Rectangle &xRect, float &fOffsetX, float &fOffsetY, float &fFontScale, unsigned int &uColour, ASURA_TRANSLUCENCY_MODE &eTranslucencyMode, unsigned int &uRenderFlags, const wchar_t **ppwszText, int &iFontID);
protected:
    /* 0x00B0 */ Asura_GUIMenu_ConsoleVar m_xConsoleVar;
    /* 0x00D0 */ int m_iCurrentConsoleVarValue;
private:
    /* 0x00D4 */ int m_iFontID;
    /* 0x00D8 */ unsigned int m_uFontNameHash;
    /* 0x00DC */ float m_fOffsetX;
    /* 0x00E0 */ float m_fOffsetY;
    /* 0x00E4 */ float m_fFontScale;
    /* 0x00E8 */ unsigned int m_uTextRenderFlags;
    /* 0x00EC */ unsigned int m_uTextInfoEntryCount;
    /* 0x00F0 */ unsigned int m_uMaxTextInfoEntryCount;
    /* 0x00F4 */ Asura_GUIMenu_StatusText_Info *m_pxTextInfoEntries;
    /* 0x00F8 */ unsigned int m_uActiveTextPage;
    /* 0x00FC */ unsigned int m_uActiveTextHash;
    /* 0x0100 */ Asura_RGBA m_xActiveTextColour;
    /* 0x0110 */ Asura_Font_Special_Effects *m_pxSpecialEffectsSettings;
    /* 0x0114 */ Asura_DF_Font_Settings *m_pxDFSettings;
public:
    typedef Asura_GUIMenu_Element_Base PARENT;
};
