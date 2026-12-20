#pragma once

class Asura_SpecialFX_System {
public:
    static void Initialise();
    static void Shutdown();
    static void Reset();
    static void Update();
    static void FinishAllJobs();
    static void RenderPreToneMap();
    static void ApplyToneMapping();
    static void RenderPostToneMap();
    static void RenderHUDEffects();
    static void RenderDecals();
    static void RenderSkyboxEffects();
    static void RenderProjectEffects();
    static void Render2DEffects();

    enum RenderType {
        RT_MAIN = 0,
        RT_HUD_EFFECTS = 1,
        RT_DECALS = 2,
        RT_SKYBOX_EFFECTS = 3,
        RT_PROJECT_EFFECTS = 4,
        RT_2D_EFFECTS = 5,
        MAX_RENDER_TYPES = 6
    };

private:
    static void Project_Initialise();
    static void Project_Shutdown();
    static void Project_Reset();
    static void Project_Update();
    static void Project_Render();
    static void Project_RenderLate();
    static void Project_RenderPostToneMap();
    static void Platform_Initialise();
    static void Platform_Shutdown();
    static void Platform_Reset();
    static void Platform_Update();
    static void Platform_BeginRender(const RenderType);
    static void Platform_Render();
    static void Platform_EndRender(const RenderType);
};
