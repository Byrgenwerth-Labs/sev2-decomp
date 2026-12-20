#pragma once

// guess: SNIPER2_DFEL_OPTIONS: read by 2 modules; narrowest common header (2 readers)
// pdbx: 0x147B7, 4 bytes
enum SNIPER2_DFEL_OPTIONS {
    SNIPER2_DFEL_OPTION_SEND_INVITE = 0,
    SNIPER2_DFEL_OPTION_START_GAME = 1,
    SNIPER2_DFEL_OPTION_TOGGLE_READY = 2,
    SNIPER2_DFEL_OPTION_LEAVE = 3,
    NUM_SNIPER2_DFEL_OPTIONS = 4,
};

// guess: Sniper2_DevelopmentFrontEnd_Lobby: out-of-line functions in Sniper2_DevelopmentFrontEnd_Lobby.cpp (20)
// pdbx: 0x147C3, 1 bytes
class Sniper2_DevelopmentFrontEnd_Lobby {
public:
    static bool Initialise(int iLobbyToJoin);
    static void Shutdown();
    static void Render();
    static bool Update();
    static bool IsRequestingGame();
    static bool IsRequestingLobby();
    static bool IsInitialised();
    static void Browse_Init();
    static void Browse_Refresh();
    static void Browse_Cancel();
    static bool Browse_CanSelect();
    static void Browse_OnAccept();
    static bool Browse_IsRefreshing();
    static const char *Browse_GetListingDesc(int iListing, bool bExtended);
    static int Browse_GetNumResults();
    static SNIPER2_DFEL_OPTIONS GetCurrentHighlightedOption();
private:
    static void Update_KeyControls();
    static void Update_HighlightedOption();
    static bool IsOptionSelectable(SNIPER2_DFEL_OPTIONS eOption);
    static unsigned int GetOptionColour(SNIPER2_DFEL_OPTIONS eOption);
    static void Leave();
    static void OnAccept();
    static bool s_bInitialised;
    static bool s_bLastHighlightActionIncrement;
    static SNIPER2_DFEL_OPTIONS s_eCurrentlyHighlightedOption;
};
