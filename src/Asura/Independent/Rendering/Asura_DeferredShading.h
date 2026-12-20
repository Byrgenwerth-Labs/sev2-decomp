#pragma once

class Asura_Photon;
class Asura_RenderPhotonData;
class Asura_Vector_2;
class Asura_Vector_3;

class Asura_DeferredShading {
public:
    static void Initialise();
    static void Shutdown();
    static void Reset();
    static void Update();
    static void Render();
    static void RenderDebugOutput();
    static void AddConsoleCommands();
    static bool IsShowingDeferredBuffers();
    static bool IsRenderingPhotonOutlines();
    static bool IsShowingProjectorFrustums();
    static bool IsShowingLightingComplexity();
    static bool IsUsingZBufferOptimization();
    // match: 0x00D65DE0
    // Asura_DeferredShading::GetUseStencilBuffer
    static bool GetUseStencilBuffer() { return s_bUseStencilBuffer; }
    // match: 0x00D65E20
    // Asura_DeferredShading::SetUseStencilBuffer
    static void SetUseStencilBuffer(bool bUse) { s_bUseStencilBuffer = bUse; }
    static bool GetShowStencils();
    static void SetShowDeferredBuffers(bool);
    static void SetRenderPhotonOutlines(bool);
    static void CalculateSphereData(const int, const int, int &);
    static void CreateSphere(Asura_Vector_3 *, const int, const int, const int, const float);
    static void CalculateIndexedSphereData(const int, const int, int &, int &);
    static void CreateIndexedSphere(Asura_Vector_2 *, const int, unsigned short *, const int, const int, const int);
    static void CalculateIndexedSphereSegmentData(const int, const int, int &, int &);
    static void CreateIndexedSphereSegment(Asura_Vector_3 *, const int, unsigned short *, const int, const int, const int);
    static const unsigned short *GetCubeIndices();
    static unsigned int GetNumCubeIndices();
    static const Asura_Vector_3 *GetCubeVertices();
    static unsigned int GetNumCubeVertices();

private:
    static void Platform_Initialise();
    static void Platform_Shutdown();
    static void Platform_Reset();
    static void Platform_RenderDebugOutput();
    static void Platform_BeginRender();
    static void Platform_EndRender();
    static void AddPhoton(Asura_Photon &);
    static void AddProjector(Asura_Photon &);
    static void Platform_BeginRenderPhotons();
    static void Platform_EndRenderPhotons();
    static void Platform_RenderPhoton(const Asura_RenderPhotonData &);
    static void Platform_BeginRenderProjectors();
    static void Platform_EndRenderProjectors();
    static void Platform_RenderProjector(const Asura_RenderPhotonData &);
    static Asura_Vector_3 GetPointOnSphere(float, float);

    static bool s_bShowingPhotonOutlines;
    static bool s_bShowProjectorFrustums;
    static bool s_bShowLightingComplexity;
    static bool s_bUseZBufferOptimization;
    static bool s_bUseStencilBuffer;
    static bool s_bShowStencils;
};
