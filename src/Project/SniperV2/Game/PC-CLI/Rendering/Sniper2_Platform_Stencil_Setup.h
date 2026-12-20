#pragma once

class Sniper2_PlatformStencilSetup {
public:
    enum AwarenessMeterRenderPhase {
        PHASE_NONE = 0,
        PHASE_PLAYERMASKED = 1,
        PHASE_NORMAL = 2
    };

    static void MaterialContextCallback(unsigned int uPrimaryContext, unsigned int uSecondaryContext) { }
    static void PrepareForAwarenessMeterRendering() { }
    static void SetRenderingPlayer(bool bRender) { }
    static void SetRenderingAwarenessMode(AwarenessMeterRenderPhase eMode) { }
    static void FinishAwarenessMeterRendering() { }
};
