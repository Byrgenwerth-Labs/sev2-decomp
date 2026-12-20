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

















































































class Asura_ConvexHull_OBB {
public:
    // match: 0x00CC4860
    Asura_ConvexHull_OBB(const Asura_OBB &xOBB)
    {
        Asura_Matrix_3x3 xOrient;
        xOBB.GetOrientation().ToMat3(xOrient);
        Asura_Vector_3 xHalfExtents(xOBB.GetHalfExtents());
        m_xCentre = Asura_Vector_3(xOBB.GetCentre());
        m_xOffsetX = xOrient.GetColumn0() * xHalfExtents.GetX();
        m_xOffsetY = xOrient.GetColumn1() * xHalfExtents.GetY();
        m_xOffsetZ = xOrient.GetColumn2() * xHalfExtents.GetZ();
    }
    Asura_ConvexHull_OBB(const Asura_Vector_3 &, const Asura_Vector_3 &, const Asura_Matrix_3x3 &);
    // match: 0x00CC5400
    Asura_Vector_3 GetSupportPoint(const Asura_Vector_3 &xAxis) const
    {
        const float fX = xAxis * m_xOffsetX;
        const float fY = xAxis * m_xOffsetY;
        const float fZ = xAxis * m_xOffsetZ;
        Asura_Vector_3 xPoint(m_xCentre);
        xPoint += (fX >= 0.0f) ? -m_xOffsetX : m_xOffsetX;
        xPoint += (fY >= 0.0f) ? -m_xOffsetY : m_xOffsetY;
        xPoint += (fZ >= 0.0f) ? -m_xOffsetZ : m_xOffsetZ;
        return xPoint;
    }
    // match: 0x00CC5610
    Asura_Vector_3 GetCentre() const
    {
        return m_xCentre;
    }
private:
    Asura_Vector_3 m_xCentre;
    Asura_Vector_3 m_xOffsetX;
    Asura_Vector_3 m_xOffsetY;
    Asura_Vector_3 m_xOffsetZ;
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

class Asura_ConvexHull_Mesh {
public:
    // match: 0x01145140
    Asura_ConvexHull_Mesh(const Asura_Vector_3 *pxVertices, unsigned int uNumberOfVertices)
        : m_pxVertices(pxVertices), m_uNumberOfVertices(uNumberOfVertices)
    {
        m_xCentre.Zero();
        for (unsigned int u = 0; u < m_uNumberOfVertices; ++u) {
            m_xCentre += m_pxVertices[u];
        }
        m_xCentre /= static_cast<float>(m_uNumberOfVertices);
    }
    // match: 0x01149DC0
    Asura_Vector_3 GetSupportPoint(const Asura_Vector_3 &xAxis) const
    {
        Asura_Vector_3 xLocalAxis(xAxis);
        float fMinDot = m_pxVertices[0] * xLocalAxis;
        Asura_Vector_3 xSupport(m_pxVertices[0]);
        for (unsigned int u = 1; u < m_uNumberOfVertices; ++u) {
            Asura_Vector_3 xVertex(m_pxVertices[u]);
            float fDot = xVertex * xLocalAxis;
            float fSelectValue = fMinDot - fDot;
            xSupport.x = (fSelectValue >= 0.0f) ? xVertex.x : xSupport.x;
            xSupport.y = (fSelectValue >= 0.0f) ? xVertex.y : xSupport.y;
            xSupport.z = (fSelectValue >= 0.0f) ? xVertex.z : xSupport.z;
            fMinDot = (fSelectValue >= 0.0f) ? fDot : fMinDot;
        }
        return xSupport;
    }
    // match: 0x0114A050
    Asura_Vector_3 GetCentre() const
    {
        return m_xCentre;
    }
private:
    Asura_Vector_3 m_xCentre;
    const Asura_Vector_3 *m_pxVertices;
    unsigned int m_uNumberOfVertices;
};

class Asura_ConvexHull_CameraFrustum {
public:
    // match: 0x0114A6C0
    Asura_ConvexHull_CameraFrustum()
    {
        for (unsigned int u = 0; u < 5; ++u) {
            m_axVertices[u].Zero();
        }
        m_xCentre.Zero();
    }
    Asura_ConvexHull_CameraFrustum(float, float, const Asura_Vector_3 &, const Asura_Matrix_3x3 &);
    // match: 0x011455B0
    void Set(float fTanHalfHorFOV, float fTanHalfVerFOV, const Asura_Vector_3 &xCameraPos, const Asura_Matrix_3x3 &xCameraOri)
    {
        const float fFarPlane = 2000.0f;
        const float fFarPlaneHalfX = fFarPlane * fTanHalfHorFOV;
        const float fFarPlaneHalfY = fFarPlane * fTanHalfVerFOV;
        for (unsigned int u = 0; u < 4; ++u) {
            m_axVertices[u].x = (u & 1) ? -fFarPlaneHalfX : fFarPlaneHalfX;
            m_axVertices[u].y = (u & 2) ? -fFarPlaneHalfY : fFarPlaneHalfY;
            m_axVertices[u].z = fFarPlane;
        }
        m_axVertices[4].Zero();
        m_xCentre.Zero();
        for (unsigned int u = 0; u < 5; ++u) {
            m_axVertices[u] = m_axVertices[u] * xCameraOri + xCameraPos;
            m_xCentre += m_axVertices[u];
        }
        m_xCentre = m_xCentre * 0.2f;
    }
    // match: 0x0114A0B0
    Asura_Vector_3 GetSupportPoint(const Asura_Vector_3 &xAxis) const
    {
        Asura_Vector_3 xLocalAxis(xAxis);
        float fMinDot = m_axVertices[0] * xLocalAxis;
        Asura_Vector_3 xSupport(m_axVertices[0]);
        for (unsigned int u = 1; u < 5; ++u) {
            Asura_Vector_3 xVertex(m_axVertices[u]);
            float fDot = xVertex * xLocalAxis;
            float fSelectValue = fMinDot - fDot;
            xSupport.x = (fSelectValue >= 0.0f) ? xVertex.x : xSupport.x;
            xSupport.y = (fSelectValue >= 0.0f) ? xVertex.y : xSupport.y;
            xSupport.z = (fSelectValue >= 0.0f) ? xVertex.z : xSupport.z;
            fMinDot = (fSelectValue >= 0.0f) ? fDot : fMinDot;
        }
        return xSupport;
    }
    // match: 0x0114A330
    Asura_Vector_3 GetCentre() const
    {
        return m_xCentre;
    }
private:
    Asura_Vector_3 m_axVertices[5];
    Asura_Vector_3 m_xCentre;
};
