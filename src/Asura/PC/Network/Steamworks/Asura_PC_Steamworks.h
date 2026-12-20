#pragma once

#include "Collections/Deprecated/Asura_List.h"

struct Asura_NetAddress;
class Asura_PC_Steamworks_KeyValuePair;
class Asura_PC_Steamworks_LobbyFilter;
class Asura_PC_SteamServer_Data;
class Asura_PC_SteamworksLobby_Data;
class Asura_PC_Steamworks_ServerList;
class Asura_PC_Steamworks_InviteList;
template<class T> class Asura_PC_Steam_Callback;
class CSteamID;
struct LobbyMatchList_t;
struct LobbyDataUpdate_t;
struct LobbyInvite_t;
struct GameLobbyJoinRequested_t;
struct GameOverlayActivated_t;
struct SteamShutdown_t;

enum ASURA_PC_STEAMWORKS_SERVER_TYPE {
    ASURA_PC_STEAMWORKS_SERVER_LAN = 0,
    ASURA_PC_STEAMWORKS_SERVER_INTERNET = 1
};

enum ASURA_PC_STEAMWORKS_SEARCH_TYPE {
    ASURA_PC_STEAMWORKS_SEARCH_TYPE_NONE = 0,
    ASURA_PC_STEAMWORKS_SEARCH_TYPE_SERVER = 1,
    ASURA_PC_STEAMWORKS_SEARCH_TYPE_LOBBY = 2
};

enum ASURA_PC_STEAMWORKS_OVERLAY {
    ASURA_PC_STEAMWORKS_OVERLAY_FRIENDS = 0,
    ASURA_PC_STEAMWORKS_OVERLAY_COMMUNITY = 1,
    ASURA_PC_STEAMWORKS_OVERLAY_PLAYERS = 2,
    ASURA_PC_STEAMWORKS_OVERLAY_SETTINGS = 3,
    ASURA_PC_STEAMWORKS_OVERLAY_STORE = 4
};

enum ASURA_PC_STEAMWORKS_GAMESOCKET_TYPE {
    ASURA_PC_STEAMWORKS_GAMESOCKET_BSD = 0,
    ASURA_PC_STEAMWORKS_GAMESOCKET_STEAMWORKS = 1
};

class Asura_PC_Steamworks {
public:
    static void Initialise(const bool);
    static void Update();
    static void Shutdown();
    static void PreAudioReset();
    static const char *GetStringFromAddress(const Asura_NetAddress &, unsigned short);
    static bool GetAddressFromString(const char *, Asura_NetAddress *, unsigned short *);
    static bool IsInUse();
    static bool IsSteamworksEnabled();
    static bool IsInitialised();
    static void BeginServerSearch(const ASURA_PC_STEAMWORKS_SERVER_TYPE, const Asura_PC_Steamworks_KeyValuePair *, unsigned int);
    static void BeginLobbySearch(const Asura_PC_Steamworks_LobbyFilter *, const unsigned int, const Asura_List<Asura_String> *, const unsigned int);
    static const Asura_PC_SteamServer_Data *GetServerSearchResult(const unsigned int);
    static const Asura_PC_SteamworksLobby_Data *GetLobbySearchResult(const unsigned int);
    static ASURA_PC_STEAMWORKS_SEARCH_TYPE GetSearchType();
    static unsigned int GetNumSearchResults();
    static bool IsSearchFinished();
    static void ClearSearch();
    static void RegisterConsoleCmds();
    static void ShowSteamOverlay(const ASURA_PC_STEAMWORKS_OVERLAY);
    static void ShowSteamOverlayToUser(const CSteamID, bool);
    static void ShowSteamOverlayToWebPage(const char *const);
    static bool IsSteamOverlayActive();
    static unsigned int GetLoopbackAddress();
    static void BypassApplicationMutex();
    static bool IsSteamCommandLineParam(const char *);
    static void DealWithCommandLineParam(const char *, const char *);
    static bool HasInviteForLobby(const CSteamID &);
    static void SetGameSocketType(ASURA_PC_STEAMWORKS_GAMESOCKET_TYPE);
    static bool IsUsingGameSocket(ASURA_PC_STEAMWORKS_GAMESOCKET_TYPE);
private:
    Asura_PC_Steamworks();
    ~Asura_PC_Steamworks();
    static bool ShouldCreateAppMutex();
    static bool ConsoleCmd_EnableSteamworks(bool);
    static bool ConsoleCmd_DisableSteamworks(bool);
    static bool ConsoleCmd_SteamworksStatus(bool);
    static bool ConsoleCmd_StartVoiceRecording(bool);
    static bool ConsoleCmd_StopVoiceRecording(bool);
    static bool ConsoleCmd_IsVoiceRecording(bool);
    static void AudioVoiceBufferCallback(void *);
    static void Callback_LobbyList(const LobbyMatchList_t *const);
    static void Callback_LobbyData(const LobbyDataUpdate_t *const);
    static void Callback_LobbyInvite(const LobbyInvite_t *const);
    static void Callback_GameJoinRequest(const GameLobbyJoinRequested_t *const);
    static void Callback_OverlayToggled(const GameOverlayActivated_t *const);
    static void Callback_Shutdown(const SteamShutdown_t *const);
    static void Project_PrepareToShutdown();
    static bool s_bSteamworksEnabled;
    static bool s_bIsInitialised;
    static bool s_bServerInitialised;
    static bool s_bSearching;
    static float s_fSearchStartTime;
    static ASURA_PC_STEAMWORKS_SEARCH_TYPE s_eSearchType;
    static unsigned int s_uNumSearchResults;
    static Asura_PC_SteamworksLobby_Data *s_pxLobbyList;
    static Asura_List<Asura_String> s_xLobbyMetaData;
    static Asura_PC_SteamServer_Data *s_pxServerList;
    static Asura_PC_Steamworks_ServerList s_xServerListResponse;
    static void *s_xServerListRequest;
    static bool s_bSteamOverlayActive;
    static bool s_bShouldUseAppMutex;
    static Asura_PC_Steamworks_InviteList s_xInviteList;
    static ASURA_PC_STEAMWORKS_GAMESOCKET_TYPE s_eGameSocketType;
    static Asura_PC_Steam_Callback<LobbyMatchList_t> s_xCallback_LobbyList;
    static Asura_PC_Steam_Callback<LobbyDataUpdate_t> s_xCallback_LobbyData;
    static Asura_PC_Steam_Callback<LobbyInvite_t> s_xCallback_LobbyInvite;
    static Asura_PC_Steam_Callback<GameLobbyJoinRequested_t> s_xCallback_GameJoinRequest;
    static Asura_PC_Steam_Callback<GameOverlayActivated_t> s_xCallback_OverlayToggled;
    static Asura_PC_Steam_Callback<SteamShutdown_t> s_xCallback_Shutdown;
};
