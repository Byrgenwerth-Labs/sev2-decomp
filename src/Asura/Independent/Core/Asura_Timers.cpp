#include "Core/Asura_Timers.h"
#include "Core/Asura_Multithread.h"
#include "Debugging/Asura_CPUProfile_Renderer.h"
#include "Debugging/Asura_Logfile.h"
#include "Interface/Asura_CommandConsole.h"

// guess: the reciprocal names and table lengths give the two sample counts.
#define NUM_FRAME_RATE_ENTRIES 10
#define ASURA_NUM_GLOBAL_TIME_ENTRIES 30

// data: 0x0193A5F8
const float ONE_OVER_NUM_FRAME_RATE_ENTRIES = 1.0f / NUM_FRAME_RATE_ENTRIES;
// data: 0x0193A5FC
const float ASURA_ONE_OVER_NUM_GLOBAL_TIME_ENTRIES = 1.0f / ASURA_NUM_GLOBAL_TIME_ENTRIES;
// data: 0x01B9A320
static float g_afFPSTable[NUM_FRAME_RATE_ENTRIES];
// data: 0x01B9A3A0
static unsigned int g_uCurFPSTableEntry;
// data: 0x01B9A2A8
static float g_afGlobalTimeTable[ASURA_NUM_GLOBAL_TIME_ENTRIES];
// data: 0x01B9A3A4
static unsigned int g_uCurGlobalTimeEntry;
// data: 0x01B9A3A8
static float g_fGlobalTimeSyncOffset;
// data: 0x01B9A396
static bool g_bGlobalTimeHasBeenSynchronised;
// data: 0x01B9A39C
static float g_fFixedGameTime;

// data: 0x01B9A390
float Asura_Timers::s_fFrameRate;
// data: 0x01B9A38C
float Asura_Timers::s_fSmoothedFrameRate;
// data: 0x01B9A388
float Asura_Timers::s_fFrameTime;
// data: 0x01B9A384
float Asura_Timers::s_fGameTime;
// data: 0x01B9A380
float Asura_Timers::s_fPreviousFrameTime;
// data: 0x01B9A37C
float Asura_Timers::s_fLocalUnscaledTime;
// data: 0x01B9A378
float Asura_Timers::s_fLocalScaledTime;
// data: 0x01B9A374
float Asura_Timers::s_fGameTimeScale;
// data: 0x01B9A370
unsigned int Asura_Timers::s_uFrameNumber;
// data: 0x01B9A36C
float Asura_Timers::s_fServerAbsoluteTime;
// data: 0x01B9A368
unsigned int Asura_Timers::s_uMilliSecondsSinceStart;
// data: 0x01B9A364
float Asura_Timers::s_fFixedFrameRate;
// data: 0x01B9A360
float Asura_Timers::s_fFixedFrameTime;
// data: 0x01B9A35C
float Asura_Timers::s_fActualFrameRate;
// data: 0x01B9A358
float Asura_Timers::s_fActualFrameTime;
// data: 0x01B9A354
float Asura_Timers::s_fTickFrequency;
// data: 0x01B9A350
unsigned int Asura_Timers::s_uMicroSecondsRemainder;
// data: 0x01B9A34C
float Asura_Timers::s_fTicksPerMilliSecond;
// data: 0x01B9A348
float Asura_Timers::s_fTicksPerMicroSecond;
// data: 0x01B9A395
bool Asura_Timers::s_bSystemPause;
// data: 0x01B9A398
float Asura_Timers::s_fMaxFrameRate;

// data: 0x01A2CF78
static float dbg_fMinFrameRate = 5.0f;
// data: 0x01A2CF7C
static float dbg_fMaxGlobalTimeChangeRatioBackwards = 0.99f;
// data: 0x01A2CF80
static float dbg_fMaxGlobalTimeChangeRatioForwards = 1.01f;
// data: 0x01A2CF84
static float dbg_fMinGlobalTimeAdjust = 0.01f;
// data: 0x01B9A394
static bool dbg_bPrintTimeSyncs;




























// match: 0x00CF7020
void Asura_Timers::Initialise()
{
    Platform_Initialise();

    s_uFrameNumber = 0;
    s_uMilliSecondsSinceStart = 0;

    Reset();



    Asura_CommandConsole::AddVar(L"TimeScale", &s_fGameTimeScale, 0.0f, 2.0f);
    Asura_CommandConsole::AddVar(L"MaxFrameRate", &s_fMaxFrameRate, 0.0f, 300.0f);


}

// match: 0x00CF70E0
void Asura_Timers::Reset()
{
    Platform_Reset();

    s_fTickFrequency = Platform_GetTickFrequency();
    s_fTicksPerMilliSecond = s_fTickFrequency * 0.001f;
    s_fTicksPerMicroSecond = s_fTickFrequency * 0.000001f;

    s_fFrameRate = Platform_GetDefaultFrameRate();
    s_fSmoothedFrameRate = s_fFrameRate;
    s_fFrameTime = 1.0f / s_fFrameRate;
    s_fPreviousFrameTime = s_fFrameTime;
    s_fLocalUnscaledTime = 0.0f;
    s_fLocalScaledTime = 0.0f;
    g_fFixedGameTime = 0.0f;
    s_fFixedFrameRate = 0.0f;
    s_fFixedFrameTime = 0.0f;
    s_fActualFrameRate = s_fFrameRate;
    s_fActualFrameTime = s_fFrameTime;





    for (unsigned int u = 0; u < NUM_FRAME_RATE_ENTRIES; ++u) {

        g_afFPSTable[u] = s_fFrameRate;
    }

    SetGameTimeScale(1.0f);

    s_fServerAbsoluteTime = 0.0f;


    g_fGlobalTimeSyncOffset = 0.0f;
    g_bGlobalTimeHasBeenSynchronised = false;
}

// match: 0x00CF72D0
void Asura_Timers::Shutdown()
{
    Platform_Shutdown();
}
// match: 0x00CF7320
void Asura_Timers::HandlePrimaryTimer()
{
    Platform_Update();





    ASURA_CPU_PROFILE_START(79, "Clamp Frame Rate");
    {
        const float fEffectiveMinFrameTime = GetEffectiveMinFrameTime();
        if (fEffectiveMinFrameTime > 0.0f) {

            while (GetTimeInFrame_Uncapped() < fEffectiveMinFrameTime) {

                Asura_Thread_System::YieldCurrentThread();
            }
        }
    }
    Asura_CPUProfile_Renderer::StopProfile(79);

    const unsigned int uTicksThisFrame = Platform_GetTicksThisFrame();
    const float fTicksThisFrame = float(uTicksThisFrame);
    {
        int iElapsedMillisecs = Asura_Maths::FloatToInt_Chop(fTicksThisFrame / s_fTicksPerMilliSecond);
        const int iElapsedMicrosecs = Asura_Maths::FloatToInt_Chop(fTicksThisFrame / s_fTicksPerMicroSecond);
        const int iRemainderedMicrosecs = Asura_Maths::ClampToRange(iElapsedMicrosecs - iElapsedMillisecs * 1000, 0, 999);
        s_uMicroSecondsRemainder += iRemainderedMicrosecs;
        if (s_uMicroSecondsRemainder >= 1000) {

            s_uMicroSecondsRemainder -= 1000;
            ++iElapsedMillisecs;
        }
        s_uMilliSecondsSinceStart += iElapsedMillisecs;
    }
    s_fPreviousFrameTime = s_fFrameTime;

    const float fUncappedFrameTime = fTicksThisFrame / s_fTickFrequency;



    if (uTicksThisFrame == 0) {

        s_fFrameRate = Platform_GetDefaultFrameRate();

    } else {

        s_fFrameRate = s_fTickFrequency / fTicksThisFrame;
    }

    if (s_fFrameRate < dbg_fMinFrameRate) {

        s_fFrameRate = dbg_fMinFrameRate;
    }

    s_fFrameTime = 1.0f / s_fFrameRate;



    if (s_fMaxFrameRate > 0.0f) {

        ASURA_ASSERT(int(s_fFrameRate) <= int(s_fMaxFrameRate), "Platform_Update() didn't clamp framerate");
    }

    s_fActualFrameRate = s_fFrameRate;
    s_fActualFrameTime = s_fFrameTime;


    s_fLocalUnscaledTime += s_fFrameTime;






    if (g_fFixedGameTime > 0.0f) {

        s_fGameTime = GetGameTimeScale() * g_fFixedGameTime;

    } else {

        s_fGameTime = GetGameTimeScale() * s_fFrameTime;
    }


    s_fLocalScaledTime += s_fGameTime;

    ++s_uFrameNumber;














    g_afFPSTable[g_uCurFPSTableEntry++] = s_fFrameRate;
    if (g_uCurFPSTableEntry == NUM_FRAME_RATE_ENTRIES) {

        g_uCurFPSTableEntry = 0;
    }
    float fFPSSum = 0.0f;
    for (unsigned int i = 0; i < NUM_FRAME_RATE_ENTRIES; ++i) {

        fFPSSum += g_afFPSTable[i];
    }
    s_fSmoothedFrameRate = fFPSSum * ONE_OVER_NUM_FRAME_RATE_ENTRIES;


    float fGlobalTimeIncrement = fUncappedFrameTime;


    if (g_bGlobalTimeHasBeenSynchronised) {





        for (unsigned int i = 0; i < ASURA_NUM_GLOBAL_TIME_ENTRIES; ++i) {

            g_afGlobalTimeTable[i] += fGlobalTimeIncrement;
        }



        if (g_fGlobalTimeSyncOffset > dbg_fMinGlobalTimeAdjust) {


            ASURA_ASSERT(dbg_fMaxGlobalTimeChangeRatioBackwards <= 1.0f, "time will go backwards");
            float fMaxAbsChange = s_fGameTime * dbg_fMaxGlobalTimeChangeRatioBackwards;
            if (fMaxAbsChange > g_fGlobalTimeSyncOffset) {

                fMaxAbsChange = g_fGlobalTimeSyncOffset;
            }
            fGlobalTimeIncrement -= fMaxAbsChange;
            g_fGlobalTimeSyncOffset -= fMaxAbsChange;

        } else if (g_fGlobalTimeSyncOffset < -dbg_fMinGlobalTimeAdjust) {


            float fMaxAbsChange = s_fGameTime * dbg_fMaxGlobalTimeChangeRatioForwards;
            if (fMaxAbsChange > -g_fGlobalTimeSyncOffset) {

                fMaxAbsChange = -g_fGlobalTimeSyncOffset;
            }
            fGlobalTimeIncrement += fMaxAbsChange;
            g_fGlobalTimeSyncOffset += fMaxAbsChange;
        }
    }


    s_fServerAbsoluteTime += fGlobalTimeIncrement;
}
// match: 0x00CF7A00
float Asura_Timers::GetTimeInFrame()
{
    const float fTicksThisFrame = float(Platform_GetTicksInFrame());

    float fTimeInframe = fTicksThisFrame / s_fTickFrequency;
    float fMaxFrameTime = 1.0f / dbg_fMinFrameRate;

    if (fTimeInframe > fMaxFrameTime) {

        return fMaxFrameTime;
    }

    return fTimeInframe;
}
// match: 0x00CF7AB0
float Asura_Timers::GetTimeInFrame_Uncapped()
{





    if (s_fTickFrequency <= 0.0f) {

        return 0.0f;
    }

    const float fTicksThisFrame = float(Platform_GetTicksInFrame());
    return fTicksThisFrame / s_fTickFrequency;
}
// match: 0x00CF7B40
void Asura_Timers::SetGameTimeScale(float fScale)
{

    if (fScale > 0.0f && fScale < 0.000001f) {

        ASURA_ASSERT(false, "SetGameTimeScale(float scale): fScale is too low. Setting to 0.");
        fScale = 0.0f;
    }
    s_fGameTimeScale = fScale;
}













// match: 0x00CF7C30
void Asura_Timers::UpdateServerAbsoluteTime(float fNewServerTime, float fCurrentLatency, bool bInstant)
{







    float fCurrentTimeOnServer = fNewServerTime;
    if (bInstant || !g_bGlobalTimeHasBeenSynchronised) {

        g_bGlobalTimeHasBeenSynchronised = true;
        s_fServerAbsoluteTime = fCurrentTimeOnServer;
        g_fGlobalTimeSyncOffset = 0.0f;


        for (unsigned int i = 0; i < ASURA_NUM_GLOBAL_TIME_ENTRIES; ++i) {

            g_afGlobalTimeTable[i] = fCurrentTimeOnServer;
        }

    } else {


        g_afGlobalTimeTable[g_uCurGlobalTimeEntry++] = fCurrentTimeOnServer;
        if (g_uCurGlobalTimeEntry == ASURA_NUM_GLOBAL_TIME_ENTRIES) {

            g_uCurGlobalTimeEntry = 0;
        }


        float fTimeSum = 0.0f;
        float fMinTimeEstimate = LargeFloat;
        float fMaxTimeEstimate = 0.0f;
        for (unsigned int i = 0; i < ASURA_NUM_GLOBAL_TIME_ENTRIES; ++i) {

            fTimeSum += g_afGlobalTimeTable[i];
            fMinTimeEstimate = Asura_Maths::Min(g_afGlobalTimeTable[i], fMinTimeEstimate);
            fMaxTimeEstimate = Asura_Maths::Max(g_afGlobalTimeTable[i], fMaxTimeEstimate);
        }
        float fMeanOfTimes = fTimeSum * ASURA_ONE_OVER_NUM_GLOBAL_TIME_ENTRIES;

        float fEstimatedTimeOnServer;


        const float fMaxDiff = Asura_Maths::Max(Asura_Maths::Abs(fMinTimeEstimate - fMeanOfTimes),
                                                Asura_Maths::Abs(fMaxTimeEstimate - fMeanOfTimes));
        if (fMaxDiff > 0.0f) {

            float fWeightSum = 0.0f;
            fTimeSum = 0.0f;
            for (unsigned int i = 0; i < ASURA_NUM_GLOBAL_TIME_ENTRIES; ++i) {

                const float fTime = g_afGlobalTimeTable[i];
                float fWeight = 1.0f - Asura_Maths::Abs(fTime - fMeanOfTimes) / fMaxDiff;
                fWeightSum += fWeight;
                fTimeSum += fTime * fWeight;
            }
            fEstimatedTimeOnServer = fTimeSum / fWeightSum;

        } else {

            fEstimatedTimeOnServer = fMeanOfTimes;
        }


        g_fGlobalTimeSyncOffset = s_fServerAbsoluteTime - fEstimatedTimeOnServer;

        if (Asura_Maths::Abs(g_fGlobalTimeSyncOffset) > 1.0f) {
            ASURA_OUTPUT_TO_DEBUGGER("WARNING: time diff from server = %.3f. latency %.3f.\n",
                                     Asura_Maths::FtoD(g_fGlobalTimeSyncOffset), Asura_Maths::FtoD(fCurrentLatency));

            if (Asura_Maths::Abs(fMaxTimeEstimate - fMinTimeEstimate) < 0.1f) {

                ASURA_OUTPUT_TO_DEBUGGER("RECOVER: force timer sync\n");
                s_fServerAbsoluteTime = fEstimatedTimeOnServer;
                g_fGlobalTimeSyncOffset = 0.0f;
            }
        }
    }



    if (dbg_bPrintTimeSyncs) {
        char acBuffer[2048];
        unsigned int uPos = Asura_PrintfToBfr(acBuffer, "time diff: %.3f, latency: %.3f, est. time array: ", sizeof(acBuffer), true,
                                            Asura_Maths::FtoD(g_fGlobalTimeSyncOffset), Asura_Maths::FtoD(fCurrentLatency));
        for (unsigned int u = 0; u < ASURA_NUM_GLOBAL_TIME_ENTRIES; ++u) {
            // NOTE: the target also passes latency beyond the single conversion.
            const unsigned int uIndex = (g_uCurGlobalTimeEntry + ASURA_NUM_GLOBAL_TIME_ENTRIES - u - 1) % ASURA_NUM_GLOBAL_TIME_ENTRIES;
            uPos += Asura_PrintfToBfr(&acBuffer[uPos], "%.3f, ", sizeof(acBuffer) - uPos, true, Asura_Maths::FtoD(g_afGlobalTimeTable[uIndex]), Asura_Maths::FtoD(fCurrentLatency));
        }
        ASURA_OUTPUT_TO_DEBUGGER("%s\n", acBuffer);
    }




}

// match: 0x00CF8260
void Asura_Timers::NeedToResyncServerAbsoluteTime()
{

    g_bGlobalTimeHasBeenSynchronised = false;

}
// match: 0x00CF82A0
unsigned int Asura_Timers::GetMSecsSinceStart_Continuous()
{
    unsigned int uMsecsInFrame = Asura_Maths::FloatToInt(GetTimeInFrame_Uncapped() * 1000.0f);
    return GetMSecsSinceStart() + uMsecsInFrame;
}
// match: 0x00CF8350
bool Asura_Timers::HasServerAbsoluteTimeBeenSynchronised()
{

    return g_bGlobalTimeHasBeenSynchronised;



}

// match: 0x00CF8390
float Asura_Timers::GetEffectiveMinFrameTime()
{



    if (s_fFixedFrameTime > 0.0f) {

        return s_fFixedFrameTime;

    } else if (s_fMaxFrameRate > 0.0f) {

        return 1.0f / s_fMaxFrameRate;

    } else {

        return 0.0f;
    }
}
