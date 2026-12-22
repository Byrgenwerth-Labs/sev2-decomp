#pragma once

#include "Core/Asura_Maths.h"

// vtable: 0x01925024
class Asura_Frustum_Planes {
public:
    enum Plane {
        PLANE_NEAR = 0,
        PLANE_LEFT = 1,
        PLANE_RIGHT = 2,
        PLANE_BOTTOM = 3,
        PLANE_TOP = 4,
        NUM_PLANES = 5
    };














    // match: 0x00C0E400
    Asura_Frustum_Planes() {}
    // match: 0x00C0E500
    virtual ~Asura_Frustum_Planes() {}
    // match: 0x00C0E6E0
    void PositionChanged(const Asura_Vector_3 &xNewPos)
    {
        for (unsigned int u = 0; u < NUM_PLANES; ++u)
        {
            m_afPlaneConstant[u] = m_axPlaneNormal[u] * xNewPos;
        }
    }

    // match: 0x00D8F460
    const Asura_Vector_3 &GetPlaneNormal(const Plane ePlane) const {
        return m_axPlaneNormal[ePlane];
    }
    // match: 0x00C0EB60
    void SetPlaneNormal(const Plane ePlane, const Asura_Vector_3 &xNormal)
    {
        m_axPlaneNormal[ePlane] = xNormal;
    }

    // match: 0x00D8F4B0
    const Asura_Vector_3 &GetAbsPlaneNormal(const Plane ePlane) const {
        return m_axAbsPlaneNormal[ePlane];
    }
    // match: 0x00C0EBD0
    void DoAbsPlaneNormal(const Plane ePlane)
    {
        m_axAbsPlaneNormal[ePlane] = Asura_Vector_3(Asura_Maths::Abs(m_axPlaneNormal[ePlane].x),
                                                    Asura_Maths::Abs(m_axPlaneNormal[ePlane].y),
                                                    Asura_Maths::Abs(m_axPlaneNormal[ePlane].z));
    }
    // match: 0x00D8F500
    float GetPlaneConstant(const Plane ePlane) const { return m_afPlaneConstant[ePlane]; }
    void SetPlaneConstant(const Plane, float);
    float CalculateDistanceToPlane(const Plane, const Asura_Vector_3 &) const;
private:
    Asura_Vector_3 m_axPlaneNormal[NUM_PLANES];
    Asura_Vector_3 m_axAbsPlaneNormal[NUM_PLANES];
    float m_afPlaneConstant[NUM_PLANES];
};
