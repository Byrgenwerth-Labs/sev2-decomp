#pragma once

#include "Asura_MoveData.h"






















































#pragma warning(push)
#pragma warning(disable : 4201 4324)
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
    void SetInitial(const Asura_Vector_3 &);
    // match: 0x00E50430
    void SetInitial(const Asura_AVector3 &xInitial) { m_bInitialSet = true; m_xInitial = xInitial; m_xCurrent = m_xInitial; m_xActual = m_xInitial; }
    void SetFinal(const Asura_Vector_3 &);
    void SetFinal(const Asura_AVector3 &);
    void SetDuration(const float);
    void SetSpeed(const float);
    bool IsDurationBased() const;
    bool IsSpeedBased() const;
    void SetMovementOffsetOperation(const MovementOffsetOperation);
    MovementOffsetOperation GetMovementOffsetOperation() const;
    void SetVelocityOperation(const VelocityOperation);
    VelocityOperation GetVelocityOperation() const;
    const Asura_AVector3 &GetInitial() const;
    const Asura_AVector3 &GetCurrent() const;
    const Asura_AVector3 &GetFinal() const;
    const Asura_AVector3 &GetMovementOffsetCurrent() const;
    const Asura_AVector3 &GetMovementOffsetFinal() const;
    const Asura_AVector3 &GetActual() const;
    float GetTimer() const;
    float GetDuration() const;
    float GetParametricTimer() const;
    float GetSpeed() const;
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
#pragma warning(pop)
