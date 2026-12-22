#pragma once

#include "Asura_MoveData.h"





















































// vtable: 0x01954610
class Asura_MoveData_PositionInterpolation : public Asura_MoveData {
public:
    enum MovementOffsetOperation {
        IGNORE_MOVEMENT_OFFSET = 0,
        ADD_MOVEMENT_OFFSET = 1,
        SUBTRACT_MOVEMENT_OFFSET = 2,
        STRETCH_MOVEMENT_OFFSET = 3,
        MAX_MOVEMENT_OFFSET_OPERATIONS = 4
    };
    enum VelocityOperation {
        IGNORE_VELOCITY = 0,
        ADD_VELOCITY = 1,
        MAX_VELOCITY_OPERATIONS = 2
    };
    Asura_MoveData_PositionInterpolation();
    virtual void Reset();
    bool Start(const Asura_AVector3 &);
    bool Update(const float, const Asura_AVector3 &, const Asura_AVector3 &, const Asura_Quat &, const Asura_Quat &);
    bool Update(const float);
    bool UpdateUsingVelocity(const float, const Asura_AVector3 &);
    void Finish();
    bool HasReachedFinal(const Asura_AVector3 &) const;
    bool HasExceededDuration() const;
    // match: 0x0159CED0
    void SetInitial(const Asura_Vector_3 &xInitial) { m_bInitialSet = true; m_xInitial = xInitial; m_xCurrent = m_xInitial; m_xActual = m_xInitial; }
    // match: 0x00E50430
    void SetInitial(const Asura_AVector3 &xInitial) { m_bInitialSet = true; m_xInitial = xInitial; m_xCurrent = m_xInitial; m_xActual = m_xInitial; }
    // match: 0x01538920
    void SetFinal(const Asura_Vector_3 &xFinal) { m_bFinalSet = true; m_xFinal = xFinal; }
    void SetFinal(const Asura_AVector3 &xFinal) { m_bFinalSet = true; m_xFinal = xFinal; } // match: 0x015A3120
    // match: 0x01538AB0
    void SetDuration(const float fDuration) { m_bDurationBased = true; m_fDuration = fDuration; }
    void SetSpeed(const float);
    // match: 0x00E5BEB0
    bool IsDurationBased() const { return static_cast<bool>(m_bDurationBased); }
    // match: 0x00E5BF00
    bool IsSpeedBased() const { return static_cast<bool>(m_bSpeedBased); }
    // match: 0x01538B20
    void SetMovementOffsetOperation(const MovementOffsetOperation eOperation) { m_eMovementOffsetOperation = eOperation; }
    // match: 0x00E580A0
    MovementOffsetOperation GetMovementOffsetOperation() const { return static_cast<MovementOffsetOperation>(m_eMovementOffsetOperation); }
    void SetVelocityOperation(const VelocityOperation);
    // match: 0x00E5D0C0
    VelocityOperation GetVelocityOperation() const { return static_cast<VelocityOperation>(m_eVelocityOperation); }
    // match: 0x00E5BF50
    const Asura_AVector3 &GetInitial() const { return m_xInitial; }
    // match: 0x00E5BF90
    const Asura_AVector3 &GetCurrent() const { return m_xCurrent; }
    // match: 0x00E5BFD0
    const Asura_AVector3 &GetFinal() const { return m_xFinal; }
    // match: 0x00E5C010
    const Asura_AVector3 &GetMovementOffsetCurrent() const { return m_xMovementOffsetCurrent; }
    // match: 0x00E5C050
    const Asura_AVector3 &GetMovementOffsetFinal() const { return m_xMovementOffsetFinal; }
    // match: 0x00E5C090
    const Asura_AVector3 &GetActual() const { return m_xActual; }
    // match: 0x00E5C0D0
    float GetTimer() const { return m_fTimer; }
    // match: 0x00E5C110
    float GetDuration() const { return m_fDuration; }
    // match: 0x00E5C150
    float GetParametricTimer() const { return m_fTimer / m_fDuration; }
    // match: 0x00E5C1A0
    float GetSpeed() const { return m_fSpeed; }
protected:
    bool UpdateDurationBased(const Asura_AVector3 &, const Asura_AVector3 &, const Asura_Quat &, const Asura_Quat &);
    bool UpdateDurationBased(const float, const Asura_AVector3 &, const Asura_AVector3 &, const Asura_Quat &, const Asura_Quat &);
    bool UpdateDurationBased();
    bool UpdateSpeedBased(const float);
    typedef Asura_MoveData PARENT;
private:
    Asura_AVector3 m_xInitial;
    Asura_AVector3 m_xCurrent;
    Asura_AVector3 m_xFinal;
    Asura_AVector3 m_xMovementOffsetCurrent;
    Asura_AVector3 m_xMovementOffsetFinal;
    Asura_AVector3 m_xActual;
    float m_fReachedFinalEpsilon;
    float m_fTimer;
    float m_fDuration;
    float m_fSpeed;
    union {
        unsigned int m_uFlags;
        struct {
            unsigned int m_bInitialSet : 1;
            unsigned int m_bFinalSet : 1;
            unsigned int m_bSnapToFinal : 1;
            unsigned int m_bDurationBased : 1;
            unsigned int m_bSpeedBased : 1;
            unsigned int m_eMovementOffsetOperation : 4;
            unsigned int m_eVelocityOperation : 2;
        };
    };

    Asura_MoveData_PositionInterpolation(const Asura_MoveData_PositionInterpolation &);
    Asura_MoveData_PositionInterpolation &operator=(const Asura_MoveData_PositionInterpolation &);
};

