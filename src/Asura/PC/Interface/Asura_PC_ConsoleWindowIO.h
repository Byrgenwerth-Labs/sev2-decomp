#pragma once

#include "Interface/Asura_CommandConsole_IO.h"
// vtable: 0x019BE000
class Asura_PC_ConsoleWindowIO : public Asura_CommandConsole_IO {
public:
    Asura_PC_ConsoleWindowIO(const char *);
    virtual ~Asura_PC_ConsoleWindowIO();
    virtual void Reset();
    virtual void Update();
    virtual void Render();
    // match: 0x013F6200
    // Asura_PC_ConsoleWindowIO::CanBeHidden
    virtual bool CanBeHidden() const { return false; }
    // match: 0x013F6240
    // Asura_PC_ConsoleWindowIO::SetDown
    virtual void SetDown(bool, bool) {}
    // match: 0x013F6280
    // Asura_PC_ConsoleWindowIO::CanSupplyInput
    virtual bool CanSupplyInput() const { return true; }
    virtual void GetInput(void (__cdecl *)(wchar_t));
    // match: 0x013F62C0
    // Asura_PC_ConsoleWindowIO::CanArchiveOutput
    virtual bool CanArchiveOutput() const { return true; }
    virtual void AddOutput(const wchar_t *);
    virtual void ClearOutput();
    // match: 0x013F6300
    // Asura_PC_ConsoleWindowIO::Scroll
    virtual void Scroll(bool, bool) {}
    // match: 0x013F6340
    // Asura_PC_ConsoleWindowIO::SetTextScale
    virtual void SetTextScale(float) {}
    // match: 0x013F6380
    // Asura_PC_ConsoleWindowIO::SetBorderX
    virtual void SetBorderX(float) {}
    virtual const wchar_t *GetLineSplitPoint(const wchar_t *);
    virtual int __cdecl Printf(int, int, const char *, ...);
    virtual int PrintArgs(int, int, const char *, char *&);
    virtual int PrintStr(int, int, const char *);
    static bool IsQuitRequested();
    // match: 0x013F5CE0
    // Asura_PC_ConsoleWindowIO::RequestQuit
    static void RequestQuit() { s_bQuitRequested = true; }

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
