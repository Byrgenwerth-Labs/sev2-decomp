#pragma once

#include "Collections/Asura_Collection_Vector.h"

class Sniper2_Tracking_Camera_Interpolator;

// pdbx: 0x10072, 68 bytes
class Sniper2_Tracking_Camera_Step {
public:
    enum STEP_RESULT {
        STEP_NEUTRAL_POSITIVE = 1,
        STEP_NEUTRAL_NEGATIVE = 2,
        STEP_NEUTRAL_NEUTRAL = 4,
        STEP_POSITIVE_POSITIVE = 8,
        STEP_POSITIVE_NEGATIVE = 16,
        STEP_POSITIVE_NEUTRAL = 32,
        STEP_NEGATIVE_POSITIVE = 64,
        STEP_NEGATIVE_NEGATIVE = 128,
        STEP_NEGATIVE_NEUTRAL = 256,
    };
    enum END_STEP_RESULT_CONSTRAINT {
        END_STEP_RESULT_CONSTRAINT_ANY = 0,
        END_STEP_RESULT_CONSTRAINT_POSITIVE = 1,
        END_STEP_RESULT_CONSTRAINT_NEGATIVE = 2,
        END_STEP_RESULT_CONSTRAINT_NEUTRAL = 3,
    };
    enum MAX_PRIORITY_CORRECT_RESULTS {
        MAX_HIGH_PRIORITY_CORRECT_RESULTS = 2,
        MAX_MEDIUM_PRIORITY_CORRECT_RESULTS = 2,
        MAX_LOW_PRIORITY_CORRECT_RESULTS = 7,
    };
    Sniper2_Tracking_Camera_Step(Sniper2_Tracking_Camera_Interpolator &xInterpolator, const Sniper2_Tracking_Camera_Step *pxPreviousStep);
    void FindCollisionFreeStepVariations();
    void CorrectInterpolator();
    void FindCorrectResult();
    const Sniper2_Tracking_Camera_Interpolator &GetInterpolator() const;
    int GetStepResults() const;
    void SetNextStep(const Sniper2_Tracking_Camera_Step *pxNextStep);
    Sniper2_Tracking_Camera_Step::STEP_RESULT GetResult() const;
    const Asura_Collection_Vector<enum Sniper2_Tracking_Camera_Step::STEP_RESULT> &GetHighPriorityCorrectResults() const;
    const Asura_Collection_Vector<enum Sniper2_Tracking_Camera_Step::STEP_RESULT> &GetMediumPriorityCorrectResults() const;
    const Asura_Collection_Vector<enum Sniper2_Tracking_Camera_Step::STEP_RESULT> &GetLowPriorityCorrectResults() const;
private:
    void TestVariations(int iStepTests);
    void PickResult();
    void AddToCorrectResults(Sniper2_Tracking_Camera_Step::STEP_RESULT eResult);
    void FilterCorrectResults(Sniper2_Tracking_Camera_Step::END_STEP_RESULT_CONSTRAINT eConstraint);
    /* 0x0000 */ Asura_Collection_Vector<enum Sniper2_Tracking_Camera_Step::STEP_RESULT> m_xHighPriorityCorrectResults;
    /* 0x0010 */ Asura_Collection_Vector<enum Sniper2_Tracking_Camera_Step::STEP_RESULT> m_xMediumPriorityCorrectResults;
    /* 0x0020 */ Asura_Collection_Vector<enum Sniper2_Tracking_Camera_Step::STEP_RESULT> m_xLowPriorityCorrectResults;
    /* 0x0030 */ int m_iStepResults;
    /* 0x0034 */ Sniper2_Tracking_Camera_Step::STEP_RESULT m_eResult;
    /* 0x0038 */ const Sniper2_Tracking_Camera_Step *m_pxPreviousStep;
    /* 0x003C */ const Sniper2_Tracking_Camera_Step *m_pxNextStep;
    /* 0x0040 */ Sniper2_Tracking_Camera_Interpolator &m_xInterpolator;
};
// match: 0x0179D080
inline const Sniper2_Tracking_Camera_Interpolator &Sniper2_Tracking_Camera_Step::GetInterpolator() const { return m_xInterpolator; }
// match: 0x01799270
inline int Sniper2_Tracking_Camera_Step::GetStepResults() const { return m_iStepResults; }
// match: 0x017992B0
inline void Sniper2_Tracking_Camera_Step::SetNextStep(const Sniper2_Tracking_Camera_Step *pxNextStep) { m_pxNextStep = pxNextStep; }
// match: 0x0179C2E0
inline Sniper2_Tracking_Camera_Step::STEP_RESULT Sniper2_Tracking_Camera_Step::GetResult() const { return m_eResult; }
// match: 0x01799430
inline const Asura_Collection_Vector<enum Sniper2_Tracking_Camera_Step::STEP_RESULT> &Sniper2_Tracking_Camera_Step::GetHighPriorityCorrectResults() const { return m_xHighPriorityCorrectResults; }
// match: 0x01799470
inline const Asura_Collection_Vector<enum Sniper2_Tracking_Camera_Step::STEP_RESULT> &Sniper2_Tracking_Camera_Step::GetMediumPriorityCorrectResults() const { return m_xMediumPriorityCorrectResults; }
// match: 0x017994B0
inline const Asura_Collection_Vector<enum Sniper2_Tracking_Camera_Step::STEP_RESULT> &Sniper2_Tracking_Camera_Step::GetLowPriorityCorrectResults() const { return m_xLowPriorityCorrectResults; }
