#pragma once

#include "Rendering/Asura_Colour.h"
#include "Core/Asura_Maths.h"

class Asura_Chunk_Stream;
template <typename T> class Asura_Graph;

class Asura_Fog_Parameters {
public:
    unsigned int GetFogColourAsUint();
    const Asura_RGBA &GetFogColour();
    float GetFogNearPlane();
    // match: 0x011508D0
    float GetFogValueAtFarPlane() { return m_fFogValueAtFarPlane; }
    float GetOneOverFogPlaneSeparation();
    const Asura_Vector_2 &GetGraphFogPoint();




























































    // match: 0x011E5AC0
    float GetFogFarPlane() { return m_fFogFarPlane; }

    // match: 0x011E5B50
    float GetSkyboxFogBlendFactor() { return m_fSkyboxFogBlendFactor; }
    // match: 0x011E5BE0
    bool IsGraphFogEnabled() { return m_bGraphFogEnabled; }
    float GetFogDensityAtDistance(float fDistance);
    void SetFogColour(float fRed, float fGreen, float fBlue);
    void SetFogColour(const Asura_RGBA &xColour);
    void SetFogNearPlane(float fNearPlane);
    void SetFogFarPlane(float fFarPlane);
    void SetFogValueAtFarPlane(float fFogValueAtFarPlane);
    void SetSkyboxFogBlendFactor(float fBlendFactor);
    void CalculateLerpConstant();
    void EnableGraphFog(bool bEnable);
    void SetGraphFogPoint(const Asura_Vector_2 &xGraphPoint);
    void DestroyGraphFogGraph();
    void BlendParameters(Asura_Fog_Parameters &xFogParametersToBlend, float fStrength);
    bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    Asura_Fog_Parameters();
    ~Asura_Fog_Parameters();
    Asura_Fog_Parameters &operator=(const Asura_Fog_Parameters &xFog);

private:
    Asura_RGBA m_xFogColour;
    unsigned int m_uFogColourRGB;
    float m_fFogNearPlane;
    float m_fFogFarPlane;
    float m_fFogValueAtFarPlane;
    float m_fOneOverFogPlaneSeparation;
    float m_fSkyboxFogBlendFactor;
    bool m_bGraphFogEnabled;
    Asura_Vector_2 m_xGraphFogExtraPoint;
    Asura_Graph<float> *m_pxGraphFogGraph;
    static const unsigned int s_uChunkVersion;
};

class Asura_Fog {
public:
    static void Initialise();
    static void Reset();
    static void Shutdown();
    static void SetFog(const Asura_Fog_Parameters &xFogParameters);
    static void SetInitialFog(const Asura_Fog_Parameters &xFogParameters);
    static unsigned int GetFogColourAsUint();
    static const Asura_RGBA &GetFogColour();
    static float GetFogNearPlane();
    static float GetOneOverFogPlaneSeparation();
    // match: 0x01150880
    static float GetFogValueAtFarPlane() { return s_xFogParameters.GetFogValueAtFarPlane(); }












    // match: 0x0121E980
    static Asura_Fog_Parameters &GetFog() { return s_xFogParameters; }

    // match: 0x0121FD20
    static Asura_Fog_Parameters &GetInitialFog() { return s_xInitialFogParameters; }




    // match: 0x011E5A30
    static bool IsFogEnabled() { return s_bFogIsEnabled; }



    // match: 0x011507F0
    static bool IsFogRenderable()
    {



        return s_bFogIsEnabled && GetFogValueAtFarPlane() > 0.0f;

    }

    static const Asura_RGBA &GetInitialFogColour();
    static float GetInitialFogNearPlane();
    static float GetInitialFogFarPlane();
    static float GetInitialFogValueAtFarPlane();
    static float GetInitialSkyboxFogBlendFactor();
    static const Asura_Vector_2 &GetInitialGraphFogPoint();
    static void SetInitialFogColour(float fRed, float fGreen, float fBlue);
    static void SetInitialFogColour(const Asura_RGBA &xColour);
    static void SetInitialFogNearPlane(float fNearPlane);
    static void SetInitialFogFarPlane(float fFarPlane);
    static void SetInitialFogValueAtFarPlane(float fFogValueAtFarPlane);
    static void SetInitialSkyboxFogBlendFactor(float fBlendFactor);
    static void SetInitialGraphFogPoint(const Asura_Vector_2 &xGraphPoint);














    // match: 0x011E5A70
    static float GetFogFarPlane() { return s_xFogParameters.GetFogFarPlane(); }

    // match: 0x011E5B00
    static float GetSkyboxFogBlendFactor() { return s_xFogParameters.GetSkyboxFogBlendFactor(); }
    static bool IsGraphFogEnabled() { return s_xFogParameters.IsGraphFogEnabled(); } // match: 0x011E5B90
    static const Asura_Vector_2 &GetGraphFogPoint();
    static float GetFogDensityAtDistance(float fDistance);
    static void SetFogColour(float fRed, float fGreen, float fBlue);






    // match: 0x01150210
    static void SetFogColour(const Asura_RGBA &xColour) { SetFogColour(xColour.m_fR, xColour.m_fG, xColour.m_fB); }
    static void SetFogNearPlane(float fNearPlane);
    static void SetFogFarPlane(float fFarPlane);
    static void SetFogValueAtFarPlane(float fFogValueAtFarPlane);
    static void SetSkyboxFogBlendFactor(float fBlendFactor);
    static void EnableFog(bool b);
    static void EnableGraphFog(bool bEnable);
    static void SetGraphFogPoint(const Asura_Vector_2 &xGraphPoint);
    static void BlendParameters(Asura_Fog_Parameters &xFogParametersToBlend, float fStrength);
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
