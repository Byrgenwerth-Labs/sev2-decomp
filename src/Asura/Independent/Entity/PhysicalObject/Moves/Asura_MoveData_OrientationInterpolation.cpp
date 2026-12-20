#include "Entity/PhysicalObject/Moves/Asura_MoveData_OrientationInterpolation.h"
#include "Entity/PhysicalObject/Moves/Asura_Moves.h"
#include "Entity/PhysicalObject/Moves/Asura_Movement_System.h"
#include "Core/Maths/Asura_Interpolator.h"

// data: 0x01A2DB04
static float dbg_fSingularityAngleThreshold = 3.14f;
// match: 0x00E4C720
// stop: relocation CRC only ($LN label numbering; bytes identical)
// Asura_MoveData_OrientationInterpolation::CalculateWSSlerp
void Asura_MoveData_OrientationInterpolation::CalculateWSSlerp(const float fParametricTimer, const Asura_Quat &xFinalOrientation, Asura_Quat &xCurrentOrientation) const
{
    if (m_fSingularityAngle != 0.0f && m_bHasSingularityHintAxis) {
        const float fRotationRequired = m_fSingularityAngle * fParametricTimer;
        Asura_Quat xRotation;
        xRotation.FromRotation(fRotationRequired, m_xSingularityAxis);
        xCurrentOrientation = m_xInitial * xRotation;
        return;
    }

    if (IsHermiteBlend()) {
        Asura_Interpolator_Slerp xSlerp(m_xInitial);
        xSlerp.SetCurve(Asura_Interpolate::CURVE_HERMITE_BLEND);
        xSlerp.SetValues(m_xInitial, m_xFinal, 1.0f);
        xCurrentOrientation = xSlerp.UpdateParametric(fParametricTimer);
    } else {
        xCurrentOrientation.Slerp(m_xInitial, xFinalOrientation, fParametricTimer);
    }
}

// match: 0x00E4CB30
// Asura_MoveData_OrientationInterpolation::UpdateDurationBased
bool Asura_MoveData_OrientationInterpolation::UpdateDurationBased()
{
    if (m_fDuration > m_fTimer) {
        const float fParametricTimer = m_fTimer / m_fDuration;
        if (IsHermiteBlend()) {
            Asura_Interpolator_Slerp xSlerp(m_xInitial);
            xSlerp.SetCurve(Asura_Interpolate::CURVE_HERMITE_BLEND);
            xSlerp.SetValues(m_xInitial, m_xFinal, 1.0f);
            m_xCurrent = xSlerp.UpdateParametric(fParametricTimer);
        } else {
            m_xCurrent.Slerp(m_xInitial, m_xFinal, fParametricTimer);
        }
        m_xActual = m_xCurrent;
        return true;
    } else {
        if (m_bSnapToFinal) {
            m_xCurrent = m_xFinal;
            m_xActual = m_xCurrent;
        }
        return false;
    }
}






















































































// match: 0x00E4CD60
// stop: relocation CRC only ($LN / ucIgnore scope numbering; bytes identical)
// Asura_MoveData_OrientationInterpolation::UpdateDurationBased
bool Asura_MoveData_OrientationInterpolation::UpdateDurationBased(const float fParametricTimer, const Asura_Quat &xLSMOCurrentOrientation, const Asura_Quat &xLSMOFinalOrientation)
{
    switch (m_eMovementOffsetOperation) {
    case IGNORE_MOVEMENT_OFFSET:



        ASURA_ASSERT(false, "Shouldn't be here if we don't have a movement-offset operation.");
        return false;

    case ADD_MOVEMENT_OFFSET:
        {
            Asura_Quat xInvInitial = m_xInitialLSMO;
            xInvInitial.Invert();
            m_xMovementOffsetFinal = (m_xFinal * xLSMOFinalOrientation) * xInvInitial;
            CalculateWSSlerp(fParametricTimer, m_xMovementOffsetFinal, m_xMovementOffsetCurrent);
            CalculateWSSlerp(fParametricTimer, m_xFinal, m_xCurrent);
            m_xActual = (m_xCurrent * xLSMOCurrentOrientation) * xInvInitial;
            return true;
        }

    case STRETCH_MOVEMENT_OFFSET:
        {
            Asura_AVector3 xCurrentAxis;
            Asura_AVector3 xFinalAxis;
            Asura_Quat xInvInitial = m_xInitialLSMO;
            xInvInitial.Invert();
            Asura_Quat xCurrDiff = xLSMOCurrentOrientation * xInvInitial;
            Asura_Quat xFinalDiff = xLSMOFinalOrientation * xInvInitial;
            const float fCurrentRotation = xCurrDiff.ToRotation(xCurrentAxis);
            const float fFinalRotation = xFinalDiff.ToRotation(xFinalAxis);
            if (fFinalRotation != 0.0f) {
                const float fParametric = fCurrentRotation / fFinalRotation;
                m_xMovementOffsetFinal = m_xInitial * xLSMOFinalOrientation;
                m_xMovementOffsetCurrent = m_xInitial * xLSMOCurrentOrientation;
                CalculateWSSlerp(fParametricTimer, m_xFinal, m_xCurrent);
                CalculateWSSlerp(Asura_Maths::Abs(fParametric), m_xFinal, m_xActual);
                return true;
            }
        }
        // fall through to SUBTRACT_MOVEMENT_OFFSET

    case SUBTRACT_MOVEMENT_OFFSET:
        {
            Asura_Quat xInverseLSMOFinalOrientation = xLSMOFinalOrientation;
            Asura_Quat xInvInitial = m_xInitialLSMO;
            xInvInitial.Invert();
            xInverseLSMOFinalOrientation.Invert();
            m_xMovementOffsetFinal = (m_xFinal * m_xInitialLSMO) * xInverseLSMOFinalOrientation;
            CalculateWSSlerp(fParametricTimer, m_xMovementOffsetFinal, m_xMovementOffsetCurrent);
            CalculateWSSlerp(fParametricTimer, m_xFinal, m_xCurrent);
            m_xActual = (m_xMovementOffsetCurrent * xLSMOCurrentOrientation) * xInvInitial;
            return true;
        }

    default:
















        ASURA_ASSERT(false, "Unexpected movement-offset operation when updating position-interpolation.");
        break;
    }

    return false;
}

// match: 0x00E4D620
// Asura_MoveData_OrientationInterpolation::UpdateDurationBased
bool Asura_MoveData_OrientationInterpolation::UpdateDurationBased(const Asura_Quat &xLSMOCurrentOrientation, const Asura_Quat &xLSMOFinalOrientation)
{
    if (m_fDuration > m_fTimer) {
        const float fParametricTimer = m_fTimer / m_fDuration;
        return UpdateDurationBased(fParametricTimer, xLSMOCurrentOrientation, xLSMOFinalOrientation);
    } else if (m_bSnapToFinal) {
        UpdateDurationBased(1.0f, xLSMOCurrentOrientation, xLSMOFinalOrientation);
        return false;
    } else {
        return false;
    }
}


// match: 0x00E4D710
// Asura_MoveData_OrientationInterpolation::UpdateSpeedBased
bool Asura_MoveData_OrientationInterpolation::UpdateSpeedBased(const float fTimeStep)
{
    if (!HasReachedFinal(m_xCurrent)) {
        Asura_Quat xQuatRot = m_xCurrent;
        xQuatRot.Invert();
        xQuatRot = m_xFinal * xQuatRot;

        Asura_Vector_3 xAxis;
        float fAngle = xQuatRot.ToRotation(xAxis);
        const float fMaxDeltaAngle = m_fSpeed * fTimeStep;
        fAngle = Asura_Maths::ClampToRange<float>(fAngle, -fMaxDeltaAngle, fMaxDeltaAngle);

        xQuatRot.FromRotation(fAngle, xAxis);
        m_xCurrent = xQuatRot * m_xCurrent;
        m_xCurrent.Normalise();
        m_xActual = m_xCurrent;
        return true;
    } else {
        if (m_bSnapToFinal) {
            m_xCurrent = m_xFinal;
            m_xActual = m_xCurrent;
        }
        return false;
    }
}

// match: 0x00E4DAB0
// Asura_MoveData_OrientationInterpolation::Asura_MoveData_OrientationInterpolation
Asura_MoveData_OrientationInterpolation::Asura_MoveData_OrientationInterpolation()
    : m_fReachedFinalEpsilon(1.0e-6f)
    , m_fTimer(0.0f)
    , m_fDuration(0.0f)
    , m_fSpeed(0.0f)
    , m_xSingularityAxis(Asura_Maths::ZeroAVector3)
    , m_xSingularityHintAxis(Asura_Maths::ZeroAVector3)
    , m_fSingularityAngle(0.0f)
    , m_uFlags(0)
{
    m_bSnapToFinal = 1;
}

// match: 0x00E4DD40
// Asura_MoveData_OrientationInterpolation::Reset
void Asura_MoveData_OrientationInterpolation::Reset()
{
    Asura_MoveData::Reset();
    ChangeState(Asura_MoveData::WAITING);

    m_xInitial.Identity();
    m_xCurrent.Identity();
    m_xFinal.Identity();
    m_xMovementOffsetCurrent.Identity();
    m_xMovementOffsetFinal.Identity();
    m_xActual.Identity();
    m_xInitialLSMO.Identity();
    m_fTimer = 0.0f;
    m_fSingularityAngle = 0.0f;
    m_bInitialSet = 0;
    m_bFinalSet = 0;
    m_bHasSingularityHintAxis = 0;
}
































































// match: 0x00E4DE80
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
// Asura_MoveData_OrientationInterpolation::Start
bool Asura_MoveData_OrientationInterpolation::Start(const Asura_Quat &xInitial, const Asura_Move &xOwnerMove)
{
    Asura_Quat xInverseInitial = xInitial;
    xOwnerMove.GetParentSystem().GetLSMOCurrentOrientation(m_xInitialLSMO);

    Asura_Quat xDifferenceLS;
    Asura_AVector3 xDifferenceAxisLS;

    SetInitial(xInitial);
    ChangeState(Asura_MoveData::STARTING);

    xInverseInitial.Invert();

    float fDifferenceAngle;
    Asura_Quat xFinal = m_xFinal;
    if (GetMovementOffsetOperation() == SUBTRACT_MOVEMENT_OFFSET) {
        Asura_Quat xInverseLSMOFinalOrientation;
        xOwnerMove.GetParentSystem().GetLSMOFinalOrientation(xInverseLSMOFinalOrientation);
        xInverseLSMOFinalOrientation.Invert();
        xFinal = xFinal * xInverseLSMOFinalOrientation;
    }

    xDifferenceLS = xInverseInitial * xFinal;
    fDifferenceAngle = xDifferenceLS.ToRotation(xDifferenceAxisLS);

    if (0.0f > fDifferenceAngle) {
        fDifferenceAngle = -fDifferenceAngle;
        xDifferenceAxisLS = -xDifferenceAxisLS;
    }

    if (fDifferenceAngle >= dbg_fSingularityAngleThreshold) {
        if (m_bHasSingularityHintAxis) {
            float fDot = m_xSingularityHintAxis * xDifferenceAxisLS;




            ASURA_ASSERTF(Asura_Maths::Abs( fDot ) > 1.0e-6f, "Unable to project specified singularity hint axis to actual rotation, pick a better singularity hint axis for move \"%s\" with hash 0x%08X", xOwnerMove.GetName(), xOwnerMove.GetHash());
            if (fDot > 0.0f) {
                m_xSingularityAxis = xDifferenceAxisLS;
                m_fSingularityAngle = fDifferenceAngle;
            } else {
                m_xSingularityAxis = -xDifferenceAxisLS;
                m_fSingularityAngle = Asura_Maths::Deg360 - fDifferenceAngle;
            }
        } else {





            ASURA_ASSERTF(false, "No hint axis provided for singularity in move \"%s\" with hash 0x%08X - unexpected rotations may appear.", xOwnerMove.GetName(), xOwnerMove.GetHash());
        }
    }

    return true;
}








// match: 0x00E4E580
// stop: relocation CRC only (ucIgnore scope numbering; bytes identical)
// Asura_MoveData_OrientationInterpolation::Update
bool Asura_MoveData_OrientationInterpolation::Update(const float fTimeStep)
{
    if (m_bInitialSet) {
        if (m_bFinalSet) {
            m_fTimer += fTimeStep;
            if (m_bDurationBased) {
                return UpdateDurationBased();
            } else if (m_bSpeedBased) {
                return UpdateSpeedBased(fTimeStep);
            } else {










                ASURA_ASSERT(false, "Position-interpolation not fully initialised.");
                return false;
            }
        } else {


            ASURA_ASSERT(false, "Initial value is set but not the final value for move orientation-interpolation - cannot update.");
            return false;
        }
    } else if (m_bFinalSet) {




        ASURA_ASSERT(false, "Final value is set but not the initial value for move orientation-interpolation - cannot update.");
        return false;
    } else {


        ASURA_ASSERT(false, "Neither the initial nor final value is set for move orientation-interpolation - cannot update.");
        return false;
    }
}











// match: 0x00E4E830
// stop: relocation CRC only (ucIgnore scope numbering; bytes identical)
// Asura_MoveData_OrientationInterpolation::Update
bool Asura_MoveData_OrientationInterpolation::Update(const float fTimeStep, const Asura_Quat &xLSMOCurrentOrientation, const Asura_Quat &xLSMOFinalOrientation)
{
    if (m_bInitialSet) {
        if (m_bFinalSet) {
            m_fTimer += fTimeStep;
            if (m_bDurationBased) {
                return UpdateDurationBased(xLSMOCurrentOrientation, xLSMOFinalOrientation);
            } else {








                ASURA_ASSERT(false, "Position-interpolation not fully initialised.");
                return false;
            }
        } else {


            ASURA_ASSERT(false, "Initial value is set but not the final value for move orientation-interpolation - cannot update.");
            return false;
        }
    } else if (m_bFinalSet) {




        ASURA_ASSERT(false, "Final value is set but not the initial value for move orientation-interpolation - cannot update.");
        return false;
    } else {


        ASURA_ASSERT(false, "Neither the initial nor final value is set for move orientation-interpolation - cannot update.");
        return false;
    }
}

// match: 0x00E4EAC0
// Asura_MoveData_OrientationInterpolation::Finish
void Asura_MoveData_OrientationInterpolation::Finish()
{
    ChangeState(Asura_MoveData::FINISHED);
}
