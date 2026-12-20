#pragma once

#include "GUIMenu/Asura_GUIMenu_Element_Base.h"
#include "Rendering/Asura_RenderStates.h"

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
    bool IsScrolling() const;
    void ClearText();
    void SetTextID(unsigned int);
    unsigned int GetTextID() const;
    const wchar_t *GetTextUsingTextID() const;
    void SetTextPageHash(unsigned int);
    unsigned int GetTextPageHash() const;
    float GetOffsetX() const;
    void SetOffsetX(float fOffsetX);
    float GetOffsetY() const;
    void SetOffsetY(float fOffsetY);
    float GetScrollRate() const;
    void SetScrollRate(float fScrollRate);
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
    float GetTextLineSpacing() const;
    void SetEnableSpecialEffects(bool);
    bool AreSpecialEffectsEnabled() const;
    Asura_Font_Special_Effects *GetSpecialEffectsSettings() const;
    Asura_DF_Font_Settings *GetDFSettings() const;
    virtual const Asura_Bounding_Rectangle &CalculateDisplayArea();
    virtual bool ShouldUpdateDisplayArea() const;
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
    void SetShouldUpdateDisplayArea();
    virtual void (__cdecl *GetStaticPopulationCallback())(const wchar_t *);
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
