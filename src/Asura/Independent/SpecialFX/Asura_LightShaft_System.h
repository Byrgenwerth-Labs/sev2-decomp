#pragma once

#include "SpecialFX/Asura_LightShaft.h"
#include "Core/Asura_DynamicBVH.h"

template <typename T> class Asura_TrackingHandlePool;

class Asura_LightShaftVertex {
public:
    Asura_Vector_3 xPos;
    float fU;
    float fV;
    float fAlpha;
    float fBottom;
};

class Asura_LightShaft_System {
public:
    static void Initialise();
    static void Shutdown();
    static void Reset();
    static void Platform_Initialise();
    static void Platform_Shutdown();
    static void Platform_Reset();
    static void Platform_RenderStart();
    static void Platform_RenderEnd();
    static void Platform_RenderLightShaft(Asura_LightShaft *pxLightShaft);
    static void Update();
    static void Render();
    static Asura_LightShaft *CreateLightShaft();
    static void DestroyLightShaft(const Asura_LightShaft *pxLightShaft);
    static Asura_LightShaft *GetLightShaftPointer(int iHandle);
    static void CreateConeVertices(int, int, Asura_LightShaftVertex *, int);

private:
    static Asura_TrackingHandlePool<Asura_LightShaft> *s_pxLightShaftList;
    static Asura_DynamicBVH<Asura_LightShaft> s_xBVH;
    static bool s_bLightshaftListHasChanged;
};
