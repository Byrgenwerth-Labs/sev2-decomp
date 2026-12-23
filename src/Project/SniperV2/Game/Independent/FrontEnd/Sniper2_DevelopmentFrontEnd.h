#pragma once

#include "Collections/Deprecated/Asura_List.h"

class Asura_String;

enum SNIPER2_DFE_BUTTON {
    SNIPER2_DFE_BUTTON_UP = 0,
    SNIPER2_DFE_BUTTON_DOWN = 1,
    SNIPER2_DFE_BUTTON_LEFT = 2,
    SNIPER2_DFE_BUTTON_RIGHT = 3,
    SNIPER2_DFE_BUTTON_SELECT = 4,
    SNIPER2_DFE_BUTTON_CANCEL = 5,
    NUM_SNIPER2_DFE_BUTTON = 6
};

enum SNIPER2_DFE_GAMEMODES {
    SNIPER2_DFE_GAMEMODE_SP_LOAD_LEVEL = 0,
    SNIPER2_DFE_GAMEMODE_SP_LOAD_LEVEL_IN_TOOLS = 1,
    SNIPER2_DFE_GAMEMODE_MP_HOST_NETWORK_GAME = 2,
    SNIPER2_DFE_GAMEMODE_MP_JOIN_NETWORK_GAME = 3,
    SNIPER2_DFE_GAMEMODE_FRONTEND = 4,
    NUM_SNIPER2_DFE_GAMEMODES = 5
};

enum SNIPER2_DFE_MENUMODE {
    SNIPER2_DFE_MENUMODE_GAMESETUP = 0,
    SNIPER2_DFE_MENUMODE_CHOOSING_NETWORK = 1,
    SNIPER2_DFE_MENUMODE_STARTING_NETWORK = 2,
    SNIPER2_DFE_MENUMODE_LOBBY = 3,
    NUM_DFE_MENUMODES = 4
};

enum SNIPER2_DFE_OPTIONS {
    SNIPER2_DFE_OPTION_GAME_MODE = 0,
    SNIPER2_DFE_OPTION_GAME_TYPE = 1,
    SNIPER2_DFE_OPTION_DIFFICULTY = 2,
    SNIPER2_DFE_OPTION_SEARCH_WITH_WILDCARD = 3,
    SNIPER2_DFE_OPTION_LEVEL_SELECTION = 4,
    SNIPER2_DFE_OPTION_NUM_PLAYERS = 5,
    SNIPER2_DFE_OPTION_SERVER_TO_JOIN = 6,
    SNIPER2_DFE_OPTION_ACCEPT = 7,
    SNIPER2_DFE_OPTION_QUIT = 8,
    NUM_SNIPER2_DFE_OPTIONS = 9
};

enum SNIPER2_DFE_MPCONNECTION {
    SNIPER2_DFE_MPCONNECTION_DIRECT = 0,
    SNIPER2_DFE_MPCONNECTION_LOBBY = 1,
    NUM_SNIPER2_DFE_MPCONNECTIONS = 2
};

enum SNIPER2_DFE_MP_GAMETYPES {
    SNIPER2_DFE_MP_GAMETYPE_COOP = 0,
    SNIPER2_DFE_MP_GAMETYPE_ADVERSARIAL = 1,
    SNIPER2_DFE_MP_GAMETYPE_KILLTALLY = 2,
    SNIPER2_DFE_MP_GAMETYPE_BOMBINGRUN = 3,
    SNIPER2_DFE_MP_GAMETYPE_OVERWATCH = 4,
    NUM_SNIPER2_DFE_MP_GAMETYPES = 5
};

class Sniper2_DevelopmentFrontEnd {
    friend class Sniper2_DevelopmentFrontEnd_Lobby;
public:
    static void Initialise();
    static void Update();
    static void Shutdown();
    static unsigned int GetButtonKeyID(SNIPER2_DFE_BUTTON);














    // match: 0x014E8AB0
    static bool IsSetupComplete() { return s_bSetupComplete; }
    // match: 0x014E8AF0
    static bool IsUserFrontEndRequested() { return s_bUserFrontEndRequested; }
    // match: 0x014E8B30
    static bool IsQuitRequested() { return s_bQuitRequested; }



    static unsigned int s_auDFEControls[NUM_SNIPER2_DFE_BUTTON];
    static bool UsingDevFE();
    static SNIPER2_DFE_GAMEMODES GetGameMode();
    static const SNIPER2_DFE_MENUMODE &GetMenuMode();
    static SNIPER2_DFE_OPTIONS GetCurrentHighlightedOption();
    static SNIPER2_DFE_MPCONNECTION GetCurrentMPConnection();
    static bool GetMPConnectionChosen();
    static void FindLevelName(unsigned int, Asura_String &);
private:
    static void AddLevelFile(const char *);
    static void GetLevelFiles(Asura_List<Asura_String> &);
    static const char *GetServerDesc(int, bool);
    static bool NeedToStartNetworkMode();
    static void RenderChoosingNetworkMode();
    static void RenderStartingNetworkMode();
    static void StartNetworkMode();
    static bool UpdateStartingNetworkMode();
    static void ShutdownNetworkMode();
    static void Platform_Initialise();
    static void Platform_Shutdown();
    static void Update_SelectedServer();
    static void Update_KeyControls();
    static void Platform_Update_KeyControls();
    static void ModifySelection(bool);
    static void Render();
    static SNIPER2_DFE_OPTIONS GetOptionFromYCoord(float);
    static void OnAccept();
    static void OnQuit();
    static bool MatchWithWildcard(char *, char *);
    static const char *GetPendingText();
    static void AlterChosenWildcardLevel(bool);
    static void AlterChosenWildcard(bool);
    static void AlterGameMode(bool);
    static void AlterGameType(bool);
    static void AlterDifficulty(bool);
    static void AlterNumPlayers(bool);
    static void AlterServerToJoin(bool);
    static bool IsOptionSelectable(SNIPER2_DFE_OPTIONS);
    static bool IsOptionModifyable(SNIPER2_DFE_OPTIONS);
    static bool IsNetwork();
    static bool IsServer();
    static unsigned int GetSelectedOptionColour();
    static unsigned int GetUnselectedOptionColour();
    static unsigned int GetUnavailableOptionColour();
    static unsigned int GetOptionColour(SNIPER2_DFE_OPTIONS, bool);
    static void OnLeaveMode(SNIPER2_DFE_GAMEMODES);
    static void OnEnterMode(SNIPER2_DFE_GAMEMODES);
    static bool s_bSetupComplete;
    static float s_fIgnoreInputTimer;
    static SNIPER2_DFE_OPTIONS s_eCurrentlyHighlitOption;
    static SNIPER2_DFE_GAMEMODES s_eCurrentGameMode;
    static SNIPER2_DFE_MPCONNECTION s_eCurrentMPConnection;
    static bool s_bMPConnectionChosen;
    static SNIPER2_DFE_MP_GAMETYPES s_eCurrentGameType;
    static unsigned int s_uCurrentDifficultyIndex;
    static int s_iNumberOfPlayers;
    static int s_iNetworkSessionIndex;
    static int s_iTimeOfDay;
    static int s_aaiMinMaxPlayers[5][2];
    static const char *s_aszGameModeNames[5];
    static const bool s_abGameModesAvailable[5];
    static const char *s_aszGameTypeNames[5];
    static bool s_abGameTypeAvailable[5];
    static Asura_String *s_apxLevelNamesForEachWildcard[6];
    static char *s_aszFileWildcards[6];
    static char *s_aszWildcardNames[6];
    static int s_aiNumFilesWithWildcards[6];
    static int s_aiCurrentFileWithWildcard[6];
    static int s_iCurrentWildcardChosen;
    static unsigned int s_uBlankWildcardIndex;
    static bool s_bLevelNumberInitialised;
    static SNIPER2_DFE_MENUMODE s_eMenuMode;
    static bool s_bUserFrontEndRequested;
    static bool s_bQuitRequested;
    static bool s_bUsingDevFE;
    static bool s_bConfirmQuit;
    static bool s_bConfirmQuitValue;
    static bool s_bANTSInitialised;
    static float s_fLastCursorXCoord;
    static bool s_bIsModifyingSelection;
};
