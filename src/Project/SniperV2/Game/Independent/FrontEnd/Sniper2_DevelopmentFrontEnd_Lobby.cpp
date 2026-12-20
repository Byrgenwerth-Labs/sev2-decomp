#include "FrontEnd/Sniper2_DevelopmentFrontEnd_Lobby.h"
#include "Core/Asura_String.h"
#include "Core/Sniper2_Settings.h"
#include "FrontEnd/Sniper2_DevelopmentFrontEnd.h"
#include "FrontEnd/Sniper2_FrontEnd_Lobby.h"
#include "Input/Asura_ControlManager.h"
#include "Input/Asura_Input.h"
#include "Interface/Asura_CommandConsole.h"
#include "Network/Asura_Network.h"
#include "Network/Online/Asura_Lobby.h"
#include "Rendering/Asura_Font_System.h"
#include "Rendering/Asura_Render.h"
#include "Rendering/Asura_Viewport.h"
#include "Rendering/Sniper2_Font_System.h"

// data: 0x01E6649C
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
bool Sniper2_DevelopmentFrontEnd_Lobby::s_bInitialised = false;
// data: 0x01E6649D
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
bool Sniper2_DevelopmentFrontEnd_Lobby::s_bLastHighlightActionIncrement = false;
// data: 0x01A36CF8
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
SNIPER2_DFEL_OPTIONS Sniper2_DevelopmentFrontEnd_Lobby::s_eCurrentlyHighlightedOption = NUM_SNIPER2_DFEL_OPTIONS;

// data: 0x01A36CFC
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
static float dbg_fFontSize = 0.0015f;
// data: 0x01A36D00
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
static float dbg_fYPositionSpacing = 0.075f;
// data: 0x01A36D04
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
static float dbg_fYPositionStart = 0.15f;










// match: 0x01653F50
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
static bool IsDebouncedKeyPressed(SNIPER2_DFE_BUTTON eButton)
{
    return Asura_Input::IsDebouncedKeyPressed(0u, Sniper2_DevelopmentFrontEnd::s_auDFEControls[eButton]);
}




// match: 0x01653FB0
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
void Sniper2_DevelopmentFrontEnd_Lobby::Render()
{
    Asura_Render::BeginFrame();
    Asura_Render::ClearScreen(0xFF000000);
    const int uFontHandle = Sniper2_Font_System::GetDefaultFontHandle();
    Asura_Font_System::SetFont(uFontHandle);
    float fFontSize = (float)Asura_Viewport::GetWidth() * dbg_fFontSize;
    Asura_Font_System::Print(0.75f, 0.08f, fFontSize, 0xFFB0B0B0, 5u, "DEVELOPER LOBBY");

    float fXPosition = 0.05f;
    float fYPosition = dbg_fYPositionStart;

    char szBuffer[256];
    const char *szPending = Asura_Lobby_System::IsStableState(NULL) ? "" : Sniper2_DevelopmentFrontEnd::GetPendingText();
    Asura_PrintfToBfr(szBuffer, "State: (%d) %s %s", 256u, true, Asura_Lobby_System::GetState(), Asura_Lobby_System::GetStateDebugText(NULL), szPending);
    Asura_Font_System::Print(fXPosition, fYPosition, fFontSize, Sniper2_DevelopmentFrontEnd::GetUnselectedOptionColour(), 3u, szBuffer);
    fYPosition += dbg_fYPositionSpacing;

    if (Asura_Lobby_System::GetErrorCode()) {
        int iError = Asura_Lobby_System::GetErrorCode();
        const char *szError = Asura_Network::GetStringFromNDR((ASURA_NETWORK_DISCONNECT_REASON)iError);
        Asura_PrintfToBfr(szBuffer, "Error: (%d) %s", 256u, true, iError, szError);
        Asura_Font_System::Print(fXPosition, fYPosition, fFontSize, Sniper2_DevelopmentFrontEnd::GetUnselectedOptionColour(), 3u, szBuffer);
        fYPosition += dbg_fYPositionSpacing;
    }

    fYPosition += dbg_fYPositionSpacing;

    Asura_ReliableConnectionID xHostID;
    const Asura_Lobby *pxLobby = Asura_Lobby_System::GetLobby();
    if (pxLobby != NULL) {
        xHostID = pxLobby->GetHostID();
    }

    for (unsigned int uPlayer = 0u; uPlayer < Asura_Lobby_System::GetNumPlayers(); ++uPlayer) {
        const Asura_Lobby_Player *pxPlayer = Asura_Lobby_System::GetPlayerByIndex(uPlayer);
        if (pxPlayer != NULL) {
            Asura_PrintfToBfr(szBuffer, "%d: %-20S %s", 256u, true, uPlayer, pxPlayer->GetName(), pxPlayer->GetID() == xHostID ? "Host" : "Client");
            Asura_Font_System::Print(fXPosition, fYPosition, fFontSize * 0.8f, Sniper2_DevelopmentFrontEnd::GetUnselectedOptionColour(), 3u, szBuffer);
            fYPosition += dbg_fYPositionSpacing * 0.8f;
        }
    }

    fYPosition += dbg_fYPositionSpacing;

    Asura_Font_System::Print(fXPosition, fYPosition, fFontSize, GetOptionColour(SNIPER2_DFEL_OPTION_SEND_INVITE), 3u, "Send Invite");
    fYPosition += dbg_fYPositionSpacing;

    Asura_Font_System::Print(fXPosition, fYPosition, fFontSize, GetOptionColour(SNIPER2_DFEL_OPTION_START_GAME), 3u, "Start Game");
    fYPosition += dbg_fYPositionSpacing;

    Asura_Font_System::Print(fXPosition, fYPosition, fFontSize, GetOptionColour(SNIPER2_DFEL_OPTION_TOGGLE_READY), 3u, "Toggle Ready");
    fYPosition += dbg_fYPositionSpacing;

    Asura_Font_System::Print(fXPosition, fYPosition, fFontSize, GetOptionColour(SNIPER2_DFEL_OPTION_LEAVE), 3u, "Leave");
    fYPosition += dbg_fYPositionSpacing;

    Asura_CommandConsole::Render();
    Asura_Render::EndFrame();
}



































































// match: 0x016545B0
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
bool Sniper2_DevelopmentFrontEnd_Lobby::Update()
{
    Asura_Input::Update();
    Asura_ControlManager::Update();
    Asura_CommandConsole::Update();
    if (!Asura_CommandConsole::IsConsoleDown()) {
        Update_KeyControls();
        Update_HighlightedOption();
    }
    bool bFinished = Sniper2_FrontEnd_Lobby::Update();
    bool bExit = !s_bInitialised || bFinished || (!Asura_Lobby_System::GetLobby() && !Asura_Lobby_System::GetErrorCode());
    return !bExit;
}









// match: 0x01654690
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
void Sniper2_DevelopmentFrontEnd_Lobby::Update_KeyControls()
{
    if (IsDebouncedKeyPressed(SNIPER2_DFE_BUTTON_CANCEL)) {
        if (IsOptionSelectable(SNIPER2_DFEL_OPTION_LEAVE)) {
            Leave();
        }
    } else if (IsDebouncedKeyPressed(SNIPER2_DFE_BUTTON_UP)) {
        s_eCurrentlyHighlightedOption = (SNIPER2_DFEL_OPTIONS)((s_eCurrentlyHighlightedOption - 1) % NUM_SNIPER2_DFEL_OPTIONS);
        s_bLastHighlightActionIncrement = false;
    } else if (IsDebouncedKeyPressed(SNIPER2_DFE_BUTTON_DOWN)) {
        s_eCurrentlyHighlightedOption = (SNIPER2_DFEL_OPTIONS)((s_eCurrentlyHighlightedOption + 1) % NUM_SNIPER2_DFEL_OPTIONS);
        s_bLastHighlightActionIncrement = true;
    } else if (IsDebouncedKeyPressed(SNIPER2_DFE_BUTTON_SELECT)) {
        OnAccept();
    }
}










// match: 0x016547A0
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
void Sniper2_DevelopmentFrontEnd_Lobby::Update_HighlightedOption()
{
    int iOption = s_eCurrentlyHighlightedOption;
    while (!IsOptionSelectable((SNIPER2_DFEL_OPTIONS)iOption)) {
        s_bLastHighlightActionIncrement ? ++iOption : --iOption;
        if (iOption < 0) {
            iOption = NUM_SNIPER2_DFEL_OPTIONS;
        } else if (iOption > NUM_SNIPER2_DFEL_OPTIONS) {
            iOption = 0;
        }
        if (iOption == s_eCurrentlyHighlightedOption) {
            iOption = NUM_SNIPER2_DFEL_OPTIONS;
            break;
        }
    }
    s_eCurrentlyHighlightedOption = (SNIPER2_DFEL_OPTIONS)iOption;
}





// match: 0x01654890
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
void Sniper2_DevelopmentFrontEnd_Lobby::OnAccept()
{
    switch (s_eCurrentlyHighlightedOption) {
    case SNIPER2_DFEL_OPTION_SEND_INVITE:
        Asura_Lobby_System::InviteFriends();
        break;
    case SNIPER2_DFEL_OPTION_START_GAME:
        Asura_Lobby_System::StartGame();
        break;
    case SNIPER2_DFEL_OPTION_TOGGLE_READY:
        break;
    case SNIPER2_DFEL_OPTION_LEAVE:
        Leave();
        break;
    default:
        break;
    }
}














// match: 0x01654920
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
void Sniper2_DevelopmentFrontEnd_Lobby::Leave()
{
    if (Asura_Lobby_System::GetErrorCode()) {
        Asura_Lobby_System::ClearErrorCode();
    }
    Asura_Lobby_System::LeaveLobby(27);
}


// match: 0x01654980
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
bool Sniper2_DevelopmentFrontEnd_Lobby::IsOptionSelectable(SNIPER2_DFEL_OPTIONS eOption)
{
    if (Asura_Lobby_System::IsStableState(NULL)) {
        switch (eOption) {
        case SNIPER2_DFEL_OPTION_SEND_INVITE:
            return true;
        case SNIPER2_DFEL_OPTION_START_GAME:
            return Asura_Lobby_System::CanStartGame();
        case SNIPER2_DFEL_OPTION_TOGGLE_READY:
            return false;
        case SNIPER2_DFEL_OPTION_LEAVE:
            return true;
        default:
            break;
        }
    }
    return false;
}
// match: 0x01654A30
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
unsigned int Sniper2_DevelopmentFrontEnd_Lobby::GetOptionColour(SNIPER2_DFEL_OPTIONS eOption)
{
    if (s_eCurrentlyHighlightedOption == eOption) {
        return Sniper2_DevelopmentFrontEnd::GetSelectedOptionColour();
    } else if (IsOptionSelectable(eOption)) {
        return Sniper2_DevelopmentFrontEnd::GetUnselectedOptionColour();
    }
    return Sniper2_DevelopmentFrontEnd::GetUnselectedOptionColour();
}



// match: 0x01654AB0
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
bool Sniper2_DevelopmentFrontEnd_Lobby::Initialise(int iLobbyToJoin)
{
    if (!s_bInitialised) {
        bool bLobbyInitialised = Sniper2_FrontEnd_Lobby::IsInitialised();
        if (!bLobbyInitialised) {
            bLobbyInitialised = Sniper2_FrontEnd_Lobby::Initialise();
        }
        if (bLobbyInitialised) {
            if (iLobbyToJoin >= 0) {
                Sniper2_FrontEnd_Lobby::Browse_ListGameJoin(iLobbyToJoin);
            } else {
                Sniper2_FrontEnd_Lobby::CreateLobbyForAutomatch();
                if (!Sniper2_FrontEnd_Lobby::GetDedicatedMapHash()) {
                    Asura_String xLevelName(Sniper2_Settings::GetLevelName());
                    Asura_String xFileName;
                    xLevelName.SplitFilename(NULL, &xFileName, NULL);
                    Sniper2_FrontEnd_Lobby::RequestMap(xFileName.GetHash());
                } else {
                    Sniper2_FrontEnd_Lobby::RequestMap(Sniper2_FrontEnd_Lobby::GetDedicatedMapHash());
                }
            }
            s_bInitialised = true;
        }
    }
    return s_bInitialised;
}














// match: 0x01654C70
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
void Sniper2_DevelopmentFrontEnd_Lobby::Shutdown()
{
    if (s_bInitialised) {
        if (Sniper2_FrontEnd_Lobby::IsInitialised()) {
            Sniper2_FrontEnd_Lobby::Shutdown(false);
        }
        s_bInitialised = false;
    }
}


// match: 0x01654CE0
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
bool Sniper2_DevelopmentFrontEnd_Lobby::IsRequestingGame()
{
    return Asura_Lobby_System::IsReadyToJoinGame();
}
// match: 0x01654D30
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
bool Sniper2_DevelopmentFrontEnd_Lobby::IsRequestingLobby()
{
    return Asura_Lobby_System::GetLobby() != NULL;
}
// match: 0x01654D80
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
void Sniper2_DevelopmentFrontEnd_Lobby::Browse_Init()
{
    if (!Sniper2_FrontEnd_Lobby::IsInitialised()) {
        Sniper2_FrontEnd_Lobby::Initialise();
    }
    Browse_Refresh();
}

// match: 0x01654DE0
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
void Sniper2_DevelopmentFrontEnd_Lobby::Browse_Refresh()
{
    Sniper2_FrontEnd_Lobby::Browse_Refresh(false);
}
// match: 0x01654E30
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
void Sniper2_DevelopmentFrontEnd_Lobby::Browse_Cancel()
{
    Asura_Lobby_System::CancelSearch();
    if (Sniper2_FrontEnd_Lobby::IsInitialised()) {
        Sniper2_FrontEnd_Lobby::Shutdown(false);
    }
}

// match: 0x01654E90
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
bool Sniper2_DevelopmentFrontEnd_Lobby::Browse_IsRefreshing()
{
    return Asura_Lobby_System::GetSearchState() == ASURA_LOBBY_SEARCHSTATE_SEARCHING;
}
// match: 0x01654EF0
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
bool Sniper2_DevelopmentFrontEnd_Lobby::Browse_CanSelect()
{
    return !Browse_IsRefreshing();
}
// match: 0x01654F50
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
void Sniper2_DevelopmentFrontEnd_Lobby::Browse_OnAccept()
{
    if (Asura_Lobby_System::GetNumSearchResults() > 0) {
        return;
    }
    Browse_Refresh();
}




// match: 0x01654FB0
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
const char *Sniper2_DevelopmentFrontEnd_Lobby::Browse_GetListingDesc(int iListing, bool bExtended)
{
    static const unsigned int ls_uDescriptionLength = 40;
    static char ls_acDescription[ls_uDescriptionLength];
    if (Browse_IsRefreshing()) {
        if (!bExtended) {
            const char *szPendingText = Sniper2_DevelopmentFrontEnd::GetPendingText();
            Asura_PrintfToBfr(ls_acDescription, "Refreshing%s", ls_uDescriptionLength, true, szPendingText);
        }
        return bExtended ? NULL : ls_acDescription;
    } else {
        if (Browse_GetNumResults() > 0) {
            if (iListing < Browse_GetNumResults()) {
                const Asura_Lobby_ListEntry *pxGame = Sniper2_FrontEnd_Lobby::Browse_GetListGame(iListing);
                if (pxGame != NULL) {
                    if (bExtended) {
                        Asura_PrintfToBfr(ls_acDescription, "%dms - %d/%d - %S", ls_uDescriptionLength, true, pxGame->GetPing(), pxGame->GetNumPlayers(), pxGame->GetMaxPlayers(), L"TODO:MAP");
                    } else {
                        Asura_PrintfToBfr(ls_acDescription, "%S", ls_uDescriptionLength, true, pxGame->GetDescription());
                    }
                    return ls_acDescription;
                }
            } else {
                return bExtended ? NULL : "Invalid Result";
            }
        }
    }
    return bExtended ? NULL : "No Results";
}

















// match: 0x016551C0
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
int Sniper2_DevelopmentFrontEnd_Lobby::Browse_GetNumResults()
{
    return Asura_Lobby_System::GetNumSearchResults();
}
