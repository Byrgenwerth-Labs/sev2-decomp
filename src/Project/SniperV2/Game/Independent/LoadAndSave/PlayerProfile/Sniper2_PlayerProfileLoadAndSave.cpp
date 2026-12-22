#include "LoadAndSave/PlayerProfile/Sniper2_PlayerProfileLoadAndSave.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "ChunkSystem/Asura_SaveBlock.h"
#include "Core/Asura_Timers.h"
#include "Core/Memory/Asura_Mem.h"
#include "Core/Profile/Sniper2_PlayerProfile.h"
#include "Core/Sniper2_Settings.h"
#include "FrontEnd/Sniper2_FrontEnd_Lobby.h"
#include "Interface/Asura_CommandConsole.h"
#include "Network/Asura_NetLinkManager.h"
#include "steam/ISteamMatchmaking.h"
// data: 0x01A37938
static const wchar_t *wszSNIPER2_VAR_FE_PROFILELOADANDSAVERESULT = L"Sniper2.FE.ProfileLoadAndSaveResult";
// data: 0x01A3793C
static const wchar_t *wszSNIPER2_VAR_FE_PROFILEAUTOSAVENEEDPROMPT = L"Sniper2.FE.ProfileAutosaveNeedPrompt";

// data: 0x01E66D50
int Sniper2_PlayerProfileLoadAndSave::s_iResult = SNIPER2_LOADSAVE_INACTIVE;
// data: 0x01E66D54
bool Sniper2_PlayerProfileLoadAndSave::s_bNeedAutosavePrompt = false;
// data: 0x01E66D58
SNIPER2_LOADSAVE_STATES Sniper2_PlayerProfileLoadAndSave::s_eLoadingState = SNIPER2_LOADSAVE_STATES_IDLE;
// data: 0x01E66D64
unsigned int Sniper2_PlayerProfileLoadAndSave::s_uCheckpointSize = 0;
// data: 0x01A37940
unsigned int Sniper2_PlayerProfileLoadAndSave::s_uSlot = 4;
// data: 0x01E66D5C
Asura_Chunk_Memory_Stream *Sniper2_PlayerProfileLoadAndSave::s_pxProfileStream = NULL;
// data: 0x01E66D60
unsigned int Sniper2_PlayerProfileLoadAndSave::s_uCheckpointLoadedMissionHashID = 0;
// data: 0x01A37944
bool Sniper2_PlayerProfileLoadAndSave::s_bAutoSaveOn = true;
// data: 0x01A37945
bool Sniper2_PlayerProfileLoadAndSave::s_bCheckpointSaveOn = true;
// data: 0x01E66D68
unsigned int Sniper2_PlayerProfileLoadAndSave::s_uSaveStatus = 0;
// data: 0x01A37948
unsigned int Sniper2_PlayerProfileLoadAndSave::s_uProfileMaxSaveSize = 0x1000;
// data: 0x01E66D6C
Sniper2_PlayerProfile *Sniper2_PlayerProfileLoadAndSave::s_pxProfile = NULL;
// data: 0x01E66D57
bool Sniper2_PlayerProfileLoadAndSave::s_bRequestPending = false;
// data: 0x01E66D55
bool Sniper2_PlayerProfileLoadAndSave::s_bProfileFlowStarted = false;
// data: 0x01A37946
bool Sniper2_PlayerProfileLoadAndSave::s_bCanLogIn = true;
// data: 0x01E66D56
bool Sniper2_PlayerProfileLoadAndSave::s_bProfileLoaded = false;
// data: 0x01E66D70
float Sniper2_PlayerProfileLoadAndSave::s_fSaveDisplayTimer = 0.0f;
// data: 0x01A3794C
static float dbg_fSaveDisplayTime = 3.0f;
















// data: 0x01E66D7C
Asura_StaticSaveBlock Sniper2_PlayerProfileLoadAndSave::s_xLevelStartBlock(0x180000);
// data: 0x01E66DA0
Asura_StaticSaveBlock Sniper2_PlayerProfileLoadAndSave::s_xCheckpointBlock(0x300000);














// match: 0x01676300
void Sniper2_PlayerProfileLoadAndSave::Initialise(Sniper2_PlayerProfile *pxProfile)
{
    s_pxProfile = pxProfile;
    s_eLoadingState = SNIPER2_LOADSAVE_STATES_IDLE;
    s_uCheckpointSize = 0x100000;

    s_xCheckpointBlock.Clear(false);

    ASURA_ASSERT(!s_pxProfileStream, "Sniper2_PlayerProfileLoadAndSave::Initialise s_pxProfileStream is initialised and it should't be!");

    s_pxProfileStream = new Asura_Chunk_Memory_Stream(s_uProfileMaxSaveSize, true);





    Reset();











    Platform_Initialise();
}
// match: 0x01676450
void Sniper2_PlayerProfileLoadAndSave::Reset()
{
    s_pxProfileStream->SetPosition(0);
    Asura_Mem::Set(s_pxProfileStream->GetAddress(), 0, s_uProfileMaxSaveSize);
    s_pxProfile->WriteToChunkStream(*s_pxProfileStream);
    s_pxProfileStream->SetPosition(0);
}
// match: 0x016764F0
void Sniper2_PlayerProfileLoadAndSave::Shutdown()
{
    Platform_Shutdown();

    delete s_pxProfileStream;
    s_pxProfileStream = NULL;
}
// match: 0x016765B0
void Sniper2_PlayerProfileLoadAndSave::Update()
{

    Platform_Update();

}

// match: 0x01676600
void Sniper2_PlayerProfileLoadAndSave::RequestCheckPointSave()
{

    if (s_eLoadingState == SNIPER2_LOADSAVE_STATES_IDLE)
    {
        s_eLoadingState = SNIPER2_LOADSAVE_STATES_CHECKPOINT_SAVE_REQUESTED;
    }

}

// match: 0x01676650
void Sniper2_PlayerProfileLoadAndSave::RequestCheckPointLoad()
{

    if (s_eLoadingState == SNIPER2_LOADSAVE_STATES_IDLE)
    {
        s_eLoadingState = SNIPER2_LOADSAVE_STATES_CHECKPOINT_LOAD_REQUESTED;
    }

}

// match: 0x016766A0
bool Sniper2_PlayerProfileLoadAndSave::ShouldBeginProfileFlow()
{
    if (IsActive() || s_bProfileFlowStarted)
    {

        return false;
    }



    return Sniper2_FrontEnd_Lobby::IsRequested();



}
// match: 0x01676710
void Sniper2_PlayerProfileLoadAndSave::BeginProfileFlow()
{

    if (s_bCanLogIn)
    {
        s_bCanLogIn = false;
        if (!s_bProfileFlowStarted)
        {

            s_bProfileFlowStarted = true;
            s_bProfileLoaded = false;

            Sniper2_Settings::GetPlayerProfile().SetLocalToDefaults();

            Reset();
            Platform_Reset();
            Sniper2_Settings::GetPlayerProfile().SetAutosaveOn(true);


            Platform_BeginProfileFlow();
        }
    }

}
// match: 0x016767C0
bool Sniper2_PlayerProfileLoadAndSave::ProfileFlowFinished()
{











    if (s_bProfileFlowStarted && !IsActive())
    {
        s_bProfileFlowStarted = false;
        s_bProfileLoaded = true;


        if (!Asura_NetLinkManager::IsConnected(ASURA_NETLINK_BASIC))
        {
            Asura_NetLinkManager::Connect(4);
        }


        return true;
    }

    return false;

}
// match: 0x01676860
void Sniper2_PlayerProfileLoadAndSave::ManualSave()
{

    ASURA_ASSERT(s_iResult != SNIPER2_LOADSAVE_IN_PROGRESS, "already in progress");
    if (s_iResult != SNIPER2_LOADSAVE_IN_PROGRESS)
    {
        Platform_BeginManualSave(Sniper2_Settings::GetPlayerProfile());
    }

}

// match: 0x01676920
void Sniper2_PlayerProfileLoadAndSave::Autosave()
{

    ASURA_ASSERT(s_iResult != SNIPER2_LOADSAVE_IN_PROGRESS, "already in progress");
    if (s_iResult != SNIPER2_LOADSAVE_IN_PROGRESS)
    {
        Sniper2_PlayerProfile &xProfile = Sniper2_Settings::GetPlayerProfile();

        if (!xProfile.IsAutosaveOn())
        {
            s_iResult = SNIPER2_LOADSAVE_NOTNEEDED;
            return;
        }

        if (xProfile.HasChanged())
        {



            if (s_bNeedAutosavePrompt)
            {
                ManualSave();
            }
            else
            {
                Platform_BeginAutosave(xProfile);
            }
        }
        else
        {
            s_iResult = SNIPER2_LOADSAVE_NOTNEEDED;
        }
    }

}
// match: 0x01676A80
void Sniper2_PlayerProfileLoadAndSave::Load()
{

    ASURA_ASSERT(s_iResult != SNIPER2_LOADSAVE_IN_PROGRESS, "already in progress");
    if (s_iResult != SNIPER2_LOADSAVE_IN_PROGRESS)
    {
        Platform_BeginLoad(Sniper2_Settings::GetPlayerProfile());
    }

}
// match: 0x01676B40
void Sniper2_PlayerProfileLoadAndSave::Delete()
{

    ASURA_ASSERT(s_iResult != SNIPER2_LOADSAVE_IN_PROGRESS, "already in progress");
    if (s_iResult != SNIPER2_LOADSAVE_IN_PROGRESS)
    {
        Platform_BeginDelete();
    }

}

// match: 0x01676BF0
bool Sniper2_PlayerProfileLoadAndSave::RequestControlConfigSave(bool bHelp)
{

    if (bHelp)
    {
        Asura_CommandConsole::Printf("Requests that the system saves the profile data");
        return true;
    }
    else
    {
        s_eLoadingState = SNIPER2_LOADSAVE_STATES_PROFILE_SAVE_REQUIRED;
        return true;
    }



}
// match: 0x01676C60
bool Sniper2_PlayerProfileLoadAndSave::RequestControlConfigLoad(bool bHelp)
{

    if (bHelp)
    {
        Asura_CommandConsole::Printf("Requests that the system loads the profile data");
        return true;
    }
    else
    {
        s_eLoadingState = SNIPER2_LOADSAVE_STATES_PROFILE_LOAD_REQUIRED;
        return true;
    }



}




// match: 0x01676CD0
bool Sniper2_PlayerProfileLoadAndSave::Cmd_IsSaving(bool bHelp)
{
    if (!bHelp)
    {
        if (IsSaving() || (s_fSaveDisplayTimer > 0.0f && dbg_fSaveDisplayTime >= s_fSaveDisplayTimer))
        {
            s_fSaveDisplayTimer += Asura_Timers::GetFrameTime();
            Asura_CommandConsole::Printf("1");
        }
        else
        {
            s_fSaveDisplayTimer = 0.0f;
            Asura_CommandConsole::Printf("0");
        }
    }
    else
    {
        Asura_CommandConsole::Printf("Profile / Checkpoint save in progress?");
    }
    return true;
}
// match: 0x01676E10
void Sniper2_PlayerProfileLoadAndSave::AddConsoleCmdsAndVars()
{


    Asura_CommandConsole::AddVar(wszSNIPER2_VAR_FE_PROFILELOADANDSAVERESULT, &s_iResult, 0x80000000, 0x7FFFFFFF).MakeReadOnly().SetHelpText("0:inactive\n1:in progress\n2:complete\n3:failed\n4:canceled\n5:not needed");


    Asura_CommandConsole::AddVar(wszSNIPER2_VAR_FE_PROFILEAUTOSAVENEEDPROMPT, &s_bNeedAutosavePrompt).MakeReadOnly();

    Asura_CommandConsole::AddCmd(L"Profile.CMD.Control.Save", RequestControlConfigSave);
    Asura_CommandConsole::AddCmd(L"Profile.CMD.Control.Load", RequestControlConfigLoad);

    Asura_CommandConsole::AddCmd(L"Profile.CMD.IsSaving", Cmd_IsSaving);

    Platform_AddConsoleCmdsAndVars();
}
