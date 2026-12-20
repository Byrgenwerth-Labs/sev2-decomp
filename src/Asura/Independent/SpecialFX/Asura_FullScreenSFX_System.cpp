#include "SpecialFX/Asura_FullScreenSFX_System.h"
#include "Core/Asura_Timers.h"

// data: 0x01BEC328
static Asura_FullScreenSFX_System::EFFECT g_eFadeEffect;
// data: 0x01BEC32C
static unsigned int g_uCurFadeColour;
// data: 0x01BEC330
static float g_fOriginalFadeAlpha;
// data: 0x01BEC334
static float g_fRemainingFadeTime;
// data: 0x01BEC338
static float g_fFadeDuration;
// data: 0x01BEC33C
static bool g_bFadeUseGameTime;
// data: 0x01BEC340
static Asura_FullScreenSFX_System::FADE g_eFadeType;

static void UpdateFade();


























// match: 0x011DDE90
void Asura_FullScreenSFX_System::BeginFade(FADE eRequestedType, float fDuration, unsigned int uColour, EFFECT eFadeEffect, bool bUseGameTime)
{
    ASURA_ASSERT(FADE_NONE != eRequestedType, "Invalid fade type requested.");




    ASURA_ASSERT(uColour >> 24, "Alpha is 0 in specified colour.");




    if (g_eFadeType != FADE_NONE) {

        // RULE-EXCEPTION: R17, original empty if-branch emits jmp over else
        if (g_eFadeType == FADE_TO_COLOUR && eRequestedType == FADE_FROM_COLOUR && uColour == g_uCurFadeColour) {



        } else {


            ASURA_ASSERT(false, "Fade already active. Call CancelFade() before requesting a new one.");
        }
    }

    g_eFadeType = eRequestedType;
    g_bFadeUseGameTime = bUseGameTime;
    g_fFadeDuration = fDuration;
    g_fRemainingFadeTime = fDuration;
    g_fOriginalFadeAlpha = static_cast<float>(uColour >> 24);
    g_uCurFadeColour = uColour;

    if (g_eFadeType == FADE_TO_COLOUR) {

        g_uCurFadeColour &= 0x00FFFFFF;
    }

    g_eFadeEffect = eFadeEffect;
}

// match: 0x011DE0B0
void Asura_FullScreenSFX_System::CancelFade() {
    g_eFadeType = FADE_NONE;
}
// match: 0x011DE0F0
void Asura_FullScreenSFX_System::Initialise() {
    Reset();
}

// match: 0x011DE140
bool Asura_FullScreenSFX_System::IsFadeComplete()
{
    bool bFinished;

    switch (g_eFadeType) {
    case FADE_TO_COLOUR:
        bFinished = (g_fRemainingFadeTime == 0.0f);
        break;
    case FADE_FROM_COLOUR:
        bFinished = false;
        break;
    default:



        ASURA_ASSERT(false, "Invalid fade type.");
    case FADE_NONE:
        bFinished = true;
        break;
    }

    return bFinished;
}

// match: 0x011DE270
void Asura_FullScreenSFX_System::Render2DEffects()
{
    Render(EFFECT_FADE_WORLD);
}

// match: 0x011DE2C0
void Asura_FullScreenSFX_System::RenderScreen()
{
    Render(EFFECT_FADE_SCREEN);
}

// match: 0x011DE310
void Asura_FullScreenSFX_System::Render(EFFECT eFadeEffect)
{
    if (eFadeEffect != g_eFadeEffect) {
        return;
    }

    if (g_eFadeType != FADE_NONE) {
        Platform_RenderFade(g_uCurFadeColour);
    }
}

// match: 0x011DE380
void Asura_FullScreenSFX_System::Reset()
{
    CancelFade();
}

// match: 0x011DE3D0
void Asura_FullScreenSFX_System::Shutdown()
{
    Reset();
}

// match: 0x011DE420
void Asura_FullScreenSFX_System::Update() {
    UpdateFade();
}
// match: 0x011DE470
bool Asura_FullScreenSFX_System::IsFadeActive() {
    return g_eFadeType != FADE_NONE;
}


// match: 0x011DE4B0
static void UpdateFade()
{
    if (g_eFadeType == Asura_FullScreenSFX_System::FADE_NONE) {
        return;
    }

    if (g_bFadeUseGameTime) {
        g_fRemainingFadeTime -= Asura_Timers::GetGameTimeSlice();
    } else {
        g_fRemainingFadeTime -= Asura_Timers::GetFrameTime();
    }

    if (g_fRemainingFadeTime <= 0.0f) {
        switch (g_eFadeType) {
        case Asura_FullScreenSFX_System::FADE_TO_COLOUR:
            g_fRemainingFadeTime = 0.0f;
            break;
        case Asura_FullScreenSFX_System::FADE_FROM_COLOUR:
            Asura_FullScreenSFX_System::CancelFade();
            return;
        default:





            ASURA_ASSERT(false, "Invalid fade type.");
            break;
        }
    }

    g_uCurFadeColour &= 0x00FFFFFF;

    float fAlpha;
    if (g_fFadeDuration != 0.0f) {
        switch (g_eFadeType) {
        default:



            ASURA_ASSERT(false, "Invalid fade type.");
        case Asura_FullScreenSFX_System::FADE_TO_COLOUR:
            fAlpha = 1.0f - (g_fRemainingFadeTime / g_fFadeDuration);
            break;
        case Asura_FullScreenSFX_System::FADE_FROM_COLOUR:
            fAlpha = g_fRemainingFadeTime / g_fFadeDuration;
            break;
        }
    } else {






        ASURA_ASSERT(g_fRemainingFadeTime == 0.0f, "Would expect g_fRemainingFadeTime to be 0 if g_fFadeDuration is 0");
        fAlpha = (g_eFadeType == Asura_FullScreenSFX_System::FADE_FROM_COLOUR) ? 0.0f : 1.0f;
    }

    g_uCurFadeColour |= Asura_Maths::FloatToInt(fAlpha * g_fOriginalFadeAlpha) << 24;
}
