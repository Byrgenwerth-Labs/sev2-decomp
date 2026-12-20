#pragma once

template <typename T> class Asura_Collection_LinkedList;
class Sniper2_Tracking_Camera_Interpolator;
class Sniper2_Tracking_Camera_Step;

// guess: Sniper2_Tracking_Camera_Path_Correcter: out-of-line functions in Sniper2_Tracking_Camera_Path_Correcter.cpp (5)
// pdbx: 0x1014A, 1 bytes
class Sniper2_Tracking_Camera_Path_Correcter {
public:
    static void AddInterpolator(Sniper2_Tracking_Camera_Interpolator *pxInterpolator);
    static bool DetectCorrectSteps();
    static bool CorrectPath();
    static void Shutdown();
    static bool IsCameraCollidingInPath(float fStartTime, float fEndTime);
private:
    static Asura_Collection_LinkedList<Sniper2_Tracking_Camera_Interpolator *> s_xInterpolatorsList;
    static Asura_Collection_LinkedList<Sniper2_Tracking_Camera_Step *> s_xStepsList;
};
