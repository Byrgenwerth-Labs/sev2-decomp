#pragma once

// guess: SetName and StartProfile share a source line and one scope before the timer assertions.
#define ASURA_CPU_PROFILE_START(type, name) \
    { \
        Asura_CPUProfile_Renderer::SetName((type), (name)); \
        Asura_CPUProfile_Renderer::StartProfile((type)); \
    }

// pdbx: 0x2452A, 1 bytes
class Asura_CPUProfile_Renderer {
public:
    struct SortedTimer {
        /* 0x0000 */ int m_iIdx;
        /* 0x0004 */ float m_fAvgTime;
        /* 0x0008 */ float m_fMaxTime;
        static int CompareAvg(const void *pData1, const void *pData2);
        static int CompareMax(const void *pData1, const void *pData2);
    };
    static void Initialise();
    static void Shutdown();
    static void Reset();
    static void StartProfile(int iProfileType);
    static void StopProfile(int iProfileType);
    static void SetName(int iProfileType, const char *szName);
    static void Render(bool bIncludeText, float fMinTimeInSeconds, unsigned int uX, unsigned int uY);
    static void ClearValues();
    static void EnableBars(bool);
    static bool IsBarsEnabled();
    static void EnableText(bool);
    static bool IsTextEnabled();
    static void EnableFPS(bool);
    static bool IsFPSEnabled();
    static void SetPaused(bool bPaused);
    // match: 0x00D53520
    // Asura_CPUProfile_Renderer::IsPaused
    static bool IsPaused() { return s_bPaused; }
    static float GetYOffset();
    // match: 0x00B71FE0
    static bool IsDetailedEntityRender() { return s_bDetailedEntityRender; }
    static bool IsDetailedSpecialFX() { return s_bDetailedSFX; } // match: 0x00BC8FA0
    static float GetLastFrameTotalTime();
private:
    static bool s_bBarsEnabled;
    static bool s_bLogEnabled;
    static unsigned int s_uFramesPerLogEntry;
    static bool s_bFPSEnabled;
    static bool s_bFPSSmoothed;
    static bool s_bTextEnabled;
    static bool s_bSortTextByRecentAvgTime;
    static bool s_bSortTextByRecentMaxTime;
    static bool s_bPaused;
    static bool s_bDetailedEntityRender;
    static bool s_bDetailedSFX;
    static const float fY_OFFSET_SCALE;
    static float s_fScaledYOffset;
    static float s_fCPUProfileHistoryTime;
    static float s_fLastFrameTotalTime;
};
// guess: Asura_CPUProfile_Scoped_Pause: out-of-line functions in Asura_CPUProfile_Renderer.cpp (2)
// pdbx: 0x18F3A, 1 bytes
class Asura_CPUProfile_Scoped_Pause {
public:
    Asura_CPUProfile_Scoped_Pause();
    ~Asura_CPUProfile_Scoped_Pause();
private:
    /* 0x0000 */ bool m_bWasPaused;
};
