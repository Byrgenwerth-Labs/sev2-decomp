#pragma once

#include "Interface/Asura_CommandConsole_IO.h"

class Asura_PC_ConsoleWindowIO : public Asura_CommandConsole_IO {
public:
    Asura_PC_ConsoleWindowIO(const char *);
    virtual ~Asura_PC_ConsoleWindowIO();
    virtual void Reset();
    virtual void Update();
    virtual void Render();
    virtual bool CanBeHidden() const;
    virtual void SetDown(bool, bool);
    virtual bool CanSupplyInput() const;
    virtual void GetInput(void (__cdecl *)(wchar_t));
    virtual bool CanArchiveOutput() const;
    virtual void AddOutput(const wchar_t *);
    virtual void ClearOutput();
    virtual void Scroll(bool, bool);
    virtual void SetTextScale(float);
    virtual void SetBorderX(float);
    virtual const wchar_t *GetLineSplitPoint(const wchar_t *);
    virtual int __cdecl Printf(int, int, const char *, ...);
    virtual int PrintArgs(int, int, const char *, char *&);
    virtual int PrintStr(int, int, const char *);
    static bool IsQuitRequested();
    static void RequestQuit();
private:
    void ClearInputBfrDisplay();
    void RefreshInputBfrDisplay(bool, bool);
    void AddOutputInternal(const wchar_t *, bool, bool);
    void *m_hStdIn;
    void *m_hStdOut;
    wchar_t m_wszCachedInputBfr[128];
    unsigned int m_uCachedCursorPos;
    _COORD m_xOutputCursorPos;
    bool m_bCtrlC;
    static bool s_bQuitRequested;
};
