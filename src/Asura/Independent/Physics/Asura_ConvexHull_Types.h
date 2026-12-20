#pragma once

#include "Core/Asura_Maths.h"



























class Asura_ConvexHull_AABB {
public:
    // match: 0x013AB8D0
    Asura_ConvexHull_AABB(const Asura_Bounding_Box &xAABB)
        : m_xCentre(xAABB.CalculateCentre()),
          m_xHalfExtents((xAABB.MaxX - xAABB.MinX) * 0.5f,
                         (xAABB.MaxY - xAABB.MinY) * 0.5f,
                         (xAABB.MaxZ - xAABB.MinZ) * 0.5f)
    { }

    Asura_ConvexHull_AABB(const Asura_Vector_3 &, const Asura_Vector_3 &);



    // match: 0x013AD710
    Asura_Vector_3 GetSupportPoint(const Asura_Vector_3 &xAxis) const
    {


        const float fX = xAxis.x;
        const float fY = xAxis.y;
        const float fZ = xAxis.z;

        Asura_Vector_3 xPoint(m_xCentre);
        Asura_Vector_3 xHalfExtents(m_xHalfExtents);


        xPoint.x += fX >= 0.0f ? -xHalfExtents.x : xHalfExtents.x;
        xPoint.y += fY >= 0.0f ? -xHalfExtents.y : xHalfExtents.y;
        xPoint.z += fZ >= 0.0f ? -xHalfExtents.z : xHalfExtents.z;

        return xPoint;
    }
    // match: 0x013AD910
    Asura_Vector_3 GetCentre() const
    {
        return m_xCentre;
    }

private:
    Asura_Vector_3 m_xCentre;
    Asura_Vector_3 m_xHalfExtents;
};

















































































class Asura_ConvexHull_Cylinder {
public:
    // match: 0x00CC4A60
    Asura_ConvexHull_Cylinder(const Asura_Vector_3 &xBottom, const Asura_Vector_3 &xAxis,
                              float fRadius, float fHeight)
        : m_xCentre(xBottom + xAxis * (fHeight * 0.5f)),
          m_xAxis(xAxis),
          m_fRadius(fRadius),
          m_fHalfHeight(fHeight * 0.5f)
    { }
    // match: 0x00CC5670
    Asura_Vector_3 GetSupportPoint(const Asura_Vector_3 &xAxis) const
    {


        Asura_Vector_3 xDirection(xAxis);
        Asura_Vector_3 xPoint(m_xCentre);
        Asura_Vector_3 xCylinderAxis(m_xAxis);



        float fDot = xCylinderAxis * xDirection;

        Asura_Vector_3 xProjectedDir = xDirection - xCylinderAxis * fDot;










        float fMag = xProjectedDir.Magnitude();
        if (fMag > 0.0001f) {

            xProjectedDir /= fMag;
            xPoint -= xProjectedDir * m_fRadius;
        }






        Asura_Vector_3 xOffset = xCylinderAxis * m_fHalfHeight;


        xPoint.x += fDot >= 0.0f ? -xOffset.x : xOffset.x;
        xPoint.y += fDot >= 0.0f ? -xOffset.y : xOffset.y;
        xPoint.z += fDot >= 0.0f ? -xOffset.z : xOffset.z;

        return xPoint;
    }
    // match: 0x00CC5970
    Asura_Vector_3 GetCentre() const
    {
        return m_xCentre;
    }

private:
    Asura_Vector_3 m_xCentre;
    Asura_Vector_3 m_xAxis;
    float m_fRadius;
    float m_fHalfHeight;
};
