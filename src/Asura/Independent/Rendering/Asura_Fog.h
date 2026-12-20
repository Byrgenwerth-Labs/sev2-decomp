#pragma once

#include "Rendering/Asura_Colour.h"

class Asura_Chunk_Stream;
template <typename T> class Asura_Graph;

class Asura_Fog_Parameters {
public:
    unsigned int GetFogColourAsUint();
    const Asura_RGBA &GetFogColour();
    float GetFogNearPlane();
    float GetFogFarPlane();
    float GetFogValueAtFarPlane();
    float GetOneOverFogPlaneSeparation();
    float GetSkyboxFogBlendFactor();
    const Asura_Vector_2 &GetGraphFogPoint();
    bool IsGraphFogEnabled();
    float GetFogDensityAtDistance(float);
    void SetFogColour(float, float, float);
    void SetFogColour(const Asura_RGBA &);
    void SetFogNearPlane(float);
    void SetFogFarPlane(float);
    void SetFogValueAtFarPlane(float);
    void SetSkyboxFogBlendFactor(float);
    void CalculateLerpConstant();
    void EnableGraphFog(bool);
    void SetGraphFogPoint(const Asura_Vector_2 &);
    void DestroyGraphFogGraph();
    void BlendParameters(Asura_Fog_Parameters &, float);
    bool ReadFromChunkStream(Asura_Chunk_Stream &);
    void WriteToChunkStream(Asura_Chunk_Stream &) const;
    Asura_Fog_Parameters();
    ~Asura_Fog_Parameters();
    Asura_Fog_Parameters &operator=(const Asura_Fog_Parameters &);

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




































// match: 0x0121FD20
inline Asura_Fog_Parameters &Asura_Fog::GetInitialFog() { return s_xInitialFogParameters; }
