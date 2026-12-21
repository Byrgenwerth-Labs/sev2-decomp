#include "Core/Asura_MainLoop.h"
#include "Core/Asura_FunctionSequencer.h"
#include "Debugging/Asura_CPUProfile.h"
#include "Rendering/Asura_Render.h"
#include "Rendering/Asura_SortedRender.h"
#include "Rendering/Asura_DeferredShading.h"
#include "Rendering/Asura_Environment_Renderer.h"
#include "FMV/Asura_VideoToTexture_System.h"
#include "GUIMenu/Asura_GUIMenu_System.h"
#include "Entity/Asura_Entity_System.h"
#include "Entity/Asura_Entity_Renderable.h"
#include "Entity/Container/Asura_Container_System.h"
#include "Entity/Triggers/Asura_ServerEntity_DebugWaypointTrigger.h"
#include "Entity/PhysicalObject/Moves/Asura_Movement_System.h"
#include "Carpet/Asura_Carpet_MeshManager.h"
#include "SpecialFX/Asura_SpecialFX.h"
#include "SpecialFX/Asura_Skybox.h"
#include "SpecialFX/Asura_FullScreenSFX_System.h"
#include "SpecialFX/Asura_CollisionFX_System.h"
#include "SpecialFX/Pfx/Asura_PFX_System.h"
#include "Core/Asura_Texture_Streaming.h"
#include "Decals/Asura_Decal_System.h"
#include "Teleport/Asura_Teleport_System.h"
#include "Core/Axon_System.h"
#include "Physics/Asura_Physics.h"
#include "Camera/Asura_Camera.h"
#include "Visibility/Asura_Visibility_System.h"
#include "Interface/Asura_CommandConsole.h"
#include "Input/Asura_Input.h"
#include "Input/Asura_ControlManager.h"
#include "Core/Asura_MaterialResponse_System.h"
#include "Core/Asura_LOS.h"
#include "Network/Asura_Network.h"
#include "Cutscene/Asura_Cutscene_System.h"
#include "Core/Events/Asura_Event.h"
#include "AI/Asura_AI_Navigation.h"
#include "Shakes/Asura_Shake_System.h"
#include "Light/Asura_Photon.h"
#include "Sound/Asura_Audio_Systems_Manager.h"
#include "FacialAnimation/Asura_FacialAnimation_Face.h"
#include "FacialAnimation/Asura_FacialAnimation_FaceAnimation.h"
#include "FacialAnimation/Asura_FacialAnimation_System.h"

// data: 0x01A4871C
Asura_FunctionSequencer Asura_MainLoop::s_xRenderSequence;
// data: 0x01A48740
Asura_FunctionSequencer Asura_MainLoop::s_xUpdateSequence;
__declspec(selectany)
// data: 0x01A48784
Asura_FunctionSequencerT<void>::StaticInitialisation Asura_FunctionSequencerT<void>::s_xStaticInitialisation;
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
// match: 0x00CB0120
void Asura_MainLoop::Initialise()
{
    Asura_MainLoop::CreateDefaultRenderSequence();
    Asura_MainLoop::CreateDefaultUpdateSequence();

    Asura_MainLoop::s_xRenderSequence.SetDVSPrefix(L"RenderSequence");
    Asura_MainLoop::s_xUpdateSequence.SetDVSPrefix(L"UpdateSequence");
}
// match: 0x00CB0190
void Asura_MainLoop::Shutdown()
{
    Asura_MainLoop::s_xUpdateSequence.Reset();
    Asura_MainLoop::s_xRenderSequence.Reset();
}
// match: 0x00CB01F0
void Asura_MainLoop::CreateDefaultRenderSequence()
{
    Asura_MainLoop::s_xRenderSequence.Reset();

    
    Asura_MainLoop::s_xRenderSequence.AddHead(0x9AC55336, Asura_Render::BeginFrame, "&Asura_Render::BeginFrame", "Begin Frame", ASURA_CPU_PROFILE__ENGINE_PURPLE);
    Asura_MainLoop::s_xRenderSequence.SetDVSEntryReadOnly(0x9AC55336);

    Asura_MainLoop::s_xRenderSequence.AddTail(0x6BEC49F1, Asura_VideoToTexture_System::Render, "&Asura_VideoToTexture_System::Render", "VideoToTexture Render", ASURA_CPU_PROFILE__ENGINE_PURPLE);

    Asura_MainLoop::s_xRenderSequence.AddTail(0x47542848, Asura_GUIMenu_System::RenderToTarget, "&Asura_GUIMenu_System::RenderToTarget", "GUI Menu Render To Target", ASURA_CPU_PROFILE__ENGINE_DARKER_BROWN);





    Asura_MainLoop::s_xRenderSequence.AddTail(0xBFF62F78, Asura_Render::BeginMRT, "&Asura_Render::BeginMRT", "Begin MRT", ASURA_CPU_PROFILE__ENGINE_PURPLE);
    Asura_MainLoop::s_xRenderSequence.SetDVSEntryReadOnly(0xBFF62F78);

    Asura_MainLoop::s_xRenderSequence.AddTail(0x8E62F095, Asura_SortedRender::Start, "&Asura_SortedRender::Start", "SortedRender Start", ASURA_CPU_PROFILE__ENGINE_MAGENTA);

    Asura_MainLoop::s_xRenderSequence.AddTail(0xBF4A3073, Asura_Entity_System::Render, "&Asura_Entity_System::Render", "Entity Render", ASURA_CPU_PROFILE__ENGINE_MAGENTA);

    Asura_MainLoop::s_xRenderSequence.AddTail(0x6C4D25CE, Asura_SortedRender::End, "&Asura_SortedRender::End", "SortedRender End", ASURA_CPU_PROFILE__ENGINE_MAGENTA);




    Asura_MainLoop::s_xRenderSequence.AddTail(0x4D9A2060, Asura_DeferredShading::Update, "&Asura_DeferredShading::Update", "Deferred Shading Update", ASURA_CPU_PROFILE__ENGINE_DARK_GREEN);









    Asura_MainLoop::s_xRenderSequence.AddTail(0xA07F31CA, Asura_Environment_Renderer::RenderOpaque, "&Asura_Environment_Renderer::RenderOpaque", "Module Render", ASURA_CPU_PROFILE__ENGINE_YELLOW);


    Asura_MainLoop::s_xRenderSequence.AddTail(0x4B0F0E8B, Asura_Carpet_MeshManager::Render, "&Asura_Carpet_MeshManager::Render", "Carpet Render", ASURA_CPU_PROFILE__ENGINE_PALE_MAGENTA);


    Asura_MainLoop::s_xRenderSequence.AddTail(0x9E058569, Asura_SpecialFX_System::RenderDecals, "&Asura_SpecialFX_System::RenderDecals", "Decal Render", ASURA_CPU_PROFILE__ENGINE_GREEN);

    Asura_MainLoop::s_xRenderSequence.AddTail(0xA09DA96C, Asura_Skybox::Render, "&Asura_Skybox::Render", "Skybox Render", ASURA_CPU_PROFILE__ENGINE_YELLOW);
    Asura_MainLoop::s_xRenderSequence.AddTail(0x2093F70A, Asura_SpecialFX_System::RenderSkyboxEffects, "&Asura_SpecialFX_System::RenderSkyboxEffects", "Skybox PFX Render", ASURA_CPU_PROFILE__ENGINE_GREEN);

    Asura_MainLoop::s_xRenderSequence.AddTail(0xA01BD6AA, Asura_Render::EndMRT, "&Asura_Render::EndMRT", "End MRT", ASURA_CPU_PROFILE__ENGINE_PURPLE);
    Asura_MainLoop::s_xRenderSequence.SetDVSEntryReadOnly(0xA01BD6AA);





    Asura_MainLoop::s_xRenderSequence.AddTail(0xB334F497, Asura_Texture_Streaming_System::Update, "&Asura_Texture_Streaming_System::Update", "Texture Streaming System Update", ASURA_CPU_PROFILE__ENGINE_DARK_PURPLE);


    Asura_MainLoop::s_xRenderSequence.AddTail(0x47E5292D, Asura_DeferredShading::Render, "&Asura_DeferredShading::Render", "Deferred Shading Render", ASURA_CPU_PROFILE__ENGINE_DARKER_BLUE);

    Asura_MainLoop::s_xRenderSequence.AddTail(0x36F2F1D1, Asura_Environment_Renderer::RenderTransparent, "&Asura_Environment_Renderer::RenderTransparent", "Transparent Environment Render", ASURA_CPU_PROFILE__ENGINE_YELLOW);
    Asura_MainLoop::s_xRenderSequence.AddTail(0xF1010A25, Asura_SortedRender::RenderTransparentItems, "&Asura_SortedRender::RenderTransparentItems", "Transparent Entity Render", ASURA_CPU_PROFILE__ENGINE_MAGENTA);

    Asura_MainLoop::s_xRenderSequence.AddTail(0xB87B10EB, Asura_SpecialFX_System::RenderPreToneMap, "&Asura_SpecialFX_System::RenderPreToneMap", "SpecialFX render pre-tonemap", ASURA_CPU_PROFILE__ENGINE_GREEN);
    Asura_MainLoop::s_xRenderSequence.AddTail(0x901C57E3, Asura_SpecialFX_System::ApplyToneMapping, "&Asura_SpecialFX_System::ApplyToneMapping", "SpecialFX apply tonemap", ASURA_CPU_PROFILE__ENGINE_GREEN);
    Asura_MainLoop::s_xRenderSequence.AddTail(0x4E73D872, Asura_SpecialFX_System::RenderPostToneMap, "&Asura_SpecialFX_System::RenderPostToneMap", "SpecialFX render post-tonemap", ASURA_CPU_PROFILE__ENGINE_GREEN);

    Asura_MainLoop::s_xRenderSequence.AddTail(0xBBA8B0BD, Asura_SpecialFX_System::RenderHUDEffects, "&Asura_SpecialFX_System::RenderHUDEffects", "HUD Effects Render", ASURA_CPU_PROFILE__ENGINE_GREEN);

    Asura_MainLoop::s_xRenderSequence.AddTail(0x352DB996, Asura_Decal_System::RenderDebugInfo, "&Asura_Decal_System::RenderDebugInfo", "Decal Debug Render", ASURA_CPU_PROFILE__ENGINE_PURPLE);

    Asura_MainLoop::s_xRenderSequence.AddTail(0xC3EFB9E2, Asura_SpecialFX_System::Render2DEffects, "&Asura_SpecialFX_System::Render2DEffects", "2D Effects Render", ASURA_CPU_PROFILE__ENGINE_GREEN);


    Asura_MainLoop::s_xRenderSequence.AddTail(0x9C45C2B, Asura_Teleport_System::Render, "&Asura_Teleport_System::Render", "Teleport Render", ASURA_CPU_PROFILE__ENGINE_PURPLE);


    Asura_MainLoop::s_xRenderSequence.AddTail(0x3E94D4A0, Axon_System::Render, "&Axon_System::Render", "Axon Render", ASURA_CPU_PROFILE__ENGINE_PURPLE);

    Asura_MainLoop::s_xRenderSequence.AddTail(0xCCA7753C, Asura_Physics_System::DebuggingRender, "&Asura_Physics_System::DebuggingRender", "Physics Debug Render", ASURA_CPU_PROFILE__ENGINE_PURPLE);


    Asura_MainLoop::s_xRenderSequence.AddTail(0x2E047520, Asura_Entity_System::DebugRender, "&Asura_Entity_System::DebugRender", "Entity Debug Render", ASURA_CPU_PROFILE__ENGINE_PURPLE);



    Asura_MainLoop::s_xRenderSequence.AddTail(0x55547C30, Asura_DebugWaypointTrigger_Messages::Render, "&Asura_DebugWaypointTrigger_Messages::Render", "Debug Waypoint Trigger Render", ASURA_CPU_PROFILE__ENGINE_PURPLE);



    Asura_MainLoop::s_xRenderSequence.AddTail(0xF501BFE4, Asura_Camera::DebugRender, "&Asura_Camera::DebugRender", "Debug Camera Render", ASURA_CPU_PROFILE__ENGINE_PURPLE);



    Asura_MainLoop::s_xRenderSequence.AddTail(0xC791B442, Asura_Container_System::DebugRender, "&Asura_Container_System::DebugRender", "Debug Container Render", ASURA_CPU_PROFILE__ENGINE_PURPLE);
    Asura_MainLoop::s_xRenderSequence.SetFunctionEnabled(0xC791B442, false);


    Asura_MainLoop::s_xRenderSequence.AddTail(0xD3CC7A5A, Asura_DeferredShading::RenderDebugOutput, "&Asura_DeferredShading::RenderDebugOutput", "Deferred Shading Debug Render", ASURA_CPU_PROFILE__ENGINE_PURPLE);

    Asura_MainLoop::s_xRenderSequence.AddTail(0x169540A3, Asura_VideoToTexture_System::Render_Subtitles, "&Asura_VideoToTexture_System::Render_Subtitles", "VideoToTexture Subtitle Render", ASURA_CPU_PROFILE__ENGINE_PURPLE);

    Asura_MainLoop::s_xRenderSequence.AddTail(0x8654D812, Asura_GUIMenu_System::Render, "&Asura_GUIMenu_System::Render", "GUI Menu Render", ASURA_CPU_PROFILE__ENGINE_DARKER_BROWN);

    Asura_MainLoop::s_xRenderSequence.AddTail(0x3A00F677, Asura_FullScreenSFX_System::RenderScreen, "&Asura_FullScreenSFX_System::RenderScreen", "2D FullScreenSFX Render", ASURA_CPU_PROFILE__ENGINE_GREEN);

    Asura_MainLoop::s_xRenderSequence.AddTail(0x72AA5A51, Asura_Visibility_System::DebugRender, "&Asura_Visibility_System::DebugRender", "Visibility Debug Render", ASURA_CPU_PROFILE__ENGINE_PURPLE);










    Asura_MainLoop::s_xRenderSequence.AddTail(0xF86FEDF4, Asura_CommandConsole::Render, "&Asura_CommandConsole::Render", "Command Console Render", ASURA_CPU_PROFILE__ENGINE_PURPLE);


    Asura_MainLoop::s_xRenderSequence.AddTail(0x81DF5E8, Asura_Render::EndFrame, "&Asura_Render::EndFrame", "End Frame", ASURA_CPU_PROFILE__ENGINE_PURPLE);
    Asura_MainLoop::s_xRenderSequence.SetDVSEntryReadOnly(0x81DF5E8);






    Asura_MainLoop::Platform_ModifyDefaultRenderSequence();
}
// match: 0x00CB0B10
void Asura_MainLoop::CreateDefaultUpdateSequence()
{
    Asura_MainLoop::s_xUpdateSequence.Reset();



    Asura_MainLoop::s_xUpdateSequence.AddHead(0x4259D1DF, Asura_Input::Update, "&Asura_Input::Update", "Input Update", ASURA_CPU_PROFILE__ENGINE_DARK_PURPLE);



    Asura_MainLoop::s_xUpdateSequence.SetDVSEntryReadOnly(0x4259D1DF);

    Asura_MainLoop::s_xUpdateSequence.AddTail(0xD607E1BF, Asura_ControlManager::Update, "&Asura_ControlManager::Update", "Control Manager Update", ASURA_CPU_PROFILE__ENGINE_DARK_PURPLE);
    Asura_MainLoop::s_xUpdateSequence.SetDVSEntryReadOnly(0xD607E1BF);

    Asura_MainLoop::s_xUpdateSequence.AddTail(0x2BCCA8E2, Asura_MaterialResponse_System::Update, "&Asura_MaterialResponse_System::Update", "Material-Response Update", ASURA_CPU_PROFILE__ENGINE_DARK_PURPLE);

    Asura_MainLoop::s_xUpdateSequence.AddTail(0x8D912A66, Asura_LOS::BeginFrame, "&Asura_LOS::BeginFrame", "LOS Begin Frame", ASURA_CPU_PROFILE__ENGINE_DARK_PURPLE);

    Asura_MainLoop::s_xUpdateSequence.AddTail(0xA20316FB, Asura_Network::Update, "&Asura_Network::Update", "Network Update", ASURA_CPU_PROFILE__ENGINE_WHITE);

    Asura_MainLoop::s_xUpdateSequence.AddTail(0x93D4421F, Asura_Cutscene_System::Update, "&Asura_Cutscene_System::Update", "Cutscene Update", ASURA_CPU_PROFILE__ENGINE_DARK_PURPLE);

    Asura_MainLoop::s_xUpdateSequence.AddTail(0x9BD14B4E, Asura_VideoToTexture_System::Update, "&Asura_VideoToTexture_System::Update", "Video To Texture Update", ASURA_CPU_PROFILE__ENGINE_DARK_PURPLE);






    Asura_MainLoop::s_xUpdateSequence.AddTail(0xF79535E, Asura_Teleport_System::Update, "&Asura_Teleport_System::Update", "Teleport Update", ASURA_CPU_PROFILE__ENGINE_DARK_PURPLE);


    Asura_MainLoop::s_xUpdateSequence.AddTail(0xC4FF27A6, Asura_Entity_System::Update, "&Asura_Entity_System::Update", "Entity Update", ASURA_CPU_PROFILE__ENGINE_BLUE);


    Asura_MainLoop::s_xUpdateSequence.AddTail(0x8B870229, Asura_Movement_System::DeferredUpdate, "&Asura_Movement_System::DeferredUpdate", "Movement System Update", ASURA_CPU_PROFILE__ENGINE_DARK_PURPLE);



    Asura_MainLoop::s_xUpdateSequence.AddTail(0x71F07148, Asura_Container_System::Update, "&Asura_Container_System::Update", "Container Update", ASURA_CPU_PROFILE__ENGINE_GREY_GREEN);


    Asura_MainLoop::s_xUpdateSequence.AddTail(0x3DB1ED0F, Asura_Event_System::Update, "&Asura_Event_System::Update", "Event Update", ASURA_CPU_PROFILE__ENGINE_DARK_PURPLE);


    Asura_MainLoop::s_xUpdateSequence.AddTail(0xFFEC47C6, Asura_AI_Navigation_System::Update, "&Asura_AI_Navigation_System::Update", "AI Navigation System Update", ASURA_CPU_PROFILE__ENGINE_PALE_YELLOW);
    Asura_MainLoop::s_xUpdateSequence.AddTail(0x4449CBD3, Axon_System::Update, "&Axon_System::Update", "Axon Update", ASURA_CPU_PROFILE__ENGINE_PALE_YELLOW);

    Asura_MainLoop::s_xUpdateSequence.AddTail(0xD97B6CC2, Asura_Physics_System::Update, "&Asura_Physics_System::Update", "Physics Update", ASURA_CPU_PROFILE__ENGINE_RED);
    Asura_MainLoop::s_xUpdateSequence.AddTail(0xFFC57530, Asura_SpecialFX_System::Update, "&Asura_SpecialFX_System::Update", "Special FX Update", ASURA_CPU_PROFILE__ENGINE_GREEN);


    Asura_MainLoop::s_xUpdateSequence.AddTail(0x23C87869, Asura_CollisionFX_System::Update, "&Asura_CollisionFX_System::Update", "Collision FX Update", ASURA_CPU_PROFILE__ENGINE_GREEN);






    Asura_MainLoop::s_xUpdateSequence.AddTail(0x607292AA, Asura_GUIMenu_System::Update, "&Asura_GUIMenu_System::Update", "Menu Update", ASURA_CPU_PROFILE__ENGINE_DARK_PURPLE);


















    Asura_MainLoop::s_xUpdateSequence.AddTail(0xFE24E527, Asura_CommandConsole::Update, "&Asura_CommandConsole::Update", "Command Console Update", ASURA_CPU_PROFILE__ENGINE_DARK_PURPLE);
    Asura_MainLoop::s_xUpdateSequence.SetDVSEntryReadOnly(0xFE24E527);


    Asura_MainLoop::s_xUpdateSequence.AddTail(0x3BFC9C4E, Asura_Network::EndOfFrameUpdate, "&Asura_Network::EndOfFrameUpdate", "Network End Of Frame Update", ASURA_CPU_PROFILE__ENGINE_WHITE);


    Asura_MainLoop::s_xUpdateSequence.AddTail(0x46EAEC40, Asura_Shake_System::Update, "&Asura_Shake_System::Update", "Shake System Update", ASURA_CPU_PROFILE__ENGINE_DARK_PURPLE);
    Asura_MainLoop::s_xUpdateSequence.AddTail(0xA9D354A9, Asura_Shake_System::ApplyShakes, "&Asura_Shake_System::ApplyShakes", "Apply Shakes To Camera", ASURA_CPU_PROFILE__ENGINE_DARK_PURPLE);







    Asura_MainLoop::s_xUpdateSequence.AddTail(0xA4F1FB4C, Asura_Visibility_System::Update, "&Asura_Visibility_System::Update", "Visibilty System Update", ASURA_CPU_PROFILE__ENGINE_DARK_PURPLE);









    Asura_MainLoop::s_xUpdateSequence.AddTail(0xA68F2B42, Asura_PFX_System::UpdateDependencies, "&Asura_PFX_System::UpdateDependencies", "PFX Update Dependencies", ASURA_CPU_PROFILE__ENGINE_GREEN);




    Asura_MainLoop::s_xUpdateSequence.AddTail(0xD7A9ECA7, Asura_Photon_System::UpdatePhotonBVH, "Asura_Photon_System::UpdatePhotonBVH", "Update Photon BVH", ASURA_CPU_PROFILE__ENGINE_GREEN);




    Asura_MainLoop::s_xUpdateSequence.AddTail(0x996FF29B, Asura_Entity_Renderable::UpdateRenderableBVH, "&Asura_Entity_Renderable::UpdateRenderableBVH", "Update Renderable BVH", ASURA_CPU_PROFILE__ENGINE_MAGENTA9);



    Asura_MainLoop::s_xUpdateSequence.AddTail(0x5DAC58FA, Asura_Audio_Systems_Manager::Update, "&Asura_Audio_Systems_Manager::Update", "Sound Update", ASURA_CPU_PROFILE__ENGINE_GREY);



    Asura_MainLoop::s_xUpdateSequence.AddTail(0xEC8286B7, Asura_Visibility_System::FinishUpdate, "&Asura_Visibility_System::FinishUpdate", "Visibilty Finish Update", ASURA_CPU_PROFILE__ENGINE_DARK_PURPLE);









    Asura_MainLoop::s_xUpdateSequence.AddTail(0x1F61F48D, Asura_Environment_Renderer::Update, "&Asura_Environment_Renderer::Update", "Environment System Update", ASURA_CPU_PROFILE__ENGINE_PURPLE);


    Asura_MainLoop::s_xUpdateSequence.AddTail(0x580B57C, Asura_PFX_System::Update, "&Asura_PFX_System::Update", "PFX System Update", ASURA_CPU_PROFILE__ENGINE_GREEN);




    Asura_MainLoop::s_xUpdateSequence.AddTail(0x8AE01C39, Asura_FacialAnimation_System::Update, "&Asura_FacialAnimation_System::Update", "Facial Animation Update", ASURA_CPU_PROFILE__ENGINE_DARK_PURPLE);



}
// match: 0x00CB10C0
void Asura_MainLoop::Render()
{
    Asura_MainLoop::s_xRenderSequence.Execute();
}
// match: 0x00CB1110
void Asura_MainLoop::Update()
{
    Asura_MainLoop::s_xUpdateSequence.Execute();
}
