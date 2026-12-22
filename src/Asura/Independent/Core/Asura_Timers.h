#pragma once

#include "Core/Asura_Platform_Timers.h"

class Asura_Timers {
public:
    static void Initialise();
    static void Reset();
    static void Shutdown();
    static void HandlePrimaryTimer();
















    // match: 0x00BD85B0
    static float GetFrameRate()
    {
        return s_fFrameRate;
    }

    // match: 0x00D52FB0
    // Asura_Timers::GetSmoothedFrameRate
    static float GetSmoothedFrameRate() { return s_fSmoothedFrameRate; }
    // match: 0x00C13420
    static float GetFrameTime()
    {
        return s_fFrameTime;
    }
    static float GetTimeInFrame();
    static float GetTimeInFrame_Uncapped();



    // match: 0x00B378C0
    static float GetGameTimeSlice()
    {
        return s_fGameTime;
    }
    static float GetPreviousFrameTime();





    // match: 0x00C9D340
    static float GetLocalUnscaledTime()
    {
        return s_fLocalUnscaledTime;
    }

    // match: 0x00C9D380
    static float GetLocalScaledTime()
    {
        return s_fLocalScaledTime;
    }
    static void SetGameTimeScale(float);





    // match: 0x00BDB020
    // Asura_Timers::GetGameTimeScale
    static float GetGameTimeScale()
    {
        return s_bSystemPause ? 0.0f : s_fGameTimeScale;
    }
    // match: 0x00B71FA0
    static unsigned int GetFrameNumber()
    {
        return s_uFrameNumber;
    }


    // match: 0x00D52FF0
    // Asura_Timers::GetServerAbsoluteTime
    static float GetServerAbsoluteTime()
    {
        return s_fServerAbsoluteTime;
    }

    // match: 0x0107AA80
    static float GetGlobalGameTime()
    {
        return GetServerAbsoluteTime();
    }






    static void UpdateServerAbsoluteTime(float, float, bool);
    static void NeedToResyncServerAbsoluteTime();
    static bool HasServerAbsoluteTimeBeenSynchronised();















    // match: 0x00CF8310
    // Asura_Timers::GetMSecsSinceStart
    static unsigned int GetMSecsSinceStart() { return s_uMilliSecondsSinceStart; }
    static unsigned int GetMSecsSinceStart_Continuous();
    static void SetFixedFrameRate(float);
    static void SetFixedFrameTime(float);
    static float GetFixedFrameRate();
    static float GetFixedFrameTime();


































    // match: 0x01188B30
    static float GetActualFrameRate()
    {
        return s_fActualFrameRate;
    }
    // match: 0x01188B70
    static float GetActualFrameTime()
    {
        return s_fActualFrameTime;
    }


    // match: 0x013E88C0
    static void SetMaxFrameRate(float fMaxFrameRate) { s_fMaxFrameRate = fMaxFrameRate; }
    // match: 0x00D53030
    // Asura_Timers::GetMaxFrameRate
    static float GetMaxFrameRate() { return s_fMaxFrameRate; }
    static float GetEffectiveMinFrameTime();





    // match: 0x00D516C0
    // Asura_Timers::GetCurTicks
    static __int64 GetCurTicks()
    {
        return Platform_GetCurTicks();
    }
    // match: 0x00D65980
    static __int64 GetElapsedTicks(__int64 xStartTicks)
    {
        return Platform_GetElapsedTicks(xStartTicks);
    }
    // match: 0x00D53070
    // Asura_Timers::TicksToSeconds
    static float TicksToSeconds(__int64 uTicks)
    {
        return Platform_TicksToSeconds(uTicks);
    }
    // match: 0x00FBD7B0
    static __int64 SecondsToTicks(float fSeconds)
    {
        return Platform_SecondsToTicks(fSeconds);
    }
    static void SetSystemPause(bool);
    // match: 0x01188690
    static bool GetSystemPause() { return s_bSystemPause; }

private:
    static void Platform_Initialise();
    static void Platform_Reset();
    static void Platform_Shutdown();
    static void Platform_Update();
    static unsigned int Platform_GetTicksThisFrame();
    static unsigned int Platform_GetTicksInFrame();
    static float Platform_GetTickFrequency();
    static float Platform_GetDefaultFrameRate();
    static __int64 Platform_GetCurTicks();
    static __int64 Platform_GetElapsedTicks(__int64);
    static float Platform_TicksToSeconds(__int64);
    static __int64 Platform_SecondsToTicks(float);

    static float s_fPreviousFrameTime;
    static float s_fFrameTime;
    static float s_fFrameRate;
    static float s_fSmoothedFrameRate;
    static float s_fGameTime;
    static float s_fLocalUnscaledTime;
    static float s_fLocalScaledTime;
    static float s_fGameTimeScale;
    static float s_fTickFrequency;
    static float s_fFixedFrameRate;
    static float s_fFixedFrameTime;
    static float s_fActualFrameRate;
    static float s_fActualFrameTime;
    static float s_fMaxFrameRate;
    static unsigned int s_uFrameNumber;
    static float s_fTicksPerMilliSecond;
    static float s_fTicksPerMicroSecond;
    static unsigned int s_uMilliSecondsSinceStart;
    static unsigned int s_uMicroSecondsRemainder;
    static float s_fServerAbsoluteTime;
    static bool s_bSystemPause;
};
