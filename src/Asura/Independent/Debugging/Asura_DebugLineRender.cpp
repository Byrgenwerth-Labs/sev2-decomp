#include "Debugging/Asura_DebugLineRender.h"
#include "Rendering/Asura_Render.h"
#include "Rendering/Asura_Frustum.h"
#include "Camera/Asura_Frustum_Planes.h"

// data: 0x01B9B5CC
Asura_DebugLineRender_LineSet *Asura_DebugLineRender::s_pxFirstLineSet = NULL;
// data: 0x01B9B5D0
Asura_DebugLineRender_LineSet *Asura_DebugLineRender::s_pxOneShotLineSet = NULL;

using namespace Asura_Maths;











































// match: 0x00D53640
// Asura_DebugLineRender_LineSet::Render
void Asura_DebugLineRender_LineSet::Render(const float fAlpha)
{
    for (unsigned int u = 0; u < m_uNumLines; ++u) {
        m_pxSingleLines[u].Render(fAlpha);
    }
}

// match: 0x00D536D0
// Asura_DebugLineRender_SingleLine::Render
void Asura_DebugLineRender_SingleLine::Render(const float fAlpha) const
{
    const unsigned int uRGB = m_uARGB & 0x00FFFFFF;
    const unsigned int uAlpha = Asura_Maths::FloatToInt(((m_uARGB & 0xFF000000) >> 24) * fAlpha);
    const unsigned int uARGB = (uAlpha << 24) + uRGB;
    Asura_Render::RenderLine(m_xStart, m_xEnd, uARGB);
}























// match: 0x00D537A0
// Asura_DebugLineRender_LineSet::Asura_DebugLineRender_LineSet
Asura_DebugLineRender_LineSet::Asura_DebugLineRender_LineSet(const unsigned int uMaxLines)
    : m_uNumLines(0), m_uMaxLines(uMaxLines), m_pxNextLineSet(NULL)
{


    m_pxSingleLines = new Asura_DebugLineRender_SingleLine[uMaxLines];
}

// match: 0x00D539F0
// Asura_DebugLineRender_LineSet::~Asura_DebugLineRender_LineSet
Asura_DebugLineRender_LineSet::~Asura_DebugLineRender_LineSet()
{
    delete[] m_pxSingleLines;
}



















// match: 0x00D53A70
// Asura_DebugLineRender_LineSet::AddLine
unsigned int Asura_DebugLineRender_LineSet::AddLine(const Asura_Vector_3 &xStart, const Asura_Vector_3 &xEnd, const unsigned int uARGB)
{
    if (m_uNumLines < m_uMaxLines) {
        Asura_DebugLineRender_SingleLine xLine(xStart, xEnd, uARGB);
        m_pxSingleLines[m_uNumLines++] = xLine;
        return 1;
    } else {




        ASURA_ASSERT(false, "Run out of single-lines for debugging.");
        return 0;
    }
}











// match: 0x00D53CD0
// Asura_DebugLineRender_LineSet::AddLine
unsigned int Asura_DebugLineRender_LineSet::AddLine(const Asura_AVector3 &xStart, const Asura_AVector3 &xEnd, const unsigned int uARGB)
{
    if (m_uNumLines < m_uMaxLines) {
        Asura_DebugLineRender_SingleLine xLine(xStart, xEnd, uARGB);
        m_pxSingleLines[m_uNumLines++] = xLine;
        return 1;
    } else {




        ASURA_ASSERT(false, "Run out of single-lines for debugging.");
        return 0;
    }
}
// match: 0x00D53EB0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
// Asura_DebugLineRender_LineSet::AddArrow
unsigned int Asura_DebugLineRender_LineSet::AddArrow(const Asura_Vector_3 &xStart, const Asura_Vector_3 &xEnd, const unsigned int uARGB, const float fHeadProportion, const float fCrossSize)
{
    Asura_AVector3 xDirection(xEnd - xStart);
    const float fLength = xDirection.NormaliseReturningMagnitude();
    unsigned int uNumLines = 0;
    Asura_AVector3 xHeadStart;
    Asura_AVector3 xXAxis;
    Asura_AVector3 xYAxis;

    xHeadStart.Lerp(Asura_AVector3(xEnd), Asura_AVector3(xStart), fHeadProportion);

    if (Asura_Maths::Abs(xDirection.GetY()) > 0.707f) {
        xXAxis = xDirection ^ Asura_AVector3(0.0f, 0.0f, 1.0f);
        xYAxis = xXAxis ^ xDirection;
    } else {
        xXAxis = xDirection ^ Asura_AVector3(0.0f, 1.0f, 0.0f);
        xYAxis = xXAxis ^ xDirection;
    }

    if (fCrossSize > 0.0f) {
        uNumLines += AddLine(xStart - Asura_Vector_3(xDirection * fCrossSize), xEnd, uARGB);
        uNumLines += AddLine(xStart - Asura_Vector_3(xXAxis * fCrossSize), xStart + Asura_Vector_3(xXAxis * fCrossSize), uARGB);
        uNumLines += AddLine(xStart - Asura_Vector_3(xYAxis * fCrossSize), xStart + Asura_Vector_3(xYAxis * fCrossSize), uARGB);
    } else {
        uNumLines += AddLine(xStart, xEnd, uARGB);
    }

    uNumLines += AddLine(Asura_Vector_3(xHeadStart + xXAxis * (fLength * fHeadProportion)), xEnd, uARGB);
    uNumLines += AddLine(Asura_Vector_3(xHeadStart - xXAxis * (fLength * fHeadProportion)), xEnd, uARGB);
    uNumLines += AddLine(Asura_Vector_3(xHeadStart + xYAxis * (fLength * fHeadProportion)), xEnd, uARGB);
    uNumLines += AddLine(Asura_Vector_3(xHeadStart - xYAxis * (fLength * fHeadProportion)), xEnd, uARGB);

    return uNumLines;
}

// match: 0x00D544A0
// Asura_DebugLineRender_LineSet::AddArrow
unsigned int Asura_DebugLineRender_LineSet::AddArrow(const Asura_AVector3 &xStart, const Asura_AVector3 &xEnd, const unsigned int uARGB, const float fHeadProportion, const float fCrossSize)
{
    Asura_AVector3 xDirection = xEnd - xStart;
    const float fLength = xDirection.NormaliseReturningMagnitude();
    unsigned int uNumLines = 0;
    Asura_AVector3 xHeadStart;
    Asura_AVector3 xXAxis;
    Asura_AVector3 xYAxis;

    xHeadStart.Lerp(xEnd, xStart, fHeadProportion);

    if (Asura_Maths::Abs(xDirection.GetY()) > 0.707f) {
        xXAxis = xDirection ^ Asura_AVector3(0.0f, 0.0f, 1.0f);
        xYAxis = xXAxis ^ xDirection;
    } else {
        xXAxis = xDirection ^ Asura_AVector3(0.0f, 1.0f, 0.0f);
        xYAxis = xXAxis ^ xDirection;
    }

    if (fCrossSize > 0.0f) {
        uNumLines += AddLine(xStart - xDirection * fCrossSize, xEnd, uARGB);
        uNumLines += AddLine(xStart - xXAxis * fCrossSize, xStart + xXAxis * fCrossSize, uARGB);
        uNumLines += AddLine(xStart - xYAxis * fCrossSize, xStart + xYAxis * fCrossSize, uARGB);
    } else {
        uNumLines += AddLine(xStart, xEnd, uARGB);
    }

    uNumLines += AddLine(xHeadStart + xXAxis * (fLength * fHeadProportion), xEnd, uARGB);
    uNumLines += AddLine(xHeadStart - xXAxis * (fLength * fHeadProportion), xEnd, uARGB);
    uNumLines += AddLine(xHeadStart + xYAxis * (fLength * fHeadProportion), xEnd, uARGB);
    uNumLines += AddLine(xHeadStart - xYAxis * (fLength * fHeadProportion), xEnd, uARGB);

    return uNumLines;
}

// match: 0x00D549D0
// Asura_DebugLineRender_LineSet::AddAxis
unsigned int Asura_DebugLineRender_LineSet::AddAxis(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation, const float fSize, const float fAlpha)
{
    Asura_Vector_3 xXAxis(xOrientation.e11, xOrientation.e21, xOrientation.e31);
    Asura_Vector_3 xYAxis(xOrientation.e12, xOrientation.e22, xOrientation.e32);
    Asura_Vector_3 xZAxis(xOrientation.e13, xOrientation.e23, xOrientation.e33);
    const unsigned int uAlpha = Asura_Maths::FloatToInt(255.0f * fAlpha) << 24;
    unsigned int uNumLines = 0;

    xXAxis *= fSize;
    xYAxis *= fSize;
    xZAxis *= fSize;

    uNumLines += AddArrow(xPosition - xXAxis, xPosition + xXAxis, uAlpha | 0xFF0000, 0.125f, 0.0f);
    uNumLines += AddArrow(xPosition - xYAxis, xPosition + xYAxis, uAlpha | 0x00FF00, 0.125f, 0.0f);
    uNumLines += AddArrow(xPosition - xZAxis, xPosition + xZAxis, uAlpha | 0x0000FF, 0.125f, 0.0f);

    return uNumLines;
}

// match: 0x00D54CB0
// Asura_DebugLineRender_LineSet::AddAxis
unsigned int Asura_DebugLineRender_LineSet::AddAxis(const Asura_AVector3 &xPosition, const Asura_AMatrix3x3 &xOrientation, const float fSize, const float fAlpha)
{
    Asura_AVector3 xXAxis = xOrientation.GetColumn0();
    Asura_AVector3 xYAxis = xOrientation.GetColumn1();
    Asura_AVector3 xZAxis = xOrientation.GetColumn2();
    const unsigned int uAlpha = Asura_Maths::FloatToInt(255.0f * fAlpha) << 24;
    unsigned int uNumLines = 0;

    xXAxis *= fSize;
    xYAxis *= fSize;
    xZAxis *= fSize;

    uNumLines += AddArrow(xPosition - xXAxis, xPosition + xXAxis, uAlpha | 0xFF0000, 0.125f, 0.0f);
    uNumLines += AddArrow(xPosition - xYAxis, xPosition + xYAxis, uAlpha | 0x00FF00, 0.125f, 0.0f);
    uNumLines += AddArrow(xPosition - xZAxis, xPosition + xZAxis, uAlpha | 0x0000FF, 0.125f, 0.0f);

    return uNumLines;
}

// match: 0x00D54F30
// Asura_DebugLineRender_LineSet::AddCross
unsigned int Asura_DebugLineRender_LineSet::AddCross(const Asura_Vector_3 &xPosition, const unsigned int uARGB, const float fSize)
{
    Asura_Vector_3 xXAxis(fSize, 0.0f, 0.0f);
    Asura_Vector_3 xYAxis(0.0f, fSize, 0.0f);
    Asura_Vector_3 xZAxis(0.0f, 0.0f, fSize);
    unsigned int uNumLines = 0;

    uNumLines += AddLine(xPosition + xXAxis, xPosition - xXAxis, uARGB);
    uNumLines += AddLine(xPosition + xYAxis, xPosition - xYAxis, uARGB);
    uNumLines += AddLine(xPosition + xZAxis, xPosition - xZAxis, uARGB);

    return uNumLines;
}
// match: 0x00D55130
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
// Asura_DebugLineRender_LineSet::AddCylinder
unsigned int Asura_DebugLineRender_LineSet::AddCylinder(const Asura_Vector_3 &xPosition, const Asura_Quat &xOrientation, const float fRadius, const float fHeight, const unsigned int uARGB, const unsigned int uNumSegments)
{
    if (uNumSegments == 0) {
        return 0;
    } else {
        Asura_AVector3 xOldBottomVertex(0.0f, 0.0f, fRadius);
        Asura_AVector3 xOldTopVertex(0.0f, fHeight, fRadius);
        Asura_AVector3 xTransformedOldBottomVertex;
        Asura_AVector3 xTransformedOldTopVertex;
        unsigned int uNumLines = 0;

        xTransformedOldBottomVertex = xOrientation.RotateVector(xOldBottomVertex);
        xTransformedOldTopVertex = xOrientation.RotateVector(xOldTopVertex);

        xTransformedOldBottomVertex += Asura_AVector3(xPosition);
        xTransformedOldTopVertex += Asura_AVector3(xPosition);

        for (unsigned int uSegment = 1; uSegment <= uNumSegments; ++uSegment) {
            const float xAngle = (uSegment * Deg360) / uNumSegments;
            const float fX = Asura_Maths::Sine(xAngle) * fRadius;
            const float fZ = Asura_Maths::Cosine(xAngle) * fRadius;

            Asura_AVector3 xNewBottomVertex(fX, 0.0f, fZ);
            Asura_AVector3 xNewTopVertex(fX, fHeight, fZ);

            Asura_AVector3 xTransformedNewBottomVertex;
            Asura_AVector3 xTransformedNewTopVertex;

            xTransformedNewBottomVertex = xOrientation.RotateVector(xNewBottomVertex);
            xTransformedNewTopVertex = xOrientation.RotateVector(xNewTopVertex);

            xTransformedNewBottomVertex += Asura_AVector3(xPosition);
            xTransformedNewTopVertex += Asura_AVector3(xPosition);

            uNumLines += AddLine(xTransformedOldBottomVertex, xTransformedNewBottomVertex, uARGB);
            uNumLines += AddLine(xTransformedNewBottomVertex, xTransformedNewTopVertex, uARGB);
            uNumLines += AddLine(xTransformedNewTopVertex, xTransformedOldTopVertex, uARGB);

            xTransformedOldBottomVertex = xTransformedNewBottomVertex;
            xTransformedOldTopVertex = xTransformedNewTopVertex;
        }

        return uNumLines;
    }
}

// match: 0x00D55680
// Asura_DebugLineRender_LineSet::AddBoundingBox
unsigned int Asura_DebugLineRender_LineSet::AddBoundingBox(const Asura_Bounding_Box &xBB, const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation, const unsigned int uARGB)
{
    const unsigned short ausIndices[24] = {
        0, 2, 2, 3, 3, 1, 1, 0,
        0, 4, 2, 6, 3, 7, 1, 5,
        4, 6, 6, 7, 7, 5, 5, 4
    };
    unsigned int uNumLines = 0;
    Asura_Vector_3 axVertices[8];

    for (unsigned int u = 0; u < 8; ++u) {
        axVertices[u][0] = ((u & 1) == 0) ? xBB.MinX : xBB.MaxX;
        axVertices[u][1] = ((u & 2) == 0) ? xBB.MinY : xBB.MaxY;
        axVertices[u][2] = ((u & 4) == 0) ? xBB.MinZ : xBB.MaxZ;
        axVertices[u] = (axVertices[u] * xOrientation) + xPosition;
    }

    for (unsigned int u = 0; u < 24; u += 2) {
        const Asura_Vector_3 &xStart = axVertices[ausIndices[u]];
        const Asura_Vector_3 &xEnd = axVertices[ausIndices[u + 1]];
        uNumLines += AddLine(xStart, xEnd, uARGB);
    }

    return uNumLines;
}

// match: 0x00D55AC0
// Asura_DebugLineRender_LineSet::AddFrustum
unsigned int Asura_DebugLineRender_LineSet::AddFrustum(const Asura_Frustum &xFrustum, const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation, const unsigned int uARGB)
{
    Asura_Vector_3 axVertices[8];
    unsigned int uNumLines = 0;
    xFrustum.GenerateVertices(axVertices, xPosition, xOrientation);

    uNumLines += AddLine(axVertices[0], axVertices[1], uARGB);
    uNumLines += AddLine(axVertices[1], axVertices[3], uARGB);
    uNumLines += AddLine(axVertices[3], axVertices[2], uARGB);
    uNumLines += AddLine(axVertices[2], axVertices[0], uARGB);

    uNumLines += AddLine(axVertices[4], axVertices[5], uARGB);
    uNumLines += AddLine(axVertices[5], axVertices[7], uARGB);
    uNumLines += AddLine(axVertices[7], axVertices[6], uARGB);
    uNumLines += AddLine(axVertices[6], axVertices[4], uARGB);

    uNumLines += AddLine(axVertices[0], axVertices[4], uARGB);
    uNumLines += AddLine(axVertices[1], axVertices[5], uARGB);
    uNumLines += AddLine(axVertices[2], axVertices[6], uARGB);
    uNumLines += AddLine(axVertices[3], axVertices[7], uARGB);

    return uNumLines;
}

// match: 0x00D55D10
// Asura_DebugLineRender_LineSet::AddOBB
unsigned int Asura_DebugLineRender_LineSet::AddOBB(const Asura_OBB &xOBB, const unsigned int uARGB)
{
    const float fX = xOBB.GetHalfExtentX();
    const float fY = xOBB.GetHalfExtentY();
    const float fZ = xOBB.GetHalfExtentZ();
    const Asura_AMatrix3x3 &xOrientation = xOBB.GetOrientation();
    const Asura_AVector3 &xCentre = xOBB.GetCentre();
    unsigned int uNumLines = 0;
    Asura_AVector3 axVertices[8];

    for (unsigned int u = 0; u < 8; ++u) {
        Asura_AVector3 xVertex(((u & 1) == 0) ? fX : -fX, ((u & 2) == 0) ? fY : -fY, ((u & 4) == 0) ? fZ : -fZ);
        axVertices[u] = (xVertex * xOrientation) + xCentre;
    }

    uNumLines += AddLine(axVertices[0], axVertices[1], uARGB);
    uNumLines += AddLine(axVertices[1], axVertices[3], uARGB);
    uNumLines += AddLine(axVertices[3], axVertices[2], uARGB);
    uNumLines += AddLine(axVertices[2], axVertices[0], uARGB);

    uNumLines += AddLine(axVertices[4], axVertices[5], uARGB);
    uNumLines += AddLine(axVertices[5], axVertices[7], uARGB);
    uNumLines += AddLine(axVertices[7], axVertices[6], uARGB);
    uNumLines += AddLine(axVertices[6], axVertices[4], uARGB);

    uNumLines += AddLine(axVertices[0], axVertices[4], uARGB);
    uNumLines += AddLine(axVertices[1], axVertices[5], uARGB);
    uNumLines += AddLine(axVertices[2], axVertices[6], uARGB);
    uNumLines += AddLine(axVertices[3], axVertices[7], uARGB);

    return uNumLines;
}

























































































































































// match: 0x00D56150
// Asura_DebugLineRender_LineSet::AddSphere
unsigned int Asura_DebugLineRender_LineSet::AddSphere(const Asura_Vector_3 &xPosition, const float fRadius, const unsigned int uARGB, const unsigned int uNumSegments, const unsigned int uNumSlices)
{
    if (uNumSegments == 0 || uNumSlices == 0) {
        return 0;
    }


    Asura_Vector_3 *pxVertices = new Asura_Vector_3[uNumSegments * (uNumSlices + 1)];
    Asura_Vector_3 *pxVertex = pxVertices;
    unsigned int uNumLines = 0;

    for (unsigned int iSlice = 0; iSlice <= uNumSlices; ++iSlice) {
        const float xSliceAngle = (iSlice * Deg180) / uNumSlices;
        const float fSliceRadius = Asura_Maths::Sine(xSliceAngle) * fRadius;
        const float fY = Asura_Maths::Cosine(xSliceAngle) * fRadius + xPosition.y;
        for (unsigned int iSegment = 0; iSegment < uNumSegments; ++iSegment) {
            const float xAngle = (iSegment * Deg360) / uNumSegments;
            const float fX = Asura_Maths::Sine(xAngle) * fSliceRadius + xPosition.x;
            const float fZ = Asura_Maths::Cosine(xAngle) * fSliceRadius + xPosition.z;
            pxVertex->x = fX;
            pxVertex->y = fY;
            pxVertex->z = fZ;
            pxVertex++;
        }
    }

    for (unsigned int iSlice = 1; iSlice < uNumSlices; ++iSlice) {
        for (unsigned int iSegment = 0; iSegment < uNumSegments; ++iSegment) {
            const int iStartVertex = iSlice * uNumSegments + iSegment;
            const int iEndVertex = iSlice * uNumSegments + (iSegment + 1) % uNumSegments;
            uNumLines += AddLine(pxVertices[iStartVertex], pxVertices[iEndVertex], uARGB);
        }
    }

    for (unsigned int iSegment = 0; iSegment < uNumSegments; ++iSegment) {
        for (unsigned int iSlice = 0; iSlice < uNumSlices; ++iSlice) {
            const int iStartVertex = iSlice * uNumSegments + iSegment;
            const int iEndVertex = (iSlice + 1) * uNumSegments + iSegment;
            uNumLines += AddLine(pxVertices[iStartVertex], pxVertices[iEndVertex], uARGB);
        }
    }

    delete[] pxVertices;
    return uNumLines;
}

// match: 0x00D56610
// Asura_DebugLineRender_OneShotLineSet::Update
void Asura_DebugLineRender_OneShotLineSet::Update(const float fTimeStep)
{
}

// match: 0x00D56650
// Asura_DebugLineRender_OneShotLineSet::Render
void Asura_DebugLineRender_OneShotLineSet::Render()
{
    Asura_DebugLineRender_LineSet::Render(1.0f);
    Reset();
}

// match: 0x00D566D0
// Asura_DebugLineRender_TimedLineSet::Update
void Asura_DebugLineRender_TimedLineSet::Update(const float fTimeStep)
{
    if (m_fTimeLeft > 0.0f) {
        m_fTimeLeft -= fTimeStep;
        if (m_fTimeLeft < 0.0f) {
            m_fFadeTimeLeft += m_fTimeLeft;
            m_fTimeLeft = 0.0f;
            if (m_fFadeTimeLeft < 0.0f) {
                m_fFadeTimeLeft = 0.0f;
            }
        }
    } else if (m_fFadeTimeLeft > 0.0f) {
        m_fFadeTimeLeft -= fTimeStep;
        if (m_fFadeTimeLeft < 0.0f) {
            m_fFadeTimeLeft = 0.0f;
        }
    }
}

// match: 0x00D56810
// Asura_DebugLineRender_TimedLineSet::Render
void Asura_DebugLineRender_TimedLineSet::Render()
{
    if (m_fFadeDuration == 0.0f) {
        Asura_DebugLineRender_LineSet::Render(1.0f);
        return;
    }
    const float fAlpha = (m_fTimeLeft > 0.0f) ? 1.0f : (m_fFadeTimeLeft / m_fFadeDuration);
    Asura_DebugLineRender_LineSet::Render(fAlpha);
}

// match: 0x00D568F0
// Asura_DebugLineRender_TimedLineSet::Reset
void Asura_DebugLineRender_TimedLineSet::Reset()
{
    Asura_DebugLineRender_LineSet::Reset();
    m_fTimeLeft = 0.0f;
    m_fFadeTimeLeft = 0.0f;
}
