#pragma once

class Asura_FullScreenSFX_System {
public:
    enum FADE {
        FADE_NONE = 0,
        FADE_TO_COLOUR = 1,
        FADE_FROM_COLOUR = 2
    };
    enum EFFECT {
        EFFECT_FADE_WORLD = 0,
        EFFECT_FADE_SCREEN = 1
    };

    static void Initialise();
    static void Reset();
    static void Shutdown();
    static void Update();
    static void Render2DEffects();
    static void RenderScreen();
    static void BeginFade(FADE, float, unsigned int, EFFECT, bool);
    static void CancelFade();
    static bool IsFadeComplete();
    static bool IsFadeActive();
private:
    static void Render(EFFECT);
    static void Platform_RenderFade(unsigned int);
};
