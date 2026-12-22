#include "Rendering/Asura_DeferredShading.h"
#include "Animation/Asura_Animation.h"
#include "Animation/Asura_Hierarchy.h"
#include "Camera/Asura_Camera.h"
#include "Core/Asura_DynamicBVH.h"
#include "Core/Threads/Asura_Task_Queue.h"
#include "Interface/Asura_CommandConsole.h"
#include "Debugging/Asura_CPUProfile_Renderer.h"
#include "Debugging/Asura_DebugText.h"
#include "Debugging/Asura_RenderAnalysis.h"
#include "Light/Asura_Photon.h"
#include "Physics/Asura_ConvexHull.h"
#include "Physics/Asura_ConvexHull_Types.h"
#include "Rendering/Asura_AmbientOcclusion.h"
#include "Rendering/Asura_Fog.h"
#include "Rendering/Asura_Font_System.h"
#include "Rendering/Asura_Render.h"
#include "Shadows/Asura_Shadow_System.h"

// data: 0x01BD1B40
bool Asura_DeferredShading::s_bShowingPhotonOutlines = false;
// data: 0x01BD1B41
bool Asura_DeferredShading::s_bShowProjectorFrustums = false;
// data: 0x01A2FD90
bool Asura_DeferredShading::s_bUseZBufferOptimization = true;
// data: 0x01A2FD91
bool Asura_DeferredShading::s_bUseStencilBuffer = true;
// data: 0x01BD1B42
bool Asura_DeferredShading::s_bShowStencils = false;

// data: 0x01A2FD94
static float g_fShadowFadeStart = 0.25f;
// data: 0x01A2FD98
static float g_fShadowFadeEnd = 0.125f;
// data: 0x01A2FD9C
static float dvs_fLightCentricPhotonShadowMinRange = 0.0015f;

// data: 0x01BD1B44
static Asura_RenderPhotonData *g_pxRenderPhotonList = NULL;
// data: 0x01BD1B48
static Asura_RenderPhotonData *g_pxRenderProjectorList = NULL;
// data: 0x01BD1B4C
static Asura_Task_Queue<Asura_RenderPhotonData> *g_pxPhotonTask = NULL;
// data: 0x01BD1B50
static Asura_Task_Queue<Asura_RenderPhotonData> *g_pxProjectorTask = NULL;

// data: 0x01BD1B43
static bool dvs_bShowLightStats = false;
// data: 0x01BD1B54
static unsigned int g_uNumVisibleLights = 0;
// data: 0x01BD1B58
static unsigned int g_uNumLightsWithObjectShadows = 0;
// data: 0x01BD1B5C
static unsigned int g_uNumLightsWithEnvironmentShadows = 0;
// data: 0x01BD1B60
static unsigned int g_uNumObjectShadowCasters = 0;
// data: 0x01BD1B64
static unsigned int g_uNumEnvironmentShadowCasters = 0;
// data: 0x01BD1B3C
const Asura_RenderPhotonData *g_pxWorstLight = NULL;

// data: 0x01BD1B78
static Asura_ConvexHull_CameraFrustum g_xCameraViewFrustum;

// data: 0x01A2FDA0
static unsigned short g_ausCubeIndices[36] = {
    0, 1, 2, 2, 3, 0,
    1, 5, 6, 6, 2, 1,
    7, 6, 5, 5, 4, 7,
    0, 3, 7, 7, 4, 0,
    4, 5, 1, 1, 0, 4,
    7, 3, 2, 2, 6, 7
};

// data: 0x01BD1BC0
static Asura_Vector_3 g_axCubeVertices[8] = {
    Asura_Vector_3(-1.0f, -1.0f, -1.0f),
    Asura_Vector_3( 1.0f, -1.0f, -1.0f),
    Asura_Vector_3( 1.0f,  1.0f, -1.0f),
    Asura_Vector_3(-1.0f,  1.0f, -1.0f),
    Asura_Vector_3(-1.0f, -1.0f,  1.0f),
    Asura_Vector_3( 1.0f, -1.0f,  1.0f),
    Asura_Vector_3( 1.0f,  1.0f,  1.0f),
    Asura_Vector_3(-1.0f,  1.0f,  1.0f)
};










// match: 0x01144190
void Asura_DeferredShading::Initialise()
{
    Asura_DeferredShading::Platform_Initialise();

    Asura_DeferredShading::AddConsoleCommands();

    g_pxPhotonTask = new Asura_Task_Queue<Asura_RenderPhotonData>(Asura_Shadow_System::FindShadowCastersForPhoton);
    g_pxProjectorTask = new Asura_Task_Queue<Asura_RenderPhotonData>(Asura_Shadow_System::FindShadowCastersForProjector);
}

// match: 0x011442C0
void Asura_DeferredShading::AddConsoleCommands()
{
    {
        Asura_CommandConsole_Restrictions xRestrict(2u);
        Asura_CommandConsole::AddVar(L"Render.Deferred.ShowBuffers", &Asura_RenderAnalysis::s_abModeFlags[Asura_RenderAnalysis::DEFERRED_BUFFERS]);
        Asura_CommandConsole::AddVar(L"Render.Analysis.UseStencilBuffer", &Asura_DeferredShading::s_bUseStencilBuffer);

        Asura_CommandConsole::AddVar(L"Render.Deferred.ShowPhotons", &Asura_DeferredShading::s_bShowingPhotonOutlines);
        Asura_CommandConsole::AddVar(L"Render.Deferred.UseStencilBuffer", &Asura_DeferredShading::s_bUseStencilBuffer);
        Asura_CommandConsole::AddVar(L"Render.Deferred.ShowStencils", &Asura_DeferredShading::s_bShowStencils);
        Asura_CommandConsole::AddVar(L"Render.Deferred.ShowProjectors", &Asura_DeferredShading::s_bShowProjectorFrustums);

        Asura_CommandConsole::AddVar(L"Render.Shadows.ShadowFadeStart", &g_fShadowFadeStart, 0.01f, 1.0f);
        Asura_CommandConsole::AddVar(L"Render.Shadows.ShadowFadeEnd", &g_fShadowFadeEnd, 0.0f, 1.0f);

        Asura_CommandConsole::AddVar(L"Render.Analysis.LightingStats", &dvs_bShowLightStats);
    }
}






// match: 0x01144440
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Asura_DeferredShading::Shutdown()
{
    Asura_DeferredShading::Platform_Shutdown();

    delete g_pxPhotonTask;
    g_pxPhotonTask = NULL;
    delete g_pxProjectorTask;
    g_pxProjectorTask = NULL;
    delete g_pxRenderPhotonList;
    g_pxRenderPhotonList = NULL;
    delete g_pxRenderProjectorList;
    g_pxRenderProjectorList = NULL;
}




// match: 0x01144690
void Asura_DeferredShading::Reset()
{
    Asura_DeferredShading::Platform_Reset();
    delete g_pxRenderPhotonList;
    g_pxRenderPhotonList = NULL;
    delete g_pxRenderProjectorList;
    g_pxRenderProjectorList = NULL;
}





// match: 0x01144790
void Asura_DeferredShading::AddPhoton(Asura_Photon &xPhoton)
{
    if (!xPhoton.IsActive()) {
        return;
    }
    if (xPhoton.GetIsProjector()) {
        Asura_DeferredShading::AddProjector(xPhoton);
        return;
    }
    if (!Asura_Render::IsSystemEnabled(ASURA_RENDER_SYSTEM_PHOTONS)) {
        return;
    }
    if (xPhoton.GetMaxRange() <= 0.001f) {
        return;
    }
    float fDistanceFade = 1.0f;
    if (xPhoton.GetDistanceFadeEnable()) {
        Asura_Vector_3 xDisp = xPhoton.GetPosition() - *Asura_Camera::GetPosition();
        float fDist = xDisp.Magnitude();
        if (fDist > xPhoton.GetDistanceFadeStart()) {
            fDistanceFade = 1.0f - (fDist - xPhoton.GetDistanceFadeStart()) / xPhoton.GetDistanceFadeDist();
            if (fDistanceFade <= 0.0f) {
                return;
            }
        }
    }
    if (!xPhoton.IsVisible()) {
        return;
    }
    if (xPhoton.HasPreRenderFunctor()) {
        xPhoton.ExecutePreRenderFunctor();
        if (xPhoton.IsTooFaintToRender()) {
            return;
        }
    }
    const unsigned int uShadowFlags = xPhoton.GetShadowParameters().m_uFlags;
    bool bHasShadows = (uShadowFlags & 0x12) != 0;
    bHasShadows &= Asura_Shadow_System::AreShadowsEnabled();
    bHasShadows &= !xPhoton.GetIsSunlight();
    float fShadowStrength = xPhoton.GetShadowParameters().m_fShadowStrength;
    if (bHasShadows) {
        float fRelScale = Asura_Camera::GetLODMetricForSphere(xPhoton.GetPosition(), xPhoton.GetMaxRange());
        fRelScale = (fRelScale - g_fShadowFadeEnd) / (g_fShadowFadeStart - g_fShadowFadeEnd);
        fShadowStrength *= Asura_Maths::ClampToRange<float>(fRelScale, 0.0f, 1.0f);
        bHasShadows &= (fShadowStrength >= 0.01f);
    }
    if (!bHasShadows) {
        fShadowStrength = 0.0f;
    }






















    new Asura_RenderPhotonData(xPhoton, fDistanceFade, fShadowStrength);
}
// match: 0x01144D20
void Asura_DeferredShading::AddProjector(Asura_Photon &xProjector)
{
    if (!Asura_Render::IsSystemEnabled(ASURA_RENDER_SYSTEM_PROJECTORS)) {
        return;
    }
    float fDistanceFade = 1.0f;
    {
        Asura_Vector_3 xDisp = *Asura_Camera::GetPosition() - xProjector.GetPosition();
        float fDist = xDisp.Magnitude();
        if (fDist > xProjector.GetDistanceFadeStart()) {
            fDistanceFade = 1.0f - (fDist - xProjector.GetDistanceFadeStart()) / xProjector.GetDistanceFadeDist();
            if (fDistanceFade <= 0.0f) {
                return;
            }
        }
    }
    if (!xProjector.IsVisible()) {
        return;
    }
    {
        Asura_ConvexHull_Mesh xProjectorFrustum(xProjector.GetVertices(), 8u);
        if (!Asura_ConvexHull::Intersects(g_xCameraViewFrustum, xProjectorFrustum)) {
            return;
        }
    }
    xProjector.UpdateUVs();
    if (xProjector.HasPreRenderFunctor()) {
        xProjector.ExecutePreRenderFunctor();
        if (xProjector.IsTooFaintToRender()) {
            return;
        }
    }
    const unsigned int uShadowFlags = xProjector.GetShadowParameters().m_uFlags;
    bool bHasShadows = (uShadowFlags & 0x12) != 0;
    bHasShadows &= Asura_Shadow_System::AreShadowsEnabled();
    float fShadowStrength = xProjector.GetShadowParameters().m_fShadowStrength;
    if (bHasShadows) {
        float fRelScale = Asura_Camera::GetLODMetricForSphere(xProjector.GetPosition(), xProjector.GetMaxRange());
        fRelScale = (fRelScale - g_fShadowFadeEnd) / (g_fShadowFadeStart - g_fShadowFadeEnd);
        fShadowStrength *= Asura_Maths::ClampToRange<float>(fRelScale, 0.0f, 1.0f);
        bHasShadows &= (fShadowStrength >= 0.01f);
    }
    if (!bHasShadows) {
        fShadowStrength = 0.0f;
    }























    new Asura_RenderPhotonData(xProjector, fDistanceFade, fShadowStrength);
}

// match: 0x01145230
void Asura_DeferredShading::Update() {
    if (Asura_Render::GetWireframe()) {
        return;
    }
    Asura_CPUProfile_Renderer::SetName(64, "Update Object Shadows");
    Asura_CPUProfile_Renderer::StartProfile(64);
    Asura_Shadow_System::Update();
    Asura_CPUProfile_Renderer::StopProfile(64);
    Asura_CPUProfile_Renderer::SetName(58, "Deferred Shading Update");
    Asura_CPUProfile_Renderer::StartProfile(58);
    g_fShadowFadeEnd = Asura_Maths::Min<float>(g_fShadowFadeEnd, g_fShadowFadeStart - 0.001f);
    const unsigned int uNumberOfCameras = Asura_Camera::GetNumberOfCameras();
    for (unsigned int uCameraIndex = 0; uCameraIndex < uNumberOfCameras; ++uCameraIndex) {
        if (uNumberOfCameras != 1u) {
            Asura_Camera::SetCameraIndex(uCameraIndex);
            if (!Asura_Camera::IsCameraActive()) {
                continue;
            }
            Asura_Render::ApplyCameraSettings();
        }
        g_xCameraViewFrustum.Set(Asura_Camera::GetTanHalfFovX(), Asura_Camera::GetTanHalfFovY(), *Asura_Camera::GetPosition(), *Asura_Camera::GetOrientation());
        delete g_pxRenderPhotonList;
        g_pxRenderPhotonList = NULL;
        delete g_pxRenderProjectorList;
        g_pxRenderProjectorList = NULL;

        const Asura_DynamicBVH<Asura_Photon> *pxBVH = Asura_Photon_System::GetPhotonBVH();
        if (pxBVH != NULL) {
            void (__cdecl *pfnFunctor)(Asura_Photon &) = Asura_DeferredShading::AddPhoton;
            pxBVH->TestCameraFrustum(pfnFunctor);
        }
    }

    if (g_pxPhotonTask != NULL) {
        g_pxPhotonTask->SetHeadOfQueue(g_pxRenderPhotonList);
        g_pxPhotonTask->SubmitTask();
    }
    if (g_pxProjectorTask != NULL) {
        g_pxProjectorTask->SetHeadOfQueue(g_pxRenderProjectorList);
        g_pxProjectorTask->SubmitTask();
    }

    Asura_CPUProfile_Renderer::StopProfile(58);
}













































// match: 0x011457F0
void SetLightDebugInfo(const Asura_RenderPhotonData *pxLight)
{
    if (dvs_bShowLightStats) {
        if (!pxLight->GetPhoton().GetIsSunlight()) {
            unsigned int uObjCasters = pxLight->GetNumberOfShadowCasters();
            unsigned int uEnvCasters = pxLight->GetNumberOfEnvShadowCasters();
            ++g_uNumVisibleLights;
            g_uNumLightsWithObjectShadows += (uObjCasters != 0);
            g_uNumLightsWithEnvironmentShadows += (uEnvCasters != 0);
            g_uNumObjectShadowCasters += uObjCasters;
            g_uNumEnvironmentShadowCasters += uEnvCasters;

            if (g_pxWorstLight == NULL ||
                (uObjCasters + uEnvCasters) > (g_pxWorstLight->GetNumberOfShadowCasters() + g_pxWorstLight->GetNumberOfEnvShadowCasters())) {
                g_pxWorstLight = pxLight;
            }
        }
    }
}





// match: 0x01145970
void DebugShowLightShadowCount(const Asura_RenderPhotonData *pxLight)
{
    unsigned int uNumShadowCasters = pxLight->GetNumberOfShadowCasters();
    unsigned int uNumEnvShadowCasters = pxLight->GetNumberOfEnvShadowCasters();
    if (uNumShadowCasters == 0 && uNumEnvShadowCasters == 0) {
        return;
    }
    unsigned int uFlags = pxLight->GetPhoton().GetFlags();
    if (uNumShadowCasters > 0 || uNumEnvShadowCasters > 0) {
        g_pxWorstLight->GetPhoton().RenderLightVolume(0xFFFF3020, false);
    }
    if (uNumShadowCasters > 0 || uNumEnvShadowCasters > 0) {
        const char *szType;
        if (uFlags & 0x02000000) {
            if (uFlags & 0x01000000) {
                szType = "spotlight";
            } else {
                szType = "projector";
            }
        } else if (uFlags & 0x04000000) {
            szType = "sun";
        } else {
            szType = "omni";
        }

        Asura_Vector_3 xPosition(pxLight->GetPhoton().GetPosition());
        if (Asura_Camera::ProjectWorldCoordsToScreenSpace(xPosition, true) && xPosition.z > 0.0f) {
            Asura_Font_System::Print(xPosition.x, xPosition.y, 2.0f * Asura_Maths::Power(1.05f, -xPosition.z) + 0.1f, 0xFFFF3020, 0x1044,
                "-Most Complex Shadows-\nLight Type: %s\n%d object shadows\n%d env strip shadows", szType, uNumShadowCasters, uNumEnvShadowCasters);
        }
    }
}




























// match: 0x01145C30
void Asura_DeferredShading::Render()
{
    if (Asura_Render::GetWireframe()) {
        return;
    }
    Asura_DeferredShading::Platform_BeginRender();
    {
        Asura_CPUProfile_Renderer::SetName(66, "Deferred Shading Render");
        Asura_CPUProfile_Renderer::StartProfile(66);

        g_uNumVisibleLights = 0;
        g_uNumLightsWithObjectShadows = 0;
        g_uNumLightsWithEnvironmentShadows = 0;
        g_uNumObjectShadowCasters = 0;
        g_uNumEnvironmentShadowCasters = 0;

        g_pxWorstLight = NULL;

        const unsigned int uNumberOfCameras = Asura_Camera::GetNumberOfCameras();
        for (unsigned int uCameraIndex = 0; uCameraIndex < uNumberOfCameras; ++uCameraIndex) {
            if (uNumberOfCameras != 1u) {
                Asura_Camera::SetCameraIndex(uCameraIndex);
                if (!Asura_Camera::IsCameraActive()) {
                    continue;
                }
                Asura_Render::ApplyCameraSettings();
            }

            Asura_CPUProfile_Renderer::SetName(58, "Deferred Shading Update");
            Asura_CPUProfile_Renderer::StartProfile(58);
            if (g_pxRenderPhotonList != NULL && g_pxPhotonTask != NULL) {
                g_pxPhotonTask->YieldUntilTaskFinished();
            }
            if (g_pxRenderProjectorList != NULL && g_pxProjectorTask != NULL) {
                g_pxProjectorTask->YieldUntilTaskFinished();
            }
            Asura_CPUProfile_Renderer::StopProfile(58);

            if (g_pxRenderPhotonList != NULL) {
                Asura_DeferredShading::Platform_BeginRenderPhotons();
                const Asura_RenderPhotonData *pxLight = g_pxRenderPhotonList;
                do {
                    Asura_DeferredShading::Platform_RenderPhoton(*pxLight);
                    SetLightDebugInfo(pxLight);
                    pxLight = pxLight->GetNext();
                } while (pxLight != NULL);
                Asura_DeferredShading::Platform_EndRenderPhotons();
            }

            if (g_pxRenderProjectorList != NULL) {
                Asura_DeferredShading::Platform_BeginRenderProjectors();
                const Asura_RenderPhotonData *pxLight = g_pxRenderProjectorList;
                do {
                    Asura_DeferredShading::Platform_RenderProjector(*pxLight);
                    SetLightDebugInfo(pxLight);
                    pxLight = pxLight->GetNext();
                } while (pxLight != NULL);
                Asura_DeferredShading::Platform_EndRenderProjectors();
            }
        }

        if (dvs_bShowLightStats && g_pxWorstLight != NULL) {
            DebugShowLightShadowCount(g_pxWorstLight);
        }

        delete g_pxRenderPhotonList;
        g_pxRenderPhotonList = NULL;
        delete g_pxRenderProjectorList;
        g_pxRenderProjectorList = NULL;
        Asura_CPUProfile_Renderer::StopProfile(66);

        Asura_AmbientOcclusion::Render();
        Asura_Fog::Render();
    }
    Asura_DeferredShading::Platform_EndRender();
}























































// match: 0x01145FF0
void Asura_DeferredShading::RenderDebugOutput()
{
    Asura_DeferredShading::Platform_RenderDebugOutput();

    if (dvs_bShowLightStats) {
        Asura_DebugText::AddDefaultTextBlock(0xFFFFA050, 0, "Visible Lights : %d", g_uNumVisibleLights);
        Asura_DebugText::AddDefaultTextBlock(0xFFFF8050, 0, "Lights Casting Object Shadows : %d", g_uNumLightsWithObjectShadows);
        Asura_DebugText::AddDefaultTextBlock(0xFFFFA050, 0, "Object Shadows Drawn: %d", g_uNumObjectShadowCasters);
        Asura_DebugText::AddDefaultTextBlock(0xFFFF8050, 0, "Lights Casting Environment Shadows : %d", g_uNumLightsWithEnvironmentShadows);
        Asura_DebugText::AddDefaultTextBlock(0xFFFFA050, 0, "Environment Shadow Strips Drawn: %d", g_uNumEnvironmentShadowCasters);
    }
}











// match: 0x011460F0
Asura_Vector_3 Asura_DeferredShading::GetPointOnSphere(float fElev, float fRad)
{
    Asura_Vector_3 xPos;
    float fElevationAngle = fElev * Pi;
    xPos.y = Asura_Maths::Cosine(fElevationAngle);
    xPos.x = Asura_Maths::Sine(fElevationAngle);
    xPos.z = 0.0f;

    if (xPos.y <= -0.99f) {
        xPos.x = 0.0f;
        xPos.y = -1.0f;
    } else if (xPos.y >= 0.99f) {
        xPos.x = 0.0f;
        xPos.y = 1.0f;
    } else {
        Asura_Matrix_3x3 xMtx;
        float fAngle = fRad * 2.0f * Pi;
        Asura_Euler_3 xAngles(0.0f, fAngle, 0.0f);
        xAngles.ToMatrix(xMtx);
        xPos = xPos * xMtx;
    }

    return xPos;
}




















// match: 0x01146420
void Asura_DeferredShading::CalculateSphereData(const int iSphereRadialSegments, const int iSphereVerticalSegments, int &iNumVerts)
{
    iNumVerts = (iSphereRadialSegments * 4 + 2) * iSphereVerticalSegments;
}


// match: 0x01146470
void Asura_DeferredShading::CreateSphere(Asura_Vector_3 *pxVerts, const int iNumVerts, const int iSphereRadialSegments, const int iSphereVerticalSegments, const float fSphereRadiusScale)
{
    int iExpectedNumVerts;
    Asura_DeferredShading::CalculateSphereData(iSphereRadialSegments, iSphereVerticalSegments, iExpectedNumVerts);


    ASURA_ASSERT(pxVerts && iNumVerts >= iExpectedNumVerts, "Vertex buffer null or too small - this shouldn't happen");
    int iVertCount = 0;
    for (int j = 0; j < iSphereVerticalSegments; ++j) {
        float fTop = (float)j / (float)iSphereVerticalSegments;
        float fBottom = (float)(j + 1) / (float)iSphereVerticalSegments;
        for (int i = 0; i < iSphereRadialSegments; ++i) {
            int i2 = i + 1;
            if (i2 == iSphereRadialSegments)
                i2 = 0;
            float fLeft = (float)i / (float)iSphereRadialSegments;
            float fRight = (float)i2 / (float)iSphereRadialSegments;
            if (i == 0) {
                pxVerts[iVertCount++] = Asura_DeferredShading::GetPointOnSphere(fTop, fLeft) * fSphereRadiusScale;
            }
            pxVerts[iVertCount++] = Asura_DeferredShading::GetPointOnSphere(fTop, fLeft) * fSphereRadiusScale;
            pxVerts[iVertCount++] = Asura_DeferredShading::GetPointOnSphere(fBottom, fLeft) * fSphereRadiusScale;
            pxVerts[iVertCount++] = Asura_DeferredShading::GetPointOnSphere(fTop, fRight) * fSphereRadiusScale;
            pxVerts[iVertCount++] = Asura_DeferredShading::GetPointOnSphere(fBottom, fRight) * fSphereRadiusScale;
            if (i == iSphereRadialSegments - 1) {
                pxVerts[iVertCount++] = Asura_DeferredShading::GetPointOnSphere(fBottom, fRight) * fSphereRadiusScale;
            }
        }
    }














    ASURA_ASSERT(iExpectedNumVerts == iVertCount, "Problem creating sphere VB - vertex count mismatch");
}




























// match: 0x01146950
void Asura_DeferredShading::CalculateIndexedSphereData(const int iSphereRadialSegments, const int iSphereVerticalSegments, int &iNumVerts, int &iNumIndices)
{
    iNumVerts = (iSphereVerticalSegments - 1) * iSphereRadialSegments + 2;
    iNumIndices = (iSphereVerticalSegments * 2 + 2) * iSphereRadialSegments;
}


// match: 0x011469B0
void Asura_DeferredShading::CreateIndexedSphere(Asura_Vector_2 *pxVerts, int iNumVerts, unsigned short *pusIndices, int iNumIndices, int iSphereRadialSegments, int iSphereVerticalSegments)
{
    int iExpectedNumVerts, iExpectedNumIndices;
    Asura_DeferredShading::CalculateIndexedSphereData(iSphereRadialSegments, iSphereVerticalSegments, iExpectedNumVerts, iExpectedNumIndices);



    ASURA_ASSERT(pxVerts && (iNumVerts >= iExpectedNumVerts) && (iNumIndices >= iExpectedNumIndices), "Vertex buffer null or too small - this shouldn't happen");
    int iVertCount = 0;
    int iIndexCount = 0;
    pxVerts[iVertCount].x = 0.0f;
    pxVerts[iVertCount++].y = Pi;
    pxVerts[iVertCount].x = 0.0f;
    pxVerts[iVertCount++].y = 0.0f;
    for (int j = 1; j < iSphereVerticalSegments; ++j) {
        const float fVerticalAngle = (float)j * Pi / (float)iSphereVerticalSegments;
        for (int i = 0; i < iSphereRadialSegments; ++i) {
            const float fRadialAngle = (float)i * 2.0f * Pi / (float)iSphereRadialSegments;
            pxVerts[iVertCount].x = fRadialAngle;
            pxVerts[iVertCount++].y = fVerticalAngle;
        }
    }
    for (int i = 0; i < iSphereRadialSegments; ++i) {
        const int iNext = (i >= iSphereRadialSegments - 1) ? 0 : (i + 1);
        pusIndices[iIndexCount++] = 1;
        pusIndices[iIndexCount++] = 1;
        for (int j = 0; j < iSphereVerticalSegments - 1; ++j) {
            pusIndices[iIndexCount++] = static_cast<unsigned short>(j * iSphereRadialSegments + i + 2);
            pusIndices[iIndexCount++] = static_cast<unsigned short>(j * iSphereRadialSegments + iNext + 2);
        }
        pusIndices[iIndexCount++] = 0;
        pusIndices[iIndexCount++] = 0;
    }






















    ASURA_ASSERT(iExpectedNumVerts == iVertCount, "Problem creating sphere VB - vertex count mismatch");
    ASURA_ASSERT(iExpectedNumIndices == iIndexCount, "Problem creating sphere IB - index count mismatch");
}





























// match: 0x01146E50
void Asura_DeferredShading::CalculateIndexedSphereSegmentData(const int iSphereRadialSegments, const int iSphereVerticalSegments, int &iNumVerts, int &iNumIndices)
{
    iNumVerts = iSphereRadialSegments * iSphereVerticalSegments + 2;
    iNumIndices = (iSphereVerticalSegments * 2 + 4) * iSphereRadialSegments;
}



// match: 0x01146EB0
void Asura_DeferredShading::CreateIndexedSphereSegment(Asura_Vector_3 *pxVerts, int iNumVerts, unsigned short *pusIndices, int iNumIndices, int iSphereRadialSegments, int iSphereVerticalSegments)
{
    int iExpectedNumVerts, iExpectedNumIndices;
    Asura_DeferredShading::CalculateIndexedSphereSegmentData(iSphereRadialSegments, iSphereVerticalSegments, iExpectedNumVerts, iExpectedNumIndices);



    ASURA_ASSERT(pxVerts && (iNumVerts >= iExpectedNumVerts) && (iNumIndices >= iExpectedNumIndices), "Vertex buffer null or too small - this shouldn't happen");
    int iVertCount = 0;
    int iIndexCount = 0;
    pxVerts[iVertCount].x = 0.0f;
    pxVerts[iVertCount].y = 1.0f;
    pxVerts[iVertCount++].z = 0.0f;
    pxVerts[iVertCount].x = 0.0f;
    pxVerts[iVertCount].y = 0.0f;
    pxVerts[iVertCount++].z = 1.0f;
    for (int j = 0; j < iSphereVerticalSegments; ++j) {
        const float fScale = (float)(j + 1) / (float)iSphereVerticalSegments;
        for (int i = 0; i < iSphereRadialSegments; ++i) {
            const float fRadialAngle = (float)i * Pi * 2.0f / (float)iSphereRadialSegments;
            pxVerts[iVertCount].x = fRadialAngle;
            pxVerts[iVertCount].y = fScale;
            pxVerts[iVertCount++].z = 1.0f;
        }
    }
    for (int i = 0; i < iSphereRadialSegments; ++i) {
        const int iNext = (i >= iSphereRadialSegments - 1) ? 0 : (i + 1);
        pusIndices[iIndexCount++] = 1;
        pusIndices[iIndexCount++] = 1;
        for (int j = 0; j < iSphereVerticalSegments; ++j) {
            pusIndices[iIndexCount++] = static_cast<unsigned short>(j * iSphereRadialSegments + i + 2);
            pusIndices[iIndexCount++] = static_cast<unsigned short>(j * iSphereRadialSegments + iNext + 2);
        }
        pusIndices[iIndexCount++] = 0;
        pusIndices[iIndexCount++] = 0;
    }






















    ASURA_ASSERT(iExpectedNumVerts == iVertCount, "Problem creating sphere-segment VB - vertex count mismatch");
    ASURA_ASSERT(iExpectedNumIndices == iIndexCount, "Problem creating sphere-segment IB - index count mismatch");
}

// match: 0x011473C0
const unsigned short *Asura_DeferredShading::GetCubeIndices()
{
    return g_ausCubeIndices;
}
// match: 0x01147400
const Asura_Vector_3 *Asura_DeferredShading::GetCubeVertices()
{
    return g_axCubeVertices;
}



// match: 0x01147440
const Asura_Vector_3 &Asura_RenderPhotonData::GetLightPosition() const
{
    return m_xPhoton.GetPosition();
}
// match: 0x011474A0
const Asura_Matrix_3x3 &Asura_RenderPhotonData::GetOrientation() const
{
    return m_xPhoton.GetOrientation();
}
// match: 0x01147500
Asura_Vector_3 Asura_RenderPhotonData::GetLightDirection() const
{
    const Asura_Matrix_3x3 &xMatrix = m_xPhoton.GetOrientation();
    return Asura_Vector_3(-xMatrix.e13, -xMatrix.e23, -xMatrix.e33);
}
// match: 0x011475C0
bool Asura_RenderPhotonData::HasCubeMapShadowMap() const
{
    return !m_xPhoton.GetIsProjector();
}
// match: 0x01147620
bool Asura_RenderPhotonData::HasObjectShadows() const
{
    return m_uNumberOfShadowCasters != 0;
}
// match: 0x01147670
bool Asura_RenderPhotonData::HasReachedMaxNumberOfShadowCasters() const
{
    return m_uNumberOfShadowCasters >= MAX_SHADOW_CASTERS;
}
// match: 0x011476C0
void Asura_RenderPhotonData::AddShadowCaster(Asura_Animation *pxAnim)
{
    if (m_uNumberOfShadowCasters == MAX_SHADOW_CASTERS) {
        return;
    }
    unsigned int uFlags = 0;
    if (HasCubeMapShadowMap()) {
        Asura_Bounding_Box xAABB;
        pxAnim->GetCachedCoarseBoundingBox(xAABB);
        uFlags = CalculateCubemapFrustaFlags(xAABB);
    }
    m_axShadowCasters[m_uNumberOfShadowCasters++].Set(pxAnim, uFlags);
}

// match: 0x01147820
void Asura_RenderPhotonData::RemoveShadowCaster(Asura_Animation *pxAnim)
{
    for (unsigned int u = 0; u < m_uNumberOfShadowCasters; ++u) {
        if (m_axShadowCasters[u].GetAnimation() == pxAnim) {
            m_axShadowCasters[u] = m_axShadowCasters[--m_uNumberOfShadowCasters];
            return;
        }
    }




    ASURA_ASSERT(false, "Code bug: animation not found");
}

// match: 0x01147990
void Asura_RenderPhotonData::FirstShadowCaster() const
{
    m_uIteratorIndex = 0;
}
// match: 0x011479E0
const Asura_ObjShadowCaster *Asura_RenderPhotonData::GetCurrentShadowCaster() const
{
    if (m_uIteratorIndex >= m_uNumberOfShadowCasters) {
        return NULL;
    }
    return &m_axShadowCasters[m_uIteratorIndex];
}
// match: 0x01147A40
void Asura_RenderPhotonData::NextShadowCaster() const
{
    ++m_uIteratorIndex;
}
// match: 0x01147A90
bool Asura_RenderPhotonData::HasEnvironmentShadows() const
{
    return m_uNumberOfEnvShadowCasters != 0;
}
// match: 0x01147AE0
bool Asura_RenderPhotonData::HasInstanceShadows() const
{
    return m_uNumberOfInstanceShadowCasters != 0;
}
// match: 0x01147B30
unsigned int Asura_RenderPhotonData::GetNumberOfShadowCasters() const
{
    return m_uNumberOfShadowCasters;
}

// match: 0x01147B70
void Asura_RenderPhotonData::FirstEnvShadowCaster() const
{
    m_uEnvIteratorIndex = 0;
}
// match: 0x01147BC0
const Asura_EnvShadowCaster *Asura_RenderPhotonData::GetCurrentEnvShadowCaster() const
{
    if (m_uEnvIteratorIndex >= m_uNumberOfEnvShadowCasters) {
        return NULL;
    }
    return &m_axEnvShadowCasters[m_uEnvIteratorIndex];
}
// match: 0x01147C30
void Asura_RenderPhotonData::NextEnvShadowCaster() const
{
    ++m_uEnvIteratorIndex;
}
// match: 0x01147C80
unsigned int Asura_RenderPhotonData::GetNumberOfEnvShadowCasters() const
{
    return m_uNumberOfEnvShadowCasters;
}
// match: 0x01147CC0
void Asura_RenderPhotonData::AddEnvironmentShadowCaster(unsigned int uPrimitiveIndex, const Asura_Bounding_Box &xAABB)
{
    if (m_uNumberOfEnvShadowCasters == MAX_ENV_SHADOW_CASTERS) {
        return;
    }
    unsigned int uFlags = HasCubeMapShadowMap() ? CalculateCubemapFrustaFlags(xAABB) : 0;
    m_axEnvShadowCasters[m_uNumberOfEnvShadowCasters++].Set(uPrimitiveIndex, uFlags);
}
// match: 0x01147E20
void Asura_RenderPhotonData::FirstInstanceShadowCaster() const
{
    m_uInstanceIteratorIndex = 0;
}
// match: 0x01147E70
const Asura_EnvShadowCaster *Asura_RenderPhotonData::GetCurrentInstanceShadowCaster() const
{
    if (m_uInstanceIteratorIndex >= m_uNumberOfInstanceShadowCasters) {
        return NULL;
    }
    return &m_axInstanceShadowCasters[m_uInstanceIteratorIndex];
}
// match: 0x01147EE0
void Asura_RenderPhotonData::NextInstanceShadowCaster() const
{
    ++m_uInstanceIteratorIndex;
}
// match: 0x01147F30
unsigned int Asura_RenderPhotonData::GetNumberOfInstanceShadowCasters() const
{
    return m_uNumberOfInstanceShadowCasters;
}
// match: 0x01147F70
void Asura_RenderPhotonData::AddInstanceShadowCaster(unsigned int uInstanceIndex, const Asura_Bounding_Box &xAABB)
{
    if (m_uNumberOfInstanceShadowCasters == MAX_INSTANCE_SHADOW_CASTERS) {
        return;
    }
    unsigned int uFlags = HasCubeMapShadowMap() ? CalculateCubemapFrustaFlags(xAABB) : 0;
    m_axInstanceShadowCasters[m_uNumberOfInstanceShadowCasters++].Set(uInstanceIndex, uFlags);
}
// match: 0x01148060
int Asura_RenderPhotonData::CalculateCubemapFrustaFlags(const Asura_Bounding_Box &xAABB) const
{
    Asura_Vector_3 xOriginTimesTwo = GetLightPosition() * 2.0f;
    const float fCX = (xAABB.MinX + xAABB.MaxX) - xOriginTimesTwo.GetX();
    const float fCY = (xAABB.MinY + xAABB.MaxY) - xOriginTimesTwo.GetY();
    const float fCZ = (xAABB.MinZ + xAABB.MaxZ) - xOriginTimesTwo.GetZ();
    const float fDX = xAABB.MinX - xAABB.MaxX;
    const float fDY = xAABB.MinY - xAABB.MaxY;
    const float fDZ = xAABB.MinZ - xAABB.MaxZ;
    const float fAbsCX = Asura_Maths::Abs(fCX) + fDX;
    const float fAbsCY = Asura_Maths::Abs(fCY) + fDY;
    const float fAbsCZ = Asura_Maths::Abs(fCZ) + fDZ;
    int iFrustumFlags = 0;
    const float fComparisionX = Asura_Maths::Max<float>(0.0f, Asura_Maths::Max<float>(fAbsCY, fAbsCZ)) + fDX;
    const float fComparisionY = Asura_Maths::Max<float>(0.0f, Asura_Maths::Max<float>(fAbsCX, fAbsCZ)) + fDY;
    const float fComparisionZ = Asura_Maths::Max<float>(0.0f, Asura_Maths::Max<float>(fAbsCX, fAbsCY)) + fDZ;
    if (fCX >= fComparisionX) {
        iFrustumFlags |= 1;
    }
    if (-fCX >= fComparisionX) {
        iFrustumFlags |= 2;
    }
    if (fCY >= fComparisionY) {
        iFrustumFlags |= 8;
    }
    if (-fCY >= fComparisionY) {
        iFrustumFlags |= 4;
    }
    if (fCZ >= fComparisionZ) {
        iFrustumFlags |= 16;
    }
    if (-fCZ >= fComparisionZ) {
        iFrustumFlags |= 32;
    }
    return iFrustumFlags;
}

































// match: 0x011484F0
// stop: CRC: guard $S1 vs $S4 (3 earlier unreferenced function-local static guards in PCH/headers); bytes identical
void Asura_RenderPhotonData::GetViewMatrixForFace(unsigned int uFace, Asura_AMatrix4x4 &xOut) const
{
    static const Asura_Matrix_3x3 s_axCubeMapOrientations[6] = {
        Asura_Matrix_3x3( 0.0f,  0.0f,  1.0f,  0.0f,  1.0f,  0.0f, -1.0f,  0.0f,  0.0f),
        Asura_Matrix_3x3( 0.0f,  0.0f, -1.0f,  0.0f,  1.0f,  0.0f,  1.0f,  0.0f,  0.0f),
        Asura_Matrix_3x3( 1.0f,  0.0f,  0.0f,  0.0f,  0.0f, -1.0f,  0.0f,  1.0f,  0.0f),
        Asura_Matrix_3x3( 1.0f,  0.0f,  0.0f,  0.0f,  0.0f,  1.0f,  0.0f, -1.0f,  0.0f),
        Asura_Matrix_3x3( 1.0f,  0.0f,  0.0f,  0.0f,  1.0f,  0.0f,  0.0f,  0.0f,  1.0f),
        Asura_Matrix_3x3(-1.0f,  0.0f,  0.0f,  0.0f,  1.0f,  0.0f,  0.0f,  0.0f, -1.0f)
    };
    xOut = Asura_AMatrix4x4(s_axCubeMapOrientations[uFace], GetLightPosition());
    xOut.InvertOrthogonal();
}








// match: 0x01148870
void Asura_RenderPhotonData::GetProjMatrixForFace(Asura_AMatrix4x4 &xOut) const
{
    xOut.SetPerspectiveForLH(Asura_Maths::Deg90, 1.0f, m_xFrustum.GetNearPlane(), m_xFrustum.GetFarPlane());
}
// match: 0x01148960
void Asura_RenderPhotonData::GetViewMatrix(Asura_AMatrix4x4 &xOut) const
{
    if (HasCubeMapShadowMap()) {
        Asura_Camera::GetViewMatrix(xOut);
        return;
    }
    xOut = Asura_AMatrix4x4(GetOrientation(), GetLightPosition());
    xOut.InvertOrthogonal();
}




// match: 0x01148A10
void Asura_RenderPhotonData::GetProjMatrix(Asura_AMatrix4x4 &xOut) const
{
    if (HasCubeMapShadowMap()) {
        Asura_Camera::GetProjectionMatrix(xOut);

    } else {
        if (GetProjector().GetIsDirectional()) {
            float fScale = GetProjector().GetScale() * 2.0f;
            xOut.SetOrthographicForLH(GetProjector().GetUVAspect() * fScale, fScale, GetFrustum().GetNearPlane(), GetFrustum().GetFarPlane());
        } else {

        GetFrustum().GetProjectionMatrix(xOut);
        }
    }
}







// match: 0x01148ED0
void Asura_RenderPhotonData::GetViewProjMatrix(Asura_AMatrix4x4 &xOut) const
{
    Asura_AMatrix4x4 xView;
    Asura_AMatrix4x4 xProj;
    GetViewMatrix(xView);
    GetProjMatrix(xProj);
    xProj.Apply(xView, xOut);
}








// match: 0x01148FC0
Asura_RenderPhotonData::Asura_RenderPhotonData(const Asura_Photon &xPhoton, float fDistanceFade, float fShadowStrength)
    : m_xPhoton(xPhoton), m_pxNext(NULL), m_fShadowStrength(fShadowStrength), m_fDistanceFade(fDistanceFade)
{
    m_uNumberOfShadowCasters = 0;
    m_uIteratorIndex = 0;
    m_uNumberOfEnvShadowCasters = 0;
    m_uEnvIteratorIndex = 0;
    m_uNumberOfInstanceShadowCasters = 0;
    m_uInstanceIteratorIndex = 0;
    if (xPhoton.GetIsProjector()) {
        float fTan = Asura_Maths::Tangent(xPhoton.GetFoV() * 0.5f);
        float fNearClip = Asura_Maths::Max<float>(xPhoton.GetMinRange(), 0.1f);
        float fFarClip = xPhoton.GetMaxRange();
        m_xFrustum.SetForFOV(fNearClip, fFarClip, xPhoton.GetUVAspect() * fTan, fTan);
        m_pxNext = g_pxRenderProjectorList;
        g_pxRenderProjectorList = this;
    } else {
        m_xFrustum.SetForDistance(xPhoton.GetMaxRange() * dvs_fLightCentricPhotonShadowMinRange, xPhoton.GetMaxRange(), 1.0f, 1.0f, 1.0f);
        m_pxNext = g_pxRenderPhotonList;
        g_pxRenderPhotonList = this;
    }
}







// match: 0x01149280
Asura_RenderPhotonData::~Asura_RenderPhotonData()
{
    delete m_pxNext;
}
