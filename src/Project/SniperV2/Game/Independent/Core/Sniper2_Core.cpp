#include "Animation/Asura_Animation.h"
#include "Animation/Asura_Animation_System.h"
#include "Blueprint/Asura_Blueprint.h"
#include "Blueprint/Asura_Blueprint_System.h"
#include "Camera/Asura_Camera.h"
#include "ChunkSystem/Asura_Chunk_Loaders.h"
#include "Collections/Asura_Collection_LinkedList.h"
#include "Collections/Deprecated/Asura_LinkList.h"
#include "Core/Asura_Any_Type.h"
#include "Core/Asura_Callback.h"
#include "Core/Asura_Core.h"
#include "Core/Asura_Encrypt.h"
#include "Core/Asura_FunctionSequencer.h"
#include "Core/Asura_LocalisedText.h"
#include "Core/Asura_LOS.h"
#include "Core/Asura_MainLoop.h"
#include "Core/Asura_MaterialResponse_System.h"
#include "Core/Asura_Maths.h"
#include "Core/Asura_MemoryManagement.h"
#include "Core/Asura_Multithread.h"
#include "Core/Asura_SortAndSearch.h"
#include "Core/Asura_String.h"
#include "Core/Asura_Timers.h"
#include "Core/Resources/Asura_Resource_System.h"
#include "Cutscene/Asura_Cutscene_Event.h"
#include "Entity/Asura_Entity_Property.h"
#include "Entity/Asura_Entity_System.h"
#include "Entity/PhysicalObject/Asura_Dynamic_Extents.h"
#include "Entity/Triggers/Asura_ClientEntity_LookAtTrigger.h"
#include "FileAccess/Asura_AsyncLoader.h"
#include "FileAccess/Asura_FileAccess.h"
#include "FMV/Asura_FMV.h"
#include "FSFX/Asura_FSFX_Component.h"
#include "FSFX/Asura_FSFX_System.h"
#include "GUIMenu/Asura_GUIMenu_MessageBoxes.h"
#include "GUIMenu/Asura_GUIMenu_System.h"
#include "Input/Asura_Input.h"
#include "Interface/Asura_CommandConsole.h"
#include "Network/Asura_DLC_System.h"
#include "Network/Asura_NetLinkManager.h"
#include "Network/Asura_NetMsg.h"
#include "Network/Asura_Network.h"
#include "Network/Online/Asura_Lobby.h"
#include "Physics/Asura_Physics.h"
#include "Rendering/Asura_Primitive_Render.h"
#include "Rendering/Asura_Render.h"
#include "Shakes/Asura_Shake_System.h"
#include "Sound/Asura_Audio_System.h"
#include "Sound/Asura_Audio_Systems_Manager.h"
#include "SpecialFX/Pfx/Asura_PFX_System.h"
#include "Network/Steamworks/Asura_PC_Steamworks.h"
#include "Network/Steamworks/Asura_PC_SteamworksServer.h"
#include "Core/Axon_Project_System.h"
#include "Knowledge/SenseTypes/Sniper2_Sense_Vision_Actor.h"
#include "Actor/Vertebrates/Sniper2_Vertebrate_AnimationHandler.h"
#include "Animation/Sniper2_Animation_BodyRig.h"
#include "Attractors/Sniper2_Attractors_System.h"
#include "Camera/Sniper2_Actor_Camera.h"
#include "Camera/Sniper2_Bullet_Camera.h"
#include "ChunkSystem/Sniper2_Chunk_Loaders.h"
#include "Core/Profile/Sniper2_PlayerProfile.h"
#include "Core/Profile/Sniper2_PlayerProfile_Game.h"
#include "Core/Sniper2_Core.h"
#include "Core/Sniper2_Game.h"
#include "Core/Sniper2_Game_Core.h"
#include "Core/Sniper2_MapRotation.h"
#include "Core/Sniper2_Settings.h"
#include "DLC/DLC_Assets/Sniper2_Asset_MetaData_Level.h"
#include "Entity/Affectors/Sniper2_ClientEntity_Affector_Wind.h"
#include "Entity/Damage/Sniper2_EntityDamage_RequestVictim.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ClientEntity_Actor.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ServerEntity_Actor.h"
#include "Entity/PhysicalObject/Sniper2_ClientEntity_PhysicalObject.h"
#include "Entity/PhysicalObject/Sniper2_Dynamic_Extents.h"
#include "Entity/Sniper2_Entity_Property.h"
#include "FrontEnd/InGame/Sniper2_FrontEnd_InGame_GameOver.h"
#include "FrontEnd/InGame/Sniper2_FrontEnd_InGame_MissionComplete.h"
#include "FrontEnd/InGame/Sniper2_FrontEnd_InGame_Pause.h"
#include "FrontEnd/Options/Sniper2_FrontEnd_Options.h"
#include "FrontEnd/Options/Sniper2_FrontEnd_Options_Audio.h"
#include "FrontEnd/Options/Sniper2_FrontEnd_Options_ControlLayout.h"
#include "FrontEnd/Options/Sniper2_FrontEnd_Options_Controls.h"
#include "FrontEnd/Options/Sniper2_FrontEnd_Options_Display.h"
#include "FrontEnd/Options/Sniper2_FrontEnd_Options_Game.h"
#include "FrontEnd/SinglePlayer/Sniper2_FrontEnd_SinglePlayer_Campaign.h"
#include "FrontEnd/SinglePlayer/Sniper2_FrontEnd_SinglePlayer_Challenge.h"
#include "FrontEnd/SinglePlayer/Sniper2_FrontEnd_SinglePlayer_Difficulty.h"
#include "FrontEnd/SinglePlayer/Sniper2_FrontEnd_SinglePlayer_Mission_Select.h"
#include "FrontEnd/Sniper2_DevelopmentFrontEnd.h"
#include "FrontEnd/Sniper2_FrontEnd.h"
#include "FrontEnd/Sniper2_FrontEnd_3DMenuHandler.h"
#include "FrontEnd/Sniper2_FrontEnd_CareerStats.h"
#include "FrontEnd/Sniper2_FrontEnd_Coop.h"
#include "FrontEnd/Sniper2_FrontEnd_CreatingGame.h"
#include "FrontEnd/Sniper2_FrontEnd_HashIDs.h"
#include "FrontEnd/Sniper2_FrontEnd_InGame.h"
#include "FrontEnd/Sniper2_FrontEnd_LeaderBoards.h"
#include "FrontEnd/Sniper2_FrontEnd_Lobby.h"
#include "FrontEnd/Sniper2_FrontEnd_Main.h"
#include "FrontEnd/Sniper2_Frontend_MainMenu.h"
#include "FrontEnd/Sniper2_Frontend_Multiplayer.h"
#include "FrontEnd/Sniper2_FrontEnd_NetworkError.h"
#include "FrontEnd/Sniper2_FrontEnd_Preferences.h"
#include "FrontEnd/Sniper2_FrontEnd_Results.h"
#include "FrontEnd/Sniper2_FrontEnd_SearchingGame.h"
#include "FrontEnd/Sniper2_FrontEnd_Start.h"
#include "GUIMenu/Sniper2_GUIMenu_MessageBox_Confirm.h"
#include "Inventory/Items/Weapons/Sniper2_InventoryWeapon_RangedWeapon.h"
#include "Inventory/Items/Weapons/Sniper2_RangedWeapon_ClientEffectsHandler.h"
#include "LoadAndSave/PlayerProfile/Sniper2_PlayerProfileLoadAndSave.h"
#include "Multiplayer/Sniper2_Multiplayer_Game.h"
#include "Multiplayer/Sniper2_Multiplayer_GameMessageSystem.h"
#include "Network/Sniper2_Client.h"
#include "Network/Sniper2_Message_Compression.h"
#include "Network/Sniper2_Player.h"
#include "Network/Sniper2_Server.h"
#include "Network/Sniper2_Stats.h"
#include "Rendering/Sniper2_Font_System.h"
#include "Rewards/Sniper2_Rewards_System.h"
#include "SpecialFX/Sniper2_SkinEffect.h"
#include "Entity/Container/Sniper2_ClientEntity_Container.h"
#include "Entity/Sniper2_Entity_Classification.h"
#include "Entity/Sniper2_Messages.h"
#include "Core/Asura_TextureManagement.h"
#include "Rendering/Sniper2_Primitive_Render.h"















enum STARTUP_STATE {
    STARTUP_STATE_BEGIN = 0,
    STARTUP_STATE_QUEUE_COMMON_LOAD_1 = 1,
    STARTUP_STATE_WAITING_FOR_COMMON_LOAD_1 = 2,
    STARTUP_STATE_START_LOADING_LEGAL_SCREEN = 3,
    STARTUP_STATE_WAITING_FOR_LEGAL_SCREEN_LOAD = 4,
    STARTUP_STATE_QUEUE_COMMON_LOAD_2 = 5,
    STARTUP_STATE_WAITING_FOR_COMMON_LOAD_2 = 6,
    STARTUP_STATE_QUEUE_FRONT_END_LOAD = 7,
    STARTUP_STATE_WAITING_FOR_FRONT_END_LOAD = 8,
    STARTUP_STATE_WAITING_FOR_REWARDS_SYSTEM_INIT = 9,
    STARTUP_STATE_WAITING_FOR_MIN_LEGAL_SCREEN_TIME = 10,
    STARTUP_STATE_END = 11
};

// data: 0x019D6F00
static const char *const szASURA_AUDIO_STREAMING_META_FILENAME = "Sounds\\StreamingSounds.ssm";
// data: 0x019D6F0C
static const float fSNIPER2_MAX_TIME_UPDATING_OCCLUSIONS = 1.0f / 3000.0f;
// data: 0x019D6F10
static const float fSNIPER2_MAX_FRAMERATE = 30.0f;
// data: 0x01E62950
bool Sniper2_Core::s_bReadyToQuit = false;
// data: 0x01E62954
SNIPER2_GAMESTATE_ID Sniper2_Core::s_eGameState = SNIPER2_GAMESTATE_STARTUP;
// data: 0x01E62958
SNIPER2_GAMESTATE_ID Sniper2_Core::s_ePendingGameState = SNIPER2_GAMESTATE_STARTUP;
// data: 0x01A33B8C
static float dbg_fEntityOcclusionFactor = 0.5f;
// data: 0x01A33B90
static float dbg_fEnvOcclusionFactor = 0.5f;
// data: 0x01E6295C
static STARTUP_STATE g_eStartupLoadState = STARTUP_STATE_BEGIN;
// data: 0x01E62960
static char *g_pcStartupFMVBfr = NULL;
// data: 0x01E62964
static unsigned int g_uStartup505FMVSize = 0;
// data: 0x01E62968
static unsigned int g_uStartupRebFMVSize = 0;
// data: 0x01A33B94
static float g_fStartupMaxFramerateBackup = -1.0f;
// data: 0x01A33B98
static int g_iStartupRebFMVHandle = -1;
// data: 0x01E6296C
static bool g_bStartup505FMVStarted = false;
// data: 0x01E6296D
static bool g_bStartup505FMVFinished = false;
// data: 0x01E6296E
static bool g_bStartupRebFMVDataIsReady = false;
// data: 0x01E6296F
static bool g_bStartupRebFMVStarted = false;
// data: 0x01E62970
static bool g_bStartupRebFMVFinished = false;
// data: 0x01E62971
static bool g_bStartupBegunLoad = false;
// data: 0x01E62972
static bool g_bStartupLegalScreenIsLoaded = false;
// data: 0x01E62973
static bool g_bStartupReadyToDisplayLegalScreen = false;
// data: 0x01E62974
bool Sniper2_Core::s_bDisplayESRBNotices = false;
// data: 0x01E62975
bool Sniper2_Core::s_bInitialiseLobby = false;
// data: 0x01E62976
bool Sniper2_Core::s_bForbidLeavingVoid = false;
// data: 0x01E62977
bool Sniper2_Core::s_bIsToFrontEndFromInGame = false;
// data: 0x01E62978
float Sniper2_Core::s_fNetLinkRetryTimer = 0.0f;
// data: 0x01E6297C
DEDICATED_LOBBY_STATE Sniper2_Core::s_eDedicatedLobbyState = DEDICATED_LOBBY_IDLE;
// data: 0x01E62980
Asura_FSFX_Handler *Sniper2_Core::s_pxFSFXHandler = NULL;
// data: 0x01E62984
unsigned int Sniper2_Core::s_uFrameNumCheck = 0;
// data: 0x01E62988
float Sniper2_Core::s_fPadRemovalTimer = 0.0f;
// data: 0x019D6F14
const float Sniper2_Core::s_fMaxPadRemovalTime = 1.0f;














// data: 0x01E629B4
static float g_fStartupLegalScreenOpenTime = LargeFloat;

// data: 0x01E629B8
static Asura_CameraData::HDRSettings g_xCachedHDRSettingsFromBP;






























// match: 0x014E57C0
void Sniper2_Core::EarlyInitialise()
{
    SetProjectSpecificChunkParser(Sniper2_ChunkLoading_System::ParseChunk);






    Asura_NetMsg_System::SetPlayerEntityClassForProject(SNIPER2_ENTITYCLASS_PLAYER);


    Sniper2_Core::Platform_EarlyInitialise();

    Sniper2_Core::InitialiseLanguage();

    Asura_GUIMenu_System::DisableLoadGenericAudioDataDuringInitialisation();


    Sniper2_Container_RegisterProjectContainerTypeOverides();

    Asura_AsyncLoader::Initialise(false);

    Asura_PFX_System::SetClearTemplatesOnReset(false);





    Asura_ChunkLoading_System::SetFileLoadCallbacks(Sniper2_Core::BeginFileLoadCallback, Sniper2_Core::EndFileLoadCallback);









    Asura_Texture_Management::LoadAsuraFileUsingResetGroup("fonts\\dfont.asr", 1u);


    Asura_CommandConsole::AddVar(L"Sniper2.DisplayESRBNotices", &Sniper2_Core::s_bDisplayESRBNotices);
}






// match: 0x014E63B0
static bool Sniper2_ShouldUseDirectSound3DAlternative(const unsigned int uGuid)
{
    if (uGuid != ASURA_GUID_UNREGISTERED) {

        return Sniper2_Game_Core::IsLocalPlayer(uGuid) == 0;
    }

    return false;
}
// match: 0x014E6420
static float Sniper2_GetEntityOcclusionFactor(const Asura_LOS_OutputData *pxLoSData)
{
    float fOcclusionFactor = 0.0f;
    if (pxLoSData != NULL) {


        const Asura_MaterialResponse *const pxMaterial = Asura_MaterialResponse_System::GetMaterialByHashID(pxLoSData->m_uMaterialResponseHashID, true);

        if (pxMaterial != NULL) {

            unsigned int uSurfaceTypeHash = pxMaterial->GetSurfaceTypeHash();


            const Asura_Blueprint *const pxSurfaceTypeBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(0xAC705D67, uSurfaceTypeHash);
            if (pxSurfaceTypeBlueprint != NULL) {

                fOcclusionFactor = pxSurfaceTypeBlueprint->GetParameterAsFloat(0x5535BB6E, 0.0f);
            }
        }
    }
    return fOcclusionFactor;
}
// match: 0x014E6570
static float Sniper2_GetEnvOcclusionFactor(const Asura_LOS_OutputData *pxLoSData)
{
    float fOcclusionFactor = 0.0f;
    if (pxLoSData != NULL) {


        const Asura_MaterialResponse *const pxMaterial = Asura_MaterialResponse_System::GetMaterialByHashID(pxLoSData->m_uMaterialResponseHashID, true);

        if (pxMaterial != NULL) {

            unsigned int uSurfaceTypeHash = pxMaterial->GetSurfaceTypeHash();


            const Asura_Blueprint *const pxSurfaceTypeBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(0xAC705D67, uSurfaceTypeHash);
            if (pxSurfaceTypeBlueprint != NULL) {

                fOcclusionFactor = pxSurfaceTypeBlueprint->GetParameterAsFloat(0x5535BB6E, 0.0f);
            }
        }
    }
    return fOcclusionFactor;
}

// match: 0x014E5950
void Sniper2_Core::LateInitialise()
{

    Asura_Property_Interface::SetProjectGetCallback(Asura_Callback_Void_4Arg<bool, const unsigned int, const unsigned int, Asura_Any_Type &, const Asura_Any_Type &>(Sniper2_GetEntityProperty));
    Asura_Animation::SetProjectAltSoundCallback(Asura_Callback_Void_1Arg<bool, const unsigned int>(Sniper2_ShouldUseDirectSound3DAlternative));
    Asura_Cutscene_Event_TimeScale::SetProjectTimeScaleCallback(Asura_Callback_Void_1Arg<void, const float>(Sniper2_Game_Core::SetCutsceneTimeScale));

    CustomiseMainLoop();

    Platform_LateInitialise();

    Asura_Entity_System::SetApplyRadialForceMessageFunction(Sniper2_EntityDamage_RequestRadial::ApplyEngineRadialForce);










    Asura_UnitTest_RunAllTests();


    Asura_Dynamic_Extents::SetExtentsHandler(Sniper2_Dynamic_Extents::GetCollisionObject);


    Sniper2_Attractors_System::Initialise();



    Asura_Shake_System::SetCameraIndexCallback(GetCameraIndex);
    Asura_Shake_System::SetIsLocalPlayerCallback(Sniper2_Game_Core::IsLocalPlayer);
    Asura_Shake_System::SetCullShakeCallback(CullCameraShakeCallback);




    for (unsigned int u = 0; u < ASURA_MSG_END_OF_ENGINE_MESSAGES; ++u) {

        const char *szDesc;
        Asura_Network::GetMsgIDDesc(u, &szDesc);
        Asura_String xString(szDesc);

        ASURA_ASSERTF(!xString.Contains("["), "failed to get description for message ID %u\nA programmer needs to add it to Asura_Network::GetMsgIDDesc()", u);
    }
    for (unsigned int u = ASURA_MSG_PROJECT_SPECIFIC + 1; u < SNIPER2_MSG_ID_MAX; ++u) {

        const char *szDesc;
        Asura_Network::GetMsgIDDesc(u, &szDesc);
        Asura_String xString(szDesc);

        ASURA_ASSERTF(!xString.Contains("["), "failed to get description for message ID %u\nA programmer needs to add it to Asura_Network::Project_GetMsgIDDesc()", u);
    }


    Asura_Audio_System::SetEntityOcclusionFactorCallback(Sniper2_GetEntityOcclusionFactor);
    Asura_Audio_System::SetEnvironmentOcclusionFactorCallback(Sniper2_GetEnvOcclusionFactor);
    Asura_Audio_System::SetOcclusionCPUTimePerFrame(fSNIPER2_MAX_TIME_UPDATING_OCCLUSIONS);

    Asura_CommandConsole::AddCmd(L"Core.Quit", ConsoleCmd_QuitToFrontend);
    Asura_CommandConsole::AddCmd(L"Core.OnQuitPressed", ConsoleCmd_OnQuitToFrontEndPressed);
    Asura_CommandConsole::AddCmd(L"Core.Restart", ConsoleCmd_Restart);
    Asura_CommandConsole::AddCmd(L"Core.StartGame", ConsoleCmd_StartGame);
    Asura_CommandConsole::AddCmd(L"Core.OnRestartPressed", ConsoleCmd_OnRestartPressed);
    Asura_CommandConsole::AddCmd(L"Core.OnQuitApplicationPressed", ConsoleCmd_OnQuitApplicationPressed);

    unsigned char ucTEAKey[16] = { 0xAB, 0x63, 0xCB, 0x80, 0xEB, 0xE7, 0x63, 0xCB, 0x20, 0xDB, 0x55, 0x6C, 0xE9, 0x36, 0xA1, 0xDD };
    Asura_Encrypt::TEA_SetKey((const char *)ucTEAKey, 16);

    AddConsoleCmdsAndVars();


    Sniper2_FrontEnd_Multiplayer::AddCommands();
    Sniper2_FrontEnd_Multiplayer::AddVariables();


    Sniper2_FrontEnd_MainMenu::AddConsoleCmdsAndVars();

    Sniper2_Multiplayer_Game::AddConsoleCmdsAndVars();






    Sniper2_Multiplayer_GameMessageSystem::AddConsoleCmdsAndVars();






    Sniper2_Stats::AddConsoleCmdsAndVars();

    Sniper2_ClientEntity_Affector_Wind::AddVars();

    Sniper2_ClientEntity_PhysicalObject::CreateConsoleVars();

    Sniper2_ClientEntity_Actor::CreateConsoleVars();





    Asura_Primitive_Render::SetActive(true);

    Asura_Primitive_Render::RegisterCategory("DEBUG", true);
    Asura_Primitive_Render::RegisterCategory(szSNIPER2_PRIMITIVE_RENDER_ANIMATIONEVENT, false);


    Asura_Primitive_Render::EnableCategory(Asura_GetHashID("DEBUG"), true);


    Asura_Primitive_Render::UseDefaultRenderParams();



    Sniper2_SkinEffect::Initialise();






















    ASURA_ASSERT(SNIPER_SKIN_SLOT_NUMSLOTS == ASURA_ANIMATION_SKIN_COUNT, "Number of Body Parts inconsistent. SNIPER_SKIN_SLOT_NUMSLOTS must equal ASURA_ANIMATION_SKIN_COUNT.");


    Asura_Property_Interface::SetProjectEnumerateCallback(Asura_Callback_Void_2Arg<void, const unsigned int, Asura_Ent_Prop_Enumerator &>(Sniper2_Property_Interface::EnumerateProperties));


    Sniper2_Rewards_System::Initialise();



    s_pxFSFXHandler = Asura_FSFX_System::AddHandler(999);
    ASURA_ASSERT(s_pxFSFXHandler, "Failed to create FSFX handler");


























    Asura_ClientEntity_LookAtTrigger::SetGetCanTriggerCallback(GetCanLookAtTriggerTrigger);





}
// match: 0x014E6780
void Sniper2_Core::BeginFileLoadCallback(const char *szFilename)
{

}


// match: 0x014E67B0
void Sniper2_Core::EndFileLoadCallback(bool bSuccess)
{

}


// match: 0x014E67E0
void Sniper2_Core::CustomiseMainLoop()
{
    Asura_FunctionSequencer &xUpdateSequence = Asura_MainLoop::GetUpdateSequence();
    Asura_FunctionSequencer &xRenderSequence = Asura_MainLoop::GetRenderSequence();


    xRenderSequence.SetFunctionEnabled(0x9AC55336, false);
    xRenderSequence.SetFunctionEnabled(0x081DF5E8, false);



    xRenderSequence.MoveAfter(0x2E047520, 0x8654D812);


    xRenderSequence.MoveAfter(0x55547C30, 0x8654D812);


    const unsigned int uSetHDREarlyHash = 0x65BBD566;
    const unsigned int uSetHDRLateHash = 0xFB68BA03;

    Asura_Callback_UserData<void, bool> xHDRCallback;
    xHDRCallback.SetCallback(SetHDR, false);
    xUpdateSequence.AddHead(uSetHDREarlyHash, xHDRCallback, "xHDRCallback", "Set HDR (early)", 0);
    xHDRCallback.SetCallback(SetHDR, true);
    xRenderSequence.AddHead(uSetHDRLateHash, xHDRCallback, "xHDRCallback", "Set HDR (late)", 0);
}
// match: 0x014E6AA0
void Sniper2_Core::Reset()
{
    if (Asura_AsyncLoader::IsLoading()) {
        Asura_AsyncLoader::Abort();
        while (Asura_AsyncLoader::IsLoading()) {

            Asura_AsyncLoader::Update();
        }
    }

    Asura_AsyncLoader::Finish();

    Asura_Core::Reset();


    Sniper2_ServerEntity_Actor::ResetBVH();

    if (Sniper2_Core::s_pxFSFXHandler != NULL) {

        Sniper2_Core::s_pxFSFXHandler->ResetAllTemplates();
    }
}




// match: 0x014E6B80
void Sniper2_Core::Shutdown()
{

    if (Sniper2_FrontEnd_Lobby::IsInitialised()) {

        Sniper2_FrontEnd_Lobby::Shutdown(false);
    }

    if (Asura_Lobby_System::IsInitialised()) {

        Asura_Lobby_System::Shutdown();
    }


    Sniper2_SkinEffect::Shutdown();


    Sniper2_Attractors_System::Shutdown();


    Sniper2_Core::ShutdownNetwork();

    Asura_AsyncLoader::Shutdown();






    Sniper2_Compression::Shutdown();

    Sniper2_Asset_MetaData_Level::Shutdown();






    Asura_Resource_System::DestroyResourceBank(uASURA_RESOURCE_BANK_HASH_COMMON);
    Asura_Resource_System::DestroyResourceBank(uASURA_RESOURCE_BANK_HASH_FRONTEND);


    Sniper2_PlayerProfileLoadAndSave::Shutdown();


    Asura_FSFX_System::RemoveHandler(Sniper2_Core::s_pxFSFXHandler);
    Sniper2_Core::s_pxFSFXHandler = NULL;


}
// match: 0x014E6CA0
bool Sniper2_Core::ConsoleCmd_OnQuitToFrontEndPressed(bool bHelp)
{
    if (!bHelp) {

        if (!Sniper2_Game_Core::IsProcessingPlayerRequest()) {

            Sniper2_GUIMenu_MessageBox_Confirm::GetInstance().OpenConfirmExecute(Sniper2_Core::QuitToFrontEnd, NULL, Asura_GUIMenu_MessageBox::BUTTON_YESNO, false);
            if (Sniper2_Settings::IsSinglePlayer()) {

                Sniper2_GUIMenu_MessageBox_Confirm::GetInstance().SetConfirmationText(0x4ADB4B8A);
            }
        }
        return true;
    }
    return true;
}


// match: 0x014E6E50
bool Sniper2_Core::ConsoleCmd_OnQuitApplicationPressed(bool bHelp)
{
    if (!bHelp) {
        Sniper2_GUIMenu_MessageBox_Confirm::GetInstance().OpenConfirmExecute(Sniper2_Core::RequestQuit, NULL, Asura_GUIMenu_MessageBox::BUTTON_YESNO, false);
        return true;
    }
    return true;
}

// match: 0x014E6F50
void Sniper2_Core::QuitToFrontEnd()
{


    if (!Sniper2_Settings::GetIsUsingGameFrontEnd()) {

        Sniper2_Core::RequestState(SNIPER2_GAMESTATE_FRONT_END_DEVELOPMENT);

        return;
    }




    Sniper2_Core::RequestState(SNIPER2_GAMESTATE_FRONT_END);


}




// match: 0x014E7000
bool Sniper2_Core::ConsoleCmd_QuitToFrontend(bool bHelp)
{
    if (!bHelp) {

        Sniper2_Core::QuitToFrontEnd();
    }
    return true;
}
// match: 0x014E7060
bool Sniper2_Core::ConsoleCmd_OnRestartPressed(bool bHelp)
{
    if (!bHelp) {

        if (Sniper2_PlayerProfileLoadAndSave::Platform_GetHasCheckpointSave() || Sniper2_FrontEnd_InGame::IsPauseMenuOpen(false)) {


            Sniper2_GUIMenu_MessageBox_Confirm::GetInstance().OpenConfirmExecute(Sniper2_Core::RestartLevel, NULL, Asura_GUIMenu_MessageBox::BUTTON_YESNO, false);
            Sniper2_GUIMenu_MessageBox_Confirm::GetInstance().SetConfirmationText(0xCECA478F);

        } else {


            Sniper2_Core::RestartLevel();
        }
    }
    return true;
}
// match: 0x014E7110
void Sniper2_Core::RestartLevel()
{
    Sniper2_Game_Core::SendActionQueryMessage(SNIPER2_GAMESTATE_ACTION_RESTART_LEVEL);
}
// match: 0x014E7160
bool Sniper2_Core::ConsoleCmd_Restart(bool bHelp)
{
    if (!bHelp) {
        Sniper2_Core::RestartLevel();
    }
    return true;
}

// match: 0x014E71C0
bool Sniper2_Core::ConsoleCmd_StartGame(const char *szLevelName, bool bInterrogate, bool bHelp)
{
    if (bHelp)
    {
        Asura_CommandConsole::Printf(L"Starts a single player game from the front end, using the given level name");
    }
    else
    {
        if (!bInterrogate)
        {
            if (Sniper2_Core::s_eGameState == SNIPER2_GAMESTATE_FRONT_END)
            {
                Asura_String xFullLevelName;
                xFullLevelName = Sniper2_Core::GetLevelDir();
                xFullLevelName += szLevelName;
                xFullLevelName += Sniper2_Core::GetLevelExt();
                Sniper2_Settings::SetLevelName(xFullLevelName.GetString());
                Sniper2_Settings::SetIsServer(true);

                Sniper2_Core::RequestState(SNIPER2_GAMESTATE_IN_GAME);
            }
        }
    }
    return true;
}





























// match: 0x014E73D0
void Sniper2_Core::InitialiseNetwork()
{

    if (Asura_Network::IsNetworkInitialised()) {

        ASURA_ASSERT(false, "Network already initialised");
        Asura_Network::Shutdown();
    }


    const bool bServer = Sniper2_Settings::GetIsServer();
    const bool bExternalNetwork = Sniper2_Settings::GetExternalNetworkActive();
    const unsigned int uNumLocalPlayers = Sniper2_Settings::GetNumberOfLocalPlayers();
    const unsigned int uMaxPlayers = bExternalNetwork ? Sniper2_Settings::GetMaxNetPlayers() : uNumLocalPlayers;
    const unsigned int uMaxMachines = bExternalNetwork ? Sniper2_Settings::GetMaxNetPlayers() : 1;
    const char *szAddress = bServer ? NULL : Sniper2_Settings::GetAddressToConnectTo();


    Asura_NetMsg_System::AllowLODUpdates(true);
    Asura_NetMsg_System::SetUseLODUpdates(true);



    Asura_Network::Initialise(bExternalNetwork, bServer, bServer ? Sniper2_Server::MessageHandler : NULL, Sniper2_Client::MessageHandler, uNumLocalPlayers, uMaxPlayers, uMaxMachines, szAddress);


    Sniper2_Compression::SetDefaultPositionCompression();

    if (bServer) {

        Asura_Network::SetClientCreateMessagesSentFunction(Sniper2_Server::ClientCreateMessagesSent);
    }




}
// match: 0x014E7740
void Sniper2_Core::ShutdownNetwork()
{
    if (Asura_Network::IsNetworkInitialised()) {
        Asura_Network::Shutdown();
    }
}





// match: 0x014E77A0
// stop: relocation CRC: ucIgnore scopes 17, 30 vs 16, 29 (+1 before L983, +0 $LN); CheckForStateChange matches same switch so +1 is in 886..918; +0 $LN rules out empty if/else; remastered has L1209 in 897..904
bool Sniper2_Core::MainLoop()
{



    Sniper2_Core::CheckForStateChange();





    Sniper2_Core::Platform_Update();








    if (s_eGameState != SNIPER2_GAMESTATE_STARTUP && (s_eGameState != SNIPER2_GAMESTATE_FRONT_END || Sniper2_FrontEnd::IsLoading()) && (s_eGameState != SNIPER2_GAMESTATE_IN_GAME || !Sniper2_Game::IsInGame())) {





        Asura_Audio_Systems_Manager::Update(0x81);

    }


    Asura_NetLinkManager::Update();


    switch (s_eGameState) {
    case SNIPER2_GAMESTATE_STARTUP: {


        Sniper2_Core::ExecuteState_Startup();
        break; }
    case SNIPER2_GAMESTATE_DEDICATEDLOBBY: {


















        Sniper2_Core::ExecuteState_DedicatedLobby();
        break; }
    case SNIPER2_GAMESTATE_IN_GAME: {




        Sniper2_Core::ExecuteState_InGame();
        break; }
    case SNIPER2_GAMESTATE_ROTATING: {



        Sniper2_Core::ExecuteState_Rotating();
        break; }
    case SNIPER2_GAMESTATE_SHUTTING_DOWN: {



        Sniper2_Core::ExecuteState_ShuttingDown();
        break; }
    case SNIPER2_GAMESTATE_FRONT_END_DEVELOPMENT: {





        Sniper2_Core::ExecuteState_DevelopmentFrontEnd();
        break; }
    case SNIPER2_GAMESTATE_FRONT_END: {




        Sniper2_Core::ExecuteState_FrontEnd();
        break; }
    default: {


        ASURA_ASSERT(false, "unhandled game state"); }
    }







    Asura_Timers::HandlePrimaryTimer();










    if (!Asura_NetLinkManager::IsConnected(ASURA_NETLINK_FULL) && s_eGameState != SNIPER2_GAMESTATE_STARTUP) {

        ASURA_ASSERT(Asura_Timers::GetFrameNumber() - s_uFrameNumCheck == 1, "");
    }
    s_uFrameNumCheck = Asura_Timers::GetFrameNumber();































    Sniper2_Core::CheckAndUpdateControllerConnection();

    return !s_bReadyToQuit;
}


// match: 0x014E7A60
void Sniper2_Core::CheckAndUpdateControllerConnection()
{
    if (Sniper2_FrontEnd::GetHasPassedThroughMainMenu() && !Sniper2_Core::Platform_IsControllerActive()) {

        Sniper2_Core::s_fPadRemovalTimer = Asura_Timers::GetFrameTime() + Sniper2_Core::s_fPadRemovalTimer;

        if (Sniper2_Core::s_fPadRemovalTimer >= Sniper2_Core::s_fMaxPadRemovalTime) Sniper2_Core::s_fPadRemovalTimer = Sniper2_Core::s_fMaxPadRemovalTime;

    } else {

        Sniper2_Core::s_fPadRemovalTimer = 0.0f;
    }
}
// match: 0x014E7B60
void Sniper2_Core::CheckForStateChange()
{
    if (s_ePendingGameState == s_eGameState) {

        return;
    }


    switch (s_eGameState) {
    case SNIPER2_GAMESTATE_STARTUP: {


        Sniper2_Core::ExitState_Startup();
        break; }
    case SNIPER2_GAMESTATE_DEDICATEDLOBBY: {


















        Sniper2_Core::ExitState_DedicatedLobby();
        break; }
    case SNIPER2_GAMESTATE_IN_GAME: {




        Sniper2_Core::ExitState_InGame();
        break; }
    case SNIPER2_GAMESTATE_ROTATING: {



        Sniper2_Core::ExitState_Rotating();
        break; }
    case SNIPER2_GAMESTATE_FRONT_END_DEVELOPMENT: {




        Sniper2_Core::ExitState_DevelopmentFrontEnd();
        break; }
    case SNIPER2_GAMESTATE_FRONT_END: {




        Sniper2_Core::ExitState_FrontEnd();
        break; }
    default: {



        ASURA_ASSERT(false, "unhandled Sniper2_Core state"); }
    }



    switch (s_ePendingGameState) {
    case SNIPER2_GAMESTATE_STARTUP: {




        ASURA_ASSERT(false, "Invalid pending game state");
        break; }
    case SNIPER2_GAMESTATE_DEDICATEDLOBBY: {


















        Sniper2_Core::EnterState_DedicatedLobby();
        break; }
    case SNIPER2_GAMESTATE_IN_GAME: {




        Sniper2_Core::EnterState_InGame();
        break; }
    case SNIPER2_GAMESTATE_ROTATING: {



        Sniper2_Core::EnterState_Rotating();
        break; }
    case SNIPER2_GAMESTATE_SHUTTING_DOWN: {



        Sniper2_Core::EnterState_ShuttingDown();
        break; }
    case SNIPER2_GAMESTATE_FRONT_END_DEVELOPMENT: {





        Sniper2_Core::EnterState_DevelopmentFrontEnd();
        break; }
    case SNIPER2_GAMESTATE_FRONT_END: {




        Sniper2_Core::EnterState_FrontEnd();
        break; }
    default: {



        ASURA_ASSERT(false, "unhandled Sniper2_Core state"); }
    }



    s_eGameState = s_ePendingGameState;
}








// match: 0x014E7DF0
void Sniper2_Core::ExecuteState_Startup()
{


























    if (!Sniper2_Core::s_bForbidLeavingVoid) {


        if (Asura_PC_Steamworks::IsInUse()) {



            Sniper2_Core::RequestState(SNIPER2_GAMESTATE_DEDICATEDLOBBY);















        }
    }
}
// match: 0x014E7E60
void Sniper2_Core::ExitState_Startup()
{
    Sniper2_Core::Startup_CommonFileDependentInitialise();
}
// match: 0x014E7EB0
void Sniper2_Core::Startup_StartFMVsOrLegalScreenAsNecessary()
{

























































































}





// match: 0x014E7EE0
bool Sniper2_Core::Startup_Has505FMVBeenPreloaded()
{


    return g_bStartup505FMVStarted;
}

// match: 0x014E7F20
void Sniper2_Core::Startup_ThreadFunc_PrebufferRebFMV(const void *__formal)
{
    if (g_iStartupRebFMVHandle != -1) {

        Asura_FileAccess::ReadData(g_iStartupRebFMVHandle, g_pcStartupFMVBfr + g_uStartup505FMVSize, g_uStartupRebFMVSize, false);
        Asura_FileAccess::Close(g_iStartupRebFMVHandle, NULL, false);
        g_iStartupRebFMVHandle = -1;
    }
    g_bStartupRebFMVDataIsReady = true;
}

// match: 0x014E7FD0
void Sniper2_Core::Startup_ThreadFunc_LoadLegalScreen(const void *__formal)
{
    Asura_AsyncLoader::SetLoadingScreen("GUIMenu\\Legal.gui", 0x3C00F9CA, false);
    g_bStartupLegalScreenIsLoaded = true;
}
// match: 0x014E8030
// stop: relocation CRC: ucIgnore scopes 41, 51, 64 vs 38, 48, 61 (+3 before L1647, +0 $LN); +0 $LN on switch/RTC labels rules out empty if (+3/+1) and else (+2/+1); 3 bare scopes across 8 client-stripped gaps (remastered differs in 8 places before L1647)
bool Sniper2_Core::Startup_Update()
{
    do {




        switch (g_eStartupLoadState) {
        case STARTUP_STATE_BEGIN: {





            Asura_AsyncLoader::SetAutoFinish(false);
            Asura_AsyncLoader::SetUserReadyToContinue(false);



            g_fStartupMaxFramerateBackup = Asura_Timers::GetMaxFrameRate();
            Asura_Timers::SetMaxFrameRate(fSNIPER2_MAX_FRAMERATE);





            g_bStartup505FMVStarted = true;
            g_bStartup505FMVFinished = true;
            g_bStartupRebFMVDataIsReady = true;
            g_bStartupRebFMVStarted = true;
            g_bStartupRebFMVFinished = true;































            g_eStartupLoadState = STARTUP_STATE_QUEUE_COMMON_LOAD_1;
            break; }
        case STARTUP_STATE_QUEUE_COMMON_LOAD_1: {














            Asura_AsyncLoader::Reset();

            Asura_AsyncLoader::AddFile(szASURA_AUDIO_STREAMING_META_FILENAME);
            Asura_AsyncLoader::AddFile("Sounds\\GmSnd.asr");
            Asura_AsyncLoader::AddFile(Asura_GUIMenu_System::GetGenericAudioDataPath());
            Asura_AsyncLoader::AddFile("GUIMenu\\GUIMenuCommon.asr");

            const char *aszTextFiles[] = { "Menu\\Menu", "Network\\Network", "Objectives\\Objectives" };
            const char *szLangCharCode = Asura_LocalisedText::GetTwoCharCodeForCurLang();
            char szPath[64];
            for (unsigned int u = 0; u < 3; ++u) {

                Asura_PrintfToBfr(szPath, "Text\\%s_%s.asr", 64, true, aszTextFiles[u], szLangCharCode);
                Asura_AsyncLoader::AddFile(szPath);
            }

            Platform_Startup_AddFilesToLoad();
            Asura_AsyncLoader::AddCallback(Asura_Callback_Void<void>(Sniper2_Font_System::Initialise));






            Asura_AsyncLoader::SetLoadProgressWillBeRequired(false);

            Asura_AsyncLoader::BeginLoad(uASURA_RESOURCE_BANK_HASH_COMMON, szASURA_RESOURCE_BANK_NAME_COMMON, uASURA_TEXTURE_RESETTABLE_GROUP_COMMON);
            g_bStartupBegunLoad = true;

            g_eStartupLoadState = STARTUP_STATE_WAITING_FOR_COMMON_LOAD_1;

            break;
        }
        case STARTUP_STATE_WAITING_FOR_COMMON_LOAD_1: {


            if (!Asura_AsyncLoader::IsLoading()) {



                Asura_AsyncLoader::SetLoadProgressWillBeRequired(true);

                g_eStartupLoadState = STARTUP_STATE_START_LOADING_LEGAL_SCREEN;
            }

            break; }
        case STARTUP_STATE_START_LOADING_LEGAL_SCREEN: {



            Asura_AsyncLoader::Reset();






            g_bStartupLegalScreenIsLoaded = true;
            g_bStartupReadyToDisplayLegalScreen = true;
            g_eStartupLoadState = STARTUP_STATE_QUEUE_COMMON_LOAD_2;













            break; }
        case STARTUP_STATE_WAITING_FOR_LEGAL_SCREEN_LOAD: {



            if (g_bStartupLegalScreenIsLoaded) {


                Asura_AsyncLoader::SetLoadingScreenEnabled(false);

                g_eStartupLoadState = STARTUP_STATE_QUEUE_COMMON_LOAD_2;
            }

            break; }
        case STARTUP_STATE_QUEUE_COMMON_LOAD_2: {




            Asura_AsyncLoader::AddFile("Misc\\Common.asr");

            Asura_AsyncLoader::AddCallback(Asura_Callback_Void<void>(Asura_DLC_System::LoadDLCMetaData));


            Asura_AsyncLoader::BeginLoad(uASURA_RESOURCE_BANK_HASH_COMMON, szASURA_RESOURCE_BANK_NAME_COMMON, uASURA_TEXTURE_RESETTABLE_GROUP_COMMON);
            g_bStartupReadyToDisplayLegalScreen = true;

            g_eStartupLoadState = STARTUP_STATE_WAITING_FOR_COMMON_LOAD_2;
            break; }
        case STARTUP_STATE_WAITING_FOR_COMMON_LOAD_2: {



            if (!Asura_AsyncLoader::IsLoading()) {




                Asura_MaterialResponse_System::SetGlobalResetPointHit();

                g_eStartupLoadState = STARTUP_STATE_QUEUE_FRONT_END_LOAD;
            }
            break; }
        case STARTUP_STATE_QUEUE_FRONT_END_LOAD: {



            Asura_AsyncLoader::Reset();







            Asura_AsyncLoader::SetUserReadyToContinue(true);




            g_eStartupLoadState = STARTUP_STATE_WAITING_FOR_FRONT_END_LOAD;
            break; }
        case STARTUP_STATE_WAITING_FOR_FRONT_END_LOAD: {



            if (!Asura_AsyncLoader::IsLoading()) {

                g_eStartupLoadState = STARTUP_STATE_WAITING_FOR_REWARDS_SYSTEM_INIT;
            }
            break; }
        case STARTUP_STATE_WAITING_FOR_REWARDS_SYSTEM_INIT: {




            if (Platform_IsRewardSystemReady()) {

                g_eStartupLoadState = STARTUP_STATE_WAITING_FOR_MIN_LEGAL_SCREEN_TIME;
            }
            break; }
        case STARTUP_STATE_WAITING_FOR_MIN_LEGAL_SCREEN_TIME: {








            if (Asura_AsyncLoader::IsComplete()) {


                Asura_AsyncLoader::Finish();


                ASURA_ASSERT(g_fStartupMaxFramerateBackup >= 0.0f, "");
                Asura_Timers::SetMaxFrameRate(g_fStartupMaxFramerateBackup);




                ASURA_ASSERT(!g_pcStartupFMVBfr, "");

                g_eStartupLoadState = STARTUP_STATE_END;

            } else {


                Asura_AsyncLoader::SetUserReadyToContinue(true);
            }

            break; }
        default: {




            ASURA_ASSERT(false, "Invalid startup load state"); }
        }



        Startup_StartFMVsOrLegalScreenAsNecessary();

        if (!Asura_AsyncLoader::IsComplete()) {

            Asura_AsyncLoader::Update();
        }

        if (!g_bStartupRebFMVFinished) {

            Asura_FMV::NonBlocking_Update(NULL);
            Asura_FMV::NonBlocking_Render();

        } else if (Asura_AsyncLoader::IsLoadingScreenEnabled()) {

            Asura_Render::BeginFrame();
            Asura_AsyncLoader::Render();
            Asura_Render::EndFrame();

        } else if (!Asura_AsyncLoader::IsComplete()) {





            Asura_Thread_System::DelayCurrentThread(0.025f, true);
        }

    } while (!g_bStartupRebFMVFinished);

    return g_eStartupLoadState == STARTUP_STATE_END;
}

// match: 0x014E87C0
void Sniper2_Core::Startup_CommonFileDependentInitialise()
{









    Sniper2_FrontEnd_Options_Controls::AddVariables();
    Sniper2_FrontEnd_Options_Controls::AddCommands();

    Sniper2_Settings::GetPlayerProfile().SetLocalToDefaults();
    Sniper2_PlayerProfileLoadAndSave::Initialise(&Sniper2_Settings::GetPlayerProfile());
    Sniper2_Settings::GetPlayerProfile().SetAutosaveOn(true);


    Sniper2_FrontEnd_Lobby::AddConsoleCmdsAndVars();


    Sniper2_Compression::Initialise();

    Sniper2_Asset_MetaData_Level::ClassifyLevels();

    Sniper2_Core::GetHDRSettingsFromBP();
}






// match: 0x014E88F0
void Sniper2_Core::EnterState_DevelopmentFrontEnd()
{
    Sniper2_Core::MemoryCheckpoint(2u);

    Sniper2_Settings::SetIsUsingGameFrontEnd(false);
    Sniper2_DevelopmentFrontEnd::Initialise();
}


// match: 0x014E8990
void Sniper2_Core::ExecuteState_DevelopmentFrontEnd()
{

    if (!Asura_AsyncLoader::IsInactive()) {

        Asura_AsyncLoader::Update();


        if (Asura_AsyncLoader::IsComplete()) {

            Asura_AsyncLoader::Finish();
            Sniper2_Core::RequestState(SNIPER2_GAMESTATE_FRONT_END);
        }


        return;
    }

    Sniper2_DevelopmentFrontEnd::Update();

    if (Sniper2_DevelopmentFrontEnd::IsSetupComplete()) {

        if (Sniper2_DevelopmentFrontEnd::IsQuitRequested()) {

            Sniper2_Core::RequestState(SNIPER2_GAMESTATE_SHUTTING_DOWN);

            return;
        }
















        if (Sniper2_DevelopmentFrontEnd::IsUserFrontEndRequested()) {



            Sniper2_FrontEnd::StartAsyncLoad(true, false);

            return;
        }
        Sniper2_Core::RequestState(SNIPER2_GAMESTATE_IN_GAME);


    }
}



// match: 0x014E8B70
void Sniper2_Core::ExitState_DevelopmentFrontEnd()
{
    Sniper2_DevelopmentFrontEnd::Shutdown();
}





// match: 0x014E8BC0
void Sniper2_Core::EnterState_FrontEnd()
{
    Sniper2_Core::MemoryCheckpoint(3u);

    Sniper2_Settings::SetIsUsingGameFrontEnd(true);
    Sniper2_Settings::SetIsServer(true);
    Sniper2_Settings::SetExternalNetworkActive(false);

    Sniper2_FrontEnd::Initialise();
}


// match: 0x014E8C80
void Sniper2_Core::ExecuteState_FrontEnd()
{
















    Sniper2_PlayerProfileLoadAndSave::Update();

    Sniper2_FrontEnd::Update();
}


// match: 0x014E8CD0
void Sniper2_Core::ExitState_FrontEnd()
{
    Sniper2_FrontEnd::Shutdown();
}





























































































// match: 0x014E8D20
void Sniper2_Core::EnterState_DedicatedLobby()
{
    Asura_CommandConsole::Printf("Entering Dedicated Lobby");
    if (!Sniper2_Core::GetGamestate())
    {

        Sniper2_Core::s_eDedicatedLobbyState = DEDICATED_LOBBY_INIT_NETLINK;
        Asura_NetLinkManager::Connect(0);
    }
    else if (!Asura_Lobby_System::GetState())
    {

        Sniper2_Core::s_eDedicatedLobbyState = DEDICATED_LOBBY_RECREATE_GAMELOBBY;
    }
    else
    {

        if (Sniper2_FrontEnd_Lobby::IsInitialised())
        {
            Sniper2_FrontEnd_Lobby::SetupForReturnToLobby();

            Sniper2_MapRotation::RotateMap();
            Sniper2_FrontEnd_Lobby::ResetCountdownTimer();
        }
        else
        {
            Sniper2_Core::s_bInitialiseLobby = true;
        }

        Sniper2_Core::s_eDedicatedLobbyState = DEDICATED_LOBBY_GAMELOBBY;
    }
}


// match: 0x014E8E70
void Sniper2_Core::ExecuteState_DedicatedLobby()
{
    if (s_bInitialiseLobby) {

        if (Asura_Lobby_System::GetState() == ASURA_LOBBY_STATE_PRE_GAME) {

            Sniper2_FrontEnd_Lobby::Initialise();
            s_bInitialiseLobby = false;
        }
        return;
    }


    Asura_Network::Update();


    Asura_CommandConsole::Update();


    if (Asura_Network::IsNetworkInitialised()) {

        Asura_Network::EndOfFrameUpdate();
    }


    switch (s_eDedicatedLobbyState) {
    case DEDICATED_LOBBY_INIT_NETLINK: {


        if (Asura_NetLinkManager::IsDisconnected()) {


            s_fNetLinkRetryTimer += Asura_Timers::GetFrameTime();
            if (s_fNetLinkRetryTimer >= 30.0f) {

                Asura_NetLinkManager::Connect(0);
                s_fNetLinkRetryTimer = 0.0f;
            }
        }
        else if (Asura_NetLinkManager::IsConnected(ASURA_NETLINK_FULL)) {

            Asura_Lobby_System::SetIsHostingDedicatedServer(true);


            Sniper2_FrontEnd_Lobby::Initialise();


            Sniper2_FrontEnd_Lobby::Dedicated_CreateLobby();


            if (!Asura_PC_SteamworksServer::IsServerRunning()) {

                Asura_CommandConsole::Printf("Failed to create server, auto quit in 10 seconds.");
                Sleep(10000);
                s_eDedicatedLobbyState = DEDICATED_LOBBY_QUITTING;

            } else {


                s_eDedicatedLobbyState = DEDICATED_LOBBY_GAMELOBBY;
            }
        }

        break; }
    case DEDICATED_LOBBY_GAMELOBBY: {



        if (Sniper2_FrontEnd_Lobby::Update()) {

            if (Sniper2_FrontEnd_Lobby::IsQuitRequested()) {



                s_eDedicatedLobbyState = DEDICATED_LOBBY_RECREATE_GAMELOBBY;

            } else {


                RequestState(SNIPER2_GAMESTATE_IN_GAME);
            }
        }
        else if (Asura_Lobby_System::GetState() == ASURA_LOBBY_STATE_INVALID) {


            s_eDedicatedLobbyState = DEDICATED_LOBBY_RECREATE_GAMELOBBY;
        }

        break; }
    case DEDICATED_LOBBY_RECREATE_GAMELOBBY: {



        Sniper2_FrontEnd_Lobby::Shutdown(true);
        if (!Asura_NetLinkManager::IsConnected(ASURA_NETLINK_FULL)) {

            Asura_NetLinkManager::Connect(0);
        }

        s_eDedicatedLobbyState = DEDICATED_LOBBY_INIT_NETLINK;

        break; }
    case DEDICATED_LOBBY_QUITTING: {


        RequestState(SNIPER2_GAMESTATE_SHUTTING_DOWN);

        break; }
    default: {



        ASURA_ASSERT(false, "Shouldnt get here!"); }
    }


}


// match: 0x014E9210
void Sniper2_Core::ExitState_DedicatedLobby()
{
    Sniper2_FrontEnd_Lobby::Shutdown(false);

    Asura_Timers::Reset();

    Sniper2_Core::ForbidLeavingVoidState(true);
}





// match: 0x014E92B0
void Sniper2_Core::EnterState_InGame()
{
    Sniper2_Core::MemoryCheckpoint(0u);



    if (!Asura_Network::IsNetworkInitialised()) {


        Sniper2_Core::InitialiseNetwork();
    }

    Sniper2_Game::Initialise();

    Sniper2_Core::s_bIsToFrontEndFromInGame = true;
}


// match: 0x014E9320
void Sniper2_Core::ExecuteState_InGame()
{
    Sniper2_Game::Update();


    Asura_Primitive_Render::SetRenderParams(1.0f, 0, false);














    if (Asura_Input::CheckKeyStrike(ASURA_KEYID_F1, 0, 0)) {

        Sniper2_Player::SetFlyCamEnabled(false);
        Sniper2_Player::SetFixCamEnabled(false);

        Asura_Primitive_Render::DrawTextScreen(Asura_Vector_2(0.0f, 0.0f), 0xFFFFFFFF, "Normal Camera");

    } else if (Asura_Input::CheckKeyStrike(ASURA_KEYID_F2, 0, 0)) {

        Sniper2_Player::SetFlyCamEnabled(true);
        Sniper2_Player::SetFixCamEnabled(false);

        Asura_Primitive_Render::DrawTextScreen(Asura_Vector_2(0.0f, 0.0f), 0xFFFFFFFF, "FlyCam");

    } else if (Asura_Input::CheckKeyStrike(ASURA_KEYID_F3, 0, 0)) {

        Sniper2_Player::SetFixCamEnabled(true);
        Sniper2_Player::SetFlyCamEnabled(false);

        Asura_Primitive_Render::DrawTextScreen(Asura_Vector_2(0.0f, 0.0f), 0xFFFFFFFF, "FixCam");

    } else if (Asura_Input::CheckKeyStrike(ASURA_KEYID_F4, 0, 0)) {


        if (!Asura_Physics_System::GetDisplayDebugInfo() && !Asura_Entity_System::IsDebugRenderEnabled()) {

            Asura_Physics_System::SetDisplayDebugInfo(true);
            Asura_Entity_System::SetDebugRenderEnabled(false);
            Asura_Primitive_Render::DrawTextScreen(Asura_Vector_2(0.0f, 0.0f), 0xFFFFFFFF, "Physics Render");

        } else if (Asura_Physics_System::GetDisplayDebugInfo()) {

            Asura_Physics_System::SetDisplayDebugInfo(false);
            Asura_Entity_System::SetDebugRenderEnabled(true);
            Asura_Primitive_Render::DrawTextScreen(Asura_Vector_2(0.0f, 0.0f), 0xFFFFFFFF, "Entity Render");

        } else {

            Asura_Physics_System::SetDisplayDebugInfo(false);
            Asura_Entity_System::SetDebugRenderEnabled(false);
            Asura_Primitive_Render::DrawTextScreen(Asura_Vector_2(0.0f, 0.0f), 0xFFFFFFFF, "Physics and Entity Render Off");
        }
    }

    else if (Asura_Input::CheckKeyStrike(ASURA_KEYID_F5, 0, 0)) {

        if (!Asura_Entity_System::IsDebugRenderingCategory(0x4A170686)) {

            Asura_Entity_System::ToggleDebugRenderCategory(0x4A170686);
            Axon_Project_System::SetRenderAll(true);
            Axon_Project_System::SetRenderAnimation(false);
            Asura_Primitive_Render::DrawTextScreen(Asura_Vector_2(0.0f, 0.0f), 0xFFFFFFFF, "AI Actor Render : ON");

        } else if (!Axon_Project_System::GetRenderAnimation()) {

            Axon_Project_System::SetRenderAnimation(true);
            Asura_Primitive_Render::DrawTextScreen(Asura_Vector_2(0.0f, 0.0f), 0xFFFFFFFF, "AI Actor Render : ANIMATION");

        } else {

            Asura_Entity_System::ToggleDebugRenderCategory(0x4A170686);
            Axon_Project_System::SetRenderAll(false);
            Axon_Project_System::SetRenderAnimation(false);
            Asura_Primitive_Render::DrawTextScreen(Asura_Vector_2(0.0f, 0.0f), 0xFFFFFFFF, "AI Actor Render : OFF");
        }
    }










































    else if (Asura_Input::CheckKeyStrike(ASURA_KEYID_F7, 0, 0)) {


        const Sniper2_Player *pxLocalPlayer = Sniper2_Game_Core::GetPlayer();
        if (pxLocalPlayer) {

            if (Asura_Animation_System::GetDebugInfoGuid() != pxLocalPlayer->GetPuppetGuid()) {

                Asura_Animation_System::SetPrintDebugInfoGuid(pxLocalPlayer->GetPuppetGuid());
                Asura_Animation_System::SetPrintFullDebugInfo(false);
                Asura_Primitive_Render::DrawTextScreen(Asura_Vector_2(0.0f, 0.0f), 0xFFFFFFFF, "Player Actor Animation Render : Simple");

            } else if (!Asura_Animation_System::GetPrintFullDebugInfo()) {

                Asura_Animation_System::SetPrintFullDebugInfo(true);
                Asura_Primitive_Render::DrawTextScreen(Asura_Vector_2(0.0f, 0.0f), 0xFFFFFFFF, "Player Actor Animation Render : Detailed");

            } else {

                Asura_Animation_System::SetPrintDebugInfoGuid(ASURA_GUID_UNREGISTERED);
                Asura_Primitive_Render::DrawTextScreen(Asura_Vector_2(0.0f, 0.0f), 0xFFFFFFFF, "Player Actor Animation Render : Off");
            }
        }

    }
    else if (Asura_Input::CheckKeyStrike(ASURA_KEYID_F8, 0, 0)) {


        Asura_Vector_3 xTestDir;
        Asura_Camera::GetForwardVector(xTestDir, false);

        Asura_LOS_InputData xInput(*Asura_Camera::GetPosition(), xTestDir, 0);
        const Asura_LOS_OutputData *pxOutput = Asura_LOS::TestAgainstEverything(&xInput);

        if (pxOutput->m_uHitEntity == Asura_Animation_System::GetDebugInfoGuid()) {

            Asura_Animation_System::SetPrintDebugInfoGuid(ASURA_GUID_UNREGISTERED);
            Asura_Primitive_Render::DrawTextScreen(Asura_Vector_2(0.0f, 0.0f), 0xFFFFFFFF, "Animation Render : OFF");

        } else {

            Asura_Animation_System::SetPrintDebugInfoGuid(pxOutput->m_uHitEntity ? pxOutput->m_uHitEntity : ASURA_GUID_UNREGISTERED);
            Asura_Primitive_Render::DrawTextScreen(Asura_Vector_2(0.0f, 0.0f), 0xFFFFFFFF, "Animation Render : %d", pxOutput->m_uHitEntity);
        }
    }















}


// match: 0x014E9C70
void Sniper2_Core::ExitState_InGame()
{
    Sniper2_Game::Shutdown();
    Sniper2_Core::ShutdownNetwork();
}



// match: 0x014E9CC0
void Sniper2_Core::EnterState_Rotating()
{
}


// match: 0x014E9CF0
void Sniper2_Core::ExecuteState_Rotating()
{
    unsigned int uNextMission;

    uNextMission = 0u;
    if (Sniper2_Settings::IsSinglePlayer()) {

        uNextMission = Sniper2_Settings::GetPlayerProfile().GetGeneralGameSettings().GetSPCampaignCurrentMission();

    } else {

        uNextMission = Sniper2_Settings::GetPlayerProfile().GetGeneralGameSettings().GetCoopCampaignCurrentMission();
    }

    Asura_String xLevelName;
    if (Sniper2_Asset_MetaData_Level::GetEnvironmentFilename(uNextMission, 0, xLevelName, NULL)) {

        if (!xLevelName.IsBlank()) {

            Sniper2_Settings::SetLevelName(xLevelName.GetString());


        } else {

            ASURA_ASSERT(false, "No idea what level I should progress to...");
        }
    }

    Sniper2_Core::RequestState(SNIPER2_GAMESTATE_IN_GAME);
}


// match: 0x014E9F50
void Sniper2_Core::ExitState_Rotating()
{
}





// match: 0x014E9F80
void Sniper2_Core::EnterState_ShuttingDown()
{
}


// match: 0x014E9FB0
void Sniper2_Core::ExecuteState_ShuttingDown()
{
    Sniper2_Core::s_bReadyToQuit = true;
}


// match: 0x014E9FF0
void Sniper2_Core::ExitState_ShuttingDown()
{
}
// match: 0x014EA020
void Sniper2_Core::MemoryCheckpoint(unsigned int uCheckpointID)
{
    Asura_MemoryManagement_System::Checkpoint(uCheckpointID);
}




// match: 0x014EA070
int Sniper2_Core::GetCameraIndex(unsigned int uEntityGuid)
{
    if (Sniper2_Game_Core::IsLocalPlayer(uEntityGuid)) {

        return 0;
    }

    return -1;
}




// match: 0x014EA0D0
bool Sniper2_Core::CullCameraShakeCallback(const Asura_Shake &xShake, int iCameraIndex)
{
    if (Sniper2_Player::IsFlyCamEnabled() || Sniper2_Player::IsFixCamEnabled()) {

        return true;
    }

    return false;
}

// match: 0x014EA1C0
void Sniper2_Core::AddConsoleCmdsAndVars()
{
    Sniper2_Player::AddConsoleCmdsAndVars();
    Sniper2_Settings::AddConsoleCommands();
    Sniper2_Game::AddConsoleCmdsAndVars();
    Sniper2_FrontEnd::AddVariables();
    Sniper2_FrontEnd::AddCommands();
    Sniper2_FrontEnd_Options::AddVariables();
    Sniper2_FrontEnd_Options::AddCommands();
    Sniper2_FrontEnd_Options_Audio::AddVariables();
    Sniper2_FrontEnd_Options_Audio::AddCommands();
    Sniper2_FrontEnd_Options_ControlLayout::AddVariables();
    Sniper2_FrontEnd_Options_ControlLayout::AddCommands();
    Sniper2_FrontEnd_Options_Display::AddVariables();
    Sniper2_FrontEnd_Options_Display::AddCommands();
    Sniper2_FrontEnd_Options_Game::AddVariables();
    Sniper2_FrontEnd_Options_Game::AddCommands();

    Sniper2_FrontEnd_SinglePlayer_Campaign::AddCommands();
    Sniper2_FrontEnd_SinglePlayer_Campaign::AddVariables();
    Sniper2_FrontEnd_SinglePlayer_Challenge::AddCommands();
    Sniper2_FrontEnd_SinglePlayer_Challenge::AddVariables();
    Sniper2_FrontEnd_SinglePlayer_Difficulty::AddCommands();
    Sniper2_FrontEnd_SinglePlayer_Difficulty::AddVariables();
    Sniper2_FrontEnd_SinglePlayer_Mission_Select::AddCommands();
    Sniper2_FrontEnd_SinglePlayer_Mission_Select::AddVariables();
    Sniper2_FrontEnd_InGame_GameOver::AddCommands();
    Sniper2_FrontEnd_InGame_GameOver::AddVariables();
    Sniper2_FrontEnd_InGame_MissionComplete::AddCommands();
    Sniper2_FrontEnd_InGame_MissionComplete::AddVariables();
    Sniper2_FrontEnd_InGame_Pause::AddCommands();
    Sniper2_FrontEnd_InGame_Pause::AddVariables();
    Sniper2_FrontEnd_3DMenuHandler::AddCommands();

    Sniper2_FrontEnd_Start::AddCommands();
    Sniper2_FrontEnd_Main::AddCommands();

    Sniper2_FrontEnd_Coop::AddCommands();
    Sniper2_FrontEnd_CreatingGame::AddCommands();

    Sniper2_FrontEnd_NetworkError::AddCommands();
    Sniper2_FrontEnd_Preferences::AddCommands();
    Sniper2_FrontEnd_Results::AddCommands();
    Sniper2_FrontEnd_SearchingGame::AddCommands();
    Sniper2_FrontEnd_Leaderboards::AddCommands();
    Sniper2_FrontEnd_Leaderboards::AddVariables();
    Sniper2_FrontEnd_CareerStats::AddCommands();
    Sniper2_Game_Core::AddConsoleCommands();
    Sniper2_Vertebrate_AnimationHandler::AddConsoleVariables();
    Sniper2_Sense_Vision_Actor::AddConsoleCmdsAndVars();
    Sniper2_ServerEntity_Actor::AddConsoleCmdsAndVars();
    Sniper2_Animation_BodyRig::AddConsoleCmdsAndVars();
    Sniper2_InventoryWeapon_RangedWeapon::AddConsoleCmdsAndVars();
    Sniper2_RangedWeapon_ClientEffectsHandler::AddConsoleCmdsAndVars();
    Sniper2_Actor_Camera::AddConsoleCmdsAndVars();
    Sniper2_Bullet_Camera::AddConsoleCmdsAndVars();
}


// match: 0x014EA340
bool Sniper2_Core::SetFSFXValue(const unsigned int uFSFXHash, const float fValue, const float fTime)
{


    if (uFSFXHash == 0) {

        return false;

    } else {



















        if (s_pxFSFXHandler) s_pxFSFXHandler->SetValue(uFSFXHash, fValue, fTime);

        return true;
    }




}
// match: 0x014EA3C0
bool Sniper2_Core::ResetFSFXValue(const Asura_Blueprint &xBlueprint, const unsigned int uFSFXParameterHash)
{
    Asura_Value xValue;

    if (uFSFXParameterHash == 0) {

        ASURA_ASSERT(false, "Parameter-hash not filled in when attempting to reset a FSFX.");
        return false;

    } else if (xBlueprint.GetParameterValueByHashID(uFSFXParameterHash, xValue)) {

        const unsigned int uFSFXHash = xValue.GetHashIDValue();

        if (uFSFXHash == 0) {

            return false;

        } else {


            if (s_pxFSFXHandler) s_pxFSFXHandler->ResetValue(uFSFXHash);


            return true;
        }

    } else {

        return false;
    }
}



// match: 0x014EA590
bool Sniper2_Core::SetFSFXValue(const Asura_Blueprint &xBlueprint, const unsigned int uParameterHash, const float fValue, const float fTime)
{
    Asura_Value xValue;

    if (uParameterHash == 0) {

        ASURA_ASSERT(false, "Parameter-hash not filled in when attempting to set a FSFX.");
        return false;

    } else if (xBlueprint.GetParameterValueByHashID(uParameterHash, xValue)) {

        const unsigned int uFSFXHash = xValue.GetHashIDValue();

        return SetFSFXValue(uFSFXHash, fValue, fTime);

    } else {

        return false;
    }
}
// match: 0x014EA730
void Sniper2_Core::SetDoFFSFXFocusDistances(const unsigned int uFSFXHash, const float *pfDistances)
{
    const Asura_FSFX_Template *pxTemplate = Asura_FSFX_System::FindTemplate(uFSFXHash);
    if (pxTemplate == NULL) return;

    Asura_ListElt<Asura_FSFX_Component *> *pxComponentList = pxTemplate->GetComponentList();
    for (Asura_ListElt<Asura_FSFX_Component *> *pxList = pxComponentList; pxList; pxList = pxList->Next()) {

        Asura_FSFX_Component *pxComponent = pxList->Data();
        if (pxComponent->GetType() == Asura_FSFX_Component::FSFX_SM30_DEPTH_OF_FIELD) {

            static_cast<Asura_FSFX_Component_SM30_DepthOfField *>(pxComponent)->SetFocusDistances(pfDistances);
        }
    }
}
// match: 0x014EA800
bool Sniper2_Core::GetCanLookAtTriggerTrigger(int iCameraIndex)
{
    return !Sniper2_Game_Core::IsBulletCamActive() && !Sniper2_Player::IsFixCamEnabled() && !Sniper2_Player::IsFlyCamEnabled();
}

// match: 0x014EA890
void Sniper2_Core::GetHDRSettingsFromBP()
{
    g_xCachedHDRSettingsFromBP.SetToDefaults();

    const Asura_Blueprint *pxBP = Asura_Blueprint_System::GetBlueprintByHashID(0xE3810363, 0x8A2C618B);
    if (pxBP == NULL) {

        return;
    }

    g_xCachedHDRSettingsFromBP.m_xRegion.MinX = pxBP->GetParameterAsFloat(0xA4C6296C, g_xCachedHDRSettingsFromBP.m_xRegion.MinX);
    g_xCachedHDRSettingsFromBP.m_xRegion.MinY = pxBP->GetParameterAsFloat(0xA4C6296D, g_xCachedHDRSettingsFromBP.m_xRegion.MinY);
    g_xCachedHDRSettingsFromBP.m_xRegion.MaxX = pxBP->GetParameterAsFloat(0xA4C66DB8, g_xCachedHDRSettingsFromBP.m_xRegion.MaxX);
    g_xCachedHDRSettingsFromBP.m_xRegion.MaxY = pxBP->GetParameterAsFloat(0xA4C66DB9, g_xCachedHDRSettingsFromBP.m_xRegion.MaxY);
    g_xCachedHDRSettingsFromBP.m_fKeyValue = pxBP->GetParameterAsFloat(0x5C17B09B, g_xCachedHDRSettingsFromBP.m_fKeyValue);
    g_xCachedHDRSettingsFromBP.m_fAdaptationRate = pxBP->GetParameterAsFloat(0x2BEF8E6B, g_xCachedHDRSettingsFromBP.m_fAdaptationRate);
    g_xCachedHDRSettingsFromBP.m_fMinLuminance = pxBP->GetParameterAsFloat(0xC37E32DE, g_xCachedHDRSettingsFromBP.m_fMinLuminance);
    g_xCachedHDRSettingsFromBP.m_fMaxLuminance = pxBP->GetParameterAsFloat(0xA737080C, g_xCachedHDRSettingsFromBP.m_fMaxLuminance);
    g_xCachedHDRSettingsFromBP.m_fWhitePoint = pxBP->GetParameterAsFloat(0x2BD2F0FF, g_xCachedHDRSettingsFromBP.m_fWhitePoint);
    g_xCachedHDRSettingsFromBP.m_fBlackPoint = pxBP->GetParameterAsFloat(0xBAC822E9, g_xCachedHDRSettingsFromBP.m_fBlackPoint);
    g_xCachedHDRSettingsFromBP.m_fFixedLuminance = pxBP->GetParameterAsFloat(0xD484F9FC, g_xCachedHDRSettingsFromBP.m_fFixedLuminance);
    g_xCachedHDRSettingsFromBP.m_bDynamicExposure = pxBP->GetParameterAsBool(0x875EF34E, g_xCachedHDRSettingsFromBP.m_bDynamicExposure);
    g_xCachedHDRSettingsFromBP.m_bBloomEnabled = pxBP->GetParameterAsBool(0xEF51155E, g_xCachedHDRSettingsFromBP.m_bBloomEnabled);
    g_xCachedHDRSettingsFromBP.m_fBloomCutoff = pxBP->GetParameterAsFloat(0x911D2A30, g_xCachedHDRSettingsFromBP.m_fBloomCutoff);
    g_xCachedHDRSettingsFromBP.m_fBloomStrength = pxBP->GetParameterAsFloat(0x03B509C4, g_xCachedHDRSettingsFromBP.m_fBloomStrength);
    g_xCachedHDRSettingsFromBP.m_fBloomRadius = pxBP->GetParameterAsFloat(0xA994AAD5, g_xCachedHDRSettingsFromBP.m_fBloomRadius);
    g_xCachedHDRSettingsFromBP.m_iBloomBlurPasses = pxBP->GetParameterAsInt(0xF9FF1C69, g_xCachedHDRSettingsFromBP.m_iBloomBlurPasses);
    g_xCachedHDRSettingsFromBP.m_fBloomBlurAlphaBlend = pxBP->GetParameterAsFloat(0xFC63809D, g_xCachedHDRSettingsFromBP.m_fBloomBlurAlphaBlend);
}





// match: 0x014EAB90
void Sniper2_Core::SetHDR(bool bIsPreRender)
{





    Asura_CameraData::HDRSettings xNewHDRSettings;
    Asura_Camera::GetHDRSettings(xNewHDRSettings);

    xNewHDRSettings.m_xRegion.MinX = g_xCachedHDRSettingsFromBP.m_xRegion.MinX;
    xNewHDRSettings.m_xRegion.MinY = g_xCachedHDRSettingsFromBP.m_xRegion.MinY;
    xNewHDRSettings.m_xRegion.MaxX = g_xCachedHDRSettingsFromBP.m_xRegion.MaxX;
    xNewHDRSettings.m_xRegion.MaxY = g_xCachedHDRSettingsFromBP.m_xRegion.MaxY;
    xNewHDRSettings.m_fKeyValue = g_xCachedHDRSettingsFromBP.m_fKeyValue;
    xNewHDRSettings.m_fAdaptationRate = g_xCachedHDRSettingsFromBP.m_fAdaptationRate;
    xNewHDRSettings.m_fMinLuminance = g_xCachedHDRSettingsFromBP.m_fMinLuminance;
    xNewHDRSettings.m_fMaxLuminance = g_xCachedHDRSettingsFromBP.m_fMaxLuminance;
    xNewHDRSettings.m_fWhitePoint = g_xCachedHDRSettingsFromBP.m_fWhitePoint;
    xNewHDRSettings.m_fBlackPoint = g_xCachedHDRSettingsFromBP.m_fBlackPoint;
    xNewHDRSettings.m_fFixedLuminance = g_xCachedHDRSettingsFromBP.m_fFixedLuminance;
    xNewHDRSettings.m_bDynamicExposure = g_xCachedHDRSettingsFromBP.m_bDynamicExposure;

    if (!bIsPreRender) {

        xNewHDRSettings.m_bBloomEnabled = g_xCachedHDRSettingsFromBP.m_bBloomEnabled;
        xNewHDRSettings.m_fBloomCutoff = g_xCachedHDRSettingsFromBP.m_fBloomCutoff;
        xNewHDRSettings.m_fBloomStrength = g_xCachedHDRSettingsFromBP.m_fBloomStrength;
        xNewHDRSettings.m_fBloomRadius = g_xCachedHDRSettingsFromBP.m_fBloomRadius;
        xNewHDRSettings.m_iBloomBlurPasses = g_xCachedHDRSettingsFromBP.m_iBloomBlurPasses;
        xNewHDRSettings.m_fBloomBlurAlphaBlend = g_xCachedHDRSettingsFromBP.m_fBloomBlurAlphaBlend;
    }




    Asura_Camera::SetHDRSettings(xNewHDRSettings);
}


// match: 0x014EAD60
void Sniper2_Core::InitialiseLanguage()
{
    Asura_LocalisedText_Language eLanguage = ASURA_LT_L_AMERICAN;

























    Platform_GetSKU(s_bDisplayESRBNotices);



    eLanguage = Platform_GetLanguage();




    const char *szLanguageCode = Asura_LocalisedText::GetTwoCharCodeForLang(eLanguage);
    if (szLanguageCode != NULL) {
        char szMenuTextFilename[256];

        Asura_PrintfToBfr(szMenuTextFilename, "Text\\Menu\\Menu_%s.%s", 256, true, szLanguageCode, "asr");
        if (!Asura_FileAccess::FileExists(szMenuTextFilename)) {


            eLanguage = ASURA_LT_L_AMERICAN;
        }
    }


    Asura_LocalisedText::Initialise(eLanguage);
}
