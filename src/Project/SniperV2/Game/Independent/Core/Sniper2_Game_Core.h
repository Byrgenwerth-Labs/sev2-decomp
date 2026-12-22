#pragma once
#include "Core/Asura_HashedList.h"
class Asura_Animation;
class Asura_ClientEntity_Objective;
class Asura_Entity;
#include "Entity/PlayerInfo/Sniper2_PlayerInfo_Stats.h"
class Asura_Quat;
class Asura_RGBA;
class Asura_SaveBlock_Base;
class Asura_Vector_3;
class Sniper2_ClientEntity_Actor;
class Sniper2_Player;
class Sniper2_PlayerInfo_Stats;

// guess: Sniper2_GameState_Action: read by 71 modules; narrowest common header (71 readers)

enum Sniper2_GameState_Action {
    SNIPER2_GAMESTATE_ACTION_RESTART_LEVEL = 0,
    SNIPER2_GAMESTATE_ACTION_RESTART_CHECKPOINT = 1,
    SNIPER2_GAMESTATE_ACTION_CONTINUE_CAMPAIGN = 2,
    SNIPER2_GAMESTATE_ACTION_WAITING_FOR_OTHER_PLAYER = 3,
};


class Sniper2_Game_Core {
public:
    enum {
        MAX_DIALOGUE_LENGTH = 512,
    };
    enum PLAYER_INIT_STATE {
        NOT_STARTED = 0,
        BEGUN = 1,
        FINISHED = 2,
    };
    static void BeginPlayerInitialisation();
    static void EndPlayerInitialisation();
    static bool GetPlayerInitialised();
    static void Initialise();
    static void CustomiseMainLoop(bool bAdd);
    static void Update();
    static void Render();
    static void Shutdown();
    static void CreatePlayer();





















    // match: 0x014E4A40
    static Sniper2_Player *GetPlayer() { return s_pxPlayer; }
    static Sniper2_ClientEntity_Actor *GetPlayerActor();
    static unsigned int GetPlayerGuid();
    static unsigned int FindOtherPlayerGuid();
    static bool IsLocalPlayer(const unsigned int uGuid);
    static bool IsBulletCamActive();
    static bool IsSharedBulletCamActive();
    static bool IsPaused();
    static bool AnyPlayerPaused();
    static bool OtherPlayerHasPaused();
    static void StartEndGame(bool bIsSuccess, unsigned int uTextHashID, unsigned int uEndGameState, bool bCompletedGame);


    // match: 0x01626F40
    static Asura_Hashed_List<Sniper2_PlayerInfo_Stats> *GetPlayerInfoStatsList() { return &s_xPlayerInfoStatsList; }
    static Sniper2_PlayerInfo_Stats *GetPlayerInfoStats(const unsigned int uGuid) { return s_xPlayerInfoStatsList.FindObject(uGuid, true); } // match: 0x0166C0C0
    static void FreePlayerInfoStatsList();
    static Asura_Entity *CreateServerPlayerInfo(const unsigned int uGuid, const int iRequestedPlayerSlot, const int iRequestedMultiplayerTeam, bool bIsAI);
    static bool LoadBlock(const Asura_SaveBlock_Base &xSaveBlock);
    static bool LoadLevelStartBlock();
    static bool SaveLevelStartBlock();
    static bool LoadCheckPointBlock();
    static bool SaveCheckPointBlock();


    // match: 0x014F0240
    static void RequestLoadCheckPointBlock() { s_bRequestedLoadCheckpoint = true; }
    static void RequestCheckPointSave();


    // match: 0x014F0840
    static void ClearCheckPointSaveRequest() { s_bRequestedSaveCheckpoint = false; }
    static bool DoesCheckPointSaveExist() { return s_bCheckpointSaveExists; } // match: 0x01629FB0
    static void RequestCheckPointLoad();
    static void SendActionQueryMessage(Sniper2_GameState_Action eAction);
    static void SendActionResponseMessage(bool bOK, Sniper2_GameState_Action eAction);
    static bool ShouldCompressPlayerCommandsMessages();
    static bool ShouldCompressDamageMessages();
    // match: 0x014EF250
    static void SetGameStartTime(float fGameStartTime) { s_fGameStartTime = fGameStartTime; }
    // match: 0x014F8EA0
    static float GetGameStartTime() { return s_fGameStartTime; }
    static bool HasGameStarted() { return s_fGameStartTime != 0.0f ? true : false; } // match: 0x014EFDF0
    static void SetGameEndTime(float fGameEndTime) { s_fGameEndTime = fGameEndTime; } // match: 0x014EFA70
    static float GetGameEndTime() { return s_fGameEndTime; } // match: 0x017AB920
    static float GetMatchTimeElapsed();
    // match: 0x01540340
    static void ResetAIIncapacitationTimer() { s_fTimeSinceAIIncapacitated = 0.0f; }
    static float GetTimeSinceAIIncapacitated() { return s_fTimeSinceAIIncapacitated; } // match: 0x01540390
    static void AddConsoleCommands();
    static void SetObjectiveVolumeTestPosition(Asura_Vector_3 &xPosition);


    // match: 0x014E62F0
    static void SetCutsceneTimeScale(const float fCutsceneTimeScale) { s_fCutsceneTimeScale = fCutsceneTimeScale; }
    static void HandleObjectiveChanged(const Asura_ClientEntity_Objective *pxObjective, bool bCreated, unsigned int uCurrentState, unsigned int uPreviousState, unsigned int uCurrentValue, unsigned int uPreviousValue);
    static void HandleObjectiveTimerChanges(const Asura_ClientEntity_Objective *pxObjective, bool bStarted);
    static void UpdateCheckpointSaveExistence();
    static void UpdateActorAnimations();
    static void UpdateAnimationMT(unsigned int uStartIndex, unsigned int uNumberToProcess, unsigned int uTotalArraySize, void *pUserData);





    // match: 0x014EF630
    static void ResetProcessingPlayerRequest() { s_bProcessingPlayerResquest = false; }
    static bool IsProcessingPlayerRequest() { return s_bProcessingPlayerResquest; } // match: 0x014E6D80
private:
    static void RenderPlayers();
    static void RenderPlayers_Deferred();
    static void UpdatePlayersEarly();
    static void UpdatePlayers();
    static void UpdatePlayersControlMaps();
    static void SetPlayerCameras();
    static void UpdateGameTimeScale();
    static void RequestGameTimeScale(float fNewScale, bool bForce);
    static void MaterialResponseAlbedoModifier_Callback(const Asura_Animation *const pxAnim, const unsigned int uContext, Asura_RGBA &xColour);
    static bool CanSaveCheckpoint();
    static void UpdateMaterialResponseOverrideMap();
    static bool Project_TeleportServerEntity(const unsigned int uGuidToTeleport, const Asura_Vector_3 &xPosition, const Asura_Quat &xOrientation);
    static bool ConsoleCmd_SaveCheckpoint(bool bHelp);
    static bool ConsoleCmd_LoadCheckpoint(bool bHelp);
    static bool ConsoleCmd_OnCheckpointRestartPressed(bool bHelp);
    static void LoadCheckpoint();
    static void SetHasCoopCheckpoint(bool);
    static void AddConsoleCmdsAndVars();
    static void RenderDialogueSubtitles(const wchar_t *wszText);
    static bool ConsoleCmd_SubtitlesPopFn(unsigned int uElementIndex, bool bInterrogate, bool bHelp);
    static bool ConsoleCmd_SkipLevel(bool bHelp);
    static bool s_bInitialised;
public:
private:
    static Sniper2_Game_Core::PLAYER_INIT_STATE s_ePlayerInitState;
    static Sniper2_Player *s_pxPlayer;
    static bool s_bRequestedLoadCheckpoint;
    static bool s_bRequestedSaveCheckpoint;
    static float s_fRequestedSaveTimestamp;
    static bool s_bCheckpointSaveExists;
    static float s_fGameStartTime;
    static float s_fGameEndTime;
    static float s_fTimeSinceAIIncapacitated;
    static float s_fCutsceneTimeScale;
    static Asura_Hashed_List<Sniper2_PlayerInfo_Stats> s_xPlayerInfoStatsList;
    static wchar_t s_aswzSubtitles[512];
    static bool s_bShowSubtitles;
    static bool s_bProcessingPlayerResquest;
};
