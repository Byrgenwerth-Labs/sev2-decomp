#pragma once

class Asura_Fog_Parameters;
class Asura_RGBA;
class Asura_Vector_2;

class Asura_Fog {
public:
    static void Initialise();
    static void Reset();
    static void Shutdown();
    static void SetFog(const Asura_Fog_Parameters &);
    static Asura_Fog_Parameters &GetFog();
    static void SetInitialFog(const Asura_Fog_Parameters &);
    static Asura_Fog_Parameters &GetInitialFog();
    static bool IsFogEnabled();
    static bool IsFogRenderable();
    static const Asura_RGBA &GetInitialFogColour();
    static float GetInitialFogNearPlane();
    static float GetInitialFogFarPlane();
    static float GetInitialFogValueAtFarPlane();
    static float GetInitialSkyboxFogBlendFactor();
    static const Asura_Vector_2 &GetInitialGraphFogPoint();
    static void SetInitialFogColour(float, float, float);
    static void SetInitialFogColour(const Asura_RGBA &);
    static void SetInitialFogNearPlane(float);
    static void SetInitialFogFarPlane(float);
    static void SetInitialFogValueAtFarPlane(float);
    static void SetInitialSkyboxFogBlendFactor(float);
    static void SetInitialGraphFogPoint(const Asura_Vector_2 &);
    static unsigned int GetFogColourAsUint();
    static const Asura_RGBA &GetFogColour();
    static float GetFogNearPlane();
    static float GetFogFarPlane();
    static float GetFogValueAtFarPlane();
    static float GetOneOverFogPlaneSeparation();
    static float GetSkyboxFogBlendFactor();
    static bool IsGraphFogEnabled();
    static const Asura_Vector_2 &GetGraphFogPoint();
    static float GetFogDensityAtDistance(float);
    static void SetFogColour(float, float, float);
    static void SetFogColour(const Asura_RGBA &);
    static void SetFogNearPlane(float);
    static void SetFogFarPlane(float);
    static void SetFogValueAtFarPlane(float);
    static void SetSkyboxFogBlendFactor(float);
    static void EnableFog(bool);
    static void EnableGraphFog(bool);
    static void SetGraphFogPoint(const Asura_Vector_2 &);
    static void BlendParameters(Asura_Fog_Parameters &, float);
    static void ToggleHideFog();
    static bool IsFogHidden();
    static void SetHideFog(const bool);
    static void Render();

private:
    static void Platform_UpdateForNewParameters();
    static void Platform_Render();

    static Asura_Fog_Parameters s_xInitialFogParameters;
    static Asura_Fog_Parameters s_xFogParameters;
    static bool s_bFogIsEnabled;
    static bool s_bHideFog;
};
