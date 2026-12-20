#pragma once

#include "Core/Asura_Maths.h"

// vtable: 0x01925024
class Asura_Frustum_Planes {
    enum Plane {
        PLANE_NEAR = 0,
        PLANE_LEFT = 1,
        PLANE_RIGHT = 2,
        PLANE_BOTTOM = 3,
        PLANE_TOP = 4,
        NUM_PLANES = 5
    };
public:
    Asura_Frustum_Planes();
    virtual ~Asura_Frustum_Planes(); // vtable +0x00
    void PositionChanged(const Asura_Vector_3 &);
    const Asura_Vector_3 &GetPlaneNormal(const Plane) const;
    void SetPlaneNormal(const Plane, const Asura_Vector_3 &);
    const Asura_Vector_3 &GetAbsPlaneNormal(const Plane) const;
    void DoAbsPlaneNormal(const Plane);
    float GetPlaneConstant(const Plane) const;
    void SetPlaneConstant(const Plane, float);
    float CalculateDistanceToPlane(const Plane, const Asura_Vector_3 &) const;
private:
    Asura_Vector_3 m_axPlaneNormal[NUM_PLANES];
    Asura_Vector_3 m_axAbsPlaneNormal[NUM_PLANES];
    float m_afPlaneConstant[NUM_PLANES];
};
