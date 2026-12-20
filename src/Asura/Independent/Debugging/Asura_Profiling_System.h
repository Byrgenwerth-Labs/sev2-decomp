#pragma once

class Asura_Profiling_System {
public:
    static void Initialise();
    static int CreateTimer();
    static void DestroyTimer(const int iTimerHandle);
    static void ResetTimer(const int iTimerHandle);
    static void StartTiming(const int iTimerHandle);
    static __int64 StopTiming(const int iTimerHandle);
    static float GetMinDuration(const int iTimerHandle);
    static float GetMaxDuration(const int iTimerHandle);
    static float GetAverageDuration(const int iTimerHandle);
    static unsigned int GetTriggerCount(const int iTimerHandle);
    static float GetTotalDuration(const int iTimerHandle);

    struct Timer {
        __int64 m_xTotalDuration;
        __int64 m_xMinDuration;
        __int64 m_xMaxDuration;
        unsigned int m_uTriggerCount;
        unsigned char m_ucInUse : 1;
        unsigned char m_ucTiming : 1;
        void Reset();
    };

private:
    static Timer s_axTimers[64];
};
