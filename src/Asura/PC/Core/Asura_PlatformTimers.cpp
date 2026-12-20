#include <mmsystem.h>

#include "Core/Asura_Timers.h"
#include "Core/Asura_Windows.h"
#include "Core/Asura_Maths.h"

// data: 0x019BD1C8
static const float fREMOTE_DESKTOP_MIN_FRAME_TIME = 0.05f;

// data: 0x01E5F830
static LARGE_INTEGER g_xLastTickCount;
// data: 0x01E5F838
static LARGE_INTEGER g_xFrequency;
// data: 0x01E5F840
static float g_fFrequency;
// data: 0x01E5F844
static HANDLE g_pTimer;

class Asura_PC_Timers_Data {
public:
    Asura_PC_Timers_Data();
};
























// data: 0x01E5F850
static Asura_PC_Timers_Data g_xPCTimerData;
// match: 0x013EEC20
// Asura_PC_Timers_Data::Asura_PC_Timers_Data
Asura_PC_Timers_Data::Asura_PC_Timers_Data()
{



    BOOL bQPFError = QueryPerformanceFrequency(&g_xFrequency);
    ASURA_ASSERT(0 != bQPFError, "Error Initialising Query Performance Counter");

    g_fFrequency = static_cast<float>(g_xFrequency.QuadPart);
    ASURA_ASSERT(0.0f != g_fFrequency, "Error Initialising Asura_Timers, frequency is 0");

    g_pTimer = CreateWaitableTimerA(NULL, TRUE, NULL);
    ASURA_ASSERTF(g_pTimer, "CreateWaitableTimer failed (%d)\n", GetLastError());
}

// match: 0x013EEE10
// Asura_Timers::Platform_Initialise
void Asura_Timers::Platform_Initialise() { timeBeginPeriod(1); }

// match: 0x013EEE70
// Asura_Timers::Platform_Reset
void Asura_Timers::Platform_Reset() { QueryPerformanceCounter(&g_xLastTickCount); }

// match: 0x013EEED0
// Asura_Timers::Platform_Shutdown
void Asura_Timers::Platform_Shutdown() { timeEndPeriod(1); }







// match: 0x013EEF30
// Asura_Timers::Platform_Update
void Asura_Timers::Platform_Update()
{
    float fEffectiveMinFrameTime = GetEffectiveMinFrameTime();


    if (Asura_Windows::IsRunningUnderRemoteDesktop()) {





        fEffectiveMinFrameTime = Asura_Maths::Max(fEffectiveMinFrameTime, fREMOTE_DESKTOP_MIN_FRAME_TIME);
    }



    if (fEffectiveMinFrameTime > 0.0f) {

        const __int64 iMinFrameTicks = static_cast<__int64>(g_fFrequency * fEffectiveMinFrameTime);
        const __int64 iTargetTicks = g_xLastTickCount.QuadPart + iMinFrameTicks;




        LARGE_INTEGER xTime;
        if (QueryPerformanceCounter(&xTime) && xTime.QuadPart < iTargetTicks) {


            LARGE_INTEGER liDueTime;
            liDueTime.QuadPart = -static_cast<__int64>((iTargetTicks - xTime.QuadPart) * (10000000.0f / g_fFrequency));









            liDueTime.QuadPart += 10000;





            if (liDueTime.QuadPart < 0) {
                if (SetWaitableTimer(g_pTimer, &liDueTime, 0, NULL, NULL, 0)) {

                    if (WaitForSingleObject(g_pTimer, INFINITE) != WAIT_OBJECT_0) {
                        ASURA_ASSERTF(false, "WaitForSingleObject failed (%d)\n", GetLastError());
                    }
                } else {


                    ASURA_ASSERT(false, "SetWaitableTimer() failed");
                }
            }
        }
    }
}

// match: 0x013EF280
// Asura_Timers::Platform_GetTicksThisFrame
unsigned int Asura_Timers::Platform_GetTicksThisFrame()
{
    LARGE_INTEGER xNewTickCount;
    QueryPerformanceCounter(&xNewTickCount);
    unsigned int uTicksThisFrame = static_cast<unsigned int>(xNewTickCount.QuadPart - g_xLastTickCount.QuadPart);
    g_xLastTickCount = xNewTickCount;
    return uTicksThisFrame;
}

// match: 0x013EF350
// Asura_Timers::Platform_GetTicksInFrame
unsigned int Asura_Timers::Platform_GetTicksInFrame()
{
    LARGE_INTEGER xNewTickCount;
    QueryPerformanceCounter(&xNewTickCount);
    return static_cast<unsigned int>(xNewTickCount.QuadPart - g_xLastTickCount.QuadPart);
}
// match: 0x013EF400
// Asura_Timers::Platform_GetTickFrequency
float Asura_Timers::Platform_GetTickFrequency()
{
    ASURA_ASSERT(0.0f != g_fFrequency, "Asura_Timers not setup yet");
    return g_fFrequency;
}

// match: 0x013EF4C0
// Asura_Timers::Platform_GetDefaultFrameRate
float Asura_Timers::Platform_GetDefaultFrameRate() { return 60.0f; }
// match: 0x013EF500
// Asura_Timers::Platform_GetCurTicks
__int64 Asura_Timers::Platform_GetCurTicks()
{
    LARGE_INTEGER xNewTickCount;
    QueryPerformanceCounter(&xNewTickCount);
    return xNewTickCount.QuadPart;
}
// match: 0x013EF5A0
// Asura_Timers::Platform_GetElapsedTicks
__int64 Asura_Timers::Platform_GetElapsedTicks(__int64 xStartTicks)
{
    LARGE_INTEGER xNewTickCount;
    QueryPerformanceCounter(&xNewTickCount);
    return xNewTickCount.QuadPart - xStartTicks;
}
// match: 0x013EF650
// Asura_Timers::Platform_TicksToSeconds
float Asura_Timers::Platform_TicksToSeconds(__int64 xTicks)
{
    ASURA_ASSERT(0.0f != g_fFrequency, "Asura_Timers not setup yet");
    return xTicks / g_fFrequency;
}
// match: 0x013EF710
__int64 Asura_Timers::Platform_SecondsToTicks(float fSeconds)
{
    ASURA_ASSERT(0.0f != g_fFrequency, "Asura_Timers not setup yet");
    return static_cast<__int64>(fSeconds * g_fFrequency);
}
