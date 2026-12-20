#pragma once

class Asura_CommandConsole_IO {
public:
    virtual ~Asura_CommandConsole_IO();
    virtual void Reset() = 0;
    virtual void Update() = 0;
    virtual void Render() = 0;
    virtual bool CanBeHidden() const = 0;
    virtual void SetDown(bool, bool) = 0;
    virtual void SetPartiallyDown(unsigned int, bool);
    virtual bool CanSupplyInput() const = 0;
    virtual void GetInput(void (__cdecl *)(wchar_t)) = 0;
    virtual bool CanArchiveOutput() const = 0;
    virtual void AddOutput(const wchar_t *) = 0;
    virtual void ClearOutput() = 0;
    virtual void Scroll(bool, bool) = 0;
    virtual void SetTextScale(float) = 0;
    virtual float GetTextScale() const;
    virtual void SetBorderX(float) = 0;
    virtual float GetBorderX() const;
    virtual void SetTexture(int);
    virtual void SetBackgroundColour(unsigned int);
    virtual void SetFont(const char *);
    virtual bool SetFont(int);
    virtual const wchar_t *GetLineSplitPoint(const wchar_t *) = 0;
    virtual float GetBottomY() const;
    virtual unsigned int GetFirstLineToDisplay();
    virtual void SetFirstLineToDisplay(unsigned int);
};
