#include "Rendering/Asura_Fog.h"
#include "Rendering/Asura_Render.h"
#include "Visibility/Asura_Visibility_System.h"
#include "Debugging/Asura_CPUProfile_Renderer.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_Graph.h"

// data: 0x01996690
const unsigned int Asura_Fog_Parameters::s_uChunkVersion = 1;
// data: 0x01BD1CE4
bool Asura_Fog::s_bFogIsEnabled = false;
// data: 0x01BD1CE5
bool Asura_Fog::s_bHideFog = false;
// data: 0x01BD1CEC
Asura_Fog_Parameters Asura_Fog::s_xFogParameters;
// data: 0x01BD1D24
Asura_Fog_Parameters Asura_Fog::s_xInitialFogParameters;



















// match: 0x0114FE90
void Asura_Fog::Initialise()
{
}

// match: 0x0114FEC0
void Asura_Fog::Reset()
{
    s_xInitialFogParameters.DestroyGraphFogGraph();
    s_xFogParameters.DestroyGraphFogGraph();
}
// match: 0x0114FF20
void Asura_Fog::Shutdown()
{
    Reset();
}

// match: 0x0114FF70
void Asura_Fog::EnableFog(bool b)
{
    s_bFogIsEnabled = b;
    Platform_UpdateForNewParameters();
}



// match: 0x0114FFC0
void Asura_Fog::SetFogColour(float fRed, float fGreen, float fBlue)
{
    s_xFogParameters.SetFogColour(fRed, fGreen, fBlue);
    Platform_UpdateForNewParameters();
}


// match: 0x01150030
void Asura_Fog::SetFogNearPlane(float fNearPlane)
{
    s_xFogParameters.SetFogNearPlane(fNearPlane);
    Platform_UpdateForNewParameters();
}


// match: 0x01150090
void Asura_Fog::SetFogFarPlane(float fFarPlane)
{
    s_xFogParameters.SetFogFarPlane(fFarPlane);
    Platform_UpdateForNewParameters();
}

// match: 0x011500F0
void Asura_Fog::SetFogValueAtFarPlane(float fFogValueAtFarPlane)
{
    s_xFogParameters.SetFogValueAtFarPlane(fFogValueAtFarPlane);
    Platform_UpdateForNewParameters();
}

// match: 0x01150150
void Asura_Fog::SetSkyboxFogBlendFactor(float fBlendFactor)
{
    s_xFogParameters.SetSkyboxFogBlendFactor(fBlendFactor);
    Platform_UpdateForNewParameters();
}



// match: 0x011501B0
void Asura_Fog::SetInitialFogColour(const Asura_RGBA &xColour)
{
    s_xInitialFogParameters.SetFogColour(xColour);
    SetFogColour(xColour);
}

// match: 0x01150280
void Asura_Fog::SetInitialFogColour(float fRed, float fGreen, float fBlue)
{
    s_xInitialFogParameters.SetFogColour(fRed, fGreen, fBlue);
    SetFogColour(fRed, fGreen, fBlue);
}

// match: 0x01150310
void Asura_Fog::SetInitialFogNearPlane(float fNearPlane)
{
    s_xInitialFogParameters.SetFogNearPlane(fNearPlane);
    SetFogNearPlane(fNearPlane);
}

// match: 0x01150380
void Asura_Fog::SetInitialFogFarPlane(float fFarPlane)
{
    s_xInitialFogParameters.SetFogFarPlane(fFarPlane);
    SetFogFarPlane(fFarPlane);
}

// match: 0x011503F0
void Asura_Fog::SetInitialFogValueAtFarPlane(float fFogValueAtFarPlane)
{
    s_xInitialFogParameters.SetFogValueAtFarPlane(fFogValueAtFarPlane);
    SetFogValueAtFarPlane(fFogValueAtFarPlane);
}

// match: 0x01150460
void Asura_Fog::SetInitialSkyboxFogBlendFactor(float fBlendFactor)
{
    s_xInitialFogParameters.SetSkyboxFogBlendFactor(fBlendFactor);
    SetSkyboxFogBlendFactor(fBlendFactor);
}

// match: 0x011504D0
void Asura_Fog::SetInitialGraphFogPoint(const Asura_Vector_2 &xGraphPoint)
{
    s_xInitialFogParameters.SetGraphFogPoint(xGraphPoint);
    SetGraphFogPoint(xGraphPoint);
}


// match: 0x01150530
void Asura_Fog::BlendParameters(Asura_Fog_Parameters &xFogParametersToBlend, float fStrength)
{
    if (fStrength == 0.0f) {
        return;
    }

    if (fStrength == 1.0f) {
        s_xFogParameters = xFogParametersToBlend;
    } else {
        s_xFogParameters.BlendParameters(xFogParametersToBlend, fStrength);
    }

    Platform_UpdateForNewParameters();
}





// match: 0x011505E0
void Asura_Fog::EnableGraphFog(bool bEnable)
{
    s_xFogParameters.EnableGraphFog(bEnable);
    s_xInitialFogParameters.EnableGraphFog(bEnable);
    Platform_UpdateForNewParameters();
}

// match: 0x01150650
void Asura_Fog::SetGraphFogPoint(const Asura_Vector_2 &xGraphPoint)
{
    s_xFogParameters.SetGraphFogPoint(xGraphPoint);
    Platform_UpdateForNewParameters();
}

// match: 0x011506B0
float Asura_Fog::GetFogDensityAtDistance(float fDistance)
{
    if (!s_bFogIsEnabled) {
        return 0.0f;
    }
    return s_xFogParameters.GetFogDensityAtDistance(fDistance);
}








































// match: 0x01150720
void Asura_Fog::Render()
{
    if (Asura_CPUProfile_Renderer::IsDetailedSpecialFX()) {
        Asura_CPUProfile_Renderer::SetName(14, "SpecialFX - Fog");
        Asura_CPUProfile_Renderer::StartProfile(14);
    }

    if (Asura_Render::IsSystemEnabled(ASURA_RENDER_SYSTEM_FOG)) {
        const bool bXRayMode = Asura_Visibility_System::ShouldRenderInXRayMode();
        if (IsFogRenderable() && !bXRayMode) {
            Platform_Render();
        }
    }

    if (Asura_CPUProfile_Renderer::IsDetailedSpecialFX()) {
        Asura_CPUProfile_Renderer::StopProfile(14);
    }
}























// match: 0x01150950
Asura_Fog_Parameters &Asura_Fog_Parameters::operator=(const Asura_Fog_Parameters &xFog)
{
    if (this != &xFog) {
        m_xFogColour = xFog.m_xFogColour;
        m_uFogColourRGB = xFog.m_uFogColourRGB;
        m_fFogNearPlane = xFog.m_fFogNearPlane;
        m_fFogFarPlane = xFog.m_fFogFarPlane;
        m_fFogValueAtFarPlane = xFog.m_fFogValueAtFarPlane;
        m_fOneOverFogPlaneSeparation = xFog.m_fOneOverFogPlaneSeparation;
        m_fSkyboxFogBlendFactor = xFog.m_fSkyboxFogBlendFactor;


        m_bGraphFogEnabled = xFog.m_bGraphFogEnabled;
        m_xGraphFogExtraPoint = xFog.m_xGraphFogExtraPoint;

        if (m_pxGraphFogGraph != NULL) {
            delete m_pxGraphFogGraph;
            m_pxGraphFogGraph = NULL;
        }

        if (xFog.m_pxGraphFogGraph != NULL) {





            m_pxGraphFogGraph = new Asura_Graph<float>(2, 0.0f, GetFogValueAtFarPlane(), 0.0f, 1.0f);
            *m_pxGraphFogGraph = *xFog.m_pxGraphFogGraph;
        }
    }

    return *this;
}



// match: 0x01150B60
float Asura_Fog_Parameters::GetFogDensityAtDistance(float fDistance)
{
    if (fDistance < m_fFogNearPlane) {
        return 0.0f;
    }
    if (fDistance > m_fFogFarPlane) {
        return m_fFogValueAtFarPlane;
    }
    if (m_bGraphFogEnabled) {
        if (m_pxGraphFogGraph == NULL) {
            return 0.0f;
        }
        return m_pxGraphFogGraph->GetValueAtTime((fDistance - m_fFogNearPlane) * m_fOneOverFogPlaneSeparation);
    } else {
        return (fDistance - m_fFogNearPlane) * m_fOneOverFogPlaneSeparation * m_fFogValueAtFarPlane;
    }
}
// match: 0x01150C50
void Asura_Fog_Parameters::SetFogColour(const Asura_RGBA &xColour)
{
    SetFogColour(xColour.m_fR, xColour.m_fG, xColour.m_fB);
}

// match: 0x01150CD0
void Asura_Fog_Parameters::SetFogColour(float fRed, float fGreen, float fBlue)
{
    m_xFogColour.Set(fRed, fGreen, fBlue, 0.0f);
    m_uFogColourRGB = m_xFogColour.ToUIntARGB(true);
}








// match: 0x01150D60
void Asura_Fog_Parameters::SetFogNearPlane(float fNearPlane)
{
    m_fFogNearPlane = fNearPlane;
    CalculateLerpConstant();
}

// match: 0x01150DD0
void Asura_Fog_Parameters::SetFogFarPlane(float fFarPlane)
{
    m_fFogFarPlane = fFarPlane;
    CalculateLerpConstant();
}
// match: 0x01150E40
void Asura_Fog_Parameters::SetFogValueAtFarPlane(float fFogValueAtFarPlane)
{
    m_fFogValueAtFarPlane = fFogValueAtFarPlane;
}
// match: 0x01150E90
void Asura_Fog_Parameters::SetSkyboxFogBlendFactor(float fBlendFactor)
{
    if (fBlendFactor > 1.0f) {

        ASURA_ASSERT(fBlendFactor<=1.0f, "Invalid blend factor");
        fBlendFactor = 1.0f;
    } else if (fBlendFactor < 0.0f) {


        ASURA_ASSERT(fBlendFactor>=1.0f, "Invalid blend factor");
        fBlendFactor = 0.0f;
    }
    m_fSkyboxFogBlendFactor = fBlendFactor;
}
// match: 0x01151080
void Asura_Fog_Parameters::CalculateLerpConstant()
{
    float fDistance = m_fFogFarPlane - m_fFogNearPlane;
    if (fDistance != 0.0f) {
        m_fOneOverFogPlaneSeparation = 1.0f / fDistance;
    } else {
        m_fOneOverFogPlaneSeparation = 1.0f;
    }
}







// match: 0x01151120
void Asura_Fog_Parameters::EnableGraphFog(bool bEnable)
{
    m_bGraphFogEnabled = bEnable;

    if (m_bGraphFogEnabled != (m_pxGraphFogGraph != NULL)) {
        DestroyGraphFogGraph();

        if (m_bGraphFogEnabled) {

            m_pxGraphFogGraph = new Asura_Graph<float>(2, 0.0f, GetFogValueAtFarPlane(), 0.0f, 1.0f);
            m_pxGraphFogGraph->AddPoint(m_xGraphFogExtraPoint.y, m_xGraphFogExtraPoint.x);
        }
    }
}
// match: 0x01151270
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Asura_Fog_Parameters::SetGraphFogPoint(const Asura_Vector_2 &xGraphPoint) {
    m_xGraphFogExtraPoint = xGraphPoint;

    if (m_pxGraphFogGraph != NULL) {
        delete m_pxGraphFogGraph;
        m_pxGraphFogGraph = new Asura_Graph<float>(2, 0.0f, GetFogValueAtFarPlane(), 0.0f, 1.0f);
        m_pxGraphFogGraph->AddPoint(m_xGraphFogExtraPoint.y, m_xGraphFogExtraPoint.x);
    }
}
// match: 0x011513F0
void Asura_Fog_Parameters::DestroyGraphFogGraph()
{
    if (m_pxGraphFogGraph != NULL) {
        delete m_pxGraphFogGraph;
        m_pxGraphFogGraph = NULL;
    }
}

// match: 0x011514A0
Asura_Fog_Parameters::Asura_Fog_Parameters()
    : m_xFogColour(1.0f, 1.0f, 1.0f, 0.0f)
    , m_fFogNearPlane(25.0f)
    , m_fFogFarPlane(250.0f)
    , m_fFogValueAtFarPlane(1.0f)
    , m_fSkyboxFogBlendFactor(1.0f)
    , m_bGraphFogEnabled(false)
    , m_xGraphFogExtraPoint(0.5f, 0.5f)
    , m_pxGraphFogGraph(NULL)
{
    m_uFogColourRGB = m_xFogColour.ToUIntARGB(true);
    CalculateLerpConstant();
}
// match: 0x011515C0
Asura_Fog_Parameters::~Asura_Fog_Parameters()
{
    DestroyGraphFogGraph();
}
// match: 0x01151610
void Asura_Fog_Parameters::BlendParameters(Asura_Fog_Parameters &xFogParametersToBlend, float fStrength)
{
    m_xFogColour.Lerp(m_xFogColour, xFogParametersToBlend.m_xFogColour, fStrength);
    m_uFogColourRGB = m_xFogColour.ToUIntARGB(true);
    m_fFogNearPlane = Asura_Maths::Lerp(m_fFogNearPlane, xFogParametersToBlend.m_fFogNearPlane, fStrength);
    m_fFogFarPlane = Asura_Maths::Lerp(m_fFogFarPlane, xFogParametersToBlend.m_fFogFarPlane, fStrength);
    m_fFogValueAtFarPlane = Asura_Maths::Lerp(m_fFogValueAtFarPlane, xFogParametersToBlend.m_fFogValueAtFarPlane, fStrength);
    m_fOneOverFogPlaneSeparation = Asura_Maths::Lerp(m_fOneOverFogPlaneSeparation, xFogParametersToBlend.m_fOneOverFogPlaneSeparation, fStrength);
    m_fSkyboxFogBlendFactor = Asura_Maths::Lerp(m_fSkyboxFogBlendFactor, xFogParametersToBlend.m_fSkyboxFogBlendFactor, fStrength);
    CalculateLerpConstant();
}



// match: 0x01151940
bool Asura_Fog_Parameters::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > s_uChunkVersion) {

        ASURA_ASSERTF(false, "Unknown chunk version %d for Asura_Fog_Parameters", uVersion);
        return false;
    }

    xStream >> m_xFogColour;
    xStream >> m_fFogNearPlane;
    xStream >> m_fFogFarPlane;
    xStream >> m_fFogValueAtFarPlane;
    xStream >> m_fSkyboxFogBlendFactor;

    m_uFogColourRGB = m_xFogColour.ToUIntARGB(true);

    xStream >> m_fOneOverFogPlaneSeparation;
    xStream >> m_uFogColourRGB;
    xStream >> m_bGraphFogEnabled;
    xStream >> m_xGraphFogExtraPoint;

    bool bReadGraphFog;
    xStream >> bReadGraphFog;
    if (bReadGraphFog) {
        DestroyGraphFogGraph();






        m_pxGraphFogGraph = new Asura_Graph<float>(xStream);
    } else {
        m_pxGraphFogGraph = NULL;
    }

    return true;
}


// match: 0x01151BE0
void Asura_Fog_Parameters::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << s_uChunkVersion;
    xStream << m_xFogColour;
    xStream << m_fFogNearPlane;
    xStream << m_fFogFarPlane;
    xStream << m_fFogValueAtFarPlane;
    xStream << m_fSkyboxFogBlendFactor;
    xStream << m_fOneOverFogPlaneSeparation;
    xStream << m_uFogColourRGB;
    xStream << m_bGraphFogEnabled;
    xStream << m_xGraphFogExtraPoint;

    bool bReadGraphFog = m_bGraphFogEnabled && (m_pxGraphFogGraph != NULL);
    xStream << bReadGraphFog;
    if (bReadGraphFog) {
        bool bSamplesOnly = true;
        m_pxGraphFogGraph->WriteToChunkStream(xStream, bSamplesOnly, false);
    }
}












// match: 0x01151D70
void Asura_Fog::SetFog(const Asura_Fog_Parameters &xFogParameters)
{
    s_xFogParameters = xFogParameters;
    Platform_UpdateForNewParameters();
}

// match: 0x01151DD0
void Asura_Fog::SetInitialFog(const Asura_Fog_Parameters &xFogParameters)
{
    s_xInitialFogParameters = xFogParameters;
}
