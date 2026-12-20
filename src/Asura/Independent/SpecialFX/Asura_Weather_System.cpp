#include "SpecialFX/Asura_Weather_System.h"
#include "SpecialFX/Pfx/Asura_PFX_System.h"
#include "SpecialFX/Pfx/Asura_PFX_Effect.h"
#include "Rendering/Asura_Fog.h"
#include "Rendering/Asura_Render.h"
#include "Core/Asura_Timers.h"
#include "Debugging/Asura_Assert.h"

// data: 0x01A305A4
static unsigned int dbg_uCylinderColour = 0xFFFFFFFF;

// data: 0x01BEE604
float Asura_Weather_System::s_fHorizonGlareSizeUp;
// data: 0x01BEE608
float Asura_Weather_System::s_fHorizonGlareSizeDown;
// data: 0x01BEE60C
float Asura_Weather_System::s_fSunColourB;
// data: 0x01BEE610
float Asura_Weather_System::s_fSunColourG;
// data: 0x01BEE614
float Asura_Weather_System::s_fSunColourR;
// data: 0x01BEE618
unsigned int Asura_Weather_System::s_uSunFlags;
// data: 0x01BEE61C
bool Asura_Weather_System::s_bPlatformDataValid;
// data: 0x01BEE620
unsigned int Asura_Weather_System::s_uCurrentWeatherCylinder;
// data: 0x01BEE624
unsigned int Asura_Weather_System::s_uNumWeatherCylinders;
// data: 0x01BEE628
unsigned int Asura_Weather_System::s_auWeatherPFXHandles[4];
// data: 0x01BEE638
float Asura_Weather_CylinderProperties::s_fCurrentScrollPosition;
// data: 0x01BEE63C
Asura_Weather_CylinderProperties *Asura_Weather_System::s_pxWeatherCylinderProperties;
// data: 0x01BEE644
Asura_Vector_3 Asura_Weather_System::s_xSunPos;




























// match: 0x011E9080
void Asura_Weather_System::Initialise()
{
    s_uSunFlags = 0;

    Asura_Fog::Initialise();

    Platform_Initialise();
}

// match: 0x011E90E0
void Asura_Weather_System::Reset()
{
    Asura_Fog::Reset();
    DestroyCylinderResources();

    Platform_Reset();
}

// match: 0x011E9140
void Asura_Weather_System::Shutdown()
{
    DestroyCylinderResources();

    Platform_Shutdown();

    Asura_Fog::Shutdown();
}

// match: 0x011E91A0
void Asura_Weather_System::Update()
{
}

// match: 0x011E91D0
void Asura_Weather_System::Render()
{
    if (!GetNumWeatherCylinders() || !Asura_Render::IsSystemEnabled(ASURA_RENDER_SYSTEM_WEATHER)) {
        return;
    }
    Asura_Weather_CylinderProperties &xProperties = GetCurrentWeatherCylinder();

    UpdateWeatherPFX();
    UpdateWeatherCylinder();

    if (xProperties.m_iTextureID != -1 && 0.0f != xProperties.m_fStrength) {
        Platform_RenderWeatherCylinder();
    }
}

// match: 0x011E92C0
void Asura_Weather_System::SetWeatherCylinder(const unsigned int uHash)
{
    for (unsigned int u = 0; u < s_uNumWeatherCylinders; ++u) {
        if (uHash == s_pxWeatherCylinderProperties[u].m_uCylinderHash) {
            if (s_uCurrentWeatherCylinder != u) {
                s_uCurrentWeatherCylinder = u;
                s_bPlatformDataValid = false;
            }
            return;
        }
    }
}

// match: 0x011E9360
void Asura_Weather_System::SetWeatherCylinderStrength(float fStrength)
{
    GetCurrentWeatherCylinder().m_fStrength = fStrength;
}

// match: 0x011E93C0
unsigned int Asura_Weather_System::GetNumCylinderVertices(unsigned int uNumSegments)
{
    return (uNumSegments + 1) * 4;
}

// match: 0x011E9400
unsigned int Asura_Weather_System::GetNumCylinderIndices(unsigned int uNumSegments)
{
    return (uNumSegments + 1) * 6 + 4;
}

// match: 0x011E9440
void Asura_Weather_System::CreateVertexData(Asura_Weather_CylinderVertex *pxVertexData, unsigned short *pusIndexData)
{
    const float fVScale = GetCurrentWeatherCylinder().m_fVScale;
    const float fRadius = GetCurrentWeatherCylinder().m_fRadius;
    const float fTopY = -GetCurrentWeatherCylinder().m_fHeight;
    const float fMidHighY = -GetCurrentWeatherCylinder().m_fHeight + GetCurrentWeatherCylinder().m_fTopFadeOutDistance;
    const float fMidLowY = -GetCurrentWeatherCylinder().m_fBaseFadeOutDistance;
    const float fBottomY = 0.0f;
    const float fTopV = 0.0f;
    const float fBottomV = GetCurrentWeatherCylinder().m_fHeight * fVScale;
    const float fMidHighV = GetCurrentWeatherCylinder().m_fTopFadeOutDistance * fVScale;
    const float fMidLowV = (GetCurrentWeatherCylinder().m_fHeight - GetCurrentWeatherCylinder().m_fBaseFadeOutDistance) * fVScale;
    const unsigned int uFadeColour = dbg_uCylinderColour & 0xFFFFFF00;
    const unsigned int uNumSegments = GetCurrentWeatherCylinder().m_uSegments;

    for (unsigned int uSegment = 0; uSegment < uNumSegments + 1; ++uSegment) {
        const float fFraction = static_cast<float>(uSegment) / static_cast<float>(uNumSegments);
        const float fAngle = 2.0f * Pi * fFraction;
        Asura_Weather_CylinderVertex &xVertex1 = pxVertexData[uSegment * 4];
        Asura_Weather_CylinderVertex &xVertex2 = pxVertexData[uSegment * 4 + 1];
        Asura_Weather_CylinderVertex &xVertex3 = pxVertexData[uSegment * 4 + 2];
        Asura_Weather_CylinderVertex &xVertex4 = pxVertexData[uSegment * 4 + 3];

        xVertex1.m_fX = Asura_Maths::Sine(fAngle) * fRadius;
        xVertex1.m_fY = fTopY;
        xVertex1.m_fZ = Asura_Maths::Cosine(fAngle) * fRadius;
        xVertex1.m_fR = (uFadeColour >> 24) / 255.0f;
        xVertex1.m_fG = ((uFadeColour >> 16) & 0xFF) / 255.0f;
        xVertex1.m_fB = ((uFadeColour >> 8) & 0xFF) / 255.0f;
        xVertex1.m_fA = (uFadeColour & 0xFF) / 255.0f;
        xVertex1.m_fU = GetCurrentWeatherCylinder().m_uUScale * fFraction;
        xVertex1.m_fV = fTopV;

        xVertex4 = xVertex3 = xVertex2 = xVertex1;

        xVertex2.m_fY = fMidHighY;
        xVertex2.m_fV = fMidHighV;
        xVertex2.m_fR = (dbg_uCylinderColour >> 24) / 255.0f;
        xVertex2.m_fG = ((dbg_uCylinderColour >> 16) & 0xFF) / 255.0f;
        xVertex2.m_fB = ((dbg_uCylinderColour >> 8) & 0xFF) / 255.0f;
        xVertex2.m_fA = (dbg_uCylinderColour & 0xFF) / 255.0f;

        xVertex3.m_fY = fMidLowY;
        xVertex3.m_fV = fMidLowV;
        xVertex3.m_fR = (dbg_uCylinderColour >> 24) / 255.0f;
        xVertex3.m_fG = ((dbg_uCylinderColour >> 16) & 0xFF) / 255.0f;
        xVertex3.m_fB = ((dbg_uCylinderColour >> 8) & 0xFF) / 255.0f;
        xVertex3.m_fA = (dbg_uCylinderColour & 0xFF) / 255.0f;

        xVertex4.m_fY = fBottomY;
        xVertex4.m_fV = fBottomV;
    }

    unsigned int uIndex = 0;
    for (unsigned int uSegment = 0; uSegment < uNumSegments + 1; ++uSegment) {
        pusIndexData[uIndex++] = static_cast<unsigned short>(uSegment * 4);
        pusIndexData[uIndex++] = static_cast<unsigned short>(uSegment * 4 + 1);
    }
    pusIndexData[uIndex++] = static_cast<unsigned short>(uNumSegments * 4 + 1);
    pusIndexData[uIndex++] = 1;
    for (unsigned int uSegment = 0; uSegment < uNumSegments + 1; ++uSegment) {
        pusIndexData[uIndex++] = static_cast<unsigned short>(uSegment * 4 + 1);
        pusIndexData[uIndex++] = static_cast<unsigned short>(uSegment * 4 + 2);
    }
    pusIndexData[uIndex++] = static_cast<unsigned short>(uNumSegments * 4 + 2);
    pusIndexData[uIndex++] = 2;
    for (unsigned int uSegment = 0; uSegment < uNumSegments + 1; ++uSegment) {
        pusIndexData[uIndex++] = static_cast<unsigned short>(uSegment * 4 + 2);
        pusIndexData[uIndex++] = static_cast<unsigned short>(uSegment * 4 + 3);
    }
}

// match: 0x011E9E10
void Asura_Weather_System::SetCylinderAlpha(Asura_Weather_CylinderVertex *pxVertexData, float fAlpha, unsigned int uNumSegments)
{
    const char cAlpha = static_cast<char>(Asura_Maths::FloatToInt_Near(255.0f * fAlpha));
    const unsigned int uColour = (dbg_uCylinderColour & 0xFFFFFF00) | cAlpha;
    for (unsigned int uSegment = 0; uSegment < uNumSegments + 1; ++uSegment) {
        pxVertexData[uSegment * 4 + 1].m_fR = (uColour >> 24) / 255.0f;
        pxVertexData[uSegment * 4 + 1].m_fG = ((uColour >> 16) & 0xFF) / 255.0f;
        pxVertexData[uSegment * 4 + 1].m_fB = ((uColour >> 8) & 0xFF) / 255.0f;
        pxVertexData[uSegment * 4 + 1].m_fA = (uColour & 0xFF) / 255.0f;

        pxVertexData[uSegment * 4 + 2].m_fR = (uColour >> 24) / 255.0f;
        pxVertexData[uSegment * 4 + 2].m_fG = ((uColour >> 16) & 0xFF) / 255.0f;
        pxVertexData[uSegment * 4 + 2].m_fB = ((uColour >> 8) & 0xFF) / 255.0f;
        pxVertexData[uSegment * 4 + 2].m_fA = (uColour & 0xFF) / 255.0f;
    }
}

// match: 0x011EA130
void Asura_Weather_System::DestroyPFX()
{
    for (unsigned int uCamera = 0; uCamera < ASURA_MAX_NO_OF_CAMERAS; ++uCamera) {
        Asura_PFX_System::DestroyEffect(s_auWeatherPFXHandles[uCamera]);
    }
}
























































































// match: 0x011EA1B0
void Asura_Weather_System::UpdateWeatherPFX()
{
    bool bStopEffect = false;
    if (GetNumWeatherCylinders() && GetCurrentWeatherCylinder().m_uWeatherPFXTemplate != 0) {
        const unsigned int uNumCameras = Asura_Camera::GetNumberOfCameras();
        for (unsigned int uCamera = 0; uCamera < uNumCameras; ++uCamera) {
            if (!Asura_Camera::IsCameraActive(uCamera)) {
                continue;
            }
            Asura_Camera::SetCameraIndex(uCamera);
            Asura_Vector_3 xPFXPos = *Asura_Camera::GetPosition();
            ASURA_PFX_EFFECT_STATE eEffectState = Asura_PFX_System::GetEffectState(s_auWeatherPFXHandles[uCamera]);
            if (0.0f == GetCurrentWeatherCylinder().m_fStrength || bStopEffect) {
                if (eEffectState == ASURA_PFX_EFFECT_RUNNING) {
                    Asura_PFX_System::StopEffect(s_auWeatherPFXHandles[uCamera], false);
                }
            } else {
                xPFXPos.y -= GetCurrentWeatherCylinder().m_fWeatherPFXHeight;
                if (eEffectState == ASURA_PFX_EFFECT_DESTROYED) {
                    Asura_Vector_3 xDown(0.0f, 1.0f, 0.0f);
                    const unsigned int uFlags = (1 << uCamera) | 128;
                    s_auWeatherPFXHandles[uCamera] = Asura_PFX_Effect::Create(xPFXPos, xDown, GetCurrentWeatherCylinder().m_uWeatherPFXTemplate, NULL, static_cast<unsigned short>(uFlags), 999, NULL);























                    ASURA_ASSERT(s_auWeatherPFXHandles[uCamera] != ASURA_PFX_INVALID_EFFECT_ID, "Failed to create weather PFX");
                } else {
                    if (eEffectState != ASURA_PFX_EFFECT_RUNNING) {
                        Asura_PFX_System::StartEffect(s_auWeatherPFXHandles[uCamera]);
                    }
                    Asura_PFX_System::SetEffectPosition(s_auWeatherPFXHandles[uCamera], xPFXPos, false);
                }
            }
        }
    }
}

// match: 0x011EA490
void Asura_Weather_System::UpdateWeatherCylinder()
{
    if (GetNumWeatherCylinders()) {
        const float fTimeSlice = Asura_Timers::GetGameTimeSlice();
        if (!s_bPlatformDataValid) {
            DestroyPFX();
            Platform_DestroyCylinderResources();
            Platform_InitialiseCylinderResources();
        }
        Asura_Weather_CylinderProperties::s_fCurrentScrollPosition += GetCurrentWeatherCylinder().m_fScrollSpeed * fTimeSlice;
        Asura_Weather_CylinderProperties::s_fCurrentScrollPosition = Asura_Maths::FloatMod(Asura_Weather_CylinderProperties::s_fCurrentScrollPosition, 1.0f);
    }
}

// match: 0x011EA690
Asura_Weather_CylinderProperties::Asura_Weather_CylinderProperties()
    : m_iTextureID(-1)
{
    m_fRadius = 1.0f;
    m_fBaseFadeOutDistance = 1.0f;
    m_fTopFadeOutDistance = 5.0f;
    m_fHeight = 10.0f;
    m_uUScale = 16;
    m_fVScale = 0.25f;
    m_fScrollSpeed = 2.0f;
    m_uSegments = 16;
    m_fMaxAlpha = 0.25f;
    m_fStrength = 0.0f;
    m_fCameraOffset = 2.0f;
    m_uWeatherPFXTemplate = 0;
    m_fWeatherPFXHeight = 2.0f;
    SetName("Default");
}

// match: 0x011EA820
Asura_Weather_CylinderProperties::~Asura_Weather_CylinderProperties()
{
    m_xTextureName.MakeNull();
    m_xCylinderName.MakeNull();
}

// match: 0x011EA8A0
bool Asura_Weather_CylinderProperties::NameAlreadyExists(const Asura_String &xName)
{
    const unsigned int uNumCylinders = Asura_Weather_System::GetNumWeatherCylinders();
    for (unsigned int u = 0; u < uNumCylinders; ++u) {
        const Asura_Weather_CylinderProperties *const pxTemp = Asura_Weather_System::GetWeatherCylinder(u);
        if (pxTemp != NULL) {
            if (xName == pxTemp->m_xCylinderName) {
                return true;
            }
        }
    }
    return false;
}

// match: 0x011EA950
void Asura_Weather_CylinderProperties::SetName(const Asura_String &xName)
{
    m_xCylinderName = xName;
    m_uCylinderHash = Asura_GetHashID(m_xCylinderName.GetString());
}

// match: 0x011EA9D0
Asura_Weather_CylinderProperties *Asura_Weather_System::GetWeatherCylinder(unsigned int uIndex)
{
    if (uIndex < s_uNumWeatherCylinders) {
        return &s_pxWeatherCylinderProperties[uIndex];
    }
    return NULL;
}

// match: 0x011EAA20
Asura_Weather_CylinderProperties &Asura_Weather_System::GetCurrentWeatherCylinder()
{
    if (s_pxWeatherCylinderProperties == NULL) {
        InitialiseCylinderResources();
    }
    return s_pxWeatherCylinderProperties[s_uCurrentWeatherCylinder];
}





// match: 0x011EAA90
void Asura_Weather_System::InitialiseCylinderResources()
{
    s_uNumWeatherCylinders = 1;
    s_pxWeatherCylinderProperties = new Asura_Weather_CylinderProperties[s_uNumWeatherCylinders];
    s_uCurrentWeatherCylinder = 0;
}

// match: 0x011EABC0
void Asura_Weather_System::DestroyCylinderResources()
{
    DestroyPFX();
    delete[] s_pxWeatherCylinderProperties;
    s_pxWeatherCylinderProperties = NULL;
    s_uNumWeatherCylinders = 0;
    s_uCurrentWeatherCylinder = 0;
    Platform_DestroyCylinderResources();
}
