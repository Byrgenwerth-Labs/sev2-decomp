#include "SpecialFX/Asura_LightShaft_System.h"
#include "AI/Asura_AI_Navigation.h"
#include "Animation/Asura_Animation_System.h"
#include "Animation/Asura_TextureAnimation.h"
#include "Animation/CompoundAnimation/Asura_CompoundAnimation_System.h"
#include "Animation/IK/Asura_Animation_IK_Template_System.h"
#include "Attractors/Asura_Attractor_System.h"
#include "Blackboard/Asura_Blackboard_System.h"
#include "Blueprint/Asura_Blueprint_System.h"
#include "Camera/Asura_Camera.h"
#include "Camera/Asura_FlyCam.h"
#include "Carpet/Asura_Carpet_MeshManager.h"
#include "Core/Asura_ClassifiedList_System.h"
#include "Core/Asura_Core.h"
#include "Core/Asura_Hash.h"
#include "Core/Asura_HashedLocalisedText.h"
#include "Core/Asura_LOS.h"
#include "Core/Asura_LocalisedText.h"
#include "Core/Asura_MainLoop.h"
#include "Core/Asura_MaterialResponse_System.h"
#include "Core/Asura_Material_System.h"
#include "Core/Asura_Maths.h"
#include "Core/Asura_MemoryManagement.h"
#include "Core/Asura_Texture_Streaming.h"
#include "Core/Asura_TiledTextureManagement.h"
#include "Core/Asura_Timers.h"
#include "Core/Axon_System.h"
#include "Core/Events/Asura_Event.h"
#include "Core/Resources/Asura_Resource_System.h"
#include "Core/Threads/Asura_Task_System.h"
#include "Cutscene/Asura_Cutscene_System.h"
#include "Cutscene/Asura_FMVSubtitles.h"
#include "Debugging/Asura_DebugOverlay.h"
#include "Debugging/Asura_DebugText.h"
#include "Debugging/Asura_Profiling_System.h"
#include "Entity/Asura_EntityClass_Registry.h"
#include "Entity/Asura_Entity_System.h"
#include "Entity/Asura_StaticMessage_System.h"
#include "Entity/Container/Asura_Container_System.h"
#include "Entity/Triggers/Asura_ServerEntity_DebugWaypointTrigger.h"
#include "FMV/Asura_FMV.h"
#include "FMV/Asura_VideoToTexture_System.h"
#include "FSFX/Asura_FSFX_System.h"
#include "FSFX/Asura_FSFX_VolumeTexture_System.h"
#include "FacialAnimation/Asura_FacialAnimation_System.h"
#include "FileAccess/Asura_FileAccess.h"
#include "GUIMenu/Asura_GUIMenu_Element_FMV.h"
#include "GUIMenu/Asura_GUIMenu_System.h"
#include "Input/Asura_ControlManager.h"
#include "Input/Asura_Input.h"
#include "Interface/Asura_CommandConsole.h"
#include "Light/Asura_GI_Solution.h"
#include "Light/Asura_Photon.h"
#include "Mesh/Asura_Env_System.h"
#include "Network/Asura_DLC_System.h"
#include "Network/Asura_NetDebug.h"
#include "Network/Asura_NetLinkManager.h"
#include "Network/Asura_NetMsg.h"
#include "Network/Online/Asura_Leaderboards.h"
#include "Network/Online/Asura_Lobby.h"
#include "Physics/Asura_Physics.h"
#include "Rendering/Asura_AmbientOcclusion.h"
#include "Rendering/Asura_DeferredShading.h"
#include "Rendering/Asura_Font_System.h"
#include "Rendering/Asura_Module.h"
#include "Rendering/Asura_Primitive_Render.h"
#include "Rendering/Asura_Render.h"
#include "Shadows/Asura_Shadow_System.h"
#include "Shakes/Asura_Shake_System.h"
#include "Sound/Asura_Audio_Systems_Manager.h"
#include "SpecialFX/Asura_CollisionFX_System.h"
#include "SpecialFX/Asura_SpecialFX.h"
#include "SpecialFX/Asura_StaticCorona_System.h"
#include "Teleport/Asura_Teleport_System.h"
#include "Visibility/Asura_Visibility_System.h"
#include "Core/Asura_TextureManagement.h"
#include "Entity/Container/Asura_Container.h"
#include "FacialAnimation/Asura_FacialAnimation_Face.h"
#include "FacialAnimation/Asura_FacialAnimation_FaceAnimation.h"
#include "SpecialFX/Pfx/Asura_PFX_Enums.h"
#include "SpecialFX/Pfx/Asura_PFX_System.h"
// data: 0x01A45380
void (__cdecl *Asura_Core::s_pfnRequestQuit)() = NULL;
// data: 0x01A45384
int Asura_Core::s_iExitCode = 0;










































































































































































































































// match: 0x00C90890
static void DoCompilerSettingsTests()
{


    ASURA_ASSERT(sizeof(Asura_UnicodeChar) == 2, "Incorrect size of wide characters - for GCC add -fshort-wchar to your compiler options.");
    ASURA_ASSERT(wcslen(L"1234") == 4, "incorrect version of wcslen");

    ASURA_ASSERT(sizeof(char) == 1, "basic type size is incompatible with Asura");
    ASURA_ASSERT(sizeof(u_char) == 1, "basic type size is incompatible with Asura");
    ASURA_ASSERT(sizeof(short) == 2, "basic type size is incompatible with Asura");
    ASURA_ASSERT(sizeof(u_short) == 2, "basic type size is incompatible with Asura");
    ASURA_ASSERT(sizeof(int) == 4, "basic type size is incompatible with Asura");
    ASURA_ASSERT(sizeof(u_int) == 4, "basic type size is incompatible with Asura");
    ASURA_ASSERT(sizeof(float) == 4, "basic type size is incompatible with Asura");
}


// match: 0x00C90580
void Asura_Core::EarlyInitialise()
{



    Asura_Resource_System::Initialise();






    Asura_CommandConsole::EarlyInitialise();

    Asura_CommandConsole::AddCmd(L"Asserts.Enable", AsuraAssert_ConsoleCmd_EnableAsserts);


    Asura_CommandConsole::AddCmd(L"Memory.DumpMallocInfo", Asura_Core::ConsoleCmd_DumpMallocInfo);
    Asura_CommandConsole::AddCmd(L"Memory.DumpMallocSummary", Asura_Core::ConsoleCmd_DumpMallocSummary);


    Asura_Resource_System::CreateCommandConsoleCommands();

    Asura_Task_System::Initialise();



    Asura_DebugOverlay::Initialise();



    Asura_Timers::Initialise();


    Asura_Profiling_System::Initialise();


    Asura_FileAccess::Initialise();

    Asura_HashedFilename_System::Initialise();












    Asura_HashedLocalisedText::Initialise();










    Asura_Core::Platform_EarlyInitialise();
    Asura_Core::PlatformProject_EarlyInitialise();

    Asura_Render::Initialise();
    Asura_Camera::SetToDefaults();

    Asura_Random::Initialise();


    Asura_ControlManager::Initialise();


    Asura_Blueprint_System::Initialise();


    Asura_Input::Initialise();




    Asura_Environment_System::Initialise();
    Asura_Module_System::Initialise();




    Asura_Material_System::Initialise();
    Asura_Texture_Management::Initialise();
    Asura_TiledTextureManagement::Initialise();
    Asura_Font_System::Initialise();







    Asura_MaterialResponse_System::Initialise();

    Asura_Visibility_System::Initialise();






    Asura_DeferredShading::Initialise();
    Asura_LightShaft_System::Initialise();
    Asura_AmbientOcclusion::Initialise();





    Asura_FacialAnimation_System::Initialise();



    Asura_DLC_System::Initialise();



    Asura_NetDebug::Initialise();


    Asura_FMV::Initialise();

    Asura_EntityClass_Registry::Initialise();





}
// match: 0x00C90740
void Asura_Core::LateInitialise()
{


    Asura_Core::Platform_LateInitialise();
    Asura_Core::PlatformProject_LateInitialise();


    Asura_Primitive_Render::Initialise();



    Asura_CommandConsole::LateInitialise();



    Asura_FlyCam::Initialise();




    Asura_DebugText::Initialise();


    Asura_VideoToTexture_System::Initialise();

    Asura_GUIMenu_System::Initialise();

    Asura_TextureAnimation_System::Initialise();





    Asura_Animation_System::Initialise();
    Asura_CompoundAnimation_System::Initialise();









    Asura_GI_Solution::Initialise();

    Asura_Photon_System::Initialise();





    Asura_Blackboard_System::Initialise();

    Asura_Audio_Systems_Manager::Initialise();

    Asura_AI_Navigation_System::Initialise();

    Axon_System::Initialise();

    Asura_SpecialFX_System::Initialise();
    Asura_StaticCorona_System::Initialise();






    Asura_Container_System::Initialise();


    Asura_Event_System::Initialise();


    Asura_ClassifiedList_System::Initialise();

    Asura_Entity_System::Initialise();
    Asura_StaticMessage_System::Initialise();

    Asura_FMVSubtitles::Initialise();

    Asura_Cutscene_System::Initialise();


















    Asura_Carpet_MeshManager::Initialise();








    Asura_FSFX_System::Initialise();












    Asura_Attractor_System::Initialise();



















    Asura_Physics_System::Initialise();


    Asura_CollisionFX_System::Initialise();


    Asura_Shadow_System::Initialise();









    DoCompilerSettingsTests();


    Asura_Teleport_System::Initialise();







    Asura_Animation_IK_Template_System::Initialise();



    Asura_NetLinkManager::Initialise();



    Asura_Lobby_System::AddConsoleCmdsAndVars();



    Asura_Leaderboard_System::AddConsoleCmdsAndVars();















    Asura_Shake_System::Initialise();






    Asura_LOS::Initialise();


    Asura_MainLoop::Initialise();





















    Asura_VolumeTexture_System::Platform_Initialise();









}
// match: 0x00C90C20
void Asura_Core::Shutdown()
{




    Asura_Render::EarlyShutdown();


    Asura_Texture_Streaming_System::EarlyShutdown();

















    Asura_MainLoop::Shutdown();


    Asura_LOS::Shutdown();






    Asura_Shake_System::Shutdown();



    Asura_NetDebug::Shutdown();







    Asura_NetLinkManager::Shutdown();







    Asura_Teleport_System::Shutdown();

































    Asura_LightShaft_System::Shutdown();
    Asura_DeferredShading::Shutdown();
    Asura_AmbientOcclusion::Shutdown();





    Asura_Shadow_System::Shutdown();

    Asura_GUIMenu_System::Shutdown();

    Asura_VideoToTexture_System::Shutdown();



    Asura_DebugVariableSystem::CloseDisplayDVS();


    Asura_ControlManager::Shutdown();


    Asura_HashedLocalisedText::Shutdown();






    Asura_Timers::Shutdown();

    Asura_Cutscene_System::Shutdown();

    Asura_FMVSubtitles::Shutdown();

    Asura_StaticCorona_System::Shutdown();

    Asura_Entity_System::Shutdown();

    Asura_EntityClass_Registry::Shutdown();


    Asura_ClassifiedList_System::Shutdown();



    Asura_Container_System::Shutdown();


    Asura_Event_System::Shutdown();


    Asura_CollisionFX_System::Shutdown();


    Asura_SpecialFX_System::Shutdown();

    Asura_FMV::Shutdown();


    Asura_DLC_System::Shutdown();



    Asura_FacialAnimation_System::Shutdown();


    Axon_System::Shutdown();

    Asura_Blackboard_System::Shutdown();

    Asura_Blueprint_System::Shutdown();

    Asura_AI_Navigation_System::Shutdown();

    Asura_StaticMessage_System::Shutdown();

    Asura_GI_Solution::Shutdown();
    Asura_Photon_System::Shutdown();

    Asura_Audio_Systems_Manager::Shutdown();













    Asura_CompoundAnimation_System::Shutdown();
    Asura_Animation_System::Shutdown();





    Asura_TextureAnimation_System::Shutdown();
    Asura_TiledTextureManagement::Shutdown();


    Asura_CommandConsole::Shutdown();


    Asura_MaterialResponse_System::Shutdown();

    Asura_Texture_Management::Shutdown();
    Asura_Material_System::Shutdown();


    Asura_Input::Shutdown();







    Asura_Environment_System::Shutdown();
    Asura_Module_System::Shutdown();

    Asura_Font_System::Shutdown();
    Asura_LocalisedText::Shutdown();














    Asura_HashedFilename_System::Shutdown();

    Asura_FileAccess::Shutdown();

    Asura_DebugText::Shutdown();



    Asura_FlyCam::Shutdown();















    Asura_VolumeTexture_System::Platform_Shutdown();










    Asura_Carpet_MeshManager::Shutdown();



    Asura_FSFX_System::Shutdown();











    Asura_Attractor_System::Shutdown();














    Asura_Visibility_System::Shutdown();



    Asura_Render::LateShutdown();

    Asura_Core::PlatformShutdown();













    Asura_Physics_System::Shutdown();



    Asura_DebugOverlay::Shutdown();



    Asura_Primitive_Render::Shutdown();


    Asura_Task_System::Shutdown();


    Asura_Animation_IK_Template_System::Shutdown();



    Asura_Resource_System::Shutdown();



















}
// match: 0x00C90E70
void Asura_Core::Reset()
{




















    Asura_GUIMenu_FMV_System::Reset();




    Asura_GUIMenu_System::ResetRenderTargets();





    Asura_Render::Reset();

    Asura_Task_System::Reset();








    Asura_CommandConsole::Reset();



    Asura_DebugText::Reset();






    Asura_Core::PlatformReset();



    Asura_Entity_System::Reset();




    Asura_DebugWaypointTrigger_Messages::Reset();


    Asura_VideoToTexture_System::Reset();









    Asura_FacialAnimation_System::Reset();




    Asura_Container_System::Reset();


    Asura_Event_System::Reset();


    Asura_NetMsg_System::Reset();



    Asura_NetDebug::Reset();


    Asura_AI_Navigation_System::Reset();

    Asura_StaticMessage_System::Reset();




    Asura_Environment_System::Reset();


    Asura_Cutscene_System::Reset();

    Asura_CompoundAnimation_System::Reset();
    Asura_Animation_System::Reset();



    Asura_Module_System::Reset();

    Asura_StaticCorona_System::Reset();

    Asura_TextureAnimation_System::Reset();
    Asura_TiledTextureManagement::Reset();

    Asura_MaterialResponse_System::Reset(false);

    Asura_Texture_Management::Reset();
    Asura_Material_System::Reset();
    Asura_Timers::Reset();


    Asura_CollisionFX_System::Reset();


    Asura_SpecialFX_System::Reset();


    Asura_Shake_System::Reset();







    Asura_GUIMenu_System::Reset();

    Asura_Audio_Systems_Manager::Reset();





    Asura_GI_Solution::Reset();
    Asura_Photon_System::Reset();










    Asura_Carpet_MeshManager::Reset();



    Asura_FSFX_System::Reset();











    Asura_Attractor_System::Reset();









    Axon_System::Reset();



















    Asura_Physics_System::Reset();

    Asura_Visibility_System::Reset();

    Asura_Shadow_System::Reset();


    Asura_ControlManager::Reset();


    Asura_LightShaft_System::Reset();
    Asura_DeferredShading::Reset();
    Asura_AmbientOcclusion::Reset();





    Asura_Teleport_System::Reset();



    Asura_DebugOverlay::Reset();



    Asura_Primitive_Render::Reset();








    Asura_DLC_System::ResetAssetData();








    Asura_VolumeTexture_System::Platform_Reset();





}
// match: 0x00C91030
void Asura_Core::RequestQuit()
{
    if (s_pfnRequestQuit != NULL)
    {
        s_pfnRequestQuit();
    }
    else
    {
        ASURA_ASSERT(false, "Request quit called but has not been set. Must first call Asura_Core::SetRequestQuitFunction in project code.");
    }
}

// match: 0x00C910F0
bool Asura_Core::ConsoleCmd_DumpMallocInfo(bool bHelp)
{
    if (bHelp)
    {
        Asura_CommandConsole::Printf(L"Dumps ALL of the current memory-allocations to \"Logfiles\\MallocInfo.txt\".");
        return true;
    }
    else
    {
        Asura_MemoryManagement_System::DumpMallocInfo(NULL, NULL, 0x49D);
        return true;
    }
}
// match: 0x00C91170
bool Asura_Core::ConsoleCmd_DumpMallocSummary(bool bHelp)
{
    if (bHelp)
    {
        Asura_CommandConsole::Printf(L"Dumps a summary of memory-allocations to  \"Logfiles\\MallocSummary.txt\".");
        return true;
    }
    else
    {
        Asura_MemoryManagement_System::DumpMallocSummary(NULL, NULL);
        return true;
    }
}
