#pragma once

#include "Core/Asura_Maths.h"

class Asura_Frustum {
public:
    enum Vertex {
        TOP_LEFT_NEAR = 0,
        TOP_RIGHT_NEAR = 1,
        BOTTOM_LEFT_NEAR = 2,
        BOTTOM_RIGHT_NEAR = 3,
        TOP_LEFT_FAR = 4,
        TOP_RIGHT_FAR = 5,
        BOTTOM_LEFT_FAR = 6,
        BOTTOM_RIGHT_FAR = 7,
        MAX_VERTICES = 8
    };

    enum Edge {
        TOP_NEAR = 0,
        BOTTOM_NEAR = 1,
        LEFT_NEAR = 2,
        RIGHT_NEAR = 3,
        TOP_FAR = 4,
        BOTTOM_FAR = 5,
        LEFT_FAR = 6,
        RIGHT_FAR = 7,
        TOP_LEFT = 8,
        BOTTOM_LEFT = 9,
        TOP_RIGHT = 10,
        BOTTOM_RIGHT = 11,
        MAX_EDGES = 12
    };

    enum Plane {
        NEAR_PLANE = 0,
        FAR_PLANE = 1,
        TOP_PLANE = 2,
        BOTTOM_PLANE = 3,
        LEFT_PLANE = 4,
        RIGHT_PLANE = 5,
        MAX_PLANES = 6
    };

    Asura_Frustum();
private:
    Asura_Frustum(const Asura_Frustum &);
public:
    ~Asura_Frustum();
    void SetForDistance(const float fNearPlane, const float fFarPlane, const float fDistance, const float fWidth, const float fHeight);
    void SetForFOV(const float fNearPlane, const float fFarPlane, const float fTanHalfHorFOV, const float fTanHalfVerFOV);
    void SetForSphere(const float fNearPlane, const float fFarPlane, const float fDistance, const float fRadius);
    void GenerateVertices(Asura_Vector_3 *pxVertices) const;
    void GenerateVertices(Asura_Vector_3 *pxVertices, const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation) const;
    void GenerateVertices(Asura_Vector_3 *pxVertices, const Asura_Vector_3 &xPosition, const Asura_Quat &xOrientation) const;

    // match: 0x00D602D0
    // Asura_Frustum::GetNearPlane
    float GetNearPlane() const { return m_fNearPlane; }

    // match: 0x00D60310
    // Asura_Frustum::GetFarPlane
    float GetFarPlane() const { return m_fFarPlane; }

    // match: 0x00D60350
    // Asura_Frustum::GetTanHorizontalFOV
    float GetTanHorizontalFOV() const { return m_fTanHalfHorFOV; }

    // match: 0x00D60390
    // Asura_Frustum::GetTanVerticalFOV
    float GetTanVerticalFOV() const { return m_fTanHalfVerFOV; }

    // match: 0x0115B7D0
    // Asura_Frustum::GetAspectRatio
    float GetAspectRatio() const { return m_fTanHalfHorFOV / m_fTanHalfVerFOV; }

    float GetHorizontalFOVInDegrees() const;
    float GetVerticalFOVInDegrees() const;
    float GetHorizontalFOVInRadians() const;
    float GetVerticalFOVInRadians() const;
    void GetBoundingBox(Asura_Bounding_Box &xBoundingBox, const Asura_Matrix_3x3 &xOrientation, const Asura_Vector_3 &xPosition) const;
    void GetBoundingBox(Asura_Bounding_Box &xBoundingBox, const Asura_Quat &xOrientation, const Asura_Vector_3 &xPosition) const;
    float GetBoundingSphere(Asura_Vector_3 &xCentre) const;
    float GetBoundingSphere(Asura_Vector_3 &xCentre, const Asura_Matrix_3x3 &xOrientation, const Asura_Vector_3 &xPosition) const;
    float GetBoundingSphere(Asura_Vector_3 &xCentre, const Asura_Quat &xOrientation, const Asura_Vector_3 &xPosition) const;
    void GetClosestVertex(const Asura_Vector_3 &xTo, Asura_Vector_3 &xClosestVertex) const;
    void GetProjectionMatrix(Asura_AMatrix4x4 &xOut) const;

private:
    float m_fNearPlane;
    float m_fFarPlane;
    float m_fTanHalfHorFOV;
    float m_fTanHalfVerFOV;
    Asura_Frustum &operator=(const Asura_Frustum &);
};

// match: 0x00D5B300
inline Asura_Frustum::Asura_Frustum() {}
// match: 0x00D5B340
inline Asura_Frustum::~Asura_Frustum() {}
