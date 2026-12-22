#include "Rendering/Asura_Frustum.h"










































// match: 0x0115A970
// Asura_Frustum::GenerateVertices
void Asura_Frustum::GenerateVertices(Asura_Vector_3 *pxVertices) const
{
    const float fWidthAtNearPlane = m_fNearPlane * m_fTanHalfHorFOV;
    const float fHeightAtNearPlane = m_fNearPlane * m_fTanHalfVerFOV;
    const float fWidthAtFarPlane = m_fFarPlane * m_fTanHalfHorFOV;
    const float fHeightAtFarPlane = m_fFarPlane * m_fTanHalfVerFOV;

    for (unsigned int u = 0; u < 4; ++u, ++pxVertices) {
        const float fNearX = ((u & 1) == 0) ? fWidthAtNearPlane : -fWidthAtNearPlane;
        const float fNearY = ((u & 2) == 0) ? fHeightAtNearPlane : -fHeightAtNearPlane;
        const float fFarX = ((u & 1) == 0) ? fWidthAtFarPlane : -fWidthAtFarPlane;
        const float fFarY = ((u & 2) == 0) ? fHeightAtFarPlane : -fHeightAtFarPlane;

        (*pxVertices)[0] = fNearX;
        (*pxVertices)[1] = fNearY;
        (*pxVertices)[2] = m_fNearPlane;

        pxVertices[4][0] = fFarX;
        pxVertices[4][1] = fFarY;
        pxVertices[4][2] = m_fFarPlane;
    }
}














// match: 0x0115AC00
// Asura_Frustum::GenerateVertices
void Asura_Frustum::GenerateVertices(Asura_Vector_3 *pxVertices, const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation) const
{
    GenerateVertices(pxVertices);

    for (unsigned int u = 0; u < MAX_VERTICES; ++u, ++pxVertices) {
        *pxVertices = (*pxVertices * xOrientation) + xPosition;
    }
}












// match: 0x0115ACC0
// Asura_Frustum::GenerateVertices
void Asura_Frustum::GenerateVertices(Asura_Vector_3 *pxVertices, const Asura_Vector_3 &xPosition, const Asura_Quat &xOrientation) const
{
    GenerateVertices(pxVertices);

    for (unsigned int u = 0; u < MAX_VERTICES; ++u, ++pxVertices) {
        *pxVertices = xOrientation.RotateVector(*pxVertices);
        *pxVertices += xPosition;
    }
}






























// match: 0x0115AD80
// Asura_Frustum::SetForDistance
void Asura_Frustum::SetForDistance(const float fNearPlane, const float fFarPlane, const float fDistance, const float fWidth, const float fHeight)
{
    m_fNearPlane = fNearPlane;
    m_fFarPlane = fFarPlane;

    m_fTanHalfHorFOV = (fWidth * 0.5f) / fDistance;
    m_fTanHalfVerFOV = (fHeight * 0.5f) / fDistance;
}













// match: 0x0115AE20
// Asura_Frustum::SetForFOV
void Asura_Frustum::SetForFOV(const float fNearPlane, const float fFarPlane, const float fTanHalfHorFOV, const float fTanHalfVerFOV)
{
    m_fNearPlane = fNearPlane;
    m_fFarPlane = fFarPlane;

    m_fTanHalfHorFOV = fTanHalfHorFOV;
    m_fTanHalfVerFOV = fTanHalfVerFOV;
}




















// match: 0x0115AEA0
// Asura_Frustum::SetForSphere
void Asura_Frustum::SetForSphere(const float fNearPlane, const float fFarPlane, const float fDistance, const float fRadius)
{
    const float fSinAlpha = fRadius / fDistance;
    const float xAlpha = Asura_Maths::ArcSine(fSinAlpha);
    const float fCosAlpha = Asura_Maths::Cosine(xAlpha);
    const float fDz = fRadius * fSinAlpha;
    const float fDx = fRadius * fCosAlpha;
    const float fWidth = fDx * 2.0f;
    const float fHeight = fDx * 2.0f;

    SetForDistance(fNearPlane, fFarPlane, fDistance - fDz, fWidth, fHeight);
}












// match: 0x0115AFC0
// Asura_Frustum::GetBoundingBox
void Asura_Frustum::GetBoundingBox(Asura_Bounding_Box &xBoundingBox, const Asura_Matrix_3x3 &xOrientation, const Asura_Vector_3 &xPosition) const
{
    Asura_Vector_3 axVertices[MAX_VERTICES];

    xBoundingBox.Reset();
    GenerateVertices(axVertices, xPosition, xOrientation);

    for (unsigned int v = 0; v < MAX_VERTICES; ++v) {
        xBoundingBox.Set(axVertices[v]);
    }
}












// match: 0x0115B0C0
// Asura_Frustum::GetBoundingBox
void Asura_Frustum::GetBoundingBox(Asura_Bounding_Box &xBoundingBox, const Asura_Quat &xOrientation, const Asura_Vector_3 &xPosition) const
{
    Asura_Vector_3 axVertices[MAX_VERTICES];

    xBoundingBox.Reset();
    GenerateVertices(axVertices, xPosition, xOrientation);

    for (unsigned int v = 0; v < MAX_VERTICES; ++v) {
        xBoundingBox.Set(axVertices[v]);
    }
}










// match: 0x0115B1C0
// Asura_Frustum::GetBoundingSphere
float Asura_Frustum::GetBoundingSphere(Asura_Vector_3 &xCentre) const
{
    Asura_Vector_3 xDifference;

    {
        const float fDepth = m_fFarPlane - m_fNearPlane;
        const float fNearX = m_fTanHalfHorFOV * m_fNearPlane;
        const float fNearY = m_fTanHalfVerFOV * m_fNearPlane;
        const float fFarX = m_fTanHalfHorFOV * m_fFarPlane;
        const float fFarY = m_fTanHalfVerFOV * m_fFarPlane;
        const float fZ1 = (fDepth * fDepth + fFarX * fFarX + fFarY * fFarY - fNearX * fNearX - fNearY * fNearY) / (2.0f * fDepth);

        if ((m_fNearPlane + fZ1) < m_fFarPlane) {
            xCentre[0] = 0.0f;
            xCentre[1] = 0.0f;
            xCentre[2] = m_fNearPlane + fZ1;
        } else {
            xCentre[0] = 0.0f;
            xCentre[1] = 0.0f;
            xCentre[2] = m_fFarPlane;
        }

        xDifference = xCentre - Asura_Vector_3(fFarX, fFarY, m_fFarPlane);
        return xDifference.Magnitude();
    }

}


















































// match: 0x0115B470
// Asura_Frustum::GetBoundingSphere
float Asura_Frustum::GetBoundingSphere(Asura_Vector_3 &xCentre, const Asura_Matrix_3x3 &xOrientation, const Asura_Vector_3 &xPosition) const
{
    const float fRadius = GetBoundingSphere(xCentre);

    xCentre = (xCentre * xOrientation) + xPosition;

    return fRadius;
}













// match: 0x0115B510
// Asura_Frustum::GetBoundingSphere
float Asura_Frustum::GetBoundingSphere(Asura_Vector_3 &xCentre, const Asura_Quat &xOrientation, const Asura_Vector_3 &xPosition) const
{
    const float fRadius = GetBoundingSphere(xCentre);

    xCentre = xOrientation.RotateVector(xCentre);
    xCentre += xPosition;

    return fRadius;
}












// match: 0x0115B5A0
// Asura_Frustum::GetClosestVertex
void Asura_Frustum::GetClosestVertex(const Asura_Vector_3 &xTo, Asura_Vector_3 &xClosestVertex) const
{
    float fClosestDistanceSquared = LargeFloat;
    unsigned int uClosestIndex = 0;
    Asura_Vector_3 axVertices[MAX_VERTICES];

    GenerateVertices(axVertices);

    for (unsigned int u = 0; u < MAX_VERTICES; ++u) {
        Asura_Vector_3 xDifference = axVertices[u] - xTo;
        const float fDistanceSquared = xDifference.MagnitudeSquared();

        if (fDistanceSquared < fClosestDistanceSquared) {
            fClosestDistanceSquared = fDistanceSquared;
            uClosestIndex = u;
        }
    }

    xClosestVertex = axVertices[uClosestIndex];
}












// match: 0x0115B740
// Asura_Frustum::GetProjectionMatrix
void Asura_Frustum::GetProjectionMatrix(Asura_AMatrix4x4 &xOut) const
{
    xOut.SetPerspectiveForLH(GetVerticalFOVInRadians(), GetAspectRatio(), GetNearPlane(), GetFarPlane());
}










// match: 0x0115B820
// Asura_Frustum::GetHorizontalFOVInDegrees
float Asura_Frustum::GetHorizontalFOVInDegrees() const
{
    float xAngle = Asura_Maths::ArcTangent(m_fTanHalfHorFOV, 1.0f);
    return 2.0f * Asura_Maths::RadToDeg(xAngle);
}











// match: 0x0115B8A0
// Asura_Frustum::GetVerticalFOVInDegrees
float Asura_Frustum::GetVerticalFOVInDegrees() const
{
    float xAngle = Asura_Maths::ArcTangent(m_fTanHalfVerFOV, 1.0f);
    return 2.0f * Asura_Maths::RadToDeg(xAngle);
}











// match: 0x0115B920
// Asura_Frustum::GetHorizontalFOVInRadians
float Asura_Frustum::GetHorizontalFOVInRadians() const
{
    float xAngle = Asura_Maths::ArcTangent(m_fTanHalfHorFOV, 1.0f);
    return 2.0f * xAngle;
}











// match: 0x0115B9A0
// Asura_Frustum::GetVerticalFOVInRadians
float Asura_Frustum::GetVerticalFOVInRadians() const
{
    float xAngle = Asura_Maths::ArcTangent(m_fTanHalfVerFOV, 1.0f);
    return 2.0f * xAngle;
}
