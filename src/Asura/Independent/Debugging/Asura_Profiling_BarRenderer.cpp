#include "Debugging/Asura_Profiling_BarRenderer.h"
#include "Rendering/Asura_Render.h"
#include "Rendering/Asura_Viewport.h"
#include "Core/Asura_Timers.h"

// data: 0x01943918
static const unsigned int auPROFILING_DEFAULT_BACKGROUND_COLOURS[2] = { 0xFF666666, 0xFF333333 };
// data: 0x01943920
static const float fPROFILING_BAR_X = 0.1f;
// data: 0x01943924
static const float fPROFILING_BAR_W = 0.8f;
// data: 0x01943928
static const float fPROFILING_BAR_H = 0.01f;
// data: 0x0194392C
static const float fPROFILING_BORDER_H = 0.004f;

// data: 0x01A2D348
static float g_fDivisionCountIncreaseDelay = 0.5f;
// data: 0x01A2D34C
static float g_fDivisionCountReductionDelay = 1.5f;
// data: 0x01A2D350
static int g_iMaxDivisions = 12;
// data: 0x01A2D354
static float g_fTargetFrameRate = 60.0f;
// data: 0x01A2D358
static unsigned int g_uFrameNumberThisFrame = (unsigned int)-1;
// data: 0x01A2D35C
static float g_fFrameTimeThisFrame = -1.0f;
// data: 0x01A2D360
static int g_iNumDivisionsThisFrame = -1;

// data: 0x01B9FB18
static float g_fRemainingDivisionIncreaseDelay = 0.0f;
// data: 0x01B9FB1C
static float g_fRemainingDivisionReductionDelay = 0.0f;

static void RenderSection(float fBarOffset, float fWidth, float fYOffset, unsigned int uARGB);


























// match: 0x00D64150
Asura_Profiling_BarRenderer_Data::Asura_Profiling_BarRenderer_Data()
    : m_puBackgroundARGBs(NULL), m_uNumBackgroundARGBs(0u), m_puBarARGBs(NULL), m_uNumBarARGBs(0u), m_uFrameRemainderARGB(0u), m_fYOffset(-LargeFloat), m_fTotalFrameTime(-1.0f), m_pfTimers(NULL), m_uNumTimers(0u)
{
}

// match: 0x00D64210
void Asura_Profiling_BarRenderer_Data::SetBackgroundColours(const unsigned int *puBackgroundARGBs, unsigned int uNumBackgroundARGBs)
{
    ASURA_ASSERT(puBackgroundARGBs && uNumBackgroundARGBs, "");
    m_puBackgroundARGBs = puBackgroundARGBs;
    m_uNumBackgroundARGBs = uNumBackgroundARGBs;
}


// match: 0x00D642D0
void Asura_Profiling_BarRenderer_Data::SetBarColours(const unsigned int *puBarARGBs, unsigned int uNumBarARGBs, unsigned int uFrameRemainderARGB)
{
    ASURA_ASSERT(puBarARGBs && uNumBarARGBs, "");
    m_puBarARGBs = puBarARGBs;
    m_uNumBarARGBs = uNumBarARGBs;
    m_uFrameRemainderARGB = uFrameRemainderARGB;
}


// match: 0x00D643A0
void Asura_Profiling_BarRenderer_Data::SetUseDefaultBackgroundColours()
{
    SetBackgroundColours(auPROFILING_DEFAULT_BACKGROUND_COLOURS, 2u);
}


// match: 0x00D64400
void Asura_Profiling_BarRenderer_Data::SetYOffset(float fYOffset)
{
    m_fYOffset = fYOffset;
}



// match: 0x00D64450
void Asura_Profiling_BarRenderer_Data::SetNewFrameData(float fTotalFrameTime, const float *pfTimers, unsigned int uNumTimers)
{
    m_fTotalFrameTime = fTotalFrameTime;
    m_pfTimers = pfTimers;
    m_uNumTimers = uNumTimers;
}

// match: 0x00D644B0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Asura_Profiling_BarRenderer::Render(Asura_Profiling_BarRenderer_Data &xData)
{
    ASURA_ASSERT(xData.m_puBackgroundARGBs, "Background colours not set");
    ASURA_ASSERT(xData.m_puBarARGBs, "Bar colours not set");
    ASURA_ASSERT(xData.m_fYOffset > -Asura_Maths::LargeFloat, "Y offset not set");
    ASURA_ASSERT(xData.m_fTotalFrameTime >= 0.0f, "You must provide new data every frame");

    Asura_Render::FlushDisplay();

    Asura_Render::Overlay.TextureIndex = -1;
    Asura_Render::Overlay.TranslucencyMode = ASURA_TRANSLUCENCY_OFF;

    const float fTargetFrameDuration = 1.0f / g_fTargetFrameRate;







    unsigned int uFrameNumber = Asura_Timers::GetFrameNumber();
    if (g_uFrameNumberThisFrame != uFrameNumber || g_fFrameTimeThisFrame < 0.0f) {
        float fFrameTime = Asura_Timers::GetFrameTime();
        int iNumDivisionsForNewFrameTime = Asura_Maths::Min<int>(Asura_Maths::FloatToInt_Chop(fFrameTime / fTargetFrameDuration) + 1, g_iMaxDivisions);
        bool bUseNewDivisionCount;
        if (g_fFrameTimeThisFrame < 0.0f || iNumDivisionsForNewFrameTime == g_iNumDivisionsThisFrame) {
            bUseNewDivisionCount = true;
        } else {
            if (iNumDivisionsForNewFrameTime > g_iNumDivisionsThisFrame) {
                g_fRemainingDivisionIncreaseDelay -= fFrameTime;
                bUseNewDivisionCount = (g_fRemainingDivisionIncreaseDelay <= 0.0f);
                g_fRemainingDivisionReductionDelay = g_fDivisionCountReductionDelay;
            } else {
                g_fRemainingDivisionReductionDelay -= fFrameTime;
                bUseNewDivisionCount = (g_fRemainingDivisionReductionDelay <= 0.0f);
                g_fRemainingDivisionIncreaseDelay = g_fDivisionCountIncreaseDelay;
            }
        }

        if (bUseNewDivisionCount) {
            g_iNumDivisionsThisFrame = iNumDivisionsForNewFrameTime;
            g_fFrameTimeThisFrame = fFrameTime;
            g_fRemainingDivisionIncreaseDelay = g_fDivisionCountIncreaseDelay;
            g_fRemainingDivisionReductionDelay = g_fDivisionCountReductionDelay;
        }

        g_uFrameNumberThisFrame = uFrameNumber;
    }

    const float fTotalDisplayedDuration = (float)g_iNumDivisionsThisFrame * fTargetFrameDuration;

    {
        const float fDivisionW = (float)Asura_Viewport::GetWidth() * fPROFILING_BAR_W / (float)g_iNumDivisionsThisFrame;
        const float fDivisionY = (float)Asura_Viewport::GetHeight() * xData.m_fYOffset;
        const float fDivisionH = (fPROFILING_BORDER_H * 2.0f + fPROFILING_BAR_H) * (float)Asura_Viewport::GetHeight();

        for (int i = 0; i < g_iNumDivisionsThisFrame; ++i) {
            float fX = (float)Asura_Viewport::GetWidth() * fPROFILING_BAR_X + (float)i * fDivisionW;
            Asura_Render::Overlay.Colour = xData.m_puBackgroundARGBs[i % xData.m_uNumBackgroundARGBs];
            Asura_Render::Overlay.SetRectXY(fX, fDivisionY, fDivisionW, fDivisionH);
            Asura_Render::Overlay.Render(true);
        }
    }

    float fProportionOffset = 0.0f;

    for (unsigned int u = 0u; u < xData.m_uNumTimers; ++u) {
        float fThisTimer = xData.m_pfTimers[u];
        if (fThisTimer > 0.0f) {
            float fProportion = fThisTimer / fTotalDisplayedDuration;
            RenderSection(fProportionOffset, fProportion, xData.m_fYOffset, xData.m_puBarARGBs[u % xData.m_uNumBarARGBs]);
            fProportionOffset += fProportion;
        }
    }

    {
        float fTotalOfTimers = 0.0f;
        for (unsigned int u = 0u; u < xData.m_uNumTimers; ++u) {
            fTotalOfTimers += xData.m_pfTimers[u];
        }

        float fRemainingTime = Asura_Maths::Max<float>(xData.m_fTotalFrameTime - fTotalOfTimers, 0.0f);
        if (fRemainingTime > 0.0f) {
            float fProportion = fRemainingTime / fTotalDisplayedDuration;
            RenderSection(fProportionOffset, fProportion, xData.m_fYOffset, xData.m_uFrameRemainderARGB);
        }
    }

    Asura_Render::FlushDisplay();

    xData.m_fTotalFrameTime = -1.0f;



























}


// match: 0x00D64C70
void Asura_Profiling_BarRenderer::SetDivisionCountIncreaseDelay(float fDelay)
{
    ASURA_ASSERT(0.0f <= fDelay && fDelay < 10.0f, "Silly value specified");
    g_fDivisionCountIncreaseDelay = fDelay;
}

// match: 0x00D64D40
void Asura_Profiling_BarRenderer::SetDivisionCountReductionDelay(float fDelay)
{
    ASURA_ASSERT(0.0f <= fDelay && fDelay < 10.0f, "Silly value specified");
    g_fDivisionCountReductionDelay = fDelay;
}

// match: 0x00D64E10
void Asura_Profiling_BarRenderer::SetMaxDivisions(int iMax)
{
    ASURA_ASSERT(0 < iMax && iMax < 50, "Silly value specified");
    g_iMaxDivisions = iMax;
}

// match: 0x00D64EC0
void Asura_Profiling_BarRenderer::SetTargetFrameRate(float fTarget)
{
    ASURA_ASSERT(5.0f <= fTarget && fTarget <= 100.0f, "Silly value specified");
    g_fTargetFrameRate = fTarget;
}



// match: 0x00D64F90
static void RenderSection(float fBarOffset, float fWidth, float fYOffset, unsigned int uARGB)
{
    float fX = (fPROFILING_BAR_W * fBarOffset + fPROFILING_BAR_X) * (float)Asura_Viewport::GetWidth();
    float fY = (fYOffset + fPROFILING_BORDER_H) * (float)Asura_Viewport::GetHeight();
    float fW = fPROFILING_BAR_W * fWidth * (float)Asura_Viewport::GetWidth();
    float fH = (float)Asura_Viewport::GetHeight() * fPROFILING_BAR_H;
    Asura_Render::Overlay.SetRectXY(fX, fY, fW, fH);
    Asura_Render::Overlay.Colour = uARGB;
    Asura_Render::Overlay.Render(true);
}
