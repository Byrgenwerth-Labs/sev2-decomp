#include "Visibility/Asura_Occlusion.h"
#include "Camera/Asura_Camera.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Memory/Asura_Mem.h"
#include "Rendering/Asura_Colour.h"
#include "Visibility/Asura_Visibility_System.h"

// data: 0x019B8668
static const float fASURA_OCCLUSION_NEAR_Z_PLANE = 0.3f;

// data: 0x019B8670
static const unsigned int g_auCuboidQuadIndices[24] = {
    2, 3, 1, 0,
    7, 5, 1, 3,
    6, 2, 0, 4,
    5, 4, 0, 1,
    7, 3, 2, 6,
    6, 4, 5, 7,
};
































































// match: 0x013A3510
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Asura_OcclusionMesh::Reset()
{
    delete[] m_pxVertices;
    m_pxVertices = NULL;

    delete[] m_pxTransformedVertices;
    m_pxTransformedVertices = NULL;

    delete[] m_pucTransformedVertexBitMask;
    m_pucTransformedVertexBitMask = NULL;

    delete[] m_pxScreenSpaceVertices;
    m_pxScreenSpaceVertices = NULL;

    delete[] m_pusIndices;
    m_pusIndices = NULL;

    m_uNumberOfIndices = 0u;
    m_uNumberOfVertices = 0u;
}



// match: 0x013A3660
bool Asura_OcclusionMesh::Load(Asura_Chunk_Stream &xStream, int iVersion)
{
    xStream >> m_uNumberOfVertices;
    xStream >> m_uNumberOfIndices;

    if (m_uNumberOfVertices != 0u) {

        m_pxVertices = new Asura_AVector3[m_uNumberOfVertices];
        for (unsigned int u = 0; u < m_uNumberOfVertices; ++u) {

            xStream >> m_pxVertices[u];
        }

        m_pucTransformedVertexBitMask = new unsigned char[m_uNumberOfVertices];
        m_pxTransformedVertices = new Asura_AVector3[m_uNumberOfVertices];
        m_pxScreenSpaceVertices = new Asura_Occ_SSVertex[m_uNumberOfVertices];
    }

    if (m_uNumberOfIndices != 0u) {



        if (iVersion > 0) {

            m_pusIndices = new unsigned short[m_uNumberOfIndices];
            xStream.Read(m_uNumberOfIndices * sizeof(unsigned short), m_pusIndices);
        } else {






            m_uNumberOfIndices = (m_uNumberOfIndices * 4) / 3;

            m_pusIndices = new unsigned short[m_uNumberOfIndices];

            for (unsigned int u = 0u; u < m_uNumberOfIndices;) {
                unsigned int uOldIndex0, uOldIndex1, uOldIndex2;
                xStream >> uOldIndex0;
                xStream >> uOldIndex1;
                xStream >> uOldIndex2;
                m_pusIndices[u++] = static_cast<unsigned short>(uOldIndex0);
                m_pusIndices[u++] = static_cast<unsigned short>(uOldIndex1);
                m_pusIndices[u++] = static_cast<unsigned short>(uOldIndex2);
                m_pusIndices[u++] = 0xFFFF;
            }
        }
    }

    return true;
}

// match: 0x013A3B60
void Asura_OcclusionMesh::Save(Asura_Chunk_Stream &xStream)
{
    xStream << m_uNumberOfVertices;
    xStream << m_uNumberOfIndices;
    for (unsigned int u = 0; u < m_uNumberOfVertices; ++u) {
        xStream << m_pxVertices[u];
    }
    for (unsigned int u = 0; u < m_uNumberOfIndices; ++u) {
        xStream << m_pusIndices[u];
    }
}

// match: 0x013A3C50
void Asura_OcclusionMesh::TransformVertices(const Asura_OcclusionMap *pxMap) const
{
    Asura_AMatrix3x3 xWorldToView(*Asura_Camera::GetOrientation());
    xWorldToView.Transpose();
    Asura_AVector3 xCameraPosition(*Asura_Camera::GetPosition());

    const float fOneOverTanHalfFovX = Asura_Camera::GetOneOverTanHalfFovX() * pxMap->GetHalfWidth();
    const float fOneOverTanHalfFovY = Asura_Camera::GetOneOverTanHalfFovY() * pxMap->GetHalfHeight();
    const int iHeight = pxMap->GetHeight();
    const int iWidth = pxMap->GetWidth();
    const float fHalfWidth = pxMap->GetHalfWidth();
    const float fHalfHeight = pxMap->GetHalfHeight();

    const Asura_AVector3 *const pxVertices = m_pxVertices;
    Asura_AVector3 *const pxTransformedVertices = m_pxTransformedVertices;
    Asura_Occ_SSVertex *const pxScreenSpaceVertices = m_pxScreenSpaceVertices;
    unsigned char *const pucClipMasks = m_pucTransformedVertexBitMask;

    for (unsigned int u = 0; u < m_uNumberOfVertices; ++u) {
        Asura_AVector3 xPos = (pxVertices[u] - xCameraPosition) * xWorldToView;
        pxTransformedVertices[u] = xPos;

        float fZ = xPos.GetZ();
        pucClipMasks[u] = 1;
        if (fZ >= fASURA_OCCLUSION_NEAR_Z_PLANE) {
            float fOneOverZ = 1.0f / fZ;
            int iX = Asura_Maths::FloatToInt_Chop(xPos.GetX() * fOneOverTanHalfFovX * fOneOverZ + fHalfWidth);
            int iY = Asura_Maths::FloatToInt_Chop(xPos.GetY() * fOneOverTanHalfFovY * fOneOverZ + fHalfHeight);

            pxScreenSpaceVertices[u].m_fOneOverZ = fOneOverZ;
            pxScreenSpaceVertices[u].m_iX = iX;
            pxScreenSpaceVertices[u].m_iY = iY;
            pxScreenSpaceVertices[u].m_fX = static_cast<float>(iX);
            pxScreenSpaceVertices[u].m_fY = static_cast<float>(iY);

            unsigned char ucBitPlanes = 0;
            if (iX < 0) {
                ucBitPlanes |= 2;
            } else if (iX > iWidth) {
                ucBitPlanes |= 4;
            }
            if (iY < 0) {
                ucBitPlanes |= 8;
            } else if (iY > iHeight) {
                ucBitPlanes |= 16;
            }
            pucClipMasks[u] = ucBitPlanes;
        }
    }
}














































// match: 0x013A4250
void Asura_OcclusionMesh::Render(Asura_OcclusionMap *pxMap) const
{
    if (m_uNumberOfVertices == 0u || m_uNumberOfIndices == 0u)
        return;


    const float fOneOverTanHalfFovX = Asura_Camera::GetOneOverTanHalfFovX() * pxMap->GetHalfWidth();
    const float fOneOverTanHalfFovY = Asura_Camera::GetOneOverTanHalfFovY() * pxMap->GetHalfHeight();
    const float fOneOverZ = 1.0f / fASURA_OCCLUSION_NEAR_Z_PLANE;

    TransformVertices(pxMap);
    {
        for (unsigned int u = 0u; u < m_uNumberOfIndices; ) {
            // loop body
            unsigned int uVertex1 = m_pusIndices[u++];
            unsigned int uVertex2 = m_pusIndices[u++];
            unsigned int uVertex3 = m_pusIndices[u++];
            unsigned int uVertex4 = m_pusIndices[u++];

            for (unsigned int uTri = 0; uTri < 2u; ++uTri) {
                if (uTri != 0u) {
                    if (uVertex4 == 0xFFFF) break;


                    Asura_Maths::Swap(uVertex1, uVertex3);
                    uVertex2 = uVertex4;
                }

                if ((m_pucTransformedVertexBitMask[uVertex1] & m_pucTransformedVertexBitMask[uVertex2] & m_pucTransformedVertexBitMask[uVertex3]) != 0) {
                    continue;
                }

                if (((m_pucTransformedVertexBitMask[uVertex1] | m_pucTransformedVertexBitMask[uVertex2] | m_pucTransformedVertexBitMask[uVertex3]) & 1) == 0) {
                    const Asura_Occ_SSVertex &xV1 = m_pxScreenSpaceVertices[uVertex1];
                    const Asura_Occ_SSVertex &xV2 = m_pxScreenSpaceVertices[uVertex2];
                    const Asura_Occ_SSVertex &xV3 = m_pxScreenSpaceVertices[uVertex3];
                    if (Asura_Visibility_System::ShouldUsePlatformVersion()) {
                        pxMap->Platform_RenderTriangle(xV1, xV2, xV3);
                    } else {
                        pxMap->Reference_RenderTriangle(xV1, xV2, xV3);
                    }
                } else {
                    unsigned int auIndices[3] = { uVertex1, uVertex2, uVertex3 };
                    Asura_Occ_SSVertex axVerts[4];
                    unsigned int uNumberOfVerts = 0u;

                    for (unsigned int uEdge = 0; uEdge < 3u; ++uEdge) {
                        unsigned int uIndexA = auIndices[uEdge];
                        unsigned int uIndexB = auIndices[(1 << uEdge) & 3];
                        unsigned int uVertexAClipped = m_pucTransformedVertexBitMask[uIndexA] & 1;
                        unsigned int uVertexBClipped = m_pucTransformedVertexBitMask[uIndexB] & 1;

                        if (uVertexAClipped && uVertexBClipped) {
                            continue;
                        }
                        if (!uVertexAClipped) {
                            axVerts[uNumberOfVerts++] = m_pxScreenSpaceVertices[uIndexA];
                        }
                        if (uVertexAClipped || uVertexBClipped) {
                            Asura_AVector3 xA = m_pxTransformedVertices[uIndexA];
                            Asura_AVector3 xB = m_pxTransformedVertices[uIndexB];
                            float fZA = xA.GetZ();
                            float fZB = xB.GetZ();
                            float fLambda = (fASURA_OCCLUSION_NEAR_Z_PLANE - fZA) / (fZB - fZA);
                            Asura_AVector3 xV = xA + (xB - xA) * fLambda;

                            int iX = Asura_Maths::FloatToInt_Chop(pxMap->GetHalfWidth() + xV.GetX() * fOneOverTanHalfFovX * fOneOverZ);
                            int iY = Asura_Maths::FloatToInt_Chop(pxMap->GetHalfHeight() + xV.GetY() * fOneOverTanHalfFovY * fOneOverZ);

                            axVerts[uNumberOfVerts].m_fOneOverZ = fOneOverZ;
                            axVerts[uNumberOfVerts].m_iX = iX;
                            axVerts[uNumberOfVerts].m_iY = iY;
                            axVerts[uNumberOfVerts].m_fX = static_cast<float>(iX);
                            axVerts[uNumberOfVerts].m_fY = static_cast<float>(iY);
                            ++uNumberOfVerts;
                        }
                    }













































                    ASURA_ASSERT(uNumberOfVerts==3 || uNumberOfVerts ==4, "Code bug in clipper");
                    if (Asura_Visibility_System::ShouldUsePlatformVersion()) {
                        pxMap->Platform_RenderTriangle(axVerts[0], axVerts[1], axVerts[2]);
                        if (uNumberOfVerts == 4u) {
                            pxMap->Platform_RenderTriangle(axVerts[0], axVerts[2], axVerts[3]);
                        }
                    } else {
                        pxMap->Reference_RenderTriangle(axVerts[0], axVerts[1], axVerts[2]);
                        if (uNumberOfVerts == 4u) {
                            pxMap->Reference_RenderTriangle(axVerts[0], axVerts[2], axVerts[3]);
                        }
                    }
                }
            }
        }
    }
    pxMap->FillHierarchicalData();
}

// match: 0x013A4B20
void Asura_OcclusionMap::Clear()
{
    unsigned int uBytes = m_iWidth * m_iHeight * sizeof(float);
    Asura_Mem::Set(m_ppfDepthBuffer[0], 0, uBytes);
    Asura_Camera::GetForwardVector(m_xCameraDirection, false);
    m_xCameraPosition = *Asura_Camera::GetPosition();
    m_fCameraPosDotDirection = m_xCameraPosition * m_xCameraDirection;
    m_xWorldToView = *Asura_Camera::GetOrientation();
    m_xWorldToView.Transpose();
    m_bIsBlank = true;
}

// match: 0x013A53C0
static int FastMin(int iA, int iB)
{
    int iDiff = iA - iB;
    int iMask = iDiff >> 31;
    return (iMask & iA) + (~iMask & iB);
}

// match: 0x013A5420
static int FastMax(int iA, int iB)
{
    int iDiff = iA - iB;
    int iMask = iDiff >> 31;
    return (iMask & iB) + (~iMask & iA);
}

// match: 0x013A5480
static int TripleMin(int iA, int iB, int iC)
{
    return FastMin(FastMin(iA, iB), iC);
}

// match: 0x013A54F0
static int TripleMax(int iA, int iB, int iC)
{
    return FastMax(FastMax(iA, iB), iC);
}

// match: 0x013A4C10
void Asura_OcclusionMap::Reference_RenderTriangle(const Asura_Occ_SSVertex &xV1, const Asura_Occ_SSVertex &xV2, const Asura_Occ_SSVertex &xV3)
{
    const int iX1 = xV1.m_iX;
    const int iX2 = xV2.m_iX;
    const int iX3 = xV3.m_iX;
    const int iY1 = xV1.m_iY;
    const int iY2 = xV2.m_iY;
    const int iY3 = xV3.m_iY;

    if ((iX2 - iX1) * (iY3 - iY2) >= (iX3 - iX2) * (iY2 - iY1)) {
        return;
    }

    int iMinX = TripleMin(iX1, iX2, iX3);
    int iMaxX = TripleMax(iX1, iX2, iX3);
    iMinX = FastMax(iMinX, 0);
    iMaxX = FastMin(iMaxX, m_iWidth - 1);
    if (iMinX > iMaxX) {
        return;
    }

    int iMinY = TripleMin(iY1, iY2, iY3);
    int iMaxY = TripleMax(iY1, iY2, iY3);
    iMinY = FastMax(iMinY, 0);
    iMaxY = FastMin(iMaxY, m_iHeight - 1);
    if (iMinY > iMaxY) {
        return;
    }

    int iWeight1DeltaY = iX2 - iX3;
    int iWeight2DeltaY = iX3 - iX1;
    int iWeight3DeltaY = iX1 - iX2;

    int iWeight1DeltaX = iY3 - iY2;
    int iWeight2DeltaX = iY1 - iY3;
    int iWeight3DeltaX = iY2 - iY1;

    int iWeight1Start = -iWeight1DeltaX * iX2 - iWeight1DeltaY * iY2;
    int iWeight2Start = -iWeight2DeltaX * iX3 - iWeight2DeltaY * iY3;
    int iWeight3Start = -iWeight3DeltaX * iX1 - iWeight3DeltaY * iY1;

    iWeight1Start += iWeight1DeltaY * iMinY + iWeight1DeltaX * iMinX;
    iWeight2Start += iWeight2DeltaY * iMinY + iWeight2DeltaX * iMinX;
    iWeight3Start += iWeight3DeltaY * iMinY + iWeight3DeltaX * iMinX;

    const float fOneOverZ1 = xV1.m_fOneOverZ;
    const float fOneOverZ2 = xV2.m_fOneOverZ;
    const float fOneOverZ3 = xV3.m_fOneOverZ;

    const float fWeight1 = static_cast<float>(iWeight1Start);
    const float fWeight2 = static_cast<float>(iWeight2Start);
    const float fWeight3 = static_cast<float>(iWeight3Start);

    const float fOneOverSumOfWeights = 1.0f / (fWeight1 + fWeight2 + fWeight3);

    float fWeight1DeltaX = static_cast<float>(iWeight1DeltaX);
    float fWeight2DeltaX = static_cast<float>(iWeight2DeltaX);
    float fWeight3DeltaX = static_cast<float>(iWeight3DeltaX);
    float fWeight1DeltaY = static_cast<float>(iWeight1DeltaY);
    float fWeight2DeltaY = static_cast<float>(iWeight2DeltaY);
    float fWeight3DeltaY = static_cast<float>(iWeight3DeltaY);

    float fInterpolatedOneOverZStart = (fWeight1 * fOneOverZ1 + fWeight2 * fOneOverZ2 + fWeight3 * fOneOverZ3) * fOneOverSumOfWeights;
    const float fInterpolatedOneOverZDeltaX = (fWeight1DeltaX * fOneOverZ1 + fWeight2DeltaX * fOneOverZ2 + fWeight3DeltaX * fOneOverZ3) * fOneOverSumOfWeights;
    const float fInterpolatedOneOverZDeltaY = (fWeight1DeltaY * fOneOverZ1 + fWeight2DeltaY * fOneOverZ2 + fWeight3DeltaY * fOneOverZ3) * fOneOverSumOfWeights;

    float *pfDepthBuffer = m_ppfDepthBuffer[0] + iMinY * m_iWidth;

    for (int y = iMinY; y <= iMaxY; ++y) {
        int iWeight1 = iWeight1Start;
        int iWeight2 = iWeight2Start;
        int iWeight3 = iWeight3Start;
        float fInterpolatedOneOverZ = fInterpolatedOneOverZStart;

        for (int x = iMinX; x <= iMaxX; ++x) {
            const int iOutside = (iWeight1 >> 31) | (iWeight2 >> 31) | (iWeight3 >> 31);
            if (!iOutside) {
                float *pfPixel = pfDepthBuffer + x;
                const float fBufferedDepth = *pfPixel;
                *pfPixel = (fInterpolatedOneOverZ - fBufferedDepth >= 0.0f) ? fInterpolatedOneOverZ : fBufferedDepth;
            }
            iWeight1 += iWeight1DeltaX;
            iWeight2 += iWeight2DeltaX;
            iWeight3 += iWeight3DeltaX;
            fInterpolatedOneOverZ += fInterpolatedOneOverZDeltaX;
        }

        iWeight1Start += iWeight1DeltaY;
        iWeight2Start += iWeight2DeltaY;
        iWeight3Start += iWeight3DeltaY;
        fInterpolatedOneOverZStart += fInterpolatedOneOverZDeltaY;
        pfDepthBuffer += m_iWidth;
    }

    m_bIsBlank = false;
}

// match: 0x013A5560
bool Asura_OcclusionMap::Reference_TestTriangle(const Asura_Occ_SSVertex &xV1, const Asura_Occ_SSVertex &xV2, const Asura_Occ_SSVertex &xV3, unsigned int uBufferToRead) const
{
    const int iX1 = xV1.m_iX;
    const int iX2 = xV2.m_iX;
    const int iX3 = xV3.m_iX;
    const int iY1 = xV1.m_iY;
    const int iY2 = xV2.m_iY;
    const int iY3 = xV3.m_iY;

    if ((iX2 - iX1) * (iY3 - iY2) >= (iX3 - iX2) * (iY2 - iY1)) {
        return false;
    }

    int iMinX = TripleMin(iX1, iX2, iX3);
    int iMaxX = TripleMax(iX1, iX2, iX3);
    iMinX = FastMax(iMinX, 0);
    iMaxX = FastMin(iMaxX, (m_iWidth >> uBufferToRead) - 1);
    if (iMinX > iMaxX) {
        return false;
    }

    int iMinY = TripleMin(iY1, iY2, iY3);
    int iMaxY = TripleMax(iY1, iY2, iY3);
    iMinY = FastMax(iMinY, 0);
    iMaxY = FastMin(iMaxY, (m_iHeight >> uBufferToRead) - 1);
    if (iMinY > iMaxY) {
        return false;
    }

    int iWeight1DeltaY = iX2 - iX3;
    int iWeight2DeltaY = iX3 - iX1;
    int iWeight3DeltaY = iX1 - iX2;

    int iWeight1DeltaX = iY3 - iY2;
    int iWeight2DeltaX = iY1 - iY3;
    int iWeight3DeltaX = iY2 - iY1;

    int iWeight1Start = -iWeight1DeltaX * iX2 - iWeight1DeltaY * iY2;
    int iWeight2Start = -iWeight2DeltaX * iX3 - iWeight2DeltaY * iY3;
    int iWeight3Start = -iWeight3DeltaX * iX1 - iWeight3DeltaY * iY1;

    iWeight1Start += iWeight1DeltaY * iMinY + iWeight1DeltaX * iMinX;
    iWeight2Start += iWeight2DeltaY * iMinY + iWeight2DeltaX * iMinX;
    iWeight3Start += iWeight3DeltaY * iMinY + iWeight3DeltaX * iMinX;

    const float fOneOverZ1 = xV1.m_fOneOverZ;
    const float fOneOverZ2 = xV2.m_fOneOverZ;
    const float fOneOverZ3 = xV3.m_fOneOverZ;

    const float fWeight1 = static_cast<float>(iWeight1Start);
    const float fWeight2 = static_cast<float>(iWeight2Start);
    const float fWeight3 = static_cast<float>(iWeight3Start);

    const float fOneOverSumOfWeights = 1.0f / (fWeight1 + fWeight2 + fWeight3);

    float fWeight1DeltaX = static_cast<float>(iWeight1DeltaX);
    float fWeight2DeltaX = static_cast<float>(iWeight2DeltaX);
    float fWeight3DeltaX = static_cast<float>(iWeight3DeltaX);
    float fWeight1DeltaY = static_cast<float>(iWeight1DeltaY);
    float fWeight2DeltaY = static_cast<float>(iWeight2DeltaY);
    float fWeight3DeltaY = static_cast<float>(iWeight3DeltaY);

    float fInterpolatedOneOverZStart = (fWeight1 * fOneOverZ1 + fWeight2 * fOneOverZ2 + fWeight3 * fOneOverZ3) * fOneOverSumOfWeights;
    const float fInterpolatedOneOverZDeltaX = (fWeight1DeltaX * fOneOverZ1 + fWeight2DeltaX * fOneOverZ2 + fWeight3DeltaX * fOneOverZ3) * fOneOverSumOfWeights;
    const float fInterpolatedOneOverZDeltaY = (fWeight1DeltaY * fOneOverZ1 + fWeight2DeltaY * fOneOverZ2 + fWeight3DeltaY * fOneOverZ3) * fOneOverSumOfWeights;

    unsigned int uStride = m_iWidth >> uBufferToRead;
    float *pfDepthBuffer = m_ppfDepthBuffer[uBufferToRead] + iMinY * uStride;
    float fMaxDifference = -1.0f;

    for (int y = iMinY; y <= iMaxY; ++y) {
        int iWeight1 = iWeight1Start;
        int iWeight2 = iWeight2Start;
        int iWeight3 = iWeight3Start;
        float fInterpolatedOneOverZ = fInterpolatedOneOverZStart;

        for (int x = iMinX; x <= iMaxX; ++x) {
            const int iOutside = (iWeight1 >> 31) | (iWeight2 >> 31) | (iWeight3 >> 31);
            if (!iOutside) {
                float *pfPixel = pfDepthBuffer + x;
                const float fBufferedDepth = *pfPixel;
                const float fDifference = fInterpolatedOneOverZ - fBufferedDepth;
                fMaxDifference = Asura_Maths::Max(fDifference, fMaxDifference);
            }
            iWeight1 += iWeight1DeltaX;
            iWeight2 += iWeight2DeltaX;
            iWeight3 += iWeight3DeltaX;
            fInterpolatedOneOverZ += fInterpolatedOneOverZDeltaX;
        }

        if (fMaxDifference > 0.0f) {
            return true;
        }

        iWeight1Start += iWeight1DeltaY;
        iWeight2Start += iWeight2DeltaY;
        iWeight3Start += iWeight3DeltaY;
        fInterpolatedOneOverZStart += fInterpolatedOneOverZDeltaY;
        pfDepthBuffer += uStride;
    }

    return false;
}

// match: 0x013A5DB0
bool Asura_OcclusionMap::Reference_TestQuad(const Asura_Occ_SSVertex &xV1, const Asura_Occ_SSVertex &xV2, const Asura_Occ_SSVertex &xV3, const Asura_Occ_SSVertex &xV4, unsigned int uBufferToRead) const
{
    if (Reference_TestTriangle(xV1, xV2, xV3, uBufferToRead)) {
        return true;
    }
    return Reference_TestTriangle(xV3, xV4, xV1, uBufferToRead);
}

// match: 0x013A5E50
void Asura_OcclusionMap::FillHierarchicalData()
{
    if (m_uNumberOfBuffers == 1u || m_bIsBlank) {
        return;
    }

    unsigned int uWidth = m_iWidth;
    unsigned int uHeight = m_iHeight;

    for (unsigned int uBuffer = 1u; uBuffer < m_uNumberOfBuffers; ++uBuffer) {
        float *pfSource = m_ppfDepthBuffer[uBuffer - 1];
        float *pfDest = m_ppfDepthBuffer[uBuffer];
        unsigned int uStride = uWidth;
        uWidth >>= 1;
        uHeight >>= 1;

        Asura_Mem::Prefetch128Bytes(pfDest, 0u);
        for (unsigned int y = 0; y < uHeight; ++y) {
            for (unsigned int u = 0; u < (uWidth >> 5); ++u) {
                Asura_Mem::Prefetch128Bytes(pfDest, 128u);
                for (unsigned int x = 0; x < 32u; ++x) {
                    float fMin = *pfSource;
                    fMin = Asura_Maths::Min(fMin, pfSource[1]);
                    fMin = Asura_Maths::Min(fMin, pfSource[uStride]);
                    fMin = Asura_Maths::Min(fMin, pfSource[uStride + 1]);
                    pfSource += 2;
                    *pfDest++ = fMin;
                }
            }
            pfSource += uStride;
        }
    }
}

// match: 0x013A60C0
bool Asura_OcclusionMap::TestAABB(const Asura_Bounding_Box &xAABB, bool bDoAccurateTest) const
{
    if (m_bIsBlank) {
        return true;
    }

    Asura_Vector_3 xAxis(m_xCameraDirection);
    Asura_Vector_3 xPoint;
    Asura_Bounding_Box xLocalAABB = xAABB;
    xLocalAABB.Grow(0.1f);
    {
        const float fAxisX = xAxis.x;
        const float fAxisY = xAxis.y;
        const float fAxisZ = xAxis.z;

        xPoint.x = (fAxisX >= 0.0f) ? xLocalAABB.MinX : xLocalAABB.MaxX;
        xPoint.y = (fAxisY >= 0.0f) ? xLocalAABB.MinY : xLocalAABB.MaxY;
        xPoint.z = (fAxisZ >= 0.0f) ? xLocalAABB.MinZ : xLocalAABB.MaxZ;
    }
    float fZDistanceToAABB = (xPoint * xAxis) - m_fCameraPosDotDirection;
    if (fZDistanceToAABB <= fASURA_OCCLUSION_NEAR_Z_PLANE) {
        return true;
    }

    Asura_Matrix_3x3 xWorldToView(m_xWorldToView);
    Asura_Vector_3 xCameraPosition(m_xCameraPosition);

    Asura_Vector_3 axVertices[8] = {
        Asura_Vector_3(xLocalAABB.MinX, xLocalAABB.MinY, xLocalAABB.MinZ),
        Asura_Vector_3(xLocalAABB.MaxX, xLocalAABB.MinY, xLocalAABB.MinZ),
        Asura_Vector_3(xLocalAABB.MinX, xLocalAABB.MaxY, xLocalAABB.MinZ),
        Asura_Vector_3(xLocalAABB.MaxX, xLocalAABB.MaxY, xLocalAABB.MinZ),
        Asura_Vector_3(xLocalAABB.MinX, xLocalAABB.MinY, xLocalAABB.MaxZ),
        Asura_Vector_3(xLocalAABB.MaxX, xLocalAABB.MinY, xLocalAABB.MaxZ),
        Asura_Vector_3(xLocalAABB.MinX, xLocalAABB.MaxY, xLocalAABB.MaxZ),
        Asura_Vector_3(xLocalAABB.MaxX, xLocalAABB.MaxY, xLocalAABB.MaxZ),
    };

    for (unsigned int u = 0; u < 8u; ++u) {
        Asura_Vector_3 xPos(axVertices[u]);
        xPos -= xCameraPosition;
        xPos = xPos * xWorldToView;
        float fOneOverZ = 1.0f / xPos.GetZ();
        axVertices[u] = Asura_Vector_3(xPos.GetX() * fOneOverZ, xPos.GetY() * fOneOverZ, fOneOverZ);
    }

    float fMinX = LargeFloat;
    float fMaxX = -LargeFloat;
    float fMinY = LargeFloat;
    float fMaxY = -LargeFloat;
    float fMaxOneOverZ = 0.0f;
    float fMinOneOverZ = LargeFloat;

    for (unsigned int u = 0; u < 8u; ++u) {
        Asura_Vector_3 xPos(axVertices[u]);
        float fOneOverZ = xPos.GetZ();
        fMaxOneOverZ = Asura_Maths::Max(fOneOverZ, fMaxOneOverZ);
        fMinOneOverZ = Asura_Maths::Min(fOneOverZ, fMinOneOverZ);
        float fX = xPos.GetX();
        fMinX = Asura_Maths::Min(fX, fMinX);
        fMaxX = Asura_Maths::Max(fX, fMaxX);
        float fY = xPos.GetY();
        fMinY = Asura_Maths::Min(fY, fMinY);
        fMaxY = Asura_Maths::Max(fY, fMaxY);
    }

    const float fOneOverTanHalfFovX = Asura_Camera::GetOneOverTanHalfFovX();
    const float fOneOverTanHalfFovY = Asura_Camera::GetOneOverTanHalfFovY();

    int iMinX = Asura_Maths::FloatToInt_Chop((fMinX * fOneOverTanHalfFovX + 1.0f) * m_fHalfWidth);
    int iMaxX = Asura_Maths::FloatToInt_Chop((fMaxX * fOneOverTanHalfFovX + 1.0f) * m_fHalfWidth);
    int iMinY = Asura_Maths::FloatToInt_Chop((fMinY * fOneOverTanHalfFovY + 1.0f) * m_fHalfHeight);
    int iMaxY = Asura_Maths::FloatToInt_Chop((fMaxY * fOneOverTanHalfFovY + 1.0f) * m_fHalfHeight);

    iMinX = FastMax(0, iMinX);
    iMinX = FastMin(m_iWidth - 1, iMinX);
    iMaxX = FastMax(0, iMaxX);
    iMaxX = FastMin(m_iWidth - 1, iMaxX);
    iMinY = FastMax(0, iMinY);
    iMinY = FastMin(m_iHeight - 1, iMinY);
    iMaxY = FastMax(0, iMaxY);
    iMaxY = FastMin(m_iHeight - 1, iMaxY);

    unsigned int uBufferToRead = 0u;
    unsigned int uBufferWidth = m_iWidth;
    while (uBufferToRead < m_uNumberOfBuffers - 1 && (iMaxX - iMinX) > 2 && (iMaxY - iMinY) > 2) {
        uBufferWidth >>= 1;
        iMinX >>= 1;
        iMaxX >>= 1;
        iMinY >>= 1;
        iMaxY >>= 1;
        ++uBufferToRead;
    }

    const float *pfBuffer = m_ppfDepthBuffer[uBufferToRead] + (iMinY * uBufferWidth + iMinX);
    const int iStride = uBufferWidth - (iMaxX - iMinX + 1);
    float fBufferMinOverZ = LargeFloat;
    float fBufferMaxOverZ = 0.0f;

    for (int y = iMinY; y <= iMaxY; ++y) {
        for (int x = iMinX; x <= iMaxX; ++x) {
            float fBufferValue = *pfBuffer++;
            fBufferMinOverZ = (fBufferValue - fBufferMinOverZ >= 0.0f) ? fBufferMinOverZ : fBufferValue;
            fBufferMaxOverZ = (fBufferValue - fBufferMaxOverZ >= 0.0f) ? fBufferValue : fBufferMaxOverZ;
        }
        pfBuffer += iStride;
    }

    if (fBufferMinOverZ > fMaxOneOverZ) {
        return false;
    }
    if (!bDoAccurateTest) {
        return true;
    }
    if (fMinOneOverZ > fBufferMaxOverZ) {
        return true;
    }

    uBufferToRead = 0u;
    Asura_Occ_SSVertex axScreenSpaceVerts[8];
    for (unsigned int u = 0; u < 8u; ++u) {
        Asura_Vector_3 xPos(axVertices[u]);
        axScreenSpaceVerts[u].m_iX = Asura_Maths::FloatToInt_Chop((1.0f + xPos.GetX() * fOneOverTanHalfFovX) * m_fHalfWidth) >> uBufferToRead;
        axScreenSpaceVerts[u].m_iY = Asura_Maths::FloatToInt_Chop((1.0f + xPos.GetY() * fOneOverTanHalfFovY) * m_fHalfHeight) >> uBufferToRead;
        axScreenSpaceVerts[u].m_fX = static_cast<float>(axScreenSpaceVerts[u].m_iX);
        axScreenSpaceVerts[u].m_fY = static_cast<float>(axScreenSpaceVerts[u].m_iY);
        axScreenSpaceVerts[u].m_fOneOverZ = xPos.GetZ();
    }
    {
        const unsigned int *puIndex = g_auCuboidQuadIndices;
        for (unsigned int u = 0; u < 6u; ++u) {
            const Asura_Occ_SSVertex &xV1 = axScreenSpaceVerts[*puIndex++];
            const Asura_Occ_SSVertex &xV2 = axScreenSpaceVerts[*puIndex++];
            const Asura_Occ_SSVertex &xV3 = axScreenSpaceVerts[*puIndex++];
            const Asura_Occ_SSVertex &xV4 = axScreenSpaceVerts[*puIndex++];
            if (Asura_Visibility_System::ShouldUsePlatformVersion()) {
                if (Platform_TestQuad(xV1, xV2, xV3, xV4, uBufferToRead)) {
                    return true;
                }
            } else {
                if (Reference_TestQuad(xV1, xV2, xV3, xV4, uBufferToRead)) {
                    return true;
                }
            }
        }
    }
    return false;
}
















































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































// match: 0x013A7230
void Asura_OcclusionMap::DebugRender(unsigned int uOpacity)
{
    uOpacity = Asura_Maths::Min<unsigned int>(uOpacity * 26, 255);
    if (m_pxQuad == NULL) {




        m_pxQuad = new Asura_Textured_Quad();
        m_pxQuad->Init(m_iWidth, m_iHeight);
        m_pxQuad->SetRenderOption(Asura_Textured_Quad::SAMPLER_NEAREST);
        m_pxQuad->SetInvertValues(true, Asura_RGBA(0x0076B6FF));
        m_pxQuad->SetInvertColors(true);
    }

    const float *pfSource = m_ppfDepthBuffer[0];
    float fMin = LargeFloat;
    float fAverage = 0.0f;
    float fSamples = 0.0f;

    for (int i = 0; i < m_iHeight; ++i) {
        for (int j = 0; j < m_iWidth; ++j) {
            float fOneOverZ = *pfSource++;
            if (fOneOverZ == 0.0f) {
                continue;
            }
            float fZ = 1.0f / fOneOverZ;
            fMin = Asura_Maths::Min(fZ, fMin);
            fAverage += fZ;
            fSamples += 1.0f;
        }
    }

    const float fAverageZ = fAverage / fSamples;
    const float fRangeScale = 64.0f / (fAverageZ - fMin + 3.0f);
    m_pxQuad->SetRangeScale(fRangeScale, fMin);
    m_pxQuad->SetOpacity(uOpacity);
    m_pxQuad->Update(m_ppfDepthBuffer[0], Asura_Textured_Quad::DATA_FLOAT, m_iWidth, m_iHeight, 1, 0xFF00);
    m_pxQuad->Render();
}
