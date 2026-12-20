#pragma once

#include "steam/ISteamapps.h"
#include "steam/Steam_GameServer.h"
#include "Network/Asura_NetSocket.h"
#include "Core/Memory/Asura_Mem.h"

template <typename T> class Asura_List;
template <typename T> class Asura_PC_Steam_Callback;
class Asura_PC_Steamworks_ClientInfo;
class Asura_PC_Steamworks_ServerPlayer;
class CSteamID;
struct GSClientApprove_t;
struct GSClientDeny_t;
struct GSPolicyResponse_t;
struct SteamServerConnectFailure_t;
struct SteamServersConnected_t;
struct SteamServersDisconnected_t;

// pdbx: 0xA2F6, 16 bytes
class Asura_PC_Steamworks_ServerConfig {
public:
    // match: 0x01421C60
    Asura_PC_Steamworks_ServerConfig()
    {
        m_usMaxPlayers = 0;
        m_usCurrentPlayers = 0;
        m_usBotPlayers = 0;
        m_eAuthLevel = ASURA_PC_STEAMWORKS_NO_AUTHENTICATE;
        m_bPassworded = false;
    }
    /* 0x0000 */ unsigned short m_usMaxPlayers;
    /* 0x0002 */ unsigned short m_usCurrentPlayers;
    /* 0x0004 */ unsigned short m_usBotPlayers;
    /* 0x0008 */ ASURA_PC_STEAMWORKS_AUTH_LEVEL m_eAuthLevel;
    /* 0x000C */ bool m_bPassworded;
};

// pdbx: 0xA32B, 76 bytes
class Asura_PC_Steamworks_ServerPlayer {
    friend class Asura_PC_SteamworksServer;
public:
    void SetName(const wchar_t *);
    void SetScore(const unsigned int);
    void SetSteamID(const CSteamID);
private:
    /* 0x0000 */ CSteamID m_xSteamID;
    /* 0x0008 */ unsigned int m_uScore;
    /* 0x000C */ char m_szPlayerName[64];
};

// pdbx: 0xA2FB, 136 bytes
class Asura_PC_Steamworks_ServerBan {
public:
    // match: 0x0141DC10
    Asura_PC_Steamworks_ServerBan()
    {
        m_uSteamID = 0;
        Asura_Mem::Set(m_wszDisplayName, 0, sizeof(m_wszDisplayName));
    }
    /* 0x0000 */ unsigned __int64 m_uSteamID;
    /* 0x0008 */ wchar_t m_wszDisplayName[64];
};

// pdbx: 0x17AAA, 64 bytes
class Asura_PC_Steamworks_ClientInfo {
public:
    static const unsigned int uMAX_APPID_TO_CHECK = 8;
    /* 0x0000 */ Asura_NetAddress m_xAddress;
    /* 0x0010 */ unsigned short m_usPort;
    /* 0x0012 */ bool m_bPendingAuth;
    /* 0x0014 */ float m_fConnectionTime;
    /* 0x0018 */ unsigned int m_auAppIDs[8];
    /* 0x0038 */ unsigned int m_uNumAppIDs;
};

// pdbx: 0xA378, 1 bytes
class Asura_PC_SteamworksServer {
    friend class Asura_PC_Steamworks;
public:
    static void Create(const Asura_PC_Steamworks_ServerConfig *pxConfig);
    static void Terminate();
    static void AddServerProperty(const char *szKey, const char *szValue);
    static ASURA_PC_STEAMWORKS_AUTH_LEVEL GetAuthLevel();
    static bool IsServerRunning();
    static CSteamID GetSteamID();
    static unsigned __int64 GetSteamID_uint64();
    static unsigned int GetPublicIP();
    static void HandleUserConnection(CSteamID xSteamID, const unsigned int uIP, const unsigned short usPort, const void *pAuthBlob, const unsigned int uAuthBlobSize, const unsigned int *puAppIDs, const unsigned int uNumAppIDs);
    static void HandleUserDisconnection(CSteamID xSteamID);
    static void RegisterCallback_ClientAccept(void (__cdecl *pfnCallback)(const CSteamID, void *), void *pUserData);
    static void RegisterCallback_ClientReject(void (__cdecl *pfnCallback)(const CSteamID, const unsigned int, void *), void *pUserData);
    static void SetGamePort(const unsigned short usPort);
    static unsigned short GetGamePort();
    static void SetAuthPort(const unsigned short usPort);
    static unsigned short GetAuthPort();
    static void SetUpdatePort(const unsigned short usPort);
    static unsigned short GetUpdatePort();
    static void UpdatePlayers(const unsigned int uNumPlayers, Asura_PC_Steamworks_ServerPlayer *pxPlayers);
    static void UpdateNumPlayers(const unsigned short usNumPlayers);
    static void UpdateIsPassworded(const bool bIsPassworded);
    static void SetBroadcastData(const char *szData);
    static void SetTitleName(const char *szTitleName);
    static void SetMap(const char *szMap);
    static void SetServerName(const char *szServerName);
    static const char *GetServerName();
    static void AddBan(const unsigned __int64 uSteamID, const wchar_t *wszDisplayName);
    static void RemoveBan(const unsigned __int64 uSteamID);
    static const Asura_List<Asura_PC_Steamworks_ServerBan> *GetBanList();
protected:
    static void Initialise();
    static void Update();
    static void Shutdown();
private:
    Asura_PC_SteamworksServer();
    ~Asura_PC_SteamworksServer();
    static void Callback_SteamConnected(const SteamServersConnected_t *const pxParam);
    static void Callback_SteamDisconnected(const SteamServersDisconnected_t *const pxParam);
    static void Callback_SteamConnectFailure(const SteamServerConnectFailure_t *const pxParam);
    static void Callback_ClientApprove(const GSClientApprove_t *const pxParam);
    static void Callback_ClientDeny(const GSClientDeny_t *const pxParam);
    static void Callback_PolicyResponse(const GSPolicyResponse_t *const pxParam);
    static void RunCallback_AcceptClient(CSteamID xSteamID);
    static void RunCallback_RejectClient(CSteamID xSteamID, const unsigned int uReason);
    static void UpdateServerStatus();
    static void UpdateBasicServerData();
    static void LoadBanList();
    static void SaveBanList();
    static Asura_PC_Steam_Callback<SteamServersConnected_t> s_xCallback_SteamConnected;
    static Asura_PC_Steam_Callback<SteamServersDisconnected_t> s_xCallback_SteamDisconnected;
    static Asura_PC_Steam_Callback<SteamServerConnectFailure_t> s_xCallback_SteamConnectFailure;
    static Asura_PC_Steam_Callback<GSClientApprove_t> s_xCallback_ClientApprove;
    static Asura_PC_Steam_Callback<GSClientDeny_t> s_xCallback_ClientDeny;
    static Asura_PC_Steam_Callback<GSPolicyResponse_t> s_xCallback_PolicyResponse;
    static char *s_szGameTitle;
    static char *s_szServerName;
    static char s_szMapName[32];
    static bool s_bServerRunning;
    static bool s_bSteamConnected;
    static ASURA_PC_STEAMWORKS_AUTH_LEVEL s_eAuthLevel;
    static void (__cdecl *s_pfnAsuraCallback_ClientAccept)(const CSteamID, void *);
    static void (__cdecl *s_pfnAsuraCallback_ClientReject)(const CSteamID, const unsigned int, void *);
    static void *s_pCallbackUserData_Accept;
    static void *s_pCallbackUserData_Reject;
    static Asura_List<Asura_PC_Steamworks_ClientInfo> s_xClientList;
    static unsigned short s_usGamePort;
    static unsigned short s_usAuthPort;
    static unsigned short s_usUpdatePort;
    static Asura_PC_Steamworks_ServerConfig s_xServerConfig;
    static Asura_List<Asura_PC_Steamworks_ServerBan> s_xBanList;
};











// match: 0x0141ABF0
inline ASURA_PC_STEAMWORKS_AUTH_LEVEL Asura_PC_SteamworksServer::GetAuthLevel() { return s_eAuthLevel; }
// match: 0x013FB460
inline bool Asura_PC_SteamworksServer::IsServerRunning() { return s_bServerRunning; }
