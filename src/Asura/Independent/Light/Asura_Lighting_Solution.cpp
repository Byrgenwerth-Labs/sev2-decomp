#include "Light\Asura_Lighting_Solution.h"
#include "Animation\Asura_Hierarchy.h"
#include "Core\Asura_LOS.h"
#include "Light\Asura_GI_Solution.h"
#include "Light\Asura_Photon.h"
#include "Physics\Asura_Physics_Environment.h"


















// match: 0x0101FDD0
Asura_Lighting_Solution::Asura_Lighting_Solution()
{
    Reset();
}

// match: 0x0101FE30
Asura_Lighting_Solution::~Asura_Lighting_Solution()
{
}

// match: 0x0101FE70
void Asura_Lighting_Solution::Reset()
{
    m_xLightingPosition.Zero();
    m_bStaticValid = false;
    m_bInSunlight = false;
    m_bInSunlightValid = false;
}

// match: 0x0101FF00
void Asura_Lighting_Solution::SetPosition(const Asura_Vector_3 &xPosition)
{
    if (m_bStaticValid) {
        const float fTolerance = 0.1f * 0.1f;
        if (xPosition.ApproximatelyEquals(m_xLightingPosition, fTolerance)) {
            return;
        }
        m_bStaticValid = false;
        m_bInSunlightValid = false;
    }

    m_xLightingPosition = xPosition;
}

// match: 0x0101FFD0
void Asura_Lighting_Solution::RecalculateLighting(bool bIncludeStaticLight, bool bIncludeDynamicLight)
{
    Asura_GI_Solution::s_xStaticSHForCurrentRender.Zero();
    Asura_GI_Solution::s_xDynamicSHForCurrentRender.Zero();
    Asura_GI_Solution::s_xSHForCurrentRender.Zero();

    if (bIncludeStaticLight) {
        if (!m_bStaticValid) {
            Asura_GI_Solution::GetStaticIrradiance(m_xStoredStaticIrradiance, m_xLightingPosition);
            m_bStaticValid = true;
        }

        Asura_GI_Solution::s_xSHForCurrentRender += m_xStoredStaticIrradiance;
        Asura_GI_Solution::s_xStaticSHForCurrentRender = m_xStoredStaticIrradiance;
    }

    if (bIncludeDynamicLight) {
        Asura_SphericalHarmonics_Order2_RGB xTemp;
        Asura_GI_Solution::GetDynamicIrradiance(xTemp, m_xLightingPosition);

        const Asura_Photon *pxSun = Asura_Photon_System::GetSunlightPhoton();

        if (pxSun != NULL) {
            Asura_Vector_3 xSunDirection = -pxSun->GetOrientation().GetColumn2();

            if (!m_bInSunlightValid) {
                Asura_Vector_3 xRayStart = m_xLightingPosition + xSunDirection * 0.05f;
                Asura_LOS_InputData xInput(xRayStart, xSunDirection, 0u);
                Asura_LOS_OutputData xOutput;

                xOutput.Reset(LargeFloat);

                bool bHitSomething = Asura_Physics_Environment::FindPolyInLOS(&xInput, &xOutput);

                m_bInSunlight = !bHitSomething;
                m_bInSunlightValid = true;
            }

            if (m_bInSunlight) {
                Asura_SphericalHarmonics_Order2_RGB xSunSH;
                const float fR = pxSun->GetRedComponent();
                const float fG = pxSun->GetGreenComponent();
                const float fB = pxSun->GetBlueComponent();
                xSunSH.Zero();
                xSunSH.AddSampleForDirection(fR, fG, fB, xSunDirection);
                xSunSH.ScaleCoefficientsForIrradiance();

                xTemp += xSunSH;
            }
        }

        Asura_GI_Solution::s_xSHForCurrentRender += xTemp;
        Asura_GI_Solution::s_xDynamicSHForCurrentRender = xTemp;
    }
}

// match: 0x01020550
void Asura_Lighting_Solution::RecalculateLighting(Asura_SphericalHarmonics_Order2_RGB &xResult, bool bIncludeStaticLight, bool bIncludeDynamicLight)
{
    xResult.Zero();

    if (bIncludeDynamicLight) {
        Asura_GI_Solution::GetDynamicIrradiance(xResult, m_xLightingPosition);

        const Asura_Photon *pxSun = Asura_Photon_System::GetSunlightPhoton();

        if (pxSun != NULL) {
            Asura_Vector_3 xSunDirection = -pxSun->GetOrientation().GetColumn2();

            if (!m_bInSunlightValid) {
                Asura_Vector_3 xRayStart = m_xLightingPosition + xSunDirection * 0.05f;
                Asura_LOS_InputData xInput(xRayStart, xSunDirection, 0u);
                Asura_LOS_OutputData xOutput;

                xOutput.Reset(LargeFloat);

                bool bHitSomething = Asura_Physics_Environment::FindPolyInLOS(&xInput, &xOutput);

                m_bInSunlight = !bHitSomething;
                m_bInSunlightValid = true;
            }

            if (m_bInSunlight) {
                Asura_SphericalHarmonics_Order2_RGB xSunSH;
                const float fR = pxSun->GetRedComponent();
                const float fG = pxSun->GetGreenComponent();
                const float fB = pxSun->GetBlueComponent();
                xSunSH.Zero();
                xSunSH.AddSampleForDirection(fR, fG, fB, xSunDirection);
                xSunSH.ScaleCoefficientsForIrradiance();

                xResult += xSunSH;
            }
        }
    }

    if (bIncludeStaticLight) {
        if (!m_bStaticValid) {
            Asura_GI_Solution::GetStaticIrradiance(m_xStoredStaticIrradiance, m_xLightingPosition);
            m_bStaticValid = true;
        }

        xResult += m_xStoredStaticIrradiance;
    }
}
