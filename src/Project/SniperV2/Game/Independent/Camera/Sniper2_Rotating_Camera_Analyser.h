#pragma once

template <typename T> class Asura_Collection_LinkedList;
class Asura_Vector_3;
class Sniper2_Rotating_Camera_Range;

























// pdbx: 0x2375B, 1 bytes
class Sniper2_Rotating_Camera_Analyser {
public:
    static void Analyse(const Asura_Vector_3 &xOrigin, const Asura_Vector_3 &xInitialDirection, const float fRotationRange, const float fInitialOffsetDistance, const float fFinalOffsetDistance, const unsigned int uEntityToIgnore, const bool bTestPositive, const bool bTestNegative);
    static void PickBestRotationRangesList();
    static float GetCorrectAngle(float fCurrentAngle);
    static const Sniper2_Rotating_Camera_Range *GetGreatestValidRange();
    static void Shutdown();
    static bool IsRotationPositive();
    static void RenderDebugInfo();

    // match: 0x0176F410
    static void ClearDebugInfo() { s_uLastNumSteps = 0; }
private:
    static void Analyse_Internal(const Asura_Vector_3 &xOrigin, const Asura_Vector_3 &xInitialDirection, const float fRotation, const float fInitialOffsetDistance, const float fFinalOffsetDistance, const unsigned int uEntityToIgnore);
    static bool DoLOSTest(const Asura_Vector_3 &xPos, const Asura_Vector_3 &xDir, float fLength, unsigned int uIgnoreGuid);
    static float GetEndAngle(const Asura_Collection_LinkedList<Sniper2_Rotating_Camera_Range *> &xRangeList);
    static unsigned int GetTotalClearLSInList(const Asura_Collection_LinkedList<Sniper2_Rotating_Camera_Range *> &xRangeList);
    static Asura_Collection_LinkedList<Sniper2_Rotating_Camera_Range *> s_xPositiveRotationRangesList;
    static Asura_Collection_LinkedList<Sniper2_Rotating_Camera_Range *> s_xNegativeRotationRangesList;
    static Asura_Collection_LinkedList<Sniper2_Rotating_Camera_Range *> *s_pxBestRotationRangesList;

    enum {
        MAX_DEBUG_STEPS = 200,
    };
    struct StepDebugInfo {
        /* 0x0000 */ Asura_Vector_3 m_xLOSPosition;
        /* 0x000C */ Asura_Vector_3 m_xMQSecondPosition;
        /* 0x0018 */ bool m_bOutwardLOSFailed;
        /* 0x0019 */ bool m_bInwardLOSFailed;
        /* 0x001A */ bool m_bForwardMQFailed;
        /* 0x001B */ bool m_bBackwardMQFailed;
        /* 0x001C */ bool m_bRegionStart;
        /* 0x001D */ bool m_bRegionEnd;
    };
    static StepDebugInfo s_axLastDebugInfo[MAX_DEBUG_STEPS];
    static Asura_Vector_3 s_xLastOrigin;
    static unsigned int s_uLastNumSteps;
};

// guess: Sniper2_Rotating_Camera_Range: read by 2 modules; narrowest common header (3 readers)
// pdbx: 0x102BF, 20 bytes
class Sniper2_Rotating_Camera_Range {
public:
    /* 0x0000 */ float m_fAngleStart;
    /* 0x0004 */ float m_fAngleEnd;
    /* 0x0008 */ float m_fInitialOffsetDistance;
    /* 0x000C */ float m_fFinalOffsetDistance;
    /* 0x0010 */ unsigned int m_uNumberOfClearLinesOfSight;
};
