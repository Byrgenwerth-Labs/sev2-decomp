#include "Dynamics/Asura_Collision_Object.h"
#include "Core/Asura_LOS.h"

// data: 0x01944F64
static const float g_fPaneThickness = 0.025f;



























// match: 0x00D6BCF0
Asura_Collision_Object::Asura_Collision_Object()
    : m_xBoundingBox()
{
    m_fBoundingRadius = 0.0f;
    m_usOverallFlags = 0;
    m_sOverallMaterial = -1;
    m_uOverallMaterialResponse = 0;
}

// match: 0x00D6BEF0
void Asura_Collision_Object::ResetBB()
{
    if (m_xBoundingBox.MinX == m_xBoundingBox.MaxX) {
        m_xBoundingBox.MaxX += 0.001f;
    }
    if (m_xBoundingBox.MinY == m_xBoundingBox.MaxY) {
        m_xBoundingBox.MaxY += 0.001f;
    }
    if (m_xBoundingBox.MinZ == m_xBoundingBox.MaxZ) {
        m_xBoundingBox.MaxZ += 0.001f;
    }
}

// match: 0x00D6BFD0
int Asura_Collision_Object::FillPolyArray(int iMaxNumber, Asura_Collision_Poly *&pxPolyPtr, const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 *pxOrient) const
{
    if (iMaxNumber <= 0) return 0;
    if (pxPolyPtr == NULL) return 0;

    static int s_iaTriIndex[12][3] = {
        { 0, 4, 5 }, { 1, 0, 5 },
        { 4, 6, 7 }, { 5, 4, 7 },
        { 0, 2, 6 }, { 4, 0, 6 },
        { 3, 7, 6 }, { 2, 3, 6 },
        { 0, 1, 3 }, { 2, 0, 3 },
        { 1, 5, 7 }, { 3, 1, 7 }
    };

    Asura_Vector_3 xCorner[8];
    int iCorner = 0;

    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++) {
            for (int k = 0; k < 2; k++) {
                xCorner[iCorner].x = i ? m_xBoundingBox.MaxX : m_xBoundingBox.MinX;
                xCorner[iCorner].y = j ? m_xBoundingBox.MaxY : m_xBoundingBox.MinY;
                xCorner[iCorner].z = k ? m_xBoundingBox.MaxZ : m_xBoundingBox.MinZ;

                if (pxOrient) {
                    xCorner[iCorner] = xCorner[iCorner] * (*pxOrient);
                }

                xCorner[iCorner] += xPosition;
                iCorner++;
            }
        }
    }

    int iNumberAdded = 0;
    for (int i = 0; i < 12; i++) {
        if (iMaxNumber == iNumberAdded) {
            break;
        }

        pxPolyPtr->Vertex[0] = xCorner[s_iaTriIndex[i][0]];
        pxPolyPtr->Vertex[1] = xCorner[s_iaTriIndex[i][1]];
        pxPolyPtr->Vertex[2] = xCorner[s_iaTriIndex[i][2]];

        pxPolyPtr->Normal = (pxPolyPtr->Vertex[1] - pxPolyPtr->Vertex[0]) ^ (pxPolyPtr->Vertex[2] - pxPolyPtr->Vertex[0]);
        pxPolyPtr->Normal.Normalise();

        pxPolyPtr++;
        iNumberAdded++;
    }

    return iNumberAdded;
}
// match: 0x00D6C410
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
bool Asura_Collision_Object::LOSTestRotatedBB(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrient, const Asura_LOS_InputData *pxInput, Asura_LOS_OutputData *pxOutput) const
{
    if (m_usOverallFlags & pxInput->m_uPolyFlagsToIgnore) {
        return false;
    }

    float fDistance;
    Asura_Vector_3 xCentre = xPosition + m_xBoundingBox.CalculateCentre() * xOrient;

    if (Asura_Maths::RayIntersectsSphere(pxInput->m_xOrigin, pxInput->m_xDirection, xCentre, m_fBoundingRadius, &fDistance, false)) {
        if (pxOutput->m_fDistanceToIntersection > fDistance) {
            Asura_Vector_3 xAlpha(pxInput->m_xOrigin);
            Asura_Vector_3 xBeta(pxInput->m_xDirection);

            xAlpha -= xPosition;

            Asura_Matrix_3x3 xMat(xOrient);
            xMat.Transpose();

            xAlpha = xAlpha * xMat;
            xBeta = xBeta * xMat;

            Asura_Vector_3 xNormal;
            bool bStartedInside;

            if (Asura_Maths::RayIntersectsBoundingBox(xAlpha, xBeta, m_xBoundingBox, &fDistance, NULL, &bStartedInside, &xNormal) && pxOutput->m_fDistanceToIntersection > fDistance) {
                pxOutput->m_fDistanceToIntersection = fDistance;
                pxOutput->m_iHitBoneID = -1;
                pxOutput->m_iHitAttachmentID = -1;
                pxOutput->m_usPolyFlags = m_usOverallFlags;
                pxOutput->m_uMaterialResponseHashID = m_uOverallMaterialResponse;
                pxOutput->m_bStartedInside = bStartedInside;
                pxOutput->m_xNormal = xNormal * xOrient;
                return true;
            }
        }
    }

    return false;
}

// match: 0x00D6C750
bool Asura_Collision_Object::LOSTestSphere(const Asura_Vector_3 &xPosition, const Asura_LOS_InputData *pxInput, Asura_LOS_OutputData *pxOutput) const
{
    if (m_usOverallFlags & pxInput->m_uPolyFlagsToIgnore) {
        return false;
    } else {
        Asura_Vector_3 xCentre = xPosition + m_xBoundingBox.CalculateCentre();

        float fDistance;
        if (Asura_Maths::RayIntersectsSphere(pxInput->m_xOrigin, pxInput->m_xDirection, xCentre, m_fBoundingRadius, &fDistance, false) && pxOutput->m_fDistanceToIntersection > fDistance) {
            Asura_Vector_3 xSphereHitPosition = pxInput->m_xOrigin + (pxInput->m_xDirection * fDistance);

            pxOutput->m_fDistanceToIntersection = fDistance;
            pxOutput->m_iHitBoneID = -1;
            pxOutput->m_iHitAttachmentID = -1;
            pxOutput->m_usPolyFlags = m_usOverallFlags;
            pxOutput->m_uMaterialResponseHashID = m_uOverallMaterialResponse;
            pxOutput->m_xNormal = xSphereHitPosition - xCentre;
            pxOutput->m_xNormal.Normalise();

            return true;
        } else {
            return false;
        }
    }
}

// match: 0x00D6C970
Asura_Collision_Box::Asura_Collision_Box(float fMinX, float fMaxX, float fMinY, float fMaxY, float fMinZ, float fMaxZ)
{
    m_xBoundingBox.MinX = fMinX;
    m_xBoundingBox.MaxX = fMaxX;

    m_xBoundingBox.MinY = fMinY;
    m_xBoundingBox.MaxY = fMaxY;

    m_xBoundingBox.MinZ = fMinZ;
    m_xBoundingBox.MaxZ = fMaxZ;

    ResetBB();
    CalculateRadius();
}

// match: 0x00D6CB20
Asura_Collision_Box::Asura_Collision_Box(const Asura_Bounding_Box &xBB)
{
    m_xBoundingBox = xBB;
    ResetBB();
    CalculateRadius();
}

// match: 0x00D6CBD0
void Asura_Collision_Box::ChangeBB(const Asura_Bounding_Box &xBB)
{
    m_xBoundingBox = xBB;
    ResetBB();
    CalculateRadius();
}

// match: 0x00D6CC70
void Asura_Collision_Box::CalculateRadius()
{
    Asura_Vector_3 xCentre = m_xBoundingBox.CalculateCentre();
    Asura_Vector_3 xCorner(m_xBoundingBox.MaxX, m_xBoundingBox.MaxY, m_xBoundingBox.MaxZ);

    xCorner -= xCentre;
    m_fBoundingRadius = xCorner.Magnitude();
}

// match: 0x00D6CD70
Asura_Collision_HeightBox::Asura_Collision_HeightBox(float fMinX, float fMaxX, float fMinY, float fMaxY, float fMinZ, float fMaxZ)
    : Asura_Collision_Box(fMinX, fMaxX, fMinY, fMaxY, fMinZ, fMaxZ)
{
}

























































































































































// match: 0x00D6CEE0
void Asura_Collision_HeightBox::SetHeight(float fHeight)
{
    ASURA_ASSERT(fHeight>=0.0f, "Negative height");
    if (fHeight != m_xBoundingBox.MaxY) {
        m_xBoundingBox.MaxY = fHeight;
        CalculateRadius();
    }
}

// match: 0x00D6CFC0
Asura_Collision_Pane::Asura_Collision_Pane(float fSizeX, float fSizeY)
    : Asura_Collision_Box(0.0f, 0.0f, 0.0f, 0.0f, -g_fPaneThickness, g_fPaneThickness)
{
    SetSize(fSizeX, fSizeY);
}

// match: 0x00D6D150
bool Asura_Collision_Pane::SetSize(float fSizeX, float fSizeY)
{
    if (fSizeX != m_xBoundingBox.MaxX || fSizeY != m_xBoundingBox.MaxY) {
        m_xBoundingBox.MaxX = fSizeX;
        m_xBoundingBox.MaxY = fSizeY;
        CalculateRadius();
        return true;
    }

    return false;
}
