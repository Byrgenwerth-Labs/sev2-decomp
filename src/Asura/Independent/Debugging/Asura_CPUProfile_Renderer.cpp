#include "Debugging/Asura_CPUProfile_Renderer.h"
#include "Debugging/Asura_CPUProfile.h"
#include "Debugging/Asura_Profiling_BarRenderer.h"
#include "Debugging/Asura_DebugText.h"
#include "Debugging/Asura_Logfile.h"
#include "Core/Asura_Timers.h"
#include "Core/Asura_Core.h"
#include "Core/Asura_SortAndSearch.h"
#include "Rendering/Asura_Render.h"
#include "Interface/Asura_CommandConsole.h"

// data: 0x0193F928
static const unsigned int g_auProfileColours[ASURA_CPU_PROFILE__MAX_TIMERS] = {
    0xFF604020, 0xFF2222FF, 0xFF22FF22, 0xFF22EE22, 0xFF22DD22, 0xFF22CC22, 0xFF22BB22, 0xFF22AA22,
    0xFF229922, 0xFF228822, 0xFF117711, 0xFF116611, 0xFF115511, 0xFF114411, 0xFF113311, 0xFF112211,
    0xFF001100, 0xFF11FF11, 0xFF11EE11, 0xFF11DD11, 0xFF11CC11, 0xFF11BB11, 0xFF11AA11, 0xFF119911,
    0xFF118811, 0xFFFF2222, 0xFF802222, 0xFFFFFF22, 0xFFFF00FF, 0xFFFF11FF, 0xFFFF22FF, 0xFFFF33FF,
    0xFFFF44FF, 0xFFFF55FF, 0xFFFF66FF, 0xFFFF77FF, 0xFFFF88FF, 0xFFFF99FF, 0xFFFFAAFF, 0xFF222222,
    0xFFFFFFFF, 0xFF5555DD, 0xFF55DD55, 0xFFDD5555, 0xFF22FFFF, 0xFFDDDD55, 0xFFDD55DD, 0xFF555555,
    0xFFDDDDDD, 0xFF2222FF, 0xFF22FF22, 0xFFFF2222, 0xFF55DDDD, 0xFFFFFF22, 0xFFFF22FF, 0xFF222222,
    0xFF808080, 0xFF222280, 0xFF228022, 0xFF22FFFF, 0xFF55DDDD, 0xFFDDDD55, 0xFFDD55DD, 0xFF555555,
    0xFF303030, 0xFF202020, 0xFF000050, 0xFF500000, 0xFF005000, 0xFF882288, 0xFF552255, 0xFF505050,
    0xFF331133, 0xFF403020, 0xFF302010, 0xFFFF80FF, 0xFF8888FF, 0xFFFF8000, 0xFFFF8888, 0xFF88FF88,
    0xFFE0B0FF, 0xFF483C32, 0xFF8A3324, 0xFFE97451, 0xFFFF69B4, 0xFF6D28B8, 0xFF9AAF99
};

// data: 0x01A2D23C
static const char *g_szLogfilename = "logfiles\\CPUProfileLog.csv";
// data: 0x01B9AB40
static const char *g_aszProfileNames[ASURA_CPU_PROFILE__MAX_TIMERS];
// data: 0x01B9AC9C
static float g_fRecentAvgUnprofiledTime;
// data: 0x01B9ACA0
static __int64 g_auTimerTicks[ASURA_CPU_PROFILE__MAX_TIMERS];
// data: 0x01B9AF58
static float g_afRecentAvgTime[ASURA_CPU_PROFILE__MAX_TIMERS];
// data: 0x01B9B0B4
static float g_fRecentMaxUnprofiledTime;
// data: 0x01B9B0B8
static float g_afRecentMaxTime[ASURA_CPU_PROFILE__MAX_TIMERS];
// data: 0x01B9B214
static float g_fRecentMaxUnprofiledTimeStamp;
// data: 0x01B9B218
static float g_afRecentMaxTimeStamp[ASURA_CPU_PROFILE__MAX_TIMERS];
// data: 0x01B9B374
static unsigned int g_uLogFileFrameCount;
// data: 0x01B9B378
static bool g_bLogHeaderWritten;
// data: 0x01B9B37C
static unsigned int g_uInProfileDepth;
// data: 0x01B9B380
static __int64 g_auTimerStartTicks[8];
// data: 0x01B9B3C0
static int g_aiInProfile[8];
// data: 0x01B9B3E0
static __int64 g_uTicksLastTime;

// data: 0x01A2D240
bool Asura_CPUProfile_Renderer::s_bBarsEnabled = true;
// data: 0x01B9B379
bool Asura_CPUProfile_Renderer::s_bLogEnabled = false;
// data: 0x01A2D244
unsigned int Asura_CPUProfile_Renderer::s_uFramesPerLogEntry = 100;
// data: 0x01A2D241
bool Asura_CPUProfile_Renderer::s_bFPSEnabled = true;
// data: 0x01B9B37A
bool Asura_CPUProfile_Renderer::s_bFPSSmoothed = false;
// data: 0x01B9B37B
bool Asura_CPUProfile_Renderer::s_bTextEnabled = false;
// data: 0x01B9B3E8
bool Asura_CPUProfile_Renderer::s_bSortTextByRecentAvgTime = false;
// data: 0x01B9B3E9
bool Asura_CPUProfile_Renderer::s_bSortTextByRecentMaxTime = false;
// data: 0x01A2D242
bool Asura_CPUProfile_Renderer::s_bPaused = true;
// data: 0x01B9B3EA
bool Asura_CPUProfile_Renderer::s_bDetailedEntityRender = false;
// data: 0x01B9B3EB
bool Asura_CPUProfile_Renderer::s_bDetailedSFX = false;
// data: 0x0193FA84
const float Asura_CPUProfile_Renderer::fY_OFFSET_SCALE = 10.0f;
// data: 0x01A2D248
float Asura_CPUProfile_Renderer::s_fCPUProfileHistoryTime = 5.0f;
// data: 0x01B9B3EC
float Asura_CPUProfile_Renderer::s_fLastFrameTotalTime = 0.0f;

// data: 0x01B9B400
float Asura_CPUProfile_Renderer::s_fScaledYOffset = 0.006f * fY_OFFSET_SCALE;

// match: 0x00D51280
// Asura_CPUProfile_Renderer::Initialise
void Asura_CPUProfile_Renderer::Initialise()
{
    s_bPaused = false;

    Asura_CommandConsole::AddVar(L"Profiling.DetailedEntityRender", &s_bDetailedEntityRender);
    Asura_CommandConsole::AddVar(L"Profiling.DetailedSpecialFX", &s_bDetailedSFX);
    Asura_CommandConsole::AddVar(L"Profiling.CPUBars", &s_bBarsEnabled);

    Asura_CommandConsole::AddVar(L"Profiling.FPS", &s_bFPSEnabled);
    Asura_CommandConsole::AddVar(L"Profiling.FPSSmoothed", &s_bFPSSmoothed);
    Asura_CommandConsole::AddVar(L"Profiling.CPUText", &s_bTextEnabled);
    Asura_CommandConsole::AddVar(L"Profiling.SortCPUTextByRecentAvgTime", &s_bSortTextByRecentAvgTime);
    Asura_CommandConsole::AddVar(L"Profiling.SortCPUTextByRecentMaxTime", &s_bSortTextByRecentMaxTime);

    Asura_CommandConsole::AddVar(L"Profiling.CPULogging", &s_bLogEnabled);
    Asura_CommandConsole::AddVar(L"Profiling.CPULoggingFramesPerEntry", &s_uFramesPerLogEntry, 0u, 0x7FFFFFFFu);

    Asura_CommandConsole::AddVar(L"Profiling.YOffset", &s_fScaledYOffset, -0.1f * fY_OFFSET_SCALE, 0.1f * fY_OFFSET_SCALE);
    Asura_CommandConsole::AddVar(L"Profiling.MaxHistoryTime", &s_fCPUProfileHistoryTime, 0.0f, 3.402823466e+38f);
}

// match: 0x00D51430
// Asura_CPUProfile_Renderer::Shutdown
void Asura_CPUProfile_Renderer::Shutdown()
{
    s_bPaused = true;
}

// match: 0x00D51470
// Asura_CPUProfile_Renderer::StartProfile










































void Asura_CPUProfile_Renderer::StartProfile(int iProfileType)
{
    if (!Asura_Core::IsMainThread()) {
        return;
    }

    if (s_bPaused) {
        return;
    }

    if (g_uInProfileDepth >= 8) {



        ASURA_ASSERT(0, "Too many nested CPU timers");
        return;
    }


    ASURA_ASSERT(iProfileType >= 0 && iProfileType < ASURA_CPU_PROFILE__MAX_TIMERS, "bad timer index");

    if (iProfileType == ASURA_CPU_PROFILE__TOTALFRAME) {
        ASURA_ASSERT(g_uInProfileDepth == 0, "Starting the total frame timer while other timers are already active");
    } else {


        ASURA_ASSERT(g_uInProfileDepth != 0, "Starting a timer before the total frame timer has been started");
    }

    g_aiInProfile[g_uInProfileDepth] = iProfileType;
    g_auTimerStartTicks[g_uInProfileDepth] = Asura_Timers::GetCurTicks();
    g_uInProfileDepth++;
}
// match: 0x00D51710
// Asura_CPUProfile_Renderer::StopProfile
void Asura_CPUProfile_Renderer::StopProfile(int iProfileType)
{
    if (!Asura_Core::IsMainThread()) {
        return;
    }

    if (s_bPaused) {
        return;
    }

    if (g_uInProfileDepth == 0) {



        ASURA_ASSERT(0, "Not currently profiling anything , so can't stop");
        return;
    }

    if (g_aiInProfile[g_uInProfileDepth - 1] != iProfileType) {
        ASURA_ASSERTF(0, "Attempting to stop profile %d , expecting to stop profile %d", iProfileType, g_aiInProfile[g_uInProfileDepth - 1]);
        return;
    }


    ASURA_ASSERT(iProfileType >= 0 && iProfileType < ASURA_CPU_PROFILE__MAX_TIMERS, "bad timer index");

    g_uInProfileDepth--;

    __int64 uEndTicks = Asura_Timers::GetCurTicks();
    __int64 uElapsedTicks = uEndTicks - g_auTimerStartTicks[g_uInProfileDepth];

    g_auTimerTicks[iProfileType] += uElapsedTicks;

    if (g_uInProfileDepth > 1) {
        for (int i = g_uInProfileDepth - 1; i != 0; i--) {
            g_auTimerStartTicks[i] += uElapsedTicks;
        }
    }
}

// match: 0x00D519D0
// Asura_CPUProfile_Renderer::SetName


void Asura_CPUProfile_Renderer::SetName(int iProfileType, const char *szName)
{

    ASURA_ASSERT(iProfileType >= 0 && iProfileType < ASURA_CPU_PROFILE__MAX_TIMERS, "bad timer index");

    if (g_aszProfileNames[iProfileType] != NULL) {
        ASURA_ASSERTF(!strcmp(g_aszProfileNames[iProfileType], szName), "same timer, different name. From '%s' to '%s'", g_aszProfileNames[iProfileType], szName);
    }
    g_aszProfileNames[iProfileType] = szName;
}
// match: 0x00D51B40
// stop: static-local guard symbol index ($S1 vs $S4 from earlier headers; bytes identical)
// Asura_CPUProfile_Renderer::Render
void Asura_CPUProfile_Renderer::Render(bool bIncludeText, float fMinTimeInSeconds, unsigned int uX, unsigned int uY)
{
    __int64 uCurTicks = Asura_Timers::GetCurTicks();
    __int64 uTicksSinceLastTime = uCurTicks - g_uTicksLastTime;
    g_uTicksLastTime = uCurTicks;

    if (s_bPaused) {
        return;
    }

    if (!s_bBarsEnabled && !s_bLogEnabled && !s_bTextEnabled && !s_bFPSEnabled) {
        return;
    }

    Asura_Render::FlushDisplay();














    ASURA_ASSERT(g_auTimerTicks[ ASURA_CPU_PROFILE__TOTALFRAME], "didn't set total frame?");
    ASURA_ASSERT(g_uInProfileDepth==0, "Expecting all timers to have been stopped");

    float fStart = Asura_Timers::GetTimeInFrame();
    float fTotalTime = Asura_Timers::TicksToSeconds(uTicksSinceLastTime);
    s_fLastFrameTotalTime = fTotalTime;

    Asura_Render::Overlay.TextureIndex = -1;
    Asura_Render::Overlay.TranslucencyMode = ASURA_TRANSLUCENCY_OFF;

    float fRunningTotalTime = 0.0f;

    g_auTimerTicks[77] += uTicksSinceLastTime - g_auTimerTicks[ASURA_CPU_PROFILE__TOTALFRAME];

    if (s_bBarsEnabled || s_bLogEnabled || s_bTextEnabled) {
        for (int i = 1; i < ASURA_CPU_PROFILE__MAX_TIMERS; i++) {
            fRunningTotalTime += Asura_Timers::TicksToSeconds(g_auTimerTicks[i]);
        }
    }

    if (s_bBarsEnabled) {
        static Asura_Profiling_BarRenderer_Data xData;
        xData.SetUseDefaultBackgroundColours();
        xData.SetBarColours(&g_auProfileColours[1], ASURA_CPU_PROFILE__MAX_TIMERS - 1, g_auProfileColours[0]);
        xData.SetYOffset(s_fScaledYOffset / fY_OFFSET_SCALE);

        float afTimers[ASURA_CPU_PROFILE__MAX_TIMERS];
        for (unsigned int u = 0; u < ASURA_CPU_PROFILE__MAX_TIMERS; u++) {
            afTimers[u] = Asura_Timers::TicksToSeconds(g_auTimerTicks[u]);
        }
        xData.SetNewFrameData(fTotalTime, &afTimers[1], ASURA_CPU_PROFILE__MAX_TIMERS - 1);
        Asura_Profiling_BarRenderer::Render(xData);
    }

    if (s_bFPSEnabled) {
        const float fFPS = s_bFPSSmoothed ? Asura_Timers::GetSmoothedFrameRate() : Asura_Timers::GetFrameRate();
        const float fMaxFPS = Asura_Timers::GetMaxFrameRate();
        const int iFormat = 0;
        if (fMaxFPS > 0.0f) {
            const float fTwoThirdsMaxFPS = fMaxFPS * 0.666f;
            const float fHalfMaxFPS = fMaxFPS * 0.5f;
            const float fOneThirdMaxFPS = fMaxFPS * 0.333f;
            const unsigned int uColour = (fFPS >= fTwoThirdsMaxFPS) ? 0xFFFFFFFF : ((fFPS >= fHalfMaxFPS) ? 0xFFFFFF00 : ((fFPS >= fOneThirdMaxFPS) ? 0xFFFF8000 : 0xFFFF0000));
            Asura_DebugText::AddDefaultTextBlock(uColour, iFormat, "FPS: %.1f (Max: %.1f)", fFPS, fMaxFPS);
        } else {
            Asura_DebugText::AddDefaultTextBlock(0xFFFFFFFF, iFormat, "FPS: %.1f", fFPS);
        }
    }

    bool bDoLogfileOutput = false;
    if (s_bLogEnabled) {
        if (++g_uLogFileFrameCount > s_uFramesPerLogEntry) {
            g_uLogFileFrameCount = 0;
            bDoLogfileOutput = true;
        }
    }

    if (s_bTextEnabled || s_bLogEnabled) {
        const float fServerTime = Asura_Timers::GetServerAbsoluteTime();
        for (int iSortItr = 1; iSortItr < ASURA_CPU_PROFILE__MAX_TIMERS; iSortItr++) {
            float fTime = Asura_Timers::TicksToSeconds(g_auTimerTicks[iSortItr]);
            g_afRecentAvgTime[iSortItr] = Asura_Maths::Lerp(g_afRecentAvgTime[iSortItr], fTime, 0.1f);
            if ((s_fCPUProfileHistoryTime > 0.0f && (fServerTime - g_afRecentMaxTimeStamp[iSortItr]) > s_fCPUProfileHistoryTime) || fTime > g_afRecentMaxTime[iSortItr]) {
                g_afRecentMaxTime[iSortItr] = fTime;
                g_afRecentMaxTimeStamp[iSortItr] = fServerTime;
            }
        }

        const float fUnprofiledTime = fTotalTime - fRunningTotalTime;
        g_fRecentAvgUnprofiledTime = Asura_Maths::Lerp(g_fRecentAvgUnprofiledTime, fUnprofiledTime, 0.1f);
        if ((s_fCPUProfileHistoryTime > 0.0f && (fServerTime - g_fRecentMaxUnprofiledTimeStamp) > s_fCPUProfileHistoryTime) || fUnprofiledTime > g_fRecentMaxUnprofiledTime) {
            g_fRecentMaxUnprofiledTime = fUnprofiledTime;
            g_fRecentMaxUnprofiledTimeStamp = fServerTime;
        }

        if ((s_fCPUProfileHistoryTime > 0.0f && (fServerTime - g_afRecentMaxTime[0]) > s_fCPUProfileHistoryTime) || fUnprofiledTime > g_afRecentMaxTime[0]) {
            g_afRecentMaxTime[0] = fTotalTime;
            g_afRecentMaxTimeStamp[0] = fServerTime;
        }
        g_afRecentAvgTime[0] = Asura_Maths::Lerp(g_afRecentAvgTime[0], fTotalTime, 0.1f);

        unsigned int uNumRendered = 0;

        if (s_bTextEnabled) {
            Asura_DebugText::AddTextBlock(uX - 1, uY - 1, 0xFFFFFFFF, 0, "Idx Frame%% Rcnt Avg (Rcnt Max) Name");
        }

        if (s_bLogEnabled && !g_bLogHeaderWritten) {
            g_bLogHeaderWritten = true;
            __Asura_LogfileOutput(g_szLogfilename, "Frame#, ");
            for (int iSortItr = 0; iSortItr < ASURA_CPU_PROFILE__MAX_TIMERS; iSortItr++) {
                __Asura_LogfileOutput(g_szLogfilename, "%d - %s, ", iSortItr, g_aszProfileNames[iSortItr] ? g_aszProfileNames[iSortItr] : "Unknown");
            }
            __Asura_LogfileOutput(g_szLogfilename, "%d - %s, Cam Pos x, Cam Pos y, Cam Pos z, Cam Fwd x, Cam Fwd y, Cam Fwd z\n", ASURA_CPU_PROFILE__MAX_TIMERS, "Unprofiled");
        }

        if (bDoLogfileOutput) {
            __Asura_LogfileOutput(g_szLogfilename, "%d, ", Asura_Timers::GetFrameNumber());
        }

        SortedTimer axSortedTimer[ASURA_CPU_PROFILE__MAX_TIMERS];
        if (s_bSortTextByRecentAvgTime || s_bSortTextByRecentMaxTime) {
            for (int iSortItr = 1; iSortItr < ASURA_CPU_PROFILE__MAX_TIMERS; iSortItr++) {
                axSortedTimer[iSortItr].m_iIdx = iSortItr;
                axSortedTimer[iSortItr].m_fMaxTime = g_afRecentMaxTime[iSortItr];
                axSortedTimer[iSortItr].m_fAvgTime = g_afRecentAvgTime[iSortItr];
            }
            if (s_bSortTextByRecentAvgTime) {
                Asura_SortAndSearch::Qsort(&axSortedTimer[1], ASURA_CPU_PROFILE__MAX_TIMERS - 1, sizeof(SortedTimer), SortedTimer::CompareAvg);
            } else if (s_bSortTextByRecentMaxTime) {
                Asura_SortAndSearch::Qsort(&axSortedTimer[1], ASURA_CPU_PROFILE__MAX_TIMERS - 1, sizeof(SortedTimer), SortedTimer::CompareMax);
            }
        }

        if (bDoLogfileOutput) {
            __Asura_LogfileOutput(g_szLogfilename, "%d, ", Asura_Maths::FloatToInt(g_afRecentAvgTime[0] * 1000000.0f));
        }

        for (int iTimerItr = 1; iTimerItr < ASURA_CPU_PROFILE__MAX_TIMERS; iTimerItr++) {
            int iCurrentTimer = iTimerItr;
            if (bDoLogfileOutput) {
                __Asura_LogfileOutput(g_szLogfilename, "%d, ", Asura_Maths::FloatToInt(g_afRecentAvgTime[iCurrentTimer] * 1000000.0f));
            }
            if (s_bTextEnabled) {
                if (s_bSortTextByRecentMaxTime || s_bSortTextByRecentMaxTime) {
                    iCurrentTimer = axSortedTimer[iTimerItr].m_iIdx;
                }
                float fTime = Asura_Timers::TicksToSeconds(g_auTimerTicks[iCurrentTimer]);
                if (fTime > fMinTimeInSeconds || g_afRecentMaxTime[iCurrentTimer] > fMinTimeInSeconds) {



















































                    ASURA_ASSERT(fTime < fTotalTime, "timed event took longer than entire frame?");
                    const char *szName = g_aszProfileNames[iCurrentTimer] ? g_aszProfileNames[iCurrentTimer] : "???";
                    Asura_DebugText::AddTextBlock(uX, uY + uNumRendered, 0xFFFFFFFF, 0, "%2d %5.02f%% %5d us (%5d us) %s",
                        iCurrentTimer,
                        Asura_Maths::FtoD(100.0f * fTime / fTotalTime),
                        Asura_Maths::Min<int>(99999, Asura_Maths::FloatToInt(g_afRecentAvgTime[iCurrentTimer] * 1000000.0f)),
                        Asura_Maths::Min<int>(99999, Asura_Maths::FloatToInt(g_afRecentMaxTime[iCurrentTimer] * 1000000.0f)),
                        szName);
                    float fX = (uX - 1) * 10.0f;
                    float fY = 1.0f + (uY + uNumRendered) * 14.0f;
                    float fW = 8.0f;
                    float fH = 12.0f;
                    Asura_Render::Overlay.SetRectXY(fX, fY, fW, fH);
                    Asura_Render::Overlay.Colour = g_auProfileColours[iCurrentTimer];
                    Asura_Render::Overlay.Render(true);
                    uNumRendered++;
                }
            }
        }

        if (s_bTextEnabled) {
            float fX = (uX - 1) * 10.0f;
            float fY = 1.0f + (uY + uNumRendered) * 14.0f;
            float fW = 8.0f;
            float fH = 12.0f;
            Asura_Render::Overlay.SetRectXY(fX, fY, fW, fH);
            Asura_Render::Overlay.Colour = g_auProfileColours[0];
            Asura_Render::Overlay.Render(true);
            Asura_DebugText::AddTextBlock(uX, uY + uNumRendered, 0xFFFFFFFF, 0, "   %5.02f%% %5d us (%5d us) unprofiled",
                Asura_Maths::FtoD(100.0f * fUnprofiledTime / fTotalTime),
                Asura_Maths::Min<int>(99999, Asura_Maths::FloatToInt(g_fRecentAvgUnprofiledTime * 1000000.0f)),
                Asura_Maths::Min<int>(99999, Asura_Maths::FloatToInt(g_fRecentMaxUnprofiledTime * 1000000.0f)));
            Asura_DebugText::AddTextBlock(uX, uY + uNumRendered + 1, 0xFFFFFFFF, 0, "rendering this lot: (%d us)",
                Asura_Maths::FloatToInt((Asura_Timers::GetTimeInFrame() - fStart) * 1000000.0f));
        }

        if (bDoLogfileOutput) {
            __Asura_LogfileOutput(g_szLogfilename, "%d\n", Asura_Maths::FloatToInt(g_fRecentAvgUnprofiledTime * 1000000.0f));
        }
    }

    Asura_Render::FlushDisplay();
}

// match: 0x00D53190
// Asura_CPUProfile_Renderer::ClearValues
















































void Asura_CPUProfile_Renderer::ClearValues()
{
    if (s_bPaused) {
        return;
    }

    for (int i = 0; i < ASURA_CPU_PROFILE__MAX_TIMERS; i++) {
        g_auTimerTicks[i] = 0;
    }

    ASURA_ASSERT(g_uInProfileDepth==0, "Expecting all timers to have been stopped");
    g_uInProfileDepth = 0;
}
// match: 0x00D53290
// Asura_CPUProfile_Renderer::SetPaused
void Asura_CPUProfile_Renderer::SetPaused(bool bPaused)
{
    ASURA_ASSERT(bPaused != s_bPaused, "unmatched pause/unpause calls?");
    s_bPaused = bPaused;
}

// match: 0x00D53340
// Asura_CPUProfile_Renderer::Reset
void Asura_CPUProfile_Renderer::Reset()
{
    for (int iProfileType = 0; iProfileType < ASURA_CPU_PROFILE__MAX_TIMERS; iProfileType++) {
        g_aszProfileNames[iProfileType] = NULL;
    }
}

// match: 0x00D533A0
// Asura_CPUProfile_Renderer::SortedTimer::CompareAvg
int Asura_CPUProfile_Renderer::SortedTimer::CompareAvg(const void *pData1, const void *pData2)
{
    const SortedTimer *pxST1 = static_cast<const SortedTimer *>(pData1);
    const SortedTimer *pxST2 = static_cast<const SortedTimer *>(pData2);

    if (pxST1->m_fAvgTime > pxST2->m_fAvgTime) {
        return -1;
    }
    if (pxST2->m_fAvgTime > pxST1->m_fAvgTime) {
        return 1;
    } else {
        return 0;
    }
}

// match: 0x00D53420
// Asura_CPUProfile_Renderer::SortedTimer::CompareMax
int Asura_CPUProfile_Renderer::SortedTimer::CompareMax(const void *pData1, const void *pData2)
{
    const SortedTimer *pxST1 = static_cast<const SortedTimer *>(pData1);
    const SortedTimer *pxST2 = static_cast<const SortedTimer *>(pData2);

    if (pxST1->m_fMaxTime > pxST2->m_fMaxTime) {
        return -1;
    }
    if (pxST2->m_fMaxTime > pxST1->m_fMaxTime) {
        return 1;
    } else {
        return 0;
    }
}

// match: 0x00D534A0
// Asura_CPUProfile_Scoped_Pause::Asura_CPUProfile_Scoped_Pause
Asura_CPUProfile_Scoped_Pause::Asura_CPUProfile_Scoped_Pause()
{
    if (Asura_Core::IsMainThread()) {
        m_bWasPaused = Asura_CPUProfile_Renderer::IsPaused();
        if (!m_bWasPaused) {
            Asura_CPUProfile_Renderer::SetPaused(true);
        }
    }
}

// match: 0x00D53560
// Asura_CPUProfile_Scoped_Pause::~Asura_CPUProfile_Scoped_Pause
Asura_CPUProfile_Scoped_Pause::~Asura_CPUProfile_Scoped_Pause()
{
    if (Asura_Core::IsMainThread() && !m_bWasPaused) {
        Asura_CPUProfile_Renderer::SetPaused(false);
    }
}
