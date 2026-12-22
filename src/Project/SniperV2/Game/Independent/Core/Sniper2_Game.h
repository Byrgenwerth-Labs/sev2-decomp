#pragma once

#include "Core/Asura_ClassFactory.h"
#include "Core/Sniper2_Enums.h"
#include "Entity/Asura_StaticMessage_System.h"
#include "Input/Asura_ControlMap.h"
#include "Input/Asura_Input.h"
#include "Interface/Asura_CommandConsole.h"
#include "Network/Asura_Message.h"
#include "Network/Asura_Network.h"
#include "Entity/Sniper2_StaticMessage_Classes.h"
class Asura_Chunk_Stream;
template <typename T> class Asura_Collection_Vector;
class Asura_Matrix_3x3;
class Asura_Vector_3;
struct Sniper2_LoadingScreen_StartPoint;
class Sniper2_Message_EndLevel;

// guess: SNIPER2_GAMESTATE: read by 23 modules; narrowest common header (23 readers)
// pdbx: 0x24891, 4 bytes
enum SNIPER2_GAMESTATE {
    SNIPER2_GAMESTATE_INVALID = -1,
    SNIPER2_GAMESTATE_LOADING = 0,
    SNIPER2_GAMESTATE_WAITFORGUID = 1,
    SNIPER2_GAMESTATE_WAITFORPLAYER = 2,
    SNIPER2_GAMESTATE_WAITFORCLIENTS = 3,
    SNIPER2_GAMESTATE_JOINING = 4,
    SNIPER2_GAMESTATE_FINISHINGINITIALISATION = 5,
    SNIPER2_GAMESTATE_STARTINGPLAYING = 6,
    SNIPER2_GAMESTATE_PLAYING = 7,
    SNIPER2_GAMESTATE_RESETTING = 8,
    SNIPER2_GAMESTATE_RESTARTING = 9,
    SNIPER2_GAMESTATE_FINISHINGPLAYING = 10,
    SNIPER2_GAMESTATE_TERMINATED = 11,
};

// pdbx: 0x248B2, 1 bytes
class Sniper2_Game {
public:
    static void AddConsoleCmdsAndVars();
    static void Initialise();
    static void Update();
    static void Shutdown();
    static SNIPER2_GAMESTATE GetState();









    // match: 0x017BC0E0
    static SNIPER2_GAMESTATE GetPendingState() { return s_ePendingState; }
    static void Terminate(int iNetworkDisconnectReason);
    static void Restart(bool bFromCheckpoint);
private:
    static void Restart();
public:
    static void EndGame();
    // match: 0x01678CE0
    static void SetEndGameReason(const Sniper2_Message_EndLevel *pxMsgData) { s_xMessageEndLevel = *pxMsgData; }
    // match: 0x01671C60
    // stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
    static const Sniper2_Message_EndLevel &GetEndGameReason() { return s_xMessageEndLevel; }
    static void ContinueFromCheckPoint();
    static void ContinueToNextLevel();
    static void UpdateDisconnectionReason();
    // match: 0x014F1770
    static bool IsContinueToNextLevel() { return s_bContinueToNextLevel; }
    // match: 0x017BE730
    static int GetReasonForDisconnection() { return s_iNetworkDisconnectReason; }
    static void ClearReasonForDisconnection();
    static bool ShouldShowConnectionMenu();
    // match: 0x014E79E0
    static bool IsInGame() { return s_eState == SNIPER2_GAMESTATE_PLAYING; }
    // match: 0x017BF700
    static bool IsRestarting() { return s_eState == SNIPER2_GAMESTATE_RESETTING; }
    // match: 0x01585620
    static bool IsRestartFromCheckpoint() { return s_bCheckpointRestart; }
    // match: 0x0165D870
    static bool IsContinuingFromCheckpoint() { return s_bContinueFromCheckPoint; }
    // match: 0x0165B9C0
    static unsigned int GetNumberOfObjectivesToDisplayInLoadingScreen() { return s_uNumObjectiveToDisplay; }
    // match: 0x0165BA00
    static unsigned int GetNumberOfCompletedObjectivesInLoadingScreen() { return s_uNumCompletedObjectives; }
    // match: 0x0165D8B0
    static void SetNumberOfObjectivesToDisplayInLoadingScreen(unsigned int uNumberToDisplay) { s_uNumObjectiveToDisplay = uNumberToDisplay; }
    // match: 0x0165D8F0
    static void SetNumberOfCompletedObjectivesInLoadingScreen(unsigned int uNumberOfCompleted) { s_uNumCompletedObjectives = uNumberOfCompleted; }
    // match: 0x0165BA40
    static Asura_Collection_Vector<Sniper2_LoadingScreen_StartPoint> &GetPlayerCheckpointInfo() { return s_xPlayerCheckpointData; }
    static void WritePlayerCheckpointInfoToStream(Asura_Chunk_Stream &xStream);
    static void ReadPlayerCheckpointInfoFromStream(Asura_Chunk_Stream &xStream);
    static void UpdateObjectiveAndPlayerInfoForCheckpointSave();
    static bool Cmd_IsContinuingFromCheckpoint(bool bHelp);
    static bool IsPlayingTutorial();
private:
    static void EnterStateLoading();
    static void ExecuteStateLoading();
    static void ExitStateLoading();
    static void EnterStateWaitForGuid();
    static void ExecuteStateWaitForGuid();
    static void ExitStateWaitForGuid();
    static void EnterStateWaitForPlayer();
    static void ExecuteStateWaitForPlayer();
    static void ExitStateWaitForPlayer();
    static void EnterStateWaitForClients();
    static void ExecuteStateWaitForClients();
    static void ExitStateWaitForClients();
    static void EnterStateJoining();
    static void ExecuteStateJoining();
    static void ExitStateJoining();
    static void EnterStateFinishingInitialisation();
    static void ExecuteStateFinishingInitialisation();
    static void ExitStateFinishingInitialisation();
    static void EnterStateStartingPlaying();
    static void ExecuteStateStartingPlaying();
    static void ExitStateStartingPlaying();
    static void EnterStatePlaying();
    static void ExecuteStatePlaying();
    static void ExitStatePlaying();
    static void EnterStateResetting();
    static void ExecuteStateResetting();
    static void ExitStateResetting();
    static void EnterStateRestarting();
    static void ExecuteStateRestarting();
    static void ExitStateRestarting();
    static void EnterStateFinishingPlaying();
    static void ExecuteStateFinishingPlaying();
    static void ExitStateFinishingPlaying();
    static void EnterStateTerminated();
    static void ExecuteStateTerminated();
    static void ExitStateTerminated();
    static void RequestState(SNIPER2_GAMESTATE eState);
    static void CheckForStateChange();
    static bool ValidateNetworkConnection();
    static void Render();
    static void OnGameInviteAccepted();
    static void OnGameInviteDeclined();
    static void RenderNetworkInfo();
    static const char *GetStateString(SNIPER2_GAMESTATE eState);
    static void InitialStreamingTextureLoad();
    static void GetCameraPosAndOriForStreamingTextures(Asura_Vector_3 &xPos, Asura_Matrix_3x3 &xOri);
    static void CleanUpLoadingScreenAssets();
    static SNIPER2_GAMESTATE s_eState;
    static SNIPER2_GAMESTATE s_ePendingState;
    static float s_fTimeout;
    static int s_iNetworkDisconnectReason;
    static bool s_bJoinRequestConfirmed;
    static bool s_bShouldShowJoinScreen;
    static bool s_bCheckpointRestart;
    static bool s_bLevelRestart;
    static bool s_bContinueToNextLevel;
    static bool s_bContinueFromCheckPoint;
    static bool s_bAlreadyPromptedToReturnToLobby;
    static bool s_bPlayingTutorial;
    static bool s_bLoadingImageSet;
    static unsigned int s_uLoadingImageHash;
    static __int64 s_xStateStartTick;
    static unsigned int s_uNumObjectiveToDisplay;
    static unsigned int s_uNumCompletedObjectives;
    static Asura_Collection_Vector<Sniper2_LoadingScreen_StartPoint> s_xPlayerCheckpointData;
    static Sniper2_Message_EndLevel s_xMessageEndLevel;
};
