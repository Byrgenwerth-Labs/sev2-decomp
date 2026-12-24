#include "FrontEnd/Sniper2_DevelopmentFrontEnd.h"

#include "Blueprint/Asura_Blueprint.h"
#include "Blueprint/Asura_Blueprint_System.h"
#include "Blueprint/Sniper2_Blueprint_HashIDs.h"
#include "AnimTemplates/Axon_Gamescene_AnimTemplates.h"
#include "Core/Asura_Maths.h"
#include "Core/Asura_Multithread.h"
#include "Core/Asura_String.h"
#include "Core/Asura_Timers.h"
#include "Core/Sniper2_Core.h"
#include "Core/Sniper2_Settings.h"
#include "Debugging/Asura_Assert.h"
#include "Debugging/Asura_Logfile.h"
#include "Debugging/Asura_Version.h"
#include "FileAccess/Asura_FileAccess.h"
#include "FrontEnd/Sniper2_DevelopmentFrontEnd_Lobby.h"
#include "FrontEnd/Sniper2_FrontEnd_Lobby.h"
#include "Input/Asura_ControlManager.h"
#include "Input/Asura_Input.h"
#include "Interface/Asura_CommandConsole.h"
#include "LoadAndSave/PlayerProfile/Sniper2_PlayerProfileLoadAndSave.h"
#include "Network/Asura_NetLinkManager.h"
#include "Network/Asura_NetTransport_System.h"
#include "Network/Asura_Network_Session.h"
#include "Network/Online/API/Asura_NetAPIManager.h"
#include "Rendering/Asura_Font_System.h"
#include "Rendering/Asura_Render.h"
#include "Rendering/Asura_Viewport.h"
#include "Rendering/Sniper2_Font_System.h"
#include "Sound/Asura_Dynamic_Music_System.h"
#include "Actor/Sniper2_Actor_AnimStateData.h"
// data: 0x01A36BC0
static const char *aszPENDING_TEXT[4] = { "    ", ".  ", ".. ", "..." };
// data: 0x01A36BD0
static unsigned int dbg_uSelectedColour = 0xFFFFFFFF;
// data: 0x01A36BD4
static unsigned int dbg_uUnselectedColour = 0xFF606060;
// data: 0x01E66398
static unsigned int dbg_uUnavailableColour = 0x00000000;

// data: 0x01E6639C
bool Sniper2_DevelopmentFrontEnd::s_bSetupComplete = false;
// data: 0x01E663A0
float Sniper2_DevelopmentFrontEnd::s_fIgnoreInputTimer = 0.0f;
// data: 0x01A36BD8
SNIPER2_DFE_OPTIONS Sniper2_DevelopmentFrontEnd::s_eCurrentlyHighlitOption = SNIPER2_DFE_OPTION_LEVEL_SELECTION;
// data: 0x01E663A4
SNIPER2_DFE_MENUMODE Sniper2_DevelopmentFrontEnd::s_eMenuMode = SNIPER2_DFE_MENUMODE_GAMESETUP;
// data: 0x01E663A8
SNIPER2_DFE_GAMEMODES Sniper2_DevelopmentFrontEnd::s_eCurrentGameMode = SNIPER2_DFE_GAMEMODE_SP_LOAD_LEVEL;
// data: 0x01A36BDC
SNIPER2_DFE_MPCONNECTION Sniper2_DevelopmentFrontEnd::s_eCurrentMPConnection = SNIPER2_DFE_MPCONNECTION_LOBBY;
// data: 0x01E6639D
bool Sniper2_DevelopmentFrontEnd::s_bMPConnectionChosen = false;
// data: 0x01E663AC
SNIPER2_DFE_MP_GAMETYPES Sniper2_DevelopmentFrontEnd::s_eCurrentGameType = SNIPER2_DFE_MP_GAMETYPE_COOP;
// data: 0x01E663B0
unsigned int Sniper2_DevelopmentFrontEnd::s_uCurrentDifficultyIndex = 0;
// data: 0x01A36BE0
int Sniper2_DevelopmentFrontEnd::s_iNumberOfPlayers = 1;
// data: 0x01A36BE4
int Sniper2_DevelopmentFrontEnd::s_iNetworkSessionIndex = -1;
// data: 0x01E6639E
bool Sniper2_DevelopmentFrontEnd::s_bUserFrontEndRequested = false;
// data: 0x01E6639F
bool Sniper2_DevelopmentFrontEnd::s_bQuitRequested = false;
// data: 0x01E663B4
bool Sniper2_DevelopmentFrontEnd::s_bUsingDevFE = false;
// data: 0x01E663B5
bool Sniper2_DevelopmentFrontEnd::s_bConfirmQuit = false;
// data: 0x01E663B6
bool Sniper2_DevelopmentFrontEnd::s_bConfirmQuitValue = false;
// data: 0x01E663B7
bool Sniper2_DevelopmentFrontEnd::s_bANTSInitialised = false;
// data: 0x01E663B8
int Sniper2_DevelopmentFrontEnd::s_iCurrentWildcardChosen = 0;
// data: 0x01A36BE8
unsigned int Sniper2_DevelopmentFrontEnd::s_uBlankWildcardIndex = 1;
// data: 0x01E663BC
int Sniper2_DevelopmentFrontEnd::s_aiCurrentFileWithWildcard[6] = { 0 };
// data: 0x01E663D4
int Sniper2_DevelopmentFrontEnd::s_aiNumFilesWithWildcards[6] = { 0 };
// data: 0x01E663EC
Asura_String *Sniper2_DevelopmentFrontEnd::s_apxLevelNamesForEachWildcard[6] = { NULL };
// data: 0x01E66404
bool Sniper2_DevelopmentFrontEnd::s_bLevelNumberInitialised = false;
// data: 0x01E66405
bool Sniper2_DevelopmentFrontEnd::s_bIsModifyingSelection = false;
// data: 0x01E66408
float Sniper2_DevelopmentFrontEnd::s_fLastCursorXCoord = 0.0f;

// data: 0x01A36BEC
char *Sniper2_DevelopmentFrontEnd::s_aszFileWildcards[6] = {
    "!*\\Tests\\*",
    "*",
    "*\\M*_*.*",
    "*\\C*_*.*",
    "*\\Tests\\*",
    "*JustAPlane*"
};

// data: 0x01A36C04
char *Sniper2_DevelopmentFrontEnd::s_aszWildcardNames[6] = {
    "Production levels",
    "Everything",
    "SP missions",
    "Coop missions",
    "Tests",
    "JustAPlane"
};

// data: 0x01A36C1C
int Sniper2_DevelopmentFrontEnd::s_aaiMinMaxPlayers[5][2] = {
    { 1, 1 },
    { 1, 1 },
    { 2, 2 },
    { 0, 0 },
    { 0, 0 }
};

// data: 0x01A36C44
const char *Sniper2_DevelopmentFrontEnd::s_aszGameModeNames[5] = {
    "SP - Load level",
    "Load level in tools",
    "MP - Host network game",
    "MP - Join network game",
    "Load front end"
};

// data: 0x019F0928
const bool Sniper2_DevelopmentFrontEnd::s_abGameModesAvailable[5] = {
    true,
    false,
    true,
    true,
    true
};

// data: 0x01A36C58
const char *Sniper2_DevelopmentFrontEnd::s_aszGameTypeNames[5] = {
    "Coop",
    "Adversarial",
    "Kill Tally",
    "Bombing Run",
    "Overwatch"
};

// data: 0x01A36C6C
bool Sniper2_DevelopmentFrontEnd::s_abGameTypeAvailable[5] = {
    true,
    false,
    true,
    true,
    true
};

// data: 0x01A36C74
static float dbg_fIgnoreInputTime = 0.75f;
// data: 0x01A36C78
static float dbg_fFontSize = 0.001f;
// data: 0x01A36C7C
static float dbg_fYPositionSpacing = 0.06f;
// data: 0x01A36C80
static float dbg_fXPositionStart = 0.05f;
// data: 0x01A36C84
static float dbg_fYPositionStart = 0.15f;
// data: 0x01A36C88
static unsigned int dbg_uMaxLinesForMapName = 1;
// data: 0x01E66290
static float g_fNetlinkConnectFailedTimeout = 0.0f;
// data: 0x01E6640C
static Asura_List<Asura_String> *g_pxFileList = NULL;






















// match: 0x0164ED40
void Sniper2_DevelopmentFrontEnd::FindLevelName(unsigned int uMapHash, Asura_String &xLevelName)
{
    ASURA_ASSERT(s_apxLevelNamesForEachWildcard[s_uBlankWildcardIndex], "List is empty");
    ASURA_ASSERT(s_aiNumFilesWithWildcards[s_uBlankWildcardIndex] > 0, "No levels in the env folder?");

    for (int i = 0; i < s_aiNumFilesWithWildcards[s_uBlankWildcardIndex]; ++i) {

        Asura_String xLevelFile(s_apxLevelNamesForEachWildcard[s_uBlankWildcardIndex][i]);
        Asura_String xLevelFilename;
        xLevelFile.SplitFilename(NULL, &xLevelFilename, NULL);
        if (uMapHash == xLevelFilename.GetHash()) {


            xLevelName = xLevelFile;
            return;
        }
    }
}
// match: 0x0164EF70
void Sniper2_DevelopmentFrontEnd::AddLevelFile(const char *szFilename)
{
    if (Asura_StringUtil::Contains(szFilename, "/Backup/", NULL) || Asura_StringUtil::Contains(szFilename, "/logfiles/", NULL)) {

        return;
    }
    if (g_pxFileList != NULL) {

        g_pxFileList->AddToList(new Asura_String(szFilename), true);
    }
}
// match: 0x0164F080
void Sniper2_DevelopmentFrontEnd::GetLevelFiles(Asura_List<Asura_String> &xFileList)
{
    g_pxFileList = &xFileList;

    Asura_FileAccess::FindFiles(Sniper2_Core::GetLevelDir(), Sniper2_Core::GetLevelExt(), AddLevelFile, true, false);




    g_pxFileList = NULL;
}

// match: 0x0164F100
const char *Sniper2_DevelopmentFrontEnd::GetServerDesc(int iServerIndex, bool bExtended)
{



    if (s_eCurrentMPConnection == SNIPER2_DFE_MPCONNECTION_LOBBY) {

        return Sniper2_DevelopmentFrontEnd_Lobby::Browse_GetListingDesc(iServerIndex, bExtended);
    }


    if (bExtended) {


        return NULL;
    }


    static char s_szServerDesc[256];
    if (iServerIndex < 0) {

        Asura_StringUtil::Copy(s_szServerDesc, "-No Servers Available-", 256);

    } else {

        const Asura_Network_Session *pxSession = Asura_Network_Session_System::GetSession(iServerIndex);
        const char *szAddress = Asura_NetTransport_System::GetStringFromAddress(pxSession->GetAddress(), pxSession->GetPort());
        if (pxSession->GetProjectSessionDataSize() != sizeof(Sniper2_NetworkSession) || pxSession->GetProjectSessionData() == NULL) {

            ASURA_ASSERT(false, "Invalid session data");






            Asura_PrintfToBfr(s_szServerDesc, "%s %S (%d ms) - %d/%d", 256, true, pxSession->GetSessionName(), szAddress, pxSession->GetPing(), pxSession->GetCurrentNumberOfPlayers(), pxSession->GetMaxNumberOfPlayers());

        } else {

            const Sniper2_NetworkSession *pxData = static_cast<const Sniper2_NetworkSession *>(pxSession->GetProjectSessionData());

            Asura_String xLevelName(pxData->GetLevelName());
            Asura_String xLevelNameNoPathOrExt;
            xLevelName.SplitFilename(NULL, &xLevelNameNoPathOrExt, NULL);

            const char *szMissionName = xLevelNameNoPathOrExt.GetString();
            const char *szGameType = pxData->GetGametypeName();








            Asura_PrintfToBfr(s_szServerDesc, "%s %s (%d ms) - %d/%d - %s - \"%s\"", 256, true, pxSession->GetSessionName(), szAddress, pxSession->GetPing(), pxSession->GetCurrentNumberOfPlayers(), pxSession->GetMaxNumberOfPlayers(), szGameType, szMissionName);
        }
    }
    return s_szServerDesc;



}

// match: 0x0164F4B0
void Sniper2_DevelopmentFrontEnd::Initialise()
{
    s_bANTSInitialised = false;
    s_bSetupComplete = false;
    s_fIgnoreInputTimer = dbg_fIgnoreInputTime;

    s_eCurrentlyHighlitOption = SNIPER2_DFE_OPTION_LEVEL_SELECTION;


    if (Sniper2_DevelopmentFrontEnd_Lobby::IsRequestingLobby() && Sniper2_DevelopmentFrontEnd_Lobby::Initialise(0)) {

        s_eMenuMode = SNIPER2_DFE_MENUMODE_LOBBY;

    } else {


        s_eMenuMode = SNIPER2_DFE_MENUMODE_GAMESETUP;
    }


    unsigned int uDifficultyHash = Sniper2_Settings::GetDifficultyBPHash();
    if (uDifficultyHash == 0) {

        uDifficultyHash = 0xBFBE8F75u;
    }
    unsigned int uCount = Asura_Blueprint_System::GetNumBlueprintsInType(0x6D0BF7BBu);

    s_uCurrentDifficultyIndex = 0;

    for (unsigned int u = 0; u < uCount; ++u) {

        const Asura_Blueprint *pxBP = Asura_Blueprint_System::GetBlueprintByIndex(0x6D0BF7BBu, u);
        if (pxBP->GetHashID() == uDifficultyHash) {

            s_uCurrentDifficultyIndex = u;
            break;
        }
    }

    OnEnterMode(s_eCurrentGameMode);







    Platform_Initialise();
}
// match: 0x01650270
static int CompareStrings(const Asura_String &xString0, const Asura_String &xString1)
{

    Asura_String xString0FilenameOnly;
    xString0.SplitFilename(NULL, &xString0FilenameOnly, NULL);
    Asura_String xString1FilenameOnly;
    xString1.SplitFilename(NULL, &xString1FilenameOnly, NULL);

    return (xString0FilenameOnly < xString1FilenameOnly) ? -1 : 1;
}
// match: 0x0164F610
// stop: relocation CRC: ucIgnore scope 115, ours 112; three more scopes before the assert, no PDB block or line entry shows whose
void Sniper2_DevelopmentFrontEnd::Update() {
    if (Asura_NetLinkManager::IsInvitationPending()) {
        if (Asura_NetLinkManager::IsDisconnected()) {
            s_eCurrentGameMode = SNIPER2_DFE_GAMEMODE_MP_JOIN_NETWORK_GAME;
            s_eCurrentMPConnection = SNIPER2_DFE_MPCONNECTION_LOBBY;
            s_bMPConnectionChosen = true;
            s_eMenuMode = SNIPER2_DFE_MENUMODE_STARTING_NETWORK;
            Asura_NetLinkManager::ResetError(false);
            StartNetworkMode();
        }
    }

    if (Sniper2_DevelopmentFrontEnd_Lobby::IsRequestingLobby() && s_eMenuMode != SNIPER2_DFE_MENUMODE_LOBBY) {
        s_eCurrentGameMode = SNIPER2_DFE_GAMEMODE_MP_JOIN_NETWORK_GAME;
        if (IsOptionSelectable(SNIPER2_DFE_OPTION_ACCEPT)) {
            s_iNetworkSessionIndex = 0;
            OnAccept();
            s_eMenuMode = SNIPER2_DFE_MENUMODE_LOBBY;
        }
    }

    if (!s_bLevelNumberInitialised) {
        Asura_List<Asura_String> xFileNames;
        Asura_List<Asura_String> xFilteredFileNames;
        GetLevelFiles(xFileNames);

        unsigned int uNumEntries;
        for (int iInd = 0; iInd < 6; ++iInd) {
            uNumEntries = 0;
            for (Asura_List_It<Asura_String> xIt(&xFileNames); !xIt.Done(); xIt.Next()) {
                if (MatchWithWildcard(xIt.GetCurrent()->GetString(), s_aszFileWildcards[iInd])) {
                    xFilteredFileNames.InsertInList(xIt.GetCurrent(), CompareStrings);
                    ++uNumEntries;
                }
            }

            if (uNumEntries != 0) {

















                s_apxLevelNamesForEachWildcard[iInd] = new Asura_String[uNumEntries];
                int iInd2 = 0;
                for (Asura_List_ConstIt<Asura_String> xIt(&xFilteredFileNames); !xIt.Done(); xIt.Next()) {
                    const Asura_String *pxNextPath = xIt.GetCurrent();
                    Asura_String xNextFilename;
                    Asura_String xNextExtension;
                    pxNextPath->SplitFilename(NULL, &xNextFilename, &xNextExtension);

                    bool bCopy = true;
                    for (Asura_List_ConstIt<Asura_String> xIt2(&xFilteredFileNames); !xIt2.Done(); xIt2.Next()) {
                        if (xIt2.GetCurrent() == pxNextPath) {
                            continue;
                        }
                        Asura_String xOtherFilename;
                        Asura_String xOtherExtension;
                        xIt2.GetCurrent()->SplitFilename(NULL, &xOtherFilename, &xOtherExtension);
                        if (xOtherFilename.GetLength() > xNextFilename.GetLength() && xOtherExtension == xNextExtension && xOtherFilename.EndsWith(xNextFilename.GetString(), true)) {
                            bCopy = false;
                            break;
                        }
                    }

                    if (bCopy) {
                        s_apxLevelNamesForEachWildcard[iInd][iInd2++] = *pxNextPath;
                    }
                }
                s_aiNumFilesWithWildcards[iInd] = iInd2;
                xFilteredFileNames.ClearList();
            }
        }

        for (Asura_List_It<Asura_String> xIt(&xFileNames); !xIt.Done(); xIt.Next()) {
            delete xIt.GetCurrent();
        }
        xFileNames.ClearList();
        s_bLevelNumberInitialised = true;

        {
        static bool bDoOnce = false;
        if (Asura_FileAccess::HasDefaultFileToLoad() && !bDoOnce) {
            for (int iInd = 5; iInd > -1; --iInd) {
                for (int iInd2 = 0; iInd2 < s_aiNumFilesWithWildcards[iInd]; ++iInd2) {
                    if (s_apxLevelNamesForEachWildcard[iInd][iInd2].EndsWith(Asura_FileAccess::GetDefaultFileToLoad().GetString(), true)) {
                        s_aiCurrentFileWithWildcard[iInd] = iInd2;
                        s_iCurrentWildcardChosen = iInd;
                        break;
                    }
                }
            }

            if (s_apxLevelNamesForEachWildcard[s_iCurrentWildcardChosen][s_aiCurrentFileWithWildcard[s_iCurrentWildcardChosen]].EndsWith(Asura_FileAccess::GetDefaultFileToLoad().GetString(), true)) {
                Asura_FileAccess::SetCorrectFilePathFlag();
                OnAccept();
            } else {
                ASURA_OUTPUT_TO_DEBUGGER("Incorrect path entered on command line. Dropping back to Dev Front End.\n");
            }
        }
        bDoOnce = true;
        }
    }

    switch (s_eMenuMode) {
    case SNIPER2_DFE_MENUMODE_GAMESETUP:
        if (s_eCurrentGameMode == SNIPER2_DFE_GAMEMODE_MP_JOIN_NETWORK_GAME) {
            if (s_eCurrentMPConnection == SNIPER2_DFE_MPCONNECTION_LOBBY) {
                if (s_bANTSInitialised) {
                    Asura_Network_Session_System::Shutdown();
                    s_bANTSInitialised = false;
                    Sniper2_DevelopmentFrontEnd_Lobby::Browse_Init();
                }
            } else {
                if (Sniper2_DevelopmentFrontEnd_Lobby::Browse_IsRefreshing()) {
                    Sniper2_DevelopmentFrontEnd_Lobby::Browse_Cancel();
                }

                if (!s_bANTSInitialised || !Asura_Network_Session_System::IsInitialised()) {
                    Asura_Network_Session_System::Initialise(true);
                    s_bANTSInitialised = true;
                }
                Asura_Network_Session_System::Update();
            }
        }
        Update_KeyControls();
        Update_SelectedServer();
        Render();
        break;

    case SNIPER2_DFE_MENUMODE_CHOOSING_NETWORK:
        Update_KeyControls();
        if (s_bMPConnectionChosen) {
            if (s_eCurrentMPConnection == NUM_SNIPER2_DFE_MPCONNECTIONS) {
                s_eCurrentGameMode = SNIPER2_DFE_GAMEMODE_SP_LOAD_LEVEL;
                s_eMenuMode = SNIPER2_DFE_MENUMODE_GAMESETUP;
            } else {
                StartNetworkMode();
                s_eMenuMode = SNIPER2_DFE_MENUMODE_STARTING_NETWORK;
            }
        }
        RenderChoosingNetworkMode();
        break;

    case SNIPER2_DFE_MENUMODE_STARTING_NETWORK: {
        bool bFinished = UpdateStartingNetworkMode();
        if (bFinished) {
            if (NeedToStartNetworkMode()) {
                if (Asura_NetLinkManager::HasConnectionDropped() || Asura_NetLinkManager::HasConnectionFailed()) {
                    Asura_NetLinkManager::ResetError(false);
                }
                s_eCurrentGameMode = SNIPER2_DFE_GAMEMODE_SP_LOAD_LEVEL;
                s_eMenuMode = SNIPER2_DFE_MENUMODE_GAMESETUP;
            } else {
                s_eMenuMode = SNIPER2_DFE_MENUMODE_GAMESETUP;
                OnEnterMode(s_eCurrentGameMode);
            }
        } else {
            if (Asura_NetLinkManager::ShouldShowPrompt()) {
                Asura_NetLinkManager::SetPromptReply(Asura_NetLinkManager::REPLY_YES);
            }
        }
        RenderStartingNetworkMode();
        break;
    }

    case SNIPER2_DFE_MENUMODE_LOBBY:
        Sniper2_DevelopmentFrontEnd_Lobby::Render();
        if (!Sniper2_DevelopmentFrontEnd_Lobby::Update()) {
            if (Sniper2_DevelopmentFrontEnd_Lobby::IsRequestingGame()) {
                s_bSetupComplete = true;
                s_bQuitRequested = false;
            } else {
                Sniper2_DevelopmentFrontEnd_Lobby::Shutdown();
                s_eMenuMode = SNIPER2_DFE_MENUMODE_GAMESETUP;
                s_eCurrentGameMode = SNIPER2_DFE_GAMEMODE_SP_LOAD_LEVEL;
                s_iNetworkSessionIndex = -1;
                OnEnterMode(s_eCurrentGameMode);
            }
        }
        break;

    default:













































































        ASURA_ASSERT(false, "invalid mode");
        break;
    }

    Sniper2_PlayerProfileLoadAndSave::Update();
}

















































// match: 0x016503A0
void Sniper2_DevelopmentFrontEnd::Shutdown()
{
    OnLeaveMode(s_eCurrentGameMode);
    for (int iInd = 0; iInd < 6; ++iInd) {

        delete[] s_apxLevelNamesForEachWildcard[iInd];
        s_apxLevelNamesForEachWildcard[iInd] = NULL;
        s_aiCurrentFileWithWildcard[iInd] = 0;
        s_aiNumFilesWithWildcards[iInd] = 0;
    }
    s_bLevelNumberInitialised = false;


    Sniper2_DevelopmentFrontEnd_Lobby::Shutdown();







    if (!IsNetwork()) {

        ShutdownNetworkMode();
    }


    Platform_Shutdown();
}




















































































// match: 0x016504D0
void Sniper2_DevelopmentFrontEnd::Update_SelectedServer()
{


    int iNumSessionsAvailable = Asura_Network_Session_System::GetNumberOfSessions();


    if (s_eCurrentMPConnection == SNIPER2_DFE_MPCONNECTION_LOBBY) {

        iNumSessionsAvailable = Sniper2_DevelopmentFrontEnd_Lobby::Browse_GetNumResults();
    }


    if (s_iNetworkSessionIndex < 0 || s_iNetworkSessionIndex >= iNumSessionsAvailable) {

        s_iNetworkSessionIndex = iNumSessionsAvailable - 1;

        return;
    }
    if (s_eCurrentMPConnection == SNIPER2_DFE_MPCONNECTION_DIRECT && s_eCurrentGameMode == SNIPER2_DFE_GAMEMODE_MP_JOIN_NETWORK_GAME) {


        const Asura_Network_Session *pxSession = Asura_Network_Session_System::GetSession(s_iNetworkSessionIndex);
        const Sniper2_NetworkSession *pxSessionData = static_cast<const Sniper2_NetworkSession *>(pxSession->GetProjectSessionData());


        pxSessionData->CopyToSettings();
    }


}
// match: 0x016505A0
void Sniper2_DevelopmentFrontEnd::Update_KeyControls()
{
    Asura_Input::Update();

    Asura_ControlManager::Update();

    Asura_CommandConsole::Update();
    if (Asura_CommandConsole::IsConsoleDown()) {

        return;
    }



    if (s_fIgnoreInputTimer >= 0.0f) {

        s_fIgnoreInputTimer -= Asura_Timers::GetFrameTime();
        return;
    }

    if (Asura_Input::CheckKeyStrike(57374, 64, 0)) {

        s_bSetupComplete = true;
        s_bQuitRequested = true;
        return;
    }


    if (s_eMenuMode == SNIPER2_DFE_MENUMODE_CHOOSING_NETWORK) {

        if (Asura_Input::IsDebouncedKeyPressed(0, s_auDFEControls[SNIPER2_DFE_BUTTON_LEFT])) {

            if (s_eCurrentMPConnection == SNIPER2_DFE_MPCONNECTION_DIRECT) {

                s_eCurrentMPConnection = NUM_SNIPER2_DFE_MPCONNECTIONS;

            } else {

                s_eCurrentMPConnection = static_cast<SNIPER2_DFE_MPCONNECTION>(s_eCurrentMPConnection - 1);
            }

        } else if (Asura_Input::IsDebouncedKeyPressed(0, s_auDFEControls[SNIPER2_DFE_BUTTON_RIGHT])) {

            if (s_eCurrentMPConnection == NUM_SNIPER2_DFE_MPCONNECTIONS) {

                s_eCurrentMPConnection = SNIPER2_DFE_MPCONNECTION_DIRECT;

            } else {

                s_eCurrentMPConnection = static_cast<SNIPER2_DFE_MPCONNECTION>(s_eCurrentMPConnection + 1);
            }
        }

        if (!s_bMPConnectionChosen && Asura_Input::IsDebouncedKeyPressed(0, s_auDFEControls[SNIPER2_DFE_BUTTON_SELECT])) {

            s_bMPConnectionChosen = true;
        }

        return;
    }


    if (s_eCurrentlyHighlitOption == SNIPER2_DFE_OPTION_QUIT) {



        if (s_bConfirmQuit && Asura_Input::IsDebouncedKeyPressed(0, s_auDFEControls[SNIPER2_DFE_BUTTON_LEFT]) || Asura_Input::IsDebouncedKeyPressed(0, s_auDFEControls[SNIPER2_DFE_BUTTON_RIGHT])) {

            s_bConfirmQuitValue ^= 1;
        }

        if (Asura_Input::IsDebouncedKeyPressed(0, s_auDFEControls[SNIPER2_DFE_BUTTON_SELECT])) {

            if (!s_bConfirmQuit) {

                s_bConfirmQuit = true;
                s_bConfirmQuitValue = false;

            } else {

                if (s_bConfirmQuitValue) {

                    OnQuit();
                }
                s_bConfirmQuit = false;
            }

            return;
        }


        if (s_bConfirmQuit) {

            return;
        }
    }


    if (s_eCurrentlyHighlitOption == SNIPER2_DFE_OPTION_ACCEPT && Asura_Input::IsDebouncedKeyPressed(0, s_auDFEControls[SNIPER2_DFE_BUTTON_SELECT])) {

        OnAccept();
        return;
    }


    if (s_eCurrentlyHighlitOption == SNIPER2_DFE_OPTION_SERVER_TO_JOIN && Asura_Input::IsDebouncedKeyPressed(0, s_auDFEControls[SNIPER2_DFE_BUTTON_SELECT])) {


        if (s_eCurrentMPConnection == SNIPER2_DFE_MPCONNECTION_LOBBY && !Sniper2_DevelopmentFrontEnd_Lobby::Browse_IsRefreshing()) {

            Sniper2_DevelopmentFrontEnd_Lobby::Browse_Refresh();
        }

        return;
    }

    if (Asura_Input::IsDebouncedKeyPressed(0, s_auDFEControls[SNIPER2_DFE_BUTTON_UP])) {

        bool bFinalised = false;
        while (!bFinalised) {

            if (s_eCurrentlyHighlitOption == SNIPER2_DFE_OPTION_GAME_MODE) {

                s_eCurrentlyHighlitOption = NUM_SNIPER2_DFE_OPTIONS;
            }
            s_eCurrentlyHighlitOption = static_cast<SNIPER2_DFE_OPTIONS>(s_eCurrentlyHighlitOption - 1);
            bFinalised = IsOptionSelectable(s_eCurrentlyHighlitOption);
        }
    }
    if (Asura_Input::IsDebouncedKeyPressed(0, s_auDFEControls[SNIPER2_DFE_BUTTON_DOWN])) {

        bool bFinalised = false;
        while (!bFinalised) {

            s_eCurrentlyHighlitOption = static_cast<SNIPER2_DFE_OPTIONS>(s_eCurrentlyHighlitOption + 1);
            if (s_eCurrentlyHighlitOption == NUM_SNIPER2_DFE_OPTIONS) {

                s_eCurrentlyHighlitOption = SNIPER2_DFE_OPTION_GAME_MODE;
            }
            bFinalised = IsOptionSelectable(s_eCurrentlyHighlitOption);
        }
    }

    if (Asura_Input::IsDebouncedKeyPressed(0, s_auDFEControls[SNIPER2_DFE_BUTTON_LEFT]) || Asura_Input::IsDebouncedKeyPressed(0, s_auDFEControls[SNIPER2_DFE_BUTTON_RIGHT])) {

        bool bIncrement = static_cast<bool>(!Asura_Input::IsDebouncedKeyPressed(0, s_auDFEControls[SNIPER2_DFE_BUTTON_LEFT]));
        ModifySelection(bIncrement);
    }

    Platform_Update_KeyControls();
}
// match: 0x01650A00
void Sniper2_DevelopmentFrontEnd::ModifySelection(bool bIncrement)
{
    switch (s_eCurrentlyHighlitOption) {


    case SNIPER2_DFE_OPTION_SEARCH_WITH_WILDCARD:
        AlterChosenWildcard(bIncrement);

        break;


    case SNIPER2_DFE_OPTION_GAME_MODE:
        AlterGameMode(bIncrement);

        break;


    case SNIPER2_DFE_OPTION_GAME_TYPE:
        AlterGameType(bIncrement);

        break;


    case SNIPER2_DFE_OPTION_DIFFICULTY:
        AlterDifficulty(bIncrement);

        break;


    case SNIPER2_DFE_OPTION_LEVEL_SELECTION: {
        unsigned int uTimes = 1;
        uTimes = Asura_Input::CheckKeyModifiers(8, 0) ? 10 : 1;
        for (; uTimes != 0; --uTimes) AlterChosenWildcardLevel(bIncrement);

    } break;


    case SNIPER2_DFE_OPTION_NUM_PLAYERS:
        AlterNumPlayers(bIncrement);

        break;


    case SNIPER2_DFE_OPTION_SERVER_TO_JOIN:
        AlterServerToJoin(bIncrement);















        break;
    default:
        break;
    }
}






// match: 0x01650B60
void Sniper2_DevelopmentFrontEnd::Render()
{
    Asura_Render::BeginFrame();


    Asura_Render::ClearScreen(0xFF000000);


    if (s_bSetupComplete) {

        Asura_Render::EndFrame();
        return;
    }


    const int uFontHandle = Sniper2_Font_System::GetDefaultFontHandle();
    Asura_Font_System::SetFont(uFontHandle);
    const float fViewportWidth = static_cast<float>(Asura_Viewport::GetWidth());
    const float fFontSize = fViewportWidth * dbg_fFontSize;

    const unsigned int uBufferSize = 256;




    char szBuffer[256];
    if (Asura_NetLinkManager::IsConnected(ASURA_NETLINK_FULL) && Asura_NetAPIManager::GetActiveAPI() != 0) {

        bool bLAN = (Asura_NetAPIManager::GetActiveAPI() == 0xA842B699u);
        Asura_PrintfToBfr(szBuffer, "Connected to %s", uBufferSize, true, Asura_NetAPIManager::GetAPIName(-1));





        Asura_Font_System::Print(0.05f, 0.08f, fFontSize, bLAN ? 0xFFB00000 : 0xFF00B000, 3, szBuffer);
    }








    Asura_Font_System::Print(0.75f, 0.08f, fFontSize, 0xFFB0B0B0, 5, "Dev front end");

    float fXPosition = dbg_fXPositionStart;
    float fYPosition = dbg_fYPositionStart;


    Asura_PrintfToBfr(szBuffer, "Game mode: %s", uBufferSize, true, s_aszGameModeNames[s_eCurrentGameMode]);





    Asura_Font_System::Print(fXPosition, fYPosition, fFontSize, GetOptionColour(SNIPER2_DFE_OPTION_GAME_MODE, false), 3, szBuffer);
    fYPosition += dbg_fYPositionSpacing;




    Asura_PrintfToBfr(szBuffer, "MP game type : %s", uBufferSize, true, s_aszGameTypeNames[s_eCurrentGameType]);





    Asura_Font_System::Print(fXPosition, fYPosition, fFontSize, GetOptionColour(SNIPER2_DFE_OPTION_GAME_TYPE, false), 3, szBuffer);
    fYPosition += dbg_fYPositionSpacing;


    {
        const Asura_Blueprint *pxBP = Asura_Blueprint_System::GetBlueprintByIndex(0x6D0BF7BBu, s_uCurrentDifficultyIndex);

        const char *szName = "?";
        if (pxBP != NULL) {









            static const char *aszNames[4] = { "easy", "medium", "hard", "dev" };
            for (unsigned int u = 0; u < 4; ++u) {

                if (Asura_GetHashID(aszNames[u]) == pxBP->GetHashID()) {

                    szName = aszNames[u];
                    break;
                }
            }
        }



        Asura_PrintfToBfr(szBuffer, "Difficulty : %s", uBufferSize, true, szName);





        Asura_Font_System::Print(fXPosition, fYPosition, fFontSize, GetOptionColour(SNIPER2_DFE_OPTION_DIFFICULTY, false), 3, szBuffer);
        fYPosition += dbg_fYPositionSpacing;
    }


    Asura_PrintfToBfr(szBuffer, "Search levels with wildcard: %s", uBufferSize, true, s_aszWildcardNames[s_iCurrentWildcardChosen]);





    Asura_Font_System::Print(fXPosition, fYPosition, fFontSize, GetOptionColour(SNIPER2_DFE_OPTION_SEARCH_WITH_WILDCARD, false), 3, szBuffer);
    fYPosition += dbg_fYPositionSpacing;




    {
        const char *szPrefix = "Map: ";





        Asura_Font_System::Print(fXPosition, fYPosition, fFontSize, GetOptionColour(SNIPER2_DFE_OPTION_LEVEL_SELECTION, false), 259, szPrefix);

        fXPosition += Asura_Font_System::GetWidthOfString(szPrefix, fFontSize, 0xFFFFFFFFu) / fViewportWidth;

        if (s_aiNumFilesWithWildcards[s_iCurrentWildcardChosen] == 0) {






            Asura_Font_System::Print(fXPosition, fYPosition, fFontSize, GetOptionColour(SNIPER2_DFE_OPTION_LEVEL_SELECTION, false), 259, "<none found matching wildcard>");

        } else {

            const Asura_String &xMapPath = s_apxLevelNamesForEachWildcard[s_iCurrentWildcardChosen][s_aiCurrentFileWithWildcard[s_iCurrentWildcardChosen]];
            Asura_String xMapDir, xMapFilename, xMapExt;
            xMapPath.SplitFilename(&xMapDir, &xMapFilename, &xMapExt);

            xMapDir.ReplaceAllChars('/', '\\');
            xMapDir += '\\';
            const char *szMapDir = xMapDir.GetString();
            while (Asura_StringUtil::StartsWith(szMapDir, "\\", true)) {

                ++szMapDir;
            }





            Asura_Font_System::Print(fXPosition, fYPosition, fFontSize, GetOptionColour(SNIPER2_DFE_OPTION_LEVEL_SELECTION, true), 259, szMapDir);

            fXPosition += Asura_Font_System::GetWidthOfString(szMapDir, fFontSize, 0xFFFFFFFFu) / fViewportWidth;

            xMapFilename += '.';
            xMapFilename += xMapExt;





            Asura_Font_System::Print(fXPosition, fYPosition, fFontSize, GetOptionColour(SNIPER2_DFE_OPTION_LEVEL_SELECTION, false), 259, xMapFilename.GetString());
        }

        fXPosition = dbg_fXPositionStart;
        fYPosition += (dbg_uMaxLinesForMapName + 1) * dbg_fYPositionSpacing;
    }


    Asura_PrintfToBfr(szBuffer, "Players: %d", uBufferSize, true, s_iNumberOfPlayers);





    Asura_Font_System::Print(fXPosition, fYPosition, fFontSize, GetOptionColour(SNIPER2_DFE_OPTION_NUM_PLAYERS, false), 3, szBuffer);
    fYPosition += dbg_fYPositionSpacing;


    {
        const char *szServer = "Server: ";
        const float fServerWidth = Asura_Font_System::GetWidthOfString(szServer, fFontSize, 0xFFFFFFFFu) / fViewportWidth;
        Asura_PrintfToBfr(szBuffer, "%s%s", uBufferSize, true, szServer, GetServerDesc(s_iNetworkSessionIndex, false));





        Asura_Font_System::Print(fXPosition, fYPosition, fFontSize, GetOptionColour(SNIPER2_DFE_OPTION_SERVER_TO_JOIN, false), 3, szBuffer);

        fXPosition += fServerWidth;
        fYPosition += dbg_fYPositionSpacing * 0.75f;


        const char *szExtendedDesc = GetServerDesc(s_iNetworkSessionIndex, true);
        if (szExtendedDesc != NULL) {

            Asura_PrintfToBfr(szBuffer, "%s", uBufferSize, true, szExtendedDesc);





            Asura_Font_System::Print(fXPosition, fYPosition, fFontSize * 0.8f, GetOptionColour(SNIPER2_DFE_OPTION_SERVER_TO_JOIN, false), 3, szBuffer);
        }

        fXPosition = dbg_fXPositionStart;
        fYPosition += dbg_fYPositionSpacing * 0.25f;
    }































    Asura_Font_System::Print(fXPosition, fYPosition, fFontSize, GetOptionColour(SNIPER2_DFE_OPTION_ACCEPT, false), 3, "Accept");
    fYPosition += dbg_fYPositionSpacing;







    Asura_Font_System::Print(fXPosition, fYPosition, fFontSize, GetOptionColour(SNIPER2_DFE_OPTION_QUIT, false), 3, s_bConfirmQuit ? "Quit - Are you sure?" : "Quit");
    if (s_bConfirmQuit) {

        const float fXPositionYesNo = 0.5f;
        const float fXPositionYesNoOffset = 0.05f;
        fXPosition += fXPositionYesNo;





        Asura_Font_System::Print(fXPosition - fXPositionYesNoOffset, fYPosition, fFontSize, s_bConfirmQuitValue ? GetSelectedOptionColour() : GetUnselectedOptionColour(), 9, "Yes");





        Asura_Font_System::Print(fXPosition + fXPositionYesNoOffset, fYPosition, fFontSize, s_bConfirmQuitValue ? GetUnselectedOptionColour() : GetSelectedOptionColour(), 9, "      No");
        fXPosition -= fXPositionYesNo;
    }
    fYPosition += dbg_fYPositionSpacing;

    if (szASURA_VERSION_STRING != NULL) {

        Asura_PrintfToBfr(szBuffer, "Version %s", uBufferSize, true, szASURA_VERSION_STRING);
        Asura_Font_System::Print(1.0f, 1.0f, 1.0f, 0xFFB0B0B0, 41, szBuffer);
    }


    Asura_CommandConsole::Render();


    Asura_Render::FlushDisplay();
    Asura_Render::EndFrame();
}
// match: 0x01651980
SNIPER2_DFE_OPTIONS Sniper2_DevelopmentFrontEnd::GetOptionFromYCoord(float fY)
{
    if (fY < dbg_fYPositionStart) {

        return NUM_SNIPER2_DFE_OPTIONS;
    }
    fY -= dbg_fYPositionStart;

    if (fY < dbg_fYPositionSpacing) {

        return SNIPER2_DFE_OPTION_GAME_MODE;
    }
    fY -= dbg_fYPositionSpacing;

    if (fY < dbg_fYPositionSpacing) {

        return SNIPER2_DFE_OPTION_GAME_TYPE;
    }
    fY -= dbg_fYPositionSpacing;


    if (fY < dbg_fYPositionSpacing) {

        return SNIPER2_DFE_OPTION_SEARCH_WITH_WILDCARD;
    }
    fY -= dbg_fYPositionSpacing;


    if (fY < (dbg_uMaxLinesForMapName + 1) * dbg_fYPositionSpacing) {

        return SNIPER2_DFE_OPTION_LEVEL_SELECTION;
    }
    fY -= (dbg_uMaxLinesForMapName + 1) * dbg_fYPositionSpacing;

    if (fY < dbg_fYPositionSpacing) {

        return SNIPER2_DFE_OPTION_NUM_PLAYERS;
    }
    fY -= dbg_fYPositionSpacing;


    if (fY < dbg_fYPositionSpacing) {

        return SNIPER2_DFE_OPTION_SERVER_TO_JOIN;
    }
    fY -= dbg_fYPositionSpacing;

    if (fY < dbg_fYPositionSpacing) {

        return SNIPER2_DFE_OPTION_ACCEPT;
    }
    fY -= dbg_fYPositionSpacing;

    if (fY < dbg_fYPositionSpacing) {

        return SNIPER2_DFE_OPTION_QUIT;
    }
    fY -= dbg_fYPositionSpacing;

    return NUM_SNIPER2_DFE_OPTIONS;
}
// match: 0x01651BD0
void Sniper2_DevelopmentFrontEnd::OnAccept()
{
    s_bUsingDevFE = true;



    if (!IsOptionSelectable(SNIPER2_DFE_OPTION_ACCEPT)) {

        return;
    }

    s_bUserFrontEndRequested = false;

    if (s_eCurrentGameMode == SNIPER2_DFE_GAMEMODE_FRONTEND) {

        s_bUserFrontEndRequested = true;
        s_bSetupComplete = true;
        s_bUsingDevFE = false;
        return;
    }




















    Sniper2_Settings::SetLevelName(s_apxLevelNamesForEachWildcard[s_iCurrentWildcardChosen][s_aiCurrentFileWithWildcard[s_iCurrentWildcardChosen]].GetString());


    switch (s_eCurrentGameMode) {


    case SNIPER2_DFE_GAMEMODE_SP_LOAD_LEVEL:
    case SNIPER2_DFE_GAMEMODE_SP_LOAD_LEVEL_IN_TOOLS: {
        break; }




    case SNIPER2_DFE_GAMEMODE_MP_HOST_NETWORK_GAME:
    case SNIPER2_DFE_GAMEMODE_MP_JOIN_NETWORK_GAME: {
        switch (s_eCurrentGameType) {


        case SNIPER2_DFE_MP_GAMETYPE_COOP: {
            Sniper2_Settings::SetGameType(SNIPER2_GAMETYPE_COOP);
            break; }







        case SNIPER2_DFE_MP_GAMETYPE_KILLTALLY: {
            Sniper2_Settings::SetGameType(SNIPER2_GAMETYPE_KILL_TALLY);
            break; }


        case SNIPER2_DFE_MP_GAMETYPE_BOMBINGRUN: {
            Sniper2_Settings::SetGameType(SNIPER2_GAMETYPE_BOMBINGRUN);
            break; }


        case SNIPER2_DFE_MP_GAMETYPE_OVERWATCH: {
            Sniper2_Settings::SetGameType(SNIPER2_GAMETYPE_OVERWATCH);
            break; }


        default: {
            ASURA_ASSERT(false, "Invalid Current Game Type!");


            break; }
        }
        if (s_eCurrentMPConnection == SNIPER2_DFE_MPCONNECTION_LOBBY) {


            Sniper2_LobbySettings::SetDefaultMaxPlayers(s_iNumberOfPlayers);


            Sniper2_LobbySettings::SetDefaultGametype(static_cast<unsigned char>(Sniper2_Settings::GetGameType()));

            if (Sniper2_DevelopmentFrontEnd_Lobby::Initialise(s_iNetworkSessionIndex)) {

                s_eMenuMode = SNIPER2_DFE_MENUMODE_LOBBY;
            }

            Sniper2_Settings::SetIsSinglePlayer(false);
            Sniper2_Settings::SetIsServer(IsServer());
            Sniper2_Settings::SetExternalNetworkActive(true);

            return;
        }





















        break; }
    default: {
        break; }
    }
    Sniper2_Settings::SetIsServer(IsServer());
    Sniper2_Settings::SetExternalNetworkActive(IsNetwork());

    const Asura_Blueprint *pxBP = Asura_Blueprint_System::GetBlueprintByIndex(0x6D0BF7BBu, s_uCurrentDifficultyIndex);
    if (pxBP != NULL) {

        Sniper2_Settings::SetDifficultyBP(pxBP->GetHashID());

        Sniper2_FrontEnd_Lobby::RequestDifficulty(pxBP->GetHashID());
    }



    Sniper2_Settings::SetIsSinglePlayer(IsNetwork() == 0);


    if (IsNetwork() && !IsServer()) {


        ASURA_ASSERT(s_iNetworkSessionIndex >= 0 && s_iNetworkSessionIndex < static_cast<int> (Asura_Network_Session_System::GetNumberOfSessions()), "invalid session index");
        const Asura_Network_Session *pxSession = Asura_Network_Session_System::GetSession(s_iNetworkSessionIndex);
        Sniper2_Settings::SetAddressToConnectTo(pxSession->GetAddress(), pxSession->GetPort());
        Asura_NetTransport_System::SetServerSessionID(pxSession->GetServerSessionID());
    }


    s_bSetupComplete = true;
    s_bQuitRequested = false;
}
// match: 0x016520A0
void Sniper2_DevelopmentFrontEnd::OnQuit()
{
    s_bSetupComplete = true;
    s_bQuitRequested = true;
}
// match: 0x016520E0
void Sniper2_DevelopmentFrontEnd::AlterGameMode(bool bIncrement)
{
    SNIPER2_DFE_GAMEMODES ePrevGameMode = s_eCurrentGameMode;



    do {
        if (bIncrement) {

            s_eCurrentGameMode = static_cast<SNIPER2_DFE_GAMEMODES>(s_eCurrentGameMode + 1);
            if (s_eCurrentGameMode == NUM_SNIPER2_DFE_GAMEMODES) {

                s_eCurrentGameMode = SNIPER2_DFE_GAMEMODE_SP_LOAD_LEVEL;
            }

        } else {

            if (s_eCurrentGameMode == SNIPER2_DFE_GAMEMODE_SP_LOAD_LEVEL) {

                s_eCurrentGameMode = NUM_SNIPER2_DFE_GAMEMODES;
            }
            s_eCurrentGameMode = static_cast<SNIPER2_DFE_GAMEMODES>(s_eCurrentGameMode - 1);
        }

    } while (!s_abGameModesAvailable[s_eCurrentGameMode]);


    s_iNumberOfPlayers = s_aaiMinMaxPlayers[s_eCurrentGameMode][1];







    OnLeaveMode(ePrevGameMode);
    OnEnterMode(s_eCurrentGameMode);
}
// match: 0x016521D0
void Sniper2_DevelopmentFrontEnd::AlterGameType(bool bIncrement)
{
    if (bIncrement) {

        s_eCurrentGameType = static_cast<SNIPER2_DFE_MP_GAMETYPES>(s_eCurrentGameType + 1);
        if (s_eCurrentGameType == NUM_SNIPER2_DFE_MP_GAMETYPES) {

            s_eCurrentGameType = SNIPER2_DFE_MP_GAMETYPE_COOP;
        }

    } else {

        if (s_eCurrentGameType == SNIPER2_DFE_MP_GAMETYPE_COOP) {

            s_eCurrentGameType = NUM_SNIPER2_DFE_MP_GAMETYPES;
        }
        s_eCurrentGameType = static_cast<SNIPER2_DFE_MP_GAMETYPES>(s_eCurrentGameType - 1);
    }

    if (!s_abGameTypeAvailable[s_eCurrentGameType]) {

        AlterGameType(bIncrement);
    }






}
// match: 0x01652290
void Sniper2_DevelopmentFrontEnd::AlterDifficulty(bool bIncrement)
{
    unsigned int uCount = Asura_Blueprint_System::GetNumBlueprintsInType(0x6D0BF7BBu);
    if (uCount == 0) {

        return;
    }
    if (bIncrement) {

        ++s_uCurrentDifficultyIndex;
        if (s_uCurrentDifficultyIndex >= uCount) {

            s_uCurrentDifficultyIndex = 0;
        }

    } else {

        if (s_uCurrentDifficultyIndex == 0) {

            s_uCurrentDifficultyIndex = uCount;
        }
        --s_uCurrentDifficultyIndex;
    }
}

// match: 0x01652350
void Sniper2_DevelopmentFrontEnd::AlterChosenWildcardLevel(bool bIncrement)
{
    if (s_aiNumFilesWithWildcards[s_iCurrentWildcardChosen] != 0) {

        if (bIncrement) {

            s_aiCurrentFileWithWildcard[s_iCurrentWildcardChosen] = (s_aiCurrentFileWithWildcard[s_iCurrentWildcardChosen] + 1) % s_aiNumFilesWithWildcards[s_iCurrentWildcardChosen];

        } else {

            if (s_aiCurrentFileWithWildcard[s_iCurrentWildcardChosen] == 0) {

                s_aiCurrentFileWithWildcard[s_iCurrentWildcardChosen] = s_aiNumFilesWithWildcards[s_iCurrentWildcardChosen] - 1;

            } else {

                s_aiCurrentFileWithWildcard[s_iCurrentWildcardChosen] = (s_aiCurrentFileWithWildcard[s_iCurrentWildcardChosen] - 1) % s_aiNumFilesWithWildcards[s_iCurrentWildcardChosen];
            }
        }
    }
}
// match: 0x01652450
void Sniper2_DevelopmentFrontEnd::AlterNumPlayers(bool bIncrement)
{
    int iMinNumPlayers = s_aaiMinMaxPlayers[s_eCurrentGameMode][0];
    int iMaxNumPlayers = s_aaiMinMaxPlayers[s_eCurrentGameMode][1];
    if (bIncrement) {

        ++s_iNumberOfPlayers;
        if (s_iNumberOfPlayers > iMaxNumPlayers) {

            s_iNumberOfPlayers = iMinNumPlayers;
        }

    } else {

        --s_iNumberOfPlayers;
        if (s_iNumberOfPlayers < iMinNumPlayers) {

            s_iNumberOfPlayers = iMaxNumPlayers;
        }
    }
}

// match: 0x01652500
void Sniper2_DevelopmentFrontEnd::AlterServerToJoin(bool bIncrement)
{

    int iMin = -1;
    int iMax = Asura_Network_Session_System::GetNumberOfSessions() - 1;


    if (s_eCurrentMPConnection == SNIPER2_DFE_MPCONNECTION_LOBBY) {

        iMax = Sniper2_DevelopmentFrontEnd_Lobby::Browse_GetNumResults() - 1;
    }


    if (bIncrement) {

        ++s_iNetworkSessionIndex;
        if (s_iNetworkSessionIndex > iMax) {

            s_iNetworkSessionIndex = iMin;
        }

    } else {

        --s_iNetworkSessionIndex;
        if (s_iNetworkSessionIndex < iMin) {

            s_iNetworkSessionIndex = iMax;
        }
    }

}

// match: 0x016525D0
bool Sniper2_DevelopmentFrontEnd::IsOptionSelectable(SNIPER2_DFE_OPTIONS eOption)
{
    switch (s_eCurrentGameMode) {








    case SNIPER2_DFE_GAMEMODE_SP_LOAD_LEVEL:
    case SNIPER2_DFE_GAMEMODE_SP_LOAD_LEVEL_IN_TOOLS:
        if (eOption == SNIPER2_DFE_OPTION_GAME_TYPE || eOption == SNIPER2_DFE_OPTION_NUM_PLAYERS || eOption == SNIPER2_DFE_OPTION_SERVER_TO_JOIN) {

            return false;

        } else if (eOption == SNIPER2_DFE_OPTION_ACCEPT) {

            return s_aiNumFilesWithWildcards[s_iCurrentWildcardChosen] > 0;
        }
        break;







    case SNIPER2_DFE_GAMEMODE_MP_HOST_NETWORK_GAME:
        if (eOption == SNIPER2_DFE_OPTION_SERVER_TO_JOIN) {

            return false;

        } else if (eOption == SNIPER2_DFE_OPTION_ACCEPT) {

            return s_aiNumFilesWithWildcards[s_iCurrentWildcardChosen] > 0;
        }
        break;








    case SNIPER2_DFE_GAMEMODE_MP_JOIN_NETWORK_GAME:
        if (eOption == SNIPER2_DFE_OPTION_GAME_TYPE || eOption == SNIPER2_DFE_OPTION_LEVEL_SELECTION || eOption == SNIPER2_DFE_OPTION_SEARCH_WITH_WILDCARD || eOption == SNIPER2_DFE_OPTION_NUM_PLAYERS) {

            return false;
        }
        if (eOption == SNIPER2_DFE_OPTION_ACCEPT) {

            unsigned int uNumSessions = Asura_Network_Session_System::GetNumberOfSessions();


            if (s_eCurrentMPConnection == SNIPER2_DFE_MPCONNECTION_LOBBY) {

                uNumSessions = Sniper2_DevelopmentFrontEnd_Lobby::Browse_GetNumResults();
            }


            return s_iNetworkSessionIndex >= 0 && s_iNetworkSessionIndex < static_cast<int>(uNumSessions);
        }
        break;


























    case SNIPER2_DFE_GAMEMODE_FRONTEND:
        return (eOption == SNIPER2_DFE_OPTION_ACCEPT || eOption == SNIPER2_DFE_OPTION_GAME_MODE || eOption == SNIPER2_DFE_OPTION_QUIT);
    default:
        ASURA_ASSERT(false, "Unhandled case");

        break;
    }
    return true;
}
// match: 0x01652820
bool Sniper2_DevelopmentFrontEnd::IsOptionModifyable(SNIPER2_DFE_OPTIONS eOption)
{
    switch (eOption) {

    case SNIPER2_DFE_OPTION_GAME_MODE:
        return IsOptionSelectable(eOption);
    case SNIPER2_DFE_OPTION_GAME_TYPE:
        return IsOptionSelectable(eOption);
    case SNIPER2_DFE_OPTION_SEARCH_WITH_WILDCARD:
        return IsOptionSelectable(eOption);
    case SNIPER2_DFE_OPTION_LEVEL_SELECTION:
        return IsOptionSelectable(eOption);
    case SNIPER2_DFE_OPTION_NUM_PLAYERS:
        return IsOptionSelectable(eOption);
    case SNIPER2_DFE_OPTION_SERVER_TO_JOIN:
        return IsOptionSelectable(eOption);
    case SNIPER2_DFE_OPTION_ACCEPT:
        return false;
    case SNIPER2_DFE_OPTION_QUIT:
        return false;


    default: {
        ASURA_ASSERT(false, "Unhandled case");

        break;
    }
    }
    return false;
}
// match: 0x016529A0
bool Sniper2_DevelopmentFrontEnd::IsNetwork()
{
    switch (s_eCurrentGameMode) {




    case SNIPER2_DFE_GAMEMODE_SP_LOAD_LEVEL:
    case SNIPER2_DFE_GAMEMODE_SP_LOAD_LEVEL_IN_TOOLS:
    case SNIPER2_DFE_GAMEMODE_FRONTEND:
        return false;

    default:
        return true;
    }
}
// match: 0x01652A10
bool Sniper2_DevelopmentFrontEnd::IsServer()
{
    switch (s_eCurrentGameMode) {


    case SNIPER2_DFE_GAMEMODE_MP_JOIN_NETWORK_GAME:
        return false;

    default:
        return true;
    }
}


// match: 0x01652A70
unsigned int Sniper2_DevelopmentFrontEnd::GetSelectedOptionColour()
{
    const float fMinLerpValue = 0.4f;
    const float fPulseRateScale = 1.4f;

    float fPhase = Asura_Maths::Sine(Asura_Timers::GetLocalUnscaledTime() * fPulseRateScale * Pi) * 0.5f + 0.5f;
    float fLerp = Asura_Maths::Lerp(fMinLerpValue, 1.0f, fPhase);

    unsigned int uARGB = dbg_uSelectedColour & 0xFF000000;

    for (unsigned int u = 0; u < 3; ++u) {

        unsigned int uShift = u * 8;

        int iSelectedChannelValue = (dbg_uSelectedColour & (0xFF << uShift)) >> uShift;
        int iUnselectedChannelValue = (dbg_uUnselectedColour & (0xFF << uShift)) >> uShift;

        uARGB |= (Asura_Maths::Lerp(iUnselectedChannelValue, iSelectedChannelValue, fLerp) << uShift);
    }

    return uARGB;
}
// match: 0x01652E50
unsigned int Sniper2_DevelopmentFrontEnd::GetUnselectedOptionColour()
{
    return dbg_uUnselectedColour;
}
// match: 0x01652E90
unsigned int Sniper2_DevelopmentFrontEnd::GetUnavailableOptionColour()
{
    return dbg_uUnavailableColour;
}

// match: 0x01652ED0
unsigned int Sniper2_DevelopmentFrontEnd::GetOptionColour(SNIPER2_DFE_OPTIONS eOption, bool bForceUnselected)
{
    if (!bForceUnselected && s_eCurrentlyHighlitOption == eOption) {

        return GetSelectedOptionColour();

    } else if (IsOptionSelectable(eOption)) {

        return GetUnselectedOptionColour();

    } else {

        return GetUnavailableOptionColour();
    }
}

// match: 0x01652F60
void Sniper2_DevelopmentFrontEnd::OnLeaveMode(SNIPER2_DFE_GAMEMODES eMode)
{

    Asura_Dynamic_Music_System::Stop();
    switch (eMode) {




    case SNIPER2_DFE_GAMEMODE_MP_JOIN_NETWORK_GAME:
        if (s_eCurrentMPConnection == SNIPER2_DFE_MPCONNECTION_LOBBY) {

            Sniper2_DevelopmentFrontEnd_Lobby::Browse_Cancel();

        } else {


            Asura_Network_Session_System::Shutdown();
            s_bANTSInitialised = false;
        }






        break;
    default:
        break;
    }
}
// match: 0x01652FE0
void Sniper2_DevelopmentFrontEnd::OnEnterMode(SNIPER2_DFE_GAMEMODES eMode)
{
    switch (eMode) {



    case SNIPER2_DFE_GAMEMODE_MP_HOST_NETWORK_GAME:
    case SNIPER2_DFE_GAMEMODE_MP_JOIN_NETWORK_GAME:
        s_iNetworkSessionIndex = -1;

        if (NeedToStartNetworkMode()) {

            s_bMPConnectionChosen = false;
            s_eMenuMode = SNIPER2_DFE_MENUMODE_CHOOSING_NETWORK;


        } else if (s_eCurrentMPConnection == SNIPER2_DFE_MPCONNECTION_LOBBY && eMode == SNIPER2_DFE_GAMEMODE_MP_JOIN_NETWORK_GAME) {

            Sniper2_DevelopmentFrontEnd_Lobby::Browse_Init();
        }







        break;
    default:
        break;
    }
}
// match: 0x01653090
const char *Sniper2_DevelopmentFrontEnd::GetPendingText()
{
    return aszPENDING_TEXT[(Asura_Timers::GetMSecsSinceStart() / 200) % 4];
}
// match: 0x01653100
bool Sniper2_DevelopmentFrontEnd::MatchWithWildcard(char *szFileName, char *szWildcard)
{
    Asura_String xFileName(szFileName);
    Asura_String xWildcard(szWildcard);
    Asura_String xLevelDir(Sniper2_Core::GetLevelDir());


    xFileName.ReplaceAllChars('\\', '/');
    xWildcard.ReplaceAllChars('\\', '/');
    xLevelDir.ReplaceAllChars('\\', '/');






    int iPosition;
    const bool bFoundSlash = Asura_StringUtil::Contains_CaseInsensitive(xFileName.GetString(), xLevelDir.GetString(), &iPosition);
    ASURA_ASSERT(bFoundSlash, "Given filename not under level dir?");
    xFileName.Replace(0, iPosition + 1, "");
    if (!xFileName.StartsWith("/", true)) {

        xFileName.Prepend("/");
    }


    if (xWildcard.StartsWith("!", true)) {


        xWildcard.Replace(0, 1, "");
        return !Asura_StringUtil::CompareAgainstWildcardString(xFileName.GetString(), xWildcard.GetString(), true);
    }

    return Asura_StringUtil::CompareAgainstWildcardString(xFileName.GetString(), xWildcard.GetString(), true);
}

// match: 0x016534D0
void Sniper2_DevelopmentFrontEnd::AlterChosenWildcard(bool bIncrement)
{
    if (bIncrement) {

        s_iCurrentWildcardChosen = (s_iCurrentWildcardChosen + 1) % 6;

    } else {

        if (s_iCurrentWildcardChosen == 0) {

            s_iCurrentWildcardChosen = 5;

        } else {

            s_iCurrentWildcardChosen = (s_iCurrentWildcardChosen - 1) % 6;
        }
    }
}



// match: 0x01653560
bool Sniper2_DevelopmentFrontEnd::NeedToStartNetworkMode()
{
    return !Asura_NetLinkManager::IsConnected(ASURA_NETLINK_FULL);
}
// match: 0x016535C0
void Sniper2_DevelopmentFrontEnd::RenderChoosingNetworkMode()
{
    Asura_Render::BeginFrame();


    Asura_Render::ClearScreen(0xFF000000);

    const float fFontSize = static_cast<float>(Asura_Viewport::GetWidth()) * dbg_fFontSize;



    Asura_Font_System::Print(0.5f, 0.18f, fFontSize, 0xFFB0B0B0, 5, "NETWORK CONNECTION STATUS");



    Asura_Font_System::Print(0.5f, 0.28f, fFontSize, 0xFFB0B0B0, 5, "Choose connection type");




    Asura_Font_System::Print(0.3f, 0.38f, fFontSize, (s_eCurrentMPConnection == SNIPER2_DFE_MPCONNECTION_DIRECT) ? GetSelectedOptionColour() : GetUnselectedOptionColour(), 5, "Direct");








    Asura_Font_System::Print(0.5f, 0.38f, fFontSize, (s_eCurrentMPConnection == SNIPER2_DFE_MPCONNECTION_LOBBY) ? GetSelectedOptionColour() : GetUnselectedOptionColour(), 5, "Lobby");




    Asura_Font_System::Print(0.7f, 0.38f, fFontSize, (s_eCurrentMPConnection == NUM_SNIPER2_DFE_MPCONNECTIONS) ? GetSelectedOptionColour() : GetUnselectedOptionColour(), 5, "Cancel");

    Asura_Render::FlushDisplay();
    Asura_Render::EndFrame();
}
// match: 0x016537F0
void Sniper2_DevelopmentFrontEnd::RenderStartingNetworkMode()
{
    Asura_Render::BeginFrame();


    Asura_Render::ClearScreen(0xFF000000);
    {
        float fFontSize = static_cast<float>(Asura_Viewport::GetWidth()) * dbg_fFontSize;




        Asura_Font_System::Print(0.5f, 0.18f, fFontSize, 0xFFB0B0B0, 5, "NETWORK CONNECTION STATUS");
        {
            char acStatus[64];



            const char *szDebugText = "";

            szDebugText = Asura_NetLinkManager::HasError() ? Asura_NetLinkManager::GetErrorDebugText(NULL) : Asura_NetLinkManager::GetStatusDebugText(NULL);

            const char *szPendingText = Asura_NetLinkManager::IsConnecting() ? GetPendingText() : "";
            Asura_PrintfToBfr(acStatus, "%s%s", 64, true, szDebugText, szPendingText);




            Asura_Font_System::Print(0.5f, 0.28f, fFontSize, 0xFFB0B0B0, 5, acStatus);
        }
    }
    Asura_Render::FlushDisplay();
    Asura_Render::EndFrame();
}


// match: 0x01653A60
void Sniper2_DevelopmentFrontEnd::StartNetworkMode()
{
    g_fNetlinkConnectFailedTimeout = 3.0f;
    ShutdownNetworkMode();
    int iType = 3;


    if (s_eCurrentMPConnection == SNIPER2_DFE_MPCONNECTION_LOBBY) {

        iType = 0;
    }


    Asura_NetLinkManager::Connect(iType);
}

// match: 0x01653AF0
bool Sniper2_DevelopmentFrontEnd::UpdateStartingNetworkMode()
{
    bool bFinished = !Asura_NetLinkManager::IsConnecting();
    if (bFinished && !Asura_NetLinkManager::IsConnected(ASURA_NETLINK_FULL)) {


        g_fNetlinkConnectFailedTimeout -= Asura_Timers::GetFrameTime();
        return g_fNetlinkConnectFailedTimeout <= 0.0f;
    }
    return bFinished;
}
// match: 0x01653BC0
void Sniper2_DevelopmentFrontEnd::ShutdownNetworkMode()
{
    if (Asura_NetLinkManager::IsConnected(ASURA_NETLINK_FULL)) {
        Asura_NetLinkManager::Disconnect(false);
        Asura_NetLinkManager::Update();
        while (Asura_NetLinkManager::GetStatus() == ASURA_NETLINK_DISCONNECTING) {
            RenderStartingNetworkMode();
            Asura_Thread_System::DelayCurrentThread(0.01f, true);
            Asura_NetLinkManager::Update();
        }
    }
}
