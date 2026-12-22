#pragma once
#include "ChunkSystem/Asura_SaveBlock.h" // guess: the inline GetCheckpointBlock needs the complete type
class Asura_Chunk_Memory_Stream;
class Asura_SaveBlock_Base;
class Asura_StaticSaveBlock;
template <unsigned int BUFFER_SIZE> class Asura_StringBuffer;
class Sniper2_PlayerProfile;

// guess: SNIPER2_LOADSAVE_RESULT: read by 21 modules; narrowest common header (21 readers)
// pdbx: 0x995C, 4 bytes
enum SNIPER2_LOADSAVE_RESULT {
    SNIPER2_LOADSAVE_INACTIVE = 0,
    SNIPER2_LOADSAVE_IN_PROGRESS = 1,
    SNIPER2_LOADSAVE_COMPLETE = 2,
    SNIPER2_LOADSAVE_FAILED = 3,
    SNIPER2_LOADSAVE_CANCELLED = 4,
    SNIPER2_LOADSAVE_NOTNEEDED = 5,
};

// guess: SNIPER2_LOADSAVE_STATES: read by 21 modules; narrowest common header (21 readers)
// pdbx: 0x9CA2, 4 bytes
enum SNIPER2_LOADSAVE_STATES {
    SNIPER2_LOADSAVE_STATES_IDLE = 0,
    SNIPER2_LOADSAVE_STATES_CHECKPOINT_AUTO_SAVE_REQUESTED = 1,
    SNIPER2_LOADSAVE_STATES_CHECKPOINT_JUST_AUTO_SAVED = 2,
    SNIPER2_LOADSAVE_STATES_CHECKPOINT_AUTO_LOAD_REQUESTED = 3,
    SNIPER2_LOADSAVE_STATES_CHECKPOINT_JUST_AUTO_LOADED = 4,
    SNIPER2_LOADSAVE_STATES_CHECKPOINT_SAVE_REQUESTED = 5,
    SNIPER2_LOADSAVE_STATES_CHECKPOINT_JUST_SAVED = 6,
    SNIPER2_LOADSAVE_STATES_CHECKPOINT_LOAD_REQUESTED = 7,
    SNIPER2_LOADSAVE_STATES_CHECKPOINT_LOADING = 8,
    SNIPER2_LOADSAVE_STATES_CHECKPOINT_JUST_LOADED = 9,
    SNIPER2_LOADSAVE_STATES_PROFILE_SAVE_REQUIRED = 10,
    SNIPER2_LOADSAVE_STATES_PROFILE_JUST_SAVED = 11,
    SNIPER2_LOADSAVE_STATES_PROFILE_LOAD_REQUIRED = 12,
    SNIPER2_LOADSAVE_STATES_PROFILE_JUST_LOADED = 13,
};
// pdbx: 0x24743, 1 bytes
class Sniper2_PlayerProfileLoadAndSave {
public:
    static void Initialise(Sniper2_PlayerProfile *pxProfile);
    static void Reset();
    static void Shutdown();
    static void BeginProfileFlow();
    static void ManualSave();
    static void Autosave();
    static void Load();
    static void Delete();
    static void Update();
    // match: 0x014EF590
    static bool IsActive() { return Platform_IsActive(); }
    static SNIPER2_LOADSAVE_RESULT GetResult();
    static bool AutosaveOn();
    static bool DoesAutosaveHaveValidMemoryStick();
    static bool ShouldBeginProfileFlow();
    static bool ProfileFlowFinished();
    // match: 0x017BEB40
    // stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
    static bool IsCreating() { return Platform_IsCreating(); }
    // match: 0x01676DC0
    static bool IsSaving() { return Platform_IsSaving(); }
    // match: 0x017BEB90
    // stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
    static bool IsLoading() { return Platform_IsLoading(); }
    // match: 0x017BEC40
    // stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
    static bool IsInProfileFlow() { return s_bProfileFlowStarted; }
    static void SetAutoSave(bool);
    static void RequestCheckPointSave();
    static void RequestCheckPointLoad();
    static void AddConsoleCmdsAndVars();
    static void Platform_AddConsoleCmdsAndVars();
    static bool RequestControlConfigSave(bool bHelp);
    static bool RequestControlConfigLoad(bool bHelp);
    static bool RequestControlConfigReset(bool);
    static void Platform_ControlConfigApply();
    static bool Platform_GetHasCheckpointSave();
    static bool Platform_IsCurrentUser();

    // match: 0x01676290
    static void SetCheckpointLoadedMissionHashID(unsigned int uHashID) { s_uCheckpointLoadedMissionHashID = uHashID; }
    static SNIPER2_LOADSAVE_STATES GetLoadingState();

    // match: 0x014F0280
    static Asura_SaveBlock_Base &GetCheckpointBlock() { return s_xCheckpointBlock; }
    // match: 0x014F02C0
    static unsigned int GetCheckpointLoadedMissionHashID() { return s_uCheckpointLoadedMissionHashID; }
    static bool GetCanLogIn();
    static void SetCanLogIn(bool);
    static bool IsProfileLoaded();
    // match: 0x017D85E0
    // Sniper2_PlayerProfileLoadAndSave::SetProfileLoaded
    static void SetProfileLoaded(bool bSet) { s_bProfileLoaded = bSet; }
    static void SetProfileFlowStarted(bool);
    static unsigned int GetProfileMaxSaveSize();
    // match: 0x014F8110
    static Asura_SaveBlock_Base &GetLevelStartBlock() { return s_xLevelStartBlock; }
private:
    static void Platform_BeginProfileFlow();
    static bool Platform_DoesAnySaveGameExist();
    static void Platform_ResetAutosaveUserID();
    static void Platform_BeginManualSave(const Sniper2_PlayerProfile &xPlayerProfile);
    static void Platform_BeginLoad(Sniper2_PlayerProfile &xPlayerProfile);
    static void Platform_BeginAutosave(const Sniper2_PlayerProfile &xPlayerProfile);
    static void Platform_BeginDelete();
    static void Platform_Update();
    static bool Platform_IsActive();
    static bool Platform_DoesAutosaveHaveSaveSlot();
    static bool Platform_DoesAutosaveHaveValidMemoryStick();
    static bool Platform_IsCreating();
    static bool Platform_IsSaving();
    static bool Platform_IsLoading();
    static void Platform_Initialise();
    static void Platform_Reset();
    static void Platform_Shutdown();
    static void Platform_AutoSaveCheckpoint();
    static void Platform_GetCurrentProfileFileName(Asura_StringBuffer<128> &, unsigned int);
    static void Platform_AutoLoadCheckpoint();
    static void Platform_SaveCheckpoint();
    static void Platform_LoadCheckpoint();
    static void Platform_SaveProfileSettings();
    static void Platform_LoadProfileSettings();
    static bool Cmd_IsSaving(bool bHelp);
    static int s_iResult;
    static bool s_bNeedAutosavePrompt;
    static SNIPER2_LOADSAVE_STATES s_eLoadingState;
    static unsigned int s_uCheckpointSize;
    static unsigned int s_uSlot;
    static Asura_Chunk_Memory_Stream *s_pxProfileStream;
    static Asura_StaticSaveBlock s_xLevelStartBlock;
    static Asura_StaticSaveBlock s_xCheckpointBlock;
    static unsigned int s_uCheckpointLoadedMissionHashID;
    static bool s_bAutoSaveOn;
    static bool s_bCheckpointSaveOn;
    static unsigned int s_uSaveStatus;
    static unsigned int s_uProfileMaxSaveSize;
    static Sniper2_PlayerProfile *s_pxProfile;
    static bool s_bRequestPending;
    static bool s_bProfileFlowStarted;
    static bool s_bCanLogIn;
    static bool s_bProfileLoaded;
    static float s_fSaveDisplayTimer;
};
