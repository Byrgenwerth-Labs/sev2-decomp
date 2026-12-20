#include "SpecialFX/Asura_Lightshaft.h"
#include "SpecialFX/Asura_Lightshaft_System.h"



















// match: 0x011DE870
// Asura_LightShaft::UpdateBoundingBox
void Asura_LightShaft::UpdateBoundingBox()
{
    Asura_Bounding_Box xOBB;
    xOBB.Reset();

    Asura_Vector_3 xPoint;
    float afRadii[2];
    float afDistances[2];


    afRadii[0] = m_afRadii[0];
    afRadii[1] = m_afRadii[1];
    afDistances[0] = m_afDistances[0];
    afDistances[1] = m_afDistances[1];


    if (m_fCoronaSize > afRadii[0]) {
        afRadii[0] = m_fCoronaSize;
    }

    if (m_fCoronaDepth > afDistances[1]) {
        afDistances[1] = m_fCoronaDepth;
    }


    for (int i = 0; i < 2; ++i) {
        xPoint.x = afRadii[i];
        xPoint.y = afRadii[i];
        xPoint.z = afDistances[i];
        xOBB.Set(xPoint);
        xPoint.x = -afRadii[i];
        xPoint.y = -afRadii[i];
        xOBB.Set(xPoint);
    }

    m_xBB.FromOBB(xOBB, m_xOrient, false);
    m_xBB.Displace(m_xPos);
}

// match: 0x011DEAD0
// Asura_LightShaft::Render
void Asura_LightShaft::Render()
{
    if (m_bEnabled) {
        if (m_pxPreRenderFunctor != NULL) {
            m_pxPreRenderFunctor->Execute(*this);
        }
        Asura_LightShaft_System::Platform_RenderLightShaft(this);
    }
}
