#include "LoadAndSave/PlayerProfile/Sniper2_PlayerProfileLoadAndSave.h"

// data: 0x01A3AE70
const char *szSNIPER2_PROFILE_SAVE_PATH = "PC_ProfileSaves";
// data: 0x01A3AE74
const char *szSNIPER2_PROFILE_SAVE_NAME = "PlayerProfile.sav";




























// match: 0x017DAA70
// Sniper2_PlayerProfileLoadAndSave::Platform_Initialise
void Sniper2_PlayerProfileLoadAndSave::Platform_Initialise()
{
    s_uSlot = 4;
}

// match: 0x017DAAB0
// Sniper2_PlayerProfileLoadAndSave::Platform_Reset
void Sniper2_PlayerProfileLoadAndSave::Platform_Reset()
{
}

// match: 0x017DAAE0
// Sniper2_PlayerProfileLoadAndSave::Platform_Shutdown
void Sniper2_PlayerProfileLoadAndSave::Platform_Shutdown()
{
}

// match: 0x017DAB10
// Sniper2_PlayerProfileLoadAndSave::Platform_BeginProfileFlow
void Sniper2_PlayerProfileLoadAndSave::Platform_BeginProfileFlow()
{
}

// match: 0x017DAB40
// Sniper2_PlayerProfileLoadAndSave::Platform_DoesAnySaveGameExist
bool Sniper2_PlayerProfileLoadAndSave::Platform_DoesAnySaveGameExist()
{
    return false;
}

// match: 0x017DAB70
// Sniper2_PlayerProfileLoadAndSave::Platform_ResetAutosaveUserID
void Sniper2_PlayerProfileLoadAndSave::Platform_ResetAutosaveUserID()
{
}

// match: 0x017DABA0
// Sniper2_PlayerProfileLoadAndSave::Platform_LoadCheckpoint
void Sniper2_PlayerProfileLoadAndSave::Platform_LoadCheckpoint()
{
}

// match: 0x017DABD0
// Sniper2_PlayerProfileLoadAndSave::Platform_BeginManualSave
void Sniper2_PlayerProfileLoadAndSave::Platform_BeginManualSave(const Sniper2_PlayerProfile &xPlayerProfile)
{
    ASURA_ASSERT(false, "profile save failed");
    s_iResult = SNIPER2_LOADSAVE_FAILED;
}

// match: 0x017DAC80
// Sniper2_PlayerProfileLoadAndSave::Platform_BeginAutosave
void Sniper2_PlayerProfileLoadAndSave::Platform_BeginAutosave(const Sniper2_PlayerProfile &xPlayerProfile)
{
    Platform_BeginManualSave(xPlayerProfile);
}

// match: 0x017DACD0
// Sniper2_PlayerProfileLoadAndSave::Platform_BeginLoad
void Sniper2_PlayerProfileLoadAndSave::Platform_BeginLoad(Sniper2_PlayerProfile &xPlayerProfile)
{
    s_iResult = SNIPER2_LOADSAVE_FAILED;
}

// match: 0x017DAD10
// Sniper2_PlayerProfileLoadAndSave::Platform_BeginDelete
void Sniper2_PlayerProfileLoadAndSave::Platform_BeginDelete()
{
}

// match: 0x017DAD40
// Sniper2_PlayerProfileLoadAndSave::Platform_Update
void Sniper2_PlayerProfileLoadAndSave::Platform_Update()
{
}

// match: 0x017DAD70
// Sniper2_PlayerProfileLoadAndSave::Platform_IsActive
bool Sniper2_PlayerProfileLoadAndSave::Platform_IsActive()
{
    return s_iResult == SNIPER2_LOADSAVE_IN_PROGRESS;
}

// match: 0x017DADB0
// Sniper2_PlayerProfileLoadAndSave::Platform_DoesAutosaveHaveSaveSlot
bool Sniper2_PlayerProfileLoadAndSave::Platform_DoesAutosaveHaveSaveSlot()
{
    return false;
}

// match: 0x017DADE0
// Sniper2_PlayerProfileLoadAndSave::Platform_DoesAutosaveHaveValidMemoryStick
bool Sniper2_PlayerProfileLoadAndSave::Platform_DoesAutosaveHaveValidMemoryStick()
{
    return true;
}

// match: 0x017DAE10
// Sniper2_PlayerProfileLoadAndSave::Platform_IsCreating
bool Sniper2_PlayerProfileLoadAndSave::Platform_IsCreating()
{
    return false;
}

// match: 0x017DAE40
// Sniper2_PlayerProfileLoadAndSave::Platform_IsSaving
bool Sniper2_PlayerProfileLoadAndSave::Platform_IsSaving()
{
    return false;
}

// match: 0x017DAE70
// Sniper2_PlayerProfileLoadAndSave::Platform_IsLoading
bool Sniper2_PlayerProfileLoadAndSave::Platform_IsLoading()
{
    return false;
}

// match: 0x017DAEA0
// Sniper2_PlayerProfileLoadAndSave::Platform_AddConsoleCmdsAndVars
void Sniper2_PlayerProfileLoadAndSave::Platform_AddConsoleCmdsAndVars()
{
}

// match: 0x017DAED0
// Sniper2_PlayerProfileLoadAndSave::Platform_ControlConfigApply
void Sniper2_PlayerProfileLoadAndSave::Platform_ControlConfigApply()
{
}

// match: 0x017DAF00
// Sniper2_PlayerProfileLoadAndSave::Platform_GetHasCheckpointSave
bool Sniper2_PlayerProfileLoadAndSave::Platform_GetHasCheckpointSave()
{
    return true;
}

// match: 0x017DAF30
// Sniper2_PlayerProfileLoadAndSave::Platform_IsCurrentUser
bool Sniper2_PlayerProfileLoadAndSave::Platform_IsCurrentUser()
{
    return true;
}
