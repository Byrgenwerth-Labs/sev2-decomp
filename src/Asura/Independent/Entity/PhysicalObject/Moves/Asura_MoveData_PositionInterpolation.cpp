#include "Asura_MoveData_PositionInterpolation.h"

















































// match: 0x00E4F710
bool Asura_MoveData_PositionInterpolation::UpdateDurationBased()
{
    if (m_fTimer < m_fDuration) {

        const float fParametricTimer = m_fTimer / m_fDuration;


        m_xCurrent.Lerp(m_xInitial, m_xFinal, fParametricTimer);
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











// match: 0x00E4F810
// stop: match cannot disambiguate 2 function-local ucIgnore statics with the same PDB name.
bool Asura_MoveData_PositionInterpolation::UpdateDurationBased(const float fParametricTimer,
    const Asura_AVector3 &xLSMOCurrentPosition, const Asura_AVector3 &xLSMOFinalPosition,
    const Asura_Quat &xWSCurrentOrientation, const Asura_Quat &xWSFinalOrientation)
{

    switch (m_eMovementOffsetOperation) {

    case IGNORE_MOVEMENT_OFFSET: {

        ASURA_ASSERT(false, "Shouldn't be here if we don't have a movement-offset operation.");
        return false;
    }


    case ADD_MOVEMENT_OFFSET: {

        m_xMovementOffsetFinal = xWSFinalOrientation.RotateVector(xLSMOFinalPosition);
        m_xMovementOffsetFinal = m_xFinal + m_xMovementOffsetFinal;

        m_xMovementOffsetCurrent.Lerp(m_xInitial, m_xMovementOffsetFinal, fParametricTimer);
        m_xCurrent.Lerp(m_xInitial, m_xFinal, fParametricTimer);

        m_xActual = xWSCurrentOrientation.RotateVector(xLSMOCurrentPosition);
        m_xActual = m_xCurrent + m_xActual;
        return true;
    }


    case SUBTRACT_MOVEMENT_OFFSET: {

        m_xMovementOffsetFinal = xWSFinalOrientation.RotateVector(xLSMOFinalPosition);
        m_xMovementOffsetFinal = m_xFinal - m_xMovementOffsetFinal;

        m_xMovementOffsetCurrent.Lerp(m_xInitial, m_xMovementOffsetFinal, fParametricTimer);
        m_xCurrent.Lerp(m_xInitial, m_xFinal, fParametricTimer);

        m_xActual = xWSCurrentOrientation.RotateVector(xLSMOCurrentPosition);
        m_xActual = m_xMovementOffsetCurrent + m_xActual;
        return true;
    }

    case STRETCH_MOVEMENT_OFFSET: {

        const float fFinalMagnitude = xLSMOFinalPosition.Magnitude();


        if (fFinalMagnitude == 0.0f) {


            m_xMovementOffsetFinal = xWSFinalOrientation.RotateVector(xLSMOFinalPosition);
            m_xMovementOffsetFinal = m_xFinal - m_xMovementOffsetFinal;

            m_xMovementOffsetCurrent.Lerp(m_xInitial, m_xMovementOffsetFinal, fParametricTimer);
            m_xCurrent.Lerp(m_xInitial, m_xFinal, fParametricTimer);

            m_xActual = xWSCurrentOrientation.RotateVector(xLSMOCurrentPosition);
            m_xActual = m_xMovementOffsetCurrent + m_xActual;
            return true;

        } else {

            const float fCurrentMagnitude = xLSMOCurrentPosition.Magnitude();
            const float fParametric = fCurrentMagnitude / fFinalMagnitude;


            m_xMovementOffsetFinal = xWSFinalOrientation.RotateVector(xLSMOFinalPosition);
            m_xMovementOffsetFinal = m_xInitial + m_xMovementOffsetFinal;

            m_xMovementOffsetCurrent = xWSCurrentOrientation.RotateVector(xLSMOCurrentPosition);
            m_xMovementOffsetCurrent = m_xInitial + m_xMovementOffsetCurrent;

            m_xCurrent.Lerp(m_xInitial, m_xFinal, fParametricTimer);
            m_xActual.Lerp(m_xInitial, m_xFinal, fParametric);
            return true;
        }
    }

    default: {

        ASURA_ASSERT(false, "Unexpected movement-offset operation when updating position-interpolation.");
        return false;
    }
    }
}












// match: 0x00E4FDE0
bool Asura_MoveData_PositionInterpolation::UpdateDurationBased(const Asura_AVector3 &xLSMOCurrentPosition, const Asura_AVector3 &xLSMOFinalPosition,
    const Asura_Quat &xWSCurrentOrientation, const Asura_Quat &xWSFinalOrientation)
{
    if (m_fTimer < m_fDuration) {

        const float fParametricTimer = m_fTimer / m_fDuration;

        return UpdateDurationBased(fParametricTimer, xLSMOCurrentPosition, xLSMOFinalPosition, xWSCurrentOrientation, xWSFinalOrientation);

    } else {


        if (m_bSnapToFinal) {

            UpdateDurationBased(1.0f, xLSMOCurrentPosition, xLSMOFinalPosition, xWSCurrentOrientation, xWSFinalOrientation);
            return false;

        } else {

            return false;
        }
    }
}










// match: 0x00E4FED0
bool Asura_MoveData_PositionInterpolation::UpdateSpeedBased(const float fTimeStep)
{
    Asura_AVector3 xDirection = m_xFinal - m_xInitial;

    const float fMagnitude = xDirection.NormaliseReturningMagnitude();
    const float fDistance = m_fSpeed * fTimeStep;

    Asura_AVector3 xDistanceMoved;

    if (fDistance < fMagnitude) {

        xDistanceMoved = xDirection * fDistance;
        m_xCurrent += xDistanceMoved;
        m_xActual = m_xCurrent;

        return true;

    } else {

        if (m_bSnapToFinal) {

            m_xCurrent = m_xFinal;

        } else {

            xDistanceMoved = xDirection * fMagnitude;
            m_xCurrent += xDistanceMoved;
        }

        m_xActual = m_xCurrent;
        return false;
    }
}














// match: 0x00E500B0
Asura_MoveData_PositionInterpolation::Asura_MoveData_PositionInterpolation()
    : m_fReachedFinalEpsilon(0.01f),
      m_fTimer(0.0f),
      m_fDuration(0.0f),
      m_fSpeed(0.0f),
      m_uFlags(0)
{
    m_bSnapToFinal = true;
    m_eVelocityOperation = ADD_VELOCITY;
}










// match: 0x00E502C0
void Asura_MoveData_PositionInterpolation::Reset()
{
    PARENT::Reset();
    ChangeState(WAITING);

    m_xInitial.Zero();
    m_xCurrent.Zero();
    m_xFinal.Zero();

    m_xMovementOffsetCurrent.Zero();
    m_xMovementOffsetFinal.Zero();

    m_xActual.Zero();

    m_fTimer = 0.0f;
    m_bInitialSet = false;
    m_bFinalSet = false;
}










// match: 0x00E503C0
bool Asura_MoveData_PositionInterpolation::Start(const Asura_AVector3 &xInitial)
{
    SetInitial(xInitial);
    ChangeState(STARTING);
    return true;
}









// match: 0x00E504E0
// stop: match cannot disambiguate 4 function-local ucIgnore statics with the same PDB name.
bool Asura_MoveData_PositionInterpolation::Update(const float fTimeStep)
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

            ASURA_ASSERT(false, "Initial value is set but not the final value for move position-interpolation - cannot update.");
            return false;
        }

    } else {

        if (m_bFinalSet) {

            ASURA_ASSERT(false, "Final value is set but not the initial value for move position-interpolation - cannot update.");
            return false;

        } else {

            ASURA_ASSERT(false, "Neither the initial nor final value is set for move position-interpolation - cannot update.");
            return false;
        }
    }
}











// match: 0x00E50790
// stop: match cannot disambiguate 4 function-local ucIgnore statics with the same PDB name.
bool Asura_MoveData_PositionInterpolation::Update(const float fTimeStep,
    const Asura_AVector3 &xLSMOCurrentPosition, const Asura_AVector3 &xLSMOFinalPosition,
    const Asura_Quat &xWSCurrentOrientation, const Asura_Quat &xWSFinalOrientation)
{
    if (m_bInitialSet) {

        if (m_bFinalSet) {


            m_fTimer += fTimeStep;


            if (m_bDurationBased) {

                return UpdateDurationBased(xLSMOCurrentPosition, xLSMOFinalPosition, xWSCurrentOrientation, xWSFinalOrientation);

            } else if (m_bSpeedBased) {

                return UpdateSpeedBased(fTimeStep);

            } else {

                ASURA_ASSERT(false, "Position-interpolation not fully initialised.");
                return false;
            }

        } else {

            ASURA_ASSERT(false, "Initial value is set but not the final value for move position-interpolation - cannot update.");
            return false;
        }

    } else {

        if (m_bFinalSet) {

            ASURA_ASSERT(false, "Final value is set but not the initial value for move position-interpolation - cannot update.");
            return false;

        } else {

            ASURA_ASSERT(false, "Neither the initial nor final value is set for move position-interpolation - cannot update.");
            return false;
        }
    }
}










// match: 0x00E50A50
// stop: match cannot disambiguate 3 function-local ucIgnore statics with the same PDB name.
bool Asura_MoveData_PositionInterpolation::UpdateUsingVelocity(const float fTimeStep, const Asura_AVector3 &xVelocity)
{
    if (m_bInitialSet) {


        m_fTimer += fTimeStep;


        if (m_bDurationBased) {


            m_xCurrent += xVelocity * fTimeStep;
            m_xActual = m_xCurrent;

            return m_fTimer < m_fDuration;

        } else if (m_bSpeedBased) {

            ASURA_ASSERT(false, "Speed based interpolation using velocity not yet implemented!!!");
            return false;

        } else {

            ASURA_ASSERT(false, "Position-interpolation not fully initialised.");
            return false;
        }

    } else {

        ASURA_ASSERT(false, "Neither the initial nor final value is set for move position-interpolation - cannot update.");
        return false;
    }
}










// match: 0x00E50CC0
void Asura_MoveData_PositionInterpolation::Finish()
{
    ChangeState(FINISHED);
}
