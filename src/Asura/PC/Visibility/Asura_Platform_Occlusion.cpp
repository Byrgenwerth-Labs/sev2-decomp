#include "Visibility/Asura_Occlusion.h"












// match: 0x01424AC0
static inline int FastMin(int iA, int iB)
{
    int iDiff = iA - iB;
    int iMask = iDiff >> 31;
    return (iMask & iA) + (~iMask & iB);
}

// match: 0x01424B20
static inline int FastMax(int iA, int iB)
{
    int iDiff = iA - iB;
    int iMask = iDiff >> 31;
    return (iMask & iB) + (~iMask & iA);
}

// match: 0x01424B80
static inline int TripleMin(int iA, int iB, int iC)
{
    return FastMin(FastMin(iA, iB), iC);
}

// match: 0x01424BF0
static inline int TripleMax(int iA, int iB, int iC)
{
    return FastMax(FastMax(iA, iB), iC);
}

// match: 0x01425DF0
static inline int QuadMin(int iA, int iB, int iC, int iD)
{
    return FastMin(FastMin(iA, iB), FastMin(iC, iD));
}

// match: 0x01425E70
static inline int QuadMax(int iA, int iB, int iC, int iD)
{
    return FastMax(FastMax(iA, iB), FastMax(iC, iD));
}

// match: 0x01423C70
// Asura_OcclusionMap::Platform_RenderTriangle
void Asura_OcclusionMap::Platform_RenderTriangle(const Asura_Occ_SSVertex &xV1, const Asura_Occ_SSVertex &xV2, const Asura_Occ_SSVertex &xV3)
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

    iMinX = (FastMax(iMinX, 0) >> 2) << 2;
    iMaxX = ((FastMin(iMaxX, m_iWidth - 4) + 3) >> 2) << 2;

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

    float fX1 = xV1.m_fX;
    float fX2 = xV2.m_fX;
    float fX3 = xV3.m_fX;
    float fY1 = xV1.m_fY;
    float fY2 = xV2.m_fY;
    float fY3 = xV3.m_fY;

    float fWeight1DeltaY = fX2 - fX3;
    float fWeight2DeltaY = fX3 - fX1;
    float fWeight3DeltaY = fX1 - fX2;

    float fWeight1DeltaX = fY3 - fY2;
    float fWeight2DeltaX = fY1 - fY3;
    float fWeight3DeltaX = fY2 - fY1;

    float fWeight1Start = -fWeight1DeltaX * fX2 - fWeight1DeltaY * fY2;
    float fWeight2Start = -fWeight2DeltaX * fX3 - fWeight2DeltaY * fY3;
    float fWeight3Start = -fWeight3DeltaX * fX1 - fWeight3DeltaY * fY1;

    float fMinX = static_cast<float>(iMinX);
    float fMinY = static_cast<float>(iMinY);

    fWeight1Start += fWeight1DeltaY * fMinY + fWeight1DeltaX * fMinX;
    fWeight2Start += fWeight2DeltaY * fMinY + fWeight2DeltaX * fMinX;
    fWeight3Start += fWeight3DeltaY * fMinY + fWeight3DeltaX * fMinX;

    const float fOneOverZ1 = xV1.m_fOneOverZ;
    const float fOneOverZ2 = xV2.m_fOneOverZ;
    const float fOneOverZ3 = xV3.m_fOneOverZ;

    const float fOneOverSumOfWeights = 1.0f / (fWeight1Start + fWeight2Start + fWeight3Start);

    float fInterpolatedOneOverZStart = (fWeight1Start * fOneOverZ1 + fWeight2Start * fOneOverZ2 + fWeight3Start * fOneOverZ3) * fOneOverSumOfWeights;
    const float fInterpolatedOneOverZDeltaX = (fWeight1DeltaX * fOneOverZ1 + fWeight2DeltaX * fOneOverZ2 + fWeight3DeltaX * fOneOverZ3) * fOneOverSumOfWeights;
    const float fInterpolatedOneOverZDeltaY = (fWeight1DeltaY * fOneOverZ1 + fWeight2DeltaY * fOneOverZ2 + fWeight3DeltaY * fOneOverZ3) * fOneOverSumOfWeights;

    int iStride = m_iWidth;
    __m128 *pxDepthBuffer = static_cast<__m128 *>(static_cast<void *>(&m_ppfDepthBuffer[0][iMinY * iStride]));

    __m128 xZStepX = _mm_set1_ps(fInterpolatedOneOverZDeltaX * 4.0f);
    __m128 xZStepY = _mm_set1_ps(fInterpolatedOneOverZDeltaY);

    __m128 xPixelSteps = { 0.0f, 1.0f, 2.0f, 3.0f };

    __m128 xInterpolatedOneOverZStart = _mm_set1_ps(fInterpolatedOneOverZStart);
    xInterpolatedOneOverZStart = _mm_add_ps(_mm_mul_ps(_mm_set1_ps(fInterpolatedOneOverZDeltaX), xPixelSteps), xInterpolatedOneOverZStart);

    __m128 xWeight1DeltaX = _mm_set1_ps(fWeight1DeltaX * 4.0f);
    __m128 xWeight2DeltaX = _mm_set1_ps(fWeight2DeltaX * 4.0f);
    __m128 xWeight3DeltaX = _mm_set1_ps(fWeight3DeltaX * 4.0f);

    __m128 xWeight1DeltaY = _mm_set1_ps(fWeight1DeltaY);
    __m128 xWeight2DeltaY = _mm_set1_ps(fWeight2DeltaY);
    __m128 xWeight3DeltaY = _mm_set1_ps(fWeight3DeltaY);

    __m128 xPixelStartWeights1 = _mm_add_ps(_mm_mul_ps(_mm_set1_ps(fWeight1DeltaX), xPixelSteps), _mm_set1_ps(fWeight1Start));
    __m128 xPixelStartWeights2 = _mm_add_ps(_mm_mul_ps(_mm_set1_ps(fWeight2DeltaX), xPixelSteps), _mm_set1_ps(fWeight2Start));
    __m128 xPixelStartWeights3 = _mm_add_ps(_mm_mul_ps(_mm_set1_ps(fWeight3DeltaX), xPixelSteps), _mm_set1_ps(fWeight3Start));

    iMinX /= 4;
    iMaxX /= 4;
    iStride /= 4;

    __m128 xZero = _mm_setzero_ps();

    for (int y = iMinY; y <= iMaxY; y++) {
        __m128 xPixelWeights1 = xPixelStartWeights1;
        __m128 xPixelWeights2 = xPixelStartWeights2;
        __m128 xPixelWeights3 = xPixelStartWeights3;

        __m128 xInterpolatedOneOverZ = xInterpolatedOneOverZStart;

        for (int x = iMinX; x <= iMaxX; x++) {
            __m128 xOneOverZ = _mm_andnot_ps(_mm_cmplt_ps(xPixelWeights1, xZero), xInterpolatedOneOverZ);
            xOneOverZ = _mm_andnot_ps(_mm_cmplt_ps(xPixelWeights2, xZero), xOneOverZ);
            xOneOverZ = _mm_andnot_ps(_mm_cmplt_ps(xPixelWeights3, xZero), xOneOverZ);

            pxDepthBuffer[x] = _mm_max_ps(pxDepthBuffer[x], xOneOverZ);

            xPixelWeights1 = _mm_add_ps(xWeight1DeltaX, xPixelWeights1);
            xPixelWeights2 = _mm_add_ps(xWeight2DeltaX, xPixelWeights2);
            xPixelWeights3 = _mm_add_ps(xWeight3DeltaX, xPixelWeights3);

            xInterpolatedOneOverZ = _mm_add_ps(xZStepX, xInterpolatedOneOverZ);
        }

        xPixelStartWeights1 = _mm_add_ps(xWeight1DeltaY, xPixelStartWeights1);
        xPixelStartWeights2 = _mm_add_ps(xWeight2DeltaY, xPixelStartWeights2);
        xPixelStartWeights3 = _mm_add_ps(xWeight3DeltaY, xPixelStartWeights3);

        xInterpolatedOneOverZStart = _mm_add_ps(xZStepY, xInterpolatedOneOverZStart);

        pxDepthBuffer += iStride;
    }

    m_bIsBlank = false;
}

// match: 0x01424C60
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
bool Asura_OcclusionMap::Platform_TestQuad(const Asura_Occ_SSVertex &xV1, const Asura_Occ_SSVertex &xV2, const Asura_Occ_SSVertex &xV3, const Asura_Occ_SSVertex &xV4, unsigned int uBufferToRead) const
{
    const int iX1 = xV1.m_iX;
    const int iX2 = xV2.m_iX;
    const int iX3 = xV3.m_iX;
    const int iX4 = xV4.m_iX;

    const int iY1 = xV1.m_iY;
    const int iY2 = xV2.m_iY;
    const int iY3 = xV3.m_iY;
    const int iY4 = xV4.m_iY;

    int iMinX = QuadMin(iX1, iX2, iX3, iX4);
    int iMaxX = QuadMax(iX1, iX2, iX3, iX4);

    iMinX = (FastMax(iMinX, 0) >> 2) << 2;
    iMaxX = ((FastMin(iMaxX, (m_iWidth >> uBufferToRead) - 4) + 3) >> 2) << 2;

    if (iMinX > iMaxX) {
        return false;
    }

    int iMinY = QuadMin(iY1, iY2, iY3, iY4);
    int iMaxY = QuadMax(iY1, iY2, iY3, iY4);

    iMinY = FastMax(iMinY, 0);
    iMaxY = FastMin(iMaxY, (m_iHeight >> uBufferToRead) - 1);

    if (iMinY > iMaxY) {
        return false;
    }

    float fX1 = xV1.m_fX;
    float fX2 = xV2.m_fX;
    float fX3 = xV3.m_fX;
    float fX4 = xV4.m_fX;
    float fY1 = xV1.m_fY;
    float fY2 = xV2.m_fY;
    float fY3 = xV3.m_fY;
    float fY4 = xV4.m_fY;

    float fMinX = static_cast<float>(iMinX);
    float fMinY = static_cast<float>(iMinY);

    float fWeight1DeltaY = fX2 - fX3;
    float fWeight2DeltaY = fX3 - fX1;
    float fWeight3DeltaY = fX1 - fX2;
    float fWeight4DeltaY = fX4 - fX1;
    float fWeight5DeltaY = fX3 - fX4;

    float fWeight1DeltaX = fY3 - fY2;
    float fWeight2DeltaX = fY1 - fY3;
    float fWeight3DeltaX = fY2 - fY1;
    float fWeight4DeltaX = fY1 - fY4;
    float fWeight5DeltaX = fY4 - fY3;

    float fWeight1Start = (fMinY - fY2) * fWeight1DeltaY + (fMinX - fX2) * fWeight1DeltaX;
    float fWeight2Start = (fMinY - fY3) * fWeight2DeltaY + (fMinX - fX3) * fWeight2DeltaX;
    float fWeight3Start = (fMinY - fY1) * fWeight3DeltaY + (fMinX - fX1) * fWeight3DeltaX;
    float fWeight4Start = (fMinY - fY4) * fWeight4DeltaY + (fMinX - fX4) * fWeight4DeltaX;
    float fWeight5Start = (fMinY - fY3) * fWeight5DeltaY + (fMinX - fX3) * fWeight5DeltaX;

    const float fOneOverZ1 = xV1.m_fOneOverZ;
    const float fOneOverZ2 = xV2.m_fOneOverZ;
    const float fOneOverZ3 = xV3.m_fOneOverZ;

    const float fOneOverSumOfWeights = 1.0f / (fWeight1Start + fWeight2Start + fWeight3Start);

    float fInterpolatedOneOverZStart = (fWeight1Start * fOneOverZ1 + fWeight2Start * fOneOverZ2 + fWeight3Start * fOneOverZ3) * fOneOverSumOfWeights;
    const float fInterpolatedOneOverZDeltaX = (fWeight1DeltaX * fOneOverZ1 + fWeight2DeltaX * fOneOverZ2 + fWeight3DeltaX * fOneOverZ3) * fOneOverSumOfWeights;
    const float fInterpolatedOneOverZDeltaY = (fWeight1DeltaY * fOneOverZ1 + fWeight2DeltaY * fOneOverZ2 + fWeight3DeltaY * fOneOverZ3) * fOneOverSumOfWeights;

    int iStride = m_iWidth >> uBufferToRead;
    __m128 *pxDepthBuffer = static_cast<__m128 *>(static_cast<void *>(&m_ppfDepthBuffer[uBufferToRead][iMinY * iStride]));

    __m128 xZStepX = _mm_set1_ps(fInterpolatedOneOverZDeltaX);
    __m128 xZStepY = _mm_set1_ps(fInterpolatedOneOverZDeltaY);

    __m128 xPixelSteps = { 0.0f, 1.0f, 2.0f, 3.0f };
    __m128 xFour = { 4.0f, 4.0f, 4.0f, 4.0f };

    __m128 xInterpolatedOneOverZStart = _mm_add_ps(_mm_mul_ps(xZStepX, xPixelSteps), _mm_set1_ps(fInterpolatedOneOverZStart));

    __m128 xWeight1DeltaX = _mm_set1_ps(fWeight1DeltaX);
    __m128 xWeight2DeltaX = _mm_set1_ps(fWeight3DeltaX);
    __m128 xWeight3DeltaX = _mm_set1_ps(fWeight4DeltaX);
    __m128 xWeight4DeltaX = _mm_set1_ps(fWeight5DeltaX);

    __m128 xWeight1DeltaY = _mm_set1_ps(fWeight1DeltaY);
    __m128 xWeight2DeltaY = _mm_set1_ps(fWeight3DeltaY);
    __m128 xWeight3DeltaY = _mm_set1_ps(fWeight4DeltaY);
    __m128 xWeight4DeltaY = _mm_set1_ps(fWeight5DeltaY);

    __m128 xPixelStartWeights1 = _mm_add_ps(_mm_mul_ps(xWeight1DeltaX, xPixelSteps), _mm_set1_ps(fWeight1Start));
    __m128 xPixelStartWeights2 = _mm_add_ps(_mm_mul_ps(xWeight2DeltaX, xPixelSteps), _mm_set1_ps(fWeight3Start));
    __m128 xPixelStartWeights3 = _mm_add_ps(_mm_mul_ps(xWeight3DeltaX, xPixelSteps), _mm_set1_ps(fWeight4Start));
    __m128 xPixelStartWeights4 = _mm_add_ps(_mm_mul_ps(xWeight4DeltaX, xPixelSteps), _mm_set1_ps(fWeight5Start));

    iMinX /= 4;
    iMaxX /= 4;
    iStride /= 4;

    xWeight1DeltaX = _mm_mul_ps(xWeight1DeltaX, xFour);
    xWeight2DeltaX = _mm_mul_ps(xWeight2DeltaX, xFour);
    xWeight3DeltaX = _mm_mul_ps(xWeight3DeltaX, xFour);
    xWeight4DeltaX = _mm_mul_ps(xWeight4DeltaX, xFour);

    xZStepX = _mm_mul_ps(xZStepX, xFour);

    __m128 xZero = _mm_setzero_ps();
    __m128 xMax = xZero;

    for (int y = iMinY; y <= iMaxY; y++) {
        __m128 xPixelWeights1 = xPixelStartWeights1;
        __m128 xPixelWeights2 = xPixelStartWeights2;
        __m128 xPixelWeights3 = xPixelStartWeights3;
        __m128 xPixelWeights4 = xPixelStartWeights4;

        __m128 xInterpolatedOneOverZ = xInterpolatedOneOverZStart;

        for (int x = iMinX; x <= iMaxX; x++) {
            __m128 xOneOverZ = _mm_and_ps(_mm_cmpge_ps(xPixelWeights1, xZero), xInterpolatedOneOverZ);
            xOneOverZ = _mm_and_ps(_mm_cmpge_ps(xPixelWeights2, xZero), xOneOverZ);
            xOneOverZ = _mm_and_ps(_mm_cmpge_ps(xPixelWeights3, xZero), xOneOverZ);
            xOneOverZ = _mm_and_ps(_mm_cmpge_ps(xPixelWeights4, xZero), xOneOverZ);

            xOneOverZ = _mm_sub_ps(xOneOverZ, pxDepthBuffer[x]);
            xMax = _mm_max_ps(xMax, xOneOverZ);

            xPixelWeights1 = _mm_add_ps(xWeight1DeltaX, xPixelWeights1);
            xPixelWeights2 = _mm_add_ps(xWeight2DeltaX, xPixelWeights2);
            xPixelWeights3 = _mm_add_ps(xWeight3DeltaX, xPixelWeights3);
            xPixelWeights4 = _mm_add_ps(xWeight4DeltaX, xPixelWeights4);

            xInterpolatedOneOverZ = _mm_add_ps(xZStepX, xInterpolatedOneOverZ);
        }

        if (_mm_movemask_ps(_mm_cmple_ps(xMax, xZero)) != 0xF) {
            return true;
        }

        xPixelStartWeights1 = _mm_add_ps(xWeight1DeltaY, xPixelStartWeights1);
        xPixelStartWeights2 = _mm_add_ps(xWeight2DeltaY, xPixelStartWeights2);
        xPixelStartWeights3 = _mm_add_ps(xWeight3DeltaY, xPixelStartWeights3);
        xPixelStartWeights4 = _mm_add_ps(xWeight4DeltaY, xPixelStartWeights4);

        xInterpolatedOneOverZStart = _mm_add_ps(xZStepY, xInterpolatedOneOverZStart);

        pxDepthBuffer += iStride;
    }

    return false;
}
