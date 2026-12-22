#include "Animation/Asura_Animation.h"
#include "Animation/Asura_Animation_ControllerData.h"
#include "Camera/Asura_Camera.h"
#include "ChunkSystem/Asura_SaveBlock.h"
#include "Collections/Deprecated/Asura_TemplateTree.h"
#include "Core/Asura_FunctionSequencer.h"
#include "Core/Asura_HashedList.h"
#include "Core/Asura_MainLoop.h"
#include "Core/Asura_MaterialResponse_System.h"
#include "Core/Asura_Maths.h"
#include "Core/Asura_SortAndSearch.h"
#include "Core/Asura_String.h"
#include "Core/Asura_Time_System.h"
#include "Core/Asura_Timers.h"
#include "Core/Resources/Asura_Resource_System.h"
#include "Core/Threads/Asura_Task_Array.h"
#include "Cutscene/Asura_FMVSubtitles.h"
#include "Debugging/Asura_CPUProfile_Renderer.h"
#include "Debugging/Asura_DebugText.h"
#include "Entity/Asura_Entity.h"
#include "Entity/Asura_Entity_System.h"
#include "Entity/Locations/Asura_ServerEntity_Node.h"
#include "Entity/Objective/Asura_ClientEntity_Objective.h"
#include "Entity/PhysicalObject/Moves/Asura_Movement_System.h"
#include "FileAccess/Asura_AsyncLoader.h"
#include "GUIMenu/Asura_GUIMenu_MessageBoxes.h"
#include "GUIMenu/Asura_GUIMenu_System.h"
#include "Interface/Asura_CommandConsole.h"
#include "LoadAndSave/Asura_LoadAndSave.h"
#include "Network/Asura_DLC_System.h"
#include "Network/Asura_Message.h"
#include "Network/Asura_Network.h"
#include "Network/Online/Asura_SinglePlayerStats.h"
#include "Rendering/Asura_Colour.h"
#include "Rendering/Asura_Render.h"
#include "Rendering/Asura_RenderStates.h"
#include "Shakes/Asura_Shake_System.h"
#include "Sound/Asura_Dialogue_System.h"
#include "Sound/Asura_Dynamic_Music_System.h"
#include "SpecialFX/Asura_FullScreenSFX_System.h"
#include "SpecialFX/Pfx/Asura_PFX_Group.h"
#include "SpecialFX/Pfx/Asura_PFX_System.h"
#include "Teleport/Asura_Teleport_System.h"
#include "Core/Axon_System.h"
#include "Core/Sniper2_TacticalNavigation.h"
#include "Actor/Sniper2_Actor_HUDHandler.h"
#include "Actor/Sniper2_Actor_HeartRateHandler.h"
#include "Actor/Sniper2_Actor_MoveTestsHandler.h"
#include "Actor/Sniper2_Actor_TaggingSystem.h"
#include "Animation/Sniper2_AnimationEvent_System.h"
#include "Camera/Sniper2_Bullet_Camera.h"
#include "Cheat/Sniper2_Cheat_System.h"
#include "Core/Sniper2_Core.h"
#include "Core/Sniper2_Game.h"
#include "Core/Sniper2_Game_Core.h"
#include "Core/Sniper2_PlayerStats.h"
#include "Core/Sniper2_Settings.h"
#include "DLC/DLC_Assets/Sniper2_Asset_MetaData_Level.h"
#include "Entity/Affectors/Sniper2_ClientEntity_Affector_Wind.h"
#include "Entity/GhostImage/Sniper2_ClientEntity_GhostImage.h"
#include "Entity/Intangible/Squad/Sniper2_ServerEntity_Squad.h"
#include "Entity/Locations/TacticalNode/Sniper2_ServerEntity_TacticalNode.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ClientEntity_Actor.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ServerEntity_Actor.h"
#include "Entity/PhysicalObject/Moves/Sniper2_Actor_Movement_System.h"
#include "Entity/PhysicalObject/Projectile/Sniper2_GenericProjectileData.h"
#include "Entity/PhysicalObject/Sniper2_ServerEntity_PhysicalObject.h"
#include "Entity/PhysicalObject/Vehicle/Sniper2_ClientEntity_Vehicle.h"
#include "Entity/PlayerInfo/Sniper2_ClientEntity_PlayerInfo.h"
#include "Entity/PlayerInfo/Sniper2_PlayerInfo_Stats.h"
#include "Entity/PlayerInfo/Sniper2_ServerEntity_PlayerInfo.h"
#include "Entity/Sniper2_StaticMessage_Classes.h"
#include "FrontEnd/Sniper2_FrontEnd.h"
#include "FrontEnd/Sniper2_FrontEnd_InGame.h"
#include "FrontEnd/Sniper2_Frontend_Multiplayer.h"
#include "GUIMenu/Sniper2_GUIMenu_MessageBox_Confirm.h"
#include "GUIMenu/Sniper2_GUIMenu_MessageBox_Restart.h"
#include "Inventory/Items/Sniper2_InventoryItem_TripMine.h"
#include "Inventory/Items/Weapons/Sniper2_InventoryWeapon_RangedWeapon.h"
#include "Inventory/Items/Weapons/Sniper2_RangedWeapon_ClientEffectsHandler.h"
#include "Inventory/Sniper2_Inventory_Item.h"
#include "LoadAndSave/PlayerProfile/Sniper2_PlayerProfileLoadAndSave.h"
#include "Multiplayer/Sniper2_Multiplayer_Game.h"
#include "Multiplayer/Sniper2_Multiplayer_GameMessageSystem.h"
#include "Network/Sniper2_MessageBuffer.h"
#include "Network/Sniper2_Message_Data.h"
#include "Network/Sniper2_Player.h"
#include "Network/Sniper2_Server.h"
#include "Physics/Sniper2_Collision_Descriptor.h"
#include "Rewards/Sniper2_Rewards_System.h"
#include "SpecialFX/Sniper2_MeshRenderEffect.h"
#include "SpecialFX/Sniper2_SkinEffect.h"
#include "Animation/Asura_Hierarchy_Tween.h"
#include "Entity/Container/Asura_ContainerState.h"



















































// data: 0x01A33DF8
static int g_iGameTimeScaleMultiplier = 100;
// data: 0x01A33DFC
float Sniper2_Game_Core::s_fCutsceneTimeScale = -1.0f;
// data: 0x01A33E00
static unsigned int dbg_uObjectiveAlpha = 48;

// data: 0x01E62AB8
wchar_t Sniper2_Game_Core::s_aswzSubtitles[MAX_DIALOGUE_LENGTH];
// data: 0x01E62EB8
static bool dvs_bRenderStats = false;
// data: 0x01E62EB9
static bool dvs_bRenderScores = false;
// data: 0x01E62EBA
bool Sniper2_Game_Core::s_bInitialised = false;
// data: 0x01E62EBB
bool Sniper2_Game_Core::s_bRequestedLoadCheckpoint = false;
// data: 0x01E62EBC
Sniper2_Game_Core::PLAYER_INIT_STATE Sniper2_Game_Core::s_ePlayerInitState = NOT_STARTED;
// data: 0x01E62EC0
Sniper2_Player *Sniper2_Game_Core::s_pxPlayer = 0;
// data: 0x01E62EC4
bool Sniper2_Game_Core::s_bRequestedSaveCheckpoint = false;
// data: 0x01E62EC5
bool Sniper2_Game_Core::s_bCheckpointSaveExists = false;
// data: 0x01E62EC6
bool Sniper2_Game_Core::s_bShowSubtitles = false;
// data: 0x01E62EC7
bool Sniper2_Game_Core::s_bProcessingPlayerResquest = false;
// data: 0x01E62EC8
float Sniper2_Game_Core::s_fRequestedSaveTimestamp = 0.0f;
// data: 0x01E62ECC
float Sniper2_Game_Core::s_fGameStartTime = 0.0f;
// data: 0x01E62ED0
float Sniper2_Game_Core::s_fGameEndTime = 0.0f;
// data: 0x01E62ED4
float Sniper2_Game_Core::s_fTimeSinceAIIncapacitated = 0.0f;
// data: 0x01E62EFC
Asura_Hashed_List<Sniper2_PlayerInfo_Stats> Sniper2_Game_Core::s_xPlayerInfoStatsList(4);




// match: 0x014F4490
void Sniper2_Game_Core::BeginPlayerInitialisation()
{
    ASURA_OUTPUT_TO_DEBUGGER("Sniper2_Game_Core::BeginPlayerInitialisation() - %S\n", Asura_Time_System::GetCurrentDateAndTimeString(ASURA_DATE_LONG));

    if (!((s_ePlayerInitState == NOT_STARTED && !s_bInitialised) || (s_ePlayerInitState == FINISHED && s_bInitialised))) {

        ASURA_ASSERT(false, "Invalid call");
    }

    if (s_bInitialised) {

        Asura_Entity_System::PostLoadInitialise();
        Axon_System::PostLoadInitialise();

        Asura_Network::SetReadyForMessages(true);
        s_ePlayerInitState = BEGUN;
        return;
    }

    CreatePlayer();

    Sniper2_InventoryWeapon_RangedWeapon::ResetStaticData();

    Sniper2_Rewards_System::HandleEvent(0xD71BB5E, 0);


    s_fTimeSinceAIIncapacitated = 999.0f;

    Sniper2_Server::OnGameCoreInitialise();

    Sniper2_Collision_Descriptor::Initialise();



    Sniper2_RangedWeapon_ClientEffectsHandler::ResetStorage();
    Sniper2_GenericProjectileData::ResetStorage();


    unsigned int uPlayerGuid = 999u;
    unsigned int uPlayerPuppetGuid = 999u;
    if (Sniper2_Settings::GetNumberOfLocalPlayers() > 0) {

        uPlayerGuid = s_pxPlayer->GetGuid();
        uPlayerPuppetGuid = s_pxPlayer->GetPuppetGuid();
    }

    Asura_ClientEntity_Objective::SetObjectiveMarkerVolumeTestPositionCallback(SetObjectiveVolumeTestPosition);

    Sniper2_MeshRenderEffect::Initialise();


    Asura_Entity_System::InitialiseServerEntitiesFromBlueprints();
    Asura_Entity_System::PostLoadInitialise();
    Sniper2_MessageBuffer::Initialise();
    Axon_System::PostLoadInitialise();

    Sniper2_BulletTrail_Manager::Initialise();


    Asura_Teleport_System::RegisterPlayerGuid(0u, uPlayerGuid);
    Asura_Teleport_System::SetProjectTeleportServerEntityFunction(Project_TeleportServerEntity);



    Asura_Movement_System::SetUseDeferredUpdate(true);
    Sniper2_Actor_MoveTestsHandler::Initialise(false);



    if (Sniper2_Settings::IsMultiPlayer()) {

        Sniper2_Multiplayer_Game::Initialise();


    } else {

        Asura_SinglePlayerStats::StartGame();
    }



    Sniper2_Multiplayer_GameMessageSystem::Initialise();










    if (Sniper2_Settings::IsMultiPlayer()) {

        Asura_DLC_System::LoadDLCResources();
    }




    Asura_PFX_Group::Initialise();

    Asura_MaterialResponse_System::SetAlbedoModifierCallback(MaterialResponseAlbedoModifier_Callback);


    Asura_Dialogue_System::SetProjectRenderSubtitles(RenderDialogueSubtitles);


    CustomiseMainLoop(true);

    Asura_ClientEntity_Objective::SetTimerChangeCallback(HandleObjectiveTimerChanges);
    Asura_ClientEntity_Objective::SetObjectiveChangedCallback(HandleObjectiveChanged);

    s_bRequestedLoadCheckpoint = false;
    s_bRequestedSaveCheckpoint = false;

    s_bInitialised = true;

    Asura_Network::SetReadyForMessages(true);
    s_ePlayerInitState = BEGUN;

    s_bCheckpointSaveExists = false;
}
// match: 0x014F49E0
void Sniper2_Game_Core::EndPlayerInitialisation()
{
    ASURA_OUTPUT_TO_DEBUGGER("Sniper2_Game_Core::EndPlayerInitialisation() - %S\n", Asura_Time_System::GetCurrentDateAndTimeString(ASURA_DATE_LONG));

    if (s_ePlayerInitState != BEGUN) {

        ASURA_ASSERT(false, "Invalid call");
    }

    GetPlayer()->SendPlayerConnectedMsg(false);

    s_ePlayerInitState = FINISHED;
}
// match: 0x014F4AD0
bool Sniper2_Game_Core::GetPlayerInitialised()
{
    return s_ePlayerInitState == FINISHED;
}
// match: 0x014F4B10
void Sniper2_Game_Core::Initialise()
{
    g_iGameTimeScaleMultiplier = 100;
    RequestGameTimeScale((float)g_iGameTimeScaleMultiplier * 0.01f, true);


    Asura_Entity_System::PostCreateInitialise();


    Asura_ServerEntity_Node::CreateKDTree();

    Asura_Network::StartGame();
}
// match: 0x014F4BA0
void Sniper2_Game_Core::CustomiseMainLoop(bool bAdd)
{

    {
        Asura_FunctionSequencer &xUpdateSequence = Asura_MainLoop::GetUpdateSequence();


        bAdd ? (xUpdateSequence.AddBefore(0x39674971, Sniper2_Game_Core::UpdatePlayersControlMaps, 0xD607E1BF, "Sniper2_Game_Core::UpdatePlayersControlMaps", "Update Control Maps", 1u), 0) : (xUpdateSequence.Remove(0x39674971), 0);


        bAdd ? (xUpdateSequence.AddBefore(0x36F27FC2, Sniper2_Game_Core::UpdatePlayersEarly, 0xC4FF27A6, "Sniper2_Game_Core::UpdatePlayersEarly", "Update Player Early", 1u), 0) : (xUpdateSequence.Remove(0x36F27FC2), 0);


        bAdd ? (xUpdateSequence.AddBefore(0x105CBE14, Asura_MaterialResponse_System::ResetCurrentOverrideMap, 0xC4FF27A6, "Asura_MaterialResponse_System::ResetCurrentOverrideMap", "Reset Material Override", 1u), 0) : (xUpdateSequence.Remove(0x105CBE14), 0);


        bAdd ? (xUpdateSequence.AddBefore(0xCBFD7AB0, Sniper2_MessageBuffer::Update, 0xC4FF27A6, "Sniper2_MessageBuffer::Update", "Update Message Buffer", 1u), 0) : (xUpdateSequence.Remove(0xCBFD7AB0), 0);


        bAdd ? (xUpdateSequence.AddBefore(0xA5A30618, Sniper2_Game_Core::UpdatePlayers, 0x607292AA, "Sniper2_Game_Core::UpdatePlayers", "Update Player", 1u), 0) : (xUpdateSequence.Remove(0xA5A30618), 0);


        xUpdateSequence.SetDVSEntryReadOnly(0xA5A30618);


        bAdd ? (xUpdateSequence.AddAfter(0xB42A5E06, Sniper2_Game_Core::SetPlayerCameras, 0xA5A30618, "Sniper2_Game_Core::SetPlayerCameras", "Set Player Camera", 70u), 0) : (xUpdateSequence.Remove(0xB42A5E06), 0);


        bAdd ? (xUpdateSequence.AddAfter(0xC243E4F4, Sniper2_BulletTrail_Manager::Update, 0xFFC57530, "Sniper2_BulletTrail_Manager::Update", "Update bullet trails", 70u), 0) : (xUpdateSequence.Remove(0xC243E4F4), 0);


        bAdd ? (xUpdateSequence.AddTail(0xD770CF47, Sniper2_PlayerProfileLoadAndSave::Update, "Sniper2_PlayerProfileLoadAndSave::Update", "Update player profile load/save", 70u), 0) : (xUpdateSequence.Remove(0xD770CF47), 0);



        bAdd ? (xUpdateSequence.AddTail(0x5C33E4D6, Sniper2_Multiplayer_GameMessageSystem::Update, "Sniper2_Multiplayer_GameMessageSystem::Update", "Update MP game msg system", 70u), 0) : (xUpdateSequence.Remove(0x5C33E4D6), 0);



        bAdd ? (xUpdateSequence.AddTail(0x734237F8, Sniper2_Multiplayer_Game::Update, "Sniper2_Multiplayer_Game::Update", "Update MP game", 70u), 0) : (xUpdateSequence.Remove(0x734237F8), 0);






        bAdd ? (xUpdateSequence.AddAfter(0x8F3D2137, Sniper2_Cheat_System::Update, 0xC4FF27A6, "Sniper2_Cheat_System::Update", "Update Cheats", 70u), 0) : (xUpdateSequence.Remove(0x8F3D2137), 0);



        bAdd ? (xUpdateSequence.AddTail(0x461F25CE, Sniper2_Game_Core::UpdateGameTimeScale, "UpdateGameTimeScale", "Update Game Time Scale", 70u), 0) : (xUpdateSequence.Remove(0x461F25CE), 0);


        bAdd ? (xUpdateSequence.AddTail(0x1E22C129, Sniper2_Rewards_System::Update, "Sniper2_Rewards_System::Update", "Update Reward System", 70u), 0) : (xUpdateSequence.Remove(0x1E22C129), 0);


    }

    {
        Asura_FunctionSequencer &xRenderSequence = Asura_MainLoop::GetRenderSequence();


        bAdd ? (xRenderSequence.AddAfter(0xC9AFECAB, Sniper2_Game_Core::RenderPlayers, 0xBF4A3073, "Sniper2_Game_Core::RenderPlayers", "Render Player", 28u), 0) : (xRenderSequence.Remove(0xC9AFECAB), 0);


        bAdd ? (xRenderSequence.AddBefore(0x3BB40BB4, Sniper2_Game_Core::RenderPlayers_Deferred, 0x6C4D25CE, "Sniper2_Game_Core::RenderPlayers_Deferred", "Render Player Deferred", 28u), 0) : (xRenderSequence.Remove(0x3BB40BB4), 0);



        bAdd ? (xRenderSequence.AddAfter(0x57362FA9, Sniper2_AnimationEvent_System::DebugRender, 0xCCA7753C, "Sniper2_AnimationEvent_System::DebugRender", "Debug render for animation events", 69u), 0) : (xRenderSequence.Remove(0x57362FA9), 0);


        bAdd ? (xRenderSequence.AddAfter(0x447022DC, Sniper2_ClientEntity_Affector_Wind::DoRenderDebugInfo, 0x57362FA9, "Sniper2_ClientEntity_Affector_Wind::DoRenderDebugInfo", "Debug render for wind affector", 69u), 0) : (xRenderSequence.Remove(0x447022DC), 0);


        bAdd ? (xRenderSequence.AddAfter(0xF326936E, Sniper2_Actor_Tagging_System::DoRenderDebug, 0x8654D812, "Sniper2_Actor_Tagging_System::DoRenderDebug", "Debug render for tagging system", 69u), 0) : (xRenderSequence.Remove(0xF326936E), 0);


        bAdd ? (xRenderSequence.AddAfter(0xE5200161, Sniper2_InventoryWeapon_RangedWeapon::RenderScoreBreakdown, 0xF326936E, "Sniper2_InventoryWeapon_RangedWeapon::RenderScoreBreakdown", "Debug render for shot score breakdown", 69u), 0) : (xRenderSequence.Remove(0xE5200161), 0);



        bAdd ? (xRenderSequence.AddAfter(0x8BBEF9F, Sniper2_Player::RenderPlayerAimingAid, 0x8654D812, "Sniper2_Player::RenderPlayerAimingAid", "Render Player AimingAid", 28u), 0) : (xRenderSequence.Remove(0x8BBEF9F), 0);


        bAdd ? (xRenderSequence.AddAfter(0x61207C17, Sniper2_Player::RenderScopeHitIndicators, 0x8BBEF9F, "Sniper2_Player::RenderScopeHitIndicators", "Render Player Scope Hit Indicators", 28u), 0) : (xRenderSequence.Remove(0x61207C17), 0);







        bAdd ? (xRenderSequence.AddAfter(0xEE7F9A5E, Sniper2_Player::RenderPlayerAwarenessMeter, 0x4E73D872, "Sniper2_Player::RenderPlayerAwarenessMeter", "Render Player Awareness Meter", 28u), 0) : (xRenderSequence.Remove(0xEE7F9A5E), 0);



        bAdd ? (xRenderSequence.AddAfter(0x6F9339FB, Sniper2_Player::RenderPlayerCoordinates, 0x8654D812, "Sniper2_Player::RenderPlayerCoordinates", "Render Player coordinates", 28u), 0) : (xRenderSequence.Remove(0x6F9339FB), 0);



        bAdd ? (xRenderSequence.AddBefore(0x2EEC8F29, Sniper2_Game_Core::UpdateActorAnimations, 0x81DF5E8, "Sniper2_Game_Core::UpdateActorAnimations", "Update Non-Rendering Actors", 28u), 0) : (xRenderSequence.Remove(0x2EEC8F29), 0);


    }

    {
        Asura_FunctionSequencer &xDebugRenderSequence = Asura_Entity_System::GetDebugRenderSequence();


        bAdd ? (xDebugRenderSequence.AddTail(0xCAAC5779, Sniper2_ServerEntity_Squad::RenderAllSquads, "Sniper2_ServerEntity_Squad::RenderAllSquads", "Squads", 69u), xDebugRenderSequence.SetFunctionEnabled(0xCAAC5779, false), 0) : (xDebugRenderSequence.Remove(0xCAAC5779), 0);
    }

}

// match: 0x014F5790
void Sniper2_Game_Core::Shutdown()
{
    Sniper2_MessageBuffer::Shutdown();

    Sniper2_Collision_Descriptor::Shutdown();
    Sniper2_RangedWeapon_ClientEffectsHandler::ResetStorage();
    Sniper2_GenericProjectileData::ResetStorage();

    Asura_Shake_System::Reset();

    if (s_pxPlayer) {

        s_pxPlayer->PreDestructionShutdown();
        delete s_pxPlayer;
        s_pxPlayer = NULL;

    } else {


        if (!Sniper2_Settings::IsMultiPlayer()) {

            ASURA_ASSERT(Sniper2_FrontEnd::GetHasRequestedIIS(), "No player at shutdown, I wonder what went on to cause that?!");
        }
    }

    FreePlayerInfoStatsList();


    Sniper2_Cheat_System::Shutdown();








    Sniper2_Core::Reset();
    Asura_Resource_System::DestroyResourceBank(0xB96B3E97);











    Sniper2_Actor_MoveTestsHandler::ShutDown();



    if (Sniper2_Settings::IsMultiPlayer()) {

        Sniper2_Multiplayer_Game::Shutdown();


    } else {

        Asura_SinglePlayerStats::EndGame();
    }



    Sniper2_Multiplayer_GameMessageSystem::Shutdown();


    Sniper2_MeshRenderEffect::Shutdown();

    Sniper2_BulletTrail_Manager::Shutdown();

    Sniper2_FrontEnd_InGame::ClearStoredHUDWidgets();

    Sniper2_Server::OnGameCoreShutdown();

    Asura_PFX_Group::Shutdown();

    Sniper2_Actor_Movement_System::ShutdownPrimeSearchMoves();

    if (s_bInitialised) {

        CustomiseMainLoop(false);
    }

    Asura_MaterialResponse_System::SetAlbedoModifierCallback(NULL);

    Asura_FullScreenSFX_System::Reset();

    s_ePlayerInitState = NOT_STARTED;
    s_bInitialised = false;
}
// match: 0x014F5A90
void Sniper2_Game_Core::Update()
{
    Asura_MainLoop::Update();

    if (!IsPaused()) {

        s_fTimeSinceAIIncapacitated += Asura_Timers::GetGameTimeSlice();
    }

    if (s_bRequestedLoadCheckpoint) {

        RequestCheckPointLoad();
        s_bRequestedLoadCheckpoint = false;



    } else if (s_bRequestedSaveCheckpoint) {

        if (CanSaveCheckpoint()) {



            Sniper2_Game::UpdateObjectiveAndPlayerInfoForCheckpointSave();

            if (SaveCheckPointBlock()) {


                Sniper2_PlayerProfileLoadAndSave::RequestCheckPointSave();
            }

            s_bRequestedSaveCheckpoint = false;
        }
    }



    UpdateCheckpointSaveExistence();

    s_bShowSubtitles = false;

    if (Asura_Render::GetCutsceneHasCameraControl()) {


        if (!Asura_GUIMenu_System::IsMenuPageOpenByID(0x25C2AF8A)) {

            Asura_GUIMenu_System::OpenMenuPage(0x25C2AF8A, false, false);
        }

    } else {


        if (Asura_GUIMenu_System::IsMenuPageOpenByID(0x25C2AF8A)) {

            Asura_GUIMenu_System::CloseMenuPage(0x25C2AF8A, true);
        }
    }
}

// match: 0x014F5BE0
void Sniper2_Game_Core::MaterialResponseAlbedoModifier_Callback(const Asura_Animation *const pxAnim, const unsigned int uContext, Asura_RGBA &xColour)
{
    if (pxAnim) {

        Sniper2_InventoryItem_TripMine::SetAlbedoModifier(pxAnim, uContext, xColour);
        Sniper2_ClientEntity_GhostImage::SetAlbedoModifier(pxAnim, uContext, xColour);
    }
}


// match: 0x014F5C60
void Sniper2_Game_Core::Render()
{



    Asura_FunctionSequencer &xRenderSequence = Asura_MainLoop::GetRenderSequence();
    xRenderSequence.SetFunctionEnabled(0x2E047520, !Asura_GUIMenu_System::IsMenuPageOpenByID(Sniper2_FrontEnd_InGame::GetPauseMenuID()));


    UpdateMaterialResponseOverrideMap();

    Asura_Camera::SetCameraIndex(0);
    Asura_Render::CurrentStates.ResetAll();
    Asura_MainLoop::Render();


    if (dvs_bRenderStats) {

        for (unsigned int u = 0; u < SNIPER2_STATS_NUM_DISCRETE; ++u) {


            Asura_DebugText::AddTextBlock(2, u, 0xFFFFFFFF, 0, "%u: %u", u, Sniper2_PlayerStats_System::GetSessionStats().GetStat(static_cast<SNIPER2_STATS_DISCRETE>(u)));
        }
        for (unsigned int u = 0; u < SNIPER2_STATS_NUM_CONTINUOUS; ++u) {


            Asura_DebugText::AddTextBlock(2, u + SNIPER2_STATS_NUM_DISCRETE, 0xFFFFFFFF, 0, "%u: %0.2f", u, Sniper2_PlayerStats_System::GetSessionStats().GetStat(static_cast<SNIPER2_STATS_CONTINUOUS>(u)));
        }
    }

    if (dvs_bRenderScores) {

        const Sniper2_ClientEntity_PlayerInfo *pxClientPlayerInfo = Sniper2_ClientEntity_PlayerInfo::FindEntity(GetPlayerGuid());
        if (pxClientPlayerInfo) {

            const Sniper2_PlayerInfo_Stats &xStats = pxClientPlayerInfo->GetStats();
            const Sniper2_ShotScoreTracker *pxScores = xStats.GetShotScoreTracker();
            if (pxScores) {

                unsigned int uRow = 0;
                for (unsigned int u = 0; u < 32; ++u) {

                    const Sniper2_ShotScoreTracker::Node *pxNode = pxScores->GetNode(u);


                    if (pxNode && pxNode->m_fScore > 0.0f && (Asura_Timers::GetLocalScaledTime() - pxNode->m_fTimeStamp) < 10.0f) {

                        const float fScoreStep = Sniper2_InventoryWeapon_RangedWeapon::GetScoreStep();
                        const unsigned int uScore = Asura_Maths::FloatToInt_Near(pxNode->m_fScore / fScoreStep) * Asura_Maths::FloatToInt(fScoreStep);


                        unsigned int uColour = Asura_Maths::FloatToInt_Near(Asura_Maths::ClampToRange((1.0f - (Asura_Timers::GetLocalScaledTime() - pxNode->m_fTimeStamp) / 10.0f) * 255.0f, 1.0f, 255.0f));
                        uColour <<= 24;
                        uColour += 0x00FFFFFF;

                        Asura_DebugText::AddTextBlock(2, uRow + 2, uColour, 0, "%u (%u)", uScore, pxNode->m_uKills);
                    }
                }
            }
        }
    }

}

// match: 0x014F6400
void Sniper2_Game_Core::RenderPlayers()
{
    for (Asura_Hashed_List_It<Sniper2_Player> xIt(Sniper2_Player::GetList()); !xIt.Done(); xIt.Next()) {

        Sniper2_Player *pxPlayer = xIt.GetCurrent();
        pxPlayer->Render();

        Sniper2_ServerEntity_Actor *pxPlayerServerActor = Sniper2_ServerEntity_Actor::FindEntity(pxPlayer->GetPuppetGuid());
        if (pxPlayerServerActor) {

            pxPlayerServerActor->UpdatePlayerLightValue();
        }
    }
}


// match: 0x014F6550
void Sniper2_Game_Core::RenderPlayers_Deferred()
{
    for (Asura_Hashed_List_It<Sniper2_Player> xIt(Sniper2_Player::GetList()); !xIt.Done(); xIt.Next()) {

        Sniper2_Player *pxPlayer = xIt.GetCurrent();
        pxPlayer->Render_Deferred();
    }
}


// match: 0x014F6620
void Sniper2_Game_Core::UpdatePlayersEarly()
{
    for (Asura_Hashed_List_It<Sniper2_Player> xIt(Sniper2_Player::GetList()); !xIt.Done(); xIt.Next()) {

        Sniper2_Player *pxPlayer = xIt.GetCurrent();
        pxPlayer->UpdateEarly();
    }
}
// match: 0x014F66F0
void Sniper2_Game_Core::UpdatePlayers()
{
    for (Asura_Hashed_List_It<Sniper2_Player> xIt(Sniper2_Player::GetList()); !xIt.Done(); xIt.Next()) {

        Sniper2_Player *pxPlayer = xIt.GetCurrent();
        pxPlayer->Update();
    }
}













// match: 0x014F67F0
void Sniper2_Game_Core::UpdatePlayersControlMaps()
{
    for (Asura_Hashed_List_It<Sniper2_Player> xIt(Sniper2_Player::GetList()); !xIt.Done(); xIt.Next()) {

        Sniper2_Player *pxPlayer = xIt.GetCurrent();
        pxPlayer->UpdateCurrentControlMap();
    }
}
















// match: 0x014F68C0
bool Sniper2_Game_Core::CanSaveCheckpoint()
{
    if (Sniper2_Settings::GetIsGameEnding()) {

        return false;
    }


    Asura_Hashed_List_ConstIt<Sniper2_ServerEntity_PlayerInfo> xIt(Sniper2_ServerEntity_PlayerInfo::GetList());
    while (!xIt.Done()) {

        const Sniper2_ServerEntity_PlayerInfo *pxPlayerInfo = xIt.GetCurrent();
        xIt.Next();

        const Sniper2_ServerEntity_Actor *pxPuppet = pxPlayerInfo->GetPuppet();

        if (!pxPuppet || pxPuppet->IsDead() || pxPuppet->IsIncapacitated()) {

            return false;
        }


        const Sniper2_InventoryWeapon_RangedWeapon *pxCurrentWeapon = pxPuppet->GetCurrentWeapon();
        if (!pxCurrentWeapon || pxCurrentWeapon->IsActivating() || pxCurrentWeapon->IsDeactivating()) {

            return false;
        }



        const Sniper2_ClientEntity_Actor *pxClientPuppet = Sniper2_ClientEntity_Actor::FindEntity(pxPuppet->GetGuid());
        if (pxClientPuppet && (pxClientPuppet->IsMoveInProgress() || pxClientPuppet->IsPlayerOnGS2())) {

            return false;
        }
    }




    if (GetPlayer() && GetPlayer()->GetBulletCamera().IsActive()) {

        return false;
    }



    if (Asura_Render::GetCutsceneHasCameraControl()) {

        return false;
    }

    return true;
}



// match: 0x014F6DD0
void Sniper2_Game_Core::UpdateMaterialResponseOverrideMap()
{

    unsigned int uCurrentOverrideMap = 0x1F55802C;

    Asura_MaterialResponse_System::SetCurrentOverrideMap(uCurrentOverrideMap);
}

// match: 0x014F6E30
void Sniper2_Game_Core::SetPlayerCameras()
{
    for (Asura_Hashed_List_It<Sniper2_Player> xIt(Sniper2_Player::GetList()); !xIt.Done(); xIt.Next()) {

        xIt.GetCurrent()->SetCamera();
    }
}
// match: 0x014F6F20
void Sniper2_Game_Core::UpdateGameTimeScale()
{


















































    bool bShouldPause = false;


    if (!Sniper2_Settings::IsAdversarialMP()) {


        bShouldPause = Asura_GUIMenu_System::ShouldPause();
        if (AnyPlayerPaused()) {

            bShouldPause = true;
            if (!Sniper2_FrontEnd_InGame::IsPauseMenuOpen(false)) {

                Sniper2_FrontEnd_InGame::RequestPauseMenu();
            }
        }
    }


    if (Sniper2_Settings::IsMultiPlayer()) {

        if (Asura_GUIMenu_System::IsMenuPageHashActive(Sniper2_FrontEnd_InGame::GetMenuPageHash(GUIMENU_ID_MAP))) {



            if (OtherPlayerHasPaused()) {

                Asura_GUIMenu_System::CloseMenuPage(Sniper2_FrontEnd_InGame::GetMenuPageHash(GUIMENU_ID_MAP), false);

            } else {

                bShouldPause = false;
            }
        }
    }



    if (bShouldPause && Asura_FullScreenSFX_System::IsFadeComplete()) {


        if (!Asura_Dynamic_Music_System::IsPaused() && !Sniper2_Settings::GetIsGameEnding()) {

            Asura_Dynamic_Music_System::Pause();
        }
        RequestGameTimeScale(0.0f, false);

        return;
    }
    if (Asura_Dynamic_Music_System::IsPaused()) {

        Asura_Dynamic_Music_System::Unpause();
    }
    if (s_fCutsceneTimeScale >= 0.0f) {

        RequestGameTimeScale(s_fCutsceneTimeScale, false);

    } else {

        float fBulletTimeScale = Sniper2_Bullet_Camera::GetBulletCamTimeScale();
        float fEmptyLungTimeScale = Sniper2_Actor_HeartRateHandler::GetEmptyLungTimeScale();

        float fTimeScale = 1.0f;
        if (!Asura_Render::GetCutsceneHasCameraControl()) {

            fTimeScale = fEmptyLungTimeScale;
            if (1.0f > fBulletTimeScale) {

                fTimeScale = fBulletTimeScale;
            }
        }
        RequestGameTimeScale((float)g_iGameTimeScaleMultiplier * fTimeScale * 0.01f, false);
    }

}


// match: 0x014F7200
void Sniper2_Game_Core::RequestGameTimeScale(float fNewScale, bool bForce)
{
    static float fLastRequestedGameTimeScale = -1.0f;
    if (fNewScale != fLastRequestedGameTimeScale || bForce) {

        Asura_Timers::SetGameTimeScale(fNewScale);
        fLastRequestedGameTimeScale = fNewScale;
    }
}


// match: 0x014F7290
bool Sniper2_Game_Core::IsPaused()
{
    if (!Sniper2_Settings::GetIsGameEnding()) {

        if (Sniper2_Settings::IsSinglePlayer()) {

            return 0.0f >= Asura_Timers::GetGameTimeScale();

        } else {

            return Asura_GUIMenu_System::IsMenuPageOpenByID(Sniper2_FrontEnd_InGame::GetPauseMenuID());
        }
    }

    return false;
}


// match: 0x014F7340
bool Sniper2_Game_Core::AnyPlayerPaused()
{
    bool bAnyPlayerPaused = false;
    Asura_Hashed_List_ConstIt<Sniper2_ClientEntity_PlayerInfo> xPlayerListConstIt(Sniper2_ClientEntity_PlayerInfo::GetList());
    while (!xPlayerListConstIt.Done()) {

        const Sniper2_ClientEntity_PlayerInfo *pxPlayerInfo = xPlayerListConstIt.GetCurrent();
        if (pxPlayerInfo) {

            bAnyPlayerPaused = bAnyPlayerPaused || pxPlayerInfo->IsPaused();
        }
        xPlayerListConstIt.Next();
    }

    return bAnyPlayerPaused;
}


// match: 0x014F74C0
bool Sniper2_Game_Core::OtherPlayerHasPaused()
{
    Asura_Hashed_List_ConstIt<Sniper2_ClientEntity_PlayerInfo> xPlayerListIt(Sniper2_ClientEntity_PlayerInfo::GetList());
    const Sniper2_Player *pxPlayer = GetPlayer();
    unsigned int uLocalPlayerGuid = pxPlayer ? pxPlayer->GetGuid() : 999;
    bool bOtherPlayerPaused = false;

    while (!xPlayerListIt.Done()) {

        const Sniper2_ClientEntity_PlayerInfo *pxPlayerInfo = xPlayerListIt.GetCurrent();

        if (pxPlayerInfo && pxPlayerInfo->GetGuid() != uLocalPlayerGuid) {

            bOtherPlayerPaused = bOtherPlayerPaused || pxPlayerInfo->IsPaused();
        }
        xPlayerListIt.Next();
    }
    return bOtherPlayerPaused;
}


// match: 0x014F7660
bool Sniper2_Game_Core::IsLocalPlayer(const unsigned int uGuid)
{
    if (s_pxPlayer) {

        return s_pxPlayer->IsLocalPlayer(uGuid);

    } else {






        return false;
    }
}
// match: 0x014F76D0
void Sniper2_Game_Core::CreatePlayer()
{

    if (Sniper2_Settings::GetNumberOfLocalPlayers() > 0) {

        s_pxPlayer = new Sniper2_Player(32770);
    }
}
// match: 0x014F7790
Sniper2_ClientEntity_Actor *Sniper2_Game_Core::GetPlayerActor()
{
    if (s_pxPlayer) {

        return Sniper2_ClientEntity_Actor::FindEntity(s_pxPlayer->GetPuppetGuid());
    }
    return NULL;
}
// match: 0x014F7800
unsigned int Sniper2_Game_Core::GetPlayerGuid()
{




    if (s_pxPlayer) {

        return s_pxPlayer->GetGuid();

    } else {

        return 999;
    }

}
// match: 0x014F7880
unsigned int Sniper2_Game_Core::FindOtherPlayerGuid()
{




    unsigned int uGuid = 999;


    Asura_Hashed_List_ConstIt<Sniper2_ClientEntity_PlayerInfo> xIt(Sniper2_ClientEntity_PlayerInfo::GetList());
    while (!xIt.Done()) {

        const Sniper2_ClientEntity_PlayerInfo *pxPlayerInfo = xIt.GetCurrent();
        xIt.Next();

        if (pxPlayerInfo->GetGuid() != GetPlayerGuid()) {

            uGuid = pxPlayerInfo->GetGuid();
        }
    }

    return uGuid;

}
// match: 0x014F79B0
void Sniper2_Game_Core::StartEndGame(bool bIsSuccess, unsigned int uTextHashID, unsigned int uEndGameState, bool bCompletedGame)
{


    Sniper2_FrontEnd_InGame::ReleasePauseMenu(true);
    Sniper2_FrontEnd_InGame::ReleaseMapAndObjectivesScreen(true);
    Sniper2_FrontEnd_Multiplayer::ReleaseRespawnMenu(true);

    unsigned int uCurrentMission = Sniper2_Settings::GetBaseMissionHashID();
    int iCurrentMissionIndex = Sniper2_Asset_MetaData_Level::FindCampaignMissionIndex(uCurrentMission, false);
    int iLastCampaignMission = Sniper2_Asset_MetaData_Level::GetNumberOfCampaignMissions(false) - 1;
    if (iCurrentMissionIndex == iLastCampaignMission) {

        Sniper2_FrontEnd_InGame::SetIsLastMission(true);

    } else {

        Sniper2_FrontEnd_InGame::SetIsLastMission(false);
    }


    if (Sniper2_Settings::IsMultiPlayer()) {


        if (bCompletedGame) {

            Sniper2_FrontEnd_Multiplayer::RequestEndGameMenu();
            Sniper2_PlayerProfileLoadAndSave::Autosave();
        }


    } else {

        Sniper2_FrontEnd_InGame::RequestGameOverMenu(bIsSuccess, uTextHashID, uEndGameState);
    }
}




// match: 0x014F7AF0
Asura_Entity *Sniper2_Game_Core::CreateServerPlayerInfo(const unsigned int uGuid, const int iRequestedPlayerSlot, const int iRequestedMultiplayerTeam, bool bIsAI)
{

    Sniper2_ServerEntity_PlayerInfo *pxServerPlayerInfo = Sniper2_ServerEntity_PlayerInfo::FindEntity(uGuid);
    if (pxServerPlayerInfo) {


        return pxServerPlayerInfo;
    }


    if (!s_xPlayerInfoStatsList.FindObject(uGuid, true)) {

        Sniper2_PlayerInfo_Stats *pxStats = new Sniper2_PlayerInfo_Stats(uGuid);
        s_xPlayerInfoStatsList.AddToList(pxStats, true);
    }

    Sniper2_PlayerInfo_Stats *pxStats = s_xPlayerInfoStatsList.FindObject(uGuid, true);
    if (pxStats) {

        ASURA_ASSERT(!pxServerPlayerInfo, "about to leak memory");
        pxServerPlayerInfo = Sniper2_ServerEntity_PlayerInfo::Create(uGuid, *pxStats, bIsAI);
        if (!pxServerPlayerInfo) {

            ASURA_ASSERTF(false, "Failed to create player with GUID %d.", uGuid);

            Asura_Network::RemovePlayer(uGuid, ASURA_NDR_SERVERFULL);
            return NULL;
        }

        pxServerPlayerInfo->SetPlayerSlot(static_cast<PlayerSlot>(iRequestedPlayerSlot));
        pxServerPlayerInfo->SetMultiplayerTeam(static_cast<Sniper2_Settings::Team>(iRequestedMultiplayerTeam));


        if (Sniper2_Settings::IsMultiPlayer()) { } // RULE-EXCEPTION: R17, the result is discarded, no line entry between 1204 and 1211, and the next ucIgnore is 3 scopes on (35 without it, 38 in the target)






        return pxServerPlayerInfo;
    }

    ASURA_ASSERT(pxStats, "CreateServerPlayerInfo: Can not find stat for server player info!");
    return NULL;
}
// match: 0x014F7DB0
void Sniper2_Game_Core::FreePlayerInfoStatsList()
{
    for (Asura_Hashed_List_ConstIt<Sniper2_PlayerInfo_Stats> xListIter(&s_xPlayerInfoStatsList); !xListIter.Done(); xListIter.Next()) {

        delete xListIter.GetCurrent();
    }
    s_xPlayerInfoStatsList.Clear();
}

// match: 0x014F7F90
bool Sniper2_Game_Core::LoadBlock(const Asura_SaveBlock_Base &xSaveBlock)
{
    ASURA_ASSERT(xSaveBlock.GetSpaceUsed() > 24, "Empty save block");

    const bool bSuccess = Asura_LoadAndSave::LoadFromBuffer(xSaveBlock, true);
    ASURA_ASSERT(bSuccess, "Failed to load from buffer");

    return bSuccess;
}

// match: 0x014F80C0
bool Sniper2_Game_Core::LoadLevelStartBlock()
{
    return LoadBlock(Sniper2_PlayerProfileLoadAndSave::GetLevelStartBlock());
}

// match: 0x014F8150
bool Sniper2_Game_Core::SaveLevelStartBlock()
{
    Sniper2_PlayerProfileLoadAndSave::GetLevelStartBlock().Clear(true);
    if (Asura_LoadAndSave::SaveToBuffer(Sniper2_PlayerProfileLoadAndSave::GetLevelStartBlock())) {


        const Asura_SaveBlock_Base &xStartSaveBlock = Sniper2_PlayerProfileLoadAndSave::GetLevelStartBlock();

        const unsigned int uUsedInBytes = xStartSaveBlock.GetSpaceUsed();
        const unsigned int uSizeInBytes = xStartSaveBlock.GetSpaceLeft() + uUsedInBytes;
        const unsigned int uUsedPercent = Asura_Maths::FloatToInt((float)uUsedInBytes / (float)uSizeInBytes * 100.0f);

        ASURA_OUTPUT_TO_DEBUGGER("Saved level start block. Used %d bytes of %d (%d%% full).\n", uUsedInBytes, uSizeInBytes, uUsedPercent);


        return true;
    }

    return false;
}

// match: 0x014F82B0
bool Sniper2_Game_Core::LoadCheckPointBlock()
{
    return LoadBlock(Sniper2_PlayerProfileLoadAndSave::GetCheckpointBlock());
}

// match: 0x014F8300
bool Sniper2_Game_Core::SaveCheckPointBlock()
{
    Sniper2_PlayerProfileLoadAndSave::GetCheckpointBlock().Clear(true);
    if (Asura_LoadAndSave::SaveToBuffer(Sniper2_PlayerProfileLoadAndSave::GetCheckpointBlock())) {


        const Asura_SaveBlock_Base &xCheckpointSaveBlock = Sniper2_PlayerProfileLoadAndSave::GetCheckpointBlock();

        const unsigned int uUsedInBytes = xCheckpointSaveBlock.GetSpaceUsed();
        const unsigned int uSizeInBytes = xCheckpointSaveBlock.GetSpaceLeft() + uUsedInBytes;
        const unsigned int uUsedPercent = Asura_Maths::FloatToInt((float)uUsedInBytes / (float)uSizeInBytes * 100.0f);

        ASURA_OUTPUT_TO_DEBUGGER("Saved checkpoint block. Used %d bytes of %d (%d%% full).\n", uUsedInBytes, uSizeInBytes, uUsedPercent);


        return true;
    }
    return false;
}
// match: 0x014F8460
void Sniper2_Game_Core::RequestCheckPointSave()
{


    s_bRequestedSaveCheckpoint = true;
    s_fRequestedSaveTimestamp = Asura_Timers::GetLocalScaledTime();
}
// match: 0x014F84C0
void Sniper2_Game_Core::RequestCheckPointLoad()
{
    SendActionQueryMessage(SNIPER2_GAMESTATE_ACTION_RESTART_CHECKPOINT);
}
// match: 0x014F8510
void Sniper2_Game_Core::SendActionQueryMessage(Sniper2_GameState_Action eAction)
{




    Sniper2_Message_ActionQuery xActionQueryData;
    xActionQueryData.m_ucAction = static_cast<unsigned char>(eAction);

    Asura_Message *pxMessage = Asura_Network::CreateMessage(0x8061, 1, 0, &xActionQueryData);
    if (pxMessage) {

        unsigned int uToGuid = FindOtherPlayerGuid();
        if (uToGuid == 999) {


            uToGuid = 0;
        }

        pxMessage->SetToGuid(uToGuid);
        pxMessage->SetFromGuid(GetPlayerGuid());
        pxMessage->UseGuaranteedDelivery();

        Asura_Network::Send(pxMessage, true, true);

        Asura_GUIMenu_MessageBox_System::CloseAllMessageBoxes();
        if (Sniper2_Settings::IsMultiPlayer()) {

            Sniper2_GUIMenu_MessageBox_Restart::GetInstance().Open(SNIPER2_RESTART_STATUS_WAITINGFORPLAYER, eAction);
        }
    }
}
// match: 0x014F8690
void Sniper2_Game_Core::SendActionResponseMessage(bool bOK, Sniper2_GameState_Action eAction)
{

    Sniper2_Message_ActionResponse xActionResponseData;
    xActionResponseData.m_bOK = bOK;
    xActionResponseData.m_ucAction = static_cast<unsigned char>(eAction);


    Asura_Message *pxMessage = Asura_Network::CreateMessage(0x8062, 2, 0, &xActionResponseData);
    if (pxMessage) {

        pxMessage->SetToGuid(0);
        pxMessage->SetFromGuid(GetPlayerGuid());
        pxMessage->UseGuaranteedDelivery();

        Asura_Network::Send(pxMessage, true, true);
    }


    if (eAction == SNIPER2_GAMESTATE_ACTION_CONTINUE_CAMPAIGN || eAction == SNIPER2_GAMESTATE_ACTION_RESTART_LEVEL) {



        s_bProcessingPlayerResquest = true;
    }
}

// match: 0x014F87A0
void Sniper2_Game_Core::AddConsoleCommands()
{
    Asura_CommandConsole::AddCmd(L"Sniper2.Checkpoint.Load", Sniper2_Game_Core::ConsoleCmd_LoadCheckpoint);
    Asura_CommandConsole::AddCmd(L"Sniper2.Checkpoint.Save", Sniper2_Game_Core::ConsoleCmd_SaveCheckpoint);
    Asura_CommandConsole::AddCmd(L"Sniper2.HUD.SubtitlesPopFn", Sniper2_Game_Core::ConsoleCmd_SubtitlesPopFn);
    Asura_CommandConsole::AddVar(L"Sniper2.HUD.ShowSubtitles", &Sniper2_Game_Core::s_bShowSubtitles);
    Asura_CommandConsole::AddCmd(L"Sniper2.Checkpoint.OnCheckpointRestartPressed", Sniper2_Game_Core::ConsoleCmd_OnCheckpointRestartPressed);
    Asura_CommandConsole::AddCmd(L"Sniper2.Cheat.SkipLevel", Sniper2_Game_Core::ConsoleCmd_SkipLevel);

    Asura_CommandConsole::AddCmd(L"Sniper2.Game.ContinuingFromCheckpoint", Sniper2_Game::Cmd_IsContinuingFromCheckpoint);


    Asura_CommandConsole::AddVar(L"Sniper2.Settings.RenderStats", &dvs_bRenderStats);
    Asura_CommandConsole::AddVar(L"Sniper2.Weapon.RenderScores", &dvs_bRenderScores);




    Asura_CommandConsole::AddVar(L"FrontEnd.InGame.Pause.DoesCheckpointSaveExist", &Sniper2_Game_Core::s_bCheckpointSaveExists);
}



// match: 0x014F88C0
void Sniper2_Game_Core::SetObjectiveVolumeTestPosition(Asura_Vector_3 &xPosition)
{
    if (s_pxPlayer) {

        const Sniper2_ClientEntity_Actor *pxPlayer = Sniper2_ClientEntity_Actor::FindEntity(s_pxPlayer->GetPuppetGuid());

        if (pxPlayer) {

            xPosition = pxPlayer->GetCurrentPosition();
        }
    }
}


// match: 0x014F8980
bool Sniper2_Game_Core::Project_TeleportServerEntity(const unsigned int uGuidToTeleport, const Asura_Vector_3 &xPosition, const Asura_Quat &xOrientation)
{
    Sniper2_ServerEntity_PhysicalObject *pxTarget;
    const Sniper2_ServerEntity_PlayerInfo *pxPlayerInfo;
    pxTarget = Sniper2_ServerEntity_PhysicalObject::FindEntity(uGuidToTeleport);
    if (pxTarget == NULL) {
        pxPlayerInfo = Sniper2_ServerEntity_PlayerInfo::FindEntity(uGuidToTeleport);
        if (pxPlayerInfo != NULL) {
            pxTarget = Sniper2_ServerEntity_PhysicalObject::FindEntity(pxPlayerInfo->GetPuppetGuid());
        }
    }
    if (pxTarget != NULL) {
        pxTarget->TeleportByStaticMessage(xPosition, xOrientation);
    }
    return true;
}






// match: 0x014F8A40
bool Sniper2_Game_Core::ConsoleCmd_SaveCheckpoint(bool bHelp)
{
    if (bHelp) {
        return false;
    }
    Sniper2_Game_Core::RequestCheckPointSave();
    return true;
}


// match: 0x014F8AA0
bool Sniper2_Game_Core::ConsoleCmd_OnCheckpointRestartPressed(bool bHelp)
{
    if (bHelp) {
        return false;
    }
    Sniper2_GUIMenu_MessageBox_Confirm::GetInstance().OpenConfirmExecute(Sniper2_Game_Core::LoadCheckpoint, NULL, Asura_GUIMenu_MessageBox::BUTTON_YESNO, false);
    Sniper2_GUIMenu_MessageBox_Confirm::GetInstance().SetConfirmationText(0x902DC4CB);
    return true;
}


// match: 0x014F8B30
bool Sniper2_Game_Core::ConsoleCmd_SkipLevel(bool bHelp)
{
    Asura_Message *pxEndLevelMsg;
    Sniper2_Message_EndLevel *pxEndLevelMsgData;
    if (bHelp) {
        return false;
    }
    pxEndLevelMsg = Asura_Network::CreateMessage(32774, 16u, 0, NULL);
    if (pxEndLevelMsg != NULL) {
        pxEndLevelMsgData = static_cast<Sniper2_Message_EndLevel *>(pxEndLevelMsg->GetData());
        pxEndLevelMsgData->Initialise(NULL);
        pxEndLevelMsgData->SetIsSuccess(true);
        pxEndLevelMsgData->SetEndGameState(0u);
        pxEndLevelMsg->SetToGuid(0u);
        pxEndLevelMsg->UseGuaranteedDelivery();
        Asura_Network::Send(pxEndLevelMsg, true, true);
    }
    return true;
}





// match: 0x014F8CA0
void Sniper2_Game_Core::LoadCheckpoint()
{
    Sniper2_Game_Core::RequestCheckPointLoad();
}
// match: 0x014F8CF0
bool Sniper2_Game_Core::ConsoleCmd_LoadCheckpoint(bool bHelp)
{
    if (bHelp) {
        return false;
    }
    Sniper2_Game_Core::LoadCheckpoint();
    return true;
}


// match: 0x014F8D50
bool Sniper2_Game_Core::ShouldCompressPlayerCommandsMessages()
{
    if (Sniper2_Settings::IsMultiPlayer()) {
        if (!Asura_Network::IsServer()) {
            return true;
        }
    }
    return false;
}

// match: 0x014F8DC0
bool Sniper2_Game_Core::ShouldCompressDamageMessages()
{
    if (Sniper2_Settings::IsMultiPlayer()) {
        return true;
    }
    return false;
}



// match: 0x014F8E20
float Sniper2_Game_Core::GetMatchTimeElapsed()
{
    if (GetGameStartTime() != 0.0f) {

        return Asura_Timers::GetServerAbsoluteTime() - GetGameStartTime();
    }
    return 0.0f;
}

// match: 0x014F8EE0
bool Sniper2_Game_Core::IsBulletCamActive()
{
    return s_pxPlayer && s_pxPlayer->IsBulletCamActive();
}
// match: 0x014F8FD0
bool Sniper2_Game_Core::IsSharedBulletCamActive()
{
    return s_pxPlayer && s_pxPlayer->IsSharedBulletCamActive();
}
// match: 0x014F9100
void Sniper2_Game_Core::RenderDialogueSubtitles(const wchar_t *wszText)
{
    if (Asura_Render::GetCutsceneHasCameraControl()) {
        Asura_FMVSubtitles::RenderSubtitle(wszText, 1.0f);
        return;
    }
    Asura_StringUtil::Copy(s_aswzSubtitles, wszText, 512u);
    Sniper2_Game_Core::s_bShowSubtitles = true;
}



// match: 0x014F9190
bool Sniper2_Game_Core::ConsoleCmd_SubtitlesPopFn(unsigned int uElementIndex, bool bInterrogate, bool bHelp)
{
    if (bHelp) {
        return true;
    }
    Asura_CommandConsole::PrintRaw(s_aswzSubtitles);
    return true;
}


// match: 0x014F91F0
void Sniper2_Game_Core::HandleObjectiveChanged(const Asura_ClientEntity_Objective *pxObjective, bool bCreated, unsigned int uCurrentState, unsigned int uPreviousState, unsigned int uCurrentValue, unsigned int uPreviousValue)
{
    Sniper2_Actor_HUDHandler::HandleObjectiveChanged(pxObjective, bCreated, uCurrentState, uPreviousState, uCurrentValue, uPreviousValue);
}




// match: 0x014F9260
void Sniper2_Game_Core::HandleObjectiveTimerChanges(const Asura_ClientEntity_Objective *pxObjective, bool bStarted)
{
    Sniper2_Actor_HUDHandler::HandleObjectiveTimerChanges(pxObjective, bStarted);
}




// match: 0x014F92C0
void Sniper2_Game_Core::UpdateCheckpointSaveExistence()
{
    const Sniper2_ClientEntity_PlayerInfo *pxClientPlayerInfo;
    if (!Asura_Network::IsServer()) {
        pxClientPlayerInfo = Sniper2_ClientEntity_PlayerInfo::FindEntity(Sniper2_Game_Core::GetPlayerGuid());
        if (pxClientPlayerInfo != NULL) {
            Sniper2_Game_Core::s_bCheckpointSaveExists = pxClientPlayerInfo->GetHasCheckpoint();
        }
        return;
    }
    Sniper2_Game_Core::s_bCheckpointSaveExists = Sniper2_PlayerProfileLoadAndSave::GetCheckpointBlock().GetSpaceUsed() != 0;
}
// data: 0x01A33E08
static unsigned int dbg_uEntityModulo = 6;



// match: 0x014F93C0
void Sniper2_Game_Core::UpdateActorAnimations()
{
    Asura_CPUProfile_Renderer::SetName(42, "Non-rendered actor anim update"); Asura_CPUProfile_Renderer::StartProfile(42);


    Asura_Animation **pxAnims = new Asura_Animation *[Sniper2_ClientEntity_Actor::GetList()->GetNumEntries() + Sniper2_ClientEntity_Vehicle::GetList()->GetNumEntries()];

    unsigned int uCount = 0; static unsigned int ls_uGuidRemainder = 0;
    const unsigned int uCurrentFrame = Asura_Timers::GetFrameNumber();

    Asura_Hashed_List_It<Sniper2_ClientEntity_Actor> xIt(Sniper2_ClientEntity_Actor::GetList(), true);
    while (!xIt.Done()) {

        Sniper2_ClientEntity_Actor *pxActor = xIt.GetCurrent();







        if (pxActor && pxActor->IsEntityActive() && !pxActor->IsDead() && pxActor->GetAnimation() && pxActor->GetAnimation()->GetLastRenderedFrameStamp() < uCurrentFrame && pxActor->GetGuid() % dbg_uEntityModulo == ls_uGuidRemainder) {

            pxAnims[uCount++] = pxActor->GetAnimation();
        }


        xIt.Next();
    }

    Asura_Hashed_List_It<Sniper2_ClientEntity_Vehicle> xVehicleIt(Sniper2_ClientEntity_Vehicle::GetList(), true);
    if (!xVehicleIt.Done()) {

        Sniper2_ClientEntity_Vehicle *pxVehicle = xVehicleIt.GetCurrent();





        if (pxVehicle && pxVehicle->IsEntityActive() && !pxVehicle->IsDead() && pxVehicle->GetAnimation() && pxVehicle->GetAnimation()->GetLastRenderedFrameStamp() < uCurrentFrame && pxVehicle->GetGuid() % dbg_uEntityModulo == ls_uGuidRemainder) {

            pxAnims[uCount++] = pxVehicle->GetAnimation();
        }

        xVehicleIt.Next();
    }
    {





        Asura_Task_Array xTaskArray(uCount, 1, Sniper2_Game_Core::UpdateAnimationMT, pxAnims);
        xTaskArray.SubmitTask();
        xTaskArray.YieldUntilTaskFinished();
    }

    delete[] pxAnims;

    ls_uGuidRemainder = (ls_uGuidRemainder + 1) % dbg_uEntityModulo;
    Asura_CPUProfile_Renderer::StopProfile(42);
}
// match: 0x014F9990
void Sniper2_Game_Core::UpdateAnimationMT(unsigned int uStartIndex, unsigned int uNumberToProcess, unsigned int uTotalArraySize, void *pUserData)
{
    Asura_Animation **pxAnims;
    Asura_Animation *pxAnim;
    pxAnims = static_cast<Asura_Animation **>(pUserData);
    if (pxAnims == NULL) {
        return;
    }
    pxAnim = pxAnims[uStartIndex];
    if (pxAnim == NULL) {
        return;
    }
    pxAnim->GetControllerData().UpdateBones(pxAnim, Asura_Animation_ControllerData::ASURA_ANIMATION_USE_LOWEST_LOD);
}
