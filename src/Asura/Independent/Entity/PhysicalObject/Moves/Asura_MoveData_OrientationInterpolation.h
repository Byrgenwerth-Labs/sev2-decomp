#pragma once

#include "Entity/PhysicalObject/Moves/Asura_MoveData.h"

class Asura_AVector3;
class Asura_Matrix_3x3;
class Asura_Move;
class Asura_Quat;

// vtable: 0x0195425C
class Asura_MoveData_OrientationInterpolation : public Asura_MoveData {
public:
    enum MovementOffsetOperation {
        IGNORE_MOVEMENT_OFFSET = 0,
        ADD_MOVEMENT_OFFSET = 1,
        SUBTRACT_MOVEMENT_OFFSET = 2,
        STRETCH_MOVEMENT_OFFSET = 3,
        MAX_MOVEMENT_OFFSET_OPERATIONS = 4,
    };
    Asura_MoveData_OrientationInterpolation();
private:
    Asura_MoveData_OrientationInterpolation(const Asura_MoveData_OrientationInterpolation &);
public:
    virtual void Reset();
    bool Start(const Asura_Quat &xInitial, const Asura_Move &xOwnerMove);
    bool Update(const float fTimeStep);
    bool Update(const float fTimeStep, const Asura_Quat &xLSMOCurrentOrientation, const Asura_Quat &xLSMOFinalOrientation);
    void Finish();
    // match: 0x00E4D9E0
    // Asura_MoveData_OrientationInterpolation::HasReachedFinal
    bool HasReachedFinal(const Asura_Quat &xCurrent) const { return xCurrent.ApproximatelyEquals(m_xFinal, m_fReachedFinalEpsilon); }
    bool HasExceededDuration() const;
    // match: 0x00E4E3A0
    // Asura_MoveData_OrientationInterpolation::SetInitial
    void SetInitial(const Asura_Quat &xInitial)
    {
        m_bInitialSet = 1;
        m_xInitial = xInitial;
        m_xCurrent = m_xInitial;
        m_xActual = m_xInitial;
    }
    // match: 0x0159CE00
    void SetInitial(const Asura_Matrix_3x3 &xInitial) { m_bInitialSet = 1; m_xInitial.FromMatrix(xInitial); m_xCurrent = m_xInitial; m_xActual = m_xInitial; }
    // match: 0x01538740
    void SetFinal(const Asura_Quat &xFinal) { m_bFinalSet = true; m_xFinal = xFinal; }
    // match: 0x0159E610
    void SetFinal(const Asura_Matrix_3x3 &xFinal) { m_bFinalSet = 1; m_xFinal.FromMatrix(xFinal); }
    // match: 0x015387C0
    void SetSingularityHintAxis(const Asura_AVector3 &xAxisLS) { m_bHasSingularityHintAxis = true; m_xSingularityHintAxis = xAxisLS; }
    // match: 0x01538840
    void SetDuration(const float fDuration) { m_bDurationBased = true; m_fDuration = fDuration; }
    void SetSpeed(const float);
    void SetHermiteBlend(const bool);
    void SetSnapToFinal(const bool);
    // match: 0x00E5BC10
    bool IsDurationBased() const { return static_cast<bool>(m_bDurationBased); }
    bool IsSpeedBased() const;
    // match: 0x00E4C930
    bool IsHermiteBlend() const { return static_cast<bool>(m_bHermiteBlend); }
    // match: 0x015388B0
    void SetMovementOffsetOperation(Asura_MoveData_OrientationInterpolation::MovementOffsetOperation eOperation) { m_eMovementOffsetOperation = eOperation; }
    // match: 0x00E4E470
    // Asura_MoveData_OrientationInterpolation::GetMovementOffsetOperation
    Asura_MoveData_OrientationInterpolation::MovementOffsetOperation GetMovementOffsetOperation() const { return static_cast<MovementOffsetOperation>(m_eMovementOffsetOperation); }
    // match: 0x00E5BC60
    const Asura_Quat &GetInitial() const { return m_xInitial; }
    // match: 0x00E5BCA0
    const Asura_Quat &GetCurrent() const { return m_xCurrent; }
    // match: 0x00E5BCE0
    const Asura_Quat &GetFinal() const { return m_xFinal; }
    // match: 0x00E5BD20
    const Asura_Quat &GetMovementOffsetCurrent() const { return m_xMovementOffsetCurrent; }
    // match: 0x00E5BD60
    const Asura_Quat &GetMovementOffsetFinal() const { return m_xMovementOffsetFinal; }
    // match: 0x00E5BDA0
    const Asura_Quat &GetActual() const { return m_xActual; }
    // match: 0x00E5BDE0
    float GetTimer() const { return m_fTimer; }
    // match: 0x00E5BE20
    float GetDuration() const { return m_fDuration; }
    // match: 0x00E5BE60
    float GetParametricTimer() const { return m_fTimer / m_fDuration; }
    float GetSpeed() const;
protected:
    void CalculateWSSlerp(const float fParametricTimer, const Asura_Quat &xFinalOrientation, Asura_Quat &xCurrentOrientation) const;
    bool UpdateDurationBased();
    bool UpdateDurationBased(const float fParametricTimer, const Asura_Quat &xLSMOCurrentOrientation, const Asura_Quat &xLSMOFinalOrientation);
    bool UpdateDurationBased(const Asura_Quat &xLSMOCurrentOrientation, const Asura_Quat &xLSMOFinalOrientation);
    bool UpdateSpeedBased(const float fTimeStep);
public:
    typedef Asura_MoveData PARENT;
private:
    /* 0x000C */ Asura_Quat m_xInitial;
    /* 0x001C */ Asura_Quat m_xCurrent;
    /* 0x002C */ Asura_Quat m_xFinal;
    /* 0x003C */ Asura_Quat m_xMovementOffsetCurrent;
    /* 0x004C */ Asura_Quat m_xMovementOffsetFinal;
    /* 0x005C */ Asura_Quat m_xActual;
    /* 0x006C */ Asura_Quat m_xInitialLSMO;
    /* 0x007C */ float m_fReachedFinalEpsilon;
    /* 0x0080 */ float m_fTimer;
    /* 0x0084 */ float m_fDuration;
    /* 0x0088 */ float m_fSpeed;
    /* 0x0090 */ Asura_AVector3 m_xSingularityAxis;
    /* 0x00A0 */ Asura_AVector3 m_xSingularityHintAxis;
    /* 0x00B0 */ float m_fSingularityAngle;
    union {
        /* 0x00B4 */ unsigned int m_uFlags;
        struct {
            /* 0x00B4:0 */ unsigned int m_bInitialSet : 1;
            /* 0x00B4:1 */ unsigned int m_bFinalSet : 1;
            /* 0x00B4:2 */ unsigned int m_bSnapToFinal : 1;
            /* 0x00B4:3 */ unsigned int m_bDurationBased : 1;
            /* 0x00B4:4 */ unsigned int m_bSpeedBased : 1;
            /* 0x00B4:5 */ unsigned int m_bHermiteBlend : 1;
            /* 0x00B4:6 */ unsigned int m_bHasSingularityHintAxis : 1;
            /* 0x00B4:7 */ unsigned int m_eMovementOffsetOperation : 4;
        };
    };
    Asura_MoveData_OrientationInterpolation &operator=(const Asura_MoveData_OrientationInterpolation &);
};
