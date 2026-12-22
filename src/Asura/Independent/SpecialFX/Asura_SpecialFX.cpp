#include "SpecialFX/Asura_SpecialFX.h"
#include "SpecialFX/Asura_Sphere.h"
#include "SpecialFX/Asura_Corona_System.h"
#include "SpecialFX/Asura_Skybox.h"
#include "SpecialFX/Asura_Weather_System.h"
#include "SpecialFX/Asura_PerlinNoise_System.h"
#include "SpecialFX/Asura_SimplexNoise_System.h"
#include "SpecialFX/Asura_FullScreenSFX_System.h"
#include "SpecialFX/Asura_LightShaft_System.h"
#include "SpecialFX/PFX/Asura_PFX_System.h"
#include "SpecialFX/PFX/Asura_PFX_Group.h"
#include "SpecialFX/EffectVolume/Asura_EffectVolume_System.h"
#include "Decals/Asura_Decal_System.h"
#include "Decals/Asura_Decal_Manager.h"
#include "FSFX/Asura_FSFX_System.h"
#include "Affectors/Asura_Affector_System.h"
#include "Animation/Asura_TextureAnimation.h"
#include "Animation/Asura_Hierarchy.h"
#include "Cutscene/Asura_Cutscene_System.h"
#include "Sound/Asura_Dialogue_System.h"
#include "Rendering/Asura_Render.h"
#include "Rendering/Asura_RenderStates.h"
#include "Debugging/Asura_CPUProfile_Renderer.h"
#include "Animation/Asura_Hierarchy_Tween.h"
#include "Entity/Container/Asura_ContainerState.h"














































// match: 0x011E67C0
void Asura_SpecialFX_System::Initialise()
{
    Generate_Sphere();
    Asura_Decal_System::Initialise();
    Asura_Corona_System::Initialise();
    Asura_Skybox::Initialise();
    Asura_Weather_System::Initialise();
    Asura_PFX_System::Initialise();
    Asura_PerlinNoise_System::Initialise();
    Asura_SimplexNoise_System::Initialise();
    Asura_FullScreenSFX_System::Initialise();
    Asura_Affector_System::Initialise();
    Asura_Decal_Manager::Initialise();
    Asura_EffectVolume_System::Initialise();
    Asura_SpecialFX_System::Platform_Initialise();
    Asura_SpecialFX_System::Project_Initialise();
}




































// match: 0x011E6860
void Asura_SpecialFX_System::Shutdown()
{
    Asura_SpecialFX_System::Project_Shutdown();
    Asura_SpecialFX_System::Platform_Shutdown();
    Asura_Decal_Manager::Shutdown();
    Asura_Affector_System::Shutdown();
    Asura_FullScreenSFX_System::Shutdown();
    Asura_Weather_System::Shutdown();
    Asura_Skybox::Shutdown();
    Asura_Corona_System::Shutdown();
    Asura_Decal_System::Shutdown();
    Asura_PFX_System::Shutdown();
    Asura_EffectVolume_System::Shutdown();
    Asura_PFX_Group::Shutdown();
}


































// match: 0x011E68F0
void Asura_SpecialFX_System::Reset()
{
    Asura_SpecialFX_System::Project_Reset();
    Asura_SpecialFX_System::Platform_Reset();
    Asura_Decal_Manager::Reset();
    Asura_Affector_System::Reset();
    Asura_FullScreenSFX_System::Reset();
    Asura_Weather_System::Reset();
    Asura_Skybox::Reset();
    Asura_Corona_System::Reset();
    Asura_Decal_System::Reset();
    Asura_PFX_System::Reset();
    Asura_EffectVolume_System::Reset();
}





























// match: 0x011E6980
void Asura_SpecialFX_System::Update()
{
    Asura_CPUProfile_Renderer::SetName(2, "SpecialFX");
    Asura_CPUProfile_Renderer::StartProfile(2);
    Asura_Weather_System::Update();
    Asura_FullScreenSFX_System::Update();
    Asura_FSFX_System::Update();
    Asura_Affector_System::Update();
    Asura_TextureAnimation_System::Update();
    Asura_EffectVolume_System::Update();
    Asura_SpecialFX_System::Platform_Update();
    Asura_SpecialFX_System::Project_Update();
    Asura_CPUProfile_Renderer::StopProfile(2);
}






















// match: 0x011E6A70
void Asura_SpecialFX_System::RenderDecals()
{
    if (Asura_CPUProfile_Renderer::IsDetailedSpecialFX()) {
        Asura_CPUProfile_Renderer::SetName(16, "SpecialFX - Decals");
        Asura_CPUProfile_Renderer::StartProfile(16);
    } else {
        Asura_CPUProfile_Renderer::SetName(2, "SpecialFX");
        Asura_CPUProfile_Renderer::StartProfile(2);
    }

    Asura_SpecialFX_System::Platform_BeginRender(RT_DECALS);
    Asura_Decal_System::Render();
    Asura_SpecialFX_System::Platform_EndRender(RT_DECALS);

    if (Asura_CPUProfile_Renderer::IsDetailedSpecialFX()) {
        Asura_CPUProfile_Renderer::StopProfile(16);
    } else {
        Asura_CPUProfile_Renderer::StopProfile(2);
    }
}








// match: 0x011E6B50
void Asura_SpecialFX_System::RenderSkyboxEffects()
{
    if (Asura_CPUProfile_Renderer::IsDetailedSpecialFX()) {
        Asura_CPUProfile_Renderer::SetName(17, "SpecialFX - SkyBox");
        Asura_CPUProfile_Renderer::StartProfile(17);
    } else {
        Asura_CPUProfile_Renderer::SetName(2, "SpecialFX");
        Asura_CPUProfile_Renderer::StartProfile(2);
    }

    Asura_SpecialFX_System::Platform_BeginRender(RT_SKYBOX_EFFECTS);
    if (Asura_Skybox::IsSkyboxVisible()) {
        Asura_PFX_System::Render(ASURA_PFX_RENDER_SKYBOX);
    }
    Asura_SpecialFX_System::Platform_EndRender(RT_SKYBOX_EFFECTS);

    if (Asura_CPUProfile_Renderer::IsDetailedSpecialFX()) {
        Asura_CPUProfile_Renderer::StopProfile(17);
    } else {
        Asura_CPUProfile_Renderer::StopProfile(2);
    }
}









// match: 0x011E6C80
void Asura_SpecialFX_System::RenderProjectEffects()
{
    if (Asura_CPUProfile_Renderer::IsDetailedSpecialFX()) {
        Asura_CPUProfile_Renderer::SetName(18, "SpecialFX - Project Effects");
        Asura_CPUProfile_Renderer::StartProfile(18);
    } else {
        Asura_CPUProfile_Renderer::SetName(2, "SpecialFX");
        Asura_CPUProfile_Renderer::StartProfile(2);
    }

    Asura_SpecialFX_System::Platform_BeginRender(RT_PROJECT_EFFECTS);
    Asura_PFX_System::Render(ASURA_PFX_RENDER_PROJECT);
    Asura_SpecialFX_System::Platform_EndRender(RT_PROJECT_EFFECTS);

    if (Asura_CPUProfile_Renderer::IsDetailedSpecialFX()) {
        Asura_CPUProfile_Renderer::StopProfile(18);
    } else {
        Asura_CPUProfile_Renderer::StopProfile(2);
    }
}






































































// match: 0x011E6D60
void Asura_SpecialFX_System::FinishAllJobs()
{
}
























// match: 0x011E6D90
void Asura_SpecialFX_System::RenderPreToneMap()
{
    Asura_SpecialFX_System::FinishAllJobs();

    Asura_CPUProfile_Renderer::SetName(2, "SpecialFX");
    Asura_CPUProfile_Renderer::StartProfile(2);
    Asura_SpecialFX_System::Platform_BeginRender(RT_MAIN);

    Asura_SpecialFX_System::Project_Render();
    Asura_Corona_System::Render();
    Asura_SpecialFX_System::Platform_Render();
    Asura_LightShaft_System::Render();
    Asura_PFX_System::Render(ASURA_PFX_RENDER_NORMAL);
    Asura_SpecialFX_System::Project_RenderLate();

    Asura_SpecialFX_System::Platform_EndRender(RT_MAIN);
    Asura_CPUProfile_Renderer::StopProfile(2);
}














// match: 0x011E6E50
void Asura_SpecialFX_System::ApplyToneMapping()
{
    Asura_CPUProfile_Renderer::SetName(2, "SpecialFX");
    Asura_CPUProfile_Renderer::StartProfile(2);
    Asura_SpecialFX_System::Platform_BeginRender(RT_MAIN);
    Asura_Render::ApplyToneMapping();
    Asura_SpecialFX_System::Platform_EndRender(RT_MAIN);
    Asura_CPUProfile_Renderer::StopProfile(2);
}






// match: 0x011E6EE0
void Asura_SpecialFX_System::RenderPostToneMap()
{
    Asura_CPUProfile_Renderer::SetName(2, "SpecialFX");
    Asura_CPUProfile_Renderer::StartProfile(2);
    Asura_SpecialFX_System::Platform_BeginRender(RT_MAIN);

    Asura_SpecialFX_System::Project_RenderPostToneMap();
    Asura_FSFX_System::Render();
    Asura_Cutscene_System::RenderFSFX();
    Asura_Render::FlushDisplay();
    Asura_Render::CurrentStates.RequestStencilEnabled(false);
    Asura_Weather_System::Render();
    Asura_EffectVolume_System::Render();

    Asura_SpecialFX_System::Platform_EndRender(RT_MAIN);
    Asura_CPUProfile_Renderer::StopProfile(2);
}






























// match: 0x011E7010
void Asura_SpecialFX_System::RenderHUDEffects()
{
    if (Asura_CPUProfile_Renderer::IsDetailedSpecialFX()) {
        Asura_CPUProfile_Renderer::SetName(20, "SpecialFX - HUD Effects");
        Asura_CPUProfile_Renderer::StartProfile(20);
    } else {
        Asura_CPUProfile_Renderer::SetName(2, "SpecialFX");
        Asura_CPUProfile_Renderer::StartProfile(2);
    }

    Asura_SpecialFX_System::Platform_BeginRender(RT_HUD_EFFECTS);
    Asura_PFX_System::Render(ASURA_PFX_RENDER_HUD);
    Asura_SpecialFX_System::Platform_EndRender(RT_HUD_EFFECTS);

    if (Asura_CPUProfile_Renderer::IsDetailedSpecialFX()) {
        Asura_CPUProfile_Renderer::StopProfile(20);
    } else {
        Asura_CPUProfile_Renderer::StopProfile(2);
    }
}








// match: 0x011E70F0
void Asura_SpecialFX_System::Render2DEffects()
{
    if (Asura_CPUProfile_Renderer::IsDetailedSpecialFX()) {
        Asura_CPUProfile_Renderer::SetName(21, "SpecialFX - 2D Effects");
        Asura_CPUProfile_Renderer::StartProfile(21);
    } else {
        Asura_CPUProfile_Renderer::SetName(2, "SpecialFX");
        Asura_CPUProfile_Renderer::StartProfile(2);
    }

    Asura_SpecialFX_System::Platform_BeginRender(RT_2D_EFFECTS);

    Asura_FullScreenSFX_System::Render2DEffects();
    if (Asura_Cutscene_System::ShouldRenderWidescreenBars()) {
        Asura_Cutscene_System::RenderWidescreenBars();
    }
    Asura_Cutscene_System::RenderSubtitles();
    Asura_Dialogue_System::RenderSubtitles();

    Asura_SpecialFX_System::Platform_EndRender(RT_2D_EFFECTS);

    if (Asura_CPUProfile_Renderer::IsDetailedSpecialFX()) {
        Asura_CPUProfile_Renderer::StopProfile(21);
    } else {
        Asura_CPUProfile_Renderer::StopProfile(2);
    }
}
