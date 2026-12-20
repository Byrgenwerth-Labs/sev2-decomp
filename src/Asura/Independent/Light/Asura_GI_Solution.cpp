#include "Light/Asura_GI_Solution.h"
#include "Core/Asura_DynamicBVH.h"
#include "Core/Asura_Maths.h"
#include "Light/Asura_Photon.h"
#include "Rendering/Asura_Colour.h"
#include "Animation/Asura_Hierarchy.h"
// data: 0x01BAEBB0
Asura_SphericalHarmonics_Order2_RGB Asura_GI_Solution::s_xSHForCurrentRender;
// data: 0x01BAEB80
Asura_SphericalHarmonics_Order2_RGB Asura_GI_Solution::s_xStaticSHForCurrentRender;
// data: 0x01BAEB50
Asura_SphericalHarmonics_Order2_RGB Asura_GI_Solution::s_xDynamicSHForCurrentRender;




































// data: 0x01BAEBE8
Asura_GI_Solution_Handler Asura_GI_Solution::s_xHandler;


// match: 0x0101DF20
void Asura_GI_Solution::Initialise()
{
    s_xHandler.Initialise();
}













// match: 0x0101DF70
void Asura_GI_Solution::Shutdown()
{
    s_xHandler.Shutdown();
}







// match: 0x0101DFC0
void Asura_GI_Solution::Reset()
{
    s_xHandler.Reset();
}






























































































































// match: 0x0101E010
Asura_GI_Solution_Handler::Asura_GI_Solution_Handler()
{
}








// match: 0x0101E050
Asura_GI_Solution_Handler::~Asura_GI_Solution_Handler()
{
}




// match: 0x0101E090
void Asura_GI_Solution_Handler::Initialise()
{
    m_uNumberOfSamples = 0u;
    m_pxSamples = NULL;
}
// match: 0x0101E0E0
void Asura_GI_Solution_Handler::Shutdown()
{
    delete[] m_pxSamples;
    m_pxSamples = NULL;
    m_uNumberOfSamples = 0u;
}






// match: 0x0101E160
void Asura_GI_Solution_Handler::Reset()
{
    delete[] m_pxSamples;
    m_pxSamples = NULL;
    m_uNumberOfSamples = 0u;
}

// match: 0x0101E1E0
void Asura_GI_Solution_Handler::GetStaticIrradiance(Asura_SphericalHarmonics_Order2_RGB &xResult, const Asura_Vector_3 &xPosition)
{
    xResult.Zero();

    const Asura_GI_IrradianceSample *apxProximalSamples[6];
    float afProximalSampleDistancesSquared[6];

    if (m_pxSamples == NULL || m_uNumberOfSamples == 0u) {
















        ASURA_ASSERT(false, "There are no GI samples. Please flag level and/or select Recalc Entity GI Solution in the GI mode.");
        xResult.m_afRedCoefficients[2] = xResult.m_afGreenCoefficients[2] = xResult.m_afBlueCoefficients[2] = -1.0f;
        return;
    }

    float fMaxDistanceSquared = 0.0f;
    unsigned int uNumberOfProximalSamples = 0u;
    unsigned int uFurthestSample = 0u;

    unsigned int auStack[32];
    unsigned int *puStack = auStack;
    *puStack++ = 0u;

    unsigned int uIndex = 1u;
    unsigned int uMaxDepth = 0u;

    const float fPositionX = xPosition.x;
    const float fPositionY = xPosition.y;
    const float fPositionZ = xPosition.z;

    int iLoops = 0;

    while (true) {
        const Asura_GI_IrradianceSample &xSample = m_pxSamples[uIndex];
        const unsigned int uAxis = xSample.GetPlaneAxis();
        const float fPlaneDist = xPosition[uAxis] - xSample.m_afPosition[uAxis];

        unsigned int uLeftIndex = uIndex << 1;
        unsigned int uRightIndex = uLeftIndex;

        if (uLeftIndex < m_uNumberOfSamples - 1) {
            if (fPlaneDist > 0.0f) {
                ++uRightIndex;
            } else {
                ++uLeftIndex;
            }

            if (uNumberOfProximalSamples < 6u || fMaxDistanceSquared > fPlaneDist * fPlaneDist) {
                *puStack++ = uLeftIndex;
            }
            *puStack++ = uRightIndex;
        }

        unsigned int uDepth = static_cast<unsigned int>(puStack - auStack);
        if (uDepth > uMaxDepth) {
            uMaxDepth = uDepth;
        }

        uIndex = *--puStack;
        if (uIndex == 0u) {
            break;
        }

        {
            const float fDistX = xSample.m_afPosition[0] - fPositionX;
            const float fDistY = xSample.m_afPosition[1] - fPositionY;
            const float fDistZ = xSample.m_afPosition[2] - fPositionZ;
            const float fDistanceSquared = fDistX * fDistX + fDistY * fDistY + fDistZ * fDistZ;

            if (uNumberOfProximalSamples < 6u) {
                if (fDistanceSquared > fMaxDistanceSquared) {
                    fMaxDistanceSquared = fDistanceSquared;
                    uFurthestSample = uNumberOfProximalSamples;
                }
                apxProximalSamples[uNumberOfProximalSamples] = &xSample;
                afProximalSampleDistancesSquared[uNumberOfProximalSamples] = fDistanceSquared;
                ++uNumberOfProximalSamples;
            } else if (fMaxDistanceSquared > fDistanceSquared) {
                apxProximalSamples[uFurthestSample] = &xSample;
                afProximalSampleDistancesSquared[uFurthestSample] = fDistanceSquared;

                uFurthestSample = 0u;
                fMaxDistanceSquared = afProximalSampleDistancesSquared[0];
                for (unsigned int uSample = 1u; uSample < 6u; ++uSample) {
                    if (afProximalSampleDistancesSquared[uSample] > fMaxDistanceSquared) {
                        fMaxDistanceSquared = afProximalSampleDistancesSquared[uSample];
                        uFurthestSample = uSample;
                    }
                }
            }
        }
        ++iLoops;
    }

    if (uNumberOfProximalSamples) {
        float fTotal = 0.0f;
        for (unsigned int u = 0u; u < uNumberOfProximalSamples; ++u) {
            afProximalSampleDistancesSquared[u] += 0.001f;
            const float fScale = 1.0f / afProximalSampleDistancesSquared[u];
            fTotal += fScale;

            Asura_SphericalHarmonics_Order2_RGB xSample;
            for (unsigned int v = 0u; v < 12u; ++v) {
                xSample[v] = apxProximalSamples[u]->m_afCoefficients[v];
            }
            xResult.ScaledAdd(xSample, fScale);
        }
        xResult.Scale(1.0f / fTotal);
    }
}

class DynamicIrradianceBVHCallbackFunctor {
public:





























































































    // match: 0x0101EE40
    DynamicIrradianceBVHCallbackFunctor(const Asura_Vector_3 &xTestPos, Asura_SphericalHarmonics_Order2_RGB &xResult)
        : m_xTestPos(xTestPos), m_xResult(xResult)
    {
    }
    // match: 0x0101F920
    bool ShouldStop() const { return false; }
    // match: 0x0101F960
    void operator()(const Asura_Photon &xPhoton)
    {
        float fR, fG, fB;
        if (xPhoton.GetLightIntensityAtPoint(m_xTestPos, fR, fG, fB)) {
            if (xPhoton.GetIsDirectional()) {
                m_xResult.AddSampleForDirection(fR, fG, fB, -xPhoton.GetOrientation().GetColumn2());
            } else {
                Asura_Vector_3 xDir = xPhoton.GetPosition() - m_xTestPos;
                xDir.Normalise();
                m_xResult.AddSampleForDirection(fR, fG, fB, xDir);
            }
        }
    }
private:
    const Asura_Vector_3 &m_xTestPos;
    Asura_SphericalHarmonics_Order2_RGB &m_xResult;
};










// match: 0x0101EBD0
void Asura_GI_Solution_Handler::GetDynamicIrradiance(Asura_SphericalHarmonics_Order2_RGB &xResult, const Asura_Vector_3 &xPosition)
{
    xResult.Zero();
    const Asura_DynamicBVH<Asura_Photon> *pxBVH = Asura_Photon_System::GetPhotonBVH();
    if (pxBVH != NULL) {
        DynamicIrradianceBVHCallbackFunctor xBVHCallbackFunctor(xPosition, xResult);
        pxBVH->TestPoint(xPosition, xBVHCallbackFunctor);
        xResult.ScaleCoefficientsForIrradiance();
    }
}









// match: 0x0101EE90
void Asura_GI_Solution_Handler::CalculateDiffuseAtPoint(Asura_RGBA &xDiffuse, const Asura_Vector_3 &xPosition, const Asura_Vector_3 &xNormal, bool bIncludeDynamic)
{
    Asura_SphericalHarmonics_Order2_RGB xTmpSH;
    if (bIncludeDynamic) {
        GetTotalIrradiance(xTmpSH, xPosition);
    } else {
        GetStaticIrradiance(xTmpSH, xPosition);
    }

    xDiffuse.m_fR = xTmpSH.m_afRedCoefficients[1] * xNormal.x
        + xTmpSH.m_afRedCoefficients[2] * xNormal.y
        + xTmpSH.m_afRedCoefficients[3] * xNormal.z
        + xTmpSH.m_afRedCoefficients[0];

    xDiffuse.m_fG = xTmpSH.m_afGreenCoefficients[1] * xNormal.x
        + xTmpSH.m_afGreenCoefficients[2] * xNormal.y
        + xTmpSH.m_afGreenCoefficients[3] * xNormal.z
        + xTmpSH.m_afGreenCoefficients[0];

    xDiffuse.m_fB = xTmpSH.m_afBlueCoefficients[1] * xNormal.x
        + xTmpSH.m_afBlueCoefficients[2] * xNormal.y
        + xTmpSH.m_afBlueCoefficients[3] * xNormal.z
        + xTmpSH.m_afBlueCoefficients[0];

    xDiffuse.Clamp();
}



// match: 0x0101F2A0
void Asura_GI_Solution_Handler::CalculateDiffuseAtPoint(Asura_RGBA &xDiffuse, const Asura_Vector_3 &xPosition)
{
    Asura_SphericalHarmonics_Order2_RGB xTmpSH;
    GetTotalIrradiance(xTmpSH, xPosition);

    xDiffuse.m_fR = Asura_Maths::Abs(xTmpSH.m_afRedCoefficients[0])
        + Asura_Maths::Abs(xTmpSH.m_afRedCoefficients[1])
        + Asura_Maths::Abs(xTmpSH.m_afRedCoefficients[2])
        + Asura_Maths::Abs(xTmpSH.m_afRedCoefficients[3]);

    xDiffuse.m_fG = Asura_Maths::Abs(xTmpSH.m_afGreenCoefficients[0])
        + Asura_Maths::Abs(xTmpSH.m_afGreenCoefficients[1])
        + Asura_Maths::Abs(xTmpSH.m_afGreenCoefficients[2])
        + Asura_Maths::Abs(xTmpSH.m_afGreenCoefficients[3]);

    xDiffuse.m_fB = Asura_Maths::Abs(xTmpSH.m_afBlueCoefficients[0])
        + Asura_Maths::Abs(xTmpSH.m_afBlueCoefficients[1])
        + Asura_Maths::Abs(xTmpSH.m_afBlueCoefficients[2])
        + Asura_Maths::Abs(xTmpSH.m_afBlueCoefficients[3]);

    xDiffuse.Clamp();
}
// match: 0x0101F510
void Asura_GI_Solution_Handler::GetTotalIrradiance(Asura_SphericalHarmonics_Order2_RGB &xResult, const Asura_Vector_3 &xPosition)
{
    Asura_SphericalHarmonics_Order2_RGB xDynamic;
    GetDynamicIrradiance(xDynamic, xPosition);
    GetStaticIrradiance(xResult, xPosition);
    xResult += xDynamic;
}
