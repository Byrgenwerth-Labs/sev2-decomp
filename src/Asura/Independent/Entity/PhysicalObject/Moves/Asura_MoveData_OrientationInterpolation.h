#pragma once

#include "Entity/PhysicalObject/Moves/Asura_MoveData.h"

class Asura_AVector3;
class Asura_Matrix_3x3;
class Asura_Move;
class Asura_Quat;

// pdbx: 0x7BC7, 192 bytes, vtable 0x0195425C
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
    void SetInitial(const Asura_Matrix_3x3 &xInitial);
    void SetFinal(const Asura_Quat &xFinal);
    void SetFinal(const Asura_Matrix_3x3 &xFinal);
    void SetSingularityHintAxis(const Asura_AVector3 &xAxisLS);
    void SetDuration(const float fDuration);
    void SetSpeed(const float);
    void SetHermiteBlend(const bool);
    void SetSnapToFinal(const bool);
    bool IsDurationBased() const;
    bool IsSpeedBased() const;
    // match: 0x00E4C930
    // Asura_MoveData_OrientationInterpolation::IsHermiteBlend
    bool IsHermiteBlend() const { return static_cast<bool>(m_bHermiteBlend); }
    void SetMovementOffsetOperation(Asura_MoveData_OrientationInterpolation::MovementOffsetOperation eOperation);
    // match: 0x00E4E470
    // Asura_MoveData_OrientationInterpolation::GetMovementOffsetOperation
    Asura_MoveData_OrientationInterpolation::MovementOffsetOperation GetMovementOffsetOperation() const { return static_cast<MovementOffsetOperation>(m_eMovementOffsetOperation); }
    const Asura_Quat &GetInitial() const;
    const Asura_Quat &GetCurrent() const;
    const Asura_Quat &GetFinal() const;
    const Asura_Quat &GetMovementOffsetCurrent() const;
    const Asura_Quat &GetMovementOffsetFinal() const;
    const Asura_Quat &GetActual() const;
    float GetTimer() const;
    float GetDuration() const;
    float GetParametricTimer() const;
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
