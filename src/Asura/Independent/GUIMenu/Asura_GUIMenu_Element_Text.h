#pragma once

#include "GUIMenu/Asura_GUIMenu_Element_Base.h"
#include "Rendering/Asura_RenderStates.h"
#include "Rendering/Asura_Font_System.h"
struct Asura_DF_Font_Settings;
class Asura_Font_Special_Effects;
class Asura_GUIMenu_Animator;

// vtable: 0x0196ABD8
class Asura_GUIMenu_Element_Text : public Asura_GUIMenu_Element_Base {
public:
    Asura_GUIMenu_Element_Text();
    virtual ~Asura_GUIMenu_Element_Text();
    virtual void Render(unsigned int);
    virtual void Render(unsigned int, const Asura_Bounding_Rectangle &);
    virtual void Copy(const Asura_GUIMenu_Root *);
    virtual void CopySpecial(const Asura_GUIMenu_Root *, Asura_GUIMenu_Root::Copy_Special);
    virtual bool ContainsPos(const Asura_Vector_2 &) const;
    void SetText(const Asura_String &);
    void SetText(const wchar_t *);
    const wchar_t *GetText() const;
    bool IsValidText() const;
    const wchar_t *GetResolvedText() const;
    // match: 0x00FE9E80
    void SetCursorPosition(unsigned int uPosition) { m_iCursorPosition = uPosition; }
    // match: 0x00FE9ED0
    void DisableCursor() { m_iCursorPosition = -1; }
    bool IsBlank() const;
    // match: 0x00F93C30
    bool IsScrolling() const { return m_bIsScrolling; }
    void ClearText();
    void SetTextID(unsigned int);
    unsigned int GetTextID() const;
    const wchar_t *GetTextUsingTextID() const;
    void SetTextPageHash(unsigned int);
    // match: 0x00F93F50
    unsigned int GetTextPageHash() const { return m_uTextPageHash; }
    // match: 0x00F93C70
    float GetOffsetX() const { return m_fOffsetX; }
    // match: 0x00F93F90
    void SetOffsetX(float fOffsetX) { m_fOffsetX = fOffsetX; }
    // match: 0x00F93CB0
    float GetOffsetY() const { return m_fOffsetY; }
    // match: 0x00F93FE0
    void SetOffsetY(float fOffsetY) { m_fOffsetY = fOffsetY; }
    // match: 0x00F93CF0
    float GetScrollRate() const { return m_fScrollRate; }
    // match: 0x00F94030
    void SetScrollRate(float fScrollRate) { m_fScrollRate = fScrollRate; }
    void SetFontByName(const Asura_String &xFontName);
    void SetFontByName(const char *);
    int GetFontID() const;
    unsigned int GetFontNameHash() const;
    void SetFontScale(float);
    float GetFontScale() const;
    float *GetFontScalePointer();
    bool GetTextRenderFlag(unsigned int) const;
    void SetTextRenderFlag(unsigned int, bool);
    unsigned int GetTextRenderFlags() const;
    void SetTextRenderFlags(unsigned int);
    void SetTextLineSpacing(float);
    // match: 0x00F93D30
    float GetTextLineSpacing() const { return m_fLineSpacing; }
    void SetEnableSpecialEffects(bool);
    // match: 0x00F94080
    bool AreSpecialEffectsEnabled() const { return m_pxSpecialEffectsSettings != NULL; }
    // match: 0x00F940D0
    Asura_Font_Special_Effects *GetSpecialEffectsSettings() const { return m_pxSpecialEffectsSettings; }
    // match: 0x00F94110
    Asura_DF_Font_Settings *GetDFSettings() const { return m_pxDFSettings; }
    virtual const Asura_Bounding_Rectangle &CalculateDisplayArea();
    // match: 0x00F926B0
    virtual bool ShouldUpdateDisplayArea() const { return m_bShouldUpdateDisplayArea; }
    bool UsesDFFont() const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &, Asura_GUIMenu_Root *, unsigned int);
    virtual bool OnInit(const Asura_Message_GUIMenu_Notify *);
private:
    void AllocStringSpace(unsigned int);
    void ReleaseStringSpace();
    void ApplyModifierChanges(unsigned int, Asura_Bounding_Rectangle &, Asura_Bounding_Rectangle &, float &, float &, float &, float &, unsigned int &, ASURA_TRANSLUCENCY_MODE &, unsigned int &, const wchar_t **, int &);
    void ApplyAnimatorChanges(Asura_GUIMenu_Animator *, unsigned int, Asura_Bounding_Rectangle &, float &, float &, float &, float &, unsigned int &, ASURA_TRANSLUCENCY_MODE &, unsigned int &, const wchar_t **, int &);
    void UpdateScrolling(const float, const float, const float, float &, float &);
    const Asura_Vector_2 &CalculateTextAlignment(Asura_Vector_2 &) const;
    // match: 0x00F94930
    void SetShouldUpdateDisplayArea() { m_bShouldUpdateDisplayArea = true; }
    typedef void (__cdecl *PopulationCallbackFn)(const wchar_t *);
    // match: 0x00F926F0
    virtual PopulationCallbackFn GetStaticPopulationCallback() { return TextPopulationCallback; }
    static void TextPopulationCallback(const wchar_t *);
    void CreateDFSettings();

    Asura_Bounding_Rectangle m_xDisplayAreaInPixels;
    wchar_t *m_pwszText;
    unsigned int m_uMaxTextCharsInclNull;
    int m_iFontID;
    unsigned int m_uFontNameHash;
    unsigned int m_uTextID;
    unsigned int m_uTextPageHash;
    unsigned int m_uTextRenderFlags;
    float m_fOffsetX;
    float m_fOffsetY;
    float m_fFontScale;
    float m_fScrollRate;
    float m_fScrollOffset;
    float m_fLineSpacing;
    int m_iCursorPosition;
    Asura_Font_Special_Effects *m_pxSpecialEffectsSettings;
    bool m_bIsScrolling;
    bool m_bIsScrollingInitialised;
    bool m_bShouldUpdateDisplayArea;
    Asura_DF_Font_Settings *m_pxDFSettings;
    typedef Asura_GUIMenu_Element_Base PARENT;
};






// match: 0x00FB4900
inline void Asura_GUIMenu_Element_Text::SetFontByName(const Asura_String &xFontName) { SetFontByName(xFontName.GetString()); }
