#pragma once

#include "Network/Steamworks/Asura_PC_Steamworks.h"

const char *const szASURA_PC_STEAM_HOSTNAME = "HostName";
const char *const szASURA_PC_STEAM_HOSTID = "HostID";

enum ASURA_STEAM_LOBBY_STATE {
    ASURA_STEAM_LOBBY_STATE_IDLE = 0,
    ASURA_STEAM_LOBBY_STATE_CREATING = 1,
    ASURA_STEAM_LOBBY_STATE_JOINING = 2,
    ASURA_STEAM_LOBBY_STATE_ERROR = 3,
    ASURA_STEAM_LOBBY_STATE_ACTIVE = 4,
};

class Asura_PC_SteamworksLobby {
    friend class Asura_PC_SteamworksLobby_System;
public:
    Asura_PC_SteamworksLobby();
    void Join(CSteamID, Asura_String *, unsigned int);
    void Create(const Asura_List<Asura_PC_Steamworks_KeyValuePair> *, const bool, int);
    bool IsActive() const;
    ASURA_STEAM_LOBBY_STATE GetState() const;
    EChatRoomEnterResponse GetLastJoinError() const;
    CSteamID GetSteamID() const;
    unsigned __int64 GetSteamID_uint64() const;
    bool SetOwner(CSteamID);
    CSteamID GetOwner() const;
    bool OwnerIsMe() const;
    bool SetHost(const wchar_t *, unsigned __int64);
    bool __cdecl SetData(unsigned int, const char *, ...);
    const Asura_PC_Steamworks_KeyValuePair *GetData(unsigned int) const;
    void SetServer(const CSteamID, const unsigned int, const unsigned short);
    void UpdateMetaData(Asura_List<Asura_PC_Steamworks_KeyValuePair> *);
    void RefreshMetaData();
    void SetMaxPlayers(const unsigned int);
    unsigned int GetMaxPlayers() const;
    unsigned int GetHandle() const;
    void SetJoinable(const bool);
protected:
    void SetHandle(const unsigned int);
private:
    ~Asura_PC_SteamworksLobby();
    void Callback_LobbyCreated(LobbyCreated_t *, bool);
    void Callback_EnterLobby(LobbyEnter_t *, bool);
    void Callback_MembersChanged(LobbyChatUpdate_t *);
    CSteamID m_xSteamID;
    ASURA_STEAM_LOBBY_STATE m_eState;
    EChatRoomEnterResponse m_eLastJoinResult;
    Asura_List<Asura_PC_Steamworks_KeyValuePair> m_xMetaData;
    CCallResult<Asura_PC_SteamworksLobby,LobbyCreated_t> m_xCallResult_LobbyCreated;
    CCallResult<Asura_PC_SteamworksLobby,LobbyEnter_t> m_xCallResult_EnterLobby;
    CCallback<Asura_PC_SteamworksLobby,LobbyChatUpdate_t,0> m_xCallback_MembersChanged;
    unsigned int m_xHandle;
    unsigned int m_uActivatedFrame;
};

class Asura_PC_SteamworksLobby_System {
    friend class Asura_PC_Steamworks;
public:
    Asura_PC_SteamworksLobby_System();
    ~Asura_PC_SteamworksLobby_System();
    static unsigned int CreateLobby(const Asura_List<Asura_PC_Steamworks_KeyValuePair> *, const bool, int);
    static unsigned int JoinLobby(const CSteamID, Asura_String *, unsigned int);
    static void LeaveLobby(const unsigned int);
    static Asura_PC_SteamworksLobby *GetLobby(const unsigned __int64);
    static Asura_PC_SteamworksLobby *GetLobby(const CSteamID);
    static Asura_PC_SteamworksLobby *GetLobby(const unsigned int);
protected:
    static void Initialise();
    static void Update();
    static void Shutdown();
private:
    static Asura_List<Asura_PC_SteamworksLobby> s_xLobbyList;
    static unsigned int s_xNextLobbyHandle;
    static unsigned int s_xCurrentLobbySystemLobbyHandle;
};

