#include "Core/Sniper2_Game.h"
#include "Actor/Sniper2_Actor_AnimationHandler.h"
#include "Actor/Sniper2_Actor_PlayerLoadoutSelector.h"
#include "Cheat/Sniper2_Cheat_System.h"
#include "Blueprint/Asura_Blueprint_System.h"
#include "Core/Asura_Texture_Streaming.h"
#include "Core/Sniper2_Core.h"
#include "Core/Sniper2_Game_Core.h"
#include "Cutscene/Asura_Cutscene_System.h"
#include "Debugging/Asura_DebugText.h"
#include "DLC/DLC_Assets/Sniper2_Asset_MetaData_Level.h"
#include "Entity/Objective/Asura_ServerEntity_Objective.h"
#include "Entity/PlayerInfo/Sniper2_ClientEntity_PlayerInfo.h"
#include "Entity/PlayerInfo/Sniper2_PlayerInfo_Stats.h"
#include "Entity/PlayerInfo/Sniper2_ServerEntity_PlayerInfo.h"
#include "Entity/Triggers/Asura_ServerEntity_DebugWaypointTrigger.h"
#include "FileAccess/Asura_AsyncLoader.h"
#include "FrontEnd/Sniper2_FrontEnd_InGame.h"
#include "FrontEnd/Sniper2_FrontEnd_Lobby.h"
#include "FrontEnd/Sniper2_Frontend_LoadingScreen.h"
#include "GUIMenu/Asura_GUIMenu_System.h"
#include "GUIMenu/Sniper2_GUIMenu_MessageBox_Confirm.h"
#include "LoadAndSave/Asura_LoadAndSave.h"
#include "LoadAndSave/PlayerProfile/Sniper2_PlayerProfileLoadAndSave.h"
#include "Multiplayer/Sniper2_Multiplayer_Game.h"
#include "Network/Asura_NetLinkManager.h"
#include "Network/Sniper2_Leaderboards.h"
#include "Network/Sniper2_Player.h"
#include "Network/Sniper2_Server.h"
#include "Network/Sniper2_Stats.h"
#include "Rendering/Asura_Render.h"
#include "Rewards/Sniper2_Rewards_System.h"
#include "SpecialFX/Asura_FullScreenSFX_System.h"

// guess: PDB constants (names and values) no header here declares yet, used only by this unit
const unsigned int uASURA_RESOURCE_BANK_HASH_INGAME = 0xB96B3E97;
const unsigned int uSNIPER2_BLUEPRINT_NAME_DIFFICULTY_MEDIUM = 0xBFBE8F75;
const unsigned int uSNIPER2_BLUEPRINT_NAME_DIFFICULTY_HARD = 0x0030C0EB;
const unsigned int uSNIPER2_MISSION_HASH_TUTORIAL = 0x047DF14F;
const unsigned int uSNIPER2_BP_TYPE_DLC_LEVELS = 0x85253153;
const unsigned int uSNIPER2_BP_PARAM_LOADOUT_UNLOCK = 0xF88556BB;
const unsigned int uSNIPER2_EVENT_LEVELCOMPLETE = 0x13E508BD;
const unsigned int uSNIPER2_CONFIRM_EXT = 0x4ADB4B8A;
const unsigned int uSNIPER2_MSGBOX_RETURN_TO_LOBBY = 0x49AEEBAC;

// data: 0x01A33CB8
static unsigned int g_auFixedStats[4][3] = {{SNIPER2_STATID_TOTAL_MISSION_SCORE, SNIPER2_STATID_HIGHEST_SCORE_SNIPER_SHOT, SNIPER2_STATID_LONGEST_DISTANCE_SNIPER_SHOT}, {SNIPER2_STATID_KILLS, SNIPER2_STATID_WAVES_COMPLETED, SNIPER2_STATID_PLAYER_REVIVALS}, {SNIPER2_STATID_TOTAL_MISSION_SCORE, SNIPER2_STATID_PARTS_COLLECTED, SNIPER2_STATID_INVALID}, {SNIPER2_STATID_TOTAL_MISSION_SCORE, SNIPER2_STATID_TAGGED_KILLS, SNIPER2_STATID_INVALID}};
// data: 0x01A33CE8
static const char *szSNIPER2_LOADING_SCREEN_FILENAME = "GUIMenu\\Loadout.gui";
// data: 0x01A33CEC
static float g_fJoinGameTimeOut = 120.0f;
// data: 0x01A33CF0
SNIPER2_GAMESTATE Sniper2_Game::s_eState = SNIPER2_GAMESTATE_INVALID;
// data: 0x01A33CF4
SNIPER2_GAMESTATE Sniper2_Game::s_ePendingState = SNIPER2_GAMESTATE_INVALID;
// data: 0x01A33CF8
unsigned int Sniper2_Game::s_uNumObjectiveToDisplay = 1;
// data: 0x01E62A40
Sniper2_Message_EndLevel Sniper2_Game::s_xMessageEndLevel;
// data: 0x01E62A51
bool Sniper2_Game::s_bShouldShowJoinScreen;
// data: 0x01E62A52
bool Sniper2_Game::s_bLoadingImageSet;
// data: 0x01E62A53
bool Sniper2_Game::s_bCheckpointRestart;
// data: 0x01E62A54
float Sniper2_Game::s_fTimeout;
// data: 0x01E62A58
int Sniper2_Game::s_iNetworkDisconnectReason;
// data: 0x01E62A5C
unsigned int Sniper2_Game::s_uLoadingImageHash;
// data: 0x01E62A60
__int64 Sniper2_Game::s_xStateStartTick;
// data: 0x01E62A8C
Asura_Collection_Vector<Sniper2_LoadingScreen_StartPoint> Sniper2_Game::s_xPlayerCheckpointData;
// data: 0x01E62A68
unsigned int Sniper2_Game::s_uNumCompletedObjectives;
// data: 0x01E62A6C
bool Sniper2_Game::s_bLevelRestart;
// data: 0x01E62A6D
bool Sniper2_Game::s_bContinueToNextLevel;
// data: 0x01E62A6E
bool Sniper2_Game::s_bContinueFromCheckPoint;
// data: 0x01E62A6F
bool Sniper2_Game::s_bAlreadyPromptedToReturnToLobby;
// data: 0x01E62A70
bool Sniper2_Game::s_bPlayingTutorial;
// match: 0x014F1430
static const char *GetTextFromNDR(int iNetworkDisconnectReason)
{



    switch (iNetworkDisconnectReason)
    {
        case ASURA_NDR_UNKNOWN: return "ASURA_NDR_UNKNOWN";
        case ASURA_NDR_SERVERQUIT: return "ASURA_NDR_SERVERQUIT";
        case ASURA_NDR_SERVERKICK: return "ASURA_NDR_SERVERKICK";
        case ASURA_NDR_VOTED: return "ASURA_NDR_VOTED";
        case ASURA_NDR_CHECKSUM: return "ASURA_NDR_CHECKSUM";
        case ASURA_NDR_CHEATING: return "ASURA_NDR_CHEATING";
        case ASURA_NDR_CDKEY: return "ASURA_NDR_CDKEY";
        case ASURA_NDR_SERVERFULL: return "ASURA_NDR_SERVERFULL";
        case ASURA_NDR_PASSWORD: return "ASURA_NDR_PASSWORD";
        case ASURA_NDR_VERSION: return "ASURA_NDR_VERSION";
        case ASURA_NDR_TIMEOUT: return "ASURA_NDR_TIMEOUT";
        case ASURA_NDR_NETWORKING_ERROR: return "ASURA_NDR_NETWORKING_ERROR";
        case ASURA_NDR_SERVER_RESET: return "ASURA_NDR_SERVER_RESET";
        case ASURA_NDR_WRONG_CHALLENGE_RESPONSE: return "ASURA_NDR_WRONG_CHALLENGE_RESPONSE";
        case ASURA_NDR_CLIENT_RESET: return "ASURA_NDR_CLIENT_RESET";
        case ASURA_NDR_CLIENTQUIT: return "ASURA_NDR_CLIENTQUIT";
        case ASURA_NDR_CONNECTION_DROPPED: return "ASURA_NDR_CONNECTION_DROPPED";
        case ASURA_NDR_PROFILE_LOGGED_OUT: return "ASURA_NDR_PROFILE_LOGGED_OUT";
        case ASURA_NDR_FAILED_TO_LIST_SERVER: return "ASURA_NDR_FAILED_TO_LIST_SERVER";
        case ASURA_NDR_IDLE: return "ASURA_NDR_IDLE";
        case ASURA_NDR_NOTDISCONNECTED: return "ASURA_NDR_NOTDISCONNECTED";
        default: ASURA_ASSERT(false, "unknown disconnection reason");
    }



    return "";
}

















// data: 0x01A33C54
static const char *szASURA_RESOURCE_BANK_NAME_COMMON = "Common";
// data: 0x01A33C58
static const char *szASURA_RESOURCE_BANK_NAME_FRONTEND = "Frontend";
// data: 0x01A33C5C
static const char *szASURA_RESOURCE_BANK_NAME_INGAME = "InGame";
// data: 0x01A33C60
static const char *szASURA_RESOURCE_BANK_NAME_LOADINGSCREEN = "LoadingScreen";

// match: 0x014EE740
void Sniper2_Game::AddConsoleCmdsAndVars()
{
    Asura_CommandConsole::AddVar(L"Unclassified.Infiltrate", &Sniper2_Server::s_bInfiltrator);


    Asura_CommandConsole::AddVar(L"Animation.RenderSectionBBs", &Sniper2_ClientEntity_Actor::s_bShowSectionBB);
    Asura_CommandConsole::AddVar(L"Animation.BodyPartToRenderBBFor", &Sniper2_ClientEntity_Actor::s_iBodyPartToShow, 0, SNIPER2_NUM_BODY_PARTS);
    Asura_CommandConsole::AddVar(L"Animation.RenderDetailedLOSMesh", &Sniper2_ClientEntity_Actor::s_bShowBodyLOSMesh);

    Asura_CommandConsole::AddCmd(L"Animation.SetDebugGuidToLocalPlayerGuid", Sniper2_Actor_AnimationHandler::SetDebugGuidToLocalPlayerGuid);

    Asura_CommandConsole::AddVar(L"Sniper2.Actor.ExistingRagdollImpulseModifier", &Sniper2_ClientEntity_Actor::s_fExistingRagdollHitModifier, 0.0f, 1.0f);
    Asura_CommandConsole::AddVar(L"Sniper2.Actor.RagdollImpulseToAllFraction", &Sniper2_ClientEntity_Actor::s_fRagdollInitialImpulseModifier, 0.0f, 1.0f);
}
// match: 0x014EE840
void Sniper2_Game::Initialise()
{
    ASURA_ASSERT(SNIPER2_GAMESTATE_INVALID == s_eState, "unexpected state");

    RequestState(SNIPER2_GAMESTATE_LOADING);




    s_uNumCompletedObjectives = 0;
    s_uNumObjectiveToDisplay = 1;
    if (s_xPlayerCheckpointData.GetSize() > 0)
    {
        s_xPlayerCheckpointData.Release();
    }
}
// match: 0x014EE930
// stop: relocation CRC 0x5740BB06 vs 0x875F0B0A (bytes and referents exact; the target's case labels and jump table are one $LN later: an empty else or constant-false block after the switch, contents unknown)
void Sniper2_Game::Update() {
    CheckForStateChange();

    switch (s_eState)
    {
        case SNIPER2_GAMESTATE_LOADING:
        {
            ExecuteStateLoading();
            break;
        }
        case SNIPER2_GAMESTATE_WAITFORGUID:
        {
            ExecuteStateWaitForGuid();
            break;
        }
        case SNIPER2_GAMESTATE_WAITFORPLAYER:
        {
            ExecuteStateWaitForPlayer();
            break;
        }
        case SNIPER2_GAMESTATE_WAITFORCLIENTS:
        {
            ExecuteStateWaitForClients();
            break;
        }
        case SNIPER2_GAMESTATE_JOINING:
        {
            ExecuteStateJoining();
            break;
        }
        case SNIPER2_GAMESTATE_FINISHINGINITIALISATION:
        {
            ExecuteStateFinishingInitialisation();
            break;
        }
        case SNIPER2_GAMESTATE_STARTINGPLAYING:
        {
            ExecuteStateStartingPlaying();
            break;
        }
        case SNIPER2_GAMESTATE_PLAYING:
        {
            ExecuteStatePlaying();
            break;
        }
        case SNIPER2_GAMESTATE_RESETTING:
        {
            ExecuteStateResetting();
            break;
        }
        case SNIPER2_GAMESTATE_RESTARTING:
        {
            ExecuteStateRestarting();
            break;
        }
        case SNIPER2_GAMESTATE_FINISHINGPLAYING:
        {
            ExecuteStateFinishingPlaying();
            break;
        }
        case SNIPER2_GAMESTATE_TERMINATED:
        {
            ExecuteStateTerminated();
            break;
        }
        default:
        {
            ASURA_ASSERT(0, "Invalid gamestate");
        }
    }



    ShouldShowConnectionMenu();






    if (Sniper2_FrontEnd_Lobby::IsRequested())
    {
        Sniper2_GUIMenu_MessageBox_Confirm &xConfirmMsgBox = Sniper2_GUIMenu_MessageBox_Confirm::GetInstance();
        if (!xConfirmMsgBox.IsOpen())
        {
            xConfirmMsgBox.OpenConfirmExecute(OnGameInviteAccepted, OnGameInviteDeclined, Asura_GUIMenu_MessageBox::BUTTON_YESNO, false);
            xConfirmMsgBox.SetConfirmationText(uSNIPER2_CONFIRM_EXT);
        }
    }


    Render();
















}
// match: 0x014EEB20
void Sniper2_Game::OnGameInviteAccepted()
{
    Asura_AsyncLoader::SetUserReadyToContinue(true);
    Sniper2_Core::QuitToFrontEnd();
}
// match: 0x014EEB80
void Sniper2_Game::OnGameInviteDeclined()
{
    Asura_NetLinkManager::SetInvitationPending(5);
}
// match: 0x014EEBD0
void Sniper2_Game::UpdateObjectiveAndPlayerInfoForCheckpointSave()
{
    s_uNumObjectiveToDisplay = 0;
    s_uNumCompletedObjectives = 0;


    for (Asura_Hashed_List_ConstIt<Asura_ServerEntity_Objective> xIter(Asura_ServerEntity_Objective::GetList(), true); !xIter.Done(); xIter.Next())
    {
        const Asura_ServerEntity_Objective *pxObjective = xIter.GetCurrent();
        if (pxObjective != NULL)
        {
            if (pxObjective->IsEntityActive() && pxObjective->GetObjectiveState() == ASURA_OBJECTIVE_READY)
            {
                s_uNumObjectiveToDisplay++;
            }
            if (pxObjective->GetObjectiveState() == ASURA_OBJECTIVE_COMPLETE)
            {
                s_uNumObjectiveToDisplay++;
                s_uNumCompletedObjectives++;
            }
        }
    }

    s_xPlayerCheckpointData.Release();
    s_xPlayerCheckpointData.Reserve(Sniper2_ClientEntity_PlayerInfo::GetList()->GetNumEntries());


    Asura_Hashed_List_ConstIt<Sniper2_ClientEntity_PlayerInfo> xIt(Sniper2_ClientEntity_PlayerInfo::GetList(), true);
    while (!xIt.Done())
    {
        const Sniper2_ClientEntity_PlayerInfo *pxPlayerInfo = xIt.GetCurrent();
        xIt.Next();

        const Sniper2_ClientEntity_Actor *pxPlayer = Sniper2_ClientEntity_Actor::FindEntity(pxPlayerInfo->GetPuppetGuid());
        if (pxPlayer != NULL)
        {
            Sniper2_LoadingScreen_StartPoint xNewStartPoint;

            xNewStartPoint.m_xPosition = pxPlayer->GetCurrentPosition();

            Asura_AVector3 xAim(0.0f, 0.0f, 0.0f);
            pxPlayer->GetAimDirection(xAim);
            Asura_Vector_3 xAimDir(xAim.GetX(), xAim.GetY(), xAim.GetZ());
            xNewStartPoint.m_xAimDirection = xAimDir;
            xNewStartPoint.m_ePlayerSlot = pxPlayerInfo->GetPlayerSlot();

            s_xPlayerCheckpointData.PushBack(xNewStartPoint);
        }
    }
}
// match: 0x014EF0C0
void Sniper2_Game::Shutdown()
{

    RequestState(SNIPER2_GAMESTATE_INVALID);
    CheckForStateChange();










    if (Sniper2_Settings::IsMultiPlayer())
    {
        Sniper2_Multiplayer_Game::EndMultiplayerMatch();
        if (Asura_Network::IsServer())


        {
            Sniper2_Multiplayer_Game::CheckMultiplayerMatchStatus();
        }
    }

    s_xPlayerCheckpointData.Release();

    Sniper2_PlayerStats_System::IncrementStat(SNIPER2_SD_TIME_PLAYED, Asura_Maths::FloatToInt_Chop(Sniper2_Game_Core::GetMatchTimeElapsed()));
    Sniper2_Game_Core::SetGameStartTime(0.0f);


    Sniper2_Game_Core::Shutdown();
}



// match: 0x014EF290
void Sniper2_Game::EnterStateLoading()
{

    Sniper2_Core::Reset();




    Sniper2_Cheat_System::Initialise();


    Asura_Network::SetReadyForMessages(false);

    s_bLoadingImageSet = false;
    s_uLoadingImageHash = 0;






































































    Asura_AsyncLoader::SetAutoFinish(Sniper2_Settings::IsSinglePlayer());
    Asura_AsyncLoader::SetLoadingScreen(NULL, 0, false);
    Asura_AsyncLoader::AddFile(Sniper2_Settings::GetLevelName());



    Asura_AsyncLoader::BeginLoad(uASURA_RESOURCE_BANK_HASH_INGAME, szASURA_RESOURCE_BANK_NAME_INGAME, 3);


    if (!Sniper2_Settings::GetDifficultyBPAI())
    {
        Sniper2_Settings::SetDifficultyBP(uSNIPER2_BLUEPRINT_NAME_DIFFICULTY_MEDIUM);
    }

    if (s_bContinueFromCheckPoint)
    {
        Sniper2_PlayerProfileLoadAndSave::RequestCheckPointLoad();
    }


    s_bPlayingTutorial = Sniper2_Settings::GetBaseMissionHashID() == uSNIPER2_MISSION_HASH_TUTORIAL;







}
// match: 0x014EF460
void Sniper2_Game::ExecuteStateLoading()
{
    if (!ValidateNetworkConnection())
    {
        return;
    }


    Asura_CommandConsole::Update();


    Asura_AsyncLoader::Update();

    Sniper2_PlayerProfileLoadAndSave::Update();

    if (!Asura_AsyncLoader::IsLoading() && !Sniper2_PlayerProfileLoadAndSave::IsActive())
    {
        __Asura_OutputToDebugger("Loading finished.\n");
        RequestState(SNIPER2_GAMESTATE_WAITFORGUID);
    }
    else














    {
        Asura_Network::Update();

        if (Asura_Network::IsReadyForMessages())
        {
            Asura_Network::EndOfFrameUpdate();
        }
    }


    if (s_bContinueFromCheckPoint && Sniper2_FrontEnd_LoadingScreen::GetRecievedCheckpointData())
    {
        Asura_AsyncLoader::SetLoadingScreenEnabled(true);
    }
}

// match: 0x014EF5E0
void Sniper2_Game::ExitStateLoading()
{
    Sniper2_Game_Core::ResetProcessingPlayerRequest();
}




// match: 0x014EF670
void Sniper2_Game::EnterStateWaitForGuid()
{
    s_fTimeout = 60.0f;
}
// match: 0x014EF6C0
void Sniper2_Game::ExecuteStateWaitForGuid()
{
    if (!ValidateNetworkConnection())
    {
        return;
    }

    Asura_AsyncLoader::Update();




    Asura_CommandConsole::Update();

    if (Asura_Input::CheckKeyStrike(VK_ESCAPE, 0, 0))
    {
        Terminate(ASURA_NDR_UNKNOWN);

        return;
    }
    Asura_Network::Update();
    Asura_Network::FlushBufferedMessages();
    if (Asura_Network::IsWaitingForClientGuid())
    {
        s_fTimeout -= Asura_Timers::GetFrameTime();
        if (s_fTimeout <= 0.0f)
        {
            Terminate(ASURA_NDR_TIMEOUT);
        }

        return;
    }
    RequestState(SNIPER2_GAMESTATE_WAITFORPLAYER);


}
// match: 0x014EF7B0
void Sniper2_Game::ExitStateWaitForGuid()
{
}




// match: 0x014EF7E0
void Sniper2_Game::EnterStateWaitForPlayer()
{

















    Sniper2_Game_Core::BeginPlayerInitialisation();

    if (Asura_Network::IsServer())
    {
        Sniper2_Server::BeginClientInitialisation();
    }
}
// match: 0x014EF840
void Sniper2_Game::ExecuteStateWaitForPlayer()
{
    if (!ValidateNetworkConnection())
    {
        return;
    }

    Asura_AsyncLoader::Update();

    Sniper2_PlayerProfileLoadAndSave::Update();


    Asura_CommandConsole::Update();


    if (Asura_Network::IsServer())
    {
        Sniper2_Server::UpdateClientInitialisation();
    }



    Sniper2_Player *pxPlayer = Sniper2_Game_Core::GetPlayer();
    if (pxPlayer != NULL)

    {
        bool bConfirmedLoadout = pxPlayer->ConfirmedLoadout();






        bool bNoPlayerInputTest = false;







        if (bConfirmedLoadout || bNoPlayerInputTest)
        {
            if (Asura_Network::IsServer())
            {
                RequestState(SNIPER2_GAMESTATE_WAITFORCLIENTS);
            }
            else
            {
                RequestState(SNIPER2_GAMESTATE_JOINING);
            }
        }
    }

    Asura_Network::Update();
    Asura_Network::FlushBufferedMessages();
}
// match: 0x014EF970
void Sniper2_Game::ExitStateWaitForPlayer()
{
    Sniper2_Player *pxPlayer = Sniper2_Game_Core::GetPlayer();
    if (pxPlayer != NULL)
    {
        pxPlayer->SendLoadoutConfirmMessage();
    }
}



// match: 0x014EF9D0
void Sniper2_Game::EnterStateWaitForClients()
{


    Sniper2_Settings::SetIsGameEnding(false);
    Sniper2_Game_Core::SetGameEndTime(0.0f);
}
// match: 0x014EFAB0
void Sniper2_Game::ExecuteStateWaitForClients()
{
    if (!ValidateNetworkConnection())

    {
        return;
    }

    Asura_AsyncLoader::Update();


    Asura_CommandConsole::Update();


    Asura_Network::Update();
    Asura_Network::FlushBufferedMessages();

    ASURA_ASSERT(Asura_Network::IsServer(), "Clients shouldn't be able to get here");

    Sniper2_Server::UpdateClientInitialisation();

    if (!Sniper2_Server::AnyClientsWaiting())
    {
        RequestState(SNIPER2_GAMESTATE_FINISHINGINITIALISATION);
    }
}
// match: 0x014EFBA0
void Sniper2_Game::ExitStateWaitForClients()
{
    Sniper2_Game_Core::EndPlayerInitialisation();

    Asura_AsyncLoader::SetUserReadyToContinue(true);
}





// match: 0x014EFC00
void Sniper2_Game::EnterStateJoining()
{
    s_fTimeout = g_fJoinGameTimeOut;



    Sniper2_Settings::SetIsGameEnding(false);
    Sniper2_Game_Core::SetGameEndTime(0.0f);
}
// match: 0x014EFC70
void Sniper2_Game::ExecuteStateJoining()
{
    ASURA_ASSERT(!Asura_Network::IsServer(), "not valid on servers");

    if (!ValidateNetworkConnection())

    {
        return;
    }

    Asura_AsyncLoader::Update();


    Asura_CommandConsole::Update();


    Asura_Network::Update();

    if (Asura_Network::IsReadyForMessages())
    {
        Asura_Network::EndOfFrameUpdate();
    }
    else
    {
        Asura_Network::FlushBufferedMessages();
    }



    Sniper2_Player *pxPlayer = Sniper2_Game_Core::GetPlayer();
    if (pxPlayer != NULL && pxPlayer->IsInitialised())

    {
        if (!Sniper2_Game_Core::GetPlayerInitialised())
        {
            Sniper2_Game_Core::EndPlayerInitialisation();
        }


        if (Sniper2_Game_Core::HasGameStarted())
        {
            RequestState(SNIPER2_GAMESTATE_FINISHINGINITIALISATION);
        }

        return;
    }

    s_fTimeout -= Asura_Timers::GetFrameTime();
    if (s_fTimeout <= 0.0f)
    {
        Terminate(ASURA_NDR_TIMEOUT);
    }

}
// match: 0x014EFEA0
void Sniper2_Game::ExitStateJoining()
{
    Asura_AsyncLoader::SetUserReadyToContinue(true);
}



// match: 0x014EFEF0
void Sniper2_Game::EnterStateFinishingInitialisation()
{
    Sniper2_Game_Core::Initialise();


    Sniper2_Rewards_System::ClearRewardPopUpQueue();

    if (Sniper2_Settings::IsMultiPlayer())
    {
        Sniper2_Multiplayer_Game::BeginMultiplayerMatch();
    }
}
// match: 0x014EFF80
void Sniper2_Game::ExecuteStateFinishingInitialisation()
{
    if (!ValidateNetworkConnection())
    {
        return;
    }

    Asura_AsyncLoader::Update();

    if (Asura_Network::IsServer())
    {
        Sniper2_Server::UpdateClientInitialisation();
    }

    Asura_Network::Update();

    if (Asura_Network::IsServer())
    {
        Asura_Network::EndOfFrameUpdate();
    }
    else
    {
        Asura_Network::FlushBufferedMessages();
    }

    if (Asura_AsyncLoader::IsComplete())

    {
        bool bFlyCam = Sniper2_Player::IsFlyCamEnabled();
        if (!bFlyCam)


        {
            InitialStreamingTextureLoad();
        }


        RequestState(SNIPER2_GAMESTATE_STARTINGPLAYING);
    }
}
// match: 0x014F0050
void Sniper2_Game::ExitStateFinishingInitialisation()
{
    CleanUpLoadingScreenAssets();
}



// match: 0x014F00A0
void Sniper2_Game::EnterStateStartingPlaying()
{

    if (s_bContinueFromCheckPoint)

    {
        Sniper2_Game_Core::SaveLevelStartBlock();


        unsigned int uCheckpointMissionHashID = Sniper2_PlayerProfileLoadAndSave::GetCheckpointLoadedMissionHashID();
        unsigned int uCurrentMissionHashID = Sniper2_Settings::GetBaseMissionHashID();
        if (uCheckpointMissionHashID != 0 && uCheckpointMissionHashID == uCurrentMissionHashID)

        {
            Sniper2_Game_Core::RequestLoadCheckPointBlock();
        }
        else

        {
            Sniper2_PlayerProfileLoadAndSave::GetCheckpointBlock().Clear(false);
        }
    }
    else
    {
        if (!s_bCheckpointRestart)

        {
            if (!s_bLevelRestart)
            {
                Sniper2_Game_Core::SaveLevelStartBlock();
            }

            Sniper2_PlayerProfileLoadAndSave::GetCheckpointBlock().Clear(false);
        }
    }


    if (!s_bContinueFromCheckPoint)
    {
        Asura_FullScreenSFX_System::CancelFade();

        Asura_FullScreenSFX_System::BeginFade(Asura_FullScreenSFX_System::FADE_FROM_COLOUR, 1.5f, 0xFF000000, Asura_FullScreenSFX_System::EFFECT_FADE_SCREEN, true);
    }

    s_bCheckpointRestart = false;
    s_bLevelRestart = false;
    s_bContinueToNextLevel = false;
    s_bContinueFromCheckPoint = false;


    Sniper2_Game_Core::UpdateCheckpointSaveExistence();






    if (Asura_Network::IsExternalNetworkActive() && !Asura_Network::IsServer())
    {
        Asura_NetTransport_System::GetMachineInfoFromIndex(0)->ResetPacketLossStats();
    }





}
// match: 0x014F0300
void Sniper2_Game::ExecuteStateStartingPlaying()
{
    if (!ValidateNetworkConnection())
    {
        return;
    }

    Asura_AsyncLoader::Update();

    Asura_FullScreenSFX_System::Update();

    if (Asura_FullScreenSFX_System::IsFadeComplete())
    {
        RequestState(SNIPER2_GAMESTATE_PLAYING);
    }
}
// match: 0x014F0380
void Sniper2_Game::ExitStateStartingPlaying()
{
}



// match: 0x014F03B0
void Sniper2_Game::EnterStatePlaying()
{

    Asura_AsyncLoader::Finish();

    {









        static unsigned int auPlayerActorGuids[2];
        ASURA_ASSERT(Sniper2_ServerEntity_PlayerInfo::GetList()->GetNumEntries() <= 2, "");
        unsigned int uNumPlayerActorGuids = 0;
        for (Asura_Hashed_List_ConstIt<Sniper2_ServerEntity_PlayerInfo> xIt(Sniper2_ServerEntity_PlayerInfo::GetList(), true); !xIt.Done(); xIt.Next())
        {
            auPlayerActorGuids[uNumPlayerActorGuids++] = xIt.GetCurrent()->GetPuppetGuid();
        }

        Asura_ServerEntity_DebugWaypointTrigger::SetTriggeringGuids(auPlayerActorGuids, uNumPlayerActorGuids);
    }




    Asura_FullScreenSFX_System::BeginFade(Asura_FullScreenSFX_System::FADE_FROM_COLOUR, 1.0f, 0xFF000000, Asura_FullScreenSFX_System::EFFECT_FADE_SCREEN, true);
}
// match: 0x014F0590
void Sniper2_Game::ExecuteStatePlaying()
{
    if (!ValidateNetworkConnection())
    {
        return;
    }

    if (Asura_Network::IsServer())
    {
        Sniper2_Server::UpdateClientInitialisation();
    }

    Sniper2_Game_Core::Update();

    if (Sniper2_Settings::IsMultiPlayer() && Asura_Network::IsServer())

    {
        Sniper2_Multiplayer_Game::CheckMultiplayerMatchStatus();
    }








    if (Sniper2_Settings::GetIsGameEnding())
    {
        if (!Asura_FullScreenSFX_System::IsFadeActive() && !s_xMessageEndLevel.GetDisableFade())


        {
            Asura_FullScreenSFX_System::BeginFade(Asura_FullScreenSFX_System::FADE_TO_COLOUR, 3.0f, 0xFF000000, Asura_FullScreenSFX_System::EFFECT_FADE_SCREEN, true);
        }
        if (Asura_FullScreenSFX_System::IsFadeComplete() || s_xMessageEndLevel.GetDisableFade())
        {
            EndGame();
        }
    }



    if (Sniper2_Core::GetPadRemovalTimer() >= Sniper2_Core::GetMaxPadRemovalTime())
    {
        if (!Sniper2_FrontEnd_InGame::IsPauseMenuOpen(false))
        {
            Sniper2_FrontEnd_InGame::RequestPauseMenu();
        }
    }

}
// match: 0x014F07F0
void Sniper2_Game::ExitStatePlaying()
{



    Sniper2_Game_Core::ClearCheckPointSaveRequest();
}



// match: 0x014F0880
void Sniper2_Game::EnterStateResetting()
{

    if (Asura_Network::IsServer())





    {
        for (Asura_Hashed_List_It<Sniper2_ServerEntity_PlayerInfo> xIt(Sniper2_ServerEntity_PlayerInfo::GetList(), true);
             !xIt.Done(); xIt.Next())
        {
            Sniper2_ServerEntity_PlayerInfo *pxCurrent = xIt.GetCurrent();
            if (pxCurrent != NULL)
            {
                pxCurrent->GetStats().Reset();
            }
        }

        Asura_Network::SetReadyForMessages(false);
        Sniper2_Server::SendRestartMessage();
    }
    else

    {
        Asura_LoadAndSave::ResetBeforeLoad();
    }


    Sniper2_Player *pxPlayer = Sniper2_Game_Core::GetPlayer();
    if (pxPlayer != NULL)
    {
        pxPlayer->Reset();
    }


    if (Sniper2_Settings::IsMultiPlayer())
    {
        Sniper2_Multiplayer_Game::Reset();
    }


    Asura_GUIMenu_System::CloseAllMenuPages(false);
}
// match: 0x014F0A10
void Sniper2_Game::ExecuteStateResetting()
{
    if (!ValidateNetworkConnection())
    {
        return;
    }

    if (Asura_Network::IsServer())
    {
        Sniper2_Server::UpdateClientInitialisation();
    }

    Sniper2_Game_Core::Update();

    RequestState(SNIPER2_GAMESTATE_RESTARTING);
}
// match: 0x014F0A90
void Sniper2_Game::ExitStateResetting()
{
}



// match: 0x014F0AC0
void Sniper2_Game::EnterStateRestarting()
{
    if (Sniper2_Settings::IsMultiPlayer())

    {
        Asura_GUIMenu_MessageBox_System::CloseAllMessageBoxes();
    }
}
// match: 0x014F0B20
void Sniper2_Game::ExecuteStateRestarting()
{
    if (!ValidateNetworkConnection())
    {
        return;
    }

    if (Asura_Network::IsServer())
    {
        Sniper2_Server::UpdateClientInitialisation();
    }

    bool bLoadedOK;
    if (s_bCheckpointRestart)
    {
        bLoadedOK = Sniper2_Game_Core::LoadCheckPointBlock();
    }
    else
    {
        bLoadedOK = Sniper2_Game_Core::LoadLevelStartBlock();
    }

    if (Asura_Network::IsServer())
    {
        if (bLoadedOK)
        {
            RequestState(SNIPER2_GAMESTATE_WAITFORCLIENTS);
        }
        else


        {
            s_bCheckpointRestart = false;




            Terminate(ASURA_NDR_UNKNOWN);
        }
    }

    else
    {
        RequestState(SNIPER2_GAMESTATE_JOINING);
    }

    Sniper2_Game_Core::ResetProcessingPlayerRequest();
}
// match: 0x014F0C00
void Sniper2_Game::ExitStateRestarting()
{
    Sniper2_Game_Core::BeginPlayerInitialisation();

    if (Asura_Network::IsServer())
    {
        Sniper2_Server::BeginClientInitialisation();
    }
}



// match: 0x014F0C60
void Sniper2_Game::EnterStateFinishingPlaying()
{
    unsigned int uEndGameState = s_xMessageEndLevel.GetEndGameState();
    bool bCompletedGame = uEndGameState != 3;
    bool bIsSuccess = s_xMessageEndLevel.GetIsSuccess();
    unsigned int uMessageHashID = s_xMessageEndLevel.GetTextHashID();

    Sniper2_Game_Core::StartEndGame(bIsSuccess, uMessageHashID, uEndGameState, bCompletedGame);


    Asura_GUIMenu_System::CloseAllMenuPages(true);

    Asura_Cutscene_System::StopAllCutscenes();

    Sniper2_FrontEnd_InGame::ClearPageRequests();


    Asura_FullScreenSFX_System::Reset();

    Asura_FullScreenSFX_System::BeginFade(Asura_FullScreenSFX_System::FADE_TO_COLOUR, 0.0f, 0xFF000000, Asura_FullScreenSFX_System::EFFECT_FADE_WORLD, true);

    if (Sniper2_Settings::IsMultiPlayer())
    {
        Sniper2_Multiplayer_Game::EndMultiplayerMatch();
    }


    if (bIsSuccess)
    {
        const Asura_Blueprint *pxLevel = Asura_Blueprint_System::GetBlueprintByHashID(uSNIPER2_BP_TYPE_DLC_LEVELS, Sniper2_Settings::GetBaseMissionHashID());
        if (pxLevel != NULL)
        {
            unsigned int uUnlockBP = pxLevel->GetParameterAsHash(uSNIPER2_BP_PARAM_LOADOUT_UNLOCK, 0);
            if (uUnlockBP != 0)
            {
                Sniper2_Settings::GetPlayerProfile().GetGeneralGameSettings().UnlockWeaponsFromBP(uUnlockBP);
            }
            else
            {
                Sniper2_Settings::GetPlayerProfile().GetGeneralGameSettings().ClearRecentUnlockWeapons();
            }
        }


        unsigned int uCurrentMission = Sniper2_Settings::GetBaseMissionHashID();
        unsigned int uNextMission = 0;
        int iCurrentMissionIndex = Sniper2_Asset_MetaData_Level::FindCampaignMissionIndex(uCurrentMission, false);
        int iLastCampaignMission = Sniper2_Asset_MetaData_Level::GetNumberOfCampaignMissions(false) - 1;

        if (iCurrentMissionIndex >= 0 && iCurrentMissionIndex < iLastCampaignMission)
        {
            uNextMission = Sniper2_Asset_MetaData_Level::GetCampaignMissionByIndex(iCurrentMissionIndex + 1, false);
        }


        if (uNextMission != 0)
        {
            Sniper2_Settings::GetPlayerProfile().GetGeneralGameSettings().SetCampaignCurrentMission(uNextMission);
        }

        if (iCurrentMissionIndex >= 0)
        {
            if (Sniper2_Settings::IsSinglePlayer())


            {
                if (Sniper2_Settings::GetDifficultyBPAI()->GetHashID() == uSNIPER2_BLUEPRINT_NAME_DIFFICULTY_HARD && Sniper2_Settings::GetDifficultyBPTactical()->GetHashID() == uSNIPER2_BLUEPRINT_NAME_DIFFICULTY_HARD && Sniper2_Settings::GetDifficultyBPWeapon()->GetHashID() == uSNIPER2_BLUEPRINT_NAME_DIFFICULTY_HARD)
                {
                    Sniper2_Settings::GetPlayerProfile().GetGeneralGameSettings().SetLevelCompletedOnHard(iCurrentMissionIndex);
                }



                unsigned int uPreviousScore = Sniper2_Settings::GetPlayerProfile().GetGeneralGameSettings().GetLevelHighestScore(iCurrentMissionIndex);
                unsigned int uNewScore = Sniper2_Leaderboards::GetStatResultById(SNIPER2_STATID_TOTAL_MISSION_SCORE, ASURA_GUID_UNREGISTERED);
                if (uNewScore > uPreviousScore)
                {
                    Sniper2_Settings::GetPlayerProfile().GetGeneralGameSettings().SetLevelHighestScore(iCurrentMissionIndex, uNewScore);
                }
            }
        }

        int iCurrentOverWatchMissionIndex = Sniper2_Asset_MetaData_Level::FindCoopMissionIndex(uCurrentMission, SNIPER2_GAMETYPE_OVERWATCH);
        if (iCurrentOverWatchMissionIndex >= 0)
        {
            Sniper2_Settings::GetPlayerProfile().GetGeneralGameSettings().SetOverWatchLevelComplete(iCurrentOverWatchMissionIndex);
        }

        Sniper2_Rewards_System::HandleEvent(uSNIPER2_EVENT_LEVELCOMPLETE, 0);


        Sniper2_PlayerStats_System::IncrementStat(SNIPER2_SD_TIME_PLAYED, Asura_Maths::FloatToInt_Chop(Sniper2_Game_Core::GetMatchTimeElapsed()));
        Sniper2_Game_Core::SetGameStartTime(0.0f);

        Sniper2_PlayerProfileLoadAndSave::RequestControlConfigSave(false);
    }


    s_bAlreadyPromptedToReturnToLobby = false;
}
// match: 0x014F11C0
void Sniper2_Game::ExecuteStateFinishingPlaying()
{
    if (!ValidateNetworkConnection())
    {
        return;
    }


    Sniper2_Game_Core::Update();


    if (Sniper2_Settings::IsMultiPlayer())
    {
        if (Sniper2_Multiplayer_Game::CheckOtherPlayerBackInLobby() && !s_bAlreadyPromptedToReturnToLobby)
        {
            Sniper2_GUIMenu_MessageBox_Confirm::GetInstance().OpenConfirmExecute(Sniper2_Core::QuitToFrontEnd, NULL, Asura_GUIMenu_MessageBox::BUTTON_YESNO, false);
            Sniper2_GUIMenu_MessageBox_Confirm::GetInstance().SetConfirmationText(uSNIPER2_MSGBOX_RETURN_TO_LOBBY);
            s_bAlreadyPromptedToReturnToLobby = true;
        }
    }

}
// match: 0x014F1280
void Sniper2_Game::ExitStateFinishingPlaying()
{


    Sniper2_Settings::SetIsGameEnding(false);
}



// match: 0x014F12D0
void Sniper2_Game::EnterStateTerminated()
{

    s_fTimeout = 1.0f;


    Asura_CommandConsole::Printf(L"connection terminated/failed, reason = %S", GetTextFromNDR(s_iNetworkDisconnectReason));



    if (!Asura_AsyncLoader::IsComplete())

    {
        Asura_AsyncLoader::SetUserReadyToContinue(true);

        if (Asura_AsyncLoader::IsLoading())
        {
            if (!Asura_AsyncLoader::IsAborting())
            {
                Asura_AsyncLoader::Abort();
            }

            while (Asura_AsyncLoader::IsLoading())
            {
                Asura_AsyncLoader::Update();
            }

            Asura_AsyncLoader::Finish();
            Asura_AsyncLoader::ClearAbortFlag();
        }


        CleanUpLoadingScreenAssets();
    }
}
// match: 0x014F1680
void Sniper2_Game::ExecuteStateTerminated()
{
    s_fTimeout -= Asura_Timers::GetFrameTime();
    if (Asura_AsyncLoader::IsLoading())

    {
        Asura_AsyncLoader::Update();
        return;
    }

    if (s_fTimeout <= 0.0f)

    {
        if (Asura_Lobby_System::IsInitialised())

        {
            Sniper2_Core::RequestState(SNIPER2_GAMESTATE_DEDICATEDLOBBY);

            return;
        }


        if (IsContinueToNextLevel())
        {
            Sniper2_Core::RequestState(SNIPER2_GAMESTATE_ROTATING);
            s_bContinueToNextLevel = false;

            return;
        }
        if (Sniper2_Settings::GetIsUsingGameFrontEnd())
        {
            Sniper2_Core::RequestState(SNIPER2_GAMESTATE_FRONT_END);


            return;
        }
        Sniper2_Core::RequestState(SNIPER2_GAMESTATE_FRONT_END_DEVELOPMENT);
    }









}
// match: 0x014F17B0
void Sniper2_Game::ExitStateTerminated()
{

    Asura_AsyncLoader::Finish();


    Sniper2_Core::Reset();
    Asura_Resource_System::DestroyResourceBank(uASURA_RESOURCE_BANK_HASH_INGAME);
}





// match: 0x014F1810
void Sniper2_Game::RequestState(SNIPER2_GAMESTATE eState)
{

    s_ePendingState = eState;
}

// match: 0x014F1850
const char *Sniper2_Game::GetStateString(SNIPER2_GAMESTATE eState)
{


    switch (eState)
    {
        case SNIPER2_GAMESTATE_INVALID: return "SNIPER2_GAMESTATE_INVALID";
        case SNIPER2_GAMESTATE_LOADING: return "SNIPER2_GAMESTATE_LOADING";
        case SNIPER2_GAMESTATE_WAITFORGUID: return "SNIPER2_GAMESTATE_WAITFORGUID";
        case SNIPER2_GAMESTATE_WAITFORPLAYER: return "SNIPER2_GAMESTATE_WAITFORPLAYER";
        case SNIPER2_GAMESTATE_WAITFORCLIENTS: return "SNIPER2_GAMESTATE_WAITFORCLIENTS";
        case SNIPER2_GAMESTATE_JOINING: return "SNIPER2_GAMESTATE_JOINING";
        case SNIPER2_GAMESTATE_FINISHINGINITIALISATION: return "SNIPER2_GAMESTATE_FINISHINGINITIALISATION";
        case SNIPER2_GAMESTATE_STARTINGPLAYING: return "SNIPER2_GAMESTATE_STARTINGPLAYING";
        case SNIPER2_GAMESTATE_PLAYING: return "SNIPER2_GAMESTATE_PLAYING";
        case SNIPER2_GAMESTATE_RESETTING: return "SNIPER2_GAMESTATE_RESETTING";
        case SNIPER2_GAMESTATE_RESTARTING: return "SNIPER2_GAMESTATE_RESTARTING";
        case SNIPER2_GAMESTATE_FINISHINGPLAYING: return "SNIPER2_GAMESTATE_FINISHINGPLAYING";
        case SNIPER2_GAMESTATE_TERMINATED: return "SNIPER2_GAMESTATE_TERMINATED";
        default: ASURA_ASSERT(0, "Invalid state");
    }
    return "";
}



// match: 0x014F1A00
void Sniper2_Game::CheckForStateChange()
{
    if (s_ePendingState == s_eState)
    {
        return;
    }


    switch (s_eState)
    {

        case SNIPER2_GAMESTATE_INVALID:
        {
            break;
        }
        case SNIPER2_GAMESTATE_LOADING:
        {
            ExitStateLoading();
            break;
        }
        case SNIPER2_GAMESTATE_WAITFORGUID:
        {
            ExitStateWaitForGuid();
            break;
        }
        case SNIPER2_GAMESTATE_WAITFORPLAYER:
        {
            ExitStateWaitForPlayer();
            break;
        }
        case SNIPER2_GAMESTATE_WAITFORCLIENTS:
        {
            ExitStateWaitForClients();
            break;
        }
        case SNIPER2_GAMESTATE_JOINING:
        {
            ExitStateJoining();
            break;
        }
        case SNIPER2_GAMESTATE_FINISHINGINITIALISATION:
        {
            ExitStateFinishingInitialisation();
            break;
        }
        case SNIPER2_GAMESTATE_STARTINGPLAYING:
        {
            ExitStateStartingPlaying();
            break;
        }
        case SNIPER2_GAMESTATE_PLAYING:
        {
            ExitStatePlaying();
            break;
        }
        case SNIPER2_GAMESTATE_RESETTING:
        {
            ExitStateResetting();
            break;
        }
        case SNIPER2_GAMESTATE_RESTARTING:
        {
            ExitStateRestarting();
            break;
        }
        case SNIPER2_GAMESTATE_FINISHINGPLAYING:
        {
            ExitStateFinishingPlaying();
            break;
        }
        case SNIPER2_GAMESTATE_TERMINATED:
        {
            ExitStateTerminated();
            break;
        }
        default:
        {
            ASURA_ASSERT(false, "unhandled Sniper2_Game state");
        }
    }



    if (Asura_CommandConsole::IsConsoleDown())
    {
        Asura_CommandConsole::Hide(true, true);
    }


    s_xStateStartTick = Asura_Timers::GetCurTicks();


    const bool bWasTerminate = s_ePendingState == SNIPER2_GAMESTATE_TERMINATED;
    switch (s_ePendingState)
    {

        case SNIPER2_GAMESTATE_INVALID:
        {
            break;
        }
        case SNIPER2_GAMESTATE_LOADING:
        {
            EnterStateLoading();
            break;
        }
        case SNIPER2_GAMESTATE_WAITFORGUID:
        {
            EnterStateWaitForGuid();
            break;
        }
        case SNIPER2_GAMESTATE_WAITFORPLAYER:
        {
            EnterStateWaitForPlayer();
            break;
        }
        case SNIPER2_GAMESTATE_WAITFORCLIENTS:
        {
            EnterStateWaitForClients();
            break;
        }
        case SNIPER2_GAMESTATE_JOINING:
        {
            EnterStateJoining();
            break;
        }
        case SNIPER2_GAMESTATE_FINISHINGINITIALISATION:
        {
            EnterStateFinishingInitialisation();
            break;
        }
        case SNIPER2_GAMESTATE_STARTINGPLAYING:
        {
            EnterStateStartingPlaying();
            break;
        }
        case SNIPER2_GAMESTATE_PLAYING:
        {
            EnterStatePlaying();
            break;
        }
        case SNIPER2_GAMESTATE_RESETTING:
        {
            EnterStateResetting();
            break;
        }
        case SNIPER2_GAMESTATE_RESTARTING:
        {
            EnterStateRestarting();
            break;
        }
        case SNIPER2_GAMESTATE_FINISHINGPLAYING:
        {
            EnterStateFinishingPlaying();
            break;
        }
        case SNIPER2_GAMESTATE_TERMINATED:
        {
            EnterStateTerminated();
            break;
        }

        default:
        {
            ASURA_ASSERT(false, "unhandled Sniper2_Game state");
        }
    }





    if (!bWasTerminate && s_ePendingState == SNIPER2_GAMESTATE_TERMINATED)
    {
        EnterStateTerminated();
    }

    s_eState = s_ePendingState;
}


// match: 0x014F1D80
bool Sniper2_Game::ValidateNetworkConnection()
{
    if (!Asura_Network::IsNetworkInitialised())
    {
        Terminate(ASURA_NDR_UNKNOWN);
        return false;
    }


    if (Asura_Lobby_System::IsInitialised())
    {
        bool bIsError = Asura_Lobby_System::GetErrorCode() != 0;

        if (bIsError && Asura_Lobby_System::GetErrorCode() == 2 && Sniper2_Settings::GetIsGameEnding())
        {
            bIsError = false;
        }
        if (bIsError)

        {
            Asura_Lobby_System::SetDontReturnToLobbyOnce(true);
            Terminate(Asura_Lobby_System::GetErrorCode());
            return false;
        }
    }



    if (Asura_Network::GetReasonForDisconnection() || (!Asura_Network::IsConnectionOkay() && !Asura_Network::IsWaitingForConnection()))






    {
        if (Asura_Lobby_System::GetLobby() && (Asura_Lobby_System::IsMigratingGame() || Asura_Network::GetReasonForDisconnection() == ASURA_NDR_SERVERQUIT))
        // RULE-EXCEPTION: R17, the target has the jmp over an else after an empty then-block (PDB line 1717)
        {
        }
        else

        {
            Terminate(Asura_Network::GetReasonForDisconnection());
            return false;
        }
    }

    return true;
}

// match: 0x014F1F50
void Sniper2_Game::Terminate(int iNetworkDisconnectReason)
{
    s_iNetworkDisconnectReason = iNetworkDisconnectReason;
    RequestState(SNIPER2_GAMESTATE_TERMINATED);
}
// match: 0x014F1FB0
void Sniper2_Game::Restart(bool bFromCheckpoint)
{
    s_bCheckpointRestart = bFromCheckpoint;
    s_bLevelRestart = !bFromCheckpoint;
    Restart();
}
// match: 0x014F2020
void Sniper2_Game::ContinueFromCheckPoint()
{
    s_bContinueFromCheckPoint = true;
}
// match: 0x014F2060
void Sniper2_Game::Restart()
{
    RequestState(SNIPER2_GAMESTATE_RESETTING);
}
// match: 0x014F20B0
void Sniper2_Game::EndGame()
{
    RequestState(SNIPER2_GAMESTATE_FINISHINGPLAYING);
}
// match: 0x014F2100
void Sniper2_Game::ContinueToNextLevel()
{

    s_bContinueToNextLevel = true;
    Terminate(ASURA_NDR_NOTDISCONNECTED);

}
// match: 0x014F2160
void Sniper2_Game::UpdateDisconnectionReason()
{
    if (s_ePendingState == SNIPER2_GAMESTATE_TERMINATED || s_eState == SNIPER2_GAMESTATE_TERMINATED)
    {
        s_iNetworkDisconnectReason = Asura_Network::GetReasonForDisconnection();
    }
}
// match: 0x014F21D0
void Sniper2_Game::ClearReasonForDisconnection()
{
    s_iNetworkDisconnectReason = ASURA_NDR_NOTDISCONNECTED;
}
// match: 0x014F2210
bool Sniper2_Game::ShouldShowConnectionMenu()
{
    switch (s_eState)
    {
        case SNIPER2_GAMESTATE_WAITFORGUID:
            return !Asura_Network::IsServer();

        case SNIPER2_GAMESTATE_WAITFORCLIENTS:
        case SNIPER2_GAMESTATE_JOINING:
            return !Asura_Network::IsServer() && s_bShouldShowJoinScreen;

        case SNIPER2_GAMESTATE_TERMINATED:
            return true;
        default:
            break;
    }

    return false;
}
// match: 0x014F2320
void Sniper2_Game::WritePlayerCheckpointInfoToStream(Asura_Chunk_Stream &xStream)
{

    xStream << s_xPlayerCheckpointData.GetSize();


    for (unsigned int u = 0; u < s_xPlayerCheckpointData.GetSize(); u++)
    {
        const Sniper2_LoadingScreen_StartPoint &xStartPoint = s_xPlayerCheckpointData[u];

        xStream << xStartPoint.m_xPosition;
        xStream << xStartPoint.m_xAimDirection;
        xStream << xStartPoint.m_ePlayerSlot;
    }
}
// match: 0x014F23F0
void Sniper2_Game::ReadPlayerCheckpointInfoFromStream(Asura_Chunk_Stream &xStream)
{
    if (s_xPlayerCheckpointData.GetSize() > 0)
    {
        s_xPlayerCheckpointData.Release();
    }


    unsigned int uDataCount = 0;
    xStream >> uDataCount;
    s_xPlayerCheckpointData.Reserve(uDataCount);


    for (unsigned int u = 0; u < uDataCount; u++)
    {
        Sniper2_LoadingScreen_StartPoint xNewStartPoint;

        xStream >> xNewStartPoint.m_xPosition;
        xStream >> xNewStartPoint.m_xAimDirection;
        unsigned int uPlayerSlot = 0;
        xStream >> uPlayerSlot;
        xNewStartPoint.m_ePlayerSlot = static_cast<PlayerSlot>(uPlayerSlot);

        s_xPlayerCheckpointData.PushBack(xNewStartPoint);
    }
}


// match: 0x014F2570
// stop: relocation CRC 0xA36285CE vs 0x5BF8EFFF (bytes and referents exact; the target's ucIgnore scope is 3 later and its jump tables one $LN later: an empty constant-condition block before the switch, contents unknown)
void Sniper2_Game::Render()
{
    Asura_Render::BeginFrame();

    ShouldShowConnectionMenu();





    switch (s_eState)
    {
        case SNIPER2_GAMESTATE_LOADING:
        case SNIPER2_GAMESTATE_WAITFORGUID:
        case SNIPER2_GAMESTATE_WAITFORPLAYER:
        {
            Asura_AsyncLoader::Render();
            break;
        }


        case SNIPER2_GAMESTATE_WAITFORCLIENTS:
        case SNIPER2_GAMESTATE_JOINING:
        case SNIPER2_GAMESTATE_FINISHINGINITIALISATION:
        case SNIPER2_GAMESTATE_STARTINGPLAYING:
        {
            Asura_DebugText::AddTextBlock(10, 10, 0xFFFFFFFF, 0, "State time: %.02f secs", Asura_Timers::TicksToSeconds(Asura_Timers::GetElapsedTicks(s_xStateStartTick)));
            switch (s_eState)
            {
                case SNIPER2_GAMESTATE_WAITFORGUID:
                    Asura_DebugText::AddTextBlock(10, 11, 0xFFFFFFFF, 0, "State: Waiting for GUID");
                    break;
                case SNIPER2_GAMESTATE_WAITFORCLIENTS:
                    Asura_DebugText::AddTextBlock(10, 11, 0xFFFFFFFF, 0, "State: Waiting for clients");
                    break;
                case SNIPER2_GAMESTATE_JOINING:
                    Asura_DebugText::AddTextBlock(10, 11, 0xFFFFFFFF, 0, "State: Joining");
                    break;
                case SNIPER2_GAMESTATE_FINISHINGINITIALISATION:
                    Asura_DebugText::AddTextBlock(10, 11, 0xFFFFFFFF, 0, "State: Finishing Initialisation");
                    break;
                case SNIPER2_GAMESTATE_STARTINGPLAYING:
                    Asura_DebugText::AddTextBlock(10, 11, 0xFFFFFFFF, 0, "State: Starting Playing");
                    break;
                default:
                    break;
            }


            Asura_Render::ClearScreen(0xFF000000);
            Asura_AsyncLoader::Render();
            break;
        }
        case SNIPER2_GAMESTATE_PLAYING:
        case SNIPER2_GAMESTATE_FINISHINGPLAYING:
        {
            Sniper2_Game_Core::Render();
            break;
        }
        case SNIPER2_GAMESTATE_RESETTING:
        {
            Sniper2_Game_Core::Render();
            Asura_Render::ClearScreen(0xFF000000);
            break;
        }

        case SNIPER2_GAMESTATE_RESTARTING:
        case SNIPER2_GAMESTATE_TERMINATED:
        {
            Asura_Render::ClearScreen(0xFF000000);
            break;
        }
        default:
        {
            ASURA_ASSERT(false, "unexpected state");
        }
    }


    Asura_Render::EndFrame();
}

// match: 0x014F2810
bool Sniper2_Game::Cmd_IsContinuingFromCheckpoint(bool bHelp)
{
    if (!bHelp)
    {
        Asura_CommandConsole::Printf(s_bContinueFromCheckPoint ? L"1" : L"0");
    }

    return true;
}
// match: 0x014F28A0
void Sniper2_Game::GetCameraPosAndOriForStreamingTextures(Asura_Vector_3 &xPos, Asura_Matrix_3x3 &xOri)
{




    Sniper2_ClientEntity_Actor *pxActor = Sniper2_Game_Core::GetPlayerActor();
    if (pxActor != NULL)
    {
        Sniper2_Actor_Camera *pxCam = pxActor->GetActorCamera();
        if (pxCam != NULL)

        {
            pxCam->Update();

            xPos = pxCam->GetCameraPosition();
            xOri = pxCam->GetCameraOrientation();
        }
    }
}






// data: 0x01A33CFC
static float dbg_fLoadingDistance = 3.5f;
// data: 0x01A33D00
static float dbg_fStreamingTime = 1.5f;
// data: 0x01A33D04
static unsigned int dbg_uLowestPriority = 10000;

// match: 0x014F29E0
void Sniper2_Game::InitialStreamingTextureLoad()
{


    Asura_Vector_3 xPos(0.0f, 0.0f, 0.0f);
    Asura_Matrix_3x3 xOri(Asura_Maths::IdentityMatrix3x3);

    GetCameraPosAndOriForStreamingTextures(xPos, xOri);

    Asura_Camera::SetPosition(xPos, false);
    Asura_Camera::SetOrientation(xOri, false);



    Asura_Entity_Renderable::UpdateRenderableBVH();




    const float fTempLoadingDistance = Asura_Texture_Streaming_System::GetLoadingDistance();
    Asura_Texture_Streaming_System::SetLoadingDistance(dbg_fLoadingDistance);
    Asura_Texture_Streaming_System::SetTexturePriorities();
    Asura_Texture_Streaming_System::SetLoadingDistance(fTempLoadingDistance);



    const __int64 xCount = Asura_Timers::GetCurTicks();
    float fCount = 0.0f;



    unsigned int uLowestPriority = 0;
    do
    {
        uLowestPriority = Asura_Texture_Streaming_System::LoadHighestPriorityTexture();

        const __int64 xTempCount = Asura_Timers::GetCurTicks() - xCount;
        fCount = Asura_Timers::TicksToSeconds(xTempCount);
    }
    while (uLowestPriority >= dbg_uLowestPriority && fCount < dbg_fStreamingTime);
}
// match: 0x014F2BD0
void Sniper2_Game::CleanUpLoadingScreenAssets()
{

    Sniper2_FrontEnd_InGame::ReleaseAllLoadingScreens(false);


    Sniper2_Actor_PlayerLoadoutSelector::Reset();


    Sniper2_FrontEnd_LoadingScreen::ReleaseObjectiveInfo();
    Sniper2_FrontEnd_LoadingScreen::ReleaseStartPointInfo();
    Sniper2_FrontEnd_LoadingScreen::ReleaseHintText();
}
