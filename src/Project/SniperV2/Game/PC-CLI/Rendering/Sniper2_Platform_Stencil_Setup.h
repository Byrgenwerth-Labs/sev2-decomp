#pragma once

class Sniper2_PlatformStencilSetup {
public:
    enum AwarenessMeterRenderPhase {
        PHASE_NONE = 0,
        PHASE_PLAYERMASKED = 1,
        PHASE_NORMAL = 2
    };
    // match: 0x016FB880
    static void MaterialContextCallback(unsigned int uPrimaryContext, unsigned int uSecondaryContext) { }
    // match: 0x016FB8B0
    static void PrepareForAwarenessMeterRendering() { }
    // match: 0x016FB8E0
    static void SetRenderingPlayer(bool bRender) { }
    // match: 0x016FB910
    static void SetRenderingAwarenessMode(AwarenessMeterRenderPhase eMode) { }
    // match: 0x016FB940
    static void FinishAwarenessMeterRendering() { }
};
