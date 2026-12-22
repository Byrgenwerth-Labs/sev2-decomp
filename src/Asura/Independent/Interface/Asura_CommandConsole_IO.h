#pragma once

#define uASURA_DVS_MAX_LEVELS 16u

















































// vtable: 0x019768B8
class Asura_CommandConsole_IO {
public:
    // match: 0x01019B10
    virtual ~Asura_CommandConsole_IO() {}
    virtual void Reset() = 0;
    virtual void Update() = 0;
    virtual void Render() = 0;
    virtual bool CanBeHidden() const = 0;
    virtual void SetDown(bool, bool) = 0;




    // match: 0x01019B50
    virtual void SetPartiallyDown(unsigned int uLines, bool bInstantTransition) {}


    virtual bool CanSupplyInput() const = 0;
    virtual void GetInput(void (__cdecl *)(wchar_t)) = 0;




    virtual bool CanArchiveOutput() const = 0;
    virtual void AddOutput(const wchar_t *) = 0;
    virtual void ClearOutput() = 0;
    virtual void Scroll(bool, bool) = 0;



    virtual void SetTextScale(float) = 0;
    // match: 0x01019B90
    virtual float GetTextScale() const { return 0.0f; }
    virtual void SetBorderX(float) = 0;
    // match: 0x01019BD0
    virtual float GetBorderX() const { return 0.0f; }
    // match: 0x01019C10
    virtual void SetTexture(int iTextureID) {}
    // match: 0x01019C50
    virtual void SetBackgroundColour(unsigned int uColour) {}
    // match: 0x01019C90
    virtual void SetFont(const char *szFontName) {}
    // match: 0x01019CD0
    virtual bool SetFont(int iHandle) { return false; }
    virtual const wchar_t *GetLineSplitPoint(const wchar_t *) = 0;
    // match: 0x01019D10
    virtual float GetBottomY() const { return 0.0f; }
    // match: 0x01019D50
    virtual unsigned int GetFirstLineToDisplay() { return 0; }
    // match: 0x01019D90
    virtual void SetFirstLineToDisplay(unsigned int uLine) {}
};

// vtable: 0x01976840
class Asura_CommandConsole_IO_Default : public Asura_CommandConsole_IO {
public:
    Asura_CommandConsole_IO_Default();
    // match: 0x01019AB0
    virtual ~Asura_CommandConsole_IO_Default() {}
    virtual void Reset();
    virtual void Update();
    virtual void Render();
    void RenderDebugVariableSystem();




    // match: 0x01005D20
    static void SetDVSBorder(float fBorder) { s_fDVSBorder = fBorder; }
    static void DumpDVSTree();
    static void SetDVSCursorEnabled(bool);
    static bool GetDVSCursorEnabled();

protected:
    unsigned int RenderDVSMenu(float &, float &, unsigned int, bool);
    bool CheckCursorPosition(float, float, float, float);

public:



    // match: 0x01019630
    virtual bool CanBeHidden() const { return true; }
    virtual void SetDown(bool, bool);
    virtual void SetPartiallyDown(unsigned int, bool);

    // match: 0x01019670
    virtual bool CanSupplyInput() const { return false; }
    // match: 0x010196B0
    virtual void GetInput(void (__cdecl *pfnInputCallback)(wchar_t)) {}
    // match: 0x010196F0
    virtual bool CanArchiveOutput() const { return false; }
    // match: 0x01019730
    virtual void AddOutput(const wchar_t *wszLatestOutput) {}
    // match: 0x01019770
    virtual void ClearOutput() {}
    virtual void Scroll(bool, bool);
    // match: 0x010197B0
    virtual void SetTextScale(float fScale) { m_fFontScale = fScale; }
    // match: 0x01019800
    virtual void SetBorderX(float fBorderX) { m_fBorderX = fBorderX; }
    // match: 0x01019850
    virtual float GetTextScale() const { return m_fFontScale; }
    // match: 0x01019890
    virtual float GetBorderX() const { return m_fBorderX; }
    // match: 0x010198D0
    virtual void SetTexture(int iTextureID) { m_iTextureIdx = iTextureID; }
    // match: 0x01019920
    virtual void SetBackgroundColour(unsigned int uColour) { m_uBackgroundColour = uColour; }
    virtual void SetFont(const char *);
    virtual bool SetFont(int);
    virtual const wchar_t *GetLineSplitPoint(const wchar_t *);
    // match: 0x01019970
    virtual float GetBottomY() const { return m_fPosY; }
    // match: 0x010199B0
    virtual unsigned int GetFirstLineToDisplay() { return m_uFirstLineToDisplay; }
    // match: 0x010199F0
    virtual void SetFirstLineToDisplay(unsigned int uLine) { m_uFirstLineToDisplay = uLine; }

    static void HelpOutputCallback(const wchar_t *);
    static void SetDVSBackGroundColour(unsigned int);
    // match: 0x0101C950
    static unsigned int GetDVSBackGroundColour() { return s_uDVSBackgroundColour; }
    static void SetDVSSelectedVariableColour(unsigned int);
    // match: 0x0101C990
    static unsigned int GetDVSSelectedVariableColour() { return s_uDVSSelectedVariableColour; }

private:
    void CheckAndSetFontHandle();
    bool m_bDown;
    bool m_bDisplayInputBuffer;
    float m_fPosY;
    float m_fDestY;
    unsigned int m_uFirstLineToDisplay;
    float m_fBorderX;
    int m_iTextureIdx;
    unsigned int m_uBackgroundColour;
    int m_iFontHandle;
    const char *m_szFontName;
    float m_fFontScale;
    float m_fTimeUntilNextBlink;
    float m_fDurationOfCurBlink;
    static wchar_t s_awcHelpTextBuffer[256];
    static float s_fDVSBorder;
    static bool s_bCursorEnabled;
    static unsigned int s_uDVSBackgroundColour;
    static unsigned int s_uDVSSelectedVariableColour;
    static unsigned int s_auItemsToSkip[uASURA_DVS_MAX_LEVELS];
    static unsigned int s_uPrevLevel;
};
