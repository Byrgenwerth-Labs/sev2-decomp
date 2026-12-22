#include "Camera/Sniper2_Tracking_Camera_Step.h"

#include "Camera/Sniper2_Tracking_Camera_Path.h"
#include "Camera/Sniper2_Tracking_Camera_Path_Correcter.h"
#include "SpecialFX/Pfx/Asura_PFX_Enums.h"
#include "Inventory/Items/Weapons/Sniper2_InventoryWeapon_RangedWeapon.h"
#include "AnimTemplates/Axon_Gamescene_AnimTemplates.h"











// match: 0x0179C150
void Sniper2_Tracking_Camera_Step::FindCorrectResult()
{
    END_STEP_RESULT_CONSTRAINT eConstraint = END_STEP_RESULT_CONSTRAINT_ANY;
    if (m_pxNextStep != NULL)
    {
        if (!m_xInterpolator.IsIgnoredByPathCorrecter() && m_xInterpolator.GetMattersInPathBalance())
        {
            STEP_RESULT eNextStepResult = m_pxNextStep->GetResult();
            switch (eNextStepResult)
            {

            case STEP_NEUTRAL_POSITIVE:
            case STEP_NEUTRAL_NEGATIVE:
            case STEP_NEUTRAL_NEUTRAL:
                eConstraint = END_STEP_RESULT_CONSTRAINT_NEUTRAL;
                break;


            case STEP_POSITIVE_POSITIVE:
            case STEP_POSITIVE_NEGATIVE:
            case STEP_POSITIVE_NEUTRAL:
                eConstraint = END_STEP_RESULT_CONSTRAINT_POSITIVE;
                break;


            case STEP_NEGATIVE_POSITIVE:
            case STEP_NEGATIVE_NEGATIVE:
            case STEP_NEGATIVE_NEUTRAL:
                eConstraint = END_STEP_RESULT_CONSTRAINT_NEGATIVE;


                break;
            }
        }
    }
    FilterCorrectResults(eConstraint);
    PickResult();
}


// match: 0x0179C3A0
void Sniper2_Tracking_Camera_Step::CorrectInterpolator()
{
    switch (m_eResult)
    {
    case STEP_NEUTRAL_POSITIVE:
        m_xInterpolator.SetValueStart(0.0f);
        m_xInterpolator.SetValueEnd(m_xInterpolator.GetValueEnd());
        break;
    case STEP_NEUTRAL_NEGATIVE:
        m_xInterpolator.SetValueStart(0.0f);
        m_xInterpolator.SetValueEnd(-m_xInterpolator.GetValueEnd());
        break;
    case STEP_NEUTRAL_NEUTRAL:
        m_xInterpolator.SetValueStart(0.0f);
        m_xInterpolator.SetValueEnd(0.0f);
        break;
    case STEP_POSITIVE_POSITIVE:
        m_xInterpolator.SetValueStart(m_xInterpolator.GetValueStart());
        m_xInterpolator.SetValueEnd(m_xInterpolator.GetValueEnd());
        break;
    case STEP_POSITIVE_NEGATIVE:
        m_xInterpolator.SetValueStart(m_xInterpolator.GetValueStart());
        m_xInterpolator.SetValueEnd(-m_xInterpolator.GetValueEnd());
        break;
    case STEP_POSITIVE_NEUTRAL:
        m_xInterpolator.SetValueStart(m_xInterpolator.GetValueStart());
        m_xInterpolator.SetValueEnd(0.0f);
        break;
    case STEP_NEGATIVE_POSITIVE:
        m_xInterpolator.SetValueStart(-m_xInterpolator.GetValueStart());
        m_xInterpolator.SetValueEnd(m_xInterpolator.GetValueEnd());
        break;
    case STEP_NEGATIVE_NEGATIVE:
        m_xInterpolator.SetValueStart(-m_xInterpolator.GetValueStart());
        m_xInterpolator.SetValueEnd(-m_xInterpolator.GetValueEnd());
        break;
    case STEP_NEGATIVE_NEUTRAL:
        m_xInterpolator.SetValueStart(-m_xInterpolator.GetValueStart());
        m_xInterpolator.SetValueEnd(0.0f);
        break;
    }
}
















// match: 0x0179C940
void Sniper2_Tracking_Camera_Step::PickResult()
{
    if (m_xHighPriorityCorrectResults.GetSize() > 0)
    {
        m_eResult = m_xHighPriorityCorrectResults[Asura_Random::GetInt(0, m_xHighPriorityCorrectResults.GetSize() - 1)];
    }
    else if (m_xMediumPriorityCorrectResults.GetSize() > 0)
    {
        m_eResult = m_xMediumPriorityCorrectResults[Asura_Random::GetInt(0, m_xMediumPriorityCorrectResults.GetSize() - 1)];
    }
    else if (m_xLowPriorityCorrectResults.GetSize() > 0)
    {
        m_eResult = m_xLowPriorityCorrectResults[Asura_Random::GetInt(0, m_xLowPriorityCorrectResults.GetSize() - 1)];
    }
    else
    {
        ASURA_ASSERT(false, "No step result to pick for the bullet cam path!, shouldn't get here.");
    }
}
// match: 0x0179CAD0
void Sniper2_Tracking_Camera_Step::AddToCorrectResults(STEP_RESULT eResult)
{
    if (m_iStepResults & eResult)
    {
        switch (eResult)
        {

        case STEP_POSITIVE_NEGATIVE:
        case STEP_NEGATIVE_POSITIVE:
            m_xHighPriorityCorrectResults.PushBack(eResult);
            break;


        case STEP_POSITIVE_NEUTRAL:
        case STEP_NEGATIVE_NEUTRAL:
            m_xMediumPriorityCorrectResults.PushBack(eResult);
            break;


        default:
            m_xLowPriorityCorrectResults.PushBack(eResult);

            break;
        }
    }
}
// match: 0x0179CCF0
void Sniper2_Tracking_Camera_Step::FilterCorrectResults(END_STEP_RESULT_CONSTRAINT eConstraint)
{
    switch (eConstraint)
    {
    case END_STEP_RESULT_CONSTRAINT_ANY:
    {
        for (int i = STEP_NEUTRAL_POSITIVE; i <= STEP_NEGATIVE_NEUTRAL; i <<= 1)
        {
            AddToCorrectResults(static_cast<STEP_RESULT>(i));
        }
        break;
    }
    case END_STEP_RESULT_CONSTRAINT_POSITIVE:
        AddToCorrectResults(STEP_NEUTRAL_POSITIVE);
        AddToCorrectResults(STEP_POSITIVE_POSITIVE);
        AddToCorrectResults(STEP_NEGATIVE_POSITIVE);
        break;
    case END_STEP_RESULT_CONSTRAINT_NEGATIVE:
        AddToCorrectResults(STEP_NEUTRAL_NEGATIVE);
        AddToCorrectResults(STEP_POSITIVE_NEGATIVE);
        AddToCorrectResults(STEP_NEGATIVE_NEGATIVE);
        break;
    case END_STEP_RESULT_CONSTRAINT_NEUTRAL:
        AddToCorrectResults(STEP_NEUTRAL_NEUTRAL);
        AddToCorrectResults(STEP_POSITIVE_NEUTRAL);
        AddToCorrectResults(STEP_NEGATIVE_NEUTRAL);
        break;
    }
}





// match: 0x0179CE30
Sniper2_Tracking_Camera_Step::Sniper2_Tracking_Camera_Step(Sniper2_Tracking_Camera_Interpolator &xInterpolator, const Sniper2_Tracking_Camera_Step *pxPreviousStep)
    : m_iStepResults(0)
    , m_eResult(STEP_NEUTRAL_POSITIVE)
    , m_pxPreviousStep(pxPreviousStep)
    , m_pxNextStep(NULL)
    , m_xInterpolator(xInterpolator)
{
    m_xHighPriorityCorrectResults.Reserve(MAX_HIGH_PRIORITY_CORRECT_RESULTS);
    m_xMediumPriorityCorrectResults.Reserve(MAX_MEDIUM_PRIORITY_CORRECT_RESULTS);
    m_xLowPriorityCorrectResults.Reserve(MAX_LOW_PRIORITY_CORRECT_RESULTS);
}
// match: 0x0179CF20
void Sniper2_Tracking_Camera_Step::FindCollisionFreeStepVariations()
{
    int iStepTests = STEP_NEUTRAL_POSITIVE | STEP_NEUTRAL_NEGATIVE | STEP_NEUTRAL_NEUTRAL
        | STEP_POSITIVE_POSITIVE | STEP_POSITIVE_NEGATIVE | STEP_POSITIVE_NEUTRAL
        | STEP_NEGATIVE_POSITIVE | STEP_NEGATIVE_NEGATIVE | STEP_NEGATIVE_NEUTRAL;

    if (m_pxPreviousStep != NULL)
    {
        Sniper2_Tracking_Camera_Interpolator xPreviousInterpolator = m_pxPreviousStep->GetInterpolator();
        if (!xPreviousInterpolator.IsIgnoredByPathCorrecter() && xPreviousInterpolator.GetMattersInPathBalance())
        {
            iStepTests = 0;

            if (m_pxPreviousStep->m_iStepResults & (STEP_NEUTRAL_POSITIVE | STEP_POSITIVE_POSITIVE | STEP_NEGATIVE_POSITIVE))
            {
                iStepTests |= STEP_POSITIVE_NEGATIVE;
            }
            if (m_pxPreviousStep->m_iStepResults & (STEP_NEUTRAL_NEGATIVE | STEP_POSITIVE_NEGATIVE | STEP_NEGATIVE_NEGATIVE))
            {
                iStepTests |= STEP_NEGATIVE_POSITIVE;
            }
            if (m_pxPreviousStep->m_iStepResults & (STEP_NEUTRAL_NEUTRAL | STEP_POSITIVE_NEUTRAL | STEP_NEGATIVE_NEUTRAL))
            {
                iStepTests |= STEP_NEUTRAL_NEUTRAL;
            }
        }
    }

    TestVariations(iStepTests);
}









// match: 0x0179D0C0
void Sniper2_Tracking_Camera_Step::TestVariations(int iStepTests)
{
    Sniper2_Tracking_Camera_Interpolator xOriginalInterpolator = m_xInterpolator;
    m_iStepResults = 0;

    if (iStepTests & STEP_NEUTRAL_POSITIVE)
    {
        m_xInterpolator.SetValueStart(0.0f);
        m_xInterpolator.SetValueEnd(m_xInterpolator.GetValueEnd());
        if (!Sniper2_Tracking_Camera_Path_Correcter::IsCameraCollidingInPath(m_xInterpolator.GetDistanceStart(), m_xInterpolator.GetDistanceEnd()))
        {
            m_iStepResults |= STEP_NEUTRAL_POSITIVE;
        }
    }

    if (iStepTests & STEP_NEUTRAL_NEGATIVE)
    {
        m_xInterpolator.SetValueStart(0.0f);
        m_xInterpolator.SetValueEnd(-m_xInterpolator.GetValueEnd());
        if (!Sniper2_Tracking_Camera_Path_Correcter::IsCameraCollidingInPath(m_xInterpolator.GetDistanceStart(), m_xInterpolator.GetDistanceEnd()))
        {
            m_iStepResults |= STEP_NEUTRAL_NEGATIVE;
        }
    }

    if (iStepTests & STEP_NEUTRAL_NEUTRAL)
    {
        m_xInterpolator.SetValueStart(0.0f);
        m_xInterpolator.SetValueEnd(0.0f);
        if (!Sniper2_Tracking_Camera_Path_Correcter::IsCameraCollidingInPath(m_xInterpolator.GetDistanceStart(), m_xInterpolator.GetDistanceEnd()))
        {
            m_iStepResults |= STEP_NEUTRAL_NEUTRAL;
        }
    }

    if (iStepTests & STEP_POSITIVE_POSITIVE)
    {
        m_xInterpolator.SetValueStart(m_xInterpolator.GetValueStart());
        m_xInterpolator.SetValueEnd(m_xInterpolator.GetValueEnd());
        if (!Sniper2_Tracking_Camera_Path_Correcter::IsCameraCollidingInPath(m_xInterpolator.GetDistanceStart(), m_xInterpolator.GetDistanceEnd()))
        {
            m_iStepResults |= STEP_POSITIVE_POSITIVE;
        }
    }

    if (iStepTests & STEP_POSITIVE_NEGATIVE)
    {
        m_xInterpolator.SetValueStart(m_xInterpolator.GetValueStart());
        m_xInterpolator.SetValueEnd(-m_xInterpolator.GetValueEnd());
        if (!Sniper2_Tracking_Camera_Path_Correcter::IsCameraCollidingInPath(m_xInterpolator.GetDistanceStart(), m_xInterpolator.GetDistanceEnd()))
        {
            m_iStepResults |= STEP_POSITIVE_NEGATIVE;
        }
    }

    if (iStepTests & STEP_POSITIVE_NEUTRAL)
    {
        m_xInterpolator.SetValueStart(m_xInterpolator.GetValueStart());
        m_xInterpolator.SetValueEnd(0.0f);
        if (!Sniper2_Tracking_Camera_Path_Correcter::IsCameraCollidingInPath(m_xInterpolator.GetDistanceStart(), m_xInterpolator.GetDistanceEnd()))
        {
            m_iStepResults |= STEP_POSITIVE_NEUTRAL;
        }
    }

    if (iStepTests & STEP_NEGATIVE_POSITIVE)
    {
        m_xInterpolator.SetValueStart(-m_xInterpolator.GetValueStart());
        m_xInterpolator.SetValueEnd(m_xInterpolator.GetValueEnd());
        if (!Sniper2_Tracking_Camera_Path_Correcter::IsCameraCollidingInPath(m_xInterpolator.GetDistanceStart(), m_xInterpolator.GetDistanceEnd()))
        {
            m_iStepResults |= STEP_NEGATIVE_POSITIVE;
        }
    }

    if (iStepTests & STEP_NEGATIVE_NEGATIVE)
    {
        m_xInterpolator.SetValueStart(-m_xInterpolator.GetValueStart());
        m_xInterpolator.SetValueEnd(-m_xInterpolator.GetValueEnd());
        if (!Sniper2_Tracking_Camera_Path_Correcter::IsCameraCollidingInPath(m_xInterpolator.GetDistanceStart(), m_xInterpolator.GetDistanceEnd()))
        {
            m_iStepResults |= STEP_NEGATIVE_NEGATIVE;
        }
    }

    if (iStepTests & STEP_NEGATIVE_NEUTRAL)
    {
        m_xInterpolator.SetValueStart(-m_xInterpolator.GetValueStart());
        m_xInterpolator.SetValueEnd(0.0f);
        if (!Sniper2_Tracking_Camera_Path_Correcter::IsCameraCollidingInPath(m_xInterpolator.GetDistanceStart(), m_xInterpolator.GetDistanceEnd()))
        {
            m_iStepResults |= STEP_NEGATIVE_NEUTRAL;
        }
    }

    m_xInterpolator = xOriginalInterpolator;
}
