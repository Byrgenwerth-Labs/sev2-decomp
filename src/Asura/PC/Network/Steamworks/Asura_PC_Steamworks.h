#pragma once

#include "Collections/Deprecated/Asura_List.h"
#include "steam/steam_api.h"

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


































































class Asura_PC_Steamworks_KeyValuePair {
public:
    Asura_PC_Steamworks_KeyValuePair();

    // match: 0x0140F4E0
    Asura_PC_Steamworks_KeyValuePair(Asura_String &xKey)
    {

        m_szValue[0] = 0;
        SetKey(xKey.GetString());
    }
    // match: 0x0140F890
    Asura_PC_Steamworks_KeyValuePair(const Asura_PC_Steamworks_KeyValuePair &xToCopy) {

        Asura_Mem::Copy(m_szKey, xToCopy.m_szKey, sizeof(m_szKey));
        Asura_Mem::Copy(m_szValue, xToCopy.m_szValue, sizeof(m_szValue));
        m_uKey = Asura_GetHashID(m_szKey);
    }

    int GetValueAsInteger() const;
    void WriteValueAsRaw(void *, unsigned int) const;



































    // match: 0x014101E0
    unsigned int GetKeyHash() const { return m_uKey; }
    const char *GetKey() const;
    const char *GetValue() const;
    void __cdecl SetKey(const char *, ...);
    void __cdecl SetValue(const char *, ...);
    void SetRawValue(const void *, unsigned int);

private:
    unsigned int m_uKey;
    char m_szKey[32];
    char m_szValue[128];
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
    // match: 0x014133B0
    static unsigned int GetLoopbackAddress() { return 0x7F000001; }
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



















// vtable: 0x019C0034
template<class T>
class Asura_PC_Steam_Callback : public CCallbackBase {
private:
    Asura_PC_Steam_Callback();

public:




    // match: 0x0140E370
    Asura_PC_Steam_Callback(void (__cdecl *pfnVoidFunc)(const T *const))
    {

        m_pfnFunction = pfnVoidFunc;

        m_eType = TYPE_NOT_SET;
        m_xAPICall = 0;
    }
    // match: 0x0140E7F0
    ~Asura_PC_Steam_Callback() {}
    // match: 0x0140E400
    virtual void Run(void *pxParam)
    {
        if (m_pfnFunction) {

            m_pfnFunction(static_cast<const T *>(pxParam));
        }
    }
    // match: 0x0140E470
    virtual void Run(void *pxParam, bool bIOFailure, unsigned __int64 xSteamAPICall)
    {
        ASURA_ASSERT(xSteamAPICall == m_xAPICall, "");
        ASURA_ASSERT(!bIOFailure, "Steam IO failure");

        m_xAPICall = 0;

        if (m_pfnFunction) {

            m_pfnFunction(static_cast<const T *>(pxParam));
        }
    }
    // match: 0x0140DE30
    virtual void Register(bool bGameServer)
    {
        ASURA_ASSERT(m_eType == TYPE_NOT_SET, "Register or Set has already been called");

        if (m_nCallbackFlags & k_ECallbackFlagsRegistered) {

            Unregister();
        }

        if (bGameServer) {

            m_nCallbackFlags |= k_ECallbackFlagsGameServer;
        }

        SteamAPI_RegisterCallback(this, T::k_iCallback);

        m_eType = TYPE_CALLBACK;
    }
    // match: 0x0140DF50
    virtual void Unregister()
    {
        ASURA_ASSERT(m_eType == TYPE_CALLBACK, "Should not be unregistering");

        SteamAPI_UnregisterCallback(this);
    }
    // match: 0x0140E5D0
    virtual void Set(unsigned __int64 xAPICall)
    {
        m_iCallback = T::k_iCallback;

        if (m_xAPICall) {

            SteamAPI_UnregisterCallResult(this, m_xAPICall);
        }

        if (xAPICall) {

            SteamAPI_RegisterCallResult(this, xAPICall);
        }

        m_xAPICall = xAPICall;
        m_eType = TYPE_CALLRESULT;
    }
    // match: 0x0140E6C0
    virtual void UnSet()
    {
        ASURA_ASSERT(m_eType == TYPE_CALLRESULT, "Should not be unsetting");

        if (m_xAPICall) {

            SteamAPI_UnregisterCallResult(this, m_xAPICall);
        }
    }
    // match: 0x0140E7B0
    virtual int GetCallbackSizeBytes()
    {
        return sizeof(T);
    }

private:
    enum STEAM_CALLBACK_TYPE {
        TYPE_NOT_SET,
        TYPE_CALLBACK,
        TYPE_CALLRESULT
    };

    void (__cdecl *m_pfnFunction)(const T *const);
    unsigned __int64 m_xAPICall;
    STEAM_CALLBACK_TYPE m_eType;
};














































// match: 0x01080410
inline bool Asura_PC_Steamworks::IsInUse() { return s_bIsInitialised || s_bServerInitialised; }
// match: 0x01081E60
inline bool Asura_PC_Steamworks::IsSteamworksEnabled() { return s_bIsInitialised; }


























// match: 0x013E8510
inline void Asura_PC_Steamworks::BypassApplicationMutex() { s_bShouldUseAppMutex = false; }






// match: 0x013F82B0
inline bool Asura_PC_Steamworks::IsUsingGameSocket(ASURA_PC_STEAMWORKS_GAMESOCKET_TYPE eType) { return s_eGameSocketType == eType; }
