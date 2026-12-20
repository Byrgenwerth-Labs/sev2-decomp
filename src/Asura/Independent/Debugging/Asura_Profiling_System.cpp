#include "Debugging/Asura_Profiling_System.h"
#include "Core/Asura_Timers.h"

#define ASURA_PROFILING_MAX_TIMERS 64

// data: 0x01B9FB30
Asura_Profiling_System::Timer Asura_Profiling_System::s_axTimers[ASURA_PROFILING_MAX_TIMERS];

// data: 0x01BA0330
static __int64 g_axStartTimes[ASURA_PROFILING_MAX_TIMERS];






















// match: 0x00D65250
void Asura_Profiling_System::Timer::Reset()
{
    m_xTotalDuration = 0;
    m_xMinDuration = 1000000;
    m_xMaxDuration = 0;
    m_uTriggerCount = 0;
    m_ucTiming = 0;
    m_ucInUse = 0;
}













// match: 0x00D65300
void Asura_Profiling_System::Initialise()
{
    for (int i = 0; i < ASURA_PROFILING_MAX_TIMERS; i++) {
        s_axTimers[i].m_ucInUse = 0;
    }
}

// match: 0x00D65370
int Asura_Profiling_System::CreateTimer()
{

    for (int i = 0; i < ASURA_PROFILING_MAX_TIMERS; i++) {

        if (s_axTimers[i].m_ucInUse == 0) {

            s_axTimers[i].Reset();
            s_axTimers[i].m_ucInUse = 1;
            return i;
        }
    }

    ASURA_ASSERT(false, "Asura_Profiling_System - run out of timers");
    return -1;
}

// match: 0x00D65490
void Asura_Profiling_System::DestroyTimer(const int iTimerHandle) {
    ASURA_ASSERT(( s_axTimers[ iTimerHandle ].m_ucInUse == 1 ), "Asura_Profiling_System - accessing unused timer");

    s_axTimers[iTimerHandle].m_ucInUse = 0;
}

// match: 0x00D65570
void Asura_Profiling_System::ResetTimer(const int iTimerHandle) {
    ASURA_ASSERT(( s_axTimers[ iTimerHandle ].m_ucInUse == 1 ), "Asura_Profiling_System - accessing unused timer");

    s_axTimers[iTimerHandle].Reset();
    s_axTimers[iTimerHandle].m_ucInUse = 1;
}

// match: 0x00D65660
void Asura_Profiling_System::StartTiming(const int iTimerHandle) {
    ASURA_ASSERT(( s_axTimers[ iTimerHandle ].m_ucInUse == 1 ), "Asura_Profiling_System - accessing unused timer");

    if ((s_axTimers[iTimerHandle].m_ucInUse == 1) && (s_axTimers[iTimerHandle].m_ucTiming == 0)) {

        s_axTimers[iTimerHandle].m_ucTiming = 1;

        g_axStartTimes[iTimerHandle] = Asura_Timers::GetCurTicks();
    }
}

// match: 0x00D65790
__int64 Asura_Profiling_System::StopTiming(const int iTimerHandle)
{
    if ((s_axTimers[iTimerHandle].m_ucInUse == 1) && (s_axTimers[iTimerHandle].m_ucTiming == 1)) {

        const __int64 xTicks = Asura_Timers::GetElapsedTicks(g_axStartTimes[iTimerHandle]);

        if (xTicks < s_axTimers[iTimerHandle].m_xMinDuration) {

            s_axTimers[iTimerHandle].m_xMinDuration = xTicks;
        }

        if (xTicks > s_axTimers[iTimerHandle].m_xMaxDuration) {

            s_axTimers[iTimerHandle].m_xMaxDuration = xTicks;
        }

        s_axTimers[iTimerHandle].m_xTotalDuration += xTicks;
        s_axTimers[iTimerHandle].m_uTriggerCount++;
        s_axTimers[iTimerHandle].m_ucTiming = 0;

        return xTicks;
    } else {

        return 0;
    }
}

// match: 0x00D659E0
float Asura_Profiling_System::GetMinDuration(const int iTimerHandle)
{
    if (s_axTimers[iTimerHandle].m_uTriggerCount > 0) {
        return Asura_Timers::TicksToSeconds(s_axTimers[iTimerHandle].m_xMinDuration);
    } else {
        return LargeFloat;
    }
}

// match: 0x00D65A60
float Asura_Profiling_System::GetMaxDuration(const int iTimerHandle)
{
    if (s_axTimers[iTimerHandle].m_uTriggerCount > 0) {
        return Asura_Timers::TicksToSeconds(s_axTimers[iTimerHandle].m_xMaxDuration);
    } else {
        return 0.0f;
    }
}

// match: 0x00D65AE0
float Asura_Profiling_System::GetAverageDuration(const int iTimerHandle)
{
    if (s_axTimers[iTimerHandle].m_uTriggerCount > 0) {
        return Asura_Timers::TicksToSeconds(s_axTimers[iTimerHandle].m_xTotalDuration) / s_axTimers[iTimerHandle].m_uTriggerCount;
    } else {
        return 0.0f;
    }
}

// match: 0x00D65B90
unsigned int Asura_Profiling_System::GetTriggerCount(const int iTimerHandle)
{
    return s_axTimers[iTimerHandle].m_uTriggerCount;
}

// match: 0x00D65BD0
float Asura_Profiling_System::GetTotalDuration(const int iTimerHandle)
{
    return Asura_Timers::TicksToSeconds(s_axTimers[iTimerHandle].m_xTotalDuration);
}
